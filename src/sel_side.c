/* The select's characters and its marks for each side. First what is open to a side, and the lists of
   characters by ratio, a wheel of pictures on each side. Then the marks: works of list 4 that watch the
   side's team and ratios and move a model of the scene by them, each set by a routine of its own, run
   by its steps, and ended when the side's fighter changes its routine. */
#include "system.h"
#include "work.h"
#include "hit_work.h"
#include "scene.h"
#include "sel_side.h"
#include "fighter.h"
#include "vms.h"
#include "select.h"
#include "sound.h"
#include "obj_uv.h"

extern void work_uv_copy( PLAYER_WORK *w, Sint32 no ) ;	/* a work's model takes the UVs of the scene's model no */
extern Sint16 sel_list_cnt[2][4] ;	/* the characters left on each side's lists, by ratio */
extern Uint8 sel_use_tbl[2][PL_MAX] ;	/* the characters each side has taken */
extern void sel_cursor_set( Uint8 side ) ;

static void sel_list_init( PLAYER_WORK *w ) ;
static void sel_list_main( PLAYER_WORK *w ) ;
static void sel_list_in( PLAYER_WORK *w ) ;
static void sel_list_move( PLAYER_WORK *w ) ;
static void sel_list_out( PLAYER_WORK *w ) ;
static void sel_list_jmp( PLAYER_WORK *w ) ;
static void sel_mark_init( PLAYER_WORK *w ) ;
static void sel_mark_main( PLAYER_WORK *w ) ;

/*--------------------------------------------------------------*/
/*			A character is on list no of a side: bit is its		*/
/*			lists, one or two with everyone's ratio alike; the	*/
/*			hidden ones once they are open						*/
/*--------------------------------------------------------------*/
static int sel_list_ck( int chr, int bit, int no, int side )
{
	if( !Sys->pair_mode ){
		if( ( bit & 3 ) != no ) return 0 ;
	}
	if( chr == PL_AKUMA && !( vms_side[side].use_player[0] & ( 1 << chr ) ) ) return 0 ;
	if( chr == PL_MORRIGAN && !( vms_side[side].use_player[0] & ( 1 << chr ) ) ) return 0 ;
	if( chr == PL_NAKORURU && !( vms_side[side].use_player[0] & ( 1 << chr ) ) ) return 0 ;
	if( chr == PL_EVIL_RYU && !( vms_side[side].ex_player[0] & 1 ) ) return 0 ;
	if( chr == PL_OROCHI_IORI && !( vms_side[side].ex_player[0] & 0x20000 ) ) return 0 ;
	return -1 ;
}

/*==============================================================*/
/*			A character's EX form is open to a side: the hidden	*/
/*			ones and Dan and Joe have none						*/
/*==============================================================*/
int sel_chr_open_ck( int chr, int no, int side )
{
	if( chr == PL_AKUMA || chr == PL_MORRIGAN || chr == PL_NAKORURU || chr == PL_RYU || chr == PL_EVIL_RYU
			|| chr == PL_IORI || chr == PL_OROCHI_IORI PRO( || chr == PL_DAN || chr == PL_JOE ) ) return 0 ;
	if( !( ( 1 << chr ) & vms_side[side].ex_player[0] ) && chr < 32 ) return 0 ;
	if( VER( !( ( 1 << ( chr - 32 ) ) & vms_side[side].ex_player[1] ) && chr >= 32, !( 1 & vms_side[side].ex_player[1] ) && chr == 32 ) ) return 0 ;
	return -1 ;
}

/*==============================================================*/
/*			A character's first or second colour of a side's	*/
/*			own is open on its card								*/
/*==============================================================*/
int vms_char_open_ck( int pl_type, int side, int ex )
{
	if( ex == 0 ){
		int no = pl_type ;	/* this side of the test has its own copy */

		if( !( vms_work.card_open[side][0] & ( 1 << no ) ) && no < 32 ) return 0 ;
		if( !( vms_work.card_open[side][1] & VER( ( 1 << ( no - 32 ) ), 1 ) ) ){
			if( no VER( >=, == ) 32 ) return 0 ;
			return -1 ;
		}
	}
	else {
		if( !( vms_work.card_ex[side][0] & ( 1 << pl_type ) ) && pl_type < 32 ) return 0 ;
		if( !( vms_work.card_ex[side][1] & VER( ( 1 << ( pl_type - 32 ) ), 1 ) ) && pl_type VER( >=, == ) 32 ) return 0 ;
	}
	return -1 ;
}

/*==============================================================*/
/*			A character's colours past the fourth are open to	*/
/*			a side												*/
/*==============================================================*/
int sel_col_open_ck( int chr, int side )
{
	if( !( ( 1 << chr ) & vms_side[side].col_player[0] ) && chr < 32 ) return 0 ;
	if( VER( !( ( 1 << ( chr - 32 ) ) & vms_side[side].col_player[1] ) && chr >= 32, !( 1 & vms_side[side].col_player[1] ) && chr == 32 ) ) return 0 ;
	return -1 ;
}

