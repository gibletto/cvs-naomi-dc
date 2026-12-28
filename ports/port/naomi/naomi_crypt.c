/*
 * naomi_crypt.c  The security chip (315-5881) on the original game's cartridge, which decodes four of its files: the
 * game writes a coded block into the chip's RAM and reads it back in the clear, from a passcode for each block
 * (nlaPFSB...; system.c's file_load).
 *
 * The cipher is two networks of four rounds: the first makes a key of the word's number, the second decodes the word
 * with it. Its boxes and key schedules are from MAME's 315-5881_crypt.cpp, by Andreas Naive, Olivier Galibert and
 * David Haywood (BSD-3-Clause; port/ext/mame/LICENSE). This cartridge's own key is 0, and its blocks aren't
 * packed, so neither of those parts is here. The code is written for this port: a round is a look-up in a table that a
 * block's passcode makes.
 */

#include <string.h>

#include "naomi_host.h"

#define NONE 255
#define CHIP_RAM 0x10000

typedef struct {
    char out[65];               /* two bits for each six, as a digit */
    uint8_t in[6], to[2];       /* the bits it takes and the bits it gives */
} SBOX;

static const SBOX counter_box[4][4] = {
    {
        { "0322131232121231322021300323212023112211102330211111303210120313",
          { 3, 4, 5, 7, NONE, NONE }, { 0, 4 } },
        { "2220330122323022110332020101231101331331232000220313032203031102",
          { 0, 1, 2, 5, 6, 7 }, { 1, 6 } },
        { "0130311112313023320211211310020113100323203300001233203210002233",
          { 0, 2, 5, 6, 7, NONE }, { 2, 3 } },
        { "3212123203223133023033211120220113300303021321000112010001332033",
          { 1, 2, 3, 4, 6, 7 }, { 5, 7 } },
    },
    {
        { "3312002221213113300303321132321323013201213122333122031221303013",
          { 0, 1, 3, 4, 5, 7 }, { 0, 4 } },
        { "2010032033121302020002313112303030200221023313101330013102032101",
          { 0, 1, 3, 4, 6, NONE }, { 1, 5 } },
        { "2223110133112220032330212230130032032010012233022131111203100232",
          { 1, 2, 5, 6, 7, 6 }, { 2, 7 } },
        { "0133313310202003121312322013033300021123223112020213113311302300",
          { 2, 3, 4, 5, 6, 7 }, { 3, 6 } },
    },
    {
        { "0010100320030102030020322132211200030110021031222031301221110231",
          { 1, 2, 3, 4, 5, 7 }, { 0, 5 } },
        { "1210311200232313203223111103200110013123002330100230120133312021",
          { 0, 2, 4, 5, 6, 7 }, { 1, 6 } },
        { "0302120011003110030023323120023000000000000000000000000000000000",
          { 0, 2, 4, 6, 7, NONE }, { 2, 3 } },
        { "0010010233033230222032031003300022102032003133002112101103120203",
          { 0, 1, 2, 3, 6, NONE }, { 4, 7 } },
    },
    {
        { "0333332001202222110221323201232132231010020121231211221013232031",
          { 0, 1, 3, 4, 5, 6 }, { 0, 5 } },
        { "0300203111222131221322330310320130201021331220233230113302130223",
          { 0, 1, 2, 3, 5, 7 }, { 1, 7 } },
        { "0123333120232101221203201101313131001000012211331233323022133020",
          { 2, 3, 4, 5, 6, 7 }, { 2, 3 } },
        { "0211320310103211220310122233000012102122232301300130011010000201",
          { 0, 1, 2, 4, 6, 7 }, { 4, 6 } },
    },
};

