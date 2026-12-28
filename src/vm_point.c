/* The points a game put on each side's card, shown on the select and game-over screens: a window,
   a message for how the save went and, once saved, the points in three digits, as sprites. Then, on
   the Dreamcast, the picture shown as a replay loads and the pause: a side's start button, or its pad
   pulled out, holds the fight; its menus, the buttons' settings and the window they are drawn in. */
#include "nl.h"
#include "key.h"
#include "system.h"
#include "work.h"
#include "hit_work.h"
#include "sound.h"
#include "tex_load.h"
#include "attract.h"
#include "disp.h"
#ifdef TARGET_DC
#include "dc.h"
#endif
#ifdef TARGET_DC
#include "pl_work.h"
#include "scr.h"
#include "font.h"
#include "vms.h"
#include "vib.h"
#include "adx.h"
#include "shinobi.h"
#endif

#define VM_POINT_LIST	4	/* the sprites' list of works */
#define VM_POINT_TEX	11	/* their texture's number */
#define VM_POINT_FILE	( ( void * )0x0c5ec800 )	/* their textures, packed */
#define VM_POINT_THD	( ( NLthd * )0x0c57c000 )	/* and unpacked */

/* a sprite's picture, its place, its size and its corners in the texture */
typedef struct VM_POINT_SPR {
	Sint32	sprno ;
	Float	x, y, z ;
	Float	zm_x, zm_y ;
	Float	u0, v0, u1, v1 ;
} VM_POINT_SPR ;

static void vm_point_spr_set( PLAYER_WORK *w, int no ) ;
static void vm_point_move( PLAYER_WORK *w ) ;
PLAYER_WORK *vm_point_work_set( int no ) ;

#ifdef TARGET_DC
/* a line of the menus: its place in letters, the place its box ends, its palette and its text */
typedef struct PAUSE_LINE {
	Uint8	x, y;
	Uint8	end_x;
	Sint8	pal;
	const char	*mes;
} PAUSE_LINE;

#define PAUSE_TIME	18000	/* the frames until the screen darkens */

/* pause_line's groups */
#define LINE_MAIN	0	/* the menu */
#define LINE_QUIT	4	/* the exit's question, yes and no */
#define LINE_TRAIN	7	/* the training's menu */
#define LINE_KEY	12	/* the button config: its buttons, */
#define LINE_KEY_VIB	18	/* the vibration, the default settings and the exit, */
#define LINE_KEY_FUNC	21	/* what a button does, */
#define LINE_KEY_ONOFF	30	/* and the vibration's off and on */
#define LINE_KEY_TRAIN	34	/* the training's own buttons */
#define LINE_REPLAY	37	/* a replay */
#define LINE_MATCH	40	/* a replay of this match */
#define LINE_OVER	43	/* a replay that is over */

#ifdef TARGET_DC
Uint8 replay_over ;	/* set once a replay is over */
#endif

extern int Replay_status( void ) ;
extern Uint32 joy_ok_ck_sub( Sint8 id ) ;	/* the side's decide button; home_menu.c's returns a Uint16 */
extern void TrainingWorkInit( void ) ;
extern void train_menu_move( PAUSE_WORK *w, TRAINING_WORK *tw ) ;
extern void cmd_list_init( void ) ;
extern void cmd_list_move( PAUSE_WORK *w, TRAINING_WORK *tw ) ;
extern void stage_file_restore( void ) ;

static void CS_PauseCheckSub( PAUSE_WORK *w, int no ) ;
static void CS_ShutSetSub( PAUSE_WORK *w, int flag ) ;
static void CS_PauseSetSub( PAUSE_WORK *w ) ;
void CS_PauseExitSub( PAUSE_WORK *w ) ;
static void CS_ShutMove( PAUSE_WORK *w ) ;
static void CS_PauseMenuMove( PAUSE_WORK *w ) ;
static void CS_PauseMove00( PAUSE_WORK *w, int side ) ;
static void CS_PauseMove01( PAUSE_WORK *w, int side ) ;
static void CS_PauseMove02( PAUSE_WORK *w, int side ) ;
static void CS_PauseMove03( PAUSE_WORK *w, int side ) ;
static void CS_PauseMove04( PAUSE_WORK *w, int side ) ;
static void CS_PauseMove05( PAUSE_WORK *w, int side ) ;
static void CS_PauseMove06( PAUSE_WORK *w, int side ) ;
static void CS_PauseMove07( PAUSE_WORK *w, int side ) ;
void CS_PauseDraw( void ) ;
static void CS_ShutDraw( void ) ;
static void key_cfg_ld( void ) ;
static void key_cfg_st( void ) ;
void CS_KeyConfMove( PAUSE_WORK *w ) ;
static void CS_KeyConfMove_sub( PAUSE_WORK *w, KEY_SET *ks ) ;
static void CS_KeyConfDraw( void ) ;
static void key_line_disp( KEY_SET *ks, int no, int n ) ;

/* the menus' lines */
static const PAUSE_LINE pause_line[] = {
	{ 67, 54, 91, 16, "CONTINUE" },
	{ 60, 60, 102, 32, "BUTTON CONFIG." },
	{ 62, 66, 98, 17, "COMMAND LIST" },
	{ 73, 72, 85, 18, "EXIT" },

	{ 65, 56, 94, 19, "QUIT GAME?" },
	{ 75, 64, 84, 20, "YES" },
	{ 76, 72, 82, 21, "NO" },

	{ 67, 52, 91, 16, "CONTINUE" },
	{ 60, 58, 99, 32, "TRAINING MENU" },
	{ 60, 64, 102, 17, "BUTTON CONFIG." },
	{ 62, 70, 98, 19, "COMMAND LIST" },
	{ 73, 76, 85, 18, "EXIT" },

	{ 30, 45, 78, 22, "X  <           >" },
	{ 30, 49, 78, 23, "Y  <           >" },
	{ 30, 53, 78, 24, "A  <           >" },
	{ 30, 57, 78, 25, "B  <           >" },
	{ 30, 61, 78, 26, "L  <           >" },
	{ 30, 65, 78, 27, "R  <           >" },
	{ 30, 69, 78, 28, "VIBRATE  <     >" },
	{ 30, 73, 78, 30, "DEFAULT SETTINGS" },
	{ 45, 81, 57, 31, "EXIT" },
	{ 48, 45, 69, 22, "L.PUNCH" },
	{ 48, 45, 69, 22, "H.PUNCH" },
	{ 50, 45, 68, 22, "L.KICK" },
	{ 50, 45, 68, 22, "H.KICK" },
	{ 48, 45, 69, 22, "L.P+H.P" },
	{ 48, 45, 69, 22, "L.K+H.K" },
	{ 48, 45, 69, 22, "L.P+L.K" },
	{ 48, 45, 69, 22, "H.P+H.K" },
#ifndef CVS1_WEST
	{ 45, 45, 72, 22, "CHOUHATSU" },
#else
	{ 51, 45, 66, 22, "TAUNT" },
#endif
	{ 63, 69, 72, 28, "OFF" },
	{ 65, 69, 71, 28, "ON" },
	{ 57, 73, 75, 29, "NORMAL" },
	{ 60, 73, 72, 29, "LONG" },
	{ 30, 61, 78, 26, "Z  <           >" },
	{ 30, 65, 78, 27, "C  <           >" },
	{ 51, 45, 66, 22, "TAUNT" },

	{ 68, 54, 92, 16, "CONTINUE" },
	{ 56, 63, 104, 17, "CHARACTER CHANGE" },
	{ 73, 72, 85, 18, "EXIT" },

	{ 68, 54, 92, 16, "CONTINUE" },
	{ 69, 63, 90, 17, "RESTART" },
	{ 73, 72, 85, 18, "EXIT" },

	{ 64, 44, 92, 15, "REPLAY DATA" },
	{ 68, 50, 94, 15, "FINISHED!" },
	{ 69, 63, 90, 17, "RESTART" },
	{ 73, 72, 85, 18, "EXIT" }
} ;

