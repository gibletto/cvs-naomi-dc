/*
 * dc_adx.c  CRI's ADX players, the Dreamcast's streams from the disc: the two fighters' voices (the announcer's on
 * the first) and the song, each decoded a frame at a time on the game's thread and mixed after the AICA. The game
 * only waits on them, so what it reads back changes no frame.
 */

#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "frame_log.h"
#include "adx.h"
#include "naomi_host.h"
#include "naomi_state.h"
#include "dc_sdk.h"
#include "snd.h"
#include "snd_drv.h"
#include "aica.h"


/* the next piece read ahead on the disc's reader */
#if defined(CVSPRO_MISTER)
#define ADX_READ_AHEAD
#endif

#define ADX_SECTORS 16
#define ADX_BUF (ADX_SECTORS * GDD_SCT_SIZE)
#define ADX_BLOCK 18            /* a channel's 32 samples: a 16-bit scale and 16 bytes of 4-bit deltas */
#define TAIL_MOST 512           /* a stop's release: RR 31 is about 160 samples */
#define TAIL_READY(p) 1
#define MIX_STEP 256

Sint32 gdFsSeek(GDFS gd, Sint32 offset, Sint32 origin);    /* dc_gd.c */
GDFS dc_gd_open_host(const char* fname);

struct _adx_talk {
    Sint32 vol;                 /* 0.1 dB steps, 0 the file's own level */
    Sint32 stat;
    Sint32 pause;
    GDFS gd;
    uint32_t size;
    int ch;
    uint32_t rate;
    uint32_t total;             /* samples a channel */
    int loop;
    uint32_t loop_start, loop_end;
    uint32_t data;              /* the first block */
    int32_t coef1, coef2;
    float hist[2][2];          /* the last two samples as CRI's decoder keeps them: 65536 to a step */
    int16_t dec[2][32];
    uint32_t sample;            /* the next sample to decode */
    int dec_left;
    uint32_t step, frac;        /* the file's rate against the output's, 16.16 */
    int16_t out[2], prev[2];    /* the last sample, and the one before it */
    uint8_t buf[ADX_BUF];
    uint32_t buf_off, buf_len;  /* the file's bytes in buf */
    int head;                   /* the header still being read ahead (3DS) */
    char name[32];
#ifdef ADX_READ_AHEAD
    uint8_t next[ADX_BUF];      /* the piece after buf's, read ahead on the reader (psp_reader.c, mister_reader.c) */
    uint32_t next_off;
    int next_on;
#endif
    int16_t tail[TAIL_MOST][2]; /* after a stop: the song's next samples as the two channels play them released */
    int tail_n, tail_at;
    Sint32 pan;                 /* a mono player's: -15 left to 15 right */
    AICA_HELD held[2];          /* its AICA channels, at its volume: a mono player has the first alone */
};

enum { PLAYERS = 3, SONG = 2 };       /* as the game makes them */
static struct _adx_talk players[PLAYERS];
static int made;                        /* handed out by ADXT_Create */

/* what the game asked of each, in its state (ask), and what the player has done (done): a frame run again after
   a load (board_resim) only asks, and before the next frame that isn't, dc_adx_settle makes the player do what was
   asked where it differs. A start already heard (the same count and file) isn't made again, and a file that a wrong
   guess stopped or changed goes on from where it would be by now */
typedef struct {
    uint32_t start;         /* the starts so far */
    Sint32 vol;
    Sint32 pause;
    Sint32 pan;
    int32_t on;             /* started and not stopped */
    uint32_t at;            /* the last start's frame */
    char name[32];
} ADX_ASK;
static ADX_ASK adx_ask[PLAYERS], adx_done[PLAYERS];
#define NO(p) ((int)((p) - players))

static uint32_t be16(const uint8_t* p) {
    return (uint32_t)p[0] << 8 | p[1];
}

static uint32_t be32(const uint8_t* p) {
    return be16(p) << 16 | be16(p + 2);
}

#define FILL_LOCK()
#define FILL_UNLOCK()


#ifdef ADX_READ_AHEAD
/* CVSPRO_ADX_AHEAD (on unless 0): the piece from buf's last sector read ahead on the reader, so that the game's thread
   doesn't wait on the card in a fight; the same bytes as read here */
