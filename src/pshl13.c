/* Ryo's shots: the Ko-Ou Ken (0 and 1) and it from the air (4 and 5), the ones that last while
   his move does (2 and 3, 6 and 7), and the Haoh Shoukou Ken (8 to 10), which grows as it goes. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "hit_work.h"
#include "se_req.h"

static void pshl13_00_move( PLAYER_WORK *ew ) ;
static void pshl13_00_int( PLAYER_WORK *ew ) ;
static void pshl13_00_mov( PLAYER_WORK *ew ) ;
static void pshl13_08_move( PLAYER_WORK *ew ) ;
static void pshl13_08_int( PLAYER_WORK *ew ) ;
static void pshl13_08_mov( PLAYER_WORK *ew ) ;
static void pshl13_08_die( PLAYER_WORK *ew ) ;
static void pshl13_02_move( PLAYER_WORK *ew ) ;
static void pshl13_02_mov( PLAYER_WORK *ew ) ;
static void pshl13_die( PLAYER_WORK *ew ) ;
static void pshl13_ers( PLAYER_WORK *ew ) ;

/* by type: its speed, x and y */
static CVS( const ) SPEED pshl13_spd_tbl[11][2] = {
	{ SPD( 3 ), 0 },
	{ SPD( 5 ), 0 },
	{ SPD( 3.75 ), 0 },
	{ SPD( 5.75 ), 0 },
	{ SPD( 3 ), SPD( -1.5 ) },
	{ SPD( 5 ), SPD( -2.5 ) },
	{ 0, 0 },
	{ 0, 0 },
	{ SPD( 4.5 ), 0 },
	{ SPD( 5.5 ), 0 },
	{ SPD( 6.5 ), 0 }
} ;

/* by type: its picture */
static const Sint32 pshl13_char_tbl[11] = { 0, 1, 7, 8, 0, 1, 2, 3, 4, 5, 6 } ;

/* by type: where it starts before his hand, x and y */
static const Sint16 pshl13_pos_tbl[11][2] = {
	{ TBL8( 96 ), TBL8( 64 ) },
	{ TBL8( 96 ), TBL8( 64 ) },
	{ TBL8( 92 ), TBL8( 66 ) },
	{ TBL8( 92 ), TBL8( 66 ) },
	{ TBL8( 56 ), TBL8( 42 ) },
	{ TBL8( 56 ), TBL8( 42 ) },
	{ TBL8( 68 ), TBL8( 48 ) },
	{ TBL8( 68 ), TBL8( 48 ) },
	{ TBL8( 96 ), TBL8( 60 ) },
	{ TBL8( 96 ), TBL8( 60 ) },
	{ TBL8( 96 ), TBL8( 60 ) }
} ;

/* by type: the effect where it hits (pshl_hit_ef_set), -1 none */
static const Sint8 pshl13_hit_ef_tbl[11] = { 0, 0, -1, -1, 2, 2, -1, -1, 0, 0, 0 } ;

/* the Haoh Shoukou Ken's size at its most, by his strength */
static const Float pshl13_scale_tbl[3] = { 1.0f, 1.2f, 1.4f } ;

/****************************************************************/
/*			A shot of Ryo's set, by type						*/
/****************************************************************/
PLAYER_WORK *pshl13_00_set( PLAYER_WORK *w, Uint8 type )
{
	static void ( *pshl13_set_tbl[] )( PLAYER_WORK *ew ) = {
		pshl13_00_move,
		pshl13_00_move,
		pshl13_02_move,
		pshl13_02_move,
		pshl13_00_move,
		pshl13_00_move,
		pshl13_02_move,
		pshl13_02_move,
		pshl13_08_move,
		pshl13_08_move,
		pshl13_08_move
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, LIST_HITCK, LIST_TOP ) ) ){
		ew->jmp_addr = pshl13_set_tbl[type] ;
		ew->type = type ;
		ew->master_add = w ;
		ew->master_id = w->master_id ;
		ew->pl_no = w->pl_no ;
		ew->atck_level = w->atck_level ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->trans_type = 4 ;
		ew->obj_prio = 3 ;
		w->pl_shl_cnt ++ ;
	}
	w->pl_shl_adrs = ew ;
	return ew ;
}

