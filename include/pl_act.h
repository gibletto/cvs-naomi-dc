/* The fighters' shared actions (pl_act.c, with a few of pl_main.c's and the common effects'): the moves' common steps, what the gauge allows, the moves started, the throws. */
#ifndef PL_ACT_H
#define PL_ACT_H

#include "pl_work.h"

extern void pl_to_normal( PLAYER_WORK *w ) ;	/* back to standing in the fight */
extern void pl_to_sit( PLAYER_WORK *w ) ;	/* back to crouching */
extern void pl_mv05( PLAYER_WORK *w ) ;	/* a normal attack (PL_MV_ATCK): for its first two steps a roll or the gauge's charge may still replace it */
extern void pl_atck_nml( PLAYER_WORK *w, int tblofst ) ;	/* a normal attack started */
extern void pl_atck_move( PLAYER_WORK *w ) ;	/* an attack's animation run: at its end back to standing or crouching, or on into a chained attack */
extern void pl_atck_sub( PLAYER_WORK *w ) ;	/* an attack's strength and kind from the button just pressed (atck_level, atck_kind); a heavy one adds to Capcom's gauge */
/* the speed and its change in x turned to the way it faces, written out in a character's own move */
#define RATE_X_DIR( w )	if( ( w )->chr_dir == 0 ){ ( w )->rate_x = -( w )->rate_x ; ( w )->rate_gx = -( w )->rate_gx ; }
/* a move's level as its shot is given it; the original's sources have a stray plus there, which keeps an extend */
#define ATCK_LEVEL( w )	CVS( + )( w )->atck_level

