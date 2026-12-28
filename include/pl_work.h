/* A fighter's work (PLAYER_WORK), with the fields found so far at their offsets. */
#ifndef PL_WORK_H
#define PL_WORK_H

#include "ver.h"
#include "types.h"
#include "nl.h"
#include "fighter.h"
#ifdef PL_WORK_PAD_SW
#include "key.h"
#endif

/* a command being read from the stick and buttons */
typedef struct COM_WORK {
	Sint8	pl_check_no ;		/* 000: the step reached, an index of the reader's jump table */
	Sint8	pl_check_ptr ;		/* 001: the command's word read next; a turn's way reached */
	Sint8	pl_check_dir ;		/* 002: a turn's way, 1 or -1; a mash's count of the second buttons */
	Sint8	pl_check_timer ;		/* 003: the game steps left for the command's next one */
	Sint8	pl_sw_flag ;	/* 004: set by a move just before it reads the command: the stick is read by the facing (pl_sw_buff), not by the opponent's side (pl_sp_buff); a mash's count of the heavy buttons */
	Uint8	pl_check_ok ;	/* 005: 2 when the command is done, then counted down */
	Sint16	pl_check_cnt ;		/* 006: the buttons that finished it; a turn's quarters left, a hold's steps */
} COM_WORK ;

/* command n of w's, read by a check of a move's command: Pro keeps it in a local, cw, for the move's strength; the original
   has no such need. COMMAND goes with the check's locals. */
#ifdef CVS1
#define COMMAND( n )
#define CW( n )	&w->com_w[n]
#else
#define COMMAND( n )	COM_WORK *cw = &w->com_w[n] ;
#define CW( n )	cw
#endif

/* A fighter's place and speeds. Pro keeps them as 16.16 numbers, the place in xyz, of its own; the original
   Capcom vs. SNK as Floats, the place in pos, as any other work's. The code is the same:
   SPD       a number of dots, as a speed or a place (DOTS a number worked out)
   SPD16     the same, which the original writes in 16.16 and divides: `+0x50000 / 65536.0f`. SHC doesn't fold the
             unary plus, so the division is done as the game runs
   FROM16    a speed from a table of 16.16 numbers
   FIX, PIX  a place, to be moved by a speed, and its whole dots (in the original, the place itself)
   FIX_CLR   clears what is under a dot, after PIX is set
   SDOT      holds a number of dots: whole ones in Pro */
#ifdef CVS1
typedef Float	SPEED ;
typedef Float	SDOT ;
typedef Float	FIXED ;
typedef VEC3	XYZ ;
#define xyz	pos
#define SPD( n )	( ( Float )( n ) )
#define SPD16( n )	( +( Sint32 )( ( n ) * 65536.0 ) / 65536.0f )
#define FROM16( n )	( ( n ) / 65536.0f )
#define FIX( v )	( v )
#define PIX( v )	( v )
#define PIX16( v )	( ( Sint16 )( v ) )	/* its whole dots */
#define FIX_CLR( v )
#define DOTS( n )	( n )
#else
typedef Sint32	SPEED ;
typedef Sint16	SDOT ;
typedef union {
	Sint32	l ;
	struct { Uint16 l ; Sint16 h ; } w ;
} FIXED ;
typedef struct {
	FIXED	x, y, z ;	/* across, up, and away */
} XYZ ;
#define SPD( n )	( ( Sint32 )( ( n ) * 65536.0 ) )
#define SPD16( n )	SPD( n )
#define FROM16( n )	( n )
#define FIX( v )	( v ).l
#define PIX( v )	( v ).w.h
#define PIX16( v )	( v ).w.h
#define FIX_CLR( v )	( v ).w.l = 0
#define DOTS( n )	( ( n ) << 16 )
#endif

/* a table's 16.16 number, which FROM16 reads */
#define TBL16( n )	( ( Sint32 )( ( n ) * 65536.0 ) )
/* a table's dots in 8.8 in the original */
#define TBL8( n )	VER( ( n ), ( n ) * 256 )
#define FROM8( n )	VER( ( n ), ( n ) / 256.0f )

/* a jump's speeds and their changes each step, the work's rate_x to rate_gy for one way */
typedef struct JUMP_SPD {
	SPEED	rate_x, rate_y, rate_gx, rate_gy ;
} JUMP_SPD ;

/* a fighter's jumps: straight up, forward and back */
typedef struct JUMP_SPD_TBL {
	JUMP_SPD	way[3] ;
} JUMP_SPD_TBL ;

/* a box of a fighter's: its place from the fighter's, and its half width and height. The push boxes,
   the body boxes and each attack's box are all laid out so. */
typedef struct HIT_BOX {
	Sint16	atari_dx, atari_dy, atari_lx, atari_ly ;
} HIT_BOX ;

/* a frame's boxes, eight bytes in pat_tbl_top: its body boxes in head_tbl_ptr, body_tbl_ptr and foot_tbl_ptr,
   its push box in oshi_tbl_ptr and the box it is caught by; 0 none */
typedef struct FRAME_BOX {
	Uint8	head ;	/* 000 */
	Uint8	body ;	/* 001 */
	Uint8	foot ;	/* 002 */
	Uint8	oshi ;	/* 003 */
	Uint8	catch ;	/* 004 */
	Uint8	dummy1, dummy2, dummy3 ;	/* 005: spare */
} FRAME_BOX ;

/* a frame's first word: its timer and flags, or after a frame with FRAME_LOOP, where the
   animation goes on, from the start of the fighter's data (PL_DATA_WORK's bin_tbl) */
typedef union FRAME_HEAD {
	struct {
		Sint8	chr_cnt ;	/* 000: its time in steps (the work's cg_ctr) */
		Sint8	seq_type ;	/* 001: FRAME_END, FRAME_LOOP (the work's cg_end_flag) */
		Sint8	chr_type0 ;	/* 002: copied to the work's cg_prm */
		Sint8	chr_type1 ;	/* 003: and cg_type */
	} b ;
	Sint32	loop_ofs ;
} FRAME_HEAD ;
#define FRAME_END	0x40	/* the last frame: the animation stops on it */
#define FRAME_LOOP	0x80	/* the next frame is the loop's offset */

