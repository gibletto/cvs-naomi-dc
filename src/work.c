/* The game's global work: the board's settings or the home system's, the library's buffers, the
   system's, the screen's and the fighters' works, the work pool and its lists, the loader's queue
   and the rankings. A file of data alone. */
#define WORK_ORDER	/* .bss follows the order the works are first seen, so no header may declare them before this file does */
#include "system.h"
#include "nl.h"
#include "book.h"
#include "naomi.h"
#include "shinobi.h"
#include "scr.h"
#include "fog.h"
#include "fade.h"
#include "scene.h"
#include "hit_work.h"
#include "light.h"
#include "vms.h"
#include "vib.h"
#ifdef TARGET_DC
#include "dc.h"
#include "adx.h"
#include "net.h"
#endif

#ifdef TARGET_DC
#ifdef CVS1_DC
Uint8 peri_unused[8] ;
#endif
Uint8 peri_recv_buff[0xc020] ;
Uint8 peri_send_buff[0xc020] ;
Sint32 CS_ResetStop ;
Sint32 CS_ResetReq ;
Sint32 sys_unused0[5] ;
PDS_PERIPHERAL *port_peri[4] ;
Uint8 sys_unused1[0x14] ;
Uint8 adxt_work0[0x230a0] ;
Uint8 adxt_work1[0x230a0] ;
Uint8 adxt_work2[0x458c4] ;
ADXT adxt[3] ;
ADXF adxf ;
Sint8 conf_stereo ;
Sint8 conf_difficulty, conf_timer_type, conf_damage_level, conf_speed_fix ;
Sint8 conf_turbo_level ;
Uint8 conf_unused[8] ;
OPTION_WORK CS_Option_Work ;
TRAINING_WORK CS_Train_Work ;
REPLAY_FILE ReplayWork ;
REPLAY_HEAD vms_rd_head[VMS_RD_MAX] ;
NET_SAVE net_save ;
Uint8 net_save_rest[0x22c] ;
PAUSE_WORK CS_Pause_Work ;
KEY_SET CS_Gmkey_Work[2] ;
NET_RULE *CS_net_rule ;
NET_DATA *CS_net_vsconf ;
Uint8 net_unused[0x20] ;
#else
NLA_SYSTEM_FLAG *sys_flag ;
NLA_CREDIT_CONF *credit_conf ;
NLA_CREDIT_INFO credit_info ;
int jamma_cnt ;
int jamma_err ;
int jamma_err_timer ;
int jamma_err_cnt1[8] ;
int jamma_err_cnt2[8] ;
Sint32 book_save ;
char credit_str1[32], credit_str2[32] ;
Uint32 coin_old ;
Uint32 service_old ;
Uint32 peri_bit ;
SYS_SET sys_set ;
BOOK_WORK book ;

Sint8 conf_country ;
Sint8 conf_stereo ;
Sint8 conf_demo_sound_half, conf_cont_enable, conf_voice_type, conf_difficulty ;
Sint8 conf_time_speed, conf_damage_level ;
Sint8 conf_vms_mode, conf_vm_write ;
Sint8 conf_speed_fix ;
Sint8 conf_event_flag, conf_no_challenge_flag ;
Sint8 conf_open_lv ;

SW_WORK sys_sw ;
SW_WORK board_sw ;
PDS_PERIPHERAL *pad_peri[2] ;
#endif

Sint32 SystemSleep ;
Sint32 OverIntFlag ;
Sint32 frame_ready ;
Sint32 vsync_flag ;
Sint32 SortMode ;
Sint32 rom_dma_flag ;
Sint32 matrix_stack[1040] ;
Sint32 common_tex_work[54480] ;
Sint32 sprite_work[26720] ;
Sint32 palette_work[128] ;
COL_WORK col_work[128] ;
Uint16 col_send_buff[128 * 16] ;
SW_WORK Psw[4] ;
SW_WORK Csw[4] ;
Uint32 file_ram_no ;
SYSTEM_WORK *Sys ;
SYSTEM_WORK SystemWork ;
#ifdef TARGET_DC
Uint8 sys_work_rest[8] ;
#else
Uint8 sys_work_rest[0xc] ;
#endif
PLAYER_WORK player_work[2] ;

SCR_WORK scr_work ;
FOG_WORK fog_work ;
BRIGHT_WORK bright_work ;
STAGE_WORK stage_work ;
SCREEN_WORK ScreenWork ;
Sint8 stage_type ;
Sint8 dbg_mode ;
Sint8 char_test_step ;
Sint8 screen_stop_flag ;
SCENE_HEAD *stage_head, *effect_head ;
SCENE_HEAD *scene_head ;
SCENE_HEAD *common_head, *join_head, *cont_head, *fade_head ;
SCENE_HEAD *scene_head1, *scene_head2, *scene_head3 ;
Float prio_z[32] ;
Sint16 spr_set_tex_no[2][128] ;
Uint8 tex_no_unused[VER( 0x18, 0x28 )] ;

WORK_BUFF Global_work[WORK_MAX] ;
PLAYER_WORK *Work_free_top ;
PLAYER_WORK *Work_free_end ;
PLAYER_WORK *Work_chain_top[LIST_MAX] ;
PLAYER_WORK *Work_chain_end[LIST_MAX] ;
Sint16 Work_chain_ctr[LIST_MAX] ;
Sint16 Work_free_ctr ;
Uint8 list_unused[0x22] ;
LOAD_CTRL load_w ;
LOAD_REQ ld_req[32] ;
#ifdef CVS1
Uint8 load_unused0[3] ;
Sint8 nando_over_flag ;	/* only read: the computer's level was to follow a time over, but nothing sets it */
Uint8 load_unused[0x2c] ;
#else
Uint8 load_unused[0x30] ;
#endif

Uint8 demo_unused0 ;
Uint8 score_wait ;
Sint16 st_demo_step ;
Sint16 scene_cam_no ;
Sint8 demo_unused1 ;
Sint8 sprite_keep_flag ;
Sint8 time_over_flag ;
Sint8 game_demo_flag ;
Uint8 here_busy_flag ;
Sint8 sys_grd_break ;
Sint8 tex_req_flag ;
Sint8 reload_flag ;
Sint8 play_sec ;
Sint8 light_no ;
Sint32 rank_sway_x, rank_sway_y, rank_sway_roll ;
Sint8 mode_file_flag ;
Uint32 tmr_last ;
#ifdef CVS1_DC
Sint8 disc_err0, disc_err1, disc_err2, disc_err3 ;
Uint8 tmr_unused[0x840] ;
#else
Uint8 tmr_unused[0x844] ;
#endif
PL_LIGHT pl_light[2][6] ;
RANK_DATA RankingWork[4][6] ;
RANK_DATA RankingWin[4][6] ;
VMS_WORK vms_work ;
VMS_SIDE vms_side[2] ;
VIB_WORK vib_w[2] ;
MATRIX work_mtx[2] ;
#ifndef CVS1_JPDC
Sint8 Pal_timer, Pal_flag, Pal_turbo ;
#endif

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "work.c" End of File	*/