#ifdef CVS1	/* the original has these written out, and only pos to set */
#define rate_x_dir( w )		RATE_X_DIR( w )
#define land_pos_ck( w )	( ( w )->pos.y < ( w )->land_pos )
#define land_pos_ck2( w, offs )	( ( w )->pos.y + ( offs ) < ( w )->land_pos )
#define land_pos_set( w )	( w )->pos.y = ( w )->land_pos
#define LANDED( w )			land_pos_ck( w )
#define LANDED2( w, offs )	land_pos_ck2( w, offs )
#define LANDED_GT( w )		( ( w )->land_pos > ( w )->pos.y )
#define LANDED_GE( w )		( ( w )->land_pos >= ( w )->pos.y )
#define LANDED_LE( w )		( ( w )->pos.y <= ( w )->land_pos )
#define LANDED2_GT( w, offs )	( ( w )->land_pos > ( w )->pos.y + ( offs ) )
#define LANDED2_GE( w, offs )	( ( w )->land_pos >= ( w )->pos.y + ( offs ) )
#define LANDED2_LE( w, offs )	( ( w )->pos.y + ( offs ) <= ( w )->land_pos )
#ifdef CVS1
/* a fighter getting up, who may start a move out of it */
#define REVERSAL_OK( w )	( ( w )->routine_0 == PL_FIGHT && ( w )->routine_1 == PL_ACT_DAMAGE && ( w )->routine_2 == 2 && ( w )->routine_3 == 0 )
#endif
#define SCORE_WAIT( w )	if( ( w )->cg_end_flag < 0 ){ if( ( w )->pl_id == 0 ) score_wait = score_wait | 1 ; else score_wait = score_wait | 2 ; }
#define score_wait_wait( w )	{ SCORE_WAIT( w ) pl_char_move( w ) ; }
#define score_wait_wait2( w )	{ pl_char_move( w ) ; if( ( w )->cg_end_flag < 0 ){ if( !( w )->pl_id ) score_wait = score_wait | 1 ; else score_wait = score_wait | 2 ; } }
#define SPEED_X( w, f, n )	if( ( w )->chr_dir == 0 ) ( w )->rate_x = f( -( n ) ) ; else ( w )->rate_x = f( n )
#define SPEED_X_R( w, f, n )	if( ( w )->chr_dir != 0 ) ( w )->rate_x = f( n ) ; else ( w )->rate_x = f( -( n ) )
#define RATE_X_DIR_R( w )	if( ( w )->chr_dir != 0 ){ ( w )->rate_x = -( w )->rate_x ; ( w )->rate_gx = -( w )->rate_gx ; }
#define RATE_X_DIR_X( w )	if( ( w )->chr_dir == 0 ) ( w )->rate_x = -( w )->rate_x ;
#define RATE_X_DIR_RX( w )	if( ( w )->chr_dir != 0 ) ( w )->rate_x = -( w )->rate_x ;
/* one step of a move's speeds, which the original writes out where Pro calls pl_rate_add and the rest */
#define ADD_X( w )	( w )->pos.x += ( w )->rate_x
#define ADD_Y( w )	( w )->pos.y += ( w )->rate_y
#define ADD_GX( w )	( w )->rate_x += ( w )->rate_gx
#define ADD_GY( w )	( w )->rate_y += ( w )->rate_gy
#define DIR_X( w )	if( ( w )->chr_dir == 0 ) ( w )->pos.x -= ( w )->rate_x ; else ( w )->pos.x += ( w )->rate_x
#define provoke_gauge_up( w )
#define pl_rate_add_x( w )	( ( w )->pos.x += ( w )->rate_x, ( w )->rate_x += ( w )->rate_gx )
#define pl_rate_add_y( w )	( ( w )->pos.y += ( w )->rate_y, ( w )->rate_y += ( w )->rate_gy )
#define pl_rate_add( w )	( pl_rate_add_x( w ), pl_rate_add_y( w ) )
#define pl_rate_dir_x( w )	pl_rate_add_x( w )	/* the speed already turned as it is set */
#define pl_rate_clr_x( w )	( ( w )->rate_x = 0, ( w )->rate_gx = 0 )
#define pl_rate_clr_y( w )	( ( w )->rate_y = 0, ( w )->rate_gy = 0 )
#define pl_rate_clr( w )	( pl_rate_clr_x( w ), pl_rate_clr_y( w ) )
#define xyz_pos_set( w )
#else
extern void rate_x_dir( PLAYER_WORK *w ) ;	/* the speed and its change in x turned to the way it faces */
extern void provoke_gauge_up( PLAYER_WORK *w ) ;	/* the taunt: the opponent's gauge up */
extern void score_wait_wait( PLAYER_WORK *w ) ;	/* a win pose run, then score_wait_set once it ends */
#define score_wait_wait2( w )	score_wait_wait( w )	/* the original runs the pose first there */
/* the original writes the turn out, in x alone or from a speed given for the other way (_R) */
/* the speed in x, n through SPD or SPD16; the original sets it for the way it faces at once */
#define SPEED_X( w, f, n )	( w )->rate_x = f( n )
#define SPEED_X_R( w, f, n )	( w )->rate_x = f( n )
#define RATE_X_DIR_R( w )	rate_x_dir( w ) ;
#define RATE_X_DIR_X( w )	rate_x_dir( w ) ;
#define RATE_X_DIR_RX( w )	rate_x_dir( w ) ;
extern int land_pos_ck( PLAYER_WORK *w ) ;	/* landed */
extern int land_pos_ck2( PLAYER_WORK *w, int offs ) ;	/* the same, its feet y higher */
extern void land_pos_set( PLAYER_WORK *w ) ;	/* put on the floor */
extern void xyz_pos_set( PLAYER_WORK *w ) ;	/* the sprite's and the model's places from xyz */
#define LANDED( w )	( land_pos_ck( w ) == 1 )
#define LANDED2( w, offs )	( land_pos_ck2( w, offs ) == 1 )
/* the original writes the test out each time, one way or another */
#define LANDED_GT( w )	LANDED( w )
#define LANDED_GE( w )	LANDED( w )
#define LANDED_LE( w )	LANDED( w )
#define LANDED2_GT( w, offs )	LANDED2( w, offs )
#define LANDED2_GE( w, offs )	LANDED2( w, offs )
#define LANDED2_LE( w, offs )	LANDED2( w, offs )
extern void pl_rate_add( PLAYER_WORK *w ) ;	/* moved by its speeds, which change by theirs */
extern void pl_rate_add_x( PLAYER_WORK *w ) ;	/* the same in x */
extern void pl_rate_add_y( PLAYER_WORK *w ) ;	/* and in y */
extern void pl_rate_clr( PLAYER_WORK *w ) ;	/* the speeds in x and y cleared */
extern void pl_rate_clr_x( PLAYER_WORK *w ) ;	/* the speeds in x cleared */
extern void pl_rate_clr_y( PLAYER_WORK *w ) ;	/* the same in y */
extern void pl_rate_dir_x( PLAYER_WORK *w ) ;	/* the same in x only */
#endif
extern void pl_rate_dir( PLAYER_WORK *w ) ;	/* pl_rate_add, with x turned to the way it faces */
extern void score_wait_set( PLAYER_WORK *w ) ;	/* the win pose over: the system told */
extern void pl_to_ochi( PLAYER_WORK *w ) ;	/* into the air, falling */
extern void pl_at_mv_x( PLAYER_WORK *w ) ;	/* the animation's step forward (cg_prm) */
extern int pl_jump_sub( PLAYER_WORK *w ) ;	/* moved by its speeds; landed */
extern void pl_jump_set( PLAYER_WORK *w ) ;	/* a jump started, by the way the stick is held */
extern void ef_gr_set( PLAYER_WORK *w, EF_OFS x, EF_OFS y ) ;	/* the landing's dust, x and y from its feet */

