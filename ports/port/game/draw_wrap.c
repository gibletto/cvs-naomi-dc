/* draw_wrap.c  Linked into each game program's relocatable, where ld -r --wrap (CMakeLists) sends the main loop's
   calls to the game's drawing here: SysTrans and SysTrans2 run the frame's draw routines. A frame replayed after a
   rollback isn't shown, so drawing is skipped then (state_resim_nodraw). A few routines change the game too
   (trans_run's): SysTrans goes through its queue in such a frame as well and runs those, up to where they draw
   (port/data/undrawn.tsv).
   CVSPRO_TEST_UNDRAWN=1, a test: no frame is drawn, so that a run's CVSPRO_STATE_LOG against a drawn one's shows
   anything else drawing changes. The routine profilers (CVSPRO_GAMEZ, the 3DS's CVSPRO_PROF_GAMEZ) time them here
   too. */

#include <stdlib.h>

#include "naomi_state.h"
#ifdef CVSPRO_GAMEZ
#include "../sys/gamez.h"
#define IN(zone) gamez_in(GZH_##zone)
#define OUT() gamez_out()
#elif defined(CVSPRO_PROF_GAMEZ)
#include "../ctr/ctr_gamez.h"
#define GZ_SysTrans GZ_SYS_TRANS
#define GZ_SysTrans2 GZ_SYS_TRANS2
#define IN(zone) gamez_in(GZ_##zone)
#define OUT() gamez_out()
#else
#define IN(zone)
#define OUT()
#endif

extern void wipe_move_disp(void);       /* moves list 8's works: the wipes, the Dreamcast's message windows */
extern void st12_disp(void);            /* ends stage 12's demo, and draws nothing */
#ifdef PROGRAM_DC
extern void replay_load_disp(void);     /* counts its picture in */
extern void cmd_list_disp(void);        /* sets the font's letters back */
#endif

int trans_undrawn;              /* SysTrans is going through its queue without drawing */

static int skip = -1, never;

static int drawn(void) {
    if (skip < 0) {
        skip = state_resim_nodraw();
        never = getenv("CVSPRO_TEST_UNDRAWN") != NULL && atoi(getenv("CVSPRO_TEST_UNDRAWN")) != 0;
    }
    return !(never || (board_resim && skip));
}

int trans_run(void (*func)(void)) {
    if (!trans_undrawn || func == wipe_move_disp || func == st12_disp) {
        return 1;
    }
#ifdef PROGRAM_DC
    return func == replay_load_disp || func == cmd_list_disp;
#else
    return 0;
#endif
}

void __real_SysTrans(void);
void __wrap_SysTrans(void) {
    if (drawn()) {
        IN(SysTrans);
        __real_SysTrans();
        OUT();
    } else {
        trans_undrawn = 1;
        __real_SysTrans();
        trans_undrawn = 0;
    }
}

void __real_SysTrans2(void);
void __wrap_SysTrans2(void) {
    if (drawn()) {
        IN(SysTrans2);
        __real_SysTrans2();
        OUT();
    }
}