static const SBOX data_box[4][4] = {
    {
        { "3301010003001312033321011122232221331311001202211231213122013022",
          { 1, 3, 4, 5, 6, 7 }, { 0, 7 } },
        { "0130112320032131330010030332320132322131110332211202011010112030",
          { 0, 3, 5, 6, 5, 0 }, { 1, 2 } },
        { "0221012120123301311212133233210101020113203211132302302213011222",
          { 0, 2, 3, 4, 7, NONE }, { 3, 4 } },
        { "2313201200333331202123020103021023013032312031120300202122321231",
          { 1, 2, 5, 6, NONE, NONE }, { 5, 6 } },
    },
    {
        { "2313103332332003230311231122010021012012031123120201301022303230",
          { 0, 1, 4, 5, 6, 7 }, { 0, 7 } },
        { "0220220323213233110030211332320112301030310212032312203230012333",
          { 0, 2, 3, 6, 7, NONE }, { 1, 5 } },
        { "1030012100100023220201302013230112221303011032332003121332102123",
          { 2, 3, 4, 6, 7, 2 }, { 2, 3 } },
        { "2313112331101023210022010222021031231302101001223231321120213310",
          { 1, 2, 3, 4, 5, 6 }, { 4, 6 } },
    },
    {
        { "0301300210132220333022030023032133030233111022113031202000321100",
          { 1, 4, 5, 6, 7, 5 }, { 0, 5 } },
        { "0301303132223032212203220021132323312012210000231203131232103002",
          { 0, 2, 3, 4, 6, 7 }, { 1, 7 } },
        { "2203031011232310003220231320331300000000000000000000000000000000",
          { 1, 2, 4, 7, 2, NONE }, { 2, 4 } },
        { "0231311001302133202112330002023033332332301023320131012330203033",
          { 0, 1, 2, 3, 5, 7 }, { 3, 6 } },
    },
    {
        { "0110010233012302103320300210101303312030132033130233211221212011",
          { 0, 1, 2, 4, 7, NONE }, { 0, 5 } },
        { "2002302331112110021003100330101202020123211033333310300203202201",
          { 0, 1, 3, 5, 6, NONE }, { 1, 3 } },
        { "0112131100311120320112333030020332003231230320122202012231221111",
          { 0, 2, 3, 4, 5, 7 }, { 2, 7 } },
        { "0120330321330311323230003022322322312312030231003212121310233132",
          { 2, 3, 4, 5, 6, 7 }, { 4, 6 } },
    },
};

/* the bits of the rounds' keys (24 a round) that the passcode's bits turn, and the first network's result's */
static const uint8_t counter_key[20][2] = {
    { 0, 52 }, { 1, 34 }, { 2, 17 }, { 3, 36 }, { 4, 84 }, { 4, 88 }, { 5, 57 }, { 6, 48 }, { 6, 68 }, { 7, 76 },
    { 8, 83 }, { 9, 30 }, { 10, 22 }, { 10, 41 }, { 11, 38 }, { 12, 55 }, { 13, 74 }, { 14, 19 }, { 14, 80 }, { 15, 26 }
};
static const uint8_t data_key[16] = { 77, 34, 8, 42, 36, 27, 69, 66, 13, 9, 79, 31, 49, 7, 24, 64 };
static const uint8_t middle_key[16] = { 1, 10, 44, 68, 74, 78, 81, 95, 2, 4, 30, 40, 41, 51, 53, 58 };

/* the orders the bits go in: the counter's, the coded word's and the result's */
static const uint8_t counter_order[16] = { 5, 12, 14, 13, 9, 3, 6, 4, 8, 1, 15, 11, 0, 7, 10, 2 };
static const uint8_t data_order[16] = { 14, 3, 8, 12, 13, 7, 15, 4, 6, 2, 9, 5, 11, 0, 1, 10 };
static const uint8_t out_order[16] = { 15, 7, 6, 14, 13, 12, 5, 4, 3, 2, 11, 10, 9, 1, 0, 8 };

static uint8_t box_in[2][4][4][256];        /* the six bits each box takes of a byte */
static uint8_t box_out[2][4][4][64];        /* and what it gives, in place */
static uint16_t order[3][2][256];           /* the three orders, a byte at a time */
static uint8_t middle[2][256][4][4];     /* the key each byte of the first network's result makes of the second's */

static uint8_t ram[CHIP_RAM];

static void tables(void) {
    static const uint8_t* const orders[3] = { counter_order, data_order, out_order };
    static int made;
    int n, r, b, i, k;
    if (made) {
        return;
    }
    made = 1;
    for (n = 0; n < 2; n++) {
        for (r = 0; r < 4; r++) {
            for (b = 0; b < 4; b++) {
                const SBOX* s = n == 0 ? &counter_box[r][b] : &data_box[r][b];
                for (i = 0; i < 256; i++) {
                    for (k = 0; k < 6; k++) {
                        if (s->in[k] != NONE) {
                            box_in[n][r][b][i] |= (uint8_t)((i >> s->in[k] & 1) << k);
                        }
                    }
                }
                for (i = 0; i < 64; i++) {
                    int two = s->out[i] - '0';
                    box_out[n][r][b][i] = (uint8_t)((two & 1) << s->to[0] | (two >> 1) << s->to[1]);
                }
            }
        }
    }
    for (n = 0; n < 3; n++) {
        for (k = 0; k < 16; k++) {
            int from = orders[n][k];
            for (i = 0; i < 256; i++) {
                order[n][from >> 3][i] |= (uint16_t)((i >> (from & 7) & 1) << (15 - k));
            }
        }
    }
    for (k = 0; k < 16; k++) {
        int bit = middle_key[k];
        for (i = 0; i < 256; i++) {
            if (i >> (k & 7) & 1) {
                middle[k >> 3][i][bit / 24][bit % 24 / 6] ^= (uint8_t)(1 << (bit % 6));
            }
        }
    }
}