/*==============================================================*/
/*			The Ko-Ou Ken, each step							*/
/*==============================================================*/
static void pshl13_00_move( PLAYER_WORK *ew )
{
	static void ( *pshl13_00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl13_00_int,
		pshl13_00_mov,
		pshl13_die,
		pshl13_ers
	} ;

	pshl13_00_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its first step (and that of those that last while	*/
/*			his move does): its picture, speed and place by		*/
/*			type												*/
/*--------------------------------------------------------------*/
static void pshl13_00_int( PLAYER_WORK *ew )
{
	Sint32 adr, *tbl ;

	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = ew->master_add->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = ew->master_add->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = ew->master_add->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = ew->master_add->pl_data.cell_adrs ;
	ew->pl_data.col_data = ew->master_add->pl_data.col_data ;
	ew->damage_new = 0 ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, CVS( ( Sint8 ) )ew->type ) ;
	adr = ( Sint32 )ew->master_add->pl_data.bin_tbl ;
	tbl = ( Sint32 * )( ( ( PL_CHAR_HEAD * )adr )->shot_tbl + ew->master_add->pl_data.bin_tbl ) ;
	shell_char_set( ew, tbl, pshl13_char_tbl[ew->type] ) ;
	ew->rate_x = pshl13_spd_tbl[ew->type][0] ;
	ew->rate_y = pshl13_spd_tbl[ew->type][1] ;
	if( ew->master_add->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		PIX( ew->xyz.x ) = PIX( ew->master_add->xyz.x ) - FROM8( pshl13_pos_tbl[ew->type][0] ) ;
	}
	else PIX( ew->xyz.x ) = PIX( ew->master_add->xyz.x ) + FROM8( pshl13_pos_tbl[ew->type][0] ) ;
	PIX( ew->xyz.y ) = PIX( ew->master_add->xyz.y ) + FROM8( pshl13_pos_tbl[ew->type][1] ) ;
	PIX( ew->xyz.z ) = PIX( ew->master_add->xyz.z ) - 4 ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = ew->master_add->obj_color ;
	ew->chr_dir = ew->master_add->chr_dir ;
	ew->timer0 = 100 ;
	ew->disp_flag = 1 ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	pshl13_part_set( ew, ew->type ) ;
}

/*--------------------------------------------------------------*/
/*			Its flight, till it leaves the screen, its time is	*/
/*			up or it reaches the floor; a pause between its		*/
/*			hits												*/
/*--------------------------------------------------------------*/
static void pshl13_00_mov( PLAYER_WORK *ew )
{
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->timer = 2 ;
		}
		else {
			if( -- ew->timer == 0 ){
				ew->be_flag = 1 ;
				ew->routine_0 = 1 ;
				ew->routine_1 = 0 ;
				ew->routine_2 = 0 ;
				ew->routine_3 = 0 ;
				pshl_tbl_set( ew, ( Sint8 )ew->type ) ;
			}
			return ;
		}
	}
	else {
		FIX( ew->xyz.x ) += ew->rate_x ;
		FIX( ew->xyz.y ) += ew->rate_y ;
		if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
		else if( ew->timer0 -- <= 0 ){
			ew->routine_0 ++ ;
			ew->disp_flag = 0 ;
		}
		else if( PIX( ew->xyz.y ) < ew->master_add->land_pos ){
			ew->disp_flag = 0 ;
			ew->routine_0 ++ ;
		}
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			The Haoh Shoukou Ken, each step						*/
/*==============================================================*/
static void pshl13_08_move( PLAYER_WORK *ew )
{
	static void ( *pshl13_08_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl13_08_int,
		pshl13_08_mov,
		pshl13_08_die,
		pshl13_ers
	} ;

	pshl13_08_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its first step: its vitality by strength, small		*/
/*			at first											*/
/*--------------------------------------------------------------*/
static void pshl13_08_int( PLAYER_WORK *ew )
{
	Sint32 adr, *tbl ;

	ew->routine_0 ++ ;
	ew->pl_data.bin_tbl = ew->master_add->pl_data.bin_tbl ;
	ew->pl_data.bin_hit = ew->master_add->pl_data.bin_hit ;
	ew->pl_data.spr_adrs = ew->master_add->pl_data.spr_adrs ;
	ew->pl_data.cell_adrs = ew->master_add->pl_data.cell_adrs ;
	ew->pl_data.col_data = ew->master_add->pl_data.col_data ;
	ew->damage_new = ew->atck_level * 2 ;
	if( ew->damage_new == 0 ) ew->damage_new = 1 ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, CVS( ( Sint8 ) )ew->atck_level + 8 ) ;
	adr = ( Sint32 )ew->master_add->pl_data.bin_tbl ;
	tbl = ( Sint32 * )( ( ( PL_CHAR_HEAD * )adr )->shot_tbl + ew->master_add->pl_data.bin_tbl ) ;
	shell_char_set( ew, tbl, pshl13_char_tbl[ew->type] ) ;
	ew->rate_x = pshl13_spd_tbl[ew->type][0] ;
	ew->rate_y = pshl13_spd_tbl[ew->type][1] ;
	if( ew->master_add->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		PIX( ew->xyz.x ) = PIX( ew->master_add->xyz.x ) - FROM8( pshl13_pos_tbl[ew->type][0] ) ;
	}
	else PIX( ew->xyz.x ) = PIX( ew->master_add->xyz.x ) + FROM8( pshl13_pos_tbl[ew->type][0] ) ;
	PIX( ew->xyz.y ) = PIX( ew->master_add->xyz.y ) + FROM8( pshl13_pos_tbl[ew->type][1] ) ;
	PIX( ew->xyz.z ) = PIX( ew->master_add->xyz.z ) - 4 ;
	ew->tile.trnsl = 1.0f ;
	ew->tile.listType = -1 ;
	ew->tile.attr = 0x100a ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->color_flag = 1 ;
	ew->obj_color = ew->master_add->obj_color ;
	ew->chr_dir = ew->master_add->chr_dir ;
	ew->timer0 = 60 ;
	ew->disp_flag = 1 ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	pshl13_part_set( ew, ew->type ) ;
	ew->scale.x = 0.3f ;
	ew->scale.y = 0.3f ;
}

/*--------------------------------------------------------------*/
/*			Its flight, growing to its size by his strength,	*/
/*			till it leaves the screen or its time is up			*/
/*--------------------------------------------------------------*/
static void pshl13_08_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->scale.x += 0.1f ;
	ew->scale.y += 0.1f ;
	if( ew->scale.x >= pshl13_scale_tbl[w->atck_level] ){
		ew->scale.x = pshl13_scale_tbl[w->atck_level] ;
		ew->scale.y = pshl13_scale_tbl[w->atck_level] ;
	}
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->timer = 2 ;
		}
		else {
			if( -- ew->timer == 0 ){
				ew->be_flag = 1 ;
				ew->routine_0 = 1 ;
				ew->routine_1 = 0 ;
				ew->routine_2 = 0 ;
				ew->routine_3 = 0 ;
				pshl_tbl_set( ew, ( Sint8 )ew->atck_level + 8 ) ;
			}
			return ;
		}
	}
	else {
		FIX( ew->xyz.x ) += ew->rate_x ;
		if( !screen_lr_ck( ew ) ){
			ew->routine_0 ++ ;
			ew->disp_flag = 0 ;
			ew->hit_flag = 0 ;
			return ;
		}
		if( ew->timer0 -- <= 0 ){
			ew->routine_0 ++ ;
			ew->disp_flag = 0 ;
			return ;
		}
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit: no longer out, its burst; a sound when it	*/
/*			was beaten by another shot (hit_flag)				*/
/*--------------------------------------------------------------*/
static void pshl13_08_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	PRO( if( ew->hit_flag != 0 || ew->disp_flag != 0 ) pshl_hit_ef_set( ew, 0 ) ; )
	ew->disp_flag = 0 ;
	if( ew->hit_flag == 1 PRO( && ew->damage_new < 0 ) ){
		ew->hit_flag = 0 ;
		CpSnd_cm_vo_Req( em, 2 ) ;
	}
	if( ew->reflect_flag ){
		em->pl_shl_cnt -- ;
		if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = 0 ;
	}
	else {
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = 0 ;
	}
#ifdef CVS1
	if( ew->hit_flag != 0 ){
		if( pshl13_hit_ef_tbl[ew->type] != -1 ) pshl_hit_ef_set( ew, pshl13_hit_ef_tbl[ew->type] ) ;
	}
#endif
}