DC_FILE* dc_gd_file(GDFS gd, long* size);   /* dc_gd.c */

static void music_ahead(ADXT p) {
    static int on = -1;
    long size;
    DC_FILE* f;
    uint32_t at = p->buf_off + (ADX_SECTORS - 1) * GDD_SCT_SIZE;
    if (on < 0) {
        on = getenv("CVSPRO_ADX_AHEAD") == NULL || atoi(getenv("CVSPRO_ADX_AHEAD")) != 0;
    }
    /* the reader takes one piece at a time: the song's */
    if (on && p == &players[SONG] && p->buf_len == ADX_BUF && (f = dc_gd_file(p->gd, &size)) != NULL && at < (uint32_t)size &&
        host_music_start(f, (long)at, p->next, ADX_BUF)) {
        p->next_off = at;
        p->next_on = 1;
    }
}

static void music_stop(ADXT p) {
    if (p->next_on) {
        host_music_wait();
        p->next_on = 0;
    }
}


/* the piece read ahead taken, if it has the bytes */
static int music_take(ADXT p, uint32_t off, uint32_t n) {
    if (!p->next_on || off < p->next_off || off + n > p->next_off + ADX_BUF) {
        return 0;
    }
    host_music_wait();
    memcpy(p->buf, p->next, ADX_BUF);
    p->buf_off = p->next_off;
    p->buf_len = ADX_BUF;
    p->next_on = 0;
    music_ahead(p);
    return 1;
}
#endif

/* the file's bytes at off (n of them, n at most a sector), read in when they are not in the buffer */
static const uint8_t* bytes_at(ADXT p, uint32_t off, uint32_t n) {
    if (off < p->buf_off || off + n > p->buf_off + p->buf_len) {
        uint32_t sct = off / GDD_SCT_SIZE;
#ifdef ADX_READ_AHEAD
        if (music_take(p, off, n)) {
            return p->buf + (off - p->buf_off);
        }
        music_stop(p);
#endif
        gdFsSeek(p->gd, (Sint32)sct, 0);
        gdFsRead(p->gd, ADX_SECTORS, p->buf);
        p->buf_off = sct * GDD_SCT_SIZE;
        p->buf_len = ADX_BUF;
#ifdef ADX_READ_AHEAD
        music_ahead(p);
#endif
    }
    return p->buf + (off - p->buf_off);
}

static void close_files(ADXT p) {
#ifdef ADX_READ_AHEAD
    music_stop(p);
#endif
    if (p->gd != NULL) {
        gdFsClose(p->gd);
        p->gd = NULL;
    }
}

static void stop(ADXT p) {
    close_files(p);
    p->stat = ADXT_STAT_STOP;
}

/* the game thread's stop: the sound thread off the player before its files are closed */
static void halt(ADXT p) {
    FILL_LOCK();
    stop(p);
    FILL_UNLOCK();
}

/* the file played to its end; with CVSPRO_ADX_FILL closed on the game's thread after */
static void end_file(ADXT p) {
    stop(p);
    p->stat = ADXT_STAT_PLAYEND;
}

/* one sample as CRI's ADX_DecodeSteFloat makes it: in floats 65536 to a step, the history unclipped, the
   sample its top 16 bits (ftrc stops past the int's range, so a loud one clips). CRI's cuts the history to 16 bits
   where one call of the decoder ends and the next begins, which hangs on its server's timing; here it is never cut:
   at most 4 steps of 32768 apart in two files tried */
static inline float adx_step(float k1, float k2, float scale, int n, float h1, float h2) {
    float acc = k2 * h2;
    acc = k1 * h1 + acc;
    return scale * (float)(n * 65536) + acc;
}

static inline int16_t adx_out(float v) {
    int32_t i = v >= 2147483648.0f ? 0x7FFFFFFF : v < -2147483648.0f ? (int32_t)0x80000000u : (int32_t)v;
    return (int16_t)((uint32_t)i >> 16);
}