extern void ef_jmp_set( PLAYER_WORK *w ) ;	/* the effect of a hop */
extern void ef_smoke_attack_set( PLAYER_WORK *w, EF_OFS time ) ;	/* an effect that follows the fighter for a time */
extern void ef_smoke_dash_set( PLAYER_WORK *w, EF_KIND dir ) ;	/* an effect turned to the way given */
extern void ef_catch_smoke_set( PLAYER_WORK *w, int kind ) ;	/* the dust of a grab, by its kind */

/* what the gauge and the player's state allow, and the moves started */
extern int super_ck( PLAYER_WORK *w ) ;	/* a super combo can be paid for: 48 of Capcom's gauge, or SNK's MAX or low vitality */
extern int super3_ck( PLAYER_WORK *w ) ;	/* a level 3 one: Capcom's gauge full, or SNK's MAX and low vitality */
extern int em_super3_ck( PLAYER_WORK *w ) ;	/* the same for the computer, and the level set */
extern int em_super_ck( PLAYER_WORK *w ) ;	/* super_ck for the computer, and the level set */
extern int super_ok_ck( PLAYER_WORK *w ) ;	/* a super combo can start now */
extern int pl_sp_ok_ck( PLAYER_WORK *w ) ;	/* a special move can start now */
extern int pl_sp_ok_ck2( PLAYER_WORK *w ) ;	/* a special move in the air can */
extern int super_ok_ck2( PLAYER_WORK *w ) ;	/* a super combo in the air can */
extern int pl_sp_ok_ck3( PLAYER_WORK *w ) ;	/* a move can start from standing on the ground while hit or free (a guard's cancel) */
extern int pl_btn_ck( PLAYER_WORK *w ) ;	/* a level 3 super with a check of its own (the Shun Goku Satsu) can start */
extern int pl_btn_ck2( PLAYER_WORK *w ) ;	/* the same in the air */
extern void pl_super_set( PLAYER_WORK *w ) ;
extern void pl_special_set( PLAYER_WORK *w ) ;
#ifdef CVS1	/* the original has the strength from the buttons just pressed (atck_sw), and takes no command */
#define pl_sp_punch( w, cw )	pl_sp_punch( w )
#define pl_sp_kick( w, cw )		pl_sp_kick( w )
#define combo_punch( w, cw )	combo_punch( w )
#define combo_kick( w, cw )		combo_kick( w )
#endif
extern void pl_sp_punch( PLAYER_WORK *w, COM_WORK *cw ) ;	/* a special move, its strength from the punches */
extern void pl_sp_kick( PLAYER_WORK *w, COM_WORK *cw ) ;	/* from the kicks */
extern void combo_punch( PLAYER_WORK *w, COM_WORK *cw ) ;	/* a super combo, its level from the punches */
extern void combo_kick( PLAYER_WORK *w, COM_WORK *cw ) ;	/* from the kicks */
extern void pl_suki_move( PLAYER_WORK *w ) ;	/* a special move's last step */
extern void combo_calc( PLAYER_WORK *w ) ;	/* a super combo's price: Capcom's gauge by its level, or SNK's MAX ended */
extern void pl_spcom_ef( PLAYER_WORK *w, EF_OFS x, EF_OFS y ) ;	/* a super combo's effect */
extern void pl_spcom_ef2( PLAYER_WORK *w, EF_OFS x, EF_OFS y ) ;	/* its flash alone, the first half of pl_spcom_ef */
extern void ef_nagenuke_set( PLAYER_WORK *w ) ;	/* a throw's escape's flash, between the two fighters */
extern void ef_tame_set( PLAYER_WORK *w ) ;	/* the gauge's charge, a glow and a bar as high as the gauge */
extern void ef_fire_set( PLAYER_WORK *w, int type ) ;	/* the glow of a hit's element (dm_elem) round the fighter */
extern void ef_piyo_set( PLAYER_WORK *w ) ;	/* the stars over a dizzy fighter */
extern void ef_zanzo_set( PLAYER_WORK *w, int type ) ;	/* a move's after-images, of a colour by the groove */
extern void super_time_set( PLAYER_WORK *w ) ;	/* a super's start: the opponent held and the fighter not to be hit, for steps by its level */
extern void catch_out( PLAYER_WORK *w, int atck_hit ) ;	/* the opponent thrown */
extern void catch_hosei0( PLAYER_WORK *w ) ;	/* the thrown opponent held at the throw's place */
extern void catch_hosei1( PLAYER_WORK *w ) ;	/* the thrown opponent placed by the thrower's frame */
extern int pl_touroku( PLAYER_WORK *w ) ;	/* an attack chained into the next: never, 0 */
extern void cancel_time_set( PLAYER_WORK *w ) ;	/* an attack's start: the steps a cancel, a special move's and a roll are taken in */
extern void pl_guard_break_clear( void ) ;	/* both broken guards mended in time */
extern void pshl_tbl_set( PLAYER_WORK *w, EF_KIND type ) ;	/* another set of boxes and attacks */
extern void pshl_hit_ef_set( PLAYER_WORK *ew, int kind ) ;	/* the effect where a shot hit, by kind */
extern void pshl_tbl_set2( PLAYER_WORK *w, EF_KIND type ) ;	/* the same, from the data's first form */
extern void rate_escape( PLAYER_WORK *w ) ;	/* the roll: rate_escape0, then rate_escape1 */
extern void rate_escape0( PLAYER_WORK *w ) ;	/* its speed, by the way it rolls */
extern void rate_escape1( PLAYER_WORK *w ) ;	/* its run, to the animation's end */
extern int special_req_ck( void ) ;	/* either side's super combo stops the screen */
extern int pl0f_auto_atck( PLAYER_WORK *w ) ;	/* an attack picked by the opponent's distance and height */
extern int auto_atck_set( PLAYER_WORK *w ) ;	/* the opponent's coming attack copied */
extern int jp_catch_check( PLAYER_WORK *w, int no ) ;	/* catch_check from the air: not 0 if it takes */
extern int jp_catch_check4( PLAYER_WORK *w, int no ) ;	/* the opponent grabbed from the air, as jp_catch_check, by more of its states */
extern int jp_catch_check3( PLAYER_WORK *w, int no ) ;	/* an opponent on the ground grabbed from the air: 1 */
extern int dm_catch_check1( PLAYER_WORK *w, int no ) ;	/* the opponent grabbed from the air, as jp_catch_check, by fewer of its states */
extern int catch_check( PLAYER_WORK *w, int no ) ;	/* the opponent grabbed with throw no, if it can be: 1 */
extern int dm_catch_check( PLAYER_WORK *w, int no ) ;	/* as catch_check, by more of the opponent's states */
extern int jp_catch_check2( PLAYER_WORK *w, int no ) ;	/* the same, for an opponent standing */
extern void ok_catch( PLAYER_WORK *w ) ;	/* the grabbed opponent held */
extern int catch_dm_calc( PLAYER_WORK *w, int atck_hit ) ;	/* a throw's hit on the one held; 1 once it is beaten */
extern int catch_dm_calc2( PLAYER_WORK *w, int no ) ;	/* the same, with no combo, gauge or score */
extern void catch_out2( PLAYER_WORK *w, int atck_hit ) ;	/* a throw's last hit: the opponent knocked into its damage */
extern void pl_furi_check( PLAYER_WORK *w ) ;	/* a hold sped up by the buttons pressed */
extern int pl_nige_check( PLAYER_WORK *w, PLAYER_WORK *em ) ;	/* the one held breaks out by its buttons: 1 */
extern int pl_rensya( PLAYER_WORK *w ) ;	/* a normal attack started by the light buttons: 1 */
extern void catch_move_a( PLAYER_WORK *w ) ;	/* a throw's step */
extern void catch_move_b( PLAYER_WORK *w ) ;
extern void catch_end_wait( PLAYER_WORK *w ) ;	/* a throw's end: when its timer is out, the hop */
extern void catch_end_set( PLAYER_WORK *w ) ;	/* the same with the run: a wait of 4 */
extern void catch_end_wait2( PLAYER_WORK *w ) ;	/* that wait, then the run */
extern void catch_roll_set( PLAYER_WORK *w ) ;	/* the run after a throw */
extern void pl_nage_wait( PLAYER_WORK *w ) ;	/* a throw's wait: then the run with forward held, or the hop */
extern void pl_dash_ism( PLAYER_WORK *w ) ;	/* the run, SNK's groove's dash: on while forward is held */

