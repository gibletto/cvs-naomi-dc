/* The computer's checks in a fight: its script's request, an attack in the air, the opponent's
   attack to guard against, the guard, and a jump off a wall. */
#include "work.h"
#include "pl_char.h"
#include "pl_nml.h"
#include "hit_work.h"
#include "cpu.h"
#include "emsub1.h"
#include "chrdef.h"
#include "libc.h"

static int em_guard_sub( PLAYER_WORK *w ) ;

/*==============================================================*/
/*	A request the script left, taken once its attack is out		*/
/*==============================================================*/
int cpu_req_ck( PLAYER_WORK *w )
{
	if( time_over_flag == 0 && here_busy_flag == 0 && game_demo_flag == 0 ){
		if( w->win_flag == 0 && w->em_comb_flag != 0 && w->hit_flag != 0 && w->code_ptr->atck_no != 0 ){
			w->em_comb_flag = 0 ;
			return 1 ;
		}
	}
	return 0 ;
}

/*==============================================================*/
/*	An attack in the air, once the opponent is in its reach		*/
/*==============================================================*/
int em_jatck_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *em ;
	VER( Sint16, Uint16 ) high ;
	VER( Sint16, Uint16 ) dy ;

	if( w->em_atck_kind && PIX( w->xyz.y ) + w->land_pos < 32 ) return 0 ;
	if( w->em_r_buff2 & 0x1800 ){
		switch( w->em_r_buff4 & 3 ){
		case 0 :
		case 1 :
			if( w->em_target_dist > w->em_r_buff6 ) return 0 ;
			break ;
		case 2 :
			w->em_timer -- ;
			if( w->em_timer <= 0 ) w->em_timer = 0 ;
			else return 0 ;
			break ;
		case 3 :
			if( w->em_target_dist > w->em_r_buff6 >> 8 ) return 0 ;
			em = w->vs_player ;
			high = w->em_r_buff6 & 0xff ;
			dy = PIX( w->xyz.y ) - PIX( em->xyz.y ) ;
			dy += high ;
			high += high ;
			if( abs( high ) < abs( dy ) ) return 0 ;
			break ;
		default :
			return 0 ;
		}
		if( em_special_set( w ) == 0 ) goto fail ;
		return 1 ;
	}
	else {
		switch( w->em_r_buff4 & 3 ){
		case 0 :
		case 1 :
			if( w->em_target_dist > w->em_r_buff6 ) break ;
			pl_jatck_set( w ) ;
			return 1 ;
			break ;
		case 2 :
			if( w->em_timer != 0 ){
				w->em_timer -- ;
				break ;
			}
			else {
				pl_jatck_set( w ) ;
				return 1 ;
			}
			break ;
		case 3 :
			if( w->em_target_dist <= w->em_r_buff6 >> 8 ){
				em = w->vs_player ;
				high = w->em_r_buff6 & 0xff ;
				dy = PIX( w->xyz.y ) - PIX( em->xyz.y ) ;
				dy += high ;
				high += high ;
				if( abs( high ) >= abs( dy ) ){
					pl_jatck_set( w ) ;
					return 1 ;
				}
			}
			break ;
		default :
			return 0 ;
		}
	}
fail :
	return 0 ;
}

/*==============================================================*/
/*	The opponent attacking, or a shot of its coming				*/
/*==============================================================*/
int em_guard_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *em ;
	PLAYER_WORK *sw ;

	if( w->grd_disable ) return 0 ;
	sw = Work_chain_top[1] ;
	em = w->vs_player ;
	if( sw ){
		do {
			if( sw->master_add == em && sw->disp_flag && sw->be_flag == 1 && sw->no_hit_flag == 0
			 && em->master_id == sw->master_id && sw->code_ptr->atck_no ) return 1 ;
			sw = sw->work_next ;
		} while( sw ) ;
	}
	return em_guard_sub( w ) ;
}

/* the opponent's own attack: one whose box will reach it */
static int em_guard_sub( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	FRAME_DATA *fd ;
	HIT_DATA *hd ;
	Sint16 dx ;

	if( w->jump_flag && em->jump_flag == 0 ) return 0 ;
	if( em->pl_guard_req != 0 ) return 1 ;
	if( em->frame_act->yoke_no < 0 ) return 0 ;
	else if( em->pl_atck_flag == 0 ) return 0 ;
	for( fd = em->code_ptr ; fd->head.b.seq_type == 0 ; fd ++ ){
		if( fd->atck_no ){
			hd = &w->atck_tbl_ptr[fd->atck_no] ;
			dx = hd->box.atari_dx ;
			if( em->chr_dir ) dx = -dx ;
			dx += PIX( em->xyz.x ) ;
			dx -= PIX( w->xyz.x ) ;
			if( dx < 0 ) dx = -dx ;
			dx += 96 ;
			if( dx > 192 ){
				dx = PIX( em->xyz.x ) - PIX( w->xyz.x ) ;
				if( dx < 0 ) dx = -dx ;
				dx += 128 ;
				if( dx > 256 ) return 0 ;
			}
			else if( em->pl_rensya_flag ) return 0 ;
			return 1 ;
		}
	}
	return 0 ;
}

/*==============================================================*/
/*	A guard: crouching while the opponent is low				*/
/*==============================================================*/
void em_guard_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	Sint16 crouch ;

	crouch = 0 ;
	if( !em->jump_flag ){
		if( em->sit_grd_req ) crouch = 1 ;
		else if( em->pl_stand_flag ) crouch = 1 ;
	}
	if( crouch ){
		w->pl_stand_flag = 1 ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 6 ;
		w->routine_3 = 2 ;
		pl_char_set( w, 0, 24 ) ;
	} else {
		w->pl_stand_flag = 0 ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 6 ;
		w->routine_3 = 0 ;
		pl_char_set( w, 0, 21 ) ;
	}
}

/*==============================================================*/
/*	Off a wall, for the characters that jump off them			*/
/*==============================================================*/
int em_delta_ck( PLAYER_WORK *w )
{
	if( w->em_r_buff4 & 0x80 ) if( pl_delta_tbl[w->pl_type] == 1 )
	if( PIX( w->xyz.y ) > w->land_pos + 32 ) if( w->dir ) if( w->kabe_flag ){
		if( w->rate_x > 0 ){
			if( w->kabe_flag == 2 ) return 1 ;
		} else if( w->rate_x < 0 && w->kabe_flag == 1 ) return 1 ;
	}
	return 0 ;
}
