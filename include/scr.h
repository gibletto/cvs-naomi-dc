/* The screen's works: the camera (SCR_WORK, with scr.c's routines), the brightness and the background
   colour. */
#ifndef SCR_H
#define SCR_H

#include "types.h"
#include "nl.h"


/* a palette line of 16 colours, sent to the hardware's palette by col_send */
typedef struct COL_WORK {
	Uint32	pal_no;		/* 000: the hardware palette line it is sent to */
	Sint32	cnt;		/* 004: the colours it sends, 16 */
	Sint32	trans_flag;	/* 008: send the line this frame */
	Uint8	unk_0c[4];
	Uint16	col[16];	/* 010: the line's colours */
} COL_WORK;


/* the camera: scr_work (scr.c) */
typedef struct SCR_WORK {
	Sint8	scr_type;		/* 000: the camera: 0 the fight's */
	Sint8	spl[3];			/* 001: the scene camera's step along its path, the path's point it is at,
					   and the step the next scene goes on from */
	Sint8	scr_routine[4];		/* 004: its steps */
	VEC3	eye[4];		/* 008: view 0's eye, and where it was a frame ago; view 1's the same way */
	VEC3	eye_c[2];		/* 038 */
	VEC3	eye_d[2];		/* 050 */
	VEC3	eye_e[2];		/* 068 */
	VEC3	eye_f[2];		/* 080 */
	VEC3	target[4];		/* 098: the point view 0 looks at, and where it was; view 1's the same way */
	Float	fov[4];			/* 0c8: each view's field of view across, in degrees */
	Float	eye_h;			/* 0d8: the eye's height over the floor */
	Uint8	unk_dc[4];
	Float	eye_rise;	/* 0e0: and how far a fighter's jump lifts it */
	Uint8	unk_e4[4];
	Float	shift_y[3];		/* 0e8: each view's shift of the projection up and down */
	Uint8	unk_f4[4];
	MATRIX	view_mtx;		/* 0f8: the camera's view matrix */
	MATRIX	inv_mtx;		/* 138: and its inverse */
	Sint32	roll[4];		/* 178: each view's roll, an angle */
	Uint8	shake_type;		/* 188: the screen shake running: 0xff none */
	Uint8	shake_now;		/* 189: the shake being stepped */
	Sint8	shake_idx;		/* 18a: its frame, two to a step */
	Uint8	unk_18b;
	Float	shake_x;		/* 18c: its offset */
	Float	shake_y;		/* 190 */
	Sint32	wait_timer[5];		/* 194: frames left before the scene camera's next step */
} SCR_WORK;


/* a stage's intro's work */
typedef struct DEMO_WORK {
	Sint16	timer;		/* 000: frames left of its step */
	Uint16	step;		/* 002: its step, in the stage's table */
	Sint16	se_timer;	/* 004: frames before the stage's sound */
	Uint8	unk_06[0x08 - 0x06];
} DEMO_WORK;

/* stage 2's intro's work */
typedef struct DEMO2_WORK {
	Sint16	timer;		/* 000: frames left of its step */
	Sint16	se_timer;	/* 002: frames before the stage's sound */
	Uint16	step;		/* 004: its step, in the stage's table */
	Uint8	unk_06[0x08 - 0x06];
} DEMO2_WORK;

/* stage 3's intro's work */
typedef struct DEMO3_WORK {
	Sint16	timer;		/* 000: frames it has run */
	Uint16	step;		/* 002: its next voice, in the stage's table */
	Uint16	cam_no;		/* 004: the camera's step */
	Sint16	cam_timer;	/* 006: frames left of the camera's step */
} DEMO3_WORK;

/* stage 4's intro's work */
typedef struct DEMO4_WORK {
	Uint8	unk_00[0x02 - 0x00];
	Sint16	timer;		/* 002: frames left of its step */
	Uint8	unk_04[0x10 - 0x04];
	Uint8	step;		/* 010 */
	Uint8	unk_11[0x14 - 0x11];
} DEMO4_WORK;

/* stage 6's intro's work */
typedef struct DEMO6_WORK {
	Sint16	timer;		/* 000: frames since it started */
	Sint16	cam_timer;	/* 002: frames left of the camera's move */
	Uint8	vo_no;		/* 004: the next voice, in the stage's table */
	Uint8	unk_05[0x08 - 0x05];
} DEMO6_WORK;

/* stage 7's intro's work */
typedef struct DEMO7_WORK {
	Uint8	unk_00[0x02 - 0x00];
	Sint16	timer;		/* 002: frames since it started */
	Uint8	unk_04[0x06 - 0x04];
	Uint8	vo_no;		/* 006: the next voice, in the stage's table */
	Uint8	unk_07[0x08 - 0x07];
} DEMO7_WORK;

/* stage 8's intro's work */
typedef struct DEMO8_WORK {
	Sint16	timer;		/* 000: frames left of its step */
	Sint16	wait_timer;	/* 002: the fighters are let on when it is 0; nothing counts it down */
	Sint16	vo_timer;	/* 004: frames since it started, for its voices */
	Uint8	step;		/* 006: its step, in the stage's table */
	Uint8	vo_no;		/* 007: the next voice, in the stage's table */
} DEMO8_WORK;