/* decodes the 32 samples from sample on (a multiple of 32) */
static void decode_block(ADXT p) {
    uint32_t block = p->sample / 32;
    const uint8_t* b = bytes_at(p, p->data + block * ADX_BLOCK * (uint32_t)p->ch, ADX_BLOCK * (uint32_t)p->ch);
    const float k1 = (float)p->coef1 / 4096.0f, k2 = (float)p->coef2 / 4096.0f;
    int c, i;
    for (c = 0; c < p->ch; c++, b += ADX_BLOCK) {
        float scale = (float)((be16(b) & 0x1FFF) + 1);
        float h1 = p->hist[c][0], h2 = p->hist[c][1];
        int16_t* d = p->dec[c];
        /* a byte's two samples a pass */
        for (i = 0; i < 16; i++) {
            uint32_t v = b[2 + i];
            float s = adx_step(k1, k2, scale, (int32_t)(v << 24) >> 28, h1, h2);
            d[i * 2] = adx_out(s);
            h2 = h1;
            h1 = s;
            s = adx_step(k1, k2, scale, (int32_t)(v << 28) >> 28, h1, h2);
            d[i * 2 + 1] = adx_out(s);
            h2 = h1;
            h1 = s;
        }
        p->hist[c][0] = h1;
        p->hist[c][1] = h2;
    }
    p->dec_left = 32 - (int)(p->sample & 31);
}

/* the next sample of each channel; 0 when the file has ended */
static int next_sample(ADXT p) {
    int i;
    if (p->loop && p->sample >= p->loop_end) {
        p->sample = p->loop_start;
        p->dec_left = 0;
    }
    if (p->sample >= p->total) {
        end_file(p);
        return 0;
    }
    if (p->dec_left == 0) {
        uint32_t want = p->sample;
        p->sample &= ~31u;
        decode_block(p);
        p->sample = want;
    }
    i = (int)(p->sample & 31);
    p->prev[0] = p->out[0];
    p->prev[1] = p->out[1];
    p->out[0] = p->dec[0][i];
    p->out[1] = p->dec[p->ch - 1][i];
    p->sample++;
    p->dec_left--;
    return 1;
}

/* The two AICA channels CRI's renderer streams the music through, as the game's sound driver keys them for a song
   (the registers seen in Flycast): 16-bit PCM looped at 44100 Hz; AR 31, D1R 31, DL 0, D2R 0, no key
   scaling; direct level 15 (mwlNmSetDrctLev's for 0), pans -15 and +15 (left and right). 0x28's top byte is TL, the
   volume's (stream_tl) */
static const uint16_t stream_regs[2][5] = {
    /* 0x10    0x14    0x18    0x24    0x28 */
    { 0x07DF, 0x3C1F, 0x0000, 0x0F1F, 0x0020 },
    { 0x07DF, 0x3C1F, 0x0000, 0x0F0F, 0x0020 },
};

/* the TL of a stream at an OutVol: mwNmSetVol makes it the driver's volume, 127 to 0, two less for each 0.376 dB,
   and the driver's own table makes that its attenuation. So it falls faster than the decibels asked for: -5 dB is
   -5, but -10 is -15 and -18 is -41; from -24 on nothing is heard */
static uint32_t stream_tl(Sint32 vol) {
    int level = vol >= 0 ? 127 : vol <= -959 ? 0 : 127 - (128 - 255 * (int)vol) / 959 * 2, tl;
    tl = snd_drv_level(level < 0 ? 0 : level);
    return tl < 0 ? 0xFF : (uint32_t)tl;
}

/* a mono player's one channel: the same, its pan the one ADXT_SetOutPan gave */
static void held_set(ADXT p) {
    uint32_t tl = stream_tl(p->vol) << 8;
    int c;
    memset(p->held, 0, sizeof p->held);
    for (c = 0; c < (p == &players[SONG] ? 2 : 1); c++) {
        uint32_t r24 = stream_regs[c][3];
        if (p != &players[SONG]) {
            r24 = 0x0F00u | (uint32_t)(p->pan < 0 ? 0x10 | -p->pan : p->pan);
        }
        aica_held(stream_regs[c][0], stream_regs[c][1], stream_regs[c][2], r24, tl | stream_regs[c][4],
                  &p->held[c]);
    }
}

static int16_t clamp16(int32_t s) {
    return (int16_t)(s > 32767 ? 32767 : s < -32768 ? -32768 : s);
}

/* a pair of samples as the AICA plays them on the two channels */
static inline void put(const AICA_HELD* held, int16_t* o, int32_t l, int32_t r) {
    int32_t sl = l * held[0].g >> 15, sr = r * held[1].g >> 15;
    o[0] = clamp16((sl * held[0].gl >> 15) + (sr * held[1].gl >> 15));
    o[1] = clamp16((sl * held[0].gr >> 15) + (sr * held[1].gr >> 15));
}