#endif

/* by number: 2 the window, 3 and 7 to 13 the messages, 4 to 6 the digits' first places */
static const VM_POINT_SPR vm_point_spr_tbl[] = {
	{ 13, 64.0f, -16.0f, 16.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f },
	{ 13, 64.0f, -16.0f, 16.0f, 2.0f, 2.0f, 0.0f, 0.0f, 1.0f, 1.0f },
	{ 11, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.1875f, 0.5f, 1.0f },
	{ 11, 29.0f, 71.0f, 0.5f, 1.0f, 1.0f, 0.0f, 0.0f, 0.2734375f, 0.1875f },
	{ 11, 36.0f, 77.0f, 0.8f, 1.0f, 1.0f, 0.5f, 0.9375f, 0.5546875f, 1.0f },
	{ 11, 50.0f, 77.0f, 0.7f, 1.0f, 1.0f, 0.5f, 0.9375f, 0.5546875f, 1.0f },
	{ 11, 64.0f, 77.0f, 0.6f, 1.0f, 1.0f, 0.5f, 0.9375f, 0.5546875f, 1.0f },
	{ 11, 29.0f, 71.0f, 0.5f, 1.0f, 1.0f, 0.2734375f, 0.0f, 0.546875f, 0.1875f },
	{ 11, 36.0f, 71.0f, 0.5f, 1.0f, 1.0f, 0.78125f, 0.1875f, 1.0f, 0.375f },
	{ 11, 29.0f, 71.0f, 0.5f, 1.0f, 1.0f, 0.546875f, 0.0f, 0.8203125f, 0.1875f },
	{ 11, 29.0f, 71.0f, 0.5f, 1.0f, 1.0f, 0.5f, 0.1875f, 0.7734375f, 0.375f },
	{ 11, 29.0f, 71.0f, 0.5f, 1.0f, 1.0f, 0.5f, 0.375f, 0.7734375f, 0.5625f },
	{ 11, 29.0f, 71.0f, 0.5f, 1.0f, 1.0f, 0.5f, 0.5625f, 0.7734375f, 0.75f },
	{ 11, 29.0f, 71.0f, 0.9f, 1.0f, 1.0f, 0.5f, 0.75f, 0.7734375f, 0.9375f },
#ifndef CVS1_JPDC
	{ VER_JP( 0x700, 13 ), 0.0f, 0.0f, 16.0f, 1.25f, 1.875f, 0.0f, 0.0f, 1.0f, 0.5f },
	{ VER_JP( 0x700, 13 ), 0.0f, 0.0f, 16.0f, 1.25f, 1.875f, 0.0f, 0.5f, 1.0f, 1.0f },
#endif
#ifndef CVS1_JP
	{ 0x701, 0.0f, 158.0f, 16.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f },
	{ 0x702, 128.0f, 158.0f, 16.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f },
	{ 0x703, 256.0f, 158.0f, 16.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f },
	{ 0x704, 384.0f, 158.0f, 16.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f },
	{ 0x705, 512.0f, 158.0f, 16.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f },
#endif
} ;

#ifdef TARGET_DC
const Float pause_win_tbl[4] = { 320.0f, 240.0f, 4.0f, 4.0f } ;	/* never read */

/* the strips drawn: the screen darkened, the window's edge and the window, the cursor's box, then the
   edge and the window of the button config */
static NLVERTEX00 pause_vt[6][4] = {
	{ { 0.0f, 0.0f, 0.99f, 0xff000000 }, { 640.0f, 0.0f, 0.99f, 0xff000000 },
	  { 0.0f, 480.0f, 0.99f, 0xff000000 }, { 640.0f, 480.0f, 0.99f, 0xff000000 } },
	{ { 320.0f, 240.0f, 0.98f, 0xffffffff }, { 320.0f, 240.0f, 0.98f, 0xffffffff },
	  { 320.0f, 240.0f, 0.98f, 0xffffffff }, { 320.0f, 240.0f, 0.98f, 0xffffffff } },
	{ { 320.0f, 240.0f, 0.97f, 0xff000000 }, { 320.0f, 240.0f, 0.97f, 0xff000000 },
	  { 320.0f, 240.0f, 0.97f, 0xff000000 }, { 320.0f, 240.0f, 0.97f, 0xff000000 } },
	{ { 320.0f, 240.0f, 0.96f, 0xff00ff15 }, { 320.0f, 240.0f, 0.96f, 0xff00ff15 },
	  { 320.0f, 240.0f, 0.96f, 0xff00ff15 }, { 320.0f, 240.0f, 0.96f, 0xff00ff15 } },
	{ { 320.0f, 240.0f, 0.98f, 0xffffffff }, { 320.0f, 240.0f, 0.98f, 0xffffffff },
	  { 320.0f, 240.0f, 0.98f, 0xffffffff }, { 320.0f, 240.0f, 0.98f, 0xffffffff } },
	{ { 320.0f, 240.0f, 0.97f, 0xff000000 }, { 320.0f, 240.0f, 0.97f, 0xff000000 },
	  { 320.0f, 240.0f, 0.97f, 0xff000000 }, { 320.0f, 240.0f, 0.97f, 0xff000000 } }
} ;

/* the menus' pages (PAUSE_WORK's page) */
static void ( *pause_page_tbl[8] )( PAUSE_WORK *w, int side ) = {
	CS_PauseMove00, CS_PauseMove01, CS_PauseMove02, CS_PauseMove03,
	CS_PauseMove04, CS_PauseMove05, CS_PauseMove06, CS_PauseMove07
} ;

#endif

/****************************************************************/
void vm_point_dummy( void )
{
}

/****************************************************************/
/*			The buttons a fighter holds							*/
/****************************************************************/
int pl_button_get( PLAYER_WORK *w )
{
	int sw ;

	sw = w->pl_sw_buff.new & KEY_BUTTON ;
	return sw ;
}

/*==============================================================*/
/*			A sprite from the table: its picture, its place		*/
/*			as its offset, its size and its corners				*/
/*==============================================================*/
static void vm_point_spr_set( PLAYER_WORK *w, int no )
{
	const VM_POINT_SPR *sp ;

	sp = &vm_point_spr_tbl[no] ;
	w->tile.sprno = sp->sprno ;
	w->pos.x = sp->x ;
	w->pos.y = sp->y ;
	w->pos.z = sp->z ;
	w->spd = w->pos ;
	w->obj_prio = 0 ;
	w->scale.x = ( sp->u1 - sp->u0 ) * sp->zm_x ;
	w->scale.y = ( sp->v1 - sp->v0 ) * sp->zm_y ;
	w->tile.u0 = sp->u0 ;
	w->tile.u1 = sp->u1 ;
	w->tile.v0 = sp->v0 ;
	w->tile.v1 = sp->v1 ;
}