/*==============================================================*/
/*			A side's list of the characters of a ratio: a		*/
/*			picture for each, one behind the other				*/
/*==============================================================*/
void sel_chr_list_set( int groove, int list, int side, int cnt )
{
	PLAYER_WORK *w ;
	SEL_LIST_LW *lw ;
	const Uint8 *tbl = sel_list_tbl[groove] ;
	int i, n ;

	if( Sys->pair_mode && list != 1 ) return ;
	if( side == 0 ){
		n = 0 ;
		for( i = 0 ; i < PL_MAX ; i ++ ){
			if( sel_list_ck( tbl[i * 2], tbl[i * 2 + 1], list, side ) == 0 ) continue ;
			n ++ ;
		}
		sel_list_cnt[side][list] = n ;
		n = 0 ;
		for( i = 0 ; i < PL_MAX ; i ++ ){
			if( sel_list_ck( tbl[i * 2], tbl[i * 2 + 1], list, side ) == 0 ) continue ;
			if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
			lw = SEL_LIST( w ) ;
			w->disp_flag = 1 ;
			w->jmp_addr = sel_list_jmp ;
			lw->groove = groove ;
			lw->list = list ;
			lw->side = side ;
			lw->no = n ;
			w->timer1 = sel_list_cnt[side][list] ;
			w->obj = scene_head->obj[1] ;
			w->draw_type = 5 ;
			w->trans_type = 2 ;
			lw->unk_09 = 0 ;
			lw->member = 0 ;
			lw->chr = tbl[i * 2] ;
			if( list == Sys->sel_cur[0] && n == 0 ) Sys->sel_pl_type[0][0] = lw->chr ;
			n ++ ;
		}
		if( sel_list_cnt[side][list] ) Sys->sel_list_open |= 1 << ( side * 4 + list ) ;
	}
	else {
		n = 0 ;
		for( i = PL_MAX - 1 ; i >= 0 ; i -- ){
			if( sel_list_ck( tbl[i * 2], tbl[i * 2 + 1], list, side ) == 0 ) continue ;
			n ++ ;
		}
		sel_list_cnt[side][list] = n ;
		n = 0 ;
		for( i = PL_MAX - 1 ; i >= 0 ; i -- ){
			if( sel_list_ck( tbl[i * 2], tbl[i * 2 + 1], list, side ) == 0 ) continue ;
			if( ( w = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
			lw = SEL_LIST( w ) ;
			w->disp_flag = 1 ;
			w->jmp_addr = sel_list_jmp ;
			lw->groove = groove ;
			lw->list = list ;
			lw->side = side ;
			lw->no = n ;
			w->timer1 = sel_list_cnt[side][list] ;
			w->obj = scene_head->obj[1] ;
			w->draw_type = 5 ;
			w->trans_type = 2 ;
			lw->unk_09 = 0 ;
			lw->chr = tbl[i * 2] ;
			if( list == Sys->sel_cur[1] && n == 0 ) Sys->sel_pl_type[1][0] = lw->chr ;
			n ++ ;
		}
		if( sel_list_cnt[side][list] ) Sys->sel_list_open |= 1 << ( side * 4 + list ) ;
	}
}

/****************************************************************/
/*			A picture of a side's lists							*/
/****************************************************************/
static void sel_list_init( PLAYER_WORK *w )
{
	SEL_LIST_LW *lw = SEL_LIST( w ) ;
	int no ;

	w->routine_0 ++ ;
	lw->cur = Sys->sel_cur[lw->side] ;
	lw->place = Sys->sel_place[lw->side][lw->list] ;
	if( lw->list == ( ( lw->cur + 2 ) & 3 ) ) w->disp_flag = 0 ;
	if( lw->side == 0 ){
		w->pos.x = -3.5f ;
		w->rot[1] = 0x2aab ;
	}
	else {
		w->pos.x = 3.5f ;
		w->rot[1] = 0xd555 ;
	}
	switch( lw->list ){
	case 0 : w->pos.y = 2.5f ; break ;
	case 1 : w->pos.y = 0.0f ; break ;
	case 2 : w->pos.y = -2.5f ; break ;
	case 3 : default : w->pos.y = -5.0f ; break ;
	}
	w->pos.z = -190.0f - lw->no * 3.0f ;
	no = rt_face_tbl[lw->groove][lw->chr] ;
	w->obj = scene_head->obj[no] ;
}

/*==============================================================*/
static void sel_list_main( PLAYER_WORK *w )
{
	SEL_LIST_LW *lw = SEL_LIST( w ) ;	/* not used */
	static void ( *sel_list_main_tbl[] )( PLAYER_WORK *w ) = {
		sel_list_in, sel_list_move, sel_list_out,
	} ;

	sel_list_main_tbl[w->routine_1]( w ) ;
}

/* it comes forward to its place; the first one there lets its side choose */
static void sel_list_in( PLAYER_WORK *w )
{
	SEL_LIST_LW *lw = SEL_LIST( w ) ;

	if( w->pos.z >= 10.0f - lw->no * 3.0f || Sys->sel_step[lw->side] == 0x30 ){
		w->pos.z = 10.0f - lw->no * 3.0f ;
		if( Sys->sel_step[lw->side] < 0x30 && lw->no == 0 ){
			Sys->sel_step[lw->side] = 0x30 ;
			if( Sys->sanka_flag == 3 && Sys->entry_flag && lw->side ) ;	/* does nothing */
			bgm_req( VOICE_SEL_PL ) ;
		}
		w->routine_1 ++ ;
	}
	else w->pos.z += 6.0f ;
}

/* it follows the cursor, up and down by its list and back and forth by its place on it, and once its
   character is taken or its list closes, goes */
static void sel_list_move( PLAYER_WORK *w )
{
	SEL_LIST_LW *lw = SEL_LIST( w ) ;
	const Uint8 *tbl ;
	int i, n ;
	Sint16 next ;
	Float y ;

	if( !( Sys->sel_list_open & ( 1 << ( lw->side * 4 + lw->list ) ) ) ){
		w->routine_1 ++ ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		return ;
	}
	if( lw->member != Sys->sel_member[lw->side] ){
		if( Sys->pair_mode == 0 ){
			if( sel_use_tbl[lw->side][lw->chr] ){
				if( lw->no >= lw->place ) w->pos.z = 10.0f - ( lw->no - lw->place ) * 3.0f ;
				else w->pos.z = 10.0f - ( ( lw->no + w->timer1 ) - lw->place ) * 3.0f ;
				w->routine_1 ++ ;
				w->routine_2 = 0 ;
				w->routine_3 = 0 ;
				return ;
			}
			/* the characters left counted again, and this one's place among them */
			tbl = sel_list_tbl[lw->groove] ;
			if( lw->side == 0 ){
				n = 0 ;
				for( i = 0 ; i < PL_MAX ; i ++ ){
					if( sel_use_tbl[lw->side][tbl[i * 2]] ) continue ;
					if( sel_list_ck( tbl[i * 2], tbl[i * 2 + 1], lw->list, lw->side ) == 0 ) continue ;
					n ++ ;
				}
				w->timer1 = n ;
				n = 0 ;
				for( i = 0 ; i < PL_MAX ; i ++ ){
					if( sel_use_tbl[lw->side][tbl[i * 2]] ) continue ;
					if( sel_list_ck( tbl[i * 2], tbl[i * 2 + 1], lw->list, lw->side ) == 0 ) continue ;
					if( lw->chr == tbl[i * 2] ){
						lw->no = n ;
						break ;
					}
					n ++ ;
				}
			}
			else {
				n = 0 ;
				for( i = PL_MAX - 1 ; i >= 0 ; i -- ){
					if( sel_use_tbl[lw->side][tbl[i * 2]] ) continue ;
					if( sel_list_ck( tbl[i * 2], tbl[i * 2 + 1], lw->list, lw->side ) == 0 ) continue ;
					n ++ ;
				}
				w->timer1 = n ;
				n = 0 ;
				for( i = PL_MAX - 1 ; i >= 0 ; i -- ){
					if( sel_use_tbl[lw->side][tbl[i * 2]] ) continue ;
					if( sel_list_ck( tbl[i * 2], tbl[i * 2 + 1], lw->list, lw->side ) == 0 ) continue ;
					if( lw->chr == tbl[i * 2] ){
						lw->no = n ;
						break ;
					}
					n ++ ;
				}
			}
			if( Sys->sel_place[lw->side][lw->list] <= w->timer1 ){
				w->routine_2 = 1 ;
				lw->place = Sys->sel_place[lw->side][lw->list] ;
			}
			if( lw->no >= lw->place ) w->pos.z = 10.0f - ( lw->no - lw->place ) * 3.0f ;
			else w->pos.z = 10.0f - ( ( lw->no + w->timer1 ) - lw->place ) * 3.0f ;
		}
		lw->member = Sys->sel_member[lw->side] ;
	}
	/* its height, by how far its list is from the one the side is on */
	switch( w->routine_3 ){
	case 0 :
		if( lw->cur != Sys->sel_cur[lw->side] ){
			if( Sys->sel_cur_dir[lw->side] < 0 ){
				w->routine_3 = 2 ;
				if( ( Sys->sel_list_open & ( 15 << ( lw->side * 4 ) ) ) == 15 << ( lw->side * 4 ) ){
					if( lw->list == ( ( lw->cur + 2 ) & 3 ) ) w->pos.y = -5.0f ;
				}
			}
			else {
				w->routine_3 = 1 ;
				if( ( Sys->sel_list_open & ( 15 << ( lw->side * 4 ) ) ) == 15 << ( lw->side * 4 ) ){
					if( lw->list == ( ( lw->cur + 2 ) & 3 ) ) w->pos.y = 5.0f ;
				}
			}
			w->disp_flag = 1 ;
			lw->cur = Sys->sel_cur[lw->side] ;
		}
		if( ( Sys->sel_list_open & ( 15 << ( lw->side * 4 ) ) ) != 15 << ( lw->side * 4 ) ){
			if( w->pos.y == -5.0f ){
				w->routine_3 = 2 ;
				w->disp_flag = 1 ;
			}
		}
		break ;
	case 1 :
		if( lw->cur != Sys->sel_cur[lw->side] ){
			if( ( Sys->sel_list_open & ( 15 << ( lw->side * 4 ) ) ) == 15 << ( lw->side * 4 ) ) w->pos.y = 2.5f - ( ( lw->list - ( ( lw->cur - 1 ) & 3 ) ) & 3 ) * 2.5f ;
			else {
				if( lw->cur - lw->list == 2 ) y = -2.5f ;
				else if( lw->cur - lw->list == -2 ) y = 2.5f ;
				else y = ( lw->cur - lw->list ) * 2.5f ;
				w->pos.y = y ;
			}
			if( Sys->sel_cur_dir[lw->side] < 0 ){
				w->routine_3 = 2 ;
				if( ( Sys->sel_list_open & ( 15 << ( lw->side * 4 ) ) ) == 15 << ( lw->side * 4 ) ){
					if( lw->list == ( ( lw->cur + 2 ) & 3 ) ) w->pos.y = -5.0f ;
				}
			}
			else {
				w->routine_3 = 1 ;
				if( ( Sys->sel_list_open & ( 15 << ( lw->side * 4 ) ) ) == 15 << ( lw->side * 4 ) ){
					if( lw->list == ( ( lw->cur + 2 ) & 3 ) ) w->pos.y = 5.0f ;
				}
			}
			w->disp_flag = 1 ;
			lw->cur = Sys->sel_cur[lw->side] ;
		}
		else {
			if( ( Sys->sel_list_open & ( 15 << ( lw->side * 4 ) ) ) == 15 << ( lw->side * 4 ) ){
				if( w->pos.y > 2.5f - ( ( lw->list - ( ( lw->cur - 1 ) & 3 ) ) & 3 ) * 2.5f ) w->pos.y -= 0.625f ;
				else {
					w->pos.y += 0.625f ;
					if( w->pos.y >= 2.5f - ( ( lw->list - ( ( lw->cur - 1 ) & 3 ) ) & 3 ) * 2.5f ){
						w->pos.y = 2.5f - ( ( lw->list - ( ( lw->cur - 1 ) & 3 ) ) & 3 ) * 2.5f ;
						w->routine_3 = 0 ;
					}
				}
				if( lw->list == ( ( lw->cur + 2 ) & 3 ) ) w->disp_flag = 0 ;
			}
			else {
				if( lw->cur - lw->list == 2 ) y = -2.5f ;
				else if( lw->cur - lw->list == -2 ) y = 2.5f ;
				else y = ( lw->cur - lw->list ) * 2.5f ;
				if( w->pos.y > y ) w->pos.y -= 0.625f ;
				else {
					w->pos.y += 0.625f ;
					if( w->pos.y >= y ){
						w->pos.y = y ;
						w->routine_3 = 0 ;
					}
				}
			}
		}
		break ;
	case 2 :
		if( lw->cur != Sys->sel_cur[lw->side] ){
			if( ( Sys->sel_list_open & ( 15 << ( lw->side * 4 ) ) ) == 15 << ( lw->side * 4 ) ) w->pos.y = 2.5f - ( ( lw->list - ( ( lw->cur - 1 ) & 3 ) ) & 3 ) * 2.5f ;
			else {
				if( lw->cur - lw->list == 2 ) y = -2.5f ;
				else if( lw->cur - lw->list == -2 ) y = 2.5f ;
				else y = ( lw->cur - lw->list ) * 2.5f ;
				w->pos.y = y ;
			}
			if( Sys->sel_cur_dir[lw->side] < 0 ){
				w->routine_3 = 2 ;
				if( ( Sys->sel_list_open & ( 15 << ( lw->side * 4 ) ) ) == 15 << ( lw->side * 4 ) ){
					if( lw->list == ( ( lw->cur + 2 ) & 3 ) ) w->pos.y = -5.0f ;
				}
			}
			else {
				w->routine_3 = 1 ;
				if( ( Sys->sel_list_open & ( 15 << ( lw->side * 4 ) ) ) == 15 << ( lw->side * 4 ) ){
					if( lw->list == ( ( lw->cur + 2 ) & 3 ) ) w->pos.y = 5.0f ;
				}
			}
			w->disp_flag = 1 ;
			lw->cur = Sys->sel_cur[lw->side] ;
		}
		else {
			if( ( Sys->sel_list_open & ( 15 << ( lw->side * 4 ) ) ) == 15 << ( lw->side * 4 ) ){
				if( w->pos.y < 2.5f - ( ( lw->list - ( ( lw->cur - 1 ) & 3 ) ) & 3 ) * 2.5f ) w->pos.y += 0.625f ;
				else {
					w->pos.y -= 0.625f ;
					if( w->pos.y <= 2.5f - ( ( lw->list - ( ( lw->cur - 1 ) & 3 ) ) & 3 ) * 2.5f ){
						w->pos.y = 2.5f - ( ( lw->list - ( ( lw->cur - 1 ) & 3 ) ) & 3 ) * 2.5f ;
						w->routine_3 = 0 ;
					}
				}
				if( lw->list == ( ( lw->cur + 2 ) & 3 ) ) w->disp_flag = 0 ;
			}
			else {
				if( lw->cur - lw->list == 2 ) y = -2.5f ;
				else if( lw->cur - lw->list == -2 ) y = 2.5f ;
				else y = ( lw->cur - lw->list ) * 2.5f ;
				if( w->pos.y < y ) w->pos.y += 0.625f ;
				else {
					w->pos.y -= 0.625f ;
					if( w->pos.y <= y ){
						w->routine_3 = 0 ;
						w->pos.y = y ;
					}
				}
			}
		}
		break ;
	}
	/* its depth, by its place from the one the cursor is on */
	switch( w->routine_2 ){
	case 0 :
		if( lw->place != Sys->sel_place[lw->side][lw->list] ){
			if( Sys->sel_cur_dir[lw->side] > 0 ){
				w->routine_2 = 1 ;
				if( lw->no == lw->place ){
					w->routine_2 = 2 ;
					w->pos.z = -200.0f ;
				}
			}
			else {
				w->routine_2 = 3 ;
				next = lw->no + 1 ;
				if( next >= w->timer1 ) next = 0 ;
				if( next == lw->place ) w->routine_2 = 4 ;
			}
			lw->place = Sys->sel_place[lw->side][lw->list] ;
		}
		break ;
	case 1 :
		if( lw->place != Sys->sel_place[lw->side][lw->list] ){
			if( lw->no >= lw->place ) w->pos.z = 10.0f - ( lw->no - lw->place ) * 3.0f ;
			else w->pos.z = 10.0f - ( ( lw->no + w->timer1 ) - lw->place ) * 3.0f ;
			if( Sys->sel_cur_dir[lw->side] > 0 ){
				w->routine_2 = 1 ;
				if( lw->no == lw->place ){
					w->routine_2 = 2 ;
					w->pos.z = -200.0f ;
				}
			}
			else {
				w->routine_2 = 3 ;
				next = lw->no + 1 ;
				if( next >= w->timer1 ) next = 0 ;
				if( next == lw->place ) w->routine_2 = 4 ;
			}
			lw->place = Sys->sel_place[lw->side][lw->list] ;
		}
		else {
			if( lw->no >= lw->place ){
				w->pos.z += 0.75f ;
				if( w->pos.z >= 10.0f - ( lw->no - lw->place ) * 3.0f ){
					w->pos.z = 10.0f - ( lw->no - lw->place ) * 3.0f ;
					w->routine_2 = 0 ;
				}
			}
			else {
				w->pos.z += 0.75f ;
				if( w->pos.z >= 10.0f - ( ( lw->no + w->timer1 ) - lw->place ) * 3.0f ){
					w->pos.z = 10.0f - ( ( lw->no + w->timer1 ) - lw->place ) * 3.0f ;
					w->routine_2 = 0 ;
				}
			}
		}
		break ;
	case 2 :
		if( lw->place != Sys->sel_place[lw->side][lw->list] ){
			if( lw->no >= lw->place ) w->pos.z = 10.0f - ( lw->no - lw->place ) * 3.0f ;
			else w->pos.z = 10.0f - ( ( lw->no + w->timer1 ) - lw->place ) * 3.0f ;
			if( Sys->sel_cur_dir[lw->side] > 0 ){
				w->routine_2 = 1 ;
				if( lw->no == lw->place ){
					w->routine_2 = 2 ;
					w->pos.z = -200.0f ;
				}
			}
			else {
				w->routine_2 = 3 ;
				next = lw->no + 1 ;
				if( next >= w->timer1 ) next = 0 ;
				if( next == lw->place ) w->routine_2 = 4 ;
			}
			lw->place = Sys->sel_place[lw->side][lw->list] ;
		}
		else {
			if( lw->no >= lw->place ){
				w->pos.z += 10.0f ;
				if( w->pos.z >= 10.0f - ( lw->no - lw->place ) * 3.0f ){
					w->pos.z = 10.0f - ( lw->no - lw->place ) * 3.0f ;
					w->routine_2 = 0 ;
				}
			}
			else {
				w->pos.z += 10.0f ;
				if( w->pos.z >= 10.0f - ( ( lw->no + w->timer1 ) - lw->place ) * 3.0f ){
					w->pos.z = 10.0f - ( ( lw->no + w->timer1 ) - lw->place ) * 3.0f ;
					w->routine_2 = 0 ;
				}
			}
		}
		break ;
	case 3 :
		if( lw->place != Sys->sel_place[lw->side][lw->list] ){
			if( lw->no >= lw->place ) w->pos.z = 10.0f - ( lw->no - lw->place ) * 3.0f ;
			else w->pos.z = 10.0f - ( ( lw->no + w->timer1 ) - lw->place ) * 3.0f ;
			if( Sys->sel_cur_dir[lw->side] > 0 ){
				w->routine_2 = 1 ;
				if( lw->no == lw->place ){
					w->routine_2 = 2 ;
					w->pos.z = -200.0f ;
				}
			}
			else {
				w->routine_2 = 3 ;
				next = lw->no + 1 ;
				if( next >= w->timer1 ) next = 0 ;
				if( next == lw->place ) w->routine_2 = 4 ;
			}
			lw->place = Sys->sel_place[lw->side][lw->list] ;
		}
		else {
			if( lw->no >= lw->place ){
				w->pos.z -= 0.75f ;
				if( w->pos.z <= 10.0f - ( lw->no - lw->place ) * 3.0f ){
					w->pos.z = 10.0f - ( lw->no - lw->place ) * 3.0f ;
					w->routine_2 = 0 ;
				}
			}
			else {
				w->pos.z -= 0.75f ;
				if( w->pos.z <= 10.0f - ( ( lw->no + w->timer1 ) - lw->place ) * 3.0f ){
					w->pos.z = 10.0f - ( ( lw->no + w->timer1 ) - lw->place ) * 3.0f ;
					w->routine_2 = 0 ;
				}
			}
		}
		break ;
	case 4 :
		if( lw->place != Sys->sel_place[lw->side][lw->list] ){
			if( lw->no >= lw->place ) w->pos.z = 10.0f - ( lw->no - lw->place ) * 3.0f ;
			else w->pos.z = 10.0f - ( ( lw->no + w->timer1 ) - lw->place ) * 3.0f ;
			if( Sys->sel_cur_dir[lw->side] > 0 ){
				w->routine_2 = 1 ;
				if( lw->no == lw->place ){
					w->routine_2 = 2 ;
					w->pos.z = -200.0f ;
				}
			}
			else {
				w->routine_2 = 3 ;
				next = lw->no + 1 ;
				if( next >= w->timer1 ) next = 0 ;
				if( next == lw->place ) w->routine_2 = 4 ;
			}
			lw->place = Sys->sel_place[lw->side][lw->list] ;
		}
		else {
			if( lw->no >= lw->place ){
				w->pos.z -= 10.0f ;
				if( w->pos.z <= -200.0f ){
					w->pos.z = 13.0f ;
					w->routine_2 = 3 ;
				}
			}
			else {
				w->pos.z -= 10.0f ;
				if( w->pos.z <= -200.0f ){
					w->pos.z = 13.0f ;
					w->routine_2 = 3 ;
				}
			}
		}
		break ;
	}
	if( lw->list == Sys->sel_cur[lw->side] && lw->no == Sys->sel_place[lw->side][lw->list] ) Sys->sel_pl_type[lw->side][Sys->sel_member[lw->side]] = lw->chr ;
}

/* it flies off past the screen */
static void sel_list_out( PLAYER_WORK *w )
{
	SEL_LIST_LW *lw = SEL_LIST( w ) ;

	switch( w->routine_2 ){
	case 0 :
		w->timer1 = 60 ;
		w->routine_2 ++ ;
		w->spd.z = 0.03f ;
	case 1 :
		if( lw->no & 1 ) w->pos.y += 0.03f ;
		else w->pos.y -= 0.03f ;
		w->pos.z += w->spd.z ;
		w->spd.z += 0.01f ;
		if( lw->side ){
			w->rot[1] += 546 ;
			if( w->rot[1] >= 0 ) w->rot[1] = w->rot[1] ;	/* does nothing */
		}
		else {
			w->rot[1] -= 546 ;
			if( w->rot[1] < 0 ) w->rot[1] = w->rot[1] ;	/* likewise */
		}
		w->timer1 -- ;
		if( w->timer1 <= 0 || w->pos.z >= 20.0f ){
			w->routine_2 ++ ;
			w->disp_flag = 0 ;
		}
		break ;
	default :
		Push_work( w ) ;
		break ;
	}
}

/*==============================================================*/
static void sel_list_jmp( PLAYER_WORK *w )
{
	static void ( *sel_list_jmp_tbl[] )( PLAYER_WORK *w ) = {
		sel_list_init, sel_list_main,
	} ;

	sel_list_jmp_tbl[w->routine_0]( w ) ;
}

/* the V of each character's picture on the select's bars, by character */
static Float sel_chr_uv_tbl[] = {
	0.5f, 0.46875f, 0.4375f, 0.40625f, 0.96875f, 0.9375f, 1.0f, 0.90625f, 0.84375f, 0.21875f,
	0.25f, 0.8125f, 0.78125f, 0.125f, 0.09375f, 0.5f, 0.28125f, 0.3125f, 0.375f, 0.53125f,
	0.34375f, 0.65625f, 0.15625f, 0.59375f, 0.5625f, 0.1875f, 0.75f, 0.6875f, 0.71875f, 0.625f,
	0.0625f, 0.3125f, 0.875f,
#ifndef CVS1
	1.0f, 0.96875f,
#endif
	0.0f, -0.125f, -0.25f, -0.375f,
} ;

/****************************************************************/
/*			The side's cursor mark								*/
/****************************************************************/
static void sel_mark_init( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	w->rot[0] = 0 ;
	w->rot[1] = 0 ;
	w->rot[2] = 0 ;
	w->col.r = 0.0f ;
	w->col.g = 0.0f ;
	w->col.b = 0.0f ;
	w->pos.x = 0.0f ;
	w->pos.y = 0.0f ;
	w->pos.z = 0.0f ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
}

/*==============================================================*/
static void sel_mark_main( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	switch( w->routine_1 ){
	case 0 :
		if( Sys->sel_step[lw->side] >= 0x30 ){
			w->routine_1 ++ ;
			w->disp_flag = 1 ;
			SEL_COL( w, Sys->sel_cur[lw->side] )
			lw->cur = Sys->sel_cur[lw->side] ;
		}
		break ;
	case 1 :
		if( lw->pl_r_no != player_work[lw->side].routine_0 ){
			w->routine_1 = 0xff ;
			break ;
		}
		if( lw->cur != Sys->sel_cur[lw->side] ){
			SEL_COL( w, Sys->sel_cur[lw->side] )
			lw->cur = Sys->sel_cur[lw->side] ;
			w->disp_flag = 1 ;
		}
		w->routine_1 = 3 ;
		w->timer1 = 20 ;
		work_uv_copy( w, lw->side + 86 ) ;
		obj_uv_scroll( w->obj, 0.0f, -( Float )Sys->sel_cur[lw->side] * 0.125f ) ;
		break ;
	case 2 :
		break ;
	case 3 :
		if( lw->pl_r_no != player_work[lw->side].routine_0 ){
			w->routine_1 = 0xff ;
			break ;
		}
		if( lw->cur != Sys->sel_cur[lw->side] ){
			w->routine_1 = 1 ;
			break ;
		}
		w->timer1 -- ;
		if( w->timer1 == 0 ){
			w->routine_1 ++ ;
			w->timer1 = 10 ;
		}
		break ;
	case 4 :
		if( lw->pl_r_no != player_work[lw->side].routine_0 ){
			w->routine_1 = 0xff ;
			break ;
		}
		if( lw->cur != Sys->sel_cur[lw->side] ){
			w->routine_1 = 1 ;
			break ;
		}
		w->timer1 -- ;
		obj_uv_scroll( w->obj, 0.05f, 0.0f ) ;
		if( w->timer1 == 0 ){
			w->routine_1 ++ ;
			w->timer1 = 60 ;
		}
		break ;
	case 5 :
		if( lw->pl_r_no != player_work[lw->side].routine_0 ){
			w->routine_1 = 0xff ;
			break ;
		}
		if( lw->cur != Sys->sel_cur[lw->side] ){
			w->routine_1 = 1 ;
			break ;
		}
		if( w->timer1 == 60 ) obj_uv_scroll( w->obj, 0.0f, 0.5f ) ;
		w->timer1 -- ;
		if( w->timer1 == 0 ){
			w->routine_1 ++ ;
			w->timer1 = 10 ;
			w->disp_flag = 0 ;
			w->routine_2 = 6 ;
		}
		break ;
	case 6 :
		if( lw->pl_r_no != player_work[lw->side].routine_0 ){
			w->routine_1 = 0xff ;
			break ;
		}
		if( lw->cur != Sys->sel_cur[lw->side] ){
			w->routine_1 = 1 ;
			break ;
		}
		w->timer1 -- ;
		if( w->timer1 == 0 ){
			w->routine_1 ++ ;
			w->disp_flag = 1 ;
			w->timer1 = 10 ;
		}
		break ;
	case 7 :
		if( lw->pl_r_no != player_work[lw->side].routine_0 ){
			w->routine_1 = 0xff ;
			break ;
		}
		if( lw->cur != Sys->sel_cur[lw->side] ){
			w->routine_1 = 1 ;
			break ;
		}
		w->timer1 -- ;
		if( w->timer1 == 0 ){
			w->routine_2 -- ;
			if( w->routine_2 == 0 ){
				w->timer1 = 30 ;
				w->routine_1 ++ ;
			}
			else {
				w->disp_flag = 0 ;
				w->timer1 = 10 ;
				w->routine_1 -- ;
			}
		}
		break ;
	case 8 :
		if( lw->pl_r_no != player_work[lw->side].routine_0 ){
			w->routine_1 = 0xff ;
			break ;
		}
		if( lw->cur != Sys->sel_cur[lw->side] ){
			w->routine_1 = 1 ;
			break ;
		}
		w->timer1 -- ;
		obj_uv_scroll( w->obj, -1.0f / 60.0f, 0.0f ) ;
		if( w->timer1 == 0 ){
			w->routine_1 ++ ;
			w->timer1 = 30 ;
		}
		break ;
	case 9 :
		if( lw->pl_r_no != player_work[lw->side].routine_0 ){
			w->routine_1 = 0xff ;
			break ;
		}
		if( lw->cur != Sys->sel_cur[lw->side] ){
			w->routine_1 = 1 ;
			break ;
		}
		w->timer1 -- ;
		if( w->timer1 == 0 ){
			w->routine_1 ++ ;
			w->timer1 = 10 ;
			w->disp_flag = 0 ;
			w->routine_2 = 6 ;
		}
		break ;
	case 10 :
		if( lw->pl_r_no != player_work[lw->side].routine_0 ){
			w->routine_1 = 0xff ;
			break ;
		}
		if( lw->cur != Sys->sel_cur[lw->side] ){
			w->routine_1 = 1 ;
			break ;
		}
		w->timer1 -- ;
		if( w->timer1 == 0 ){
			w->routine_1 ++ ;
			w->disp_flag = 1 ;
			w->timer1 = 10 ;
		}
		break ;
	case 11 :
		if( lw->pl_r_no != player_work[lw->side].routine_0 ){
			w->routine_1 = 0xff ;
			break ;
		}
		if( lw->cur != Sys->sel_cur[lw->side] ){
			w->routine_1 = 1 ;
			break ;
		}
		w->timer1 -- ;
		if( w->timer1 == 0 ){
			w->routine_2 -- ;
			if( w->routine_2 == 0 ){
				obj_uv_scroll( w->obj, 0.0f, 0.5f ) ;
				w->timer1 = 30 ;
				w->routine_1 ++ ;
			}
			else {
				w->disp_flag = 0 ;
				w->timer1 = 10 ;
				w->routine_1 -- ;
			}
		}
		break ;
	case 12 :
		if( lw->pl_r_no != player_work[lw->side].routine_0 ){
			w->routine_1 = 0xff ;
			break ;
		}
		if( lw->cur != Sys->sel_cur[lw->side] ){
			w->routine_1 = 1 ;
			break ;
		}
		w->timer1 -- ;
		if( w->timer1 == 0 ){
			w->routine_1 = 1 ;
		}
		break ;
	default :
		Push_work( w ) ;
		break ;
	}
}

/*==============================================================*/
static void sel_mark_jmp( PLAYER_WORK *w )
{
	static void ( *sel_mark_jmp_tbl[] )( PLAYER_WORK *w ) = {
		sel_mark_init, sel_mark_main,
	} ;

	sel_mark_jmp_tbl[w->routine_0]( w ) ;
}

/*==============================================================*/
static void sel_mark_set( Uint8 side )
{
	PLAYER_WORK *w ;
	SEL_SIDE_LW *lw ;

	if( ( w = Pull_work( NULL, 4, 0 ) ) ){
		lw = SEL_LW( w ) ;
		w->disp_flag = 0 ;
		lw->side = side ;
		lw->pl_r_no = player_work[side].routine_0 ;
		lw->cur = Sys->sel_cur[lw->side] ;
		lw->ratio = Sys->sel_place[lw->side][Sys->sel_member[lw->side]] ;
		w->jmp_addr = sel_mark_jmp ;
		w->obj = scene_head->obj[side + 86] ;
		w->draw_type = 0xc01 ;
		w->trans_type = 0x309 ;
	}
}

/*==============================================================*/
/*			The side's bar										*/
/*==============================================================*/
static void sel_bar_init( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	w->rot[0] = 0 ;
	w->rot[1] = 0 ;
	w->rot[2] = 0 ;
	w->col.r = 0.0f ;
	w->col.g = 0.0f ;
	w->col.b = 0.0f ;
	w->pos.x = 0.0f ;
	w->pos.y = 0.0f ;
	w->pos.z = 0.0f ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
}

/*==============================================================*/
static void sel_bar_main( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	PRO( w->obj = scene_head->obj[( Sys->sel_pl_type[lw->side][Sys->sel_member[lw->side]] < 33 ? 84 : 101 ) + lw->side] ; )
	switch( w->routine_1 ){
	case 0 :
		if( Sys->sel_step[lw->side] >= 0x30 ){
			w->routine_1 ++ ;
			w->disp_flag = 1 ;
			SEL_COL( w, Sys->sel_cur[lw->side] )
			lw->cur = Sys->sel_cur[lw->side] ;
		}
		break ;
	case 1 :
		if( lw->pl_r_no != player_work[lw->side].routine_0 ){
			w->routine_1 = 0xff ;
			break ;
		}
		if( Sys->sel_pl_type[lw->side][Sys->sel_member[lw->side]] == -1 ) break ;
		if( lw->cur != Sys->sel_cur[lw->side] ){
			SEL_COL( w, Sys->sel_cur[lw->side] )
			lw->cur = Sys->sel_cur[lw->side] ;
		}
		w->timer1 = 2 ;
		w->spd.x = 0.125f ;
		w->routine_1 = 3 ;
		work_uv_copy( w, ( VER( Sys->sel_pl_type[lw->side][Sys->sel_member[lw->side]] < 33, Sys->country_flag == 0 ) ? 84 : 101 ) + lw->side ) ;
		obj_uv_scroll( w->obj, 0.0f, sel_chr_uv_tbl[Sys->sel_pl_type[lw->side][Sys->sel_member[lw->side]]] ) ;
		if( lw->ratio != Sys->sel_place[lw->side][lw->cur] ) lw->ratio = Sys->sel_place[lw->side][lw->cur] ;
		if( lw->chr != Sys->sel_pl_type[lw->side][Sys->sel_member[lw->side]] ) lw->chr = Sys->sel_pl_type[lw->side][Sys->sel_member[lw->side]] ;
		if( lw->place != Sys->sel_member[lw->side] ) lw->place = Sys->sel_member[lw->side] ;
		break ;
	case 2 :
		if( lw->pl_r_no != player_work[lw->side].routine_0 ){
			w->routine_1 = 0xff ;
			break ;
		}
		if( lw->cur != Sys->sel_cur[lw->side] || lw->ratio != Sys->sel_place[lw->side][lw->cur] ){
			w->disp_flag = 0 ;
			w->timer1 = 8 ;
			lw->cur = Sys->sel_cur[lw->side] ;
			lw->ratio = Sys->sel_place[lw->side][lw->cur] ;
		}
		w->timer1 -- ;
		if( w->timer1 == 0 ){
			w->routine_1 -- ;
			w->disp_flag = 1 ;
			SEL_COL( w, lw->cur )
			lw->cur = Sys->sel_cur[lw->side] ;
		}
		break ;
	case 3 :
		if( lw->pl_r_no != player_work[lw->side].routine_0 ){
			w->routine_1 = 0xff ;
			break ;
		}
		if( lw->cur != Sys->sel_cur[lw->side] ){
			w->routine_1 = 6 ;
			break ;
		}
		if( lw->ratio != Sys->sel_place[lw->side][lw->cur] ){
			w->routine_1 = 6 ;
			break ;
		}
		if( lw->place != Sys->sel_member[lw->side] ){
			w->routine_1 = 6 ;
			break ;
		}
		if( lw->chr != Sys->sel_pl_type[lw->side][Sys->sel_member[lw->side]] ){
			w->routine_1 = 1 ;
			break ;
		}
		w->timer1 -- ;
		obj_uv_scroll( w->obj, w->spd.x, 0.0f ) ;
		if( w->timer1 == 0 ){
			w->routine_1 ++ ;
			w->timer1 = 150 ;
		}
		break ;
	case 4 :
		if( lw->pl_r_no != player_work[lw->side].routine_0 ){
			w->routine_1 = 0xff ;
			break ;
		}
		if( lw->cur != Sys->sel_cur[lw->side] ){
			w->routine_1 = 6 ;
			break ;
		}
		if( lw->ratio != Sys->sel_place[lw->side][lw->cur] ){
			w->routine_1 = 6 ;
			break ;
		}
		if( lw->place != Sys->sel_member[lw->side] ){
			w->routine_1 = 6 ;
			break ;
		}
		if( lw->chr != Sys->sel_pl_type[lw->side][Sys->sel_member[lw->side]] ){
			w->routine_1 = 1 ;
			break ;
		}
		if( Sys->country_flag == 0 && Sys->sel_pl_type[lw->side][Sys->sel_member[lw->side]] != 15 && Sys->sel_pl_type[lw->side][Sys->sel_member[lw->side]] != 31 ) w->timer1 -- ;
		if( w->timer1 == 0 ){
			w->routine_1 ++ ;
			w->timer1 = 300 ;
		}
		break ;
	case 5 :
		if( lw->pl_r_no != player_work[lw->side].routine_0 ){
			w->routine_1 = 0xff ;
			break ;
		}
		if( lw->cur != Sys->sel_cur[lw->side] ){
			w->routine_1 = 6 ;
			break ;
		}
		if( lw->ratio != Sys->sel_place[lw->side][lw->cur] ){
			w->routine_1 = 6 ;
			break ;
		}
		if( lw->place != Sys->sel_member[lw->side] ){
			w->routine_1 = 6 ;
			break ;
		}
		if( lw->chr != Sys->sel_pl_type[lw->side][Sys->sel_member[lw->side]] ){
			w->routine_1 = 1 ;
			break ;
		}
		w->timer1 -- ;
		obj_uv_scroll( w->obj, 0.0025f, 0.0f ) ;
		if( w->timer1 == 0 ) w->routine_1 = 1 ;
		break ;
	case 6 :
		w->routine_1 = 1 ;
		break ;
	default :
		Push_work( w ) ;
		break ;
	}
}

/*==============================================================*/
static void sel_bar_jmp( PLAYER_WORK *w )
{
	static void ( *sel_bar_jmp_tbl[] )( PLAYER_WORK *w ) = {
		sel_bar_init, sel_bar_main,
	} ;

	sel_bar_jmp_tbl[w->routine_0]( w ) ;
}

/*==============================================================*/
static void sel_bar_set( Uint8 side )
{
	PLAYER_WORK *w ;
	SEL_SIDE_LW *lw ;

	if( ( w = Pull_work( NULL, 4, 0 ) ) ){
		lw = SEL_LW( w ) ;
		w->disp_flag = 0 ;
		lw->side = side ;
		lw->pl_r_no = player_work[side].routine_0 ;
		lw->cur = Sys->sel_cur[lw->side] ;
		lw->ratio = Sys->sel_place[lw->side][Sys->sel_member[lw->side]] ;
		lw->place = Sys->sel_member[lw->side] ;
		w->jmp_addr = sel_bar_jmp ;
		w->obj = scene_head->obj[( VER( Sys->sel_pl_type[side][Sys->sel_member[side]] < 33, Sys->country_flag == 0 ) ? 84 : 101 ) + side] ;
		w->draw_type = 0xc01 ;
		w->trans_type = 0x309 ;
		lw->chr = Sys->sel_pl_type[lw->side][Sys->sel_member[lw->side]] ;
	}
}

/*==============================================================*/
/*			The side's ratio's frame							*/
/*==============================================================*/
static void sel_ratio_init( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	w->disp_flag = 0 ;
	w->rot[0] = 0 ;
	w->rot[1] = 0 ;
	w->rot[2] = lw->side == 0 ? 0 : 0x8000 ;
	if( lw->side ) w->draw_type |= 8 ;
	w->col.r = 0.0f ;
	w->col.g = 0.0f ;
	w->col.b = 0.0f ;
	w->pos.x = 0.0f ;
	w->pos.y = 0.0f ;
	w->pos.z = 0.0f ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
}

/*==============================================================*/
static void sel_ratio_main( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	switch( w->routine_1 ){
	case 0 :
		if( Sys->sel_step[lw->side] >= 0x30 ){
			w->routine_1 ++ ;
			w->disp_flag = 1 ;
			SEL_COL( w, Sys->sel_cur[lw->side] )
			lw->cur = Sys->sel_cur[lw->side] ;
		}
		break ;
	case 1 :
		if( lw->pl_r_no != player_work[lw->side].routine_0 ){
			w->routine_1 = 0xff ;
			break ;
		}
		if( lw->ratio != Sys->sel_place[lw->side][Sys->sel_cur[lw->side]] ){
			w->routine_1 ++ ;
			w->timer1 = 8 ;
			w->disp_flag = 0 ;
			w->col.r = 0.0f ;
			w->col.g = 0.0f ;
			w->col.b = 0.0f ;
			lw->ratio = Sys->sel_place[lw->side][Sys->sel_cur[lw->side]] ;
		}
		if( lw->cur != Sys->sel_cur[lw->side] ){
			SEL_COL( w, Sys->sel_cur[lw->side] )
			lw->cur = Sys->sel_cur[lw->side] ;
		}
		break ;
	case 2 :
		if( lw->pl_r_no != player_work[lw->side].routine_0 ){
			w->routine_1 = 0xff ;
			break ;
		}
		w->timer1 -- ;
		if( lw->ratio != Sys->sel_place[lw->side][Sys->sel_cur[lw->side]] ){
			w->timer1 = 8 ;
			lw->ratio = Sys->sel_place[lw->side][Sys->sel_cur[lw->side]] ;
		}
		if( w->timer1 == 0 ){
			w->routine_1 -- ;
			w->disp_flag = 1 ;
			SEL_COL( w, Sys->sel_cur[lw->side] )
			lw->cur = Sys->sel_cur[lw->side] ;
		}
		break ;
	default :
		Push_work( w ) ;
		break ;
	}
}

/*==============================================================*/
static void sel_ratio_jmp( PLAYER_WORK *w )
{
	static void ( *sel_ratio_jmp_tbl[] )( PLAYER_WORK *w ) = {
		sel_ratio_init, sel_ratio_main,
	} ;

	sel_ratio_jmp_tbl[w->routine_0]( w ) ;
}

/*==============================================================*/
static void sel_ratio_set( Uint8 side )
{
	PLAYER_WORK *w ;
	SEL_SIDE_LW *lw ;

	if( ( w = Pull_work( NULL, 4, 0 ) ) ){
		lw = SEL_LW( w ) ;
		w->disp_flag = 0 ;
		lw->side = side ;
		lw->pl_r_no = player_work[side].routine_0 ;
		lw->cur = Sys->sel_cur[lw->side] ;
		lw->ratio = Sys->sel_place[lw->side][Sys->sel_member[lw->side]] ;
		w->jmp_addr = sel_ratio_jmp ;
		w->obj = scene_head->obj[72] ;
		w->draw_type = 0xc01 ;
		w->trans_type = 2 ;
	}
}

/*==============================================================*/
/*			The side's marks, set together						*/
/*==============================================================*/
static void sel_side_init( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	w->disp_flag = 1 ;
	w->rot[0] = 0 ;
	w->rot[1] = 0 ;
	w->rot[2] = 0 ;
	w->pos.x = 0.0f ;
	w->pos.y = 0.0f ;
	w->pos.z = 0.0f ;
	sel_mark_set( lw->side ) ;
	sel_bar_set( lw->side ) ;
	sel_ratio_set( lw->side ) ;
	sel_cursor_set( lw->side ) ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
}

/*==============================================================*/
static void sel_side_main( PLAYER_WORK *w )
{
	SEL_SIDE_LW *lw = SEL_LW( w ) ;

	switch( w->routine_1 ){
	case 0 :
		if( lw->pl_r_no == player_work[lw->side].routine_0 ) break ;
		w->routine_1 = 2 ;
		break ;
	case 1 :
		if( lw->pl_r_no != player_work[lw->side].routine_0 ){
			w->routine_1 = 2 ;
			w->pos.x = lw->side ? 2.0f : -2.0f ;
			break ;
		}
		w->timer1 -- ;
		if( lw->cur != Sys->sel_cur[lw->side] ){
			w->timer1 = 8 ;
			lw->cur = Sys->sel_cur[lw->side] ;
		}
		if( w->timer1 == 0 ){
			w->routine_1 -- ;
			w->pos.x = 0.0f ;
		}
		break ;
	case 2 :
		w->disp_flag = 0 ;
		w->routine_1 ++ ;
		break ;
	default :
		Push_work( w ) ;
		break ;
	}
}

/*==============================================================*/
static void sel_side_jmp( PLAYER_WORK *w )
{
	static void ( *sel_side_jmp_tbl[] )( PLAYER_WORK *w ) = {
		sel_side_init, sel_side_main,
	} ;

	sel_side_jmp_tbl[w->routine_0]( w ) ;
}

/*==============================================================*/
void sel_side_set( Uint8 side )
{
	PLAYER_WORK *w ;
	SEL_SIDE_LW *lw ;

	if( ( w = Pull_work( NULL, 4, 0 ) ) ){
		lw = SEL_LW( w ) ;
		w->disp_flag = 0 ;
		lw->side = side ;
		lw->pl_r_no = player_work[side].routine_0 ;
		lw->cur = Sys->sel_cur[lw->side] ;
		w->jmp_addr = sel_side_jmp ;
		w->obj = scene_head->obj[side + 68] ;
		w->draw_type = 1 ;
		w->trans_type = 0x309 ;
	}
}
