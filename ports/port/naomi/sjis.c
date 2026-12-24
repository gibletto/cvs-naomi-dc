/*
 * sjis.c  Shinobi's Shift-JIS conversion, for the games' own fonts: the Dreamcast's and Capcom vs. SNK Pro's arcade's
 */

#include "types.h"

/* a Shift-JIS character's JIS code */
Sint16 syBtFntSjis2Jis(Sint16 sjis) {
    int hi = sjis >> 8 & 0xff, lo = sjis & 0xff;
    if (!(hi & 0x80) || (hi & 0x60) == 0x20 || (hi & 0x60) == 0x40) {
        return 0x2121;      /* no lead byte of a double one: the space */
    }
    hi = (hi - (hi <= 0x9f ? 0x71 : 0xb1)) * 2 + 1;
    if (lo > 0x7f) {
        lo--;
    }
    if (lo >= 0x9e) {
        lo -= 0x7d;
        hi++;
    } else {
        lo -= 0x1f;
    }
    return (Sint16)(hi << 8 | lo);
}