/*==============================================================*/
/*			A sprite each frame: the window and the message		*/
/*			once the side's card has been written, the digits	*/
/*			once its points are on it							*/
/*==============================================================*/
static void vm_point_move( PLAYER_WORK *w )
{
	int pts ;
	int st ;
	int no ;

	switch( w->id ){
	case 0 :
	case 1 :
		break ;
	case 2 :
	case 3 :
	case 4 :
	case 5 :
	case 6 :
	case 7 :
	case 8 :
	case 9 :
	case 10 :
	case 11 :
	NOT_CVS_JPDC( case 12 : )
		if( w->routine_0 == 0 ){
			w->routine_0 ++ ;
			w->disp_flag = 0 ;
			w->dir = ( w->id >= 7 ) ? 1 : 0 ;
			if( Sys->game_status == PLAY_GAME && Sys->r_no_2 == 1 ){
				w->pos.x = !w->dir ? 64.0f : 448.0f ;
				w->pos.y = 136.0f ;
				w->acc.v.z = 1.0f ;
				w->scale.x *= w->acc.v.z ;
				w->scale.y *= w->acc.v.z ;
			}
			else {
				if( !w->dir ) w->pos.x = 32.0f ;
				else w->pos.x = 480.0f ;
				w->pos.y = 240.0f ;
				w->acc.v.z = 1.0f ;
				w->scale.x *= w->acc.v.z ;
				w->scale.y *= w->acc.v.z ;
			}
			w->spd.x *= w->acc.v.z ;
			w->spd.y *= w->acc.v.z ;
			w->acc.v.x = w->pos.x ;
			w->acc.v.y = w->pos.y ;
			w->pos.x += w->spd.x ;
			w->pos.y += w->spd.y ;
			w->type0 = 1 ;
			if( w->type == 4 ) w->type0 = 100 ;
			if( w->type == 5 ) w->type0 = 10 ;
			break ;
		}
		w->disp_flag = 0 ;
		pts = player_work[w->dir].card_points ;
		st = player_work[w->dir].vm_mes ;
		if( st == 0 || st == 8 ) break ;
		switch( w->type ){
		case 2 :
			w->disp_flag = 1 ;
			break ;
		case 3 :
			w->disp_flag = 1 ;
			no = st + 6 ;
			if( st == 1 && !w->dir ) no = 3 ;
			vm_point_spr_set( w, no ) ;
			w->scale.x *= w->acc.v.z ;
			w->scale.y *= w->acc.v.z ;
			w->spd.x *= w->acc.v.z ;
			w->spd.y *= w->acc.v.z ;
			w->pos.x = w->acc.v.x + w->spd.x ;
			w->pos.y = w->acc.v.y + w->spd.y ;
			break ;
		default :
			if( st != 7 ) break ;
			if( pts >= w->type0 ){
				w->disp_flag = 1 ;
				no = pts / w->type0 % 10 ;
				if( no < 7 ){
					w->tile.u0 = ( no * 16 + 144 ) / 256.0f ;
					w->tile.u1 = w->tile.u0 + 0.0625f ;
					w->tile.v0 = 0.9375f ;
					w->tile.v1 = 1.0f ;
				} else {
					w->tile.u0 = ( no * 16 + 96 ) / 256.0f ;
					w->tile.u1 = w->tile.u0 + 0.0625f ;
					w->tile.v0 = 0.875f ;
					w->tile.v1 = 0.9375f ;
				}
			}
			break ;
		}
		break ;
#ifndef CVS1_JPDC
	case 13 :
		if( !Sys->cnt_1 ) vm_point_spr_set( w, 14 ) ;
		else vm_point_spr_set( w, 15 ) ;
		break ;
#endif
#ifndef CVS1_JP
	case 14 :
	case 15 :
	case 16 :
	case 17 :
	case 18 :
		if( Sys->r_no_2 > 4 ) vm_point_spr_set( w, w->id + 2 ) ;
		break ;
#endif
	}
}

/*==============================================================*/
/*			A sprite's work: 0 if none is free					*/
/*==============================================================*/
PLAYER_WORK *vm_point_work_set( int no )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, VM_POINT_LIST, LIST_TOP ) ) == NULL ) return NULL ;
	w->jmp_addr = vm_point_move ;
	w->disp_flag = 1 ;
	w->id = no ;
	w->type = no ;
	vm_point_spr_set( w, no ) ;
	w->tile.ang = 0 ;
	w->tile.listType = -1 ;
	w->tile.trnsl = 1.0f ;
	w->tile.attr = NLSPR_DISP_LT ;
	w->src_mode = 4 ;
	w->dst_mode = 5 ;
	w->draw_type = 0x8000 ;
	w->trans_type = 1 ;
	return w ;
}

/****************************************************************/
/*			The sprites set going, five for each side			*/
/****************************************************************/
void vm_point_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	spr_tex_load( VM_POINT_TEX, VM_POINT_FILE, VM_POINT_THD ) ;
	for( i = 0 ; i < 5 ; i ++ ){
		if( ( w = vm_point_work_set( i + 2 ) ) == NULL ) return ;
		w->id = i + 2 ;
	}
	for( i = 0 ; i < 5 ; i ++ ){
		if( ( w = vm_point_work_set( i + 2 ) ) == NULL ) return ;
		w->id = i + 7 ;
	}
}

#ifdef TARGET_DC
/****************************************************************/
/*			The picture shown as a replay's files load, in two	*/
/*			halves, sliding in									*/
/****************************************************************/
void replay_load_disp( void )
{
	NLsprarg tile ;

	if( Sys->cnt_0 ) Sys->cnt_0 -- ;
	tile.sprno = 14 ;
	tile.x = Sys->cnt_0 * 16.0f + CS_Option_Work.adjust_x + 128.0f ;
	tile.y = CS_Option_Work.adjust_y + 320.0f ;
	tile.z = 0.48f ;
	tile.u0 = 0.0f ;
	tile.v0 = 0.0f ;
	tile.u1 = 1.0f ;
	tile.v1 = 0.375f ;
	tile.zm_x = tile.u1 - tile.u0 ;
	tile.zm_y = tile.v1 - tile.v0 ;
	tile.ang = 0 ;
	tile.trnsl = 1.0f ;
	tile.listType = -1 ;
	tile.attr = NLSPR_DISP_LT ;
	nlSprPut( &tile ) ;
	tile.x += 256.0f ;
	tile.v0 = 0.375f ;
	tile.v1 = 0.75f ;
	nlSprPut( &tile ) ;
}

/****************************************************************/
/*			The streams held (sw 1), or going on				*/
/****************************************************************/
void CS_Music_Pause( int sw )
{
	if( Sys->sd_pause_flag == sw ) return ;
	Sys->sd_pause_flag = sw ;
	if( ( int )adxt[2] != -1 && adxt[2] ) ADXT_Pause( adxt[2], sw ) ;
	if( ( int )adxt[1] != -1 && adxt[1] ) ADXT_Pause( adxt[1], sw ) ;
	if( ( int )adxt[0] != -1 && adxt[0] ) ADXT_Pause( adxt[0], sw ) ;
}

