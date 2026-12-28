/* The groove select: its two plates with their cursors, words and lights, a set for each side, and its
   clock. */
#include "nl.h"
#include "work.h"
#include "system.h"
#include "hit_work.h"
#include "scene.h"
#include "scr.h"
#include "obj_uv.h"
#include "select.h"

/* a piece of a side's set */
typedef struct {
	Sint32	obj ;	/* 000: its model */
	Sint32	type ;	/* 004: its kind, grv_move's: even alone in the middle, odd beside the other side's */
	Sint32	side ;	/* 008 */
} GRV_PIECE ;

/* a piece's own work: its move aside as the other side joins */
typedef struct {
	Sint8	step ;	/* 000 */
	Sint8	timer ;	/* 001 */
} GRV_LOCAL ;
#define GRV_LW( w )	( ( GRV_LOCAL * )( w )->local_work )

static void grv_move( PLAYER_WORK *w ) ;
static void grv_plate_move( PLAYER_WORK *w ) ;
static void grv_plate_move2( PLAYER_WORK *w ) ;
static void grv_cap_move( PLAYER_WORK *w ) ;
static void grv_cap_move2( PLAYER_WORK *w ) ;
static void grv_snk_move( PLAYER_WORK *w ) ;
static void grv_snk_move2( PLAYER_WORK *w ) ;
static void grv_cap_blink_move( PLAYER_WORK *w ) ;
static void grv_cap_blink_move2( PLAYER_WORK *w ) ;
static void grv_snk_blink_move( PLAYER_WORK *w ) ;
static void grv_snk_blink_move2( PLAYER_WORK *w ) ;
static void grv_cursor_move( PLAYER_WORK *w ) ;
static void grv_cursor_move2( PLAYER_WORK *w ) ;
static void grv_mess_move( PLAYER_WORK *w ) ;
static void grv_mess_move2( PLAYER_WORK *w ) ;
static void grv_time_move( PLAYER_WORK *w ) ;
static void grv_mess_scroll( PLAYER_WORK *w ) ;
static void grv_uv_anm( PLAYER_WORK *w ) ;
static void grv_uv_reset( PLAYER_WORK *w ) ;
static void grv_join_ck( PLAYER_WORK *w ) ;
static void grv_join_move( PLAYER_WORK *w ) ;

/* the pieces, by who chooses: 1P alone, 2P alone, both, and each side as it joins the other */
static const GRV_PIECE grv_1p[11] = {
	{ 19, 0, 0 }, { 22, 2, 0 }, { 23, 4, 0 }, { 26, 6, 0 },
	{ 27, 8, 0 }, { 30, 10, 0 }, { 31, 12, 0 }, { 34, 14, 0 },
	{ 36, 16, 0 }, { 38, 18, 0 }, { 40, 20, 0 },
} ;
static const GRV_PIECE grv_2p[11] = {
	{ 20, 0, 1 }, { 24, 2, 1 }, { 25, 4, 1 }, { 28, 6, 1 },
	{ 29, 8, 1 }, { 32, 10, 1 }, { 33, 12, 1 }, { 35, 14, 1 },
	{ 37, 16, 1 }, { 39, 18, 1 }, { 41, 20, 1 },
} ;
static const GRV_PIECE grv_both[22] = {
	{ 19, 1, 0 }, { 20, 1, 1 }, { 22, 3, 0 }, { 23, 5, 0 },
	{ 24, 3, 1 }, { 25, 5, 1 }, { 26, 7, 0 }, { 27, 9, 0 },
	{ 28, 7, 1 }, { 29, 9, 1 }, { 30, 11, 0 }, { 31, 13, 0 },
	{ 32, 11, 1 }, { 33, 13, 1 }, { 34, 15, 0 }, { 35, 15, 1 },
	{ 36, 17, 0 }, { 37, 17, 1 }, { 38, 19, 0 }, { 39, 19, 1 },
	{ 40, 21, 0 }, { 41, 21, 1 },
} ;
static const GRV_PIECE grv_1p_join[11] = {
	{ 19, 1, 0 }, { 22, 3, 0 }, { 23, 5, 0 }, { 26, 7, 0 },
	{ 27, 9, 0 }, { 30, 11, 0 }, { 31, 13, 0 }, { 34, 15, 0 },
	{ 36, 17, 0 }, { 38, 19, 0 }, { 40, 21, 0 },
} ;
static const GRV_PIECE grv_2p_join[11] = {
	{ 20, 1, 1 }, { 24, 3, 1 }, { 25, 5, 1 }, { 28, 7, 1 },
	{ 29, 9, 1 }, { 32, 11, 1 }, { 33, 13, 1 }, { 35, 15, 1 },
	{ 37, 17, 1 }, { 39, 19, 1 }, { 41, 21, 1 },
} ;
/* the clock's plate and digits */
static const Sint32 grv_time_obj[4] = {
	21, 42, 43, 44,
} ;
/* where the pieces stand: one side alone, and both */
static const VEC3 grv_pos1[2] = {
	{ 0.0f, 0.0f, -8.0f }, { 0.0f, 0.0f, -8.0f },
} ;
static const VEC3 grv_pos2[2] = {
	{ -4.5f, 0.0f, -10.0f }, { 4.5f, 0.0f, -10.0f },
} ;
static const VEC3 grv_time_pos[4] = {
	{ 0.0f, 0.0f, -9.0f }, { -0.7f, 0.0f, -9.0f }, { 0.0f, 0.0f, -9.0f },
	{ 0.7f, 0.0f, -9.0f },
} ;
/* the sixteen pictures of a lit piece, in its texture */
static const Float grv_uv[16][2] = {
	{ 0.0f, 0.0f }, { 0.25f, 0.0f }, { 0.5f, 0.0f }, { 0.75f, 0.0f },
	{ 0.0f, 0.25f }, { 0.25f, 0.25f }, { 0.5f, 0.25f }, { 0.75f, 0.25f },
	{ 0.0f, 0.5f }, { 0.25f, 0.5f }, { 0.5f, 0.5f }, { 0.75f, 0.5f },
	{ 0.0f, 0.75f }, { 0.25f, 0.75f }, { 0.5f, 0.75f }, { 0.75f, 0.75f },
} ;

