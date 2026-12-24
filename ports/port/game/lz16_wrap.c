/* lz16_wrap.c  Linked into each program: its calls to lz_unpack16 go to nl_lz.c's, which can call the game's own */

void __real_lz_unpack16(short* src, unsigned short* dst);
void nl_lz_unpack16(short* src, unsigned short* dst, void (*game)(short*, unsigned short*));

void __wrap_lz_unpack16(short* src, unsigned short* dst) {
    nl_lz_unpack16(src, dst, __real_lz_unpack16);
}
