/*
 * front_art.c  The handhelds' own screens in CvS Pro's look (front_art.h): the game's system font, read once from the
 * player's files, boxes, and its logo.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "naomi_host.h"
#include "front_art.h"
#include "front_logo.h"

/* the system font, the game's file 1: the Dreamcast disc's FONT.BIN, or the same in the arcade's image. A 32-byte
   head, then 256 by 256 ARGB4444, twiddled and upside down: 16 by 16 letters from a space, 16 a row, the upright
   ones in the top six rows and the slanted ones seven rows below */
enum { FONT_BYTES = 0x20020, FONT_IN_IMAGE = 0x80F7E0, CELL = 16, ITALIC_ROWS = 7, SPACE = 6 };
static const uint8_t font_head[8] = { 0, 1, 0, 1, 2, 1, 0, 0 };

static uint8_t* font;                       /* each texel its grey (high 4 bits) and alpha (low 4) */
static uint8_t font_left[96], font_width[96];
static const uint8_t* fallback;
static int fallback_first, fallback_count;

static int font_read(const char* path, long at, uint8_t* buf) {
    FILE* f = fopen(path, "rb");
    size_t n = 0;
    if (f == NULL) {
        return 0;
    }
    if (fseek(f, at, SEEK_SET) == 0) {
        n = fread(buf, 1, FONT_BYTES, f);
    }
    fclose(f);
    return n == FONT_BYTES && memcmp(buf, font_head, sizeof font_head) == 0;
}

static int twiddled(int x, int y) {
    int i, r = 0;
    for (i = 0; i < 8; i++) {
        r |= (y >> i & 1) << (2 * i) | (x >> i & 1) << (2 * i + 1);
    }
    return r;
}

int front_font_from(const uint8_t* file, const char* where) {
    int x, y, i;
    if (font != NULL) {
        return 1;
    }
    if (memcmp(file, font_head, sizeof font_head) != 0 || (font = host_try_malloc(256 * 256)) == NULL) {
        return 0;
    }
    for (y = 0; y < 256; y++) {
        for (x = 0; x < 256; x++) {
            const uint8_t* t = file + 32 + 2 * twiddled(x, 255 - y);
            font[y * 256 + x] = (uint8_t)((t[0] & 0xF0) | t[1] >> 4);     /* ARGB4444's blue (as grey), alpha */
        }
    }
    /* each upright letter's columns in use */
    for (i = 0; i < 96; i++) {
        int x0 = (i & 15) * CELL, y0 = (i >> 4) * CELL, first = CELL, last = -1;
        for (x = 0; x < CELL; x++) {
            for (y = 0; y < CELL; y++) {
                if (font[(y0 + y) * 256 + x0 + x] & 15) {
                    first = x < first ? x : first;
                    last = x;
                }
            }
        }
        font_left[i] = (uint8_t)(last >= 0 ? first : 0);
        font_width[i] = (uint8_t)(last >= 0 ? last - first + 1 : SPACE);
    }
    host_log("font: CvS Pro's, from %s", where);
    return 1;
}

int front_font_load(void) {
    const char* disc = getenv("CVSPRO_DC_DISC");
    const char* arcade = getenv("CVSPRO_ROM");
    char path[1100];
    uint8_t* buf;
    int ok;
    if (font != NULL) {
        return 1;
    }
    if ((buf = host_try_malloc(FONT_BYTES)) == NULL) {
        return 0;
    }
    snprintf(path, sizeof path, "%s/FONT.BIN", disc != NULL ? disc : "disc");
    ok = font_read(path, 0, buf);
#ifdef CVSPRO_ARCADE
    if (!ok && naomi_rom_image_path(arcade != NULL ? arcade : "roms/cvs", path, sizeof path)) {
        ok = font_read(path, FONT_IN_IMAGE, buf);
    }
#else
    (void)arcade;
#endif
    ok = ok && front_font_from(buf, path);
    free(buf);
    return ok;
}
int front_font_ready(void) {
    return font != NULL;
}

void front_font_fallback(const uint8_t* font8x8, int first, int count) {
    fallback = font8x8;
    fallback_first = first;
    fallback_count = count;
}

/* columns left to left + w of a cell, drawn size high: each pixel the mean of 4 by 4 samples of the font */
static void glyph(FRONT_PLOT plot, void* to, int x, int y, int cell_x, int cell_y, int left, int w, uint32_t rgb,
                  int size) {
    int sw = (w * size + CELL - 1) / CELL, i, j, a, b;
    for (j = 0; j < size; j++) {
        for (i = 0; i < sw; i++) {
            int alpha = 0, grey = 0;
            for (b = 0; b < 4; b++) {
                int sy = (j * 4 + b) * CELL / (size * 4);
                for (a = 0; a < 4; a++) {
                    int sx = left + (i * 4 + a) * CELL / (size * 4);
                    uint8_t t;
                    if (sx >= CELL) {
                        continue;
                    }
                    t = font[(cell_y + sy) * 256 + cell_x + sx];
                    alpha += t & 15;
                    grey += (t & 15) * (t >> 4);
                }
            }
            if (alpha > 0) {
                uint32_t c = 0;
                int k;
                for (k = 0; k < 24; k += 8) {
                    c |= (uint32_t)(((rgb >> k & 255) * grey / (alpha * 15)) << k);
                }
                plot(to, x + i, y + j, c, alpha * 255 / (16 * 15));
            }
        }
    }
}

