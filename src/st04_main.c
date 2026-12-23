/* Stage 4's own routine, run each frame by bg.c: it picks the fighter the stage's show plays to,
   each round, and holds the show while a super stops the fight. */
#include "work.h"
#include "o_sub1.h"
#include "vms.h"
#include "scr.h"

const Sint16 st04_side_bit[2] = { 0x01, 0x10 } ;	/* each side's bit */

static void st04_init( void ) ;
static void st04_round_init( void ) ;
static void st04_move( void ) ;
static void st04_type0( void ) ;
static void st04_type1( void ) ;
static void st04_type2( void ) ;
static int st04_round_ck( void ) ;
static void st04_chr_bit_set( void ) ;
static void st04_cpu_bit_set( void ) ;
static void st04_type_set( void ) ;
static void st04_mode_set( void ) ;
static void st04_sa_end( void ) ;
static void st04_sa_ck( void ) ;
static int st04_sa_start_ck( void ) ;
static int st04_sa_wait( void ) ;
static void st04_sa_set( void ) ;
static int st04_open_ck( void ) ;

void st04_main( void )
{
	static void ( *tbl[] )( void ) = {
		st04_init,
		st04_round_init,
		st04_move
	} ;
	ST04_WORK *sw = &stage_work.ex.st04 ;

	st04_round_ck() ;
	tbl[sw->r_no]() ;
}

/* the first frame */
static void st04_init( void )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;

	sw->type = 2 ;
	sw->pl = &player_work[0] ;
	sw->r_no ++ ;
}

/* each round's first frame: the show and its fighter picked */
static void st04_round_init( void )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;

	sw->r_no ++ ;
	sw->round = Sys->round ;
	sw->type = 0 ;
	sw->sa_bit = 0 ;
	sw->chr_bit = 0 ;
	sw->timer = 0 ;
	st04_chr_bit_set() ;
	st04_cpu_bit_set() ;
	st04_type_set() ;
	st04_mode_set() ;
}

/* each frame after, by the show */
static void st04_move( void )
{
	static void ( *tbl[] )( void ) = {
		st04_type0,
		st04_type1,
		st04_type2
	} ;
	ST04_WORK *sw = &stage_work.ex.st04 ;

	tbl[sw->type]() ;
}

static void st04_type0( void )
{
}

/* its wait counted down, and held for a super */
static void st04_type1( void )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;

	if( sw->mode == 1 && -- sw->timer == 0 ) sw->mode = 2 ;
	st04_sa_ck() ;
}

static void st04_type2( void )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;

	if( sw->mode == 1 && -- sw->timer == 0 ) sw->mode = 2 ;
	st04_sa_ck() ;
}

/* back to the round's first frame when the round changes: 1 then */
static int st04_round_ck( void )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;

	if( Sys->round != sw->round ){
		sw->r_no = 1 ;
		return 1 ;
	}
	return 0 ;
}

/* the sides playing Bison */
static void st04_chr_bit_set( void )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;
	PLAYER_WORK *pl ;
	int i ;

	sw->chr_bit = 0 ;
	for( i = 0 ; i < 2 ; i ++ ){
		pl = &player_work[i] ;
		if( pl->pl_type == PL_BISON ) sw->chr_bit |= st04_side_bit[pl->pl_id] ;
	}
}

/* the sides the computer plays */
static void st04_cpu_bit_set( void )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;
	PLAYER_WORK *pl ;
	int i ;

	sw->cpu_bit = 0 ;
	for( i = 0 ; i < 2 ; i ++ ){
		pl = &player_work[i] ;
		if( pl->pl_enemy_flag == 1 ) sw->cpu_bit |= st04_side_bit[pl->pl_id] ;
	}
}

/* the show and its fighter: none when the computer plays Bison on stage 5 of a game alone,
   or on both sides with all four open; to the one against Bison when one side plays it;
   else to the round's winner, the side against the computer, or either */
