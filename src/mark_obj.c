/* The groove points' marks, made of models: five lamps for the side's rounds, lit brightest for its
   best, and an arrow for how the points last moved, with their frame. */
#include "work.h"
#include "hit_work.h"
#include "scene.h"

/* the arrow's local work */
typedef struct MARK_LOCAL {
	int	gp_point;	/* 00: the points it last showed */
} MARK_LOCAL ;

#define MARK_LW( w )	( ( MARK_LOCAL * )( w )->local_work )

static void mark_move( PLAYER_WORK *w ) ;
static void mark_init( PLAYER_WORK *w ) ;
static void mark_lamp_init( PLAYER_WORK *w ) ;
static void mark_arrow_init( PLAYER_WORK *w ) ;
static void mark_frame_init( PLAYER_WORK *w ) ;
static void mark_word_init( PLAYER_WORK *w ) ;
static void mark_main( PLAYER_WORK *w ) ;
static void mark_lamp( PLAYER_WORK *w ) ;
static void mark_arrow( PLAYER_WORK *w ) ;
static void mark_end( PLAYER_WORK *w ) ;
static void mark_free( PLAYER_WORK *w ) ;

/* each piece's model in the effects' scene */
const Sint32 mark_obj_tbl[8] = { 42, 41, 40, 39, 38, 45, 13, 43 } ;
/* each lamp's colour, dim and lit */
const Float mark_dim_col[5][3] = {
	{ 0.0f, 0.1f, 0.0f }, { 0.1f, 0.07f, 0.0f }, { 0.1f, 0.02f, 0.0f }, { 0.08f, 0.0f, 0.0f }, { 0.06f, 0.0f, 0.0f },
} ;
const Float mark_lit_col[5][3] = {
	{ 0.0f, 1.0f, 0.0f }, { 1.0f, 0.7f, 0.0f }, { 1.0f, 0.2f, 0.0f }, { 0.8f, 0.0f, 0.0f }, { 0.6f, 0.0f, 0.0f },
} ;
/* the arrow's model and colour, by the points' move: far up, up, still, down, far down */
const Sint32 mark_arrow_tbl[5] = { 47, 44, 45, 46, 48 } ;
const Float mark_arrow_col[5][3] = {
	{ 1.0f, 0.0f, 0.0f }, { 1.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 1.0f }, { 0.0f, 0.0f, 1.0f },
} ;

/*==============================================================*/
/*			The marks set: eight pieces, not with two players		*/
/*==============================================================*/
void mark_obj_set( void )
{
	PLAYER_WORK *w ;
	int i ;

#ifdef TARGET_DC
	if( Sys->entry_flag == 3 ) return ;
	if( Sys->cs_mode_flag == HOME_TRAINING ) return ;	/* none in the training */
#else
	if( Sys->entry_flag == 3 ) return ;
#endif
	for( i = 0 ; i < 8 ; i ++ ){
		if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
		w->jmp_addr = mark_move ;
		w->id = i ;
		w->trans_type = 2 ;
		w->obj = effect_head->obj[mark_obj_tbl[w->id]] ;
		w->draw_type = OBJ_POS ;
	}
}

/*==============================================================*/
/*			A piece's frame: started once the fight is on		*/
/*==============================================================*/
static void mark_move( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		if( Sys->round || ( Sys->r_no_5 == 2 && Sys->cnt_3 <= 3 ) ) mark_init( w ) ;
		break ;
	case 1 :
		mark_main( w ) ;
		break ;
	case 2 :
		mark_end( w ) ;
		break ;
	case 3 :
		mark_free( w ) ;
		break ;
	}
}

/*==============================================================*/
/*			Its start, by the piece								*/
/*==============================================================*/
static void mark_init( PLAYER_WORK *w )
{
	switch( w->id ){
	case 0 :
	case 1 :
	case 2 :
	case 3 :
	case 4 :
		mark_lamp_init( w ) ;
		break ;
	case 5 :
		mark_arrow_init( w ) ;
		break ;
	case 6 :
		mark_frame_init( w ) ;
		break ;
	case 7 :
		mark_word_init( w ) ;
		break ;
	}
}