/* the digits: the model's vertices, and each number's places */
static Sint32 grv_num_vtx[84] = {
	28, 36, 44, 52, 62, 70, 78, 86, 96, 104, 112, 120, 130, 138, 146, 154,
	164, 172, 180, 188, 198, 206, 214, 222, 232, 240, 248, 256, 266, 274, 282, 290,
	300, 308, 316, 324, 334, 342, 350, 358, 368, 376, 384, 392, 402, 410, 418, 426,
	436, 444, 452, 460, 470, 478, 486, 494, 504, 512, 520, 528, 538, 546, 554, 562,
	572, 580, 588, 596, 606, 614, 622, 630, 640, 648, 656, 664, 674, 682, 690, 698,
	708, 716, 724, 732,
} ;
static VEC3 grv_num_pos[10][84] = {
	{
		{ -0.033f, 5.31f, 0.01f }, { -0.033f, 5.17f, 0.01f }, { -0.3366f, 5.31f, 0.01f },
		{ -0.3366f, 5.17f, 0.01f }, { 0.0f, 5.03f, 0.01f }, { 0.0f, 5.03f, 0.01f },
		{ 0.0f, 4.89f, 0.01f }, { 0.0f, 4.89f, 0.01f }, { -0.2508f, 5.24f, 0.01f },
		{ -0.2508f, 5.380001f, 0.01f }, { 0.2508f, 5.24f, 0.01f }, { 0.2508f, 5.380001f, 0.01f },
		{ -0.2508f, 4.96f, 0.01f }, { -0.2508f, 4.96f, 0.01f }, { -0.2508f, 4.82f, 0.01f },
		{ -0.2508f, 4.82f, 0.01f }, { 0.033f, 5.1f, 0.01f }, { 0.3366f, 5.1f, 0.01f },
		{ 0.033f, 4.96f, 0.01f }, { 0.3366f, 4.96f, 0.01f }, { 0.2508f, 5.380001f, 0.01f },
		{ 0.2508f, 5.380001f, 0.01f }, { 0.2508f, 5.24f, 0.01f }, { 0.2508f, 5.24f, 0.01f },
		{ 0.033f, 5.31f, 0.01f }, { 0.3366f, 5.31f, 0.01f }, { 0.033f, 5.17f, 0.01f },
		{ 0.3366f, 5.17f, 0.01f }, { 0.033f, 5.24f, 0.01f }, { 0.3366f, 5.24f, 0.01f },
		{ 0.033f, 5.1f, 0.01f }, { 0.3366f, 5.1f, 0.01f }, { 0.033f, 5.17f, 0.01f },
		{ 0.3366f, 5.17f, 0.01f }, { 0.033f, 5.03f, 0.01f }, { 0.3366f, 5.03f, 0.01f },
		{ 0.0f, 5.24f, 0.01f }, { 0.0f, 5.24f, 0.01f }, { 0.0f, 5.1f, 0.01f },
		{ 0.0f, 5.1f, 0.01f }, { 0.0f, 5.31f, 0.01f }, { 0.0f, 5.31f, 0.01f },
		{ 0.0f, 5.17f, 0.01f }, { 0.0f, 5.17f, 0.01f }, { -0.2508f, 5.380001f, 0.01f },
		{ -0.2508f, 5.380001f, 0.01f }, { -0.2508f, 5.24f, 0.01f }, { -0.2508f, 5.24f, 0.01f },
		{ -0.3366f, 5.24f, 0.01f }, { -0.033f, 5.24f, 0.01f }, { -0.3366f, 5.1f, 0.01f },
		{ -0.033f, 5.1f, 0.01f }, { -0.3366f, 5.03f, 0.01f }, { -0.033f, 5.03f, 0.01f },
		{ -0.3366f, 4.89f, 0.01f }, { -0.033f, 4.89f, 0.01f }, { -0.3366f, 5.17f, 0.01f },
		{ -0.033f, 5.17f, 0.01f }, { -0.3366f, 5.03f, 0.01f }, { -0.033f, 5.03f, 0.01f },
		{ 0.033f, 5.03f, 0.01f }, { 0.3366f, 5.03f, 0.01f }, { 0.033f, 4.89f, 0.01f },
		{ 0.3366f, 4.89f, 0.01f }, { 0.0f, 5.17f, 0.01f }, { 0.0f, 5.17f, 0.01f },
		{ 0.0f, 5.03f, 0.01f }, { 0.0f, 5.03f, 0.01f }, { -0.3366f, 5.1f, 0.01f },
		{ -0.033f, 5.1f, 0.01f }, { -0.3366f, 4.96f, 0.01f }, { -0.033f, 4.96f, 0.01f },
		{ -0.2508f, 4.96f, 0.01f }, { 0.2508f, 4.96f, 0.01f }, { -0.2508f, 4.82f, 0.01f },
		{ 0.2508f, 4.82f, 0.01f }, { 0.0f, 5.1f, 0.01f }, { 0.0f, 4.96f, 0.01f },
		{ 0.0f, 5.1f, 0.01f }, { 0.0f, 4.96f, 0.01f }, { 0.2508f, 4.96f, 0.01f },
		{ 0.2508f, 4.82f, 0.01f }, { 0.2508f, 4.96f, 0.01f }, { 0.2508f, 4.82f, 0.01f },
	},
	{
		{ 0.1386f, 5.31f, 0.01f }, { 0.1386f, 5.17f, 0.01f }, { -0.1386f, 5.31f, 0.01f },
		{ -0.1386f, 5.17f, 0.01f }, { 0.0f, 5.03f, 0.01f }, { 0.0f, 5.03f, 0.01f },
		{ 0.0f, 4.89f, 0.01f }, { 0.0f, 4.89f, 0.01f }, { -0.2508f, 5.24f, 0.01f },
		{ -0.2508f, 5.380001f, 0.01f }, { 0.1386f, 5.24f, 0.01f }, { 0.1386f, 5.380001f, 0.01f },
		{ -0.1386f, 4.96f, 0.01f }, { 0.1386f, 4.96f, 0.01f }, { -0.1386f, 4.82f, 0.01f },
		{ 0.1386f, 4.82f, 0.01f }, { 0.2244f, 5.1f, 0.01f }, { 0.2244f, 5.1f, 0.01f },
		{ 0.2244f, 4.96f, 0.01f }, { 0.2244f, 4.96f, 0.01f }, { 0.2244f, 5.380001f, 0.01f },
		{ 0.2244f, 5.380001f, 0.01f }, { 0.2244f, 5.24f, 0.01f }, { 0.2244f, 5.24f, 0.01f },
		{ 0.2244f, 5.31f, 0.01f }, { 0.2244f, 5.31f, 0.01f }, { 0.2244f, 5.17f, 0.01f },
		{ 0.2244f, 5.17f, 0.01f }, { 0.2244f, 5.24f, 0.01f }, { 0.2244f, 5.24f, 0.01f },
		{ 0.2244f, 5.1f, 0.01f }, { 0.2244f, 5.1f, 0.01f }, { 0.2244f, 5.17f, 0.01f },
		{ 0.2244f, 5.17f, 0.01f }, { 0.2244f, 5.03f, 0.01f }, { 0.2244f, 5.03f, 0.01f },
		{ 0.0f, 5.24f, 0.01f }, { 0.0f, 5.24f, 0.01f }, { 0.0f, 5.1f, 0.01f },
		{ 0.0f, 5.1f, 0.01f }, { 0.0f, 5.31f, 0.01f }, { 0.0f, 5.31f, 0.01f },
		{ 0.0f, 5.17f, 0.01f }, { 0.0f, 5.17f, 0.01f }, { -0.2508f, 5.380001f, 0.01f },
		{ -0.2508f, 5.380001f, 0.01f }, { -0.2508f, 5.24f, 0.01f }, { -0.2508f, 5.24f, 0.01f },
		{ -0.1386f, 5.24f, 0.01f }, { 0.1386f, 5.24f, 0.01f }, { -0.1386f, 5.1f, 0.01f },
		{ 0.1386f, 5.1f, 0.01f }, { -0.1386f, 5.03f, 0.01f }, { 0.1386f, 5.03f, 0.01f },
		{ -0.1386f, 4.89f, 0.01f }, { 0.1386f, 4.89f, 0.01f }, { -0.1386f, 5.17f, 0.01f },
		{ 0.1386f, 5.17f, 0.01f }, { -0.1386f, 5.03f, 0.01f }, { 0.1386f, 5.03f, 0.01f },
		{ 0.2244f, 5.03f, 0.01f }, { 0.2244f, 5.03f, 0.01f }, { 0.2244f, 4.89f, 0.01f },
		{ 0.2244f, 4.89f, 0.01f }, { 0.0f, 5.17f, 0.01f }, { 0.0f, 5.17f, 0.01f },
		{ 0.0f, 5.03f, 0.01f }, { 0.0f, 5.03f, 0.01f }, { -0.1386f, 5.1f, 0.01f },
		{ 0.1386f, 5.1f, 0.01f }, { -0.1386f, 4.96f, 0.01f }, { 0.1386f, 4.96f, 0.01f },
		{ 0.0f, 4.96f, 0.01f }, { 0.0f, 4.96f, 0.01f }, { 0.0f, 4.82f, 0.01f },
		{ 0.0f, 4.82f, 0.01f }, { 0.0f, 5.1f, 0.01f }, { 0.0f, 4.96f, 0.01f },
		{ 0.0f, 5.1f, 0.01f }, { 0.0f, 4.96f, 0.01f }, { 0.2244f, 4.96f, 0.01f },
		{ 0.2244f, 4.82f, 0.01f }, { 0.2244f, 4.96f, 0.01f }, { 0.2244f, 4.82f, 0.01f },
	},
	{
		{ -0.033f, 5.31f, 0.01f }, { -0.033f, 5.17f, 0.01f }, { -0.3366f, 5.31f, 0.01f },
		{ -0.3366f, 5.17f, 0.01f }, { 0.0f, 5.03f, 0.01f }, { 0.0f, 5.03f, 0.01f },
		{ 0.0f, 4.89f, 0.01f }, { 0.0f, 4.89f, 0.01f }, { -0.2508f, 5.24f, 0.01f },
		{ -0.2508f, 5.380001f, 0.01f }, { 0.2508f, 5.24f, 0.01f }, { 0.2508f, 5.380001f, 0.01f },
		{ -0.2508f, 4.96f, 0.01f }, { -0.2508f, 4.96f, 0.01f }, { -0.2508f, 4.82f, 0.01f },
		{ -0.2508f, 4.82f, 0.01f }, { 0.2508f, 5.1f, 0.01f }, { 0.2508f, 5.1f, 0.01f },
		{ 0.2508f, 4.96f, 0.01f }, { 0.2508f, 4.96f, 0.01f }, { 0.2508f, 5.380001f, 0.01f },
		{ 0.2508f, 5.380001f, 0.01f }, { 0.2508f, 5.24f, 0.01f }, { 0.2508f, 5.24f, 0.01f },
		{ 0.033f, 5.31f, 0.01f }, { 0.3366f, 5.31f, 0.01f }, { 0.033f, 5.17f, 0.01f },
		{ 0.3366f, 5.17f, 0.01f }, { 0.033f, 5.24f, 0.01f }, { 0.3366f, 5.24f, 0.01f },
		{ 0.033f, 5.1f, 0.01f }, { 0.3366f, 5.1f, 0.01f }, { 0.2508f, 5.17f, 0.01f },
		{ 0.2508f, 5.17f, 0.01f }, { 0.2508f, 5.03f, 0.01f }, { 0.2508f, 5.03f, 0.01f },
		{ 0.0f, 5.24f, 0.01f }, { 0.0f, 5.24f, 0.01f }, { 0.0f, 5.1f, 0.01f },
		{ 0.0f, 5.1f, 0.01f }, { 0.0f, 5.31f, 0.01f }, { 0.0f, 5.31f, 0.01f },
		{ 0.0f, 5.17f, 0.01f }, { 0.0f, 5.17f, 0.01f }, { -0.2508f, 5.380001f, 0.01f },
		{ -0.2508f, 5.380001f, 0.01f }, { -0.2508f, 5.24f, 0.01f }, { -0.2508f, 5.24f, 0.01f },
		{ -0.2508f, 5.24f, 0.01f }, { -0.2508f, 5.24f, 0.01f }, { -0.2508f, 5.1f, 0.01f },
		{ -0.2508f, 5.1f, 0.01f }, { -0.3366f, 5.03f, 0.01f }, { -0.033f, 5.03f, 0.01f },
		{ -0.3366f, 4.89f, 0.01f }, { -0.033f, 4.89f, 0.01f }, { -0.2508f, 5.17f, 0.01f },
		{ -0.2508f, 5.17f, 0.01f }, { -0.2508f, 5.03f, 0.01f }, { -0.2508f, 5.03f, 0.01f },
		{ 0.2508f, 5.03f, 0.01f }, { 0.2508f, 5.03f, 0.01f }, { 0.2508f, 4.89f, 0.01f },
		{ 0.2508f, 4.89f, 0.01f }, { -0.2508f, 5.17f, 0.01f }, { 0.2508f, 5.17f, 0.01f },
		{ -0.2508f, 5.03f, 0.01f }, { 0.2508f, 5.03f, 0.01f }, { -0.3366f, 5.1f, 0.01f },
		{ -0.033f, 5.1f, 0.01f }, { -0.3366f, 4.96f, 0.01f }, { -0.033f, 4.96f, 0.01f },
		{ -0.3366f, 4.96f, 0.01f }, { 0.3366f, 4.96f, 0.01f }, { -0.3366f, 4.82f, 0.01f },
		{ 0.3366f, 4.82f, 0.01f }, { 0.0f, 5.1f, 0.01f }, { 0.0f, 4.96f, 0.01f },
		{ 0.0f, 5.1f, 0.01f }, { 0.0f, 4.96f, 0.01f }, { 0.2508f, 4.96f, 0.01f },
		{ 0.2508f, 4.82f, 0.01f }, { 0.2508f, 4.96f, 0.01f }, { 0.2508f, 4.82f, 0.01f },
	},
	{
		{ -0.033f, 5.31f, 0.01f }, { -0.033f, 5.17f, 0.01f }, { -0.3366f, 5.31f, 0.01f },
		{ -0.3366f, 5.17f, 0.01f }, { 0.0f, 5.03f, 0.01f }, { 0.0f, 5.03f, 0.01f },
		{ 0.0f, 4.89f, 0.01f }, { 0.0f, 4.89f, 0.01f }, { -0.2508f, 5.24f, 0.01f },
		{ -0.2508f, 5.380001f, 0.01f }, { 0.2508f, 5.24f, 0.01f }, { 0.2508f, 5.380001f, 0.01f },
		{ -0.2508f, 4.96f, 0.01f }, { -0.2508f, 4.96f, 0.01f }, { -0.2508f, 4.82f, 0.01f },
		{ -0.2508f, 4.82f, 0.01f }, { 0.033f, 5.1f, 0.01f }, { 0.3366f, 5.1f, 0.01f },
		{ 0.033f, 4.96f, 0.01f }, { 0.3366f, 4.96f, 0.01f }, { 0.2508f, 5.380001f, 0.01f },
		{ 0.2508f, 5.380001f, 0.01f }, { 0.2508f, 5.24f, 0.01f }, { 0.2508f, 5.24f, 0.01f },
		{ 0.033f, 5.31f, 0.01f }, { 0.3366f, 5.31f, 0.01f }, { 0.033f, 5.17f, 0.01f },
		{ 0.3366f, 5.17f, 0.01f }, { 0.033f, 5.24f, 0.01f }, { 0.3366f, 5.24f, 0.01f },
		{ 0.033f, 5.1f, 0.01f }, { 0.3366f, 5.1f, 0.01f }, { 0.2508f, 5.17f, 0.01f },
		{ 0.2508f, 5.17f, 0.01f }, { 0.2508f, 5.03f, 0.01f }, { 0.2508f, 5.03f, 0.01f },
		{ 0.0f, 5.24f, 0.01f }, { 0.0f, 5.24f, 0.01f }, { 0.0f, 5.1f, 0.01f },
		{ 0.0f, 5.1f, 0.01f }, { 0.0f, 5.31f, 0.01f }, { 0.0f, 5.31f, 0.01f },
		{ 0.0f, 5.17f, 0.01f }, { 0.0f, 5.17f, 0.01f }, { -0.2508f, 5.380001f, 0.01f },
		{ -0.2508f, 5.380001f, 0.01f }, { -0.2508f, 5.24f, 0.01f }, { -0.2508f, 5.24f, 0.01f },
		{ -0.2508f, 5.24f, 0.01f }, { -0.2508f, 5.24f, 0.01f }, { -0.2508f, 5.1f, 0.01f },
		{ -0.2508f, 5.1f, 0.01f }, { -0.3366f, 5.03f, 0.01f }, { -0.033f, 5.03f, 0.01f },
		{ -0.3366f, 4.89f, 0.01f }, { -0.033f, 4.89f, 0.01f }, { -0.2508f, 5.17f, 0.01f },
		{ -0.2508f, 5.17f, 0.01f }, { -0.2508f, 5.03f, 0.01f }, { -0.2508f, 5.03f, 0.01f },
		{ 0.033f, 5.03f, 0.01f }, { 0.3366f, 5.03f, 0.01f }, { 0.033f, 4.89f, 0.01f },
		{ 0.3366f, 4.89f, 0.01f }, { -0.1914f, 5.17f, 0.01f }, { 0.2508f, 5.17f, 0.01f },
		{ -0.1914f, 5.03f, 0.01f }, { 0.2508f, 5.03f, 0.01f }, { -0.2508f, 5.1f, 0.01f },
		{ -0.2508f, 5.1f, 0.01f }, { -0.2508f, 4.96f, 0.01f }, { -0.2508f, 4.96f, 0.01f },
		{ -0.2508f, 4.96f, 0.01f }, { 0.2508f, 4.96f, 0.01f }, { -0.2508f, 4.82f, 0.01f },
		{ 0.2508f, 4.82f, 0.01f }, { 0.0f, 5.1f, 0.01f }, { 0.0f, 4.96f, 0.01f },
		{ 0.0f, 5.1f, 0.01f }, { 0.0f, 4.96f, 0.01f }, { 0.2508f, 4.96f, 0.01f },
		{ 0.2508f, 4.82f, 0.01f }, { 0.2508f, 4.96f, 0.01f }, { 0.2508f, 4.82f, 0.01f },
	},
	{
		{ -0.033f, 5.31f, 0.01f }, { -0.033f, 5.17f, 0.01f }, { -0.3366f, 5.31f, 0.01f },
		{ -0.3366f, 5.17f, 0.01f }, { 0.0f, 5.03f, 0.01f }, { 0.0f, 5.03f, 0.01f },
		{ 0.0f, 4.89f, 0.01f }, { 0.0f, 4.89f, 0.01f }, { 0.0f, 5.24f, 0.01f },
		{ 0.0f, 5.380001f, 0.01f }, { 0.0f, 5.24f, 0.01f }, { 0.0f, 5.380001f, 0.01f },
		{ -0.2244f, 4.96f, 0.01f }, { -0.2244f, 4.96f, 0.01f }, { -0.2244f, 4.82f, 0.01f },
		{ -0.2244f, 4.82f, 0.01f }, { 0.033f, 5.1f, 0.01f }, { 0.3366f, 5.1f, 0.01f },
		{ 0.033f, 4.96f, 0.01f }, { 0.3366f, 4.96f, 0.01f }, { 0.033f, 5.380001f, 0.01f },
		{ 0.3366f, 5.380001f, 0.01f }, { 0.033f, 5.24f, 0.01f }, { 0.3366f, 5.24f, 0.01f },
		{ 0.033f, 5.31f, 0.01f }, { 0.3366f, 5.31f, 0.01f }, { 0.033f, 5.17f, 0.01f },
		{ 0.3366f, 5.17f, 0.01f }, { 0.033f, 5.24f, 0.01f }, { 0.3366f, 5.24f, 0.01f },
		{ 0.033f, 5.1f, 0.01f }, { 0.3366f, 5.1f, 0.01f }, { 0.2244f, 5.17f, 0.01f },
		{ 0.2244f, 5.17f, 0.01f }, { 0.2244f, 5.03f, 0.01f }, { 0.2244f, 5.03f, 0.01f },
		{ 0.0f, 5.24f, 0.01f }, { 0.0f, 5.24f, 0.01f }, { 0.0f, 5.1f, 0.01f },
		{ 0.0f, 5.1f, 0.01f }, { 0.0f, 5.31f, 0.01f }, { 0.0f, 5.31f, 0.01f },
		{ 0.0f, 5.17f, 0.01f }, { 0.0f, 5.17f, 0.01f }, { -0.3366f, 5.380001f, 0.01f },
		{ -0.033f, 5.380001f, 0.01f }, { -0.3366f, 5.24f, 0.01f }, { -0.033f, 5.24f, 0.01f },
		{ -0.3366f, 5.24f, 0.01f }, { -0.033f, 5.24f, 0.01f }, { -0.3366f, 5.1f, 0.01f },
		{ -0.033f, 5.1f, 0.01f }, { -0.2244f, 5.03f, 0.01f }, { -0.2244f, 5.03f, 0.01f },
		{ -0.2244f, 4.89f, 0.01f }, { -0.2244f, 4.89f, 0.01f }, { -0.2244f, 5.17f, 0.01f },
		{ -0.2244f, 5.17f, 0.01f }, { -0.2244f, 5.03f, 0.01f }, { -0.2244f, 5.03f, 0.01f },
		{ 0.033f, 5.03f, 0.01f }, { 0.3366f, 5.03f, 0.01f }, { 0.033f, 4.89f, 0.01f },
		{ 0.3366f, 4.89f, 0.01f }, { -0.3366f, 5.17f, 0.01f }, { 0.3366f, 5.17f, 0.01f },
		{ -0.3366f, 5.03f, 0.01f }, { 0.3366f, 5.03f, 0.01f }, { -0.2244f, 5.1f, 0.01f },
		{ -0.2244f, 5.1f, 0.01f }, { -0.2244f, 4.96f, 0.01f }, { -0.2244f, 4.96f, 0.01f },
		{ 0.0f, 4.96f, 0.01f }, { 0.0f, 4.96f, 0.01f }, { 0.0f, 4.82f, 0.01f },
		{ 0.0f, 4.82f, 0.01f }, { 0.0f, 5.1f, 0.01f }, { 0.0f, 4.96f, 0.01f },
		{ 0.0f, 5.1f, 0.01f }, { 0.0f, 4.96f, 0.01f }, { 0.3366f, 4.96f, 0.01f },
		{ 0.3366f, 4.82f, 0.01f }, { 0.033f, 4.96f, 0.01f }, { 0.033f, 4.82f, 0.01f },
	},
	{
		{ -0.033f, 5.31f, 0.01f }, { -0.033f, 5.17f, 0.01f }, { -0.3366f, 5.31f, 0.01f },
		{ -0.3366f, 5.17f, 0.01f }, { 0.0f, 5.03f, 0.01f }, { 0.0f, 5.03f, 0.01f },
		{ 0.0f, 4.89f, 0.01f }, { 0.0f, 4.89f, 0.01f }, { -0.3366f, 5.24f, 0.01f },
		{ -0.3366f, 5.380001f, 0.01f }, { 0.3366f, 5.24f, 0.01f }, { 0.3366f, 5.380001f, 0.01f },
		{ -0.2508f, 4.96f, 0.01f }, { -0.2508f, 4.96f, 0.01f }, { -0.2508f, 4.82f, 0.01f },
		{ -0.2508f, 4.82f, 0.01f }, { 0.033f, 5.1f, 0.01f }, { 0.3366f, 5.1f, 0.01f },
		{ 0.033f, 4.96f, 0.01f }, { 0.3366f, 4.96f, 0.01f }, { 0.2508f, 5.380001f, 0.01f },
		{ 0.2508f, 5.380001f, 0.01f }, { 0.2508f, 5.24f, 0.01f }, { 0.2508f, 5.24f, 0.01f },
		{ 0.2508f, 5.31f, 0.01f }, { 0.2508f, 5.31f, 0.01f }, { 0.2508f, 5.17f, 0.01f },
		{ 0.2508f, 5.17f, 0.01f }, { 0.2508f, 5.24f, 0.01f }, { 0.2508f, 5.24f, 0.01f },
		{ 0.2508f, 5.1f, 0.01f }, { 0.2508f, 5.1f, 0.01f }, { 0.2508f, 5.17f, 0.01f },
		{ 0.2508f, 5.17f, 0.01f }, { 0.2508f, 5.03f, 0.01f }, { 0.2508f, 5.03f, 0.01f },
		{ 0.0f, 5.24f, 0.01f }, { 0.0f, 5.24f, 0.01f }, { 0.0f, 5.1f, 0.01f },
		{ 0.0f, 5.1f, 0.01f }, { 0.0f, 5.31f, 0.01f }, { 0.0f, 5.31f, 0.01f },
		{ 0.0f, 5.17f, 0.01f }, { 0.0f, 5.17f, 0.01f }, { -0.2508f, 5.380001f, 0.01f },
		{ -0.2508f, 5.380001f, 0.01f }, { -0.2508f, 5.24f, 0.01f }, { -0.2508f, 5.24f, 0.01f },
		{ -0.3366f, 5.24f, 0.01f }, { -0.033f, 5.24f, 0.01f }, { -0.3366f, 5.1f, 0.01f },
		{ -0.033f, 5.1f, 0.01f }, { -0.3366f, 5.03f, 0.01f }, { -0.033f, 5.03f, 0.01f },
		{ -0.3366f, 4.89f, 0.01f }, { -0.033f, 4.89f, 0.01f }, { -0.2508f, 5.17f, 0.01f },
		{ -0.2508f, 5.17f, 0.01f }, { -0.2508f, 5.03f, 0.01f }, { -0.2508f, 5.03f, 0.01f },
		{ 0.033f, 5.03f, 0.01f }, { 0.3366f, 5.03f, 0.01f }, { 0.033f, 4.89f, 0.01f },
		{ 0.3366f, 4.89f, 0.01f }, { -0.3366f, 5.17f, 0.01f }, { 0.2508f, 5.17f, 0.01f },
		{ -0.3366f, 5.03f, 0.01f }, { 0.2508f, 5.03f, 0.01f }, { -0.2508f, 5.1f, 0.01f },
		{ -0.2508f, 5.1f, 0.01f }, { -0.2508f, 4.96f, 0.01f }, { -0.2508f, 4.96f, 0.01f },
		{ -0.2508f, 4.96f, 0.01f }, { 0.2508f, 4.96f, 0.01f }, { -0.2508f, 4.82f, 0.01f },
		{ 0.2508f, 4.82f, 0.01f }, { 0.0f, 5.1f, 0.01f }, { 0.0f, 4.96f, 0.01f },
		{ 0.0f, 5.1f, 0.01f }, { 0.0f, 4.96f, 0.01f }, { 0.2508f, 4.96f, 0.01f },
		{ 0.2508f, 4.82f, 0.01f }, { 0.2508f, 4.96f, 0.01f }, { 0.2508f, 4.82f, 0.01f },
	},
	{
		{ -0.033f, 5.31f, 0.01f }, { -0.033f, 5.17f, 0.01f }, { -0.3366f, 5.31f, 0.01f },
		{ -0.3366f, 5.17f, 0.01f }, { 0.0f, 5.03f, 0.01f }, { 0.0f, 5.03f, 0.01f },
		{ 0.0f, 4.89f, 0.01f }, { 0.0f, 4.89f, 0.01f }, { -0.2508f, 5.24f, 0.01f },
		{ -0.2508f, 5.380001f, 0.01f }, { 0.2508f, 5.24f, 0.01f }, { 0.2508f, 5.380001f, 0.01f },
		{ -0.2508f, 4.96f, 0.01f }, { -0.2508f, 4.96f, 0.01f }, { -0.2508f, 4.82f, 0.01f },
		{ -0.2508f, 4.82f, 0.01f }, { 0.033f, 5.1f, 0.01f }, { 0.3366f, 5.1f, 0.01f },
		{ 0.033f, 4.96f, 0.01f }, { 0.3366f, 4.96f, 0.01f }, { 0.2508f, 5.380001f, 0.01f },
		{ 0.2508f, 5.380001f, 0.01f }, { 0.2508f, 5.24f, 0.01f }, { 0.2508f, 5.24f, 0.01f },
		{ 0.033f, 5.31f, 0.01f }, { 0.3366f, 5.31f, 0.01f }, { 0.033f, 5.17f, 0.01f },
		{ 0.3366f, 5.17f, 0.01f }, { 0.2508f, 5.24f, 0.01f }, { 0.2508f, 5.24f, 0.01f },
		{ 0.2508f, 5.1f, 0.01f }, { 0.2508f, 5.1f, 0.01f }, { 0.2508f, 5.17f, 0.01f },
		{ 0.2508f, 5.17f, 0.01f }, { 0.2508f, 5.03f, 0.01f }, { 0.2508f, 5.03f, 0.01f },
		{ 0.0f, 5.24f, 0.01f }, { 0.0f, 5.24f, 0.01f }, { 0.0f, 5.1f, 0.01f },
		{ 0.0f, 5.1f, 0.01f }, { 0.0f, 5.31f, 0.01f }, { 0.0f, 5.31f, 0.01f },
		{ 0.0f, 5.17f, 0.01f }, { 0.0f, 5.17f, 0.01f }, { -0.2508f, 5.380001f, 0.01f },
		{ -0.2508f, 5.380001f, 0.01f }, { -0.2508f, 5.24f, 0.01f }, { -0.2508f, 5.24f, 0.01f },
		{ -0.3366f, 5.24f, 0.01f }, { -0.033f, 5.24f, 0.01f }, { -0.3366f, 5.1f, 0.01f },
		{ -0.033f, 5.1f, 0.01f }, { -0.3366f, 5.03f, 0.01f }, { -0.033f, 5.03f, 0.01f },
		{ -0.3366f, 4.89f, 0.01f }, { -0.033f, 4.89f, 0.01f }, { -0.2508f, 5.17f, 0.01f },
		{ -0.2508f, 5.17f, 0.01f }, { -0.2508f, 5.03f, 0.01f }, { -0.2508f, 5.03f, 0.01f },
		{ 0.033f, 5.03f, 0.01f }, { 0.3366f, 5.03f, 0.01f }, { 0.033f, 4.89f, 0.01f },
		{ 0.3366f, 4.89f, 0.01f }, { -0.3366f, 5.17f, 0.01f }, { 0.2508f, 5.17f, 0.01f },
		{ -0.3366f, 5.03f, 0.01f }, { 0.2508f, 5.03f, 0.01f }, { -0.3366f, 5.1f, 0.01f },
		{ -0.033f, 5.1f, 0.01f }, { -0.3366f, 4.96f, 0.01f }, { -0.033f, 4.96f, 0.01f },
		{ -0.2508f, 4.96f, 0.01f }, { 0.2508f, 4.96f, 0.01f }, { -0.2508f, 4.82f, 0.01f },
		{ 0.2508f, 4.82f, 0.01f }, { 0.0f, 5.1f, 0.01f }, { 0.0f, 4.96f, 0.01f },
		{ 0.0f, 5.1f, 0.01f }, { 0.0f, 4.96f, 0.01f }, { 0.2508f, 4.96f, 0.01f },
		{ 0.2508f, 4.82f, 0.01f }, { 0.2508f, 4.96f, 0.01f }, { 0.2508f, 4.82f, 0.01f },
	},
	{
		{ -0.2244f, 5.31f, 0.01f }, { -0.2244f, 5.17f, 0.01f }, { -0.2244f, 5.31f, 0.01f },
		{ -0.2244f, 5.17f, 0.01f }, { 0.0f, 5.03f, 0.01f }, { 0.0f, 5.03f, 0.01f },
		{ 0.0f, 4.89f, 0.01f }, { 0.0f, 4.89f, 0.01f }, { -0.3366f, 5.24f, 0.01f },
		{ -0.3366f, 5.380001f, 0.01f }, { 0.3366f, 5.24f, 0.01f }, { 0.3366f, 5.380001f, 0.01f },
		{ -0.2244f, 4.96f, 0.01f }, { -0.2244f, 4.96f, 0.01f }, { -0.2244f, 4.82f, 0.01f },
		{ -0.2244f, 4.82f, 0.01f }, { 0.033f, 5.1f, 0.01f }, { 0.3366f, 5.1f, 0.01f },
		{ 0.033f, 4.96f, 0.01f }, { 0.3366f, 4.96f, 0.01f }, { 0.2244f, 5.380001f, 0.01f },
		{ 0.2244f, 5.380001f, 0.01f }, { 0.2244f, 5.24f, 0.01f }, { 0.2244f, 5.24f, 0.01f },
		{ 0.033f, 5.31f, 0.01f }, { 0.3366f, 5.31f, 0.01f }, { 0.033f, 5.17f, 0.01f },
		{ 0.3366f, 5.17f, 0.01f }, { 0.033f, 5.24f, 0.01f }, { 0.3366f, 5.24f, 0.01f },
		{ 0.033f, 5.1f, 0.01f }, { 0.3366f, 5.1f, 0.01f }, { 0.033f, 5.17f, 0.01f },
		{ 0.3366f, 5.17f, 0.01f }, { 0.033f, 5.03f, 0.01f }, { 0.3366f, 5.03f, 0.01f },
		{ 0.0f, 5.24f, 0.01f }, { 0.0f, 5.24f, 0.01f }, { 0.0f, 5.1f, 0.01f },
		{ 0.0f, 5.1f, 0.01f }, { 0.0f, 5.31f, 0.01f }, { 0.0f, 5.31f, 0.01f },
		{ 0.0f, 5.17f, 0.01f }, { 0.0f, 5.17f, 0.01f }, { -0.2244f, 5.380001f, 0.01f },
		{ -0.2244f, 5.380001f, 0.01f }, { -0.2244f, 5.24f, 0.01f }, { -0.2244f, 5.24f, 0.01f },
		{ -0.2244f, 5.24f, 0.01f }, { -0.2244f, 5.24f, 0.01f }, { -0.2244f, 5.1f, 0.01f },
		{ -0.2244f, 5.1f, 0.01f }, { -0.2244f, 5.03f, 0.01f }, { -0.2244f, 5.03f, 0.01f },
		{ -0.2244f, 4.89f, 0.01f }, { -0.2244f, 4.89f, 0.01f }, { -0.2244f, 5.17f, 0.01f },
		{ -0.2244f, 5.17f, 0.01f }, { -0.2244f, 5.03f, 0.01f }, { -0.2244f, 5.03f, 0.01f },
		{ 0.033f, 5.03f, 0.01f }, { 0.3366f, 5.03f, 0.01f }, { 0.033f, 4.89f, 0.01f },
		{ 0.3366f, 4.89f, 0.01f }, { 0.0f, 5.17f, 0.01f }, { 0.0f, 5.17f, 0.01f },
		{ 0.0f, 5.03f, 0.01f }, { 0.0f, 5.03f, 0.01f }, { -0.2244f, 5.1f, 0.01f },
		{ -0.2244f, 5.1f, 0.01f }, { -0.2244f, 4.96f, 0.01f }, { -0.2244f, 4.96f, 0.01f },
		{ 0.0f, 4.96f, 0.01f }, { 0.0f, 4.96f, 0.01f }, { 0.0f, 4.82f, 0.01f },
		{ 0.0f, 4.82f, 0.01f }, { 0.0f, 5.1f, 0.01f }, { 0.0f, 4.96f, 0.01f },
		{ 0.0f, 5.1f, 0.01f }, { 0.0f, 4.96f, 0.01f }, { 0.3366f, 4.96f, 0.01f },
		{ 0.3366f, 4.82f, 0.01f }, { 0.033f, 4.96f, 0.01f }, { 0.033f, 4.82f, 0.01f },
	},
	{
		{ -0.033f, 5.31f, 0.01f }, { -0.033f, 5.17f, 0.01f }, { -0.3366f, 5.31f, 0.01f },
		{ -0.3366f, 5.17f, 0.01f }, { 0.0f, 5.03f, 0.01f }, { 0.0f, 5.03f, 0.01f },
		{ 0.0f, 4.89f, 0.01f }, { 0.0f, 4.89f, 0.01f }, { -0.2508f, 5.24f, 0.01f },
		{ -0.2508f, 5.380001f, 0.01f }, { 0.2508f, 5.24f, 0.01f }, { 0.2508f, 5.380001f, 0.01f },
		{ -0.2508f, 4.96f, 0.01f }, { -0.2508f, 4.96f, 0.01f }, { -0.2508f, 4.82f, 0.01f },
		{ -0.2508f, 4.82f, 0.01f }, { 0.033f, 5.1f, 0.01f }, { 0.3366f, 5.1f, 0.01f },
		{ 0.033f, 4.96f, 0.01f }, { 0.3366f, 4.96f, 0.01f }, { 0.2508f, 5.380001f, 0.01f },
		{ 0.2508f, 5.380001f, 0.01f }, { 0.2508f, 5.24f, 0.01f }, { 0.2508f, 5.24f, 0.01f },
		{ 0.033f, 5.31f, 0.01f }, { 0.3366f, 5.31f, 0.01f }, { 0.033f, 5.17f, 0.01f },
		{ 0.3366f, 5.17f, 0.01f }, { 0.033f, 5.24f, 0.01f }, { 0.3366f, 5.24f, 0.01f },
		{ 0.033f, 5.1f, 0.01f }, { 0.3366f, 5.1f, 0.01f }, { 0.2508f, 5.17f, 0.01f },
		{ 0.2508f, 5.17f, 0.01f }, { 0.2508f, 5.03f, 0.01f }, { 0.2508f, 5.03f, 0.01f },
		{ 0.0f, 5.24f, 0.01f }, { 0.0f, 5.24f, 0.01f }, { 0.0f, 5.1f, 0.01f },
		{ 0.0f, 5.1f, 0.01f }, { 0.0f, 5.31f, 0.01f }, { 0.0f, 5.31f, 0.01f },
		{ 0.0f, 5.17f, 0.01f }, { 0.0f, 5.17f, 0.01f }, { -0.2508f, 5.380001f, 0.01f },
		{ -0.2508f, 5.380001f, 0.01f }, { -0.2508f, 5.24f, 0.01f }, { -0.2508f, 5.24f, 0.01f },
		{ -0.3366f, 5.24f, 0.01f }, { -0.033f, 5.24f, 0.01f }, { -0.3366f, 5.1f, 0.01f },
		{ -0.033f, 5.1f, 0.01f }, { -0.3366f, 5.03f, 0.01f }, { -0.033f, 5.03f, 0.01f },
		{ -0.3366f, 4.89f, 0.01f }, { -0.033f, 4.89f, 0.01f }, { -0.2508f, 5.17f, 0.01f },
		{ -0.2508f, 5.17f, 0.01f }, { -0.2508f, 5.03f, 0.01f }, { -0.2508f, 5.03f, 0.01f },
		{ 0.033f, 5.03f, 0.01f }, { 0.3366f, 5.03f, 0.01f }, { 0.033f, 4.89f, 0.01f },
		{ 0.3366f, 4.89f, 0.01f }, { -0.2508f, 5.17f, 0.01f }, { 0.2508f, 5.17f, 0.01f },
		{ -0.2508f, 5.03f, 0.01f }, { 0.2508f, 5.03f, 0.01f }, { -0.3366f, 5.1f, 0.01f },
		{ -0.033f, 5.1f, 0.01f }, { -0.3366f, 4.96f, 0.01f }, { -0.033f, 4.96f, 0.01f },
		{ -0.2508f, 4.96f, 0.01f }, { 0.2508f, 4.96f, 0.01f }, { -0.2508f, 4.82f, 0.01f },
		{ 0.2508f, 4.82f, 0.01f }, { 0.0f, 5.1f, 0.01f }, { 0.0f, 4.96f, 0.01f },
		{ 0.0f, 5.1f, 0.01f }, { 0.0f, 4.96f, 0.01f }, { 0.2508f, 4.96f, 0.01f },
		{ 0.2508f, 4.82f, 0.01f }, { 0.2508f, 4.96f, 0.01f }, { 0.2508f, 4.82f, 0.01f },
	},
	{
		{ -0.033f, 5.31f, 0.01f }, { -0.033f, 5.17f, 0.01f }, { -0.3366f, 5.31f, 0.01f },
		{ -0.3366f, 5.17f, 0.01f }, { 0.0f, 5.03f, 0.01f }, { 0.0f, 5.03f, 0.01f },
		{ 0.0f, 4.89f, 0.01f }, { 0.0f, 4.89f, 0.01f }, { -0.2508f, 5.24f, 0.01f },
		{ -0.2508f, 5.380001f, 0.01f }, { 0.2508f, 5.24f, 0.01f }, { 0.2508f, 5.380001f, 0.01f },
		{ -0.2508f, 4.96f, 0.01f }, { -0.2508f, 4.96f, 0.01f }, { -0.2508f, 4.82f, 0.01f },
		{ -0.2508f, 4.82f, 0.01f }, { 0.033f, 5.1f, 0.01f }, { 0.3366f, 5.1f, 0.01f },
		{ 0.033f, 4.96f, 0.01f }, { 0.3366f, 4.96f, 0.01f }, { 0.2508f, 5.380001f, 0.01f },
		{ 0.2508f, 5.380001f, 0.01f }, { 0.2508f, 5.24f, 0.01f }, { 0.2508f, 5.24f, 0.01f },
		{ 0.033f, 5.31f, 0.01f }, { 0.3366f, 5.31f, 0.01f }, { 0.033f, 5.17f, 0.01f },
		{ 0.3366f, 5.17f, 0.01f }, { 0.033f, 5.24f, 0.01f }, { 0.3366f, 5.24f, 0.01f },
		{ 0.033f, 5.1f, 0.01f }, { 0.3366f, 5.1f, 0.01f }, { 0.2508f, 5.17f, 0.01f },
		{ 0.2508f, 5.17f, 0.01f }, { 0.2508f, 5.03f, 0.01f }, { 0.2508f, 5.03f, 0.01f },
		{ 0.0f, 5.24f, 0.01f }, { 0.0f, 5.24f, 0.01f }, { 0.0f, 5.1f, 0.01f },
		{ 0.0f, 5.1f, 0.01f }, { 0.0f, 5.31f, 0.01f }, { 0.0f, 5.31f, 0.01f },
		{ 0.0f, 5.17f, 0.01f }, { 0.0f, 5.17f, 0.01f }, { -0.2508f, 5.380001f, 0.01f },
		{ -0.2508f, 5.380001f, 0.01f }, { -0.2508f, 5.24f, 0.01f }, { -0.2508f, 5.24f, 0.01f },
		{ -0.3366f, 5.24f, 0.01f }, { -0.033f, 5.24f, 0.01f }, { -0.3366f, 5.1f, 0.01f },
		{ -0.033f, 5.1f, 0.01f }, { -0.3366f, 5.03f, 0.01f }, { -0.033f, 5.03f, 0.01f },
		{ -0.3366f, 4.89f, 0.01f }, { -0.033f, 4.89f, 0.01f }, { -0.2508f, 5.17f, 0.01f },
		{ -0.2508f, 5.17f, 0.01f }, { -0.2508f, 5.03f, 0.01f }, { -0.2508f, 5.03f, 0.01f },
		{ 0.033f, 5.03f, 0.01f }, { 0.3366f, 5.03f, 0.01f }, { 0.033f, 4.89f, 0.01f },
		{ 0.3366f, 4.89f, 0.01f }, { -0.2508f, 5.17f, 0.01f }, { 0.3366f, 5.17f, 0.01f },
		{ -0.2508f, 5.03f, 0.01f }, { 0.3366f, 5.03f, 0.01f }, { -0.2508f, 5.1f, 0.01f },
		{ -0.2508f, 5.1f, 0.01f }, { -0.2508f, 4.96f, 0.01f }, { -0.2508f, 4.96f, 0.01f },
		{ -0.2508f, 4.96f, 0.01f }, { 0.2508f, 4.96f, 0.01f }, { -0.2508f, 4.82f, 0.01f },
		{ 0.2508f, 4.82f, 0.01f }, { 0.0f, 5.1f, 0.01f }, { 0.0f, 4.96f, 0.01f },
		{ 0.0f, 5.1f, 0.01f }, { 0.0f, 4.96f, 0.01f }, { 0.2508f, 4.96f, 0.01f },
		{ 0.2508f, 4.82f, 0.01f }, { 0.2508f, 4.96f, 0.01f }, { 0.2508f, 4.82f, 0.01f },
	},
} ;

