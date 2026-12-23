/* The works: the pool every effect and object takes its work from, the lists that run them each
   frame, and the works drawn put in the draw lists. */
#include "libc.h"
#include "work.h"
#include "scr.h"
#include "fog.h"
#include "hit_work.h"
#include "sprite.h"

#define WORK_W( i )	( ( PLAYER_WORK * )&Global_work[i] )

static void Work_init( void ) ;
static void Pull_work_top( PLAYER_WORK *m_work, PLAYER_WORK *work, Uint8 chain_no ) ;
static void Pull_work_end( PLAYER_WORK *m_work, PLAYER_WORK *work, Uint8 chain_no ) ;
static void Pull_work_prev( PLAYER_WORK *m_work, PLAYER_WORK *work, Uint8 chain_no ) ;
static void Pull_work_next( PLAYER_WORK *m_work, PLAYER_WORK *work, Uint8 chain_no ) ;

/****************************************************************/
/*			The works and the scene's own work cleared			*/
/****************************************************************/
void work_init( void )
{
	Work_init() ;
	memset( &scr_work, 0, sizeof( scr_work ) ) ;
	memset( &fog_work, 0, sizeof( fog_work ) ) ;
	memset( &bright_work, 0, sizeof( bright_work ) ) ;
	memset( &stage_work, 0, sizeof( stage_work ) ) ;
	bright_work.rate[0] = 1.0f ;
	bright_work.rate[1] = 1.0f ;
	bright_work.rate[2] = 1.0f ;
	bright_work.rate[3] = 1.0f ;
}

/*==============================================================*/
static void Work_init( void )
{
	int i ;

	Work_free_top = WORK_W( 0 ) ;
	Work_free_end = WORK_W( WORK_MAX - 1 ) ;
	for( i = 0 ; i < WORK_MAX ; i ++ ){
		memset( WORK_W( i ), 0, WORK_SIZE ) ;
		if( i + 1 != WORK_MAX ) WORK_W( i )->work_prev = WORK_W( i + 1 ) ;
	}
	for( i = 0 ; i < LIST_MAX ; i ++ ){
		Work_chain_top[i] = 0 ;
		Work_chain_end[i] = 0 ;
		Work_chain_ctr[i] = 0 ;
	}
	Work_free_ctr = WORK_MAX ;
}

/****************************************************************/
/*			A list's works given back							*/
/****************************************************************/
void Work_chain_init( chain_no )
Uint8 chain_no ;
{
	PLAYER_WORK *work ;

	for( work = Work_chain_top[chain_no] ; work ; work = work->work_next ) Push_work( work ) ;
	Work_chain_top[chain_no] = 0 ;
	Work_chain_end[chain_no] = 0 ;
	Work_chain_ctr[chain_no] = 0 ;
}

/****************************************************************/
/*			A list's works run									*/
/****************************************************************/
void Work_move( Uint8 chain_no )
{
	PLAYER_WORK *work ;

	work = Work_chain_top[chain_no] ;
	if( !work ) return ;
	do {
		work->jmp_addr( work ) ;
		work = work->work_next ;
	} while( work ) ;
}

/****************************************************************/
/*			A free work, put in a list; 0 for none				*/
/****************************************************************/
PLAYER_WORK *Pull_work( m_work, chain_no, flag )
PLAYER_WORK *m_work ;
Uint8 chain_no ;
Uint8 flag ;
{
	static void ( *Pull_work_jmp[] )( PLAYER_WORK *m_work, PLAYER_WORK *work, Uint8 chain_no ) = {
		Pull_work_top, Pull_work_end, Pull_work_next, Pull_work_prev
	} ;
	PLAYER_WORK *work ;

	if( !Work_free_ctr ) return 0 ;
	work = Work_free_top ;
	Work_free_top = work->work_prev ;
	if( !--Work_free_ctr ) Work_free_end = 0 ;
	Work_chain_ctr[chain_no] ++ ;
	memset( work, 0, WORK_SIZE ) ;
	work->chain_no = chain_no ;
	Pull_work_jmp[flag]( m_work, work, chain_no ) ;
	return work ;
}