/* a round's lamp, dim, for the player's side */
static void mark_lamp_init( PLAYER_WORK *w )
{
	PLAYER_WORK *pw ;

	w->pos.x = 0.0f ;
	w->pos.y = 3.99f ;
	w->pos.z = -12.4f ;
	w->scale.x = 5.1f ;
	w->scale.y = 5.1f ;
	w->scale.z = 5.1f ;
	if( Sys->entry_flag == 1 ){
		pw = &player_work[0] ;
	} else {
		pw = &player_work[1] ;
	}
	w->master_add = pw ;
	w->timer = pw->gp_mark_cnt[w->id] ;
	w->col.r = mark_dim_col[w->id][0] ;
	w->col.g = mark_dim_col[w->id][1] ;
	w->col.b = mark_dim_col[w->id][2] ;
	w->draw_type |= OBJ_FADE_COL | OBJ_SCALE ;
	w->disp_flag = 1 ;
	w->routine_0 ++ ;
}

/* the arrow, still, with the side's points */
static void mark_arrow_init( PLAYER_WORK *w )
{
	PLAYER_WORK *pw ;
	MARK_LOCAL *lw ;

	lw = MARK_LW( w ) ;
	w->pos.x = 0.0f ;
	w->pos.y = 3.99f ;
	w->pos.z = -12.4f ;
	w->scale.x = 5.1f ;
	w->scale.y = 5.1f ;
	w->scale.z = 5.1f ;
	if( Sys->entry_flag == 1 ){
		pw = &player_work[0] ;
	} else {
		pw = &player_work[1] ;
	}
	w->master_add = pw ;
	lw->gp_point = pw->gp_point ;
	w->type = 2 ;
	w->obj = effect_head->obj[mark_arrow_tbl[w->type]] ;
	w->col.r = mark_arrow_col[w->type][0] ;
	w->col.g = mark_arrow_col[w->type][1] ;
	w->col.b = mark_arrow_col[w->type][2] ;
	w->routine_1 = 1 ;
	w->draw_type |= OBJ_FADE_COL | OBJ_SCALE ;
	w->disp_flag = 1 ;
	w->routine_0 ++ ;
}

/* the frame */
static void mark_frame_init( PLAYER_WORK *w )
{
	w->pos.x = 0.0f ;
	w->pos.y = 3.99f ;
	w->pos.z = -12.4f ;
	w->scale.x = 5.1f ;
	w->scale.y = 5.1f ;
	w->scale.z = 5.1f ;
	w->obj = effect_head->obj[13] ;
	w->draw_type |= OBJ_SCALE ;
	w->disp_flag = 1 ;
	w->routine_0 ++ ;
}

/* the word, yellow */
static void mark_word_init( PLAYER_WORK *w )
{
	w->pos.x = 0.2f ;
	w->pos.y = 4.1f ;
	w->pos.z = -12.4f ;
	w->scale.x = 5.1f ;
	w->scale.y = 5.1f ;
	w->scale.z = 5.1f ;
	w->col.r = 1.0f ;
	w->col.g = 1.0f ;
	w->col.b = 0.0f ;
	w->obj = effect_head->obj[43] ;
	w->draw_type |= OBJ_FADE_COL | OBJ_SCALE ;
	w->disp_flag = 1 ;
	w->routine_0 ++ ;
}

/*==============================================================*/
/*			Its moves, by the piece								*/
/*==============================================================*/
static void mark_main( PLAYER_WORK *w )
{
	switch( w->id ){
	case 0 :
	case 1 :
	case 2 :
	case 3 :
	case 4 :
		mark_lamp( w ) ;
		break ;
	case 5 :
		mark_arrow( w ) ;
		break ;
	case 6 :
	case 7 :
		break ;
	}
}