/* the pieces a choice of sides needs */
void grv_cursor_set( int sides )
{
	PLAYER_WORK *w ;
	const GRV_PIECE *tbl ;
	int i, cnt ;

	switch( sides ){
	case 1 :
		tbl = grv_1p ;
		cnt = 11 ;
		break ;
	case 2 :
		tbl = grv_2p ;
		cnt = 11 ;
		break ;
	case 3 :
		tbl = grv_both ;
		cnt = 22 ;
		break ;
	case 4 :
		tbl = grv_1p_join ;
		cnt = 11 ;
		break ;
	case 5 :
		tbl = grv_2p_join ;
		cnt = 11 ;
		break ;
	default :
		return ;
	}
	for( i = 0 ; i < cnt ; i ++ ){
		if( ( w = Pull_work( 0, 4, 0 ) ) == 0 ) return ;
		w->jmp_addr = grv_move ;
		w->id = i ;
		if( tbl[i].obj == 40 || tbl[i].obj == 41 ){	/* the words are another model outside Japan */
			if( Sys->country_flag != 0 ) w->obj = *( scene_head->obj + tbl[i].obj + 5 ) ;
			else w->obj = scene_head->obj[tbl[i].obj] ;
		} else w->obj = scene_head->obj[tbl[i].obj] ;
		w->type = tbl[i].type ;
		w->pl_no = tbl[i].side ;
		w->type0 = sides ;
		w->dir = Sys->sanka_flag ;
		w->draw_type = 1 ;
		w->disp_flag = 0 ;
		w->trans_type = 0x109 ;
		w->local_work[0] = 0 ;
		w->local_work[1] = 0 ;
	}
}

