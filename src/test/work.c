/* The test program's global work: the first part of the game's, in the same order, up to the
   fighters' works. A file of data alone. It has the types but not work.h's declarations, which go on
   past them. */
#define WORK_ORDER	/* .bss follows the order the works are first seen, so no header may declare them before this file does */
#include "key.h"
#include "system.h"
#include "pl_work.h"
#include "book.h"
#include "naomi.h"
#include "shinobi.h"

PRO( Uint8 work_unused[0x14] ; )	/* never used */

NLA_SYSTEM_FLAG *sys_flag ;
NLA_CREDIT_CONF *credit_conf ;
NLA_CREDIT_INFO credit_info ;
int jamma_cnt ;
int jamma_err ;
int jamma_err_timer ;
int jamma_err_cnt1[8] ;
int jamma_err_cnt2[8] ;
Sint32 book_save ;
char credit_str1[32] ;
char credit_str2[32] ;
Uint32 coin_old ;
Uint32 service_old ;
Uint32 peri_bit ;
SYS_SET sys_set ;
BOOK_WORK book ;

Sint8 conf_country ;
Sint8 conf_stereo ;
Sint8 conf_demo_sound_half ;
Sint8 conf_cont_enable ;
Sint8 conf_voice_type ;
Sint8 conf_difficulty ;
Sint8 conf_time_speed ;
Sint8 conf_damage_level ;
Sint8 conf_vms_mode ;
Sint8 conf_vm_write ;
Sint8 conf_speed_fix ;
Sint8 conf_event_flag ;
Sint8 conf_no_challenge_flag ;
Sint8 conf_open_lv ;

SW_WORK sys_sw ;
SW_WORK board_sw ;
PDS_PERIPHERAL *pad_peri[2] ;
Sint32 SystemSleep ;
Sint32 OverIntFlag ;
Sint32 frame_ready ;
Sint32 vsync_flag ;
Sint32 SortMode ;
Sint32 rom_dma_flag ;

Sint32 matrix_stack[0x410] ;
Sint32 common_tex_work[54480] ;
Sint32 sprite_work[26720] ;
Sint32 palette_work[2688] ;

SW_WORK Psw[4] ;
SW_WORK Csw[4] ;
Uint32 file_ram_no ;
SYSTEM_WORK *Sys ;
SYSTEM_WORK SystemWork ;
Uint8 sys_work_rest[0xc] ;	/* SystemWork is 0x16c bytes: its last ones, not in SYSTEM_WORK yet */
PLAYER_WORK player_work[2] ;
Uint8 game_work_rest[VER( 0x23378, 0x22554 )] ;	/* the rest of the game's work, which the test program doesn't use */