/* one network: what a byte gives in a round is fn[round][byte] */
static uint16_t network(uint16_t in, uint8_t fn[4][256]) {
    uint8_t b = (uint8_t)(in >> 8), a = (uint8_t)in;
    a ^= fn[0][b];
    b ^= fn[1][a];
    a ^= fn[2][b];
    b ^= fn[3][a];
    return (uint16_t)(b << 8 | a);
}

static uint8_t round_of(int r, uint8_t in, uint8_t key[4][4], const uint8_t* m0, const uint8_t* m1) {
    uint8_t out = 0;
    int b;
    for (b = 0; b < 4; b++) {
        out |= box_out[1][r][b][box_in[1][r][b][in] ^ key[r][b] ^ m0[4 * r + b] ^ m1[4 * r + b]];
    }
    return out;
}

/* a block of n coded words in the clear, most significant byte first as the game keeps them: the first two words are
   its header, and each word lends the next all but its last two bits */
static void decode(uint8_t* dst, uint32_t n, uint16_t passcode) {
    uint8_t key[2][4][4], first[4][256];
    uint16_t before = 0;
    uint32_t w;
    int r, b, i;
    tables();
    memset(key, 0, sizeof key);
    for (i = 0; i < 20; i++) {
        int bit = counter_key[i][1];
        key[0][bit / 24][bit % 24 / 6] ^= (uint8_t)((passcode >> counter_key[i][0] & 1) << (bit % 6));
    }
    for (i = 0; i < 16; i++) {
        int bit = data_key[i];
        key[1][bit / 24][bit % 24 / 6] ^= (uint8_t)((passcode >> i & 1) << (bit % 6));
    }
    for (r = 0; r < 4; r++) {
        for (i = 0; i < 256; i++) {
            first[r][i] = 0;
            for (b = 0; b < 4; b++) {
                first[r][i] |= box_out[0][r][b][box_in[0][r][b][i] ^ key[0][r][b]];
            }
        }
    }
    for (w = 0; w < n + 2 && 2 * w + 1 < CHIP_RAM; w++) {
        uint16_t mid = network(order[0][0][w & 0xff] | order[0][1][w >> 8 & 0xff], first);
        const uint8_t* m0 = middle[0][mid & 0xff][0];
        const uint8_t* m1 = middle[1][mid >> 8][0];
        uint16_t in = order[1][0][ram[2 * w + 1]] | order[1][1][ram[2 * w]], out;
        uint8_t hi = (uint8_t)(in >> 8), lo = (uint8_t)in;
        lo ^= round_of(0, hi, key[1], m0, m1);
        hi ^= round_of(1, lo, key[1], m0, m1);
        lo ^= round_of(2, hi, key[1], m0, m1);
        hi ^= round_of(3, lo, key[1], m0, m1);
        out = order[2][0][lo] | order[2][1][hi];
        if (w >= 2) {
            uint16_t word = (uint16_t)((out & 3) | (before & 0xfffc));
            dst[2 * (w - 2)] = (uint8_t)(word >> 8);
            dst[2 * (w - 2) + 1] = (uint8_t)word;
        }
        before = out;
    }
}

void nlaPFSBAccessBank(int mode) {
    (void)mode;
}

int nlaPFSBDecodeRequest(uint32_t chip, const void* src, uint32_t size) {
    (void)chip;
    memset(ram, 0, sizeof ram);
    memcpy(ram, src, size < sizeof ram ? size : sizeof ram);
    return 0;
}

void nlaPFSBDecodeRead(uint32_t chip, void* dst, uint32_t size, uint32_t key) {
    (void)chip;
    decode(dst, size / 2, (uint16_t)key);
}