/* a frame of a fighter's animation */
typedef struct FRAME_DATA {
	FRAME_HEAD	head ;	/* 000 */
	Sint16	pno ;		/* 004: the picture, the work's spr_no */
	Sint16	snd_req ;	/* 006: a sound at this frame (pl_chr_tbl_sd), -1 none */
	Uint8	hit_no ;	/* 008: the body boxes, in the fighter's pat_tbl_top; set while its attack is out */
	Uint8	atck_no ;	/* 009: the attack, in the fighter's hit_data_tbl */
	Uint8	zip_no ;	/* 00a: the fighter's frame_act, in its frame_act_tbl */
	Uint8	land_high ;	/* 00b: the height of its feet over its y, for the landing checks; Benimaru's loose part's picture (shl27_init.c) */
	Uint8	pl_free ;	/* 00c: a number for the character's own code at this frame, 0 for none: an effect's picture, place or kind, Morrigan's bats' mode (shl14_bat.c) */
	Sint8	guard ;		/* 00d: how the frame guards; -1 for no body */
	Uint8	fm_no ;	/* 00e: copied to the work's fm_no */
	Uint8	unk_0f ;	/* 00f: read by nothing */
	Uint8	catch_no ;	/* 010: where a throw holds the one it throws, its CATCH_POS */
	Uint8	ef_pos_no ;	/* 011: its places for the effects round the fighter, in PL_DATA_HEAD's ef_pos_tbl */
	Uint8	free_no ;	/* 012: the animation of the fighter's part drawn just behind him, in his effects' table, 0 for none (free_char_set); Morrigan's, her bats' pose */
	Uint8	efct_no ;	/* 013: and of the one just in front; some characters' a step of their own */
} FRAME_DATA ;

/* four bytes a fighter's frame picks (its zip_no), the fighter's frame_act */
typedef struct FRAME_ACT {
	Sint8	unk_00 ;
	Sint8	hs_cancel ;	/* 001: not 0 lets hs_char_move move the animation */
	Sint8	unk_02 ;
	Sint8	yoke_no ;	/* 003: the frame's dodge, in the computer's dodge tables; below 0 none */
} FRAME_ACT ;

/* a frame of an effect's short animation */
typedef struct EF_FRAME {
	FRAME_HEAD	head ;	/* 000 */
	Sint16	pno ;		/* 004: the picture */
	Sint16	snd_req ;	/* 006: a sound at this frame, -1 none */
} EF_FRAME ;


/* a fighter's stick and buttons for the frame */
typedef struct PL_SW {
	Uint16	new;		/* held this frame */
	Uint16	old;		/* held the frame before */
	Uint16	on;		/* newly pressed */
	Uint16	on1;		/* newly pressed the frame before */
	Uint16	off;		/* let go */
	Uint16	trg;		/* changed */
} PL_SW;

/* an entry of a ranking: a game's team, its name and its score */
typedef struct RANK_DATA {
	Sint8	pl_type[4];	/* 000: the team's characters */
	Sint8	name[4];	/* 004: the name entered, as letter numbers */
	Sint32	score;		/* 008 */
	Sint32	gp_point;	/* 00c */
	Sint8	ending;		/* 010: Sys->next_ending as it was made */
	Sint8	wins;		/* 011: the side's win_cnt */
	Sint8	mark_no;	/* 012: the grade the side had most (of its gp_mark_cnt [1] to [4]) */
	Sint8	groove;		/* 013 */
	Sint16	mark_cnt;		/* 014: and its count */
	Sint8	default_flag;	/* 016: 1 when made with the game's default settings */
	Uint8	unk_17;
} RANK_DATA;

/* the animations' head, at a fighter's bin_tbl: the offsets of its tables from it */
typedef struct PL_CHAR_HEAD {
	Sint32	grp_tbl;	/* 000: the fighter's own, a table of its groups (char_tbl) */
	Sint32	unk_04;
	Sint32	shot_tbl;	/* 008: its shots', a table for ef_char_set */
	Sint32	ef_tbl;		/* 00c: its effects', a table for ef_char_set */
} PL_CHAR_HEAD;

/* a fighter's data in memory, set by pl_data_set */
typedef struct PL_DATA_WORK {
	Uint8	*cell_adrs;	/* 000: its pictures' cells, packed: their offsets first */
	Uint8	*spr_adrs;	/* 004: its pictures, each a count and its cells: their offsets first */
	Uint16	*col_data;	/* 008: its colours: lines of 16, the first line skipped by vms_col_set */
	struct NLthd *eff_thd;	/* 00c: its effects' textures, or NULL */
	Uint8	*bin_tbl;	/* 010: the unpacked data's first parts: the animations' head */
	Uint8	*bin_hit;	/* 014: the unpacked data's head (PL_DATA_HEAD): the boxes, attacks and holds */
	Uint8	( *se_tbl )[8];	/* 018: its pack's sounds, rows of SE_DATA (pl_data_set, from sound.c's pl_se_tbl) */
	Uint8	*bin_tem;	/* 01c: the computer's scripts' head */
	Uint8	*bin_emt;	/* 020: the computer's first scripts, standing by, by its rank (em_taiki) */
	Uint8	*bin_ema;	/* 024: its second, attacking (em_atck) */
	Uint8	*bin_emy;	/* 028: its third, dodging, by the opponent's frame (em_yoke) */
	Uint8	*bin_eme;	/* 02c: its answers */
	Uint8	*bin_emr;	/* 030: its chances (kakuritu_sub) */
	Uint8	*bin_eml;	/* 034: its sub-scripts (em_readc) */
	Uint8	*bin_em0;	/* 038: Geese's second, in place of bin_ema while ex_flag is set */
	Uint8	*bin_em1;	/* 03c */
} PL_DATA_WORK;

/* a fighter's routine_0 */
#define PL_APPEAR	0	/* its start, before the entrance */
#define PL_FIGHT	1

/* its routine_1 as it fights: what it does (pl_move0 to pl_move7) */
#define PL_ACT_FREE	0	/* its own moves, by routine_2 */
#define PL_ACT_DAMAGE	1	/* hit */
#define PL_ACT_THROW	2
#define PL_ACT_THROWN	3
#define PL_ACT_WIN	4
#define PL_ACT_TIME_OVER	5	/* out of time */
#define PL_ACT_LOSE	6	/* beaten */
#define PL_ACT_APPEAR	7	/* the entrance */

/* and its routine_2 in PL_ACT_FREE (pl_mv00 to pl_mv0D), after the routines that set each */
#define PL_MV_NORMAL	0	/* standing or crouching */
#define PL_MV_SIT	1	/* down to a crouch, or up from it */
#define PL_MV_WALK	2
#define PL_MV_JUMP	3
#define PL_MV_TURN	4
#define PL_MV_ATCK	5	/* a normal attack */
#define PL_MV_GUARD	6
#define PL_MV_SPECIAL	7
#define PL_MV_SUPER	8
#define PL_MV_DASH	9
#define PL_MV_ESCAPE	10
#define PL_MV_GAUGE_UP	11	/* the gauge charged */
#define PL_MV_ATCK_END	13	/* an attack's end, or one blocked */