static void fallback_char(FRONT_PLOT plot, void* to, int x, int y, char ch, uint32_t rgb, int scale) {
    int c = (unsigned char)ch - fallback_first, r, b, i, j;
    if (fallback == NULL || c < 0 || c >= fallback_count) {
        return;
    }
    for (r = 0; r < 8; r++) {
        for (b = 0; b < 8; b++) {
            if (fallback[c * 8 + r] & (0x80 >> b)) {
                for (j = 0; j < scale; j++) {
                    for (i = 0; i < scale; i++) {
                        plot(to, x + b * scale + i + 1, y + r * scale + j + 1, 0, 255);
                        plot(to, x + b * scale + i, y + r * scale + j, rgb, 255);
                    }
                }
            }
        }
    }
}

static int fallback_scale(int size) {
    return size >= 16 ? size / 8 : 1;
}

int front_text_width(const char* s, int size) {
    int w = 0;
    for (; *s != 0; s++) {
        int c = (unsigned char)*s - 0x20;
        if (font == NULL) {
            w += 8 * fallback_scale(size);
        } else if (c >= 0 && c < 96) {
            w += (font_width[c] * size + CELL - 1) / CELL;
        }
    }
    return w;
}

void front_text(FRONT_PLOT plot, void* to, int x, int y, const char* s, uint32_t rgb, int size, int italic) {
    for (; *s != 0; s++) {
        int c = (unsigned char)*s - 0x20;
        if (font == NULL) {
            fallback_char(plot, to, x, y + (size - 8 * fallback_scale(size)) / 2, *s, rgb, fallback_scale(size));
            x += 8 * fallback_scale(size);
            continue;
        }
        if (c < 0 || c >= 96) {
            continue;
        }
        if (c != 0) {
            glyph(plot, to, x, y, (c & 15) * CELL, ((c >> 4) + (italic ? ITALIC_ROWS : 0)) * CELL, font_left[c],
                  font_width[c], rgb, size);
        }
        x += (font_width[c] * size + CELL - 1) / CELL;
    }
}

void front_text_centred(FRONT_PLOT plot, void* to, int x, int w, int y, const char* s, uint32_t rgb, int size,
                        int italic) {
    front_text(plot, to, x + (w - front_text_width(s, size)) / 2, y, s, rgb, size, italic);
}

void front_cell(FRONT_PLOT plot, void* to, int x, int y, char ch, uint32_t rgb, int size) {
    int c = (unsigned char)ch - 0x20;
    if (font == NULL) {
        fallback_char(plot, to, x, y, ch, rgb, fallback_scale(size));
    } else if (c > 0 && c < 96) {
        glyph(plot, to, x, y, (c & 15) * CELL, (c >> 4) * CELL, 0, CELL, rgb, size);
    }
}

void front_box(FRONT_PLOT plot, void* to, int x0, int y0, int w, int h, uint32_t fill, uint32_t border, int edge) {
    int x, y;
    for (y = y0; y < y0 + h; y++) {
        for (x = x0; x < x0 + w; x++) {
            int in = x >= x0 + edge && x < x0 + w - edge && y >= y0 + edge && y < y0 + h - edge;
            plot(to, x, y, in ? fill : border, 255);
        }
    }
}

int front_logo_width(int h) {
    return (FRONT_LOGO_W * h + FRONT_LOGO_H / 2) / FRONT_LOGO_H;
}

/* the logo scaled to h high: each pixel the mean of the logo's pixels it covers, 3 by 3 samples */
void front_logo(FRONT_PLOT plot, void* to, int x0, int y0, int h) {
    int w = front_logo_width(h), x, y, a, b;
    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            uint32_t sum[4] = { 0, 0, 0, 0 };
            for (b = 0; b < 3; b++) {
                int sy = (y * 3 + b) * FRONT_LOGO_H / (h * 3);
                for (a = 0; a < 3; a++) {
                    const uint8_t* p = front_logo_rgba + 4 * (sy * FRONT_LOGO_W + (x * 3 + a) * FRONT_LOGO_W / (w * 3));
                    sum[0] += p[0] * p[3];
                    sum[1] += p[1] * p[3];
                    sum[2] += p[2] * p[3];
                    sum[3] += p[3];
                }
            }
            if (sum[3] > 0) {
                plot(to, x0 + x, y0 + y, (sum[0] / sum[3]) << 16 | (sum[1] / sum[3]) << 8 | sum[2] / sum[3], (int)(sum[3] / 9));
            }
        }
    }
}
