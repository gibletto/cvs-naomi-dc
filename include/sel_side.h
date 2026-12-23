/* The select's marks for each side (sel_side.c): what their works keep in local_work, and the
   colour they take from the cursor. */
#ifndef SEL_SIDE_H
#define SEL_SIDE_H


/* a mark's own work, from local_work */
typedef struct SEL_SIDE_LW {
	Uint8	unk_00[2];
	Uint8	side;		/* 002: the side it shows */
	Uint8	sub;		/* 003: which of the side's marks, or a number's digit */
	Uint8	cur;		/* 004: the side's cursor (Sys->sel_cur) as it last saw it, or the mark's place */
	Uint8	ratio;		/* 005: the ratio there as it last saw it */
	Uint8	chr;		/* 006: the character of the side's place as it last saw it */
	Uint8	place;		/* 007: the side's place (Sys->sel_member) as it last saw it */
	Uint8	pl_r_no;	/* 008: the side's fighter's routine as the mark was set */
} SEL_SIDE_LW;
#define SEL_LW( w )	( ( SEL_SIDE_LW * )( w )->local_work )

/* a picture of a side's lists of characters, from local_work */
typedef struct SEL_LIST_LW {
	Uint8	groove;		/* 000: the side's groove */
	Uint8	list;		/* 001: its list, the characters' ratio less one */
	Uint8	side;		/* 002 */
	Uint8	no;			/* 003: its place on the list */
	Uint8	cur;		/* 004: the list the side is on (Sys->sel_cur) as it last saw it */
	Uint8	place;		/* 005: the place on its list the cursor is on (Sys->sel_place), likewise */
	Uint8	chr;		/* 006: its character */
	Uint8	member;		/* 007: the member the side is choosing (Sys->sel_member), likewise */
	Uint8	unk_08;
	Uint8	unk_09;		/* 009: cleared, never read */
} SEL_LIST_LW;
#define SEL_LIST( w )	( ( SEL_LIST_LW * )( w )->local_work )

/* the mark's colour by the cursor: green, cyan, yellow and magenta */
#define SEL_COL( w, no ) \
	switch( no ){ \
	case 0 : \
		( w )->col.r = 0.0f ; \
		( w )->col.g = 1.0f ; \
		( w )->col.b = 0.0f ; \
		break ; \
	case 1 : \
		( w )->col.r = 0.0f ; \
		( w )->col.g = 1.0f ; \
		( w )->col.b = 1.0f ; \
		break ; \
	case 2 : \
		( w )->col.r = 1.0f ; \
		( w )->col.g = 1.0f ; \
		( w )->col.b = 0.0f ; \
		break ; \
	case 3 : \
		( w )->col.r = 1.0f ; \
		( w )->col.g = 0.0f ; \
		( w )->col.b = 1.0f ; \
		break ; \
	}

/* the same, paler */
#define SEL_COL2( w, no ) \
	switch( no ){ \
	case 0 : \
		( w )->col.r = 0.6f ; \
		( w )->col.g = 1.0f ; \
		( w )->col.b = 0.6f ; \
		break ; \
	case 1 : \
		( w )->col.r = 0.6f ; \
		( w )->col.g = 1.0f ; \
		( w )->col.b = 1.0f ; \
		break ; \
	case 2 : \
		( w )->col.r = 1.0f ; \
		( w )->col.g = 1.0f ; \
		( w )->col.b = 0.6f ; \
		break ; \
	case 3 : \
		( w )->col.r = 1.0f ; \
		( w )->col.g = 0.6f ; \
		( w )->col.b = 1.0f ; \
		break ; \
	}

#endif