/* The offsets are Pro's (0x614 bytes). The original's work, 0x60c, has no xyz, and so its fields after that are
   0x0c earlier (from land_pos 0x0a, from chrno 0x08; 0x0d to 0x0f between pl_piyo_ctr and pl_yure_x). */
typedef struct PLAYER_WORK {
	Uint8	be_flag;	/* 000 */
	Uint8	pl_type;	/* 001: a fighter's character */
	Uint8	pl_no;	/* 002: the side it belongs to; its own matrix, by number; a piece's number in its menu */
	Uint8	chain_no;	/* 003: the list it is in */
	Uint8	routine_0;	/* 004 */
	Uint8	routine_1;	/* 005 */
	Uint8	routine_2;	/* 006 */
	Uint8	routine_3;	/* 007: a step: an index into a table */
	struct PLAYER_WORK *work_prev;	/* 008: the work before it in its list, or the next free one */
	struct PLAYER_WORK *work_next;	/* 00c: the work after it in its list */
	void	( *jmp_addr )( struct PLAYER_WORK *w );	/* 010: the routine its list runs each frame */
	struct PLAYER_WORK *ef_w;	/* 014: the effect work it keeps hold of */
	struct PLAYER_WORK *master_add;	/* 018: an effect's: the fighter or work that made it */
	Sint16	timer0;	/* 01c */
	Sint16	timer1;	/* 01e */
	Uint8	type;	/* 020: a move's kind (its table's index) */
	Uint8	type0;	/* 021: beside type: a ranking model's colour */
	Sint8	dir;	/* 022 */
	Uint8	id;		/* 023: a work's own number among its kind */
	Sint8	obj_prio;	/* 024: the priority its sprite is drawn at */
	Uint8	pl_color;	/* 025: a fighter's colour; a ranking model's line */
	Uint16	obj_no;	/* 026: its model's number in the scene's (scene_head->obj[obj_no]) */
	VEC3	pos;		/* 028: its place: x across (the camera follows it), y up, z */
	Sint32	rot[3];	/* 034: the turns about x, y and z */
	Sint16	disp_ofs_x;	/* 040: the point its picture turns about, from its place */
	Sint16	disp_ofs_y;	/* 042 */
	VEC3	scale;		/* 044 */
	VEC3	spd;	/* 050: its step each frame, added to pos or scale; for some works a place it moves from, or angles */
	union {
		VEC3	v;	/* the step's change each frame; for some works the place it moves to */
		VEC2	scale;	/* an effect's size, across and up (part_cel_set) */
		VEC2	step;	/* stage 3's swaying pieces: the steps of their sways' angles */
	} acc;		/* 05c */
	NLCOLOR	col;	/* 068: its colour: a, how solid it is drawn, 0 to 1, and r, g and b */
	void	*obj;		/* 078: the model drawn */
	Uint32	draw_type;	/* 07c: how it is drawn: flags */
	Uint32	trans_type;	/* 080: how Work_trans draws it: the low 4 bits its kind, 0x700 the camera, 0x30 a stage's zoom */
	Uint8	src_mode;	/* 084: blend source of the draw (nlSetTrnslMode) */
	Uint8	dst_mode;	/* 085: and destination */
	Uint8	vtx_num;	/* 086: a strip model's vertices */
	Sint8	master_id;	/* 087: the side it belongs to */
	SPEED	rate_x;	/* 088 */
	SPEED	rate_y;	/* 08c */
	SPEED	rate_gx;	/* 090 */
	SPEED	rate_gy;	/* 094 */
#ifndef CVS1
	XYZ	xyz;	/* 098: a fighter's place: x, y (up) and z */
#endif
	Uint8	local_work[0x40];	/* 0a4: the character's own work */
	NLsprarg	tile;	/* 0e4: the picture drawn by nlSprPut: its place (pl_move_2 sets x, y, z from xyz, and the angle from catch_ang) and size, alpha (trnsl), flips */
	Sint16	disp_flag;	/* 134: whether it is drawn: cleared as a game starts */
	Sint16	color_flag;	/* 136: set with obj_color */
	Sint16	obj_color;	/* 138: its palette, kept as each fight's set-up clears the work */
#ifdef CVS1
	Sint16	chr_dir;
	Uint8	unk_13b[4];
#else
	Uint8	chr_dir;	/* 13a: the way it faces: set when it faces left; turns pl_sw_buff */
	Uint8	unk_13b[0x140 - 0x13b];
#endif
	Uint8	range_u;	/* 140: its reach up from xyz, for the screen checks */
	Uint8	range_d;	/* 141: down */
	Uint8	range_l;	/* 142: to the sides */
	Uint8	range_r;	/* 143 */
	Sint8	cg_type;	/* 144 */
	Sint8	cg_prm;	/* 145 */
	Sint8	cg_ctr;	/* 146 */
	Sint8	cg_end_flag;	/* 147 */
	Sint16	spr_no;	/* 148: the picture drawn, -1 none */
	Uint8	fm_no;	/* 14a: the frame's: stage 13's spark a step asks for, by kind (st13_main), cleared once set */
	Uint8	unk_14b;
	FRAME_DATA	*code_ptr;	/* 14c: its animation's frame */
	Sint32	table_no;	/* 150: the animation table shown on the debug screen */
	PL_DATA_WORK	pl_data;	/* 154: its data in memory, kept as each fight's set-up clears the work */
	Uint8	muteki_flag;	/* 194: set by a move while it can't be hit */
	VER( Sint8, Uint8 )	muteki_timer;	/* 195: the steps it can't be hit for */
	Uint8	atck_level;	/* 196 */
	Uint8	atari_ok_bit;	/* 197: the body boxes its attack hit, one bit each: head 1, body 2, foot 4 */
	Sint16	damage_new;	/* 198: its vitality */
	Sint16	damage_old;	/* 19a */
	Sint16	damage_max;	/* 19c: its vitality at its most */
	Sint16	timer;	/* 19e: a move's own count; a dizzy's steps */
	Uint8	no_hit_flag;	/* 1a0: set once its attack may hit no more (its hits or its time used up), till it is cleared; the computer then ignores a shot */
	Sint8	hs_timer;	/* 1a1: the steps it stops for at a hit */
	Sint8	shell_vs_refrect;	/* 1a2: a shot's: -1 one that sends shots back, 1 one that can be sent back, 0 neither */
	Sint8	shot_one_hit;	/* 1a3: a shot's: 1 one that ends at its first hit whatever its vitality */
	Sint8	reflect_flag;	/* 1a4: a shot's: set once it is sent back, now the other side's */
	Sint8	hit_flag;	/* 1a5 */
	Sint8	baigaeshi_ok;	/* 1a6: a shot's: 1 one Yamazaki's Baigaeshi can take */
	Sint8	pl_catch_prio;	/* 1a7: the thrown's: 1 drawn in front of its thrower, 0 behind */
	Uint8	dm_rate;	/* 1a8: the damage it does, by its ratio: 0 to 3; 1 in the attract's fight */
	Sint8	all_hit_ok;	/* 1a9 */
	Sint8	catch_flag;	/* 1aa: in a throw: 1 throwing, -1 thrown; the thrower moves first */
	Sint8	counter_flag;	/* 1ab: set by a counter hit: hit in its attack; cleared each step */
	Sint8	shell_no_death;	/* 1ac: a shot's: 1 one that goes on through what it hits; it doesn't slow the fight */
	Sint8	poison_dm_flag;	/* 1ad: set by a poisoning hit */
	Uint8	unk_1ae[0x1b0 - 0x1ae];
	HIT_BOX	*head_tbl_ptr;	/* 1b0: its body boxes, head, body and foot, by the frame's pat_tbl_ptr */
	HIT_BOX	*body_tbl_ptr;	/* 1b4 */
	HIT_BOX	*foot_tbl_ptr;	/* 1b8 */
	HIT_BOX	*oshi_tbl_ptr;	/* 1bc: its push boxes */
	struct HIT_DATA	*atck_tbl_ptr;	/* 1c0: its attacks, by the frame's atck_no */
	FRAME_BOX	*pat_tbl_top;	/* 1c4: the table pat_tbl_ptr points into, by the frame's hit_no */
	FRAME_BOX	*pat_tbl_ptr;	/* 1c8: the frame's boxes */
	Uint8	unk_1cc;
	Sint8	win_flag;	/* 1cd: the round's end: 1 it won, 2 it lost, -1 a draw, 0 not yet */
	Uint8	unk_1ce[0x1e5 - 0x1ce];
	Sint8	jump_flag;	/* 1e5 */
	Sint8	old_jump_flag;	/* 1e6: jump_flag as the step starts: it isn't pushed */
	Uint8	unk_1e7[0x1f1 - 0x1e7];
	Uint8	dam_r_no;	/* 1f1: a reaction's step: 6 while it is dizzy */
	Sint8	dam_type;	/* 1f2: -1 while it guards */
	Uint8	unk_1f3;
	Uint8	damage_back;	/* 1f4: how far it is knocked back */
	Uint8	damage_pow;	/* 1f5 */
	Uint8	unk_1f6;	/* 1f6: 2 as the computer's special move or super starts with a reversal open (emsub1); never read */
	Uint8	unk_1f7;
	Sint8	shot_dm_flag;	/* 1f8: set as a shot hits it (shl_slow_ck), cleared each step */
	Uint8	unk_1f9;
	Uint8	tobi_cnt;	/* 1fa: the times it has been knocked into the air before it recovers; an attack hits it there up to its max_combo */
	Uint8	dm_dm_cnt;	/* 1fb: the hits of the combo it is taking */
	Uint8	shock;	/* 1fc: the way it is knocked (shock_set) */
	Uint8	ex_flag;	/* 1fd: it is the EX form, with other moves and commands: the member's team_ex; 0 in the attract's fight */
	Uint8	guard_buff;	/* 1fe: set as it guards a hit */
	Uint8	damage_vec;	/* 1ff */
	Uint8	dm_vec_type;	/* 200: the column of dm_vec_no_tbl its speeds are read by as it is knocked away (dm_rate_set); only cleared */
	Uint8	elem_disp;	/* 201: the element whose glow it shows (ef_fire_set), 0 none */
	Sint8	catch_dm_flag;	/* 202: set as a throw takes it (catch_out), cleared by a hit or as it recovers; never read */
	Uint8	no_catch_cnt;	/* 203 */
	Uint8	combo_max_cnt;	/* 204: the most hits of its combos */
	Uint8	hit_type;	/* 205: the atck_type of the attack that last hit it, which can't hit it again */
	Sint8	pl_damage_flag;	/* 206 */
	Uint8	no_hit_back;	/* 207: set by some moves: the opponent it drives against the screen's edge doesn't push it back */
	Uint8	unk_208;	/* 208: only cleared, with a move's flags */
	VER( Sint8, Uint8 )	shl_hit_flag;	/* 209: its shot met: 1 hit, -1 guarded; -1 also on the one a shot hits */
	Uint8	hit_back_req;	/* 20a: set as it bounces back off the one it hit (Blanka's rolls, Cammy's Cannon Spike): at the screen's edge it then pushes the other off even in the air */
	Uint8	dm_elem;	/* 20b: the element of the hit it took, while it lasts */
	Uint8	blade_use;	/* 20c: set for a fighter with a blade or claws: its hits' sparks are a cut's */
	Uint8	pl_guard_req;	/* 20d: set by a super's start (super_nando) and some specials: the computer takes the attack as one that will reach it */
	Uint8	sit_grd_req;	/* 20e */
	Uint8	dm_slide_flag;	/* 20f: set while it slides along the floor, knocked down; never read */
	Uint8	pl_oshi_flag;	/* 210: set on both as their push boxes meet (oshi_check) */
	Uint8	pl_oshi_prio;	/* 211: set by a roll, its own or the opponent's, and by two moves against the wall; never read */
	Uint8	unk_212;	/* 212: only cleared, with a move's flags */
	Sint8	pl_piyo_flag;	/* 213: set while it is dizzy */
	Sint8	unk_214;	/* 214: set as it is dizzied, cleared by the hit that ends it; never read */
	Uint8	stun_point;	/* 215: its stun, from the hits' piyo_pnt; dizzy at stun_max */
	Uint8	stun_max;	/* 216: raised 5 each time */
#ifdef CVS1
	Sint8	pl_piyo_ctr;
#else
	Uint8	unk_217;
	Sint16	pl_piyo_ctr;	/* 218: cleared as it is dizzied */
#endif
	Uint8	guard_rec_wait;	/* 21a: steps after a hit before the guard comes back (120) */
	Sint8	guard_max;	/* 21b: its guard at its most */
	Sint8	guard_point;	/* 21c: its guard, broken below 0 */
	Sint8	guard_rec_timer;	/* 21d: steps to the guard's next point, by its level (gc_ctr_set) */
	Sint8	guard_break_flag;	/* 21e: set as its guard breaks */
	Sint8	grd_disable;	/* 21f: while set it can't guard */
	Uint8	pl_special_req;	/* 220: set while its super's start stops the fight */
#ifndef CVS1
	Uint8	reversal_flag;	/* 221: set the step a reversal starts; cleared each step */
#endif
	Uint8	reversal_ok;	/* 222: cleared as a hit takes it */
	Uint8	cancel_cnt;	/* 223: the steps in which its attack may be cancelled into another, counted down (CANCEL on the debug display) */
	Uint8	fdash_flag;	/* 224: set while the forward dash's command is read */
	Uint8	bdash_flag;	/* 225: and the back dash's */
	Sint8	sjump_flag;	/* 226: the jump: 0 a jump, 1 a super jump */
	Sint8	chain_flag;	/* 227: set as its attack starts as a chain */
	Uint8	pl_atck_flag;	/* 228 */
	Uint8	unk_229;	/* 229: only cleared, by a hit */
	Sint8	down_timer;	/* 22a: the steps it lies down for */
	Uint8	out_range_flag;	/* 22b: set by a move while the screen's edges do not hold it */
	Uint8	scr_stop_req;	/* 22c: set by a move while the screen holds still */
	Sint8	hit_back_timer;	/* 22d: the steps it has been pushed back for; below 8, a move may start from standing free (pl_sp_ok_ck3) */
	Uint8	hit_back_flag;	/* 22e: set while a hit pushes it back */
	Uint8	pl_dead_vc_time;	/* 22f: cleared as a fighter is set up */
	Sint8	pl_yure_timer;	/* 230: the steps it shakes for */
	Uint8	unk_231;
	SDOT	pl_yure_x;	/* 232: its shake, 1 and -1 by turns */
	Uint8	pl_appear_end;	/* 234 */
	Uint8	pl_rensya_flag;	/* 235: set while its attack is one the computer need not dodge */
	Uint8	pl_chr_dir;	/* 236: set while the opponent is on its left; turns pl_sp_buff */
	Uint8	pl_stand_flag;	/* 237 */
	Uint8	unk_238;
	Uint8	down_flag;	/* 239 */
	Uint8	pl_sleep_flag;	/* 23a: set as it is left lying down; never read */
	Uint8	power_up_flag;	/* 23b: set while SNK's groove is at its MAX */
	Uint8	pl_shl_cnt;	/* 23c: the shots of its own out */
	Uint8	pl_ism_flag;	/* 23d: the groove it fights with: 0 Capcom's (a gauge of 0x90), 1 SNK's (100) */
	Uint8	unk_23e;
	Uint8	swalk_flag;	/* 23f: set, it may walk while crouching; no fighter does */
	Uint8	win_pause_no;	/* 240 */
	Uint8	pl_touroku_flag;	/* 241: set as an attack is chained from another (pl_atck_move) */
	Uint8	unk_242[2];
	Uint8	sp_cancel_cnt;	/* 244: the same into a special move (SP_CANCEL on the debug display) */
	Sint8	nage_status;	/* 245 */
	Uint8	pl_nando;	/* 246: the computer's level */
	Sint8	ukemi_disable;	/* 247: set while a throw on it can't be escaped */
	Sint8	square_flag;	/* 248: set for a character drawn at its pictures' own width (pl_spr_x1_tbl) */
	Uint8	kabe_flag;	/* 249: at the screen's edge: 1 the left, 2 the right, 0 neither (pl_range_ck) */
	Sint16	em_target_dist;	/* 24a: the distance to the opponent */
	Uint8	pl_sex;	/* 24c: 1 for a woman */
	Uint8	sp_gauge;	/* 24d: the groove's power gauge */
	Sint8	sp_gauge_timer;	/* 24e: the steps to the charge's next point, or to the next lost at the MAX */
	Sint8	sp_gauge_lv;	/* 24f: how far the charge has sped up, 0 to 15 */
	Uint16	pl_sp_kind;	/* 250 */
	Uint8	em_no_wait;	/* 252: while set the computer reacts at once (emsub1's hansya_set) */
	Uint8	unk_253;
	Sint16	hit_mark_x0;	/* 254: where the boxes met (hit_range_ck): x of the attack's box, x of the body's, then their y */
	Sint16	hit_mark_x1;	/* 256 */
	Sint16	hit_mark_y0;	/* 258 */
	Sint16	hit_mark_y1;	/* 25a */
	Uint16	head_dist;	/* 25c: how far apart they were, in x and y, for each body box: the nearest is taken */
	Uint16	body_dist;	/* 25e */
	Uint16	foot_dist;	/* 260 */
	Uint16	head_x0;	/* 262: where an attack last met its head box: hit_mark_x0, hit_mark_y0, hit_mark_x1, hit_mark_y1 */
	Uint16	head_y0;	/* 264 */
	Uint16	head_x1;	/* 266 */
	Uint16	head_y1;	/* 268 */
	Uint16	body_x0;	/* 26a: and its body box */
	Uint16	body_y0;	/* 26c */
	Uint16	body_x1;	/* 26e */
	Uint16	body_y1;	/* 270 */
	Uint16	foot_x0;	/* 272: and its foot box */
	Uint16	foot_y0;	/* 274 */
	Uint16	foot_x1;	/* 276 */
	Uint16	foot_y1;	/* 278 */
	COM_WORK	sys_com_w[5];	/* 27a: the dashes and the super jump */
	COM_WORK	com_w[16];	/* 2a2 */
	Uint8	unk_322[0x324 - 0x322];
	Sint32	catch_ang;	/* 324: the angle it is held at in a throw, 16 bits; the tile's angle follows it */
	const JUMP_SPD_TBL	*jp_rate_ptr;	/* 328: the jump's speeds and their changes, for each way */
	const SPEED	*walk_spd_tbl;	/* 32c: the walk's speeds, forward and back */
	const SPEED	*dash_rate_ptr;	/* 330: a step dash's speeds, x, y, gx and gy, forward then back */
	const SPEED	*roll_rate_ptr;	/* 334: the roll's speeds, forward then back */
	const SPEED	*escape_rate_ptr;	/* 338: the run's speed */
	struct HIT_DATA	*hit_adrs_buff;	/* 33c: the attack that hit it */
	struct PLAYER_WORK *hit_pl_buff;	/* 340: the work whose attack it was */
	Sint32	*char_tbl;	/* 344: its animations' table */
	FRAME_ACT	*frame_act;	/* 348: the frame's, by its zip_no */
	Uint8	unk_34c[0x358 - 0x34c];
	FRAME_ACT	*frame_act_tbl;	/* 358: every frame's */
	struct PLAYER_WORK *pl_shl_adrs;	/* 35c: the shot it threw last */
	Uint8	pl_dm_cnt;	/* 360: counted at each hit's place (hit_mark_set) */
	Uint8	nage_no_P;	/* 361: its throws by a punch and by a kick */
	Uint8	nage_no_K;	/* 362 */
	Uint8	nage_no_AP;	/* 363: and in the air */
	Uint8	nage_no_AK;	/* 364 */
#ifdef CVS1
	Uint8	unk_365[2];
	Sint8	aerial_timer;
	Uint8	unk_368[4];
#else
	Sint8	block_timer[3];	/* 365: for a parry, the steps one is ready for: standing, crouching, jumping (blocking_ok_ck). Nothing sets them, so none ever is */
	Sint8	block_disable[3];	/* 368: the same order: cleared as it parries and counted down; never set, never read */
	Uint8	unk_36b;
#endif
	Uint16	pl_chr_prio;	/* 36c: the weight pl_yusen_set gives its act; the higher is drawn in front */
	Uint8	catch_prio_keep;	/* 36e: while set pl_chr_prio is left as it is */
	Uint8	esc_cancel_cnt;	/* 36f: the steps (2) after an attack starts in which a roll is still taken */
	struct PLAYER_WORK *vs_player;	/* 370: the opponent */
	Uint8	unk_374[0x444 - 0x374];
	Uint8	em_r_no_0;	/* 444: the computer's, from here to em_r_top: the step of its mode */
	Uint8	em_r_no_1;	/* 445: the step of its script */
	Uint8	em_r_no_2;	/* 446: the kind of move a command started, which em_move waits on */
	Uint8	em_r_no_3;	/* 447: the wait within the kind */
	Uint8	em_status;	/* 448: the script set run, 0 to 3: standing by, attacking, dodging and answering */
	Uint8	em_level;	/* 449: the standing-by script's rank */
	Uint16	em_tbl_status;	/* 44a: a script's first word: what it does as it gets up (enemy_reset) */
	Uint16	em_r_buff0;	/* 44c: the command read: its group in the high byte, 0xff a jump */
	Uint16	em_r_buff2;	/* 44e: the command's first word: 0x1800 a special move in the air */
	Uint16	em_r_buff4;	/* 450: its second: the low two bits how a jump attacks, 0x80 off a wall */
	Uint16	em_r_buff6;	/* 452: its third: the distance a jump attacks from; the height in its low byte */
	Uint8	em_atck_req;	/* 454: em_r_buff4's low seven bits, a jump's kind */
	Uint8	em_dir;	/* 455: the way it walks or dashes: 0 in, 1 out, -1 a dash back */
	Uint8	unk_456;
	Uint8	em_pick_top;	/* 457: where in a script table its random pick starts */
	Uint8	unk_458;
	Uint8	em_if_cnt;	/* 459: the ifs of its script it is in */
	Uint8	unk_45a;	/* 45a: only cleared, as a jump starts */
	Uint8	em_eye_flag;	/* 45b: the answers it may give, a bit each */
	Uint16	em_tbl_keep;	/* 45c: em_tbl_status kept */
	Sint16	em_timer;	/* 45e: the steps a command waits */
	Sint8	em_eye_no;	/* 460: the answer picked */
	Uint8	em_table_no;	/* 461: the script picked */
	Uint8	em_comb_flag;	/* 462: an attack's request, left for cpu_req_ck */
	Uint8	unk_463;
	Uint8	em_atck_kind;	/* 464: set, a jump's attack waits for the height */
	Uint8	yoke_nai_flag;	/* 465: while set, it doesn't answer an attack (em_yoke_ck) */
	Uint8	em_sw_cnt;	/* 466: the selects of its script it is in */
	Uint8	unk_467;
	Uint16	*em_taiki;	/* 468: where each set's script is: standing by */
	Uint16	*em_atck;	/* 46c: attacking */
	Uint16	*em_yoke;	/* 470: dodging */
	Uint16	*em_eye;	/* 474: answering */
	Uint16	*em_read;	/* 478: the script read */
	Uint16	*em_r_top;	/* 47c: the standing-by script's start */
	Uint8	unk_480[0x488 - 0x480];
	SDOT	land_pos;	/* 488: the floor's height */
	Uint8	atck_status;	/* 48a: its attack's stance: 0 standing, 1 crouching, 2 in the air */
	Uint8	atck_kind;	/* 48b: an attack's button: 0 a punch, 1 a kick */
	Uint8	pl_dead_vc;	/* 48c: 1 as its vitality runs out, 2 once its KO is scored */
	Uint8	unk_48d;
	Uint16	atck_lever;	/* 48e: the stick and buttons its move started with, or the computer's attack's */
	Sint32	unk_490[2];
	Uint16	chrno;	/* 498: the animation group shown on the debug screen */
	Uint8	unk_49a[0x49c - 0x49a];
	Sint8	pl_r_no_0;	/* 49c: the side's entry (ENTRY_WAIT ...) */
	Sint8	pl_r_no_1;	/* 49d: the step within it */
	Sint8	pl_r_no_2;	/* 49e: the name entry's cursor, 0 to 3; 5 done */
	Sint8	pl_r_no_3;	/* 49f: the cursor's blink: set while it shows the letter */
	Sint16	pl_cnt0;	/* 4a0: the message flash, the continue count, the name entry's time, the game over's */
	Sint16	pl_cnt1;	/* 4a2: the message phase, the continue's frames per count, the name entry's idle time */
	Sint16	pl_cnt2;	/* 4a4: the letter under the name entry's cursor */
	Sint16	blink_timer;	/* 4a6: frames until the cursor's blink changes */
	Sint8	pl_flag;	/* 4a8: the side's bit, tested against the system's side masks (entry_flag, sanka_flag ...) */
	Uint8	unk_4a9;
	Sint8	pl_turbo_speed;	/* 4aa: set to 1 as the side enters (to_game_init) */
	Sint8	win_cnt;	/* 4ab: its wins in versus; copied to its ranking entry */
	Uint32	cont_credit;	/* 4ac: the credits counted when the continue started; a coin restarts the count */
	Uint32	cont_remain;	/* 4b0: and the coins toward the next credit */
	Uint32	score;		/* 4b4: its ranking entry's score; a continue counts in its last digit */
	Uint32	win_score;	/* 4b8: the score the win message shows, counted up from the match's start's */
#ifdef PL_WORK_PAD_SW
	/* the char test's work, which has the side's switches here whole */
	SW_WORK	pad_sw;		/* 4bc: a copy of Psw[side] */
#else
	PL_SW	pl_sw_buff;	/* 4bc: the stick and buttons, left and right turned by chr_dir */
	Uint16	unk_4c8;
	PL_SW	pl_sp_buff;	/* 4ca: the same, turned by pl_chr_dir, for the special moves' commands */
	PL_SW	pl_io_buff;	/* 4d6: as the side's switches give them (Csw) */
	Uint16	pl_io_repeat;	/* 4e2: the side's repeated keys (Csw's repeat) */
	Uint8	unk_4e4[0x4f4 - 0x4e4];
	Uint16	pl_sw_repeat;	/* 4f4: pl_io_repeat, copied with pl_sw_buff */
	Uint8	unk_4f6[2];
#endif
	PL_SW	atck_sw;	/* 4f8: pl_sw_buff as player_move_main keeps it for the moves */
	Uint8	unk_504[2];
	PL_SW	atck_sp_sw;	/* 506: pl_sp_buff, kept the same way */
	PL_SW	atck_io_sw;	/* 512: pl_io_buff, kept the same way: not turned by the facing */
	Uint8	unk_51e[0x534 - 0x51e];
	Sint8	team_pl_type[4];	/* 534: each member of the team's character, -1 after the last */
	Sint8	team_color[4];	/* 538: each member's colour */
	Sint8	team_order[4];	/* 53c: the order they fight in: each place's member, -1 after the last */
	Sint8	team_ex[4];	/* 540: whether each is the EX form */
	Sint8	team_ratio[4];	/* 544: each member's ratio, less one; dm_rate as it fights */
	Uint8	groove;		/* 548: the groove chosen: 0 Capcom's, 1 SNK's */
	Uint8	team_no;	/* 549: the member fighting */
	Sint8	team_cnt;	/* 54a: the members of the team */
	Sint8	super_fin_cnt;	/* 54b: the rounds it won by a super */
	Sint32	gp_point;	/* 54c: its points, 20000 as it enters and on a continue; in thousands for vms_task_pts_save */
	Uint8	gp_mark_cnt[5];	/* 550: how often it got each grade, the best first; the ranking entry keeps the most of [1] to [4] */
	Sint8	keep_sp_gauge;	/* 555: the power gauge its next fight starts with */
	Sint16	keep_damage_new;	/* 556: the vitality the winner's next fight starts with */
	Uint8	stage_tbl_type;	/* 558: the row of the computer's stages for the side, picked at random */
	Uint8	mode_tbl_type;	/* 559: and of its grooves */
	Uint8	cpu_tbl_type;	/* 55a: and of its teams */
	Sint8	my_stage_num;	/* 55b: the stage of the side's next match */
	Sint8	finish_kind;	/* 55c: the waz_kind of the attack that won its last round */
	Sint8	cont_cnt;	/* 55d: the continues, up to 9 */
	Sint8	boss_type;	/* 55e: the boss fought: 0, 1 or 2 */
	Sint8	last_pl_type;	/* 55f: the character of the side's last match */
	Sint8	cap_win_cnt;	/* 560: the side's matches won as a Capcom character */
	Sint8	snk_win_cnt;	/* 561: and as an SNK one */
	Sint8	vm_mes;		/* 562: the message about its card's points: 3 to 8, 0 none */
	Sint8	vm_step;	/* 563: the step of putting them on it */
	Sint16	card_points;	/* 564: the points a game put on the side's card, up to 999 */
	Sint16	vm_timer;	/* 566: and a wait's frames */
	Sint8	secret_stage_flag;	/* 568: set as the side's next stage is 14; never read */
	Sint8	beat_type;	/* 569: set as a match ends whose last opponent was Morrigan (1) or Nakoruru (2); never read */
	Sint8	boss_flag;	/* 56a: set on the computer's side as the boss team is made */
	Sint8	boss_stage;	/* 56b: the boss's stage */
	Sint16	quick_msg_timer;	/* 56c: its quick message's frames left */
	Sint8	quick_msg_no;	/* 56e: and the message, from 1, 0 none */
	Sint8	keep_r_no1;	/* 56f: its routine_1 and routine_2 when it was hit */
	Sint8	keep_r_no2;	/* 570 */
	Sint8	round_win_cnt;	/* 571: the rounds won in a single match */
#ifdef CVS1
	Uint8	unk_572;
#else
	Sint8	aerial_timer;	/* 572: steps from a hit in which it can be juggled past an attack's limit (tobi_cnt) */
#endif
	Uint8	unk_573[0x5a4 - 0x573];
	Sint8	pl_id;		/* 5a4: the side, 0 or 1 */
	Sint8	pl_enemy_flag;	/* 5a5: set while the computer plays it */
	Sint8	load_pl_type;	/* 5a6: the character to load */
	Sint8	unk_5a7;	/* 5a7: -1 as a game starts; never read */
	Sint32	*ram_adrs;	/* 5a8: where its file is loaded */
	Sint8	pl_disp_rank;	/* 5ac: the better of pl_sc_rank and pl_vs_rank, 5 for none */
	Sint8	pl_sc_rank;	/* 5ad: its place in the score's ranking, 5 for none */
	Sint8	pl_vs_rank;	/* 5ae: and in the wins', 5 for none */
	Sint8	rank_type;	/* 5af: the ranking it goes in: its team_cnt (1 to 3) */
	Sint8	ne_dec_flag;	/* 5b0: a bit for each letter of the name entered */
	Sint8	pl_demo_bit;	/* 5b1: bit 0 the hidden fighter was met */
	Sint16	super_rcv_time;	/* 5b2: the steps after a gauge change before it fills again, 120 */
	RANK_DATA	rank;	/* 5b4: its ranking entry */
	Uint32	vs_record[3];	/* 5cc: three counts, cleared as the side enters */
	Uint8	unk_5d8[0x614 - 0x5d8];
} PLAYER_WORK;