/* a lamp: blinks as its round's value changes, then lit if it is the side's best */
static void mark_lamp( PLAYER_WORK *w )
{
	PLAYER_WORK *pw ;
	int i ;

	pw = w->master_add ;
	switch( w->routine_1 ){
	case 0 :
		if( w->timer != pw->gp_mark_cnt[w->id] ){
			w->timer = pw->gp_mark_cnt[w->id] ;
			w->routine_1 ++ ;
			w->timer0 = 0 ;
			w->timer1 = 0 ;
		} else {
			for( i = 0 ; i < 5 ; i ++ ){
				if( w->timer < pw->gp_mark_cnt[i] ){
					i = 0 ;
					break ;
				}
				if( w->timer == pw->gp_mark_cnt[i] && w->id > i ){
					i = 0 ;
					break ;
				}
			}
			if( i ){
				w->col.r = mark_lit_col[w->id][0] ;
				w->col.g = mark_lit_col[w->id][1] ;
				w->col.b = mark_lit_col[w->id][2] ;
			} else {
				w->col.r = mark_dim_col[w->id][0] ;
				w->col.g = mark_dim_col[w->id][1] ;
				w->col.b = mark_dim_col[w->id][2] ;
			}
		}
		break ;
	case 1 :
		if( !( ++ w->timer0 & 3 ) ){
			if( ++ w->timer1 > 16 ) w->routine_1 = 0 ;
			if( !( w->timer1 & 1 ) ){
				w->col.r = mark_lit_col[w->id][0] ;
				w->col.g = mark_lit_col[w->id][1] ;
				w->col.b = mark_lit_col[w->id][2] ;
			} else {
				w->col.r = mark_dim_col[w->id][0] ;
				w->col.g = mark_dim_col[w->id][1] ;
				w->col.b = mark_dim_col[w->id][2] ;
			}
		}
		break ;
	}
}

/* the arrow: turned by the points' move, blinking in, back to still after 64 frames */
static void mark_arrow( PLAYER_WORK *w )
{
	PLAYER_WORK *pw ;
	MARK_LOCAL *lw ;
	int d ;

	lw = MARK_LW( w ) ;
	pw = w->master_add ;
	if( lw->gp_point != pw->gp_point ){
		d = pw->gp_point - lw->gp_point ;
		lw->gp_point = pw->gp_point ;
		if( d < -50000 ){
			w->type = 4 ;
		} else if( d < 0 ){
			w->type = 3 ;
		} else if( d > 50000 ){
			w->type = 0 ;
		} else {
			w->type = 1 ;
		}
		w->routine_1 = 0 ;
		w->timer = 64 ;
		w->timer1 = w->timer0 = 0 ;
		w->obj = effect_head->obj[mark_arrow_tbl[w->type]] ;
		w->col.r = mark_arrow_col[w->type][0] ;
		w->col.g = mark_arrow_col[w->type][1] ;
		w->col.b = mark_arrow_col[w->type][2] ;
	} else if( w->type != 2 && -- w->timer <= 0 ){
		w->type = 2 ;
		w->timer = 64 ;
		w->obj = effect_head->obj[mark_arrow_tbl[w->type]] ;
		w->col.r = mark_arrow_col[w->type][0] ;
		w->col.g = mark_arrow_col[w->type][1] ;
		w->col.b = mark_arrow_col[w->type][2] ;
	}
	switch( w->routine_1 ){
	case 0 :
		if( !( ++ w->timer0 & 3 ) ){
			if( ++ w->timer1 > 16 ){
				w->routine_1 = 1 ;
				w->disp_flag = 1 ;
			} else {
				w->disp_flag = w->timer1 & 1 ;
			}
		}
		break ;
	case 1 :
		break ;
	}
}

/*==============================================================*/
/*			Its end												*/
/*==============================================================*/
static void mark_end( PLAYER_WORK *w )
{
	w->disp_flag = 0 ;
	w->routine_0 ++ ;
}

/*==============================================================*/
/*			Its work given back									*/
/*==============================================================*/
static void mark_free( PLAYER_WORK *w )
{
	Push_work( w ) ;
}