extern int pl_sit_ck( PLAYER_WORK *w ) ;	/* the stick held down */
extern void pl_sit_set( PLAYER_WORK *w ) ;	/* on to crouching */
extern int pl_jump_ck( PLAYER_WORK *w ) ;	/* the stick held up */
extern int pl_atck_ck( PLAYER_WORK *w ) ;	/* an attack's button pressed */
extern void pl_atck_set( PLAYER_WORK *w ) ;	/* on to an attack on the floor */
extern int pl_escape_ck( PLAYER_WORK *w ) ;	/* the roll's buttons: the light punch and kick together, on the ground */
extern void pl_escape_set( PLAYER_WORK *w ) ;	/* on to the roll */
extern int sp_gauge_up_ck( PLAYER_WORK *w ) ;	/* the buttons of the gauge's charge: the heavy punch and kick together, in SNK's groove */
extern void sp_gauge_up_sub( PLAYER_WORK *w ) ;	/* SNK's groove: the MAX started once the gauge is full */
extern void sp_gauge_up_set( PLAYER_WORK *w ) ;	/* on to the charge */
extern int pl_turn_ck( PLAYER_WORK *w ) ;	/* the opponent is on the other side: it turns round */
extern void pl_turn_set( PLAYER_WORK *w ) ;
#ifdef CVS1
extern void ef_reversal_set( PLAYER_WORK *w ) ;	/* the flash of a move started as a reversal */
#else
extern void ef_reversal_set( PLAYER_WORK *w, int kind ) ;	/* the flash of a move started as a reversal */
#endif
extern void catch_end_jump( PLAYER_WORK *w ) ;	/* the hop after a throw, forward or back */
extern void catch_end_jump2( PLAYER_WORK *w ) ;	/* the same, off the ground only when it is back */

#endif