/* and the clock */
void grv_ef_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 4 ; i ++ ){
		if( ( w = Pull_work( 0, 4, 0 ) ) == 0 ) break ;
		w->jmp_addr = grv_time_move ;
		w->id = i ;
		w->obj = scene_head->obj[grv_time_obj[i]] ;
		w->draw_type = 1 ;
		w->disp_flag = 0 ;
		w->trans_type = 0x109 ;
		w->local_work[0] = 0 ;
		w->local_work[1] = 0 ;
	}
}

/* each piece by its kind */
static void grv_move( PLAYER_WORK *w )
{
	switch( w->type ){
	case 0 :
		grv_plate_move( w ) ;
		grv_join_ck( w ) ;
		break ;
	case 1 :
		grv_plate_move2( w ) ;
		break ;
	case 2 :
		grv_cap_move( w ) ;
		if( w->be_flag ) grv_uv_anm( w ) ;
		grv_join_ck( w ) ;
		break ;
	case 3 :
		grv_cap_move2( w ) ;
		if( w->be_flag ) grv_uv_anm( w ) ;
		break ;
	case 4 :
		grv_snk_move( w ) ;
		if( w->be_flag ) grv_uv_anm( w ) ;
		grv_join_ck( w ) ;
		break ;
	case 5 :
		grv_snk_move2( w ) ;
		if( w->be_flag ) grv_uv_anm( w ) ;
		break ;
	case 6 :
		grv_cap_move( w ) ;
		grv_join_ck( w ) ;
		break ;
	case 7 :
		grv_cap_move2( w ) ;
		break ;
	case 8 :
		grv_snk_move( w ) ;
		grv_join_ck( w ) ;
		break ;
	case 9 :
		grv_snk_move2( w ) ;
		break ;
	case 10 :
		grv_cap_blink_move( w ) ;
		grv_join_ck( w ) ;
		break ;
	case 11 :
		grv_cap_blink_move2( w ) ;
		break ;
	case 12 :
		grv_snk_blink_move( w ) ;
		grv_join_ck( w ) ;
		break ;
	case 13 :
		grv_snk_blink_move2( w ) ;
		break ;
	case 14 :
		grv_plate_move( w ) ;
		if( w->be_flag ) obj_uv_scroll( w->obj, -0.05f, 0.0f ) ;
		grv_join_ck( w ) ;
		break ;
	case 15 :
		grv_plate_move2( w ) ;
		if( w->be_flag ) obj_uv_scroll( w->obj, -0.05f, 0.0f ) ;
		break ;
	case 16 :
		grv_cursor_move( w ) ;
		grv_join_ck( w ) ;
		break ;
	case 17 :
		grv_cursor_move2( w ) ;
		break ;
	case 18 :
		grv_mess_move( w ) ;
		grv_join_ck( w ) ;
		break ;
	case 19 :
		grv_mess_move2( w ) ;
		break ;
	case 20 :
		grv_mess_move( w ) ;
		if( w->be_flag ) grv_mess_scroll( w ) ;
		grv_join_ck( w ) ;
		break ;
	case 21 :
		grv_mess_move2( w ) ;
		if( w->be_flag ) grv_mess_scroll( w ) ;
		break ;
	}
}

