/* The character select and the route (select.c, sel_obj.c, sel_side.c, route_tbl.c, call_obj.c). */
#ifndef SELECT_H
#define SELECT_H

#include "nl.h"
#include "types.h"
#include "pl_work.h"

/* select.c */
extern Uint8 rt_face_tbl[2][PL_MAX] ;	/* each groove's model of each character */
extern Uint8 *sel_list_tbl[2] ;	/* the grooves' lists: the character and its bit */
extern Sint8 sel_ratio_get( Sint8 chr ) ;	/* a character's ratio less 1 */
extern Sint8 sel_color_set( int side, int no ) ;	/* a member's colour */
extern void select_pl_init( void ) ;

/* sel_side.c */
extern int sel_chr_open_ck( int chr, int no, int side ) ;
extern int vms_char_open_ck( int pl_type, int side, int ex ) ;

/* route_tbl.c */
extern Sint8 boss_com_team_tbl[3][4] ;	/* the boss teams */
extern Sint8 com_team_tbl[][5][4] ;	/* the computer's teams, by the side's route and its match */
extern Sint8 com_groove_tbl[][6] ;	/* and its grooves */
extern Sint8 com_stage_tbl[][6] ;	/* and its stages */
extern Sint8 com_team_tbl2[][5][4] ;	/* the teams of the two-on-two game */

/* call_obj.c */
extern void call_round_set( void ) ;
extern void model_vtx_set( int *obj, Sint32 *vtx, VEC3 *pos, int cnt ) ;	/* a model's vertices put at pos */
extern void model_vtx_add( int *obj, Sint32 *vtx, VEC3 *from, VEC3 *to, int cnt, Float frames ) ;	/* and stepped from one to another */
extern void model_vtx_move( int *obj, Sint32 *vtx, VEC3 *from, VEC3 *to, int cnt, Float frames, Float now ) ;	/* and moved between two */
extern void model_vtx_move_s( int *obj, Sint32 *vtx, VEC3 *from, VEC3 *to, int cnt, Float frames, Float now ) ;	/* the same at a tenth of the size */

#endif