/* a channel's sample now: the last one at the output's own rate, else between the last two, as the AICA goes */
static inline int32_t heard(const struct _adx_talk* p, int c) {
    return p->step == 0x10000 ? p->out[c]
                              : p->prev[c] + ((p->out[c] - p->prev[c]) * (int32_t)(p->frac >> 1) >> 15);
}

/* The song stopped as CRI's player stops it: the two channels keyed off, so they go on playing the stream after the
   last sample mixed while their envelopes release. Made at the stop, while the file is open, and played after it */
/* the next sample's block in memory already: no read for a stop's release */
static int tail_has(ADXT p) {
    uint32_t s = p->sample, off, len = ADX_BLOCK * (uint32_t)p->ch;
    int fresh = p->dec_left == 0;
    if (p->loop && s >= p->loop_end) {
        s = p->loop_start;
        fresh = 1;
    }
    if (s >= p->total) {
        return 0;
    }
    if (!fresh) {
        return 1;
    }
    off = p->data + s / 32 * len;
    return off >= p->buf_off && off + len <= p->buf_off + p->buf_len;     /* not the piece read ahead: taking it reads on */
}

static void tail_make(ADXT p) {
    const AICA_HELD* held = p->held;
    int i;
    p->tail_n = p->tail_at = 0;
    for (i = 0; i < TAIL_MOST; i++) {
        int32_t g0 = aica_held_release(&held[0], i), g1 = aica_held_release(&held[1], i), sl, sr;
        if (g0 == 0 && g1 == 0) {
            break;
        }
        p->frac += p->step;
        while (p->frac >= 0x10000) {
            p->frac -= 0x10000;
            if (!tail_has(p)) {
                return;
            }
            next_sample(p);
        }
        sl = heard(p, 0) * g0 >> 15;
        sr = heard(p, 1) * g1 >> 15;
        p->tail[i][0] = clamp16((sl * held[0].gl >> 15) + (sr * held[1].gl >> 15));
        p->tail[i][1] = clamp16((sl * held[0].gr >> 15) + (sr * held[1].gr >> 15));
        p->tail_n = i + 1;
    }
}

/* what is left of a stop's release, into buf's first samples */
static void tail_mix(ADXT p, int16_t* buf, int n) {
    int k = p->tail_n - p->tail_at;
    k = k < n ? k : n;
    if (k > 0) {
        memcpy(buf, p->tail[p->tail_at], (size_t)k * 4);
        p->tail_at += k;
    }
}

/* ADX_RUNS, on in no build: a block's run at a time at the output's rate, the same samples a little sooner */
#ifdef ADX_RUNS

/* one run of samples from a block, at most left of them, into buf: next_sample's; 0 when the file has ended */
static uint32_t mix_run(ADXT p, int16_t* buf, uint32_t left) {
    const int16_t *l, *r;
    uint32_t k, i;
    int j;
    if (p->loop && p->sample >= p->loop_end) {
        p->sample = p->loop_start;
        p->dec_left = 0;
    }
    if (p->sample >= p->total) {
        end_file(p);
        return 0;
    }
    if (p->dec_left == 0) {
        uint32_t want = p->sample;
        p->sample &= ~31u;
        decode_block(p);
        p->sample = want;
    }
    j = (int)(p->sample & 31);
    k = (uint32_t)p->dec_left;
    k = k < 32u - (uint32_t)j ? k : 32u - (uint32_t)j;
    k = k < left ? k : left;
    k = k < p->total - p->sample ? k : p->total - p->sample;
    if (p->loop) {
        k = k < p->loop_end - p->sample ? k : p->loop_end - p->sample;
    }
    l = &p->dec[0][j];
    r = &p->dec[p->ch - 1][j];
    p->out[0] = l[k - 1];
    p->out[1] = r[k - 1];
    p->sample += k;
    p->dec_left -= (int)k;
    for (i = 0; i < k; i++) {
        put(p->held, buf + i * 2, l[i], r[i]);
    }
    return k;
}