static void st04_type_set( void )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;

	sw->pl = &player_work[0] ;
	if( sw->chr_bit != 0 ){
		if( sw->cpu_bit != 0 ){
			if( sw->cpu_bit & sw->chr_bit ){
				if( Sys->vs_flag == 0 && Sys->stage == 5 ) sw->type = 0 ;
				else if( sw->chr_bit == 17 ){
					if( st04_open_ck() ) sw->type = 0 ;
					else {
						sw->type = 2 ;
						if( sw->round ){
							if( Sys->win_player != -1 ) sw->pl = &player_work[Sys->win_player] ;
							else sw->pl = &player_work[( int )Rnd() % 2] ;
						} else sw->pl = &player_work[( int )Rnd() % 2] ;
					}
				} else {
					sw->type = 1 ;
					if( sw->chr_bit == 1 ) sw->pl = &player_work[1] ;
					else sw->pl = &player_work[0] ;
				}
			} else {
				sw->type = 1 ;
				if( sw->chr_bit == 1 ) sw->pl = &player_work[1] ;
				else sw->pl = &player_work[0] ;
			}
		} else if( sw->chr_bit == 17 ){
			sw->type = 2 ;
			if( sw->round ){
				if( Sys->win_player != -1 ) sw->pl = &player_work[Sys->win_player] ;
				else sw->pl = &player_work[( int )Rnd() % 2] ;
			} else sw->pl = &player_work[( int )Rnd() % 2] ;
		} else {
			sw->type = 1 ;
			if( sw->chr_bit == 1 ) sw->pl = &player_work[1] ;
			else sw->pl = &player_work[0] ;
		}
	} else {
		sw->type = 2 ;
		if( sw->round == 0 ){
			if( sw->cpu_bit == 0 ) sw->pl = &player_work[( int )Rnd() % 2] ;
			else if( sw->cpu_bit == 1 ) sw->pl = &player_work[1] ;
			else sw->pl = &player_work[0] ;
		} else if( Sys->win_player != -1 ) sw->pl = &player_work[Sys->win_player] ;
		else sw->pl = &player_work[( int )Rnd() % 2] ;
	}
}

/* no show, or a wait of 1200 steps before it */
static void st04_mode_set( void )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;

	if( sw->type == 0 ) sw->mode = 16 ;
	else {
		sw->mode = 1 ;
		sw->timer = 1200 ;
	}
}

/* a super over: the wait again, to Bison's opponent if it was the one */
static void st04_sa_end( void )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;
	PLAYER_WORK *em = sw->pl->vs_player ;

	if( sw->type == 1 ){
		if( sw->pl->pl_type == PL_BISON ){
			sw->pl = em ;
			sw->timer = 1200 ;
			sw->mode = 1 ;
		}
		else {
			sw->timer = 1200 ;
			sw->mode = 1 ;
		}
	}
	else {
		sw->timer = 1200 ;
		sw->mode = 1 ;
	}
}

/* held as a super starts, and let go when it is over */
static void st04_sa_ck( void )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;

	if( st04_sa_start_ck() == 1 ){
		st04_sa_set() ;
		return ;
	}
	if( sw->sa_bit && st04_sa_wait() == 1 ) st04_sa_end() ;
}

/* a fighter starting a super: its side and it kept, 1 */
static int st04_sa_start_ck( void )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;
	PLAYER_WORK *pl ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		pl = &player_work[i] ;
		if( pl->pl_special_req ){
			sw->sa_bit = st04_side_bit[pl->pl_id] ;
			sw->pl = pl ;
			return 1 ;
		}
	}
	return 0 ;
}

/* 1 when the super's fighter is out of its super */
static int st04_sa_wait( void )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;
	PLAYER_WORK *pl = sw->pl ;

	if( pl->routine_0 != 1 || pl->routine_1 != 0 || pl->routine_2 != 8 ){
		sw->sa_bit = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* held for 60 steps */
static void st04_sa_set( void )
{
	ST04_WORK *sw = &stage_work.ex.st04 ;

	sw->timer = 60 ;
	sw->mode = 8 ;
}

/* 1 when the cards and the machine have the four characters of bits 0x100, 0x200, 0x400 and the
   next word's 1 open between them */
static int st04_open_ck( void )
{
	Uint32 bit[2] ;

	bit[0] = vms_side[0].open_player[2] | vms_side[1].open_player[2] | vms_work.side0.open_player[2] ;
	bit[1] = vms_side[0].open_player[3] | vms_side[1].open_player[3] | vms_work.side0.open_player[3] ;
	if( ( bit[0] & 0x400 ) && ( bit[0] & 0x100 ) && ( bit[0] & 0x200 ) && ( bit[1] & 1 ) ) return 1 ;
	return 0 ;
}