/****************************************************************/
/*			Each frame of the fight: a side's start button, or	*/
/*			its pad pulled out, holds it						*/
/****************************************************************/
void CS_PauseCheck( void )
{
	PAUSE_WORK *w = &CS_Pause_Work ;

	CS_PauseCheckSub( w, 0 ) ;
	CS_PauseCheckSub( w, 1 ) ;
	if( !w->pause_flag ){
		if( w->info[0] == 1 || w->info[1] == 1 ){
			w->pause_flag |= 4 ;
			CS_ShutSetSub( w, 0 ) ;
		} else {
			if( w->info[0] == 2 ){
				w->pause_flag = 1 ;
				w->info[0] = 2 ;
				w->info[1] = 0 ;
				CS_PauseSetSub( w ) ;
			}
			if( w->info[1] == 2 ){
				w->pause_flag = 2 ;
				w->info[0] = 0 ;
				w->info[1] = 2 ;
				CS_PauseSetSub( w ) ;
			}
		}
	} else if( w->pause_flag & 4 ){
		if( w->info[0] != 1 && w->info[1] != 1 ){
			w->pause_flag &= 3 ;
			sprite_keep_flag = 0 ;
			here_busy_flag = 0 ;
			CS_ShutSetSub( w, 1 ) ;
		}
	} else {
		if( w->info[0] == 1 || w->info[1] == 1 ){
			w->pause_flag |= 4 ;
			CS_ShutSetSub( w, 0 ) ;
		} else if( ( w->pause_flag == 1 && !w->info[0] ) || ( w->pause_flag == 2 && !w->info[1] ) ){
			CS_PauseExitSub( w ) ;
		}
	}
	w->pad[0] = port_peri[0]->info->type ? 1 : 0 ;
	w->pad[1] = port_peri[1]->info->type ? 1 : 0 ;
	if( !replay_over && Sys->cs_mode_flag == HOME_REPLAY && Replay_status() ){
		if( Sys->replay_fight == 0 ){
			CS_Pause_Work.unk_22 = 0 ;
			replay_over = 1 ;
		}
	}
}

/*==============================================================*/
/*			What a side asks of the pause: its start button		*/
/*			opens and ends it, and so does its pad pulled out	*/
/*			and put back										*/
/*==============================================================*/
static void CS_PauseCheckSub( PAUSE_WORK *w, int no )
{
	if( Sys->pause_disable ) return ;
	if( !( w->player & ( 1 << no ) ) ) return ;
	if( port_peri[no]->info->type ){
		if( w->pause_flag & 4 ){
			if( w->pad[no] ) return ;
			if( w->pause_flag & ( no + 1 ) ) w->info[no] = 2 ;
			else w->info[no] = 0 ;
		} else {
			if( ( Psw[no].new & ( KEY_START | KEY_ATCK ) ) == ( KEY_START | KEY_ATCK ) ) return ;	/* the reset keys */
			if( Psw[no].on & KEY_START ){
				if( w->pause_flag & ( no + 1 ) ){
					if( w->no_exit_flag ) return ;
					w->info[no] = 0 ;
				} else {
					if( w->info[1 - no] == 2 ) return ;
					if( player_work[no].pl_sw_buff.new & KEY_LK ) return ;
					w->info[no] = 2 ;
				}
			} else if( replay_over && Sys->cs_mode_flag == HOME_REPLAY ) w->info[no] = 2 ;
		}
	} else {
		if( Sys->replay_status != REPLAY_PLAY && Sys->replay_status != REPLAY_NET_PLAY && !vms_work.vm_busy_flag ) w->info[no] = 1 ;
	}
}

/*==============================================================*/
/*			A pad was pulled out, or (flag) is back				*/
/*==============================================================*/
static void CS_ShutSetSub( PAUSE_WORK *w, int flag )
{
	w->screen_flag = 0 ;
	w->erase_flag = 0 ;
	w->routine_0 = 0 ;
	w->key_r_no = 0 ;
	w->cmd_r_no = 0 ;
	w->unk_22 = 0 ;
	w->timer0 = PAUSE_TIME ;
	w->timer1 = 10 ;
	if( flag ){
		w->win_x = 98.0f ;
		w->win_y = 80.0f ;
		if( w->key_config ){
			w->win_x = 200.0f ;
			w->win_y = 100.0f ;
		}
		if( w->cmd_list ){
			w->win_x = 240.0f ;
			w->win_y = 140.0f ;
		}
		if( Sys->sd_pause_flag && !w->pause_flag ) CS_Music_Pause( 0 ) ;
	} else {
		w->win_x = 192.0f ;
		w->win_y = 32.0f ;
		Vib_stop() ;
		if( !Sys->sd_pause_flag ){
			CS_Music_Pause( 1 ) ;
			se_all_off() ;
		}
		sys_sound_req( SYS_SE_DECIDE, 8 ) ;
	}
}

/*==============================================================*/
/*			A side's start button opens the pause				*/
/*==============================================================*/
static void CS_PauseSetSub( PAUSE_WORK *w )
{
	w->screen_flag = 0 ;
	w->erase_flag = 0 ;
	w->routine_0 = 0 ;
	if( Sys->cs_mode_flag == HOME_REPLAY ){
		if( Sys->replay_status == REPLAY_PLAY || Sys->replay_status == REPLAY_NET_PLAY ) w->page = 5 ;
		else w->page = 4 ;
	} else w->page = 0 ;
	w->cursor = 0 ;
	w->cur_y = 0 ;
	w->no_exit_flag = 0 ;
	w->key_config = 0 ;
	w->cmd_list = 0 ;
	w->cmd_r_no = 0 ;
	w->unk_22 = 0 ;
	w->key_r_no = 0 ;
	if( !Sys->sd_pause_flag ){
		CS_Music_Pause( 1 ) ;
		se_all_off() ;
	}
	sys_sound_req( SYS_SE_DECIDE, 8 ) ;
	w->timer0 = PAUSE_TIME ;
	w->timer1 = 10 ;
	w->win_x = 98.0f ;
	w->win_y = 80.0f ;
	Vib_stop() ;
	if( Sys->cs_mode_flag == HOME_TRAINING ) w->page = 2 ;
	if( replay_over && Sys->cs_mode_flag == HOME_REPLAY ) w->page = 6 ;
}

/*==============================================================*/
/*			The fight goes on									*/
/*==============================================================*/
void CS_PauseExitSub( PAUSE_WORK *w )
{
	w->pause_flag = 0 ;
	w->info[0] = 0 ;
	w->info[1] = 0 ;
	sprite_keep_flag = 0 ;
	here_busy_flag = 0 ;
	if( Sys->sd_pause_flag ) CS_Music_Pause( 0 ) ;
}

/****************************************************************/
/*			Which sides may pause, by the mode					*/
/****************************************************************/
void CS_PauseInit( void )
{
	PAUSE_WORK *w ;

	replay_over = 0 ;
	w = &CS_Pause_Work ;
	w->pause_flag = 0 ;
	w->player = 0 ;
	w->screen_flag = 0 ;
	w->erase_flag = 0 ;
	w->routine_0 = 0 ;
	if( Sys->cs_mode_flag == HOME_REPLAY ){
		if( Sys->replay_status == REPLAY_PLAY || Sys->replay_status == REPLAY_NET_PLAY ) w->page = 5 ;
		else w->page = 4 ;
	} else w->page = 0 ;
	w->cur_y = 0 ;
	w->cursor = 0 ;
	w->no_exit_flag = 0 ;
	w->key_config = 0 ;
	w->cmd_list = 0 ;
	w->key_r_no = 0 ;
	CS_Music_Pause( 0 ) ;
	w->timer0 = PAUSE_TIME ;
	w->timer1 = 10 ;
	w->win_x = 98.0f ;
	w->win_y = 80.0f ;
	w->pad[0] = 0 ;
	w->pad[1] = 0 ;
	w->info[0] = 0 ;
	w->info[1] = 0 ;
	if( Sys->game_status != PLAY_GAME ) return ;
	switch( Sys->cs_mode_flag ){
	case HOME_ARCADE :
	case HOME_TEAM :
	case HOME_REPLAY :
		w->player = Sys->entry_flag ;
		break ;
	case HOME_VERSUS :
	case HOME_NETWORK :
		w->player = 3 ;
		break ;
	case HOME_TRAINING :
		w->page = 2 ;
		w->player = Sys->player_flag ;
		TrainingWorkInit() ;
		break ;
	case HOME_LINK :
	case HOME_COLOR_EDIT :
	case HOME_OPTION :
	case HOME_CARD :
		w->player = 0 ;
		break ;
	}
	if( w->player & 1 ) w->pad[0] = 1 ;
	if( w->player & 2 ) w->pad[1] = 1 ;
}