/*==============================================================*/
static void Pull_work_top( PLAYER_WORK *m_work, PLAYER_WORK *work, Uint8 chain_no )
{
	if( !Work_chain_top[chain_no] && !Work_chain_end[chain_no] ){
		Work_chain_top[chain_no] = Work_chain_end[chain_no] = work ;
	} else {
		work->work_prev = 0 ;
		work->work_next = Work_chain_top[chain_no] ;
		Work_chain_top[chain_no]->work_prev = work ;
		Work_chain_top[chain_no] = work ;
	}
}

/*==============================================================*/
static void Pull_work_end( PLAYER_WORK *m_work, PLAYER_WORK *work, Uint8 chain_no )
{
	if( !Work_chain_top[chain_no] && !Work_chain_end[chain_no] ){
		Work_chain_top[chain_no] = Work_chain_end[chain_no] = work ;
	} else {
		work->work_next = 0 ;
		work->work_prev = Work_chain_end[chain_no] ;
		Work_chain_end[chain_no]->work_next = work ;
		Work_chain_end[chain_no] = work ;
	}
}

/*==============================================================*/
static void Pull_work_prev( PLAYER_WORK *m_work, PLAYER_WORK *work, Uint8 chain_no )
{
	if( !m_work->work_prev ){
		work->work_prev = 0 ;
		work->work_next = m_work ;
		m_work->work_prev = work ;
		Work_chain_top[chain_no] = work ;
	} else {
		work->work_prev = m_work->work_prev ;
		work->work_next = m_work ;
		m_work->work_prev->work_next = work ;
		m_work->work_prev = work ;
	}
}

/*==============================================================*/
static void Pull_work_next( PLAYER_WORK *m_work, PLAYER_WORK *work, Uint8 chain_no )
{
	if( !m_work->work_next ){
		work->work_next = 0 ;
		work->work_prev = m_work ;
		m_work->work_next = work ;
		Work_chain_end[chain_no] = work ;
	} else {
		work->work_prev = m_work ;
		work->work_next = m_work->work_next ;
		m_work->work_next->work_prev = work ;
		m_work->work_next = work ;
	}
}

/****************************************************************/
/*			A list's works shown put in their draw lists		*/
/****************************************************************/
void Work_trans( Uint8 chain_no )
{
	PLAYER_WORK *w ;

	w = Work_chain_top[chain_no] ;
	if( !w ) return ;
	do {
		if( !( w->trans_type & 15 ) || ( w->trans_type & 15 ) == 4 ){
			if( w->disp_flag ) push_stack( w ) ;
		}
		w = w->work_next ;
	} while( w ) ;
}

/****************************************************************/
/*			The fighters shown put in their draw lists			*/
/****************************************************************/
void Player_trans( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		w = &player_work[i] ;
		if( w->disp_flag ) push_stack( w ) ;
	}
}

/****************************************************************/
/*			A work given back to the pool						*/
/****************************************************************/
void Push_work( PLAYER_WORK *work )
{
	PLAYER_WORK *work1 ;

	if( 0 ) work->disp_flag = 0 ;	/* makes no code: it turns the compiler's choice of registers */
	if( !work->work_prev ){
		work1 = work->work_next ;
		Work_chain_top[work->chain_no] = work1 ;
		if( !work1 ) Work_chain_end[work->chain_no] = 0 ;
		else work1->work_prev = 0 ;
	} else if( !work->work_next ){
		work1 = work->work_prev ;
		Work_chain_end[work->chain_no] = work1 ;
		work1->work_next = 0 ;
	} else {
		work->work_prev->work_next = work->work_next ;
		work->work_next->work_prev = work->work_prev ;
	}
	Work_chain_ctr[work->chain_no] -- ;
	work->work_prev = Work_free_top ;
	Work_free_top = work ;
	if( !Work_free_end ) Work_free_end = work ;
	Work_free_ctr ++ ;
}
