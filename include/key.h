/* The stick and buttons, as a side's switch words (SW_WORK) and a fighter's (PL_SW) hold them. A
   fighter's pl_sw_buff and pl_sp_buff have left and right turned by its facing: KEY_FORWARD is toward
   the opponent, KEY_BACK away. */
#ifndef KEY_H
#define KEY_H

#include "types.h"

#define KEY_START	0x8000
#define KEY_UP		0x2000
#define KEY_DOWN	0x1000
#define KEY_LEFT	0x0800
#define KEY_RIGHT	0x0400
#define KEY_FORWARD	0x0800
#define KEY_BACK	0x0400
#define KEY_LEVER	0x3c00	/* any direction */
#define KEY_LR		0x0c00	/* left or right */

#define KEY_LP		0x0200	/* light punch */
#define KEY_HP		0x0100	/* heavy punch */
#define KEY_P3		0x0080	/* the panel's third punch button, which the fighters don't use */
#define KEY_LK		0x0040	/* light kick */
#define KEY_HK		0x0020	/* heavy kick */
#define KEY_K3		0x0010	/* and its third kick button */
#define KEY_PUNCH	0x0300	/* either punch */
#define KEY_ATCK	0x0360	/* any of the four attack buttons */
#define KEY_BUTTON	0x03f0	/* any of the six buttons */
#define KEY_KICK	0x0070	/* any kick */

/* the switches of one side (Psw, Csw), or of the cabinet */
typedef struct SW_WORK {
	Uint16	new;		/* 000: held */
	Uint16	old;		/* 002: held the frame before */
	Uint16	on;		/* 004: newly pressed */
	Uint16	unk_06;
	Uint16	off;		/* 008: newly released */
	Uint16	unk_0a[8];
	Uint16	last;		/* 01a: the network game's: the keys of the frame before */
	Uint16	unk_1c[6];
	Uint16	trg_r;		/* 028: a pad's right trigger */
	Uint16	trg_l;		/* 02a: and its left */
	Sint16	a_x;		/* 02c: a pad's stick */
	Sint16	a_y;
	Uint16	unk_30[4];
	Uint16	repeat;		/* 038: held keys given again while they repeat (key_repeat) */
	Uint16	repeat_count;	/* 03a: the frames they have been held */
} SW_WORK;

#endif