/* adx_mix's samples when the file's rate is the output's: next_sample's, a block's run at a time */
static void mix_same_rate(ADXT p, int16_t* buf, int n) {
    uint32_t i = 0, k;
    while (i < (uint32_t)n && (k = mix_run(p, buf + i * 2, (uint32_t)n - i)) != 0) {
        i += k;
    }
}
#endif


static void mix_one(ADXT p, int16_t* buf, int n) {
    int i;
    if (p->stat != ADXT_STAT_PLAYING || p->pause) {
        tail_mix(p, buf, n);
        return;
    }
#ifdef ADX_RUNS
    if (p->step == 0x10000 && p->frac == 0) {
        mix_same_rate(p, buf, n);
        return;
    }
#endif
    for (i = 0; i < n; i++) {
        p->frac += p->step;
        while (p->frac >= 0x10000) {
            p->frac -= 0x10000;
            if (!next_sample(p)) {
                return;
            }
        }
        put(p->held, buf + i * 2, heard(p, 0), heard(p, 1));
    }
}

/* CVSPRO_SNDLOG: the volume and the pan's two gains each playing player is mixed at, when they change: what is heard,
   whatever was asked (tools/maint/net_voice.py compares it) */
static void heard_log(void) {
    static int log = -1;
    static struct {
        char name[32];
        Sint32 vol;
        int32_t gl, gr;
    } was[PLAYERS];
    int i;
    if (log < 0) {
        log = getenv("CVSPRO_SNDLOG") != NULL;
    }
    for (i = 0; log && i < PLAYERS; i++) {
        ADXT p = &players[i];
        if (p->stat != ADXT_STAT_PLAYING) {
            if (was[i].name[0] != 0) {
                host_log("adx: player %d quiet (frame %u)", i, host_frame());
            }
            was[i].name[0] = 0;
        } else if (strcmp(was[i].name, p->name) != 0 || was[i].vol != p->vol || was[i].gl != p->held[0].gl ||
                   was[i].gr != p->held[0].gr) {
            host_log("adx: player %d heard: %s, pan %X/%X, level %d (frame %u)", i, p->name, (unsigned)p->held[0].gl,
                     (unsigned)p->held[0].gr, (int)p->vol, host_frame());
            memcpy(was[i].name, p->name, sizeof was[i].name);
            was[i].vol = p->vol, was[i].gl = p->held[0].gl, was[i].gr = p->held[0].gr;
        }
    }
}

/* buf is 0s: the first player to sound writes there, the others are added to it */
static void adx_mix(int16_t* buf, int n) {
    static int16_t more[2 * MIX_STEP];
    int first = 1, i, at, k;
    heard_log();
    for (i = PLAYERS - 1; i >= 0; i--) {
        ADXT p = &players[i];
        if (p->stat != ADXT_STAT_PLAYING && p->tail_at >= p->tail_n) {
            continue;
        }
        if (first) {
            mix_one(p, buf, n);
            first = 0;
            continue;
        }
        for (at = 0; at < n; at += k) {
            int j;
            k = n - at < MIX_STEP ? n - at : MIX_STEP;
            memset(more, 0, (size_t)k * 4);
            mix_one(p, more, k);
            for (j = 0; j < 2 * k; j++) {
                buf[at * 2 + j] = clamp16(buf[at * 2 + j] + more[j]);
            }
        }
    }
}



/* the header: the format, the predictor's coefficients from the cutoff, the loop */
static int parse_header(ADXT p, const uint8_t* h) {
    double z, a, b, c;
    if (be16(h) != 0x8000 || h[4] != 3 || h[5] != ADX_BLOCK || h[6] != 4 || h[7] < 1 || h[7] > 2) {
        return 0;
    }
    p->data = be16(h + 2) + 4;
    p->ch = h[7];
    p->rate = be32(h + 8);
    p->total = be32(h + 12);
    z = cos(2.0 * M_PI * be16(h + 16) / p->rate);
    a = M_SQRT2 - z;
    b = M_SQRT2 - 1.0;
    c = (a - sqrt((a + b) * (a - b))) / b;
    /* both cut toward zero, as CRI's ADX_GetCoefficient does (ftrc) */
    p->coef1 = (int32_t)(c * 8192.0);
    p->coef2 = -(int32_t)(c * c * 4096.0);
    p->loop = h[0x12] == 3 && be32(h + 0x18) != 0;
    p->loop_start = be32(h + 0x1C);
    p->loop_end = be32(h + 0x24);
    if (p->loop && (p->loop_end > p->total || p->loop_start >= p->loop_end)) {
        p->loop = 0;
    }
    p->step = (uint32_t)(((uint64_t)p->rate << 16) / SND_RATE);
    return 1;
}