/* pl_r_no_0: a side's entry */
#define ENTRY_WAIT	0	/* empty: what it takes to join */
#define ENTRY_PLAY	1	/* playing */
#define ENTRY_CONT	2	/* the continue count */
#define ENTRY_NAME	3	/* the name entry */
#define ENTRY_OVER	4	/* game over */

/* a HIT_DATA's waz_kind */
#define WAZA_NORMAL	0	/* a normal attack */
#define WAZA_SPECIAL	1	/* a special move */
#define WAZA_SUPER	2	/* a super combo */
#define WAZA_NODEATH	3	/* one that can't KO; the code never asks for it */

/* an attack: its box, then its hit data */
typedef struct HIT_DATA {
	HIT_BOX	box ;	/* 000: its place from the fighter's, and its half width and height */
	Sint8	atck_pow ;	/* 008: its damage, below 0x80 (0x80 NoDeath) */
	Uint8	hit_back ;	/* 009: the hit fighter's damage_back */
	Uint8	atck_vec ;	/* 00a: the hit fighter's damage_vec */
	Sint8	atck_dir ;	/* 00b: the way the hit knocks, xored into the hit fighter's shock; 3 or 4 by the places */
	Sint8	piyo_pnt ;	/* 00c: its stun, of which half is added (piyo_calc) */
	Sint8	dmg_kind ;	/* 00d: the reaction of the fighter it hits */
	Uint8	atck_type ;	/* 00e: the attack's kind */
	Sint8	sound_No ;	/* 00f: the hit's sound (pl_hit_tbl_sd), -1 none; its kind also picks the sparks and the cry (6 to 8 and 21 a blade's) */
	Sint8	hs_kind ;	/* 010: the steps the two stop for, in hs_timer_tbl; -1 none */
	Sint8	sp_point ;	/* 011: a gauge amount; never read, as sp_point_set has its own */
	Sint8	kezuri ;	/* 012: chip damage: 0 for none when it is guarded */
	Sint8	waz_kind ;	/* 013: WAZA_NORMAL to WAZA_NODEATH */
	Sint8	hmk_kind ;	/* 014: not 0, no sparks where it hits or is guarded */
	Sint8	guard_ng ;	/* 015: 1, 2, 4: it can't be guarded standing, crouching, jumping */
	Sint8	block_ng ;	/* 016: can't be parried; never read, as nothing parries */
	Sint8	down_esc ;	/* 017: never read */
	Uint8	air_grd_dis ;	/* 018: never read; 0 in every attack */
	Uint8	aerial_time ;	/* 019: the hit fighter's aerial_timer */
	Sint8	grd_pnt ;	/* 01a: what a guard of it takes from the guard gauge: 0 by its damage */
	Sint8	quake_kind ;	/* 01b: the screen's shake (cam_shake_set), -1 none */
	Uint8	down_timer ;	/* 01c: the hit fighter's down_timer */
	Sint8	slow_type ;	/* 01d: never read; the slow motion is slow_time_set's own */
	Sint8	cancel_ok ;	/* 01e: never read */
	Sint8	max_combo ;	/* 01f: the juggle limit, against the hit fighter's tobi_cnt */
} HIT_DATA ;