/****************************************************************/
/*			The pause's menus, each frame the fight is held		*/
/****************************************************************/
void CS_PauseMove( void )
{
	PAUSE_WORK *w = &CS_Pause_Work ;
	TRAINING_WORK *tw = &CS_Train_Work ;

	if( w->pause_flag & 4 ){
		CS_ShutMove( w ) ;
		return ;
	}
	if( w->key_config ){
		CS_KeyConfMove( w ) ;
		return ;
	}
	if( w->cmd_list ){
		cmd_list_move( w, tw ) ;
		return ;
	}
	if( tw->menu_flag ){
		train_menu_move( w, tw ) ;
		Work_move( 4 ) ;
		return ;
	}
	if( w->pause_flag & 3 ) CS_PauseMenuMove( w ) ;
}

/*==============================================================*/
/*			A pad is out: the window opens, and after five		*/
/*			minutes the screen darkens							*/
/*==============================================================*/
static void CS_ShutMove( PAUSE_WORK *w )
{
	sprite_keep_flag = 1 ;
	here_busy_flag = 1 ;
	if( !w->routine_0 ){
		if( w->timer1 ) w->timer1 -- ;
		else {
			w->routine_0 ++ ;
			w->timer1 = 1 ;
		}
	} else if( w->timer0 ) w->timer0 -- ;
	else if( w->screen_flag != 96 ) w->screen_flag ++ ;
	SysTransSet( CS_ShutDraw ) ;
}

/*==============================================================*/
/*			The fight is left for the mode menu					*/
/*==============================================================*/
static void CS_PauseQuit( PAUSE_WORK *w )
{
	w->screen_flag = 0 ;
	w->pause_flag = 0 ;
	w->erase_flag = 1 ;
	w->routine_0 = 0 ;
	Sys->no_challenge_flag = 1 ;
	Sys->event_flag = 1 ;
	Sys->cont_enable = 0 ;
	GameEntrance( 3 ) ;
	SysTransReset() ;
	work_init() ;
	back_color_tbl_set( 31 ) ;
	sound_all_off() ;
	se_all_off() ;
	sound_stop_all() ;
	CS_Music_Pause( 1 ) ;
}

/*==============================================================*/
/*			The menu: its window opens, then its page runs; the	*/
/*			screen darkens after five minutes with no button	*/
/*			pressed												*/
/*==============================================================*/
static void CS_PauseMenuMove( PAUSE_WORK *w )
{
	int side ;

	sprite_keep_flag = 1 ;
	here_busy_flag = 1 ;
	w->no_exit_flag = 0 ;
	if( !w->routine_0 ){
		if( w->timer1 ) w->timer1 -- ;
		else w->routine_0 ++ ;
	} else {
		side = 0 ;
		if( w->pause_flag != 1 ) side = 1 ;
		if( w->page <= 5 ){
			if( !vms_work.vm_busy_flag ){
				if( !w->erase_flag ) GTrPrint( 68, 44, side + 14, "%dP PAUSE", side + 1 ) ;
			}
		}
		pause_page_tbl[w->page]( w, side ) ;
		if( Psw[side].new ){
			w->screen_flag = 0 ;
			w->timer0 = PAUSE_TIME ;
		}
		if( w->timer0 ) w->timer0 -- ;
		else if( w->screen_flag != 96 ) w->screen_flag ++ ;
	}
	SysTransSet( CS_PauseDraw ) ;
}

/*==============================================================*/
/*			The first page: the fight goes on, the button		*/
/*			config, the command list or the exit				*/
/*==============================================================*/
static void CS_PauseMove00( PAUSE_WORK *w, int side )
{
	const PAUSE_LINE *ln ;
	int i ;
	Sint8 old ;

	if( !w->erase_flag ){
		ln = &pause_line[LINE_MAIN] ;
		for( i = 0 ; i < 4 ; i ++ ){
			GTrPrint( ln->x, ln->y, ln->pal, ln->mes ) ;
			ln ++ ;
		}
	}
	old = w->cursor ;
	if( ( Psw[side].on | Psw[side].repeat ) & KEY_UP ) w->cursor -- ;
	if( ( Psw[side].on | Psw[side].repeat ) & KEY_DOWN ) w->cursor ++ ;
	w->cursor = ( w->cursor + 4 ) % 4 ;
	w->cur_y = w->cursor + LINE_MAIN ;
	if( old != w->cursor ) sys_sound_req( SYS_SE_CURSOR, 8 ) ;
	if( Psw[side].on & joy_ok_ck_sub( side ) ){
		switch( w->cursor ){
		case 0 :
			CS_PauseExitSub( w ) ;
			break ;
		case 1 :
			w->screen_flag = 0 ;
			w->erase_flag = 0 ;
			w->routine_0 = 0 ;
			w->timer0 = PAUSE_TIME ;
			w->timer1 = 10 ;
			w->win_x = 200.0f ;
			w->win_y = 100.0f ;
			w->key_config = 1 ;
			w->key_r_no = 0 ;
			key_cfg_ld() ;
			break ;
		case 2 :
			w->screen_flag = 0 ;
			w->erase_flag = 0 ;
			w->routine_0 = 0 ;
			w->timer0 = PAUSE_TIME ;
			w->timer1 = 10 ;
			w->win_x = 240.0f ;
			w->win_y = 140.0f ;
			w->cmd_list = 1 ;
			w->cmd_r_no = 0 ;
			w->unk_22 = 0 ;
			cmd_list_init() ;
			nfInit( 3 ) ;
			break ;
		case 3 :
			w->page ++ ;
			w->cursor = 1 ;
			break ;
		}
		sys_sound_req( SYS_SE_DECIDE, 8 ) ;
	}
}

/*==============================================================*/
/*			The exit's question									*/
/*==============================================================*/
static void CS_PauseMove01( PAUSE_WORK *w, int side )
{
	const PAUSE_LINE *ln ;
	int i ;
	Sint8 old ;

	if( !w->erase_flag ){
		ln = &pause_line[LINE_QUIT] ;
		for( i = 0 ; i < 3 ; i ++ ){
			GTrPrint( ln->x, ln->y, ln->pal, ln->mes ) ;
			ln ++ ;
		}
	}
	old = w->cursor ;
	if( ( Psw[side].on | Psw[side].repeat ) & KEY_UP ) w->cursor -- ;
	if( ( Psw[side].on | Psw[side].repeat ) & KEY_DOWN ) w->cursor ++ ;
	w->cursor = ( w->cursor + 2 ) % 2 ;
	w->cur_y = w->cursor + LINE_QUIT + 1 ;
	if( old != w->cursor ) sys_sound_req( SYS_SE_CURSOR, 8 ) ;
	if( Psw[side].on & joy_ok_ck_sub( side ) ){
		if( !w->cursor ){
			w->no_exit_flag = 1 ;
			if( Sys->cs_mode_flag == HOME_VERSUS || Sys->cs_mode_flag == HOME_TRAINING ){
				w->page = 3 ;
				w->erase_flag = 1 ;
			} else {
				CS_SoftReset( 2 ) ;
				Sys->mode_old = Sys->cs_mode_flag ;
			}
		} else {
			if( Sys->cs_mode_flag == HOME_REPLAY ){
				if( Sys->replay_status == REPLAY_PLAY || Sys->replay_status == REPLAY_NET_PLAY ) w->page = 5 ;
				else w->page = 4 ;
				w->cursor = 2 ;
			} else {
				w->page = 0 ;
				if( Sys->cs_mode_flag == HOME_TRAINING ){
					w->page = 2 ;
					w->cursor = 4 ;
				} else w->cursor = 3 ;
			}
		}
		sys_sound_req( SYS_SE_DECIDE, 8 ) ;
	}
}

