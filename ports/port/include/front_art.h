/*
 * front_art.h  The handhelds' own screens drawn in CvS Pro's look: its font, read from the player's files, its
 * boxes, and its logo (port/tools/art.py c-logo). Each pixel goes through the front end's
 * plot, which lays rgb on its screen with alpha 0 to 255.
 */
#ifndef FRONT_ART_H
#define FRONT_ART_H

#include <stdint.h>

typedef void (*FRONT_PLOT)(void* to, int x, int y, uint32_t rgb, int alpha);

#define FRONT_YELLOW    0xFFD810u
#define FRONT_BAR_LEFT  0x162A3Eu   /* the bars beside the picture: the ground's blue and gold, dark */
#define FRONT_BAR_RIGHT 0x4A3D18u

int front_font_load(void);          /* 1 when the font is read: the Dreamcast's FONT.BIN, or the arcade image's */
int front_font_from(const uint8_t* file, const char* where);   /* the same from FONT.BIN's bytes (0x20020) */
#define FRONT_FONT_BYTES 0x20020
int front_font_ready(void);

/* text size high (16 the font's own), its top left at x, y; italic the font's slanted letters. Without the font,
   the 8x8 fallback given to front_font_fallback */
void front_text(FRONT_PLOT plot, void* to, int x, int y, const char* s, uint32_t rgb, int size, int italic);
int front_text_width(const char* s, int size);
void front_text_centred(FRONT_PLOT plot, void* to, int x, int w, int y, const char* s, uint32_t rgb, int size, int italic);
/* a letter filling its size-by-size cell, as the game's nlPrintf lays them */
void front_cell(FRONT_PLOT plot, void* to, int x, int y, char c, uint32_t rgb, int size);
void front_font_fallback(const uint8_t* font8x8, int first, int count);    /* rows from the top, bit 7 the left */

/* the handhelds' ground (front_ground.c): the picture's pixels from ix, iy on (repeating) at x, y; and a dark
   panel laid over it, for text */
void front_background(FRONT_PLOT plot, void* to, int x, int y, int w, int h, int ix, int iy);
void front_shade(FRONT_PLOT plot, void* to, int x, int y, int w, int h);
void front_box(FRONT_PLOT plot, void* to, int x, int y, int w, int h, uint32_t fill, uint32_t border, int edge);
void front_logo(FRONT_PLOT plot, void* to, int x, int y, int h);   /* h high; front_logo_width(h) wide */
int front_logo_width(int h);

#endif