/* a fighter's state when it was last hit: its routines, its attack's strength and the attack */
typedef struct HIT_ST {
	Uint8	routine_1 ;	/* 000 */
	Uint8	routine_2 ;	/* 001 */
	Uint8	routine_3 ;	/* 002 */
	Uint8	atck_level ;	/* 003: its atck_level then */
	Uint8	atck_hit ;	/* 004: its frame's attack (atck_no) then, 0 none */
	Uint8	guard_buff ;	/* 005: its guard_buff then: set as it guards a hit; a throw's, its opponent's */
} HIT_ST ;

/* the head of a fighter's unpacked data (pl_data's bin_hit): offsets from its start */
typedef struct PL_DATA_HEAD {
	Sint32	frame_act_tbl ;	/* 000: its frames' FRAME_ACTs */
	Sint32	frame_box_tbl ;	/* 004: its frames' boxes (FRAME_BOX) */
	Sint32	box_tbl ;	/* 008: a table of the offsets of its body boxes, head, body and foot, its push boxes and its attacks */
	Sint32	hit_data_tbl ;	/* 00c: its attacks, box_tbl's fifth, from which the code takes them */
	Sint32	catch_pos_tbl ;	/* 010: a table of the offsets of the thrown's places, by the one thrown's character */
	Sint32	unk_14 ;
	Sint32	ef_pos_tbl ;	/* 018: the offset of a table of places for the effects round the fighter (ATTR_SET), by its frame's ef_pos_no */
	Sint32	box_set_tbl ;	/* 01c: a table of the offsets of other sets of frame boxes, body boxes and attacks (pshl_tbl_set) */
} PL_DATA_HEAD ;