/* stage 9's intro's work */
typedef struct DEMO9_WORK {
	Sint16	timer;		/* 000: frames since it started */
	Uint8	unk_02[0x04 - 0x02];
	Uint16	vo_no;		/* 004: the next voice, in the stage's table */
	Uint8	unk_06[0x08 - 0x06];
} DEMO9_WORK;

/* stage 10's intro's work */
typedef struct DEMO10_WORK {
	Uint8	unk_00[0x02 - 0x00];
	Sint16	timer;		/* 002: frames left of the intro */
	Sint16	appear_timer;	/* 004: frames before the fighters are let on */
	Sint16	step_timer;	/* 006: frames left of its step */
	Uint8	step;		/* 008: its step, in its table */
	Uint8	unk_09[0x0c - 0x09];
} DEMO10_WORK;

/* stage 11's intro's work */
typedef struct DEMO11_WORK {
	Sint16	timer;		/* 000: frames since it started */
	Uint16	step;		/* 002: its step, in the stage's table */
	Uint8	unk_04[0x08 - 0x04];
} DEMO11_WORK;

/* stage 13's intro's work */
typedef struct DEMO13_WORK {
	Sint16	timer;		/* 000: frames since it started */
	Uint8	vo_no;		/* 002: the next voice, in the stage's table */
	Uint8	unk_03[0x04 - 0x03];
	Sint16	ang;		/* 004: the camera's sway, in degrees */
	Sint8	sway_timer;	/* 006: frames left of the sway */
	Uint8	unk_07[0x08 - 0x07];
	Sint16	fade_timer;	/* 008: frames before the screen fades */
	Uint8	unk_0a[0x0c - 0x0a];
} DEMO13_WORK;

/* stage 4's work, in the fight: the side its show plays to */
typedef struct ST04_WORK {
	Uint8	mode;		/* 000: 1 waiting out timer, then 2; 8 for a super's start; 16 none */
	Uint8	unk_01[0x04 - 0x01];
	Sint16	timer;		/* 004 */
	Uint8	r_no;		/* 006: st04_main's step */
	Uint8	type;		/* 007: the show: 0 none, 1 to the side against Bison, 2 to either */
	Uint8	cpu_bit;	/* 008: the sides the computer plays, a bit each (1, 16) */
	Uint8	chr_bit;	/* 009: the sides playing Bison, a bit each */
	Uint8	round;		/* 00a: the round it was set for */
	Uint8	sa_bit;		/* 00b: the side whose super stopped the fight, a bit */
	struct PLAYER_WORK *pl;	/* 00c: the fighter it plays to */
} ST04_WORK;

/* stage 5's work, in the fight: its scroll, and its fade in after the intro */
typedef struct ST05_WORK {
	Uint8	unk_00[0x04 - 0x00];
	Float	scroll;		/* 004: 0 down to -5051, a step a frame */
	Float	trnsl;		/* 008: faded in after the intro */
	Uint8	r_no;		/* 00c: st05_main's step */
	Uint8	unk_0d[0x10 - 0x0d];
} ST05_WORK;

/* stage 7's work: its count of hits */
typedef struct ST07_WORK {
	Uint8	step;		/* 000: from its count of hits: 15 to 17 change its layers */
	Uint8	unk_01[0x04 - 0x01];
	Uint16	cnt;		/* 004: its count, by the weight of each fighter hit */
	Uint8	unk_06[0x08 - 0x06];
} ST07_WORK;

/* the part of the stage's work that is each stage's own */
typedef union STAGE_EX {
	Uint8	buf[0x14];
	DEMO_WORK	demo;	/* the stage's intro's, before the first round */
	DEMO2_WORK	demo2;	/* stage 2's intro's */
	DEMO3_WORK	demo3;	/* stage 3's intro's */
	DEMO4_WORK	demo4;	/* stage 4's intro's */
	DEMO6_WORK	demo6;	/* stage 6's intro's */
	DEMO7_WORK	demo7;	/* stage 7's intro's */
	DEMO8_WORK	demo8;	/* stage 8's intro's */
	DEMO9_WORK	demo9;	/* stage 9's intro's */
	DEMO10_WORK	demo10;	/* stage 10's intro's */
	DEMO11_WORK	demo11;	/* stage 11's intro's */
	DEMO13_WORK	demo13;	/* stage 13's intro's */
	ST04_WORK	st04;	/* stage 4's, in the fight */
	ST05_WORK	st05;	/* stage 5's, in the fight */
	ST07_WORK	st07;	/* stage 7's, in the fight */
} STAGE_EX;

/* the stage's work (bg.c): its script's place and its own routines' counts; cleared with the
   scene's works and as each stage is set up */
