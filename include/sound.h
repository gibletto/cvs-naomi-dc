/* The songs, streams and volumes (sound.c, s_play.c). The sound requests are in se_req.h. */
#ifndef SOUND_H
#define SOUND_H

#include "pl_work.h"
#include "types.h"

/* the songs, song_req's numbers: first the stages', by stage_type */
#define SONG_FINAL_ROUND	14
#define SONG_HURRY	15	/* the clock's last ten */
#define SONG_ATTRACT	16
#define SONG_SELECT	17
#define SONG_JOIN	18	/* a challenger's select, and the network lobby's */
#define SONG_WIN	19	/* the fight won */
#define SONG_ENDING	20	/* two of them */
#define SONG_CREDIT	22
#define SONG_ST03_DEMO	23	/* stage 3's demo */
#define SONG_RANKING	24
#define SONG_CONTINUE	25
#define SONG_GAME_OVER	26
#define SONG_OPENING	27
#define SONG_WIN_MES	28	/* SONG_WIN's stream again */
#define SONG_JOIN_DEMO	29	/* a side joins; 29 and 30 are SONG_SELECT's stream */
#define SONG_SELECT2	30	/* the select after a continue */
#ifdef TARGET_DC
#define SONG_STAGE2	32	/* the stages' second versions, by stage_type */
#define SONG_AKUMA	45	/* the last of them, for the boss Akuma */
#define SONG_HOME	46	/* the mode menu */
#define SONG_MENU	47	/* the other menus */
#define SONG_SECRET_STAGE	48
#define SONG_RANK_UP	50	/* a network rank reached, */
#define SONG_RANK_DOWN	51	/* and lost */
#else
#define SONG_SEL_ORDER	32
#endif

/* the announcer's words, bgm_req's numbers, by when they are said */
#define VOICE_SEL_GROOVE	0
#define VOICE_SEL_PL	1
#define VOICE_SEL_ORDER	2
#define VOICE_ORDER_END	3	/* one of four, the orders chosen */
#define VOICE_TITLE	11

/* the system's sounds, sys_sound_req's and CpSnd_cm_sd_Req's numbers */
#define SYS_SE_ROUND	96	/* the round's call, by the round */
#define SYS_SE_ROUND_FINAL	103
#define SYS_SE_FIGHT	104
#define SYS_SE_KO	105
#define SYS_SE_KO2	106	/* ko_obj_set's kind 2 */
#define SYS_SE_TIME_OVER	109
#define SYS_SE_DOUBLE_KO	110
#define SYS_SE_COIN	111
#define SYS_SE_CURSOR	112	/* the menus': the cursor moved, */
#define SYS_SE_DECIDE	113	/* a choice made, */
#define SYS_SE_CANCEL	114	/* cancelled, */
#define SYS_SE_NG	115	/* refused */
#define SYS_SE_SIDE	4	/* the second side's are these four after */
#define SYS_SE_SELECT	125	/* a setting changed */
#define SYS_SE_KEY	126	/* the keyboard's keys, */
#define SYS_SE_KEY_BACK	127	/* and Backspace */
#define SYS_SE_SEL_CURSOR	128	/* the select's, each side's its own: the cursor, */
#define SYS_SE_SEL_LIST	130	/* the next list of characters, */
#define SYS_SE_SEL_DECIDE	132	/* and a choice */

/* sound.c */
extern void sound_unlock( void ) ;
extern void port_sound_off( Sint8 port ) ;
extern void pl_sound_stop( PLAYER_WORK *w ) ;
extern void bgm_stop( void ) ;
extern void sound_lock( void ) ;
extern void sound_stop_all( void ) ;
extern void sound_all_off( void ) ;
extern void se_all_off( void ) ;
extern void stg_se_off( void ) ;
extern void stereo_set( void ) ;
extern void snd_fade_set( int frames, int port ) ;
extern void fade_out_set( int frames, int port ) ;
extern void pl_sound_file_req( int side ) ;
extern void stg_sound_file_req( void ) ;
extern void sel_sound_file_req( void ) ;
extern void cont_sound_file_req( void ) ;
extern void pl_sound_load( void ) ;
extern void stg_sound_load( void ) ;
extern void ex_sound_load3( void ) ;
extern void sys_sound_req( Uint8 no, int port ) ;
extern void CpSnd_sl_vo_Req( Uint8 no, int port, int flag ) ;
extern void pl_power_max_vc( PLAYER_WORK *w ) ;
extern void song_req( Sint8 no ) ;
extern void bgm_req( Sint8 no ) ;	/* the announcer's voice no */
extern void sound_tbl_set() ;	/* ( Uint8 no ): one of the system's sounds; sel_join.c passes an int */
extern void com_sound_load( int a ) ;	/* a goes unread */
extern void sound_dummy( void *adrs ) ;	/* empty */
extern void s3l_fade_in_set( int time, int no ) ;	/* the song faded back in; the port goes unread */
extern void sdStrVolumeSetN() ;	/* ( Uint8 vol ): the song's volume; net_game.c passes an int */

#endif