/*==============================================================*/
/*			The training's: its own menu besides				*/
/*==============================================================*/
static void CS_PauseMove02( PAUSE_WORK *w, int side )
{
	const PAUSE_LINE *ln ;
	int i ;
	Sint8 old ;

	if( !w->erase_flag ){
		ln = &pause_line[LINE_TRAIN] ;
		for( i = 0 ; i < 5 ; i ++ ){
			GTrPrint( ln->x, ln->y, ln->pal, ln->mes ) ;
			ln ++ ;
		}
	}
	old = w->cursor ;
	if( ( Psw[side].on | Psw[side].repeat ) & KEY_UP ) w->cursor -- ;
	if( ( Psw[side].on | Psw[side].repeat ) & KEY_DOWN ) w->cursor ++ ;
	w->cursor = ( w->cursor + 5 ) % 5 ;
	w->cur_y = w->cursor + LINE_TRAIN ;
	if( old != w->cursor ) sys_sound_req( SYS_SE_CURSOR, 8 ) ;
	if( Psw[side].on & joy_ok_ck_sub( side ) ){
		switch( w->cursor ){
		case 0 :
			CS_PauseExitSub( w ) ;
			break ;
		case 1 :
			CS_Train_Work.menu_flag = 1 ;
			CS_Train_Work.routine_0 = 0 ;
			CS_Train_Work.routine_1 = 0 ;
			CS_Train_Work.cursor = 0 ;
			CS_Train_Work.item = 0 ;
			break ;
		case 2 :
			w->screen_flag = 0 ;
			w->erase_flag = 0 ;
			w->routine_0 = 0 ;
			w->timer0 = PAUSE_TIME ;
			w->timer1 = 10 ;
			w->win_x = 200.0f ;
			w->win_y = 100.0f ;
			w->key_config = 1 ;
			w->key_r_no = 0 ;
			key_cfg_ld() ;
			break ;
		case 3 :
			w->screen_flag = 0 ;
			w->erase_flag = 0 ;
			w->routine_0 = 0 ;
			w->timer0 = PAUSE_TIME ;
			w->timer1 = 10 ;
			w->win_x = 240.0f ;
			w->win_y = 140.0f ;
			w->cmd_list = 1 ;
			w->cmd_r_no = 0 ;
			cmd_list_init() ;
			break ;
		case 4 :
			w->page = 1 ;
			w->cursor = 1 ;
			break ;
		}
		sys_sound_req( SYS_SE_DECIDE, 8 ) ;
	}
}

/*==============================================================*/
/*			The card's menu, before the exit					*/
/*==============================================================*/
static void CS_PauseMove03( PAUSE_WORK *w, int side )
{
	w->no_exit_flag = 1 ;
	if( AutoSave() ){
		CS_SoftReset( 2 ) ;
		Sys->mode_old = Sys->cs_mode_flag ;
	} else {
		SysTransSet( wipe_move_disp ) ;
		font_tex_send() ;
	}
}

/*==============================================================*/
/*			A replay's: it goes on, its fighters change or the	*/
/*			exit												*/
/*==============================================================*/
static void CS_PauseMove04( PAUSE_WORK *w, int side )
{
	const PAUSE_LINE *ln ;
	int i ;
	Sint8 old ;

	if( !w->erase_flag ){
		ln = &pause_line[LINE_REPLAY] ;
		for( i = 0 ; i < 3 ; i ++ ){
			GTrPrint( ln->x, ln->y, ln->pal, ln->mes ) ;
			ln ++ ;
		}
	}
	old = w->cursor ;
	if( ( Psw[side].on | Psw[side].repeat ) & KEY_UP ) w->cursor -- ;
	if( ( Psw[side].on | Psw[side].repeat ) & KEY_DOWN ) w->cursor ++ ;
	w->cursor = ( w->cursor + 3 ) % 3 ;
	w->cur_y = w->cursor + LINE_REPLAY ;
	if( old != w->cursor ) sys_sound_req( SYS_SE_CURSOR, 8 ) ;
	if( Psw[side].on & joy_ok_ck_sub( side ) ){
		switch( w->cursor ){
		case 0 :
			CS_PauseExitSub( w ) ;
			break ;
		case 1 :
			Sys->replay_fight = 1 ;
			Sys->replay_status = 0 ;
			CS_PauseQuit( w ) ;
			sel_face_restore() ;
			break ;
		case 2 :
			w->page = 1 ;
			w->cursor = 1 ;
			break ;
		}
		sys_sound_req( SYS_SE_DECIDE, 8 ) ;
	}
}

/*==============================================================*/
/*			The same as a replay plays: it starts again			*/
/*==============================================================*/
static void CS_PauseMove05( PAUSE_WORK *w, int side )
{
	const PAUSE_LINE *ln ;
	int i ;
	Sint8 old ;

	if( !w->erase_flag ){
		ln = &pause_line[LINE_MATCH] ;
		for( i = 0 ; i < 3 ; i ++ ){
			GTrPrint( ln->x, ln->y, ln->pal, ln->mes ) ;
			ln ++ ;
		}
	}
	old = w->cursor ;
	if( ( Psw[side].on | Psw[side].repeat ) & KEY_UP ) w->cursor -- ;
	if( ( Psw[side].on | Psw[side].repeat ) & KEY_DOWN ) w->cursor ++ ;
	w->cursor = ( w->cursor + 3 ) % 3 ;
	w->cur_y = w->cursor + LINE_MATCH ;
	if( old != w->cursor ) sys_sound_req( SYS_SE_CURSOR, 8 ) ;
	if( Psw[side].on & joy_ok_ck_sub( side ) ){
		switch( w->cursor ){
		case 0 :
			CS_PauseExitSub( w ) ;
			break ;
		case 1 :
			Sys->replay_fight = 0 ;
			Sys->replay_status = 0 ;
			CS_PauseQuit( w ) ;
			stage_file_restore() ;
			break ;
		case 2 :
			w->page = 1 ;
			w->cursor = 1 ;
			break ;
		}
		sys_sound_req( SYS_SE_DECIDE, 8 ) ;
	}
}

/*==============================================================*/
/*			The replay is over: it starts again, or the exit	*/
/*==============================================================*/
static void CS_PauseMove06( PAUSE_WORK *w, int side )
{
	const PAUSE_LINE *ln ;
	int i ;
	Sint8 old ;
	Uint16 key ;

	if( !w->erase_flag ){
		ln = &pause_line[LINE_OVER] ;
		for( i = VER( 4, 0 ) ; VER( i, i < 4 ) ; VER( i --, i ++ ) ){
			GTrPrint( ln->x, ln->y, ln->pal, ln->mes ) ;
			ln ++ ;
		}
	}
	old = w->cursor ;
	key = VER( Psw[side].on | Psw[side].repeat, Psw[0].on | Psw[0].repeat | Psw[1].on | Psw[1].repeat ) ;
	if( key & KEY_UP ) w->cursor -- ;
	if( key & KEY_DOWN ) w->cursor ++ ;
	w->cursor &= 1 ;
	w->cur_y = w->cursor + LINE_OVER + 2 ;
	if( old != w->cursor ) sys_sound_req( SYS_SE_CURSOR, 8 ) ;
	if( VER( Psw[side].on & joy_ok_ck_sub( side ), ( Psw[0].on & joy_ok_ck_sub( 0 ) ) || ( Psw[1].on & joy_ok_ck_sub( 1 ) ) ) ){
		switch( w->cursor ){
		case 0 :
			Sys->replay_fight = 0 ;
			Sys->replay_status = 0 ;
			CS_PauseQuit( w ) ;
			stage_file_restore() ;
			break ;
		case 1 :
			w->page = 7 ;
			w->cursor = 1 ;
			break ;
		}
		sys_sound_req( SYS_SE_DECIDE, 8 ) ;
	}
}

