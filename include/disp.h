/* Drawing: the transforms and the strips (disp.c, sys_trans.c). */
#ifndef DISP_H
#define DISP_H

#include "types.h"

/* disp.c */
extern void list_disp( Uint8 list ) ;
extern void disp_stage_obj( void ) ;
extern void clip_disp( void ) ;
extern void scene_disp( void ) ;
extern void scene_disp_a( void ) ;
extern void fog_list_disp( void ) ;
extern void fix_disp( void ) ;
extern void wipe_move_disp( void ) ;

/* sys_trans.c */
extern void SysTransReset( void ) ;
extern void SysTransSet( void ( *func )( void ) ) ;

/* back_color.c */
extern void back_color_tbl_set( Sint32 no ) ;

#endif