static int open_header(ADXT p) {
    return parse_header(p, bytes_at(p, 0, GDD_SCT_SIZE));
}

static void start_log(ADXT p);


static void start_log(ADXT p) {
    if (getenv("CVSPRO_SNDLOG")) {
        host_log("adx: %s, %u Hz, %d channels, %u samples, loop %d %u-%u (frame %u)", p->name, p->rate, p->ch,
                 p->total, p->loop, p->loop_start, p->loop_end, host_frame());
    }
}


void ADXT_Init(void) {
    int i;
    memset(adx_ask, 0, sizeof adx_ask);
    memcpy(adx_done, adx_ask, sizeof adx_done);
    made = 0;
    for (i = 0; i < PLAYERS; i++) {
        players[i].vol = players[i].pan = 0;
        held_set(&players[i]);
    }
    snd_set_mixer(adx_mix);
}

void ADXT_Finish(void) {
    int i;
    for (i = 0; i < PLAYERS; i++) {
        halt(&players[i]);
    }
}

ADXT ADXT_Create(Sint32 maxnch, void* work, Sint32 worksize) {
    (void)maxnch;
    (void)work;
    (void)worksize;
    return made < PLAYERS ? &players[made++] : NULL;
}

void ADXT_SetAutoRcvr(ADXT adxt, Sint32 rmode) {
    (void)adxt;
    (void)rmode;
}

void ADXT_ExecServer(void) {
}

Sint32 ADXT_GetStat(ADXT adxt) {
    return adxt != NULL ? adxt->stat : ADXT_STAT_STOP;
}

Sint32 ADXT_IsIbufSafety(ADXT adxt) {
    (void)adxt;
    return 1;
}

static void adx_pause(ADXT adxt, Sint32 sw) {
    FILL_LOCK();
    adxt->pause = sw;
    FILL_UNLOCK();
}

static void adx_vol(ADXT adxt, Sint32 vol) {
    FILL_LOCK();
    adxt->vol = vol;
    held_set(adxt);
    FILL_UNLOCK();
}

static void adx_pan(ADXT adxt, Sint32 pan) {
    FILL_LOCK();
    adxt->pan = pan;
    held_set(adxt);
    FILL_UNLOCK();
}

void ADXT_Pause(ADXT adxt, Sint32 sw) {
    if (adxt != NULL) {
        adx_ask[NO(adxt)].pause = sw;
        if (!board_resim) {
            adx_pause(adxt, sw);
            adx_done[NO(adxt)] = adx_ask[NO(adxt)];
        }
    }
}

/* ch: the song's players aren't panned, and a voice has the one channel */
void ADXT_SetOutPan(ADXT adxt, Sint32 ch, Sint32 pan) {
    (void)ch;
    if (adxt != NULL) {
        pan = pan < -15 ? -15 : pan > 15 ? 15 : pan;
        adx_ask[NO(adxt)].pan = pan;
        if (!board_resim) {
            adx_pan(adxt, pan);
            adx_done[NO(adxt)] = adx_ask[NO(adxt)];
        }
    }
}

/* the file opened and its header read with the player stopped, so with the sound thread off it */
static void ADXT_StartFname_body(ADXT adxt, char* fname);
void ADXT_StartFname(ADXT adxt, char* fname) {
    uint64_t t = fl_now();
    if (adxt != NULL) {
        ADX_ASK* a = &adx_ask[NO(adxt)];
        a->start++;
        a->on = 1;
        a->at = host_frame();
        a->pause = 0;
        memset(a->name, 0, sizeof a->name);     /* the state's bytes the same on both sides */
        snprintf(a->name, sizeof a->name, "%s", fname);
    }
    if (board_resim || adxt == NULL) {
        return;
    }
    ADXT_StartFname_body(adxt, fname);
    adx_done[NO(adxt)] = adx_ask[NO(adxt)];
    fl.adx_ns += fl_now() - t;
}