/*==============================================================*/
/*			And its exit's question								*/
/*==============================================================*/
static void CS_PauseMove07( PAUSE_WORK *w, int side )
{
	const PAUSE_LINE *ln ;
	int i ;
	Sint8 old ;
	Uint16 key ;

	if( !w->erase_flag ){
		ln = &pause_line[LINE_OVER] ;
		for( i = VER( 2, 0 ) ; VER( i, i < 2 ) ; VER( i --, i ++ ) ){
			GTrPrint( ln->x, ln->y, ln->pal, ln->mes ) ;
			ln ++ ;
		}
		ln = &pause_line[LINE_QUIT] ;
		for( i = VER( 3, 0 ) ; VER( i, i < 3 ) ; VER( i --, i ++ ) ){
			GTrPrint( ln->x, ln->y, ln->pal, ln->mes ) ;
			ln ++ ;
		}
	}
	old = w->cursor ;
	key = VER( Psw[side].on | Psw[side].repeat, Psw[0].on | Psw[0].repeat | Psw[1].on | Psw[1].repeat ) ;
	if( key & KEY_UP ) w->cursor -- ;
	if( key & KEY_DOWN ) w->cursor ++ ;
	w->cursor &= 1 ;
	w->cur_y = w->cursor + LINE_QUIT + 1 ;
	if( old != w->cursor ) sys_sound_req( SYS_SE_CURSOR, 8 ) ;
	if( VER( Psw[side].on & joy_ok_ck_sub( 0 ), ( Psw[0].on & joy_ok_ck_sub( 0 ) ) || ( Psw[1].on & joy_ok_ck_sub( 1 ) ) ) ){
		if( !w->cursor ){
			CS_SoftReset( 2 ) ;
			Sys->mode_old = Sys->cs_mode_flag ;
			w->no_exit_flag = 1 ;
			w->unk_22 = 0 ;
		} else {
			w->page = 6 ;
			w->cursor = 1 ;
		}
		sys_sound_req( SYS_SE_DECIDE, 8 ) ;
	}
}

/****************************************************************/
/*			The screen darkened, the window opening and the box	*/
/*			on the cursor's line								*/
/****************************************************************/
void CS_PauseDraw( void )
{
	PAUSE_WORK *w = &CS_Pause_Work ;
	NLVERTEX00 *vt ;
	int i ;
	const PAUSE_LINE *ln ;
	Uint32 col ;
	Float z ;
	Float rate ;

	if( !w->pause_flag ) return ;
	vt = pause_vt[0] ;
	col = ( w->screen_flag + 96 ) << 24 ;
	z = w->screen_flag ? 0.8f : 0.99f ;
	for( i = 0 ; i < 4 ; i ++ ){
		vt[i].col = col ;
		vt[i].z = z ;
	}
	nlDispStripTrnsl( 4, vt ) ;
	if( vms_work.vm_busy_flag ) return ;
	if( w->erase_flag ) return ;
	rate = ( 11 - w->timer1 ) / 10.0f ;
	vt += 4 ;
	vt[0].x = vt[2].x = -( w->win_x * rate ) + CS_Option_Work.adjust_x + 316.0f ;
	vt[1].x = vt[3].x = CS_Option_Work.adjust_x + w->win_x * rate + 324.0f ;
	vt[0].y = vt[1].y = -( w->win_y * rate ) + CS_Option_Work.adjust_y + 236.0f ;
	vt[2].y = vt[3].y = CS_Option_Work.adjust_y + w->win_y * rate + 244.0f ;
	nlDispStripTrnsl( 4, vt ) ;
	vt += 4 ;
	vt[0].x = vt[2].x = -( w->win_x * rate ) + CS_Option_Work.adjust_x + 320.0f ;
	vt[1].x = vt[3].x = CS_Option_Work.adjust_x + w->win_x * rate + 320.0f ;
	vt[0].y = vt[1].y = -( w->win_y * rate ) + CS_Option_Work.adjust_y + 240.0f ;
	vt[2].y = vt[3].y = CS_Option_Work.adjust_y + w->win_y * rate + 240.0f ;
	nlDispStripTrnsl( 4, vt ) ;
	if( w->timer1 == 0 && w->routine_0 ){
		vt += 4 ;
		ln = &pause_line[w->cur_y] ;
		vt[0].x = vt[2].x = CS_Option_Work.adjust_x + ln->x * 4.0f - 4.0f ;
		vt[1].x = vt[3].x = CS_Option_Work.adjust_x + ln->end_x * 4.0f + 8.0f ;
		vt[0].y = vt[1].y = CS_Option_Work.adjust_y + ln->y * 4.0f - 2.0f ;
		vt[2].y = vt[3].y = CS_Option_Work.adjust_y + ln->y * 4.0f + 17.0f ;
		nlDispStripTrnsl( 4, vt ) ;
	}
}

/****************************************************************/
/*			A pad was pulled out: the window says so			*/
/****************************************************************/
static void CS_ShutDraw( void )
{
	CS_PauseDraw() ;
	if( !CS_Pause_Work.routine_0 ) return ;
	/* "the controller is pulled out, or", "the memory card is being recognized" */
#ifndef CVS1_WEST
	font_print( 190.0f, 216.0f, 0, "\203R\203\223\203g\203\215\201[\203\211\202\252\224\262\202\257\202\304\202\242\202\351\202\251" ) ;
	font_print( 190.0f, 246.0f, 0, "\203\201\203\202\203\212\201[\203J\201[\203h\202\314\224F\216\257\222\206\202\305\202\267" ) ;
#else
	font_print( 150.0f, 216.0f, 0, "A contoroller was removed, or a" ) ;
	font_print( 150.0f, 246.0f, 0, "Memory Card is Being recognized." ) ;
#endif
	font_tex_send() ;
}

/*==============================================================*/
/*			The options' buttons and vibration to the button	*/
/*			config												*/
/*==============================================================*/
static void key_cfg_ld( void )
{
	OPTION_WORK *op = &CS_Option_Work ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		CS_Gmkey_Work[i].cursor = 0 ;
		CS_Gmkey_Work[i].side = i ;
		CS_Gmkey_Work[i].vib = ( op->purupuru >> i ) & 1 ;
		CS_Gmkey_Work[i].key[0] = op->key_conf[i].key[0] ;
		CS_Gmkey_Work[i].key[1] = op->key_conf[i].key[1] ;
		CS_Gmkey_Work[i].key[2] = op->key_conf[i].key[2] ;
		CS_Gmkey_Work[i].key[3] = op->key_conf[i].key[3] ;
		CS_Gmkey_Work[i].key[4] = op->key_conf[i].key[4] ;
		CS_Gmkey_Work[i].key[5] = op->key_conf[i].key[5] ;
	}
}

/*==============================================================*/
/*			And back											*/
/*==============================================================*/
static void key_cfg_st( void )
{
	int i ;

	CS_Option_Work.purupuru = 0 ;
	for( i = 0 ; i < 2 ; i ++ ){
		CS_Option_Work.purupuru |= CS_Gmkey_Work[i].vib << i ;
		CS_Option_Work.key_conf[i].key[0] = CS_Gmkey_Work[i].key[0] ;
		CS_Option_Work.key_conf[i].key[1] = CS_Gmkey_Work[i].key[1] ;
		CS_Option_Work.key_conf[i].key[2] = CS_Gmkey_Work[i].key[2] ;
		CS_Option_Work.key_conf[i].key[3] = CS_Gmkey_Work[i].key[3] ;
		CS_Option_Work.key_conf[i].key[4] = CS_Gmkey_Work[i].key[4] ;
		CS_Option_Work.key_conf[i].key[5] = CS_Gmkey_Work[i].key[5] ;
	}
}