/* a plain piece: grv_NAME_move alone in the middle, move2 at its side */
static void grv_plate_move( PLAYER_WORK *w )
{
	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->be_flag = 1 ;
		w->pos = grv_pos1[w->pl_no] ;
		w->pos.z -= 2.0f ;
		w->rot[0] = DEG_ANG( 90.0f ) ;
		w->rot[1] = 0 ;
		w->draw_type |= 2 ;
		w->timer0 = 16 ;
		return ;
	}
	switch( w->routine_1 ){
	case 0 :	/* it swings up into place */
		if( -- w->timer0 <= 0 ){
			w->routine_1 ++ ;
			w->rot[0] = 0 ;
			w->pos.z = grv_pos1[w->pl_no].z ;
			w->draw_type &= ~2 ;
		} else {
			w->rot[0] += DEG_ANG( -5.625f ) ;
			w->pos.z += 0.125f ;
		}
		break ;
	case 1 :	/* until its side has chosen */
		if( ( Sys->groove_busy & 1 << w->pl_no ) == 0 ){
			w->routine_1 ++ ;
			w->timer0 = 30 ;
		}
		break ;
	case 2 :
		if( -- w->timer0 <= 0 ){
			w->routine_1 ++ ;
			w->rot[0] = 0 ;
			w->draw_type |= 2 ;
			w->timer0 = 16 ;
		}
		break ;
	case 3 :	/* and it swings away */
		if( -- w->timer0 <= 0 ){
			w->routine_1 ++ ;
			w->rot[0] = -90 ;
			w->be_flag = w->disp_flag = 0 ;
		} else {
			w->rot[0] += DEG_ANG( -5.625f ) ;
		}
		break ;
	case 4 :
		Push_work( w ) ;
		return ;
	}
}

static void grv_plate_move2( PLAYER_WORK *w )
{
	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->be_flag = 1 ;
		w->pos = grv_pos2[w->pl_no] ;
		w->pos.z -= 2.0f ;
		w->rot[0] = DEG_ANG( 90.0f ) ;
		w->rot[1] = 0 ;
		w->draw_type |= 6 ;
		w->timer0 = 16 ;
		return ;
	}
	switch( w->routine_1 ){
	case 0 :	/* it swings up into place */
		if( -- w->timer0 <= 0 ){
			w->routine_1 ++ ;
			w->rot[0] = 0 ;
			w->pos.z = grv_pos2[w->pl_no].z ;
			if( w->pl_no == 0 ) w->rot[1] = DEG_ANG( 10.0f ) ;
			else w->rot[1] = DEG_ANG( -10.0f ) ;
			w->draw_type &= ~2 ;
		} else {
			w->rot[0] += DEG_ANG( -5.625f ) ;
			if( w->pl_no == 0 ) w->rot[1] += DEG_ANG( 0.625f ) ;
			else w->rot[1] -= DEG_ANG( 0.625f ) ;
			w->pos.z += 0.125f ;
		}
		break ;
	case 1 :	/* until its side has chosen */
		if( ( Sys->groove_busy & 1 << w->pl_no ) == 0 ){
			w->routine_1 ++ ;
			w->timer0 = 30 ;
		}
		break ;
	case 2 :
		if( -- w->timer0 <= 0 ){
			w->routine_1 ++ ;
			w->rot[0] = 0 ;
			w->draw_type |= 2 ;
			w->timer0 = 16 ;
		}
		break ;
	case 3 :	/* and it swings away */
		if( -- w->timer0 <= 0 ){
			w->routine_1 ++ ;
			w->rot[0] = -90 ;
			w->rot[1] = 0 ;
			w->be_flag = w->disp_flag = 0 ;
		} else {
			w->rot[0] += DEG_ANG( -5.625f ) ;
			if( w->pl_no == 0 ) w->rot[1] -= DEG_ANG( 0.625f ) ;
			else w->rot[1] += DEG_ANG( 0.625f ) ;
		}
		break ;
	case 4 :
		Push_work( w ) ;
		return ;
	}
}