typedef struct STAGE_WORK {
	Sint8	r_no;		/* 000: 0 while its script runs */
	Uint8	shake_flag;	/* 001: cleared as a shake of the camera ends */
	Uint8	unk_02[0x04 - 0x02];
	Sint32	st07_timer;	/* 004: stage 7's frames */
	Sint32	script_timer;	/* 008: the frames the script has run */
	Sint32	shake_timer;	/* 00c */
	Sint32	script_idx;	/* 010: its place in the script */
	Sint32	stage;		/* 014: stage_type, each frame */
	Uint8	unk_18[0x1c - 0x18];
	Float	scroll;		/* 01c: stage 5's, as drawn (stage_obj_disp) */
	STAGE_EX	ex;			/* 020: the stage's own */
	Uint8	unk_34[0x3c - 0x34];
} STAGE_WORK;


/* a sprite of a stage's background: 0 ends a layer's, -1 the stage's */
typedef struct BG_SPR {
	Sint32	sprno;		/* 000 */
	Float	x, y, z;	/* 004 */
	Float	zm_x, zm_y;	/* 010 */
	Float	u0, v0, u1, v1;	/* 018 */
} BG_SPR;

/* a layer of the background: a run of its sprites, placed from the camera */
typedef struct BG_LAYER {
	Float	x, y;		/* 000 */
	Float	z;		/* 008: its first sprite's */
	const BG_SPR	*spr;	/* 00c: its sprites; none ends the layers */
	Uint8	disp;		/* 010: it is drawn */
	Uint8	step;		/* 011: stage 0's glow: 0 to start, 1 to 4 brightening, 5 to 8 fading */
	Float	trnsl;		/* 014 */
	Sint32	base_color;	/* 018 */
	Sint32	offset_color;	/* 01c */
	Uint8	src_mode;	/* 020: how it is blended, as a work's */
	Uint8	dst_mode;	/* 021 */
} BG_LAYER;

/* the background's work */
typedef struct BG_WORK {
	BG_LAYER	*layer;		/* 000: the layers */
	struct SCENE_HEAD	*head;	/* 004: the stage's scene, on the stages that draw one with them */
	Uint8	disp;		/* 008: they are drawn: cleared while a fighter of SNK's groove starts a super */
} BG_WORK;

extern BG_WORK bg_work;
extern BG_LAYER bg_layer[];
extern void stage_set_init( void );
extern void stage_set_move( void );
extern void st07_hit( struct PLAYER_WORK *w );	/* stage 7's count of hits */

/* a camera's place and the point it looks at, in the table entries scr_matrix_set_pl takes */
typedef struct CAM_PARAM {
	Uint8	unk_00[0x28];
	VEC3	eye;			/* 028 */
	Sint32	fov;			/* 034: across, in degrees */
	Uint8	unk_38[0x5c - 0x38];
	VEC3	target;			/* 05c */
} CAM_PARAM;

/* the camera of the scenes outside a fight */
extern VEC3 scene_eye;
extern VEC3 scene_target;	/* the point it looks at */
extern Sint32 scene_fov;	/* the field of view across, an angle */
extern Sint32 scene_roll;
extern Float scene_shift_x;	/* the projection's shift across */

/* an angle in degrees as the library's: 0x10000 a turn */
#define DEG_ANG( n )	( ( Sint32 )( ( n ) * 65536.0f / 360.0f + 0.5f ) & 0xffff )

extern VEC3 eye_now[3];	/* where each view's eye is to be, as the camera's modes set it */
extern VEC3 target_now[3];	/* and the point it is to look at */
extern void scr_work_init( void );
extern void scr_move( void );
extern void scene_cam_move( void );
extern void GTrPrint( Uint8 cx, Uint8 cy, Sint32 pal, const char *fmt, ... ) ;
extern void scr_debug_print( void ) ;
extern void scr_eye_move( Uint8 no, Sint32 time ) ;
extern void scr_target_move( Uint8 no, Sint32 time ) ;
extern void scr_dummy2( void ) ;
extern void scr_dummy3( void ) ;
extern void scr_eye_goal_set( VEC3 pos ) ;
extern void scr_eye_goal_chase( VEC3 pos ) ;

/* scr.c */
extern void scr_matrix_set( void ) ;	/* the camera for the stage */
extern void scr_2d_view_set( void ) ;

/* scr_scene.c */
extern void scene_cam_cont_init( void ) ;
extern void scene_cam_cont_move( void ) ;
extern void scene_cam_hold( void ) ;	/* the screen's place, kept */

/* scr_cam.c */
extern void scene_cam_init( void ) ;
extern void scene_cam_matrix_set( void ) ;

/* scr_select.c */
extern void spline_weight( Float t, Float *w0, Float *w1, Float *w2 ) ;

/* the curve's description for nlBezierCurve: the points' count is behind a pointer */
typedef struct BEZ_HEAD {
	Sint32	unk_00;
	Sint32	*count;
	Sint32	*unk_08;
} BEZ_HEAD ;
extern void nlBezierCurve( const VEC3 *pts, VEC3 *out, const BEZ_HEAD *head, Float t ) ;

#ifndef WORK_ORDER	/* work.c lays these out in its own order */
extern COL_WORK col_work[128] ;
extern Uint16 col_send_buff[128 * 16] ;	/* the palette lines sent */
extern SCR_WORK scr_work ;
extern STAGE_WORK stage_work ;
#endif

#endif
