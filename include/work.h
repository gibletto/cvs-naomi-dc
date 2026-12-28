/* The game's global work (work.c), in the order it is laid out. A work with a header of its own
   (scr_work in scr.h, vms_work in vms.h) is declared there. */
#ifndef WORK_H
#define WORK_H

#include "key.h"
#include "system.h"
#include "pl_work.h"

#ifdef TARGET_DC
extern Uint8 peri_recv_buff[0xc020] ;	/* the peripheral library's receive and send buffers */
extern Uint8 peri_send_buff[0xc020] ;
extern Sint32 CS_ResetStop ;
extern Sint32 CS_ResetReq ;	/* the way out is asked for: 1 the reset keys or the door, 2 a disc error */
extern Sint32 sys_unused0[5] ;	/* not used */
extern struct PDS_PERIPHERAL *port_peri[4] ;	/* the peripherals of ports A to D */
extern Uint8 sys_unused1[0x14] ;	/* not used */
extern Sint8 conf_stereo ;
extern Sint8 conf_difficulty ;
extern Sint8 conf_timer_type ;	/* the settings, from the options (option_conf_set) */
extern Sint8 conf_damage_level ;
extern Sint8 conf_speed_fix ;
extern Sint8 conf_turbo_level ;	/* the speed set by hand (turbo_level) */
extern Uint8 conf_unused[8] ;	/* not used */
extern OPTION_WORK CS_Option_Work ;	/* the options */
extern TRAINING_WORK CS_Train_Work ;
extern REPLAY_FILE ReplayWork ;
extern PAUSE_WORK CS_Pause_Work ;
extern KEY_SET CS_Gmkey_Work[2] ;	/* each side's button config, as the pause's menu edits it */
extern struct NET_RULE *CS_net_rule ;	/* the settings played by */
extern struct NET_DATA *CS_net_vsconf ;	/* the other side's data */
extern Uint8 net_unused[0x20] ;	/* not used */
#else
extern struct NLA_SYSTEM_FLAG *sys_flag ;	/* the board's system flags */
extern struct NLA_CREDIT_CONF *credit_conf ;	/* its coin settings */
extern int jamma_cnt ;	/* the I/O boards found */
extern int jamma_err ;	/* 1 none found, 2 too few switches or coin slots */
extern int jamma_err_timer ;	/* the frames until their error counts are looked at */
extern int jamma_err_cnt1[8] ;	/* the first board's error counts then */
extern int jamma_err_cnt2[8] ;	/* and the second's */
extern Sint32 book_save ;	/* the book-keeping is to be saved: 1 with the coin's sound */
extern char credit_str1[32] ;	/* the credits shown, of the first side or of both */
extern char credit_str2[32] ;	/* and of the second side, with a chute each */
extern Uint32 coin_old ;	/* the backup's coins at the last look */
extern Uint32 service_old ;	/* and its service credits */
extern Uint32 peri_bit ;	/* not used */
extern SYS_SET sys_set ;	/* the settings */

extern Sint8 conf_country ;	/* and the settings out of sys_set */
extern Sint8 conf_stereo ;
extern Sint8 conf_demo_sound_half ;
extern Sint8 conf_cont_enable ;
extern Sint8 conf_voice_type ;
extern Sint8 conf_difficulty ;
extern Sint8 conf_time_speed ;
extern Sint8 conf_damage_level ;
extern Sint8 conf_vms_mode ;
extern Sint8 conf_vm_write ;
extern Sint8 conf_speed_fix ;
extern Sint8 conf_event_flag ;
extern Sint8 conf_no_challenge_flag ;
extern Sint8 conf_open_lv ;

extern SW_WORK sys_sw ;	/* the I/O board's system byte */
#define SYS_SW_TEST	0x80	/* the test button */
extern SW_WORK board_sw ;	/* the NAOMI board's own switches */
#define BOARD_SW_TEST	0x10
#define BOARD_SW_SERVICE	0x20
extern struct PDS_PERIPHERAL *pad_peri[2] ;	/* each side's Dreamcast pad */
#endif

extern Sint32 SystemSleep ;	/* frames the tasks wait: counted down each vertical blank */
extern Sint32 OverIntFlag ;	/* counts the vertical blanks */
extern Sint32 frame_ready ;	/* 0 while main builds a frame, 1 once its lists are sent */
extern Sint32 vsync_flag ;	/* set by the vertical blank's interrupt */
extern Sint32 SortMode ;	/* the sort mode of the library's lists */
extern Sint32 rom_dma_flag ;	/* set while the program reads the ROM: no pad is read then */
extern Sint32 matrix_stack[1040] ;	/* the library's work: its matrix stack, */
extern Sint32 common_tex_work[54480] ;	/* the common textures, */
extern Sint32 sprite_work[26720] ;	/* the sprites */
extern Sint32 palette_work[128] ;	/* and the palettes */
extern SW_WORK Psw[4] ;	/* each side's keys */
extern SW_WORK Csw[4] ;	/* and a copy of them for the frame, which the fighters read */
extern Uint32 file_ram_no ;	/* the next file file_ram_load_req looks at */
extern SYSTEM_WORK *Sys ;
extern SYSTEM_WORK SystemWork ;
#ifdef TARGET_DC
extern Uint8 sys_work_rest[8] ;	/* not used: the fighters start on a cache line */
#else
extern Uint8 sys_work_rest[0xc] ;	/* not used: SystemWork's last bytes */
#endif
extern PLAYER_WORK player_work[2] ;