/****************************************************************/
/*			The button config									*/
/****************************************************************/
void CS_KeyConfMove( PAUSE_WORK *w )
{
	sprite_keep_flag = 1 ;
	here_busy_flag = 1 ;
	w->no_exit_flag = 1 ;
	if( !w->key_r_no ){
		if( w->timer1 ) w->timer1 -- ;
		else {
			w->key_r_no ++ ;
			CS_Gmkey_Work[0].line = LINE_KEY_FUNC ;
			CS_Gmkey_Work[1].line = LINE_KEY_FUNC ;
		}
	} else {
		if( !w->erase_flag ) GTrPrint( 60, 34, 33, "BUTTON CONFIG." ) ;
		CS_KeyConfMove_sub( w, &CS_Gmkey_Work[0] ) ;
		CS_KeyConfMove_sub( w, &CS_Gmkey_Work[1] ) ;
		if( Psw[0].new || Psw[1].new ){
			w->screen_flag = 0 ;
			w->timer0 = PAUSE_TIME ;
		}
		if( w->timer0 ) w->timer0 -- ;
		else if( w->screen_flag != 96 ) w->screen_flag ++ ;
	}
	SysTransSet( CS_KeyConfDraw ) ;
	if( !w->key_config ){
		w->screen_flag = 0 ;
		w->erase_flag = 0 ;
		w->routine_0 = 0 ;
		w->timer0 = PAUSE_TIME ;
		w->timer1 = 10 ;
		w->win_x = 98.0f ;
		w->win_y = 80.0f ;
		key_cfg_st() ;
	}
}

/*==============================================================*/
/*			A side's settings									*/
/*==============================================================*/
static void CS_KeyConfMove_sub( PAUSE_WORK *w, KEY_SET *ks )
{
	const PAUSE_LINE *ln ;
	Sint8 *val ;
	int max ;
	int side ;
	Sint8 old ;
	int i ;

	if( !w->erase_flag ){
		side = ks->side ;
		GTrPrint( side * 53 + 30, 40, side + 14, "PLAYER%d", ( Sint8 )side + 1 ) ;
	}
	if( port_peri[ks->side]->support & 0x101 ){
		key_line_disp( ks, LINE_KEY, 4 ) ;
		key_line_disp( ks, LINE_KEY_VIB, 3 ) ;
		key_line_disp( ks, LINE_KEY_TRAIN, 2 ) ;
	} else key_line_disp( ks, LINE_KEY, 9 ) ;
	old = ks->cursor ;
	if( ( Psw[ks->side].on | Psw[ks->side].repeat ) & KEY_UP ) ks->cursor -- ;
	if( ( Psw[ks->side].on | Psw[ks->side].repeat ) & KEY_DOWN ) ks->cursor ++ ;
	ks->cursor = ( ks->cursor + 9 ) % 9 ;
	if( old != ks->cursor ) sys_sound_req( SYS_SE_CURSOR, 8 ) ;
	switch( ks->cursor ){
	case 0 :
	case 1 :
	case 2 :
	case 3 :
	case 4 :
	case 5 :
		ks->line = LINE_KEY_FUNC ;
		max = 9 ;
		val = &ks->key[ks->cursor] ;
		break ;
	case 6 :
		ks->line = LINE_KEY_ONOFF ;
		max = 2 ;
		val = &ks->vib ;
		break ;
	case 7 :
		ks->line = LINE_KEY + 7 ;
		max = -1 ;
		if( Psw[ks->side].on & joy_ok_ck_sub( ks->side ) ){
			ks->vib = 0 ;
			ks->unk_03 = 0 ;
			ks->key[0] = 0 ;
			ks->key[1] = 1 ;
			ks->key[2] = 2 ;
			ks->key[3] = 3 ;
			ks->key[4] = 4 ;
			ks->key[5] = 5 ;
			sys_sound_req( SYS_SE_DECIDE, 8 ) ;
		}
		break ;
	case 8 :
		ks->line = LINE_KEY + 8 ;
		max = -1 ;
		if( Psw[ks->side].on & joy_ok_ck_sub( ks->side ) ){
			w->key_config = 0 ;
			w->key_r_no = 0 ;
			sys_sound_req( SYS_SE_DECIDE, 8 ) ;
		}
		break ;
	}
	if( max > 0 ){
		old = *val ;
		if( ( Psw[ks->side].on | Psw[ks->side].repeat ) & KEY_LEFT ) ( *val ) -- ;
		if( ( Psw[ks->side].on | Psw[ks->side].repeat ) & KEY_RIGHT ) ( *val ) ++ ;
		*val = ( *val + max ) % max ;
		if( old != *val ){
			key_cfg_st() ;
			sys_sound_req( SYS_SE_SELECT, 8 ) ;
			if( ks->cursor == 6 && *val ) Vib_req( ks->side, 1 ) ;
		}
		ks->line += *val ;
	}
	if( !w->erase_flag ){
		for( i = 0 ; i < 6 ; i ++ ){
			ln = &pause_line[ks->key[i] + LINE_KEY_FUNC] ;
			GTrPrint( ks->side * 53 + ln->x, ln->y + i * 4, ln->pal + i, ln->mes ) ;
		}
		ln = &pause_line[ks->vib + LINE_KEY_ONOFF] ;
		GTrPrint( ks->side * 53 + ln->x, ln->y, ln->pal, ln->mes ) ;
	}
}

/*==============================================================*/
/*			Its window, and the box on each side's line			*/
/*==============================================================*/
static void CS_KeyConfDraw( void )
{
	KEY_SET *ks ;
	NLVERTEX00 *vt ;
	const PAUSE_LINE *ln ;
	int i ;

	CS_PauseDraw() ;
	if( !CS_Pause_Work.key_r_no ) return ;
	vt = pause_vt[3] ;
	for( i = 0 ; i < 2 ; i ++ ){
		ks = &CS_Gmkey_Work[i] ;
		ln = &pause_line[ks->line] ;
		vt[0].x = vt[2].x = CS_Option_Work.adjust_x + ( ln->x + i * 53 ) * 4.0f - 4.0f ;
		vt[1].x = vt[3].x = CS_Option_Work.adjust_x + ( ln->end_x + i * 53 ) * 4.0f + 8.0f ;
		if( ks->cursor <= 5 ) ln = &pause_line[ks->cursor + LINE_KEY] ;
		vt[0].y = vt[1].y = CS_Option_Work.adjust_y + ln->y * 4.0f - 2.0f ;
		vt[2].y = vt[3].y = CS_Option_Work.adjust_y + ln->y * 4.0f + 17.0f ;
		nlDispStripTrnsl( 4, vt ) ;
	}
}

/*==============================================================*/
/*			n of its lines from no, on the side's half			*/
/*==============================================================*/
static void key_line_disp( KEY_SET *ks, int no, int n )
{
	const PAUSE_LINE *ln ;
	int i ;

	if( !CS_Pause_Work.erase_flag ){
		ln = &pause_line[no] ;
		for( i = 0 ; i < n ; i ++, ln ++ ) GTrPrint( ks->side * 53 + ln->x, ln->y, ln->pal, ln->mes ) ;
	}
}
#endif
