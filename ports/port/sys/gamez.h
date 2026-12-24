/* gamez.h  CVSPRO_GAMEZ (not the 3DS): the game's routines timed, each a zone (port/sys/gamez_wrap.c wraps them inside
   each game program, port/game/draw_wrap.c the drawing's two, port/sys/gamez_host.c keeps the times). The work lists'
   routines get a zone a list. */

#ifndef GAMEZ_H
#define GAMEZ_H

#define GAMEZ(X)                                                                                                       \
    X(System_Main) X(load_main) X(sound_vsync) X(key_repeat) X(col_send)                                               \
    X(GameMainMove) X(move_player_work) X(oshi_move) X(hit_ck0) X(scr_move) X(stage_set_move) X(SerifuMove)            \
    X(pl_disp)

#define GAMEZ_ENUM(name) GZH_##name,
enum {
    GZH_SysTrans, GZH_SysTrans2,       /* draw_wrap.c's */
    GZH_FRAME_FN, GZH_VBLANK, GZH_STACK_CLEAR, GZH_FRAME_END,   /* naomi_board.c's own parts of a frame */
    GAMEZ(GAMEZ_ENUM)
    GZH_LISTS = 16,
    GZH_MOVE = 64,                      /* Work_move of each list */
    GZH_TRANS = GZH_MOVE + GZH_LISTS,   /* Work_trans */
    GZH_COUNT = GZH_TRANS + GZH_LISTS
};

void gamez_in(int zone);
void gamez_out(void);
void gamez_frame(int start);    /* naomi_run_frame's start (1) and end (0) */

#endif
