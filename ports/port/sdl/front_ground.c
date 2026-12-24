/*
 * front_ground.c  The setup screens' ground: port/data/art/background.png, fitted to the screen when the port is built
 * (port/tools/art.py c-ground).
 */

#include "front_art.h"
#include "front_ground.h"

void front_background(FRONT_PLOT plot, void* to, int x0, int y0, int w, int h, int ix, int iy) {
    int x, y;
    for (y = 0; y < h; y++) {
        const unsigned char* row = front_ground_rgb + (iy + y) % FRONT_GROUND_H * FRONT_GROUND_W * 3;
        for (x = 0; x < w; x++) {
            const unsigned char* c = row + (ix + x) % FRONT_GROUND_W * 3;
            uint32_t rgb = (uint32_t)c[0] << 16 | (uint32_t)c[1] << 8 | c[2];
            plot(to, x0 + x, y0 + y, rgb, 255);
        }
    }
}

void front_shade(FRONT_PLOT plot, void* to, int x0, int y0, int w, int h) {
    int x, y;
    for (y = y0; y < y0 + h; y++) {
        for (x = x0; x < x0 + w; x++) {
            plot(to, x, y, 0, 200);
        }
    }
}