extern Sint8 stage_type ;	/* the stage: its scenes, light, fog and zoom */
extern Sint8 dbg_mode ;	/* the debug menu: 1 while it is open */
extern Sint8 char_test_step ;	/* the char test's step (char_test.c) */
extern Sint8 screen_stop_flag ;	/* set each frame a fade that is not drawn runs */
extern struct SCENE_HEAD *stage_head ;
extern struct SCENE_HEAD *effect_head ;
extern struct SCENE_HEAD *scene_head ;
extern struct SCENE_HEAD *common_head ;
extern struct SCENE_HEAD *join_head ;
extern struct SCENE_HEAD *cont_head ;
extern struct SCENE_HEAD *fade_head ;
extern struct SCENE_HEAD *scene_head1 ;	/* the select's other three files of models */
extern struct SCENE_HEAD *scene_head2 ;
extern struct SCENE_HEAD *scene_head3 ;
extern Float prio_z[32] ;	/* the depths of the layers */
extern Sint16 spr_set_tex_no[2][128] ;	/* the first texture of each sprite loaded before: never set in this build */
extern Uint8 tex_no_unused[0x18] ;	/* not used */

extern Uint8 list_unused[0x22] ;	/* not used */
extern LOAD_CTRL load_w ;	/* the queue of files */
extern LOAD_REQ ld_req[32] ;
extern Uint8 load_unused[VER( 0x30, 0x2c )] ;	/* not used */

extern Uint8 demo_unused0 ;	/* 0xff as the attract's fight starts, and never read */
extern Uint8 score_wait ;	/* the sides whose win pose is over, a bit each (score_wait_set) */
extern Sint16 st_demo_step ;	/* the stage's intro: 0 as it starts, 1 and 2 its steps */
#define ST_DEMO_END	( -1 )	/* once it has ended */
extern Sint16 scene_cam_no ;	/* the camera scene_cam_play runs, set by each scene */
extern Sint8 demo_unused1 ;	/* not used */
extern Sint8 sprite_keep_flag ;	/* set while a scene keeps its sprite textures */
extern Sint8 time_over_flag ;	/* the clock ran out */
#ifdef CVS1
extern Sint8 nando_over_flag ;	/* only read (cpu_level.c) */
#endif
extern Sint8 game_demo_flag ;	/* set while no fight runs */
extern Uint8 here_busy_flag ;	/* a side has joined mid-fight: the fight holds while it comes in */
extern Sint8 sys_grd_break ;	/* the steps until both broken guards mend (pl_guard_break_clear) */
extern Sint8 tex_req_flag ;	/* a texture is asked for: tex_req_send sends it at the vertical blank, */
extern Sint8 reload_flag ;	/* and which */
extern Sint8 play_sec ;	/* the seconds towards the next minute of book.play_time */
extern Sint8 light_no ;	/* the light direction light_dir_set sets next, a row of its table; cleared once set */
extern Sint32 rank_sway_x ;	/* the ranking's camera's sway: three angles */
extern Sint32 rank_sway_y ;
extern Sint32 rank_sway_roll ;
extern Sint8 mode_file_flag ;	/* on the Dreamcast, the mode menu's files are kept in memory */
extern Uint32 tmr_last ;	/* the timer's count at the last second */
extern Uint8 tmr_unused[0x844] ;	/* not used */
extern RANK_DATA RankingWork[4][6] ;	/* the rankings by score, for each team size (one to three members) */
extern RANK_DATA RankingWin[4][6] ;	/* and by wins */
extern MATRIX work_mtx[2] ;	/* the works' own matrices, by pl_no */
extern Sint8 Pal_timer ;	/* 6 at power on */
extern Sint8 Pal_flag ;
extern Sint8 Pal_turbo ;

extern AFTER_IMG afterimg_buf[2][24] ;	/* each side's ring of after-images */
extern AFTER_IMG *pl_bak_ptr[2][2] ;	/* where each of its two images is in it */

#ifdef TARGET_DC
extern struct NET_CHAT *net_chat_p ;	/* the network's chat, in memory set by nfInit */
#endif

#endif
