/*
 * open.c  The original Capcom vs. SNK with everything open (unlock = all), linked into its programs. The cartridge
 * opens its hidden fighters, their EX forms, the colours and the pair match by the minutes it has been on, or by a
 * password in its test menu; the discs sell them in the shop, with the hidden stages and options. port/data/open.tsv
 * sends the game's reads here, so what the memory card and the arcade's book-keeping hold is what was really earned.
 */

#include "naomi_host.h"
#include "work.h"
#include "vms.h"

enum {
    USE_ALL = 0x3fff1fff | 0x80008000 | 0x40006000,     /* the fighters open at first, the hidden, and the last three */
    EX_ALL = ~0x40006000,                               /* those three have no EX form */
};

#ifdef TARGET_DC
/* what the shop has sold: everything with unlock = all, but for the free ratios, which change every team's rules */
const VMS_SIDE* open_side(void) {
    static VMS_SIDE all;
    if (!host_unlock) {
        return &vms_work.side0;
    }
    all = vms_work.side0;
    all.use_player[0] = USE_ALL, all.use_player[1] = 1;
    all.ex_player[0] = EX_ALL, all.ex_player[1] = 1;
    all.col_player[0] = -1, all.col_player[1] = 1;
    all.boss_open = all.cap_here_open = all.snk_here_open = all.pair_mode = 1;
    all.secret_stage = 63;
    all.song_test_open = all.option_open = 1;
    return &all;
}
#else
/* after sys_open_init: what the test menu's last password opens */
void open_all(void) {
    if (host_unlock) {
        Sys->open_player[0] = USE_ALL, Sys->open_player[1] = 1;
        Sys->open_player[2] = EX_ALL, Sys->open_player[3] = 1;
        Sys->open_player[4] = Sys->open_player[5] = -1;
        Sys->open_flag[0] = Sys->open_flag[1] = Sys->open_flag[2] = Sys->open_flag[4] = 1;
        Sys->open_level = 7;
    }
}
#endif