/*==============================================================*/
/*			One that lasts while his move does, each step		*/
/*==============================================================*/
static void pshl13_02_move( PLAYER_WORK *ew )
{
	static void ( *pshl13_02_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl13_00_int,
		pshl13_02_mov,
		pshl13_die,
		pshl13_ers
	} ;

	pshl13_02_jmp_tbl[ew->routine_0]( ew ) ;
	xyz_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			On with him, till his move's step is past, its		*/
/*			time is up or its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl13_02_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->routine_1 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		return ;
	}
	FIX( ew->xyz.x ) += ew->rate_x ;
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->timer = 2 ;
		}
		else {
			if( -- ew->timer == 0 ){
				ew->be_flag = 1 ;
				ew->routine_0 = 1 ;
				ew->routine_1 = 0 ;
				ew->routine_2 = 0 ;
				ew->routine_3 = 0 ;
				pshl_tbl_set( ew, ( Sint8 )ew->type ) ;
			}
			return ;
		}
	}
	else {
		if( ew->timer0 -- <= 0 ){
			ew->routine_0 ++ ;
			ew->disp_flag = 0 ;
			return ;
		}
		if( ew->cg_end_flag < 0 ){
			ew->routine_0 ++ ;
			ew->disp_flag = 0 ;
			return ;
		}
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			Its hit: no longer out, and its burst by type		*/
/*==============================================================*/
static void pshl13_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	if( ew->reflect_flag ){
		em->pl_shl_cnt -- ;
		if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = 0 ;
	}
	else {
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = 0 ;
	}
	if( ew->hit_flag != 0 || ew->disp_flag == 0 ){
		if( pshl13_hit_ef_tbl[ew->type] != -1 ) pshl_hit_ef_set( ew, pshl13_hit_ef_tbl[ew->type] ) ;
	}
}

/*--------------------------------------------------------------*/
static void pshl13_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
