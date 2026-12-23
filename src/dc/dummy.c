/* Routines that do nothing, kept where the home game has no use for what they stood for, and the menus'
   works made. */
#include "hit_work.h"
#include "scene.h"
#include "work.h"
#include "net_menu.h"

void net_exit_dummy( void )
{
}

Sint32 net_call_dummy( int no, int flag, int kind )
{
	return 1 ;
}

Sint32 dummy_ok_0( void )
{
	return 1 ;
}

void dummy_fade_in( Uint32 col, int a, int time )
{
}

void dummy_fade_out( Uint32 col, int a, int time )
{
}

void dummy_0( void )
{
}

void dummy_1( void )
{
}

void dummy_2( void )
{
}

void net_init_dummy( void )
{
}

/* a menu's work made: its model no of the scene, run by func */
PLAYER_WORK *tk_eff_set( Sint16 no, void ( *func )( PLAYER_WORK *w ) )
{
	PLAYER_WORK *w ;

	if( !( w = Pull_work( NULL, 4, 0 ) ) ) return NULL ;
	w->disp_flag = 1 ;
	w->jmp_addr = func ;
	w->obj = scene_head->obj[no] ;
	w->draw_type = 1 ;
	w->trans_type = 9 ;
	return w ;
}

/* the model drawn */
void tk_eff_change( PLAYER_WORK *w, Sint16 no )
{
	w->obj = scene_head->obj[no] ;
}