/* a place for an effect, from the fighter's place */
typedef struct ATTR_POS {
	Sint16	x, y ;
} ATTR_POS ;

/* a frame's four places, in PL_DATA_HEAD's ef_pos_tbl */
typedef struct ATTR_SET {
	ATTR_POS	pos[4] ;
} ATTR_SET ;

/* where a fighter holds the one it throws, at one of its frames (the frame's catch_no) */
typedef struct CATCH_POS {
	Sint16	x, y ;		/* 000: from the thrower's place */
	VER( Uint8, Sint8 )	rl_flag ;	/* 004: turned from the thrower's facing */
	Sint8	front_flag ;	/* 005: 1 the thrown is drawn in front of the thrower, 0 behind (its pl_catch_prio) */
	Uint8	no ;		/* 006: the thrown's picture (catch_char_set) */
	Sint8	angle ;		/* 007: its turn, a 256th of a circle */
} CATCH_POS ;


/* draw_type: how a work is drawn (the kinds in list_disp) */
#define OBJ_POS		0x0001	/* placed at pos */
#define OBJ_ROT_X		0x0002	/* turned on x by rot[0] */
#define OBJ_ROT_Y		0x0004	/* turned on y by rot[1] */
#define OBJ_ROT_Z		0x0008	/* turned on z by rot[2] */
#define OBJ_SCALE		0x0010	/* scaled by scale */
#define OBJ_TRNSL		0x0020	/* drawn see-through */
#define OBJ_TRNSL_MODE	0x0040	/* blended by its own src_mode and dst_mode */
#define OBJ_STRIP_TEX	0x2000	/* a strip of textured vertices, else coloured ones */
#define OBJ_FACE		0x0100	/* turned to face the camera */
#define OBJ_FACE_X		0x0080	/* and on x (kind 10) */
#define OBJ_FADE_COL	0x0400	/* drawn with its colour as the fade colour */
#define OBJ_AMB		0x0800	/* the fade colour lit by the ambient light */
#define OBJ_UV_SCROLL	0x4000	/* with an offset colour */
#define OBJ_SPR_TBL		0x8000	/* the sprite of its own is drawn by nlSprPut */
#define OBJ_OWN_MTX		0x10000	/* moved by its own matrix (pl_no's) */

/* a fighter's place some frames before, in a ring for his after-images (grv_ef.c) */
typedef struct AFTER_IMG {
	Sint16	pos_x, pos_y ;	/* 000 */
	Sint16	pno ;		/* 004: his picture */
	Sint16	chr_dir ;	/* 006 */
	struct AFTER_IMG *next ;	/* 008: the next in the ring */
} AFTER_IMG ;


#endif