/* Capcom's groove, lit while the cursor is on it */
static void grv_cap_move( PLAYER_WORK *w )
{
	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->be_flag = 1 ;
		w->pos = grv_pos1[w->pl_no] ;
		w->pos.z -= 2.0f ;
		w->rot[0] = DEG_ANG( 90.0f ) ;
		w->rot[1] = 0 ;
		w->draw_type |= 0x402 ;
		w->timer0 = 16 ;
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
		return ;
	}
	switch( w->routine_1 ){
	case 0 :	/* it swings up into place */
		if( -- w->timer0 <= 0 ){
			w->routine_1 ++ ;
			w->rot[0] = 0 ;
			w->pos.z = grv_pos1[w->pl_no].z ;
			w->draw_type &= ~2 ;
		} else {
			w->rot[0] += DEG_ANG( -5.625f ) ;
			w->pos.z += 0.125f ;
		}
		break ;
	case 1 :	/* until its side has chosen */
		if( ( Sys->groove_busy & 1 << w->pl_no ) == 0 ){
			w->routine_1 ++ ;
			w->timer0 = 30 ;
		}
		break ;
	case 2 :
		if( -- w->timer0 <= 0 ){
			w->routine_1 ++ ;
			w->rot[0] = 0 ;
			w->draw_type |= 2 ;
			w->timer0 = 16 ;
		}
		break ;
	case 3 :	/* and it swings away */
		if( -- w->timer0 <= 0 ){
			w->routine_1 ++ ;
			w->rot[0] = -90 ;
			w->be_flag = w->disp_flag = 0 ;
		} else {
			w->rot[0] += DEG_ANG( -5.625f ) ;
		}
		break ;
	case 4 :
		Push_work( w ) ;
		VER_JPDC( return, break ) ;
	}
	if( w->be_flag ){
		if( Sys->groove_cur[w->pl_no] == 0 ){
			w->col.r = 1.0f ;
			w->col.g = 1.0f ;
			w->col.b = 1.0f ;
		} else {
			w->col.r = 0.2f ;
			w->col.g = 0.2f ;
			w->col.b = 0.2f ;
		}
	}
}

static void grv_cap_move2( PLAYER_WORK *w )
{
	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->be_flag = 1 ;
		w->pos = grv_pos2[w->pl_no] ;
		w->pos.z -= 2.0f ;
		w->rot[0] = DEG_ANG( 90.0f ) ;
		w->rot[1] = 0 ;
		w->draw_type |= 0x406 ;
		w->timer0 = 16 ;
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
		return ;
	}
	switch( w->routine_1 ){
	case 0 :	/* it swings up into place */
		if( -- w->timer0 <= 0 ){
			w->routine_1 ++ ;
			w->rot[0] = 0 ;
			w->pos.z = grv_pos2[w->pl_no].z ;
			if( w->pl_no == 0 ) w->rot[1] = DEG_ANG( 10.0f ) ;
			else w->rot[1] = DEG_ANG( -10.0f ) ;
			w->draw_type &= ~2 ;
		} else {
			w->rot[0] += DEG_ANG( -5.625f ) ;
			if( w->pl_no == 0 ) w->rot[1] += DEG_ANG( 0.625f ) ;
			else w->rot[1] -= DEG_ANG( 0.625f ) ;
			w->pos.z += 0.125f ;
		}
		break ;
	case 1 :	/* until its side has chosen */
		if( ( Sys->groove_busy & 1 << w->pl_no ) == 0 ){
			w->routine_1 ++ ;
			w->timer0 = 30 ;
		}
		break ;
	case 2 :
		if( -- w->timer0 <= 0 ){
			w->routine_1 ++ ;
			w->rot[0] = 0 ;
			w->draw_type |= 2 ;
			w->timer0 = 16 ;
		}
		break ;
	case 3 :	/* and it swings away */
		if( -- w->timer0 <= 0 ){
			w->routine_1 ++ ;
			w->rot[0] = -90 ;
			w->rot[1] = 0 ;
			w->be_flag = w->disp_flag = 0 ;
		} else {
			w->rot[0] += DEG_ANG( -5.625f ) ;
			if( w->pl_no == 0 ) w->rot[1] -= DEG_ANG( 0.625f ) ;
			else w->rot[1] += DEG_ANG( 0.625f ) ;
		}
		break ;
	case 4 :
		Push_work( w ) ;
		VER_JPDC( return, break ) ;
	}
	if( w->be_flag ){
		if( Sys->groove_cur[w->pl_no] == 0 ){
			w->col.r = 1.0f ;
			w->col.g = 1.0f ;
			w->col.b = 1.0f ;
		} else {
			w->col.r = 0.2f ;
			w->col.g = 0.2f ;
			w->col.b = 0.2f ;
		}
	}
}

/* SNK's */
static void grv_snk_move( PLAYER_WORK *w )
{
	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->be_flag = 1 ;
		w->pos = grv_pos1[w->pl_no] ;
		w->pos.z -= 2.0f ;
		w->rot[0] = DEG_ANG( 90.0f ) ;
		w->rot[1] = 0 ;
		w->draw_type |= 0x402 ;
		w->timer0 = 16 ;
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
		return ;
	}
	switch( w->routine_1 ){
	case 0 :	/* it swings up into place */
		if( -- w->timer0 <= 0 ){
			w->routine_1 ++ ;
			w->rot[0] = 0 ;
			w->pos.z = grv_pos1[w->pl_no].z ;
			w->draw_type &= ~2 ;
		} else {
			w->rot[0] += DEG_ANG( -5.625f ) ;
			w->pos.z += 0.125f ;
		}
		break ;
	case 1 :	/* until its side has chosen */
		if( ( Sys->groove_busy & 1 << w->pl_no ) == 0 ){
			w->routine_1 ++ ;
			w->timer0 = 30 ;
		}
		break ;
	case 2 :
		if( -- w->timer0 <= 0 ){
			w->routine_1 ++ ;
			w->rot[0] = 0 ;
			w->draw_type |= 2 ;
			w->timer0 = 16 ;
		}
		break ;
	case 3 :	/* and it swings away */
		if( -- w->timer0 <= 0 ){
			w->routine_1 ++ ;
			w->rot[0] = -90 ;
			w->be_flag = w->disp_flag = 0 ;
		} else {
			w->rot[0] += DEG_ANG( -5.625f ) ;
		}
		break ;
	case 4 :
		Push_work( w ) ;
		VER_JPDC( return, break ) ;
	}
	if( w->be_flag ){
		if( Sys->groove_cur[w->pl_no] == 1 ){
			w->col.r = 1.0f ;
			w->col.g = 1.0f ;
			w->col.b = 1.0f ;
		} else {
			w->col.r = 0.2f ;
			w->col.g = 0.2f ;
			w->col.b = 0.2f ;
		}
	}
}

static void grv_snk_move2( PLAYER_WORK *w )
{
	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->be_flag = 1 ;
		w->pos = grv_pos2[w->pl_no] ;
		w->pos.z -= 2.0f ;
		w->rot[0] = DEG_ANG( 90.0f ) ;
		w->rot[1] = 0 ;
		w->draw_type |= 0x406 ;
		w->timer0 = 16 ;
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
		return ;
	}
	switch( w->routine_1 ){
	case 0 :	/* it swings up into place */
		if( -- w->timer0 <= 0 ){
			w->routine_1 ++ ;
			w->rot[0] = 0 ;
			w->pos.z = grv_pos2[w->pl_no].z ;
			if( w->pl_no == 0 ) w->rot[1] = DEG_ANG( 10.0f ) ;
			else w->rot[1] = DEG_ANG( -10.0f ) ;
			w->draw_type &= ~2 ;
		} else {
			w->rot[0] += DEG_ANG( -5.625f ) ;
			if( w->pl_no == 0 ) w->rot[1] += DEG_ANG( 0.625f ) ;
			else w->rot[1] -= DEG_ANG( 0.625f ) ;
			w->pos.z += 0.125f ;
		}
		break ;
	case 1 :	/* until its side has chosen */
		if( ( Sys->groove_busy & 1 << w->pl_no ) == 0 ){
			w->routine_1 ++ ;
			w->timer0 = 30 ;
		}
		break ;
	case 2 :
		if( -- w->timer0 <= 0 ){
			w->routine_1 ++ ;
			w->rot[0] = 0 ;
			w->draw_type |= 2 ;
			w->timer0 = 16 ;
		}
		break ;
	case 3 :	/* and it swings away */
		if( -- w->timer0 <= 0 ){
			w->routine_1 ++ ;
			w->rot[0] = -90 ;
			w->rot[1] = 0 ;
			w->be_flag = w->disp_flag = 0 ;
		} else {
			w->rot[0] += DEG_ANG( -5.625f ) ;
			if( w->pl_no == 0 ) w->rot[1] -= DEG_ANG( 0.625f ) ;
			else w->rot[1] += DEG_ANG( 0.625f ) ;
		}
		break ;
	case 4 :
		Push_work( w ) ;
		VER_JPDC( return, break ) ;
	}
	if( w->be_flag ){
		if( Sys->groove_cur[w->pl_no] == 1 ){
			w->col.r = 1.0f ;
			w->col.g = 1.0f ;
			w->col.b = 1.0f ;
		} else {
			w->col.r = 0.2f ;
			w->col.g = 0.2f ;
			w->col.b = 0.2f ;
		}
	}
}

/* blinking while Capcom's is picked */
static void grv_cap_blink_move( PLAYER_WORK *w )
{
	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->be_flag = 1 ;
		w->pos = grv_pos1[w->pl_no] ;
		w->pos.z -= 2.0f ;
		w->rot[0] = DEG_ANG( 90.0f ) ;
		w->rot[1] = 0 ;
		w->draw_type |= 0x402 ;
		w->timer0 = 16 ;
		w->timer1 = 0 ;
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
	} else {
		switch( w->routine_1 ){
		case 0 :	/* it swings up into place */
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->rot[0] = 0 ;
				w->pos.z = grv_pos1[w->pl_no].z ;
				w->draw_type &= ~2 ;
			} else {
				w->rot[0] += DEG_ANG( -5.625f ) ;
				w->pos.z += 0.125f ;
			}
			break ;
		case 1 :	/* until its side has chosen */
			if( ( Sys->groove_busy & 1 << w->pl_no ) == 0 ){
				w->routine_1 ++ ;
				w->timer0 = 30 ;
			}
			break ;
		case 2 :
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->rot[0] = 0 ;
				w->draw_type |= 2 ;
				w->timer0 = 16 ;
			}
			break ;
		case 3 :	/* and it swings away */
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->rot[0] = -90 ;
				w->be_flag = w->disp_flag = 0 ;
			} else {
				w->rot[0] += DEG_ANG( -5.625f ) ;
			}
			break ;
		case 4 :
			Push_work( w ) ;
			VER_JPDC( return, break ) ;
		}
		if( w->be_flag ){
			if( Sys->groove_cur[w->pl_no] == 0 ){
				if( ++ w->timer1 >= 20 ){
					w->disp_flag ^= 1 ;
					w->timer1 = 0 ;
				}
			} else w->disp_flag = 1 ;
		}
	}
}

static void grv_cap_blink_move2( PLAYER_WORK *w )
{
	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->be_flag = 1 ;
		w->pos = grv_pos2[w->pl_no] ;
		w->pos.z -= 2.0f ;
		w->rot[0] = DEG_ANG( 90.0f ) ;
		w->rot[1] = 0 ;
		w->draw_type |= 0x406 ;
		w->timer0 = 16 ;
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
	} else {
		switch( w->routine_1 ){
		case 0 :	/* it swings up into place */
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->rot[0] = 0 ;
				w->pos.z = grv_pos2[w->pl_no].z ;
				if( w->pl_no == 0 ) w->rot[1] = DEG_ANG( 10.0f ) ;
				else w->rot[1] = DEG_ANG( -10.0f ) ;
				w->draw_type &= ~2 ;
			} else {
				w->rot[0] += DEG_ANG( -5.625f ) ;
				if( w->pl_no == 0 ) w->rot[1] += DEG_ANG( 0.625f ) ;
				else w->rot[1] -= DEG_ANG( 0.625f ) ;
				w->pos.z += 0.125f ;
			}
			break ;
		case 1 :	/* until its side has chosen */
			if( ( Sys->groove_busy & 1 << w->pl_no ) == 0 ){
				w->routine_1 ++ ;
				w->timer0 = 30 ;
			}
			break ;
		case 2 :
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->rot[0] = 0 ;
				w->draw_type |= 2 ;
				w->timer0 = 16 ;
			}
			break ;
		case 3 :	/* and it swings away */
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->rot[0] = -90 ;
				w->rot[1] = 0 ;
				w->be_flag = w->disp_flag = 0 ;
			} else {
				w->rot[0] += DEG_ANG( -5.625f ) ;
				if( w->pl_no == 0 ) w->rot[1] -= DEG_ANG( 0.625f ) ;
				else w->rot[1] += DEG_ANG( 0.625f ) ;
			}
			break ;
		case 4 :
			Push_work( w ) ;
			VER_JPDC( return, break ) ;
		}
		if( w->be_flag ){
			if( Sys->groove_cur[w->pl_no] == 0 ){
				if( ++ w->timer1 >= 20 ){
					w->disp_flag ^= 1 ;
					w->timer1 = 0 ;
				}
			} else w->disp_flag = 1 ;
		}
	}
}

