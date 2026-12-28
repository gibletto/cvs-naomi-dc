/* The fighters' sounds (sound.c). */
#ifndef SE_REQ_H
#define SE_REQ_H

#include "pl_work.h"

/* the music's port, for snd_fade_set: the Dreamcast's is 2 */
#ifdef TARGET_DC
#define SND_BGM_PORT	2
#else
#define SND_BGM_PORT	3
#endif

/* sound.c: the fighters' sounds: shared ones and their own, panned to where they stand */
extern void CpSnd_cm_vo_Req( PLAYER_WORK *w, Uint8 code ) ;	/* a sound of the shared ones, by the fighter */
extern void CpSnd_cw_vo_Req( PLAYER_WORK *w, Uint8 no ) ;	/* the same, for an effect (by its side) */
#ifdef CVS1
extern void CpSnd_pl_vo_Req() ;	/* ( PLAYER_WORK *w, Uint8 no ): its callers pass an int */
#else
extern void CpSnd_pl_vo_Req( PLAYER_WORK *w, Uint8 no ) ;	/* one of the character's sounds */
#endif
extern void CpSnd_wk_vo_Req( PLAYER_WORK *w, Uint8 code ) ;	/* the same, for an effect */
extern void CpSnd_sw_vo_Req( PLAYER_WORK *w, Uint8 no ) ;	/* the stage's sound no, from where its model is */
extern void CpSnd_sw_vo_Req2( PLAYER_WORK *w, Uint8 no ) ;	/* the same, panned as a fighter is, by its xyz */
extern void pl_die1_sd( PLAYER_WORK *w ) ;	/* its cry, once (pl_dead_vc) */
extern void pl_die2_sd( PLAYER_WORK *w ) ;
extern void pl_dm0_sd( PLAYER_WORK *w ) ;	/* its cry stopped, and now and then a voice of pain */
extern void pl_dm1_sd( PLAYER_WORK *w ) ;
extern void pl_punch0_sd( PLAYER_WORK *w ) ;	/* its cry stopped, and shared sound 0 (16 for a hit that kills) */
extern void pl_punch1_sd( PLAYER_WORK *w ) ;	/* the same, sound 1 */
extern void pl_punch2_sd( PLAYER_WORK *w ) ;
extern void pl_kick0_sd( PLAYER_WORK *w ) ;
extern void pl_kick1_sd( PLAYER_WORK *w ) ;
extern void pl_kick2_sd( PLAYER_WORK *w ) ;
extern void pl_blade0_sd( PLAYER_WORK *w ) ;	/* the same, sound 6 for its opponent's blade */
extern void pl_blade1_sd( PLAYER_WORK *w ) ;
extern void pl_blade2_sd( PLAYER_WORK *w ) ;
extern void pl_explose_sd( PLAYER_WORK *w ) ;	/* its cry stopped, and shared sound 9 */
extern void pl_fire_sd( PLAYER_WORK *w ) ;
extern void pl_elec_sd( PLAYER_WORK *w ) ;
extern void pl_tight_sd( PLAYER_WORK *w ) ;
extern void pl_bite_sd( PLAYER_WORK *w ) ;
extern void pl_bone_sd( PLAYER_WORK *w ) ;
extern void pl_down1_sd( PLAYER_WORK *w ) ;	/* shared sound 50, and a splash in water */
extern void pl_down2_sd( PLAYER_WORK *w ) ;
extern void pl_down3_sd( PLAYER_WORK *w ) ;
extern void pl_down4_sd( PLAYER_WORK *w ) ;
extern void pl_fstep_sd( PLAYER_WORK *w ) ;
extern void pl_fstepe_sd( PLAYER_WORK *w ) ;
extern void pl_bstep_sd( PLAYER_WORK *w ) ;
extern void pl_bstepe_sd( PLAYER_WORK *w ) ;
extern void pl_jump_sd( PLAYER_WORK *w ) ;	/* the jump's sound */
extern void pl_land_sd( PLAYER_WORK *w ) ;	/* the landing's sound */
extern void pl_trijump_sd( PLAYER_WORK *w ) ;
extern void pl_spin_sd( PLAYER_WORK *w ) ;	/* the fall's sound, by its weight */
extern void pl_guard_sd( PLAYER_WORK *w ) ;	/* the sound of a blow, by its strength and the two fighters */
extern void pl_crash_sd( PLAYER_WORK *w ) ;	/* shared sound 77, and its sound 5 */
extern void pl_catch_sd( PLAYER_WORK *w ) ;	/* the grabbed opponent's cry */
extern void pl_sliding_sd( PLAYER_WORK *w ) ;
extern void pl_spcom_sd( PLAYER_WORK *w ) ;	/* a super combo's sound, by its groove */
extern void pl_kiai_sd( PLAYER_WORK *w ) ;
extern void pl_kiai_off_sd( PLAYER_WORK *w ) ;
extern void pl_kiai_vc( PLAYER_WORK *w ) ;	/* its sound 15 */
extern void pl_escape_vc( PLAYER_WORK *w ) ;	/* its sound 6 or 7, and shared sound 63 */
extern void pl_se55b_set( PLAYER_WORK *w ) ;	/* shared sound 55 alone */
extern void pl_suka_vc( PLAYER_WORK *w ) ;
extern void pl_chou1_vc( PLAYER_WORK *w ) ;
extern void pl_chou2_vc( PLAYER_WORK *w ) ;
extern void pl_sound18_set( PLAYER_WORK *w ) ;
extern const Sint16 *voice_tbl[] ;	/* each character's voices: a sound, its kind and the frames it lasts */
extern int pl_speech( PLAYER_WORK *w, int no ) ;	/* one of the character's voices: the frames it lasts */
extern void pl_setoff_sd( PLAYER_WORK *w ) ;	/* shared sound 44, by its side */
extern void pl_nuke_sd( PLAYER_WORK *w ) ;	/* shared sound 43, and both fighters' sound 5 */
extern void pl_vc_stop( PLAYER_WORK *w ) ;
extern void pl_sd_stop( PLAYER_WORK *w ) ;
extern void pl_all_stop( PLAYER_WORK *w ) ;	/* its sound 54: its voice stopped */
extern void pl_hit_tbl_sd( PLAYER_WORK *w, Sint8 code ) ;	/* the sound of the hit that struck it, by the hit's kind */
extern void pl_chr_tbl_sd( PLAYER_WORK *w, Uint16 code ) ;	/* a fighter's frame's sound */
extern void wk_chr_tbl_sd( PLAYER_WORK *w, Uint16 code ) ;	/* an effect's */
extern Uint16 get_2d_pan2( PLAYER_WORK *w ) ;	/* a model's place across the screen, 0 to 383 */
extern void CpSnd_cm_sd_Req( Uint8 no, int pan ) ;	/* a shared sound, at a place across the screen */
extern void CpSnd_st_vo_Req() ;	/* ( Uint8 no ): the stage's sound no; its callers pass an int */

#endif