static void ADXT_StartFname_body(ADXT adxt, char* fname) {
    if (adxt == NULL) {
        return;
    }
    halt(adxt);
    if (!snd_enabled()) {
        return;
    }
    snprintf(adxt->name, sizeof adxt->name, "%s", fname);
    adxt->buf_off = adxt->buf_len = 0;
    if ((adxt->gd = dc_gd_open_host(fname)) == NULL) {
        return;
    }
    if (!open_header(adxt)) {
        host_log("adx: %s is not a 4-bit ADX file", fname);
        halt(adxt);
        return;
    }
    memset(adxt->hist, 0, sizeof adxt->hist);
    adxt->sample = 0;
    adxt->dec_left = 0;
    adxt->frac = 0;
    adxt->out[0] = adxt->out[1] = 0;
    held_set(adxt);
    adxt->pause = 0;
    FILL_LOCK();
    adxt->stat = ADXT_STAT_PLAYING;
    adxt->tail_n = adxt->tail_at = 0;      /* a stop's release left over, never played after */
    FILL_UNLOCK();
    start_log(adxt);
}

static void adx_stop(ADXT adxt);
void ADXT_Stop(ADXT adxt) {
    uint64_t t = fl_now();
    if (adxt != NULL) {
        adx_ask[NO(adxt)].on = 0;
        if (!board_resim) {
            adx_stop(adxt);
            adx_done[NO(adxt)] = adx_ask[NO(adxt)];
        }
    }
    fl.adx_ns += fl_now() - t;
}

static void adx_stop(ADXT adxt) {
    {
        FILL_LOCK();
        if (adxt->stat == ADXT_STAT_PLAYING && getenv("CVSPRO_SNDLOG")) {
            host_log("adx: stopped at sample %u (frame %u), the volume %d, its last samples %d %d", adxt->sample,
                     host_frame(), (int)adxt->vol, adxt->out[0], adxt->out[1]);
        }
        if (adxt->stat == ADXT_STAT_PLAYING && !adxt->pause && TAIL_READY(adxt)) {
            tail_make(adxt);
            adxt->stat = ADXT_STAT_STOP;    /* in the same hold: no thread mixes the samples the release has */
        }
        FILL_UNLOCK();
        halt(adxt);
    }
}

void ADXT_SetOutVol(ADXT adxt, Sint32 vol) {
    if (adxt != NULL) {
        adx_ask[NO(adxt)].vol = vol;
        if (!board_resim) {
            adx_vol(adxt, vol);
            adx_done[NO(adxt)] = adx_ask[NO(adxt)];
        }
    }
}

/* a file started frames ago, just opened again: on from where it would be by now, or ended. The frame to come isn't
   counted in frames yet */
#define ADX_LATE 16         /* a start that few frames ago is one the frames run again made: from its beginning */
static void resume(ADXT p, uint32_t frames) {
    uint64_t gone = (uint64_t)(frames + 1) * snd_base_us() * p->rate / 1000000;
    if (frames <= ADX_LATE || p->stat != ADXT_STAT_PLAYING) {
        return;
    }
    if (p->loop && gone >= p->loop_end && p->loop_end > p->loop_start) {
        gone = p->loop_start + (gone - p->loop_end) % (p->loop_end - p->loop_start);
    }
    if (gone >= p->total) {
        end_file(p);
        return;
    }
    p->sample = (uint32_t)gone & ~31u;
}

/* a player made to do what the game asked, where it hasn't: started again or stopped, then paused, its volume and pan */
static void settle_one(ADXT p, const ADX_ASK* ask, ADX_ASK* done) {
    if (memcmp(ask, done, sizeof *ask) == 0) {
        return;
    }
    if (getenv("CVSPRO_SNDLOG")) {
        host_log("adx: player %d: %s %u %s, vol %d, pan %d, was %s %u %s, vol %d, pan %d (frame %u, after frames run again)",
                 NO(p), ask->on ? "started" : "stopped", ask->start, ask->name, (int)ask->vol, (int)ask->pan,
                 done->on ? "started" : "stopped", done->start, done->name, (int)done->vol, (int)done->pan, host_frame());
    }
    if (ask->on && (!done->on || ask->start != done->start || strcmp(ask->name, done->name) != 0)) {
        char name[sizeof ask->name];
        memcpy(name, ask->name, sizeof name);
        ADXT_StartFname_body(p, name);
        resume(p, host_frame() - ask->at);
        done->pause = 0;
    } else if (!ask->on && done->on) {
        adx_stop(p);
    }
    if (ask->pause != done->pause) {
        adx_pause(p, ask->pause);
    }
    if (ask->vol != done->vol) {
        adx_vol(p, ask->vol);
    }
    if (ask->pan != done->pan) {
        adx_pan(p, ask->pan);
    }
    *done = *ask;
}