/* SNK's */
static void grv_snk_blink_move( PLAYER_WORK *w )
{
	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->be_flag = 1 ;
		w->pos = grv_pos1[w->pl_no] ;
		w->pos.z -= 2.0f ;
		w->rot[0] = DEG_ANG( 90.0f ) ;
		w->rot[1] = 0 ;
		w->draw_type |= 0x402 ;
		w->timer0 = 16 ;
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
	} else {
		switch( w->routine_1 ){
		case 0 :	/* it swings up into place */
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->rot[0] = 0 ;
				w->pos.z = grv_pos1[w->pl_no].z ;
				w->draw_type &= ~2 ;
			} else {
				w->rot[0] += DEG_ANG( -5.625f ) ;
				w->pos.z += 0.125f ;
			}
			break ;
		case 1 :	/* until its side has chosen */
			if( ( Sys->groove_busy & 1 << w->pl_no ) == 0 ){
				w->routine_1 ++ ;
				w->timer0 = 30 ;
			}
			break ;
		case 2 :
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->rot[0] = 0 ;
				w->draw_type |= 2 ;
				w->timer0 = 16 ;
			}
			break ;
		case 3 :	/* and it swings away */
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->rot[0] = -90 ;
				w->be_flag = w->disp_flag = 0 ;
			} else {
				w->rot[0] += DEG_ANG( -5.625f ) ;
			}
			break ;
		case 4 :
			Push_work( w ) ;
			VER_JPDC( return, break ) ;
		}
		if( w->be_flag ){
			if( Sys->groove_cur[w->pl_no] == 1 ){
				if( ++ w->timer1 >= 20 ){
					w->disp_flag ^= 1 ;
					w->timer1 = 0 ;
				}
			} else w->disp_flag = 1 ;
		}
	}
}

static void grv_snk_blink_move2( PLAYER_WORK *w )
{
	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->be_flag = 1 ;
		w->pos = grv_pos2[w->pl_no] ;
		w->pos.z -= 2.0f ;
		w->rot[0] = DEG_ANG( 90.0f ) ;
		w->rot[1] = 0 ;
		w->draw_type |= 0x406 ;
		w->timer0 = 16 ;
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
	} else {
		switch( w->routine_1 ){
		case 0 :	/* it swings up into place */
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->rot[0] = 0 ;
				w->pos.z = grv_pos2[w->pl_no].z ;
				if( w->pl_no == 0 ) w->rot[1] = DEG_ANG( 10.0f ) ;
				else w->rot[1] = DEG_ANG( -10.0f ) ;
				w->draw_type &= ~2 ;
			} else {
				w->rot[0] += DEG_ANG( -5.625f ) ;
				if( w->pl_no == 0 ) w->rot[1] += DEG_ANG( 0.625f ) ;
				else w->rot[1] -= DEG_ANG( 0.625f ) ;
				w->pos.z += 0.125f ;
			}
			break ;
		case 1 :	/* until its side has chosen */
			if( ( Sys->groove_busy & 1 << w->pl_no ) == 0 ){
				w->routine_1 ++ ;
				w->timer0 = 30 ;
			}
			break ;
		case 2 :
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->rot[0] = 0 ;
				w->draw_type |= 2 ;
				w->timer0 = 16 ;
			}
			break ;
		case 3 :	/* and it swings away */
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->rot[0] = -90 ;
				w->rot[1] = 0 ;
				w->be_flag = w->disp_flag = 0 ;
			} else {
				w->rot[0] += DEG_ANG( -5.625f ) ;
				if( w->pl_no == 0 ) w->rot[1] -= DEG_ANG( 0.625f ) ;
				else w->rot[1] += DEG_ANG( 0.625f ) ;
			}
			break ;
		case 4 :
			Push_work( w ) ;
			VER_JPDC( return, break ) ;
		}
		if( w->be_flag ){
			if( Sys->groove_cur[w->pl_no] == 1 ){
				if( ++ w->timer1 >= 20 ){
					w->disp_flag ^= 1 ;
					w->timer1 = 0 ;
				}
			} else w->disp_flag = 1 ;
		}
	}
}

/* the cursor */
static void grv_cursor_move( PLAYER_WORK *w )
{
	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->be_flag = 1 ;
		w->pos = grv_pos1[w->pl_no] ;
		w->pos.z -= 2.0f ;
		w->rot[0] = DEG_ANG( 90.0f ) ;
		w->rot[1] = 0 ;
		w->draw_type |= 2 ;
		w->timer0 = 16 ;
	} else {
		switch( w->routine_1 ){
		case 0 :	/* it swings up into place */
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->rot[0] = 0 ;
				w->pos.z = grv_pos1[w->pl_no].z ;
				w->draw_type &= ~2 ;
			} else {
				w->rot[0] += DEG_ANG( -5.625f ) ;
				w->pos.z += 0.125f ;
			}
			break ;
		case 1 :	/* until its side has chosen */
			if( ( Sys->groove_busy & 1 << w->pl_no ) == 0 ){
				w->routine_1 ++ ;
				w->timer0 = 30 ;
			}
			break ;
		case 2 :
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->rot[0] = 0 ;
				w->draw_type |= 2 ;
				w->timer0 = 16 ;
				w->disp_flag = 1 ;
			} else if( ( w->timer0 & 3 ) == 0 ) w->disp_flag ^= 1 ;
			break ;
		case 3 :	/* and it swings away */
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->rot[0] = -90 ;
				w->disp_flag = 0 ;
				w->be_flag = 0 ;
			} else {
				w->rot[0] += DEG_ANG( -5.625f ) ;
			}
			break ;
		case 4 :
			Push_work( w ) ;
			VER_JPDC( return, break ) ;
		}
		if( w->be_flag ){
			if( Sys->groove_cur[w->pl_no] == 0 ) w->pos.y = grv_pos1[w->pl_no].y ;
			else w->pos.y = grv_pos1[w->pl_no].y - 5.0f ;
		}
	}
}

static void grv_cursor_move2( PLAYER_WORK *w )
{
	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->be_flag = 1 ;
		w->pos = grv_pos2[w->pl_no] ;
		w->pos.z -= 2.0f ;
		w->rot[0] = DEG_ANG( 90.0f ) ;
		w->rot[1] = 0 ;
		w->draw_type |= 6 ;
		w->timer0 = 16 ;
	} else {
		switch( w->routine_1 ){
		case 0 :	/* it swings up into place */
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->rot[0] = 0 ;
				w->pos.z = grv_pos2[w->pl_no].z ;
				if( w->pl_no == 0 ) w->rot[1] = DEG_ANG( 10.0f ) ;
				else w->rot[1] = DEG_ANG( -10.0f ) ;
				w->draw_type &= ~2 ;
			} else {
				w->rot[0] += DEG_ANG( -5.625f ) ;
				if( w->pl_no == 0 ) w->rot[1] += DEG_ANG( 0.625f ) ;
				else w->rot[1] -= DEG_ANG( 0.625f ) ;
				w->pos.z += 0.125f ;
			}
			break ;
		case 1 :	/* until its side has chosen */
			if( ( Sys->groove_busy & 1 << w->pl_no ) == 0 ){
				w->routine_1 ++ ;
				w->timer0 = 30 ;
			}
			break ;
		case 2 :
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->rot[0] = 0 ;
				w->draw_type |= 2 ;
				w->timer0 = 16 ;
			} else if( ( w->timer0 & 3 ) == 0 ) w->disp_flag ^= 1 ;
			break ;
		case 3 :	/* and it swings away */
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->rot[0] = -90 ;
				w->rot[1] = 0 ;
				w->be_flag = w->disp_flag = 0 ;
			} else {
				w->rot[0] += DEG_ANG( -5.625f ) ;
				if( w->pl_no == 0 ) w->rot[1] -= DEG_ANG( 0.625f ) ;
				else w->rot[1] += DEG_ANG( 0.625f ) ;
			}
			break ;
		case 4 :
			Push_work( w ) ;
			VER_JPDC( return, break ) ;
		}
		if( w->be_flag ){
			if( Sys->groove_cur[w->pl_no] == 0 ) w->pos.y = grv_pos1[w->pl_no].y ;
			else w->pos.y = grv_pos1[w->pl_no].y - 5.0f ;
		}
	}
}

/* the picked groove's words, which run up as they are read */
static void grv_mess_move( PLAYER_WORK *w )
{
	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->be_flag = 1 ;
		w->pos = grv_pos1[w->pl_no] ;
		w->pos.z -= 2.0f ;
		w->rot[0] = DEG_ANG( 90.0f ) ;
		w->rot[1] = 0 ;
		w->draw_type |= 2 ;
		w->timer0 = 16 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
	} else {
		switch( w->routine_1 ){
		case 0 :	/* it swings up into place */
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->rot[0] = 0 ;
				w->pos.z = grv_pos1[w->pl_no].z ;
				w->draw_type &= ~2 ;
			} else {
				w->rot[0] += DEG_ANG( -5.625f ) ;
				w->pos.z += 0.125f ;
			}
			break ;
		case 1 :	/* until its side has chosen */
			if( ( Sys->groove_busy & 1 << w->pl_no ) == 0 ){
				w->routine_1 ++ ;
				w->timer0 = 30 ;
			}
			break ;
		case 2 :
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->rot[0] = 0 ;
				w->draw_type |= 2 ;
				w->timer0 = 16 ;
			}
			break ;
		case 3 :	/* and it swings away */
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->rot[0] = -90 ;
				w->be_flag = w->disp_flag = 0 ;
			} else {
				w->rot[0] += DEG_ANG( -5.625f ) ;
			}
			break ;
		case 4 :
			Push_work( w ) ;
			VER_JPDC( return, break ) ;
		}
		if( w->be_flag ){
			if( Sys->groove_cur[w->pl_no] == 0 ) w->pos.y = grv_pos1[w->pl_no].y ;
			else w->pos.y = grv_pos1[w->pl_no].y - 1.5f ;
		}
	}
}

static void grv_mess_move2( PLAYER_WORK *w )
{
	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->be_flag = 1 ;
		w->pos = grv_pos2[w->pl_no] ;
		w->pos.z -= 2.0f ;
		w->rot[0] = DEG_ANG( 90.0f ) ;
		w->rot[1] = 0 ;
		w->draw_type |= 6 ;
		w->timer0 = 16 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
	} else {
		switch( w->routine_1 ){
		case 0 :	/* it swings up into place */
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->rot[0] = 0 ;
				w->pos.z = grv_pos2[w->pl_no].z ;
				if( w->pl_no == 0 ) w->rot[1] = DEG_ANG( 10.0f ) ;
				else w->rot[1] = DEG_ANG( -10.0f ) ;
				w->draw_type &= ~2 ;
			} else {
				w->rot[0] += DEG_ANG( -5.625f ) ;
				if( w->pl_no == 0 ) w->rot[1] += DEG_ANG( 0.625f ) ;
				else w->rot[1] -= DEG_ANG( 0.625f ) ;
				w->pos.z += 0.125f ;
			}
			break ;
		case 1 :	/* until its side has chosen */
			if( ( Sys->groove_busy & 1 << w->pl_no ) == 0 ){
				w->routine_1 ++ ;
				w->timer0 = 30 ;
			}
			break ;
		case 2 :
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->rot[0] = 0 ;
				w->draw_type |= 2 ;
				w->timer0 = 16 ;
			}
			break ;
		case 3 :	/* and it swings away */
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->rot[0] = -90 ;
				w->rot[1] = 0 ;
				w->be_flag = w->disp_flag = 0 ;
			} else {
				w->rot[0] += DEG_ANG( -5.625f ) ;
				if( w->pl_no == 0 ) w->rot[1] -= DEG_ANG( 0.625f ) ;
				else w->rot[1] += DEG_ANG( 0.625f ) ;
			}
			break ;
		case 4 :
			Push_work( w ) ;
			break ;
		}
		if( w->be_flag ){
			if( Sys->groove_cur[w->pl_no] == 0 ) w->pos.y = grv_pos1[w->pl_no].y ;
			else w->pos.y = grv_pos1[w->pl_no].y - 1.5f ;
		}
	}
}

/* the clock: its plate, hundreds, tens and units of six frames */
static void grv_time_move( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		switch( w->id ){
		case 0 :
			w->routine_0 ++ ;
			break ;
		case 1 :
			w->timer0 = Sys->cnt_3 / 600 ;
			model_vtx_set( w->obj, grv_num_vtx, grv_num_pos[w->timer0], 84 ) ;
			break ;
		case 2 :
			w->timer0 = Sys->cnt_3 / 60 % 10 ;
			model_vtx_set( w->obj, grv_num_vtx, grv_num_pos[w->timer0], 84 ) ;
			break ;
		case 3 :
			w->timer0 = Sys->cnt_3 / 6 % 10 ;
			model_vtx_set( w->obj, grv_num_vtx, grv_num_pos[w->timer0], 84 ) ;
			break ;
		}
		w->pos = grv_time_pos[w->id] ;
		w->disp_flag = 1 ;
		w->routine_0 ++ ;
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
		w->draw_type |= 0x400 ;
		break ;
	case 1 :
		if( Sys->r_no_4 >= 5 ){
			if( Sys->r_no_4 > 5 ) w->routine_0 ++ ;
			switch( w->id ){
			case 0 :
				break ;
			case 1 :
				if( w->timer0 != Sys->cnt_3 / 600 ){
					w->timer1 = w->timer0 ;
					w->timer0 = Sys->cnt_3 / 600 ;
					w->timer = 0 ;
					w->routine_1 = 1 ;
				}
				break ;
			case 2 :
				if( w->timer0 != Sys->cnt_3 / 60 % 10 ){
					w->timer1 = w->timer0 ;
					w->timer0 = Sys->cnt_3 / 60 % 10 ;
					w->timer = 0 ;
					w->routine_1 = 1 ;
				}
				break ;
			case 3 :
				if( w->timer0 != Sys->cnt_3 / 6 % 10 ){
					w->timer1 = w->timer0 ;
					w->timer0 = Sys->cnt_3 / 6 % 10 ;
					w->timer = 0 ;
					w->routine_1 = 1 ;
				}
				break ;
			}
			if( w->id ){
				switch( w->routine_1 ){
				case 0 :
					if( Sys->r_no_3 > 3 ) w->routine_0 ++ ;
					break ;
				case 1 :	/* a digit turns into the next */
					if( ++ w->timer >= 5 ){
						w->routine_1 = 0 ;
						model_vtx_set( w->obj, grv_num_vtx, grv_num_pos[w->timer0], 84 ) ;
					} else model_vtx_add( w->obj, grv_num_vtx, grv_num_pos[w->timer1], grv_num_pos[w->timer0], 84, 5.0f ) ;
					break ;
				}
			}
			if( Sys->cnt_3 < 360 ){	/* red at the last */
				w->col.g = 0.0f ;
				w->col.b = 0.0f ;
			} else {
				w->col.g = 1.0f ;
				w->col.b = 1.0f ;
			}
		}
		break ;
	case 2 :
		if( Sys->r_no_4 > 5 ) Push_work( w ) ;
		break ;
	}
}

/* the words run up a line at a time, from their top again as the cursor changes */
static void grv_mess_scroll( PLAYER_WORK *w )
{
	if( w->routine_2 != Sys->groove_cur[w->pl_no] ){
		w->routine_2 = Sys->groove_cur[w->pl_no] ;
		w->routine_3 = 0 ;
	}
	switch( w->routine_3 ){
	case 0 :
		grv_uv_reset( w ) ;
		if( w->routine_2 != 0 ) obj_uv_scroll( w->obj, 0.0f, -0.47f ) ;	/* SNK's half */
		w->routine_3 ++ ;
		w->timer1 = 60 ;
		break ;
	case 1 :
		if( -- w->timer1 <= 0 ){
			w->routine_3 ++ ;
			w->timer1 = 20 ;
		}
		break ;
	case 2 :
		if( -- w->timer1 <= 0 ){
			w->routine_3 ++ ;
			w->timer1 = 60 ;
		} else obj_uv_scroll( w->obj, 0.0f, -0.002625f ) ;
		break ;
	case 3 :
		if( -- w->timer1 <= 0 ){
			w->routine_3 ++ ;
			w->timer1 = 20 ;
		}
		break ;
	case 4 :
		if( -- w->timer1 <= 0 ){
			w->routine_3 ++ ;
			w->timer1 = 60 ;
		} else obj_uv_scroll( w->obj, 0.0f, -0.002375f ) ;
		break ;
	case 5 :
		if( -- w->timer1 <= 0 ){
			w->routine_3 ++ ;
			w->timer1 = 20 ;
		}
		break ;
	case 6 :
		if( -- w->timer1 <= 0 ){
			w->routine_3 ++ ;
			w->timer1 = 60 ;
		} else obj_uv_scroll( w->obj, 0.0f, -0.002375f ) ;
		break ;
	case 7 :
		if( -- w->timer1 <= 0 ){
			w->routine_3 ++ ;
			w->timer1 = 20 ;
		}
		break ;
	case 8 :
		if( -- w->timer1 <= 0 ){
			w->routine_3 ++ ;
			w->timer1 = 60 ;
		} else obj_uv_scroll( w->obj, 0.0f, -0.0025f ) ;
		break ;
	case 9 :
		if( -- w->timer1 <= 0 ){
			w->routine_3 ++ ;
			w->timer1 = 20 ;
		}
		break ;
	case 10 :
		if( -- w->timer1 <= 0 ){
			w->routine_3 ++ ;
			w->timer1 = 60 ;
		} else obj_uv_scroll( w->obj, 0.0f, -0.0024f ) ;
		break ;
	case 11 :
		if( -- w->timer1 <= 0 ){
			w->routine_3 ++ ;
			w->timer1 = 20 ;
		}
		break ;
	case 12 :
		if( -- w->timer1 <= 0 ){
			w->routine_3 ++ ;
			w->timer1 = 60 ;
		} else obj_uv_scroll( w->obj, 0.0f, -0.002625f ) ;
		break ;
	case 13 :
		if( -- w->timer1 <= 0 ){
			w->routine_3 ++ ;
			w->timer1 = 20 ;
		}
		break ;
	case 14 :
		if( -- w->timer1 <= 0 ){
			w->routine_3 ++ ;
			w->timer1 = 60 ;
		} else obj_uv_scroll( w->obj, 0.0f, -0.0024f ) ;
		break ;
	case 15 :
		if( -- w->timer1 <= 0 ){
			w->routine_3 ++ ;
			w->timer1 = 20 ;
		}
		break ;
	case 16 :
		if( -- w->timer1 <= 0 ){
			w->routine_3 ++ ;
			w->timer1 = 60 ;
		} else obj_uv_scroll( w->obj, 0.0f, -0.0024f ) ;
		break ;
	case 17 :
		if( -- w->timer1 <= 0 ){
			if( Sys->country_flag ){
				w->routine_3 ++ ;
				w->timer1 = 20 ;
			} else {
				w->routine_3 = 0 ;
				w->timer1 = 60 ;
			}
		}
		break ;
	case 18 :
		if( -- w->timer1 <= 0 ){
			w->routine_3 ++ ;
			w->timer1 = 60 ;
		} else obj_uv_scroll( w->obj, 0.0f, -0.0024f ) ;
		break ;
	case 19 :
		if( -- w->timer1 <= 0 ){
			w->routine_3 = 0 ;
			w->timer1 = 60 ;
		}
		break ;
	}
}

/* the lit piece's texture steps through its sixteen pictures */
static void grv_uv_anm( PLAYER_WORK *w )
{
	FLOAT_BITS ub, vb ;
	Float u, v ;
	Sint32 low ;
	const GRV_PIECE *tbl ;
	void *src ;
	void *obj ;
	int no ;

	switch( w->type0 ){
	case 1 :
		tbl = grv_1p ;
		break ;
	case 2 :
		tbl = grv_2p ;
		break ;
	case 3 :
		tbl = grv_both ;
		break ;
	case 4 :
		tbl = grv_1p_join ;
		break ;
	case 5 :
		tbl = grv_2p_join ;
		break ;
	default :
		return ;
		break ;
	}
	w->timer ++ ;
	no = w->timer & 15 ;
	if( tbl[w->id].obj == 40 || tbl[w->id].obj == 41 ){
		if( Sys->country_flag ) src = *( cont_head->obj + tbl[w->id].obj + 5 ) ;
		else src = cont_head->obj[tbl[w->id].obj] ;
	} else src = cont_head->obj[tbl[w->id].obj] ;
	obj = w->obj ;
	obj_uv_begin( src, obj ) ;
	while( obj_uv_next() == 0 ){
		obj_uv_get( &u, &v ) ;
		ub.f = u ;
		low = ub.i & 1 ;
		ub.f += grv_uv[no][0] ;
		ub.i = ub.i & ~1 | low ;
		u = ub.f ;
		vb.f = v ;
		vb.f -= grv_uv[no][1] ;
		vb.i |= 1 ;
		v = vb.f ;
		obj_uv_put( &u, &v ) ;
	}
}

/* a piece's texture put back as it was loaded */
static void grv_uv_reset( PLAYER_WORK *w )
{
	FLOAT_BITS ub, vb ;	/* left from grv_uv_anm */
	Float u, v ;
	const GRV_PIECE *tbl ;
	void *src ;
	void *obj ;

	switch( w->type0 ){
	case 1 :
		tbl = grv_1p ;
		break ;
	case 2 :
		tbl = grv_2p ;
		break ;
	case 3 :
		tbl = grv_both ;
		break ;
	case 4 :
		tbl = grv_1p_join ;
		break ;
	case 5 :
		tbl = grv_2p_join ;
		break ;
	default :
		return ;
		break ;
	}
	if( tbl[w->id].obj == 40 || tbl[w->id].obj == 41 ){
		if( Sys->country_flag ) src = *( cont_head->obj + tbl[w->id].obj + 5 ) ;
		else src = cont_head->obj[tbl[w->id].obj] ;
	} else src = cont_head->obj[tbl[w->id].obj] ;
	obj = w->obj ;
	obj_uv_begin( src, obj ) ;
	while( obj_uv_next() == 0 ){
		obj_uv_get( &u, &v ) ;
		obj_uv_put( &u, &v ) ;
	}
}

/* as the other side joins, one that stood alone goes to its side */
static void grv_join_ck( PLAYER_WORK *w )
{
	switch( w->dir ){
	case 1 :
	case 2 :
		if( Sys->sanka_flag != w->dir ){
			GRV_LW( w )->step = 1 ;
			w->dir = Sys->sanka_flag ;
		}
		break ;
	case 3 :
		if( GRV_LW( w )->step == 1 || GRV_LW( w )->step == 2 ) grv_join_move( w ) ;
		break ;
	}
}

static void grv_join_move( PLAYER_WORK *w )
{
	switch( GRV_LW( w )->step ){
	case 0 :
		break ;
	case 1 :
		GRV_LW( w )->timer = 16 ;
		GRV_LW( w )->step ++ ;
		w->rot[1] = 0 ;
		w->draw_type |= 4 ;
	case 2 :
		if( -- GRV_LW( w )->timer <= 0 ){
			if( 0 ) GRV_LW( w )->step ++ ;	/* makes no code: it turns the compiler's choice of registers */
			GRV_LW( w )->step ++ ;
			if( w->pl_no == 0 ) w->rot[1] = DEG_ANG( 10.0f ) ;
			else w->rot[1] = DEG_ANG( -10.0f ) ;
			w->pos = grv_pos2[w->pl_no] ;
		} else {
			w->pos.x += ( grv_pos2[w->pl_no].x - grv_pos1[w->pl_no].x ) / 16.0f ;
			w->pos.z += ( grv_pos2[w->pl_no].z - grv_pos1[w->pl_no].z ) / 16.0f ;
			if( w->pl_no == 0 ) w->rot[1] += DEG_ANG( 0.625f ) ;
			else w->rot[1] -= DEG_ANG( 0.625f ) ;
		}
		break ;
	}
}