void dc_adx_settle(void) {
    int i;
    for (i = 0; i < PLAYERS; i++) {
        settle_one(&players[i], &adx_ask[i], &adx_done[i]);
    }
}

Sint32 ADXT_GetOutVol(ADXT adxt) {
    return adxt != NULL ? adxt->vol : 0;
}

/* no error to report: the player recovers from a bad read itself */
Sint32 ADXT_GetErrCode(ADXT adxt) {
    (void)adxt;
    return 0;
}

/* ---- the file reader (ADXF): the game loads its files through it, whole, from the disc's files (dc_gd.c). A read
   is done by the time it is asked for, but with CVSPRO_GD_LOADS, where dc_gd_load reads the game's queued loads on
   another thread: one is complete when dc_gd.c says, and waited for when the game asks about it twice in a frame,
   as system.c's file_read does, which waits on it without a frame in between ---- */

#define ADXF_STAT_STOP 1
#define ADXF_STAT_READING 2
#define ADXF_MAX 4

struct _adx_fs {
    GDFS gd;
    Sint32 stat;
    unsigned asked;     /* the frame it was last asked about, while READING, plus 1 */
};

static struct _adx_fs adxfs[ADXF_MAX];

ADXF ADXF_Open(const char* fname, void* atr) {
    int i;
    (void)atr;
    for (i = 0; i < ADXF_MAX; i++) {
        if (adxfs[i].gd == NULL) {
            if ((adxfs[i].gd = gdFsOpen(fname, NULL)) == NULL) {
                return NULL;
            }
            adxfs[i].stat = ADXF_STAT_STOP;
            return &adxfs[i];
        }
    }
    host_log("ADXF_Open: more than %d files open", ADXF_MAX);
    return NULL;
}

void ADXF_Close(ADXF adxf) {
    if (adxf != NULL && adxf->gd != NULL) {
        gdFsClose(adxf->gd);
        adxf->gd = NULL;
    }
}

Sint32 ADXF_GetFsizeSct(ADXF adxf) {
    Sint32 size = 0;
    gdFsGetFileSize(adxf->gd, &size);
    return (size + GDD_SCT_SIZE - 1) / GDD_SCT_SIZE;
}

Sint32 ADXF_ReadNw32(ADXF adxf, Sint32 nsct, void* buf) {
    if (dc_gd_load(adxf->gd, nsct, buf)) {
        adxf->stat = ADXF_STAT_READING;
        adxf->asked = 0;
        return nsct;
    }
    adxf->stat = gdFsRead(adxf->gd, nsct, buf) == GDD_ERR_OK ? ADXF_STAT_READEND : ADXF_STAT_ERROR;
    return nsct;
}

void ADXF_Stop(ADXF adxf) {
    if (adxf->stat == ADXF_STAT_READING) {
        dc_gd_load_wait(adxf->gd);
        adxf->stat = ADXF_STAT_STOP;
    }
}

Sint32 ADXF_GetStat(ADXF adxf) {
    if (adxf->stat == ADXF_STAT_READING) {
        unsigned now = host_frame() + 1;
        if (adxf->asked == now) {
            dc_gd_load_wait(adxf->gd);      /* waited on in a frame */
        }
        adxf->asked = now;
        if (gdFsGetStat(adxf->gd) == GDD_STAT_COMPLETE) {
            adxf->stat = ADXF_STAT_READEND;
        }
    }
    return adxf->stat;
}

void ADXF_Finish(void) {
    int i;
    for (i = 0; i < ADXF_MAX; i++) {
        ADXF_Close(&adxfs[i]);
    }
}

/* the file reader's part of the game's state: its handles, which the game's loads go through */
void dc_adx_state(STATE_ADD add) {
    add(adxfs, sizeof adxfs, "adxf");
    add(adx_ask, sizeof adx_ask, "sound music");
}
