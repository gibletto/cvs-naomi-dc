/* The system: the start-up of the libraries and the screen, the controls read each vertical blank
   (from the JAMMA I/O board or a Dreamcast pad, or on the Dreamcast from the pads) and the files read
   (from the ROM, or the disc); on the arcade the backup data, the settings and the coin and credit
   display, on the Dreamcast the reset keys, the options, the key config and the replays. */
#include "nl.h"
#include "system.h"
#include "work.h"
#include "vms.h"
#include "book.h"
#include "naomi.h"
#include "shinobi.h"
#include "scene.h"
#include "o_sub1.h"
#include "sound.h"
#include "disp.h"
#include "hit_work.h"
#include "font.h"
#include "vib.h"
#include "libc.h"
#include "tex_load.h"
#include "se_req.h"
#ifdef TARGET_DC
#include "net_work.h"
#endif
#ifdef TARGET_DC
#include "adx.h"
#include "net.h"
#include "vms.h"
#include "disc_check.h"
#ifdef CVS1_DC
#include "ngp_link.h"
#endif
#endif

/* what is read to main RAM at the start */
#define SND_DRIVER_ADRS	( ( void * )0x0c600000 )	/* the sound driver, then the packs */
#define SYS_SPR_ADRS	( ( void * )0x0c5da000 )	/* and its sprites */
#ifdef TARGET_DC
#define HEAP_ADRS	( ( void * )0x8c5ac020 )	/* syMalloc's heap */
#define CFG_WORK_ADRS	( ( void * )0x0c5a8000 )	/* the console's settings' work */
#else
#define FILE_FONT	1	/* FONT.BIN on the Dreamcast's disc: the system's font */
#define FILE_DEBUG	2	/* DEBUG.BIN */
#define COUNTRY_DATA0_ADRS	( ( void * )VER( 0x0dd40000, 0x0dd10000 ) )	/* the country's data */
#define COUNTRY_DATA1_ADRS	( ( void * )VER( 0x0dd71000, 0x0dd3c000 ) )
#define COUNTRY_DATA2_ADRS	( ( void * )VER( 0x0dd72000, 0x0dd3d000 ) )
#define COUNTRY_DATA3_ADRS	( ( void * )0x0dd3e000 )	/* the original's: every country's */
#define CRYPT_ADRS	( ( void * )0x0df80000 )	/* where the original reads its encrypted and packed files */
#define LOAD_TEST_ADRS	( ( void * )0x0c600000 )	/* where load_speed_set reads and copies */
#define LOAD_TEST_SRC_ADRS	( ( void * )0x0d000000 )
#endif

/* the sound library, the C library */
extern Sint32 nlsndInit( void *driver, Sint32 mode ) ;

extern Uint16 print_font[128][8 * 8] ;	/* the font nlPrintf draws with */
extern Sint32 vblank_func( void ) ;
extern void mes_font_disp( const MES_WORK *msg ) ;
extern void sound_init( void ) ;
extern void mono_set( void ) ;

#ifdef TARGET_DC
/* the sound library's streams, the modem library */
extern Sint32 nlsndStreamInit( Sint16 mono, Sint16 stereo, Sint16 mode ) ;
extern void mdmClose( long h ) ;
extern void mdmFinish( void ) ;

/* the game's other Dreamcast modules */
extern void quick_msg_init( void ) ;
extern int kbd_reset_ck( void ) ;	/* the network game's reset */
extern int net_exit_ck( void ) ;	/* the network game has closed */
extern void net_info_init( void ) ;

extern Sint8 msg_step ;	/* the home menus' message window: its step */
extern Uint8 replay_over ;
extern Uint16 RndGet( void ) ;

static void pad_read( void ) ;
static void pl_sw_buff_set( PLAYER_WORK *w ) ;
static void pl_sp_buff_set( PLAYER_WORK *w ) ;
static void sw_data_conv_sub( int id ) ;
void Replay_record_pause( void ) ;
static void Replay_record_sub( int i ) ;
void Replay_record_main( void ) ;
static void Replay_play_sub( int side ) ;
void Replay_play_main( void ) ;
static void Replay_common_init( void ) ;
static void gd_err_func( void *obj, Sint32 err ) ;
static Sint32 file_read( const FILE_DATA *file, void *adrs ) ;

/* the disc: the library's own handle, a drive request is out, gdFs's work for 8 open files and a
   directory of 1024, and the console's settings' work */
static GDFS gd_sys_hn ;
static Sint32 gd_drv_req ;
static Uint8 gd_unused[0x18] ;	/* unused */
static Uint8 gdfs_work[0x13a0] ;
static Uint8 gdfs_dirbuf[0xb030] ;
static void *cfg_work ;
static Uint16 key_bit[2][6] ;	/* each side's pad buttons, by their places */
static Uint8 key_unused[0xc] ;	/* unused */
static Uint16 rec_frame[2] ;	/* each side's frames with its keys as they are */
static Uint16 play_now[2] ;	/* each side's keys played back */
static Uint32 rec_cnt[2] ;	/* each side's words of keys recorded */
static Uint32 play_cnt[2] ;	/* and played back */
static SW_WORK play_key[2] ;	/* each side's keys played back, as a side's switches */
static Uint8 rec_skip ;	/* the first frame not recorded */

static Uint16 key_bit_tbl[6] = {	/* the pad's button in each place */
	KEY_LP, KEY_HP, KEY_LK, KEY_HK, 0x80, 0x10
} ;
static Uint16 key_conf_tbl[10] = {	/* the keys each choice of the key config gives */
	KEY_LP, KEY_HP, KEY_LK, KEY_HK, KEY_LP | KEY_HP, KEY_LK | KEY_HK, KEY_LP | KEY_LK, KEY_HP | KEY_HK,
	KEY_START | KEY_LK, 0
} ;
char *chr_name_tbl[PL_MAX] = {	/* each character's name in three letters */
	"RYU", "KEN", "CHU", "GUI", "ZAN", "DHA", "HON", "BLA", "BAL", "SAG", "VEG", "SAK", "CAM", "GOU", "MOR", "RY2",
	"KYO", "IOR", "TER", "RYO", "MAI", "KIM", "GEE", "YAM", "RAI", "RUG", "VIC", "BEN", "YUR", "KIN", "NAK", "IO2",
	"BIS",
#ifndef CVS1
	"DAN", "JOE"
#endif
} ;
#else
/* the peripheral library's receive and send buffers */
static Uint8 peri_recv_buff[0xc020] ;
static Uint8 peri_send_buff[0xc020] ;

static void pad_read( int side ) ;
static void jamma_read( void ) ;
static void pl_sw_set( void ) ;
static void pl_sw_buff_set( PLAYER_WORK *w ) ;
static void pl_sp_buff_set( PLAYER_WORK *w ) ;
static int backup_init( void ) ;
static void sys_set_init( void ) ;
static void country_data_load( void ) ;
static void load_speed_set( void ) ;

#ifdef CVS1
/* the cartridge's chip that undoes its files' encryption: take a file in, give it out by its key */
#define CRYPT_CHIP_ADRS	0x02000000
extern void nlaPFSBAccessBank( int mode ) ;
extern int nlaPFSBDecodeRequest( Uint32 chip, const void *src, Uint32 size ) ;
extern void nlaPFSBDecodeRead( Uint32 chip, void *dst, Uint32 size, Uint32 key ) ;
#endif
#endif

static Uint16 lever_tbl[8] = {
	KEY_DOWN, KEY_DOWN | KEY_RIGHT, KEY_RIGHT, KEY_UP | KEY_RIGHT, KEY_UP, KEY_UP | KEY_LEFT, KEY_LEFT, KEY_DOWN | KEY_LEFT
} ;
#ifdef TARGET_DC
static char rank_tbl[] = "RQPONMLKJIHGFEDCBASs" ;	/* a network player's rank as a letter */
#endif

#ifdef TARGET_DC
/*==============================================================*/
/*			The ports' peripherals, and the pads of ports A		*/
/*			and B as each side's keys							*/
/*==============================================================*/
static void pad_read( void )
{
	Uint8 side ;
	Uint32 on ;
	Uint16 sw ;
	Uint8 dir ;
	Float x, y ;
	Sint32 ang ;

	pdExecPeripheralServer() ;
	port_peri[0] = pdGetPeripheral( PDD_PORT_A0 ) ;
	port_peri[1] = pdGetPeripheral( PDD_PORT_B0 ) ;
	port_peri[2] = pdGetPeripheral( PDD_PORT_C0 ) ;
	port_peri[3] = pdGetPeripheral( PDD_PORT_D0 ) ;
	for( side = 0 ; side < 2 ; side ++ ){
		if( port_peri[side]->info->type & PDD_DEVTYPE_CONTROLLER ){
			Psw[side].old = Psw[side].new ;
			Psw[side].trg_l = port_peri[side]->l ;
			Psw[side].trg_r = port_peri[side]->r ;
			Psw[side].a_x = port_peri[side]->x1 ;
			Psw[side].a_y = port_peri[side]->y1 ;
			on = port_peri[side]->on ;
			sw = 0 ;
			if( on & PDD_DGT_KU ) sw = KEY_UP ;
			if( on & PDD_DGT_KD ) sw |= KEY_DOWN ;
			if( on & PDD_DGT_KL ) sw |= KEY_LEFT ;
			if( on & PDD_DGT_KR ) sw |= KEY_RIGHT ;
			if( !sw ){
				x = Psw[side].a_x ;
				y = Psw[side].a_y ;
				if( x * x + y * y > 6400.0f ){
					ang = nlArcTan2( x, y ) ;
					dir = ( Uint16 )( ang + 0x1000 ) / 0x2000 & 7 ;
					sw |= lever_tbl[dir] ;
				}
			}
			if( on & PDD_DGT_ST ) sw |= KEY_START ;
			if( on & PDD_DGT_TX ) sw |= KEY_LP ;
			if( on & PDD_DGT_TY ) sw |= KEY_HP ;
			if( on & PDD_DGT_TL ) sw |= KEY_P3 ;
			if( on & PDD_DGT_TA ) sw |= KEY_LK ;
			if( on & PDD_DGT_TB ) sw |= KEY_HK ;
			if( on & PDD_DGT_TR ) sw |= KEY_K3 ;
			if( on & PDD_DGT_TZ ) sw |= KEY_P3 ;
			if( on & PDD_DGT_TC ) sw |= KEY_K3 ;
			Psw[side].new = sw ;
		} else {
			Psw[side].new = 0 ;
			Psw[side].trg_l = 0 ;
			Psw[side].trg_r = 0 ;
			Psw[side].a_x = 0 ;
			Psw[side].a_y = 0 ;
		}
		Psw[side].on = ~Psw[side].old & Psw[side].new ;
		Psw[side].off = Psw[side].old & ~Psw[side].new ;
	}
}
#else
/*==============================================================*/
/*			A Dreamcast pad's buttons and stick, as the			*/
/*			game's keys											*/
/*==============================================================*/
static void pad_read( int side )
{
	Uint32 on ;
	Uint16 sw ;
	Uint8 dir ;
	Float x, y ;
	SW_WORK *kw ;
	Sint32 ang ;

	if( rom_dma_flag ) return ;
	if( conf_vms_mode != 2 ) return ;
	if( !side ) pad_peri[side] = pdGetPeripheral( 6 ) ;
	else pad_peri[side] = pdGetPeripheral( 12 ) ;
	if( pad_peri[side]->info->type & PDD_DEVTYPE_CONTROLLER ){
		Psw[side].trg_l = pad_peri[side]->l ;
		Psw[side].trg_r = pad_peri[side]->r ;
		Psw[side].a_x = pad_peri[side]->x1 ;
		Psw[side].a_y = pad_peri[side]->y1 ;
		on = pad_peri[side]->on ;
		kw = ( SW_WORK * )( ( Uint32 )Psw + side * 60 ) ;
		if( Psw[side].new & KEY_LEVER ) sw = kw->new ;
		else {
			sw = 0 ;
			if( on & PDD_DGT_KU ) sw = KEY_UP ;
			if( on & PDD_DGT_KD ) sw |= KEY_DOWN ;
			if( on & PDD_DGT_KL ) sw |= KEY_LEFT ;
			if( on & PDD_DGT_KR ) sw |= KEY_RIGHT ;
			if( !sw ){
				x = kw->a_x ;
				y = kw->a_y ;
				if( x * x + y * y > 6400.0f ){
					ang = nlArcTan2( x, y ) ;
					dir = ( Uint16 )( ang + 0x1000 ) / 0x2000 & 7 ;
					sw |= lever_tbl[dir] ;
				}
			}
			sw |= Psw[side].new & ( KEY_BUTTON | KEY_START ) ;
			if( 0 ) sw |= kw->new & Psw[side].new ;	/* makes no code: without it the compiler keeps other values in registers */
		}
		if( on & PDD_DGT_ST ) sw |= KEY_START ;
		if( on & PDD_DGT_TX ) sw |= KEY_LP ;
		if( on & PDD_DGT_TY ) sw |= KEY_HP ;
		if( on & PDD_DGT_TL ) sw |= KEY_P3 ;
		if( on & PDD_DGT_TA ) sw |= KEY_LK ;
		if( on & PDD_DGT_TB ) sw |= KEY_HK ;
		if( on & PDD_DGT_TR ) sw |= KEY_K3 ;
		if( on & PDD_DGT_TZ ) sw |= KEY_P3 ;
		if( on & PDD_DGT_TC ) sw |= KEY_K3 ;
		if( 0 ) Psw[side].new = sw ;	/* makes no code: it turns the compiler's choice of registers */
		Psw[side].new = sw ;
	}
}

/*==============================================================*/
/*			The switches of the I/O boards: with one board		*/
/*			both sides are on it, with two each has its own		*/
/*==============================================================*/
static void jamma_read( void )
{
	char *in ;
	char *sw ;
	char *analog ;
	char *sw2 ;
	char *analog2 ;
	char c, hi, lo ;
	Uint16 sys, sys2 ;
	SW_WORK *kw ;

	in = ( char * )&nlaInput6149[5] ;
	kw = &board_sw ;
	c = *in ;
	kw->old = kw->new ;
	kw->new = ~( Uint8 )c & 0xff ;
	kw->on = ~kw->old & kw->new ;
	kw->off = kw->old & ~kw->new ;
	if( !jamma_cnt ) return ;
	sw = ( in = nlaJAMMAInput[0] ) + 512 ;
	sw += nlaJAMMAAcknowledgeIndex[1][NLA_JAMMA_COMMAND_SWITCH_READ] ;
	analog = sw ;
	analog += nlaJAMMAAcknowledgeIndex[1][NLA_JAMMA_COMMAND_ANALOG_READ] ;
	if( jamma_cnt == 1 ){
		if( *analog == NLA_JAMMA_REPORT_OK ){
			Psw[0].a_x = 0 ;
			Psw[0].a_y = 0 ;
			Psw[0].a_y ;
			Psw[1].a_x = 0 ;
			Psw[1].a_y = 0 ;
		}
		if( *sw == NLA_JAMMA_REPORT_OK ){
			sw ++ ;
			c = *sw ++ ;
			sys_sw.old = sys_sw.new ;
			sys_sw.new = ( Uint8 )c ;
			sys_sw.on = ~sys_sw.old & sys_sw.new ;
			sys_sw.off = sys_sw.old & ~sys_sw.new ;
			hi = *sw ++ ;
			lo = *sw ++ ;
			if( 0 ) hi = 0 ;	/* makes no code: it turns the compiler's choice of registers */
			Psw[0].old = Psw[0].new ;
			Psw[0].new = ( ( Uint16 )hi << 8 & 0xff00 ) + ( Uint8 )lo ;
			pad_read( 0 ) ;
			Psw[0].on = ~Psw[0].old & Psw[0].new ;
			Psw[0].off = Psw[0].old & ~Psw[0].new ;
			hi = *sw ++ ;
			lo = *sw ;
			Psw[1].old = Psw[1].new ;
			Psw[1].new = ( ( Uint16 )hi << 8 & 0xff00 ) + ( Uint8 )lo ;
			pad_read( 1 ) ;
			Psw[1].on = ~Psw[1].old & Psw[1].new ;
			Psw[1].off = Psw[1].old & ~Psw[1].new ;
		} else {
			sys_sw.old = sys_sw.new ;
			sys_sw.on = ~sys_sw.old & sys_sw.new ;
			sys_sw.off = sys_sw.old & ~sys_sw.new ;
			Psw[0].old = Psw[0].new ;
			Psw[0].on = ~Psw[0].old & Psw[0].new ;
			Psw[0].off = Psw[0].old & ~Psw[0].new ;
			Psw[1].old = Psw[1].new ;
			Psw[1].on = ~Psw[1].old & Psw[1].new ;
			Psw[1].off = Psw[1].old & ~Psw[1].new ;
		}
	} else {
		sw2 = in + 1024 ;
		sw2 += nlaJAMMAAcknowledgeIndex[2][NLA_JAMMA_COMMAND_SWITCH_READ] ;
		analog2 = sw2 ;
		analog2 += nlaJAMMAAcknowledgeIndex[2][NLA_JAMMA_COMMAND_ANALOG_READ] ;
		if( *analog2 == NLA_JAMMA_REPORT_OK ){
			Psw[0].a_x = 0 ;
			Psw[0].a_y = 0 ;
		}
		if( *sw2 == NLA_JAMMA_REPORT_OK ){
			sw2 ++ ;
			c = *sw2 ++ ;
			sys = ( Uint8 )c ;
			hi = *sw2 ++ ;
			lo = *sw2 ;
			Psw[0].old = Psw[0].new ;
			Psw[0].new = ( ( Uint16 )hi << 8 & 0xff00 ) + ( Uint8 )lo ;
			pad_read( 0 ) ;
			Psw[0].on = ~Psw[0].old & Psw[0].new ;
			Psw[0].off = Psw[0].old & ~Psw[0].new ;
		} else {
			sys = 0 ;
			Psw[0].old = Psw[0].new ;
			Psw[0].on = ~Psw[0].old & Psw[0].new ;
			Psw[0].off = Psw[0].old & ~Psw[0].new ;
		}
		if( *analog == NLA_JAMMA_REPORT_OK ){
			Psw[1].a_x = 0 ;
			Psw[1].a_y = 0 ;
		}
		if( *sw == NLA_JAMMA_REPORT_OK ){
			sw ++ ;
			c = *sw ++ ;
			sys2 = ( Uint8 )c ;
			hi = *sw ++ ;
			lo = *sw ;
			Psw[1].old = Psw[1].new ;
			Psw[1].new = ( ( Uint16 )hi << 8 & 0xff00 ) + ( Uint8 )lo ;
			pad_read( 1 ) ;
			Psw[1].on = ~Psw[1].old & Psw[1].new ;
			Psw[1].off = Psw[1].old & ~Psw[1].new ;
		} else {
			sys2 = 0 ;
			Psw[1].old = Psw[1].new ;
			Psw[1].on = ~Psw[1].old & Psw[1].new ;
			Psw[1].off = Psw[1].old & ~Psw[1].new ;
		}
		sys |= sys2 ;
		sys_sw.old = sys_sw.new ;
		sys_sw.new = sys ;
		sys_sw.on = ~sys_sw.old & sys_sw.new ;
		sys_sw.off = sys_sw.old & ~sys_sw.new ;
	}
}

#endif

/****************************************************************/
/*			A held key repeats: after 36 frames it is given		*/
/*			again every 6										*/
/****************************************************************/
void key_repeat( SW_WORK *kw )
{
	kw->repeat = 0 ;
	if( kw->old == kw->new ){
		kw->repeat_count ++ ;
		if( kw->repeat_count > 30 ){
			if( kw->repeat_count > 35 ){
				kw->repeat_count = 30 ;
				kw->repeat = kw->new ;
			}
		}
	} else kw->repeat_count = 0 ;
}

#ifdef TARGET_DC
/****************************************************************/
/*			Before the way out: a network game is given up		*/
/*			to 30 seconds to close								*/
/****************************************************************/
void exit_wait( void )
{
	NOT_CVS_WEST( int i ; )

	if( Sys->cs_mode_flag == HOME_NETWORK ){
#ifndef CVS1_WEST
		i = 1800 ;
		while( -- i ){
			if( net_exit_ck() ) i = 1 ;
			nlWaitVSync() ;
		}
#else
		nlWaitVSync() ;
#endif
	}
}

/****************************************************************/
/*			Shut the libraries down and go back to the			*/
/*			console's own menu									*/
/****************************************************************/
void system_exit( void )
{
	mdmClose( net_hn ) ;
	mdmFinish() ;
	syStartGlobalDestructor() ;
	if( adxt[0] != ( ADXT )-1 ) ADXT_Finish() ;
	if( adxt[1] != ( ADXT )-1 ) ADXT_Finish() ;
	if( adxt[2] != ( ADXT )-1 ) ADXT_Finish() ;
	if( adxf != ( ADXF )-1 ) ADXF_Finish() ;
	syCfgExit() ;
	gdFsFinish() ;
	pdExitPeripheral() ;
	pdKbdExit() ;
	nlExitSystem() ;
	syMallocFinish() ;
	syHwFinish() ;
	set_imask( 15 ) ;
	syBtExit() ;
}

/****************************************************************/
/*			Shut the libraries down (Sega's sg_dpldr calls it)	*/
/****************************************************************/
void sbExitSystem( void )
{
	mdmClose( net_hn ) ;
	mdmFinish() ;
	syStartGlobalDestructor() ;
	if( adxt[0] != ( ADXT )-1 ) ADXT_Finish() ;
	if( adxt[1] != ( ADXT )-1 ) ADXT_Finish() ;
	if( adxt[2] != ( ADXT )-1 ) ADXT_Finish() ;
	if( adxf != ( ADXF )-1 ) ADXF_Finish() ;
	syCfgExit() ;
	gdFsFinish() ;
	pdExitPeripheral() ;
	pdKbdExit() ;
	nlExitSystem() ;
	syMallocFinish() ;
	syHwFinish() ;
	set_imask( 15 ) ;
}

/****************************************************************/
/*			The vertical blank: count the frame, run the		*/
/*			stream players, read the pads and give the sides'	*/
/*			switches to the fighters							*/
/****************************************************************/
Sint32 VBlankInIrq( void )
{
	Sys->system_timer ++ ;
	OverIntFlag ++ ;
	if( SystemSleep ) SystemSleep -- ;
	if( isp_connect_flag ) isp_connect_timer ++ ;
	ADXT_ExecServer() ;
	pad_read() ;
	if( ( !net_play_flag || Sys->cs_mode_flag != HOME_NETWORK ) && !Sys->replay_status ) pl_sw_set() ;
	return 0 ;
}
#else
/*==============================================================*/
/*			The sides' switches for the frame, and the			*/
/*			fighters' from them									*/
/*==============================================================*/
static void pl_sw_set( void )
{
	Csw[0].new = Psw[0].new ;
	Csw[0].old = Psw[0].old ;
	Csw[0].on = Psw[0].on ;
	Csw[0].off = Psw[0].off ;
	Csw[0].repeat = Psw[0].repeat ;
	Csw[1].new = Psw[1].new ;
	Csw[1].old = Psw[1].old ;
	Csw[1].on = Psw[1].on ;
	Csw[1].off = Psw[1].off ;
	Csw[1].repeat = Psw[1].repeat ;
	player_work[0].pl_io_buff.new = Csw[0].new ;
	player_work[0].pl_io_buff.old = Csw[0].old ;
	player_work[0].pl_io_buff.on1 = player_work[0].pl_io_buff.on ;
	player_work[0].pl_io_buff.on = Csw[0].on ;
	player_work[0].pl_io_buff.off = Csw[0].off ;
	player_work[0].pl_io_buff.trg = player_work[0].pl_io_buff.new ^ player_work[0].pl_io_buff.old ;
	player_work[0].pl_io_repeat = Csw[0].repeat ;
	player_work[1].pl_io_buff.new = Csw[1].new ;
	player_work[1].pl_io_buff.old = Csw[1].old ;
	player_work[1].pl_io_buff.on1 = player_work[1].pl_io_buff.on ;
	player_work[1].pl_io_buff.on = Csw[1].on ;
	player_work[1].pl_io_buff.off = Csw[1].off ;
	player_work[1].pl_io_buff.trg = player_work[1].pl_io_buff.new ^ player_work[1].pl_io_buff.old ;
	player_work[1].pl_io_repeat = Csw[1].repeat ;
	pl_sw_buff_set( &player_work[0] ) ;
	pl_sw_buff_set( &player_work[1] ) ;
	pl_sp_buff_set( &player_work[0] ) ;
	pl_sp_buff_set( &player_work[1] ) ;
}

/*==============================================================*/
/*			A fighter's stick and buttons, left and right		*/
/*			turned when it faces left							*/
/*==============================================================*/
static void pl_sw_buff_set( PLAYER_WORK *w )
{
	w->pl_sw_buff.old = w->pl_sw_buff.new ;
	w->pl_sw_buff.on1 = w->pl_sw_buff.on ;
	w->pl_sw_repeat = w->pl_io_repeat ;
	if( w->chr_dir ){
		switch( w->pl_io_buff.new & KEY_LR ){
		case KEY_RIGHT :
			w->pl_sw_buff.new = w->pl_io_buff.new & ( Uint16 )~KEY_LR | KEY_LEFT ;
			break ;
		case KEY_LEFT :
			w->pl_sw_buff.new = w->pl_io_buff.new & ( Uint16 )~KEY_LR | KEY_RIGHT ;
			break ;
		default :
			w->pl_sw_buff.new = w->pl_io_buff.new ;
			break ;
		}
		switch( w->pl_io_buff.on & KEY_LR ){
		case KEY_RIGHT :
			w->pl_sw_buff.on = w->pl_io_buff.on & ( Uint16 )~KEY_LR | KEY_LEFT ;
			break ;
		case KEY_LEFT :
			w->pl_sw_buff.on = w->pl_io_buff.on & ( Uint16 )~KEY_LR | KEY_RIGHT ;
			break ;
		default :
			w->pl_sw_buff.on = w->pl_io_buff.on ;
			break ;
		}
		switch( w->pl_io_buff.off & KEY_LR ){
		case KEY_RIGHT :
			w->pl_sw_buff.off = w->pl_io_buff.off & ( Uint16 )~KEY_LR | KEY_LEFT ;
			break ;
		case KEY_LEFT :
			w->pl_sw_buff.off = w->pl_io_buff.off & ( Uint16 )~KEY_LR | KEY_RIGHT ;
			break ;
		default :
			w->pl_sw_buff.off = w->pl_io_buff.off ;
			break ;
		}
		w->pl_sw_buff.trg = w->pl_sw_buff.new ^ w->pl_sw_buff.old ;
	} else {
		w->pl_sw_buff.new = w->pl_io_buff.new ;
		w->pl_sw_buff.on = w->pl_io_buff.on ;
		w->pl_sw_buff.off = w->pl_io_buff.off ;
		w->pl_sw_buff.trg = w->pl_sw_buff.new ^ w->pl_sw_buff.old ;
	}
}

/*==============================================================*/
/*			The same for the special moves' commands, turned	*/
/*			while the opponent is on the fighter's left			*/
/*==============================================================*/
static void pl_sp_buff_set( PLAYER_WORK *w )
{
	w->pl_sp_buff.old = w->pl_sp_buff.new ;
	w->pl_sp_buff.on1 = w->pl_sp_buff.on ;
	if( w->pl_chr_dir ){
		switch( w->pl_io_buff.new & KEY_LR ){
		case KEY_RIGHT :
			w->pl_sp_buff.new = w->pl_io_buff.new & ( Uint16 )~KEY_LR | KEY_LEFT ;
			break ;
		case KEY_LEFT :
			w->pl_sp_buff.new = w->pl_io_buff.new & ( Uint16 )~KEY_LR | KEY_RIGHT ;
			break ;
		default :
			w->pl_sp_buff.new = w->pl_io_buff.new ;
			break ;
		}
		switch( w->pl_io_buff.on & KEY_LR ){
		case KEY_RIGHT :
			w->pl_sp_buff.on = w->pl_io_buff.on & ( Uint16 )~KEY_LR | KEY_LEFT ;
			break ;
		case KEY_LEFT :
			w->pl_sp_buff.on = w->pl_io_buff.on & ( Uint16 )~KEY_LR | KEY_RIGHT ;
			break ;
		default :
			w->pl_sp_buff.on = w->pl_io_buff.on ;
			break ;
		}
		switch( w->pl_io_buff.off & KEY_LR ){
		case KEY_RIGHT :
			w->pl_sp_buff.off = w->pl_io_buff.off & ( Uint16 )~KEY_LR | KEY_LEFT ;
			break ;
		case KEY_LEFT :
			w->pl_sp_buff.off = w->pl_io_buff.off & ( Uint16 )~KEY_LR | KEY_RIGHT ;
			break ;
		default :
			w->pl_sp_buff.off = w->pl_io_buff.off ;
			break ;
		}
		w->pl_sp_buff.trg = w->pl_sp_buff.new ^ w->pl_sp_buff.old ;
	} else {
		w->pl_sp_buff.new = w->pl_io_buff.new ;
		w->pl_sp_buff.on = w->pl_io_buff.on ;
		w->pl_sp_buff.off = w->pl_io_buff.off ;
		w->pl_sp_buff.trg = w->pl_sp_buff.new ^ w->pl_sp_buff.old ;
	}
}

/****************************************************************/
/*			The vertical blank: count the frame and read the	*/
/*			controls											*/
/****************************************************************/
Sint32 VBlankInIrq( void )
{
	Sys->system_timer ++ ;
	OverIntFlag ++ ;
	if( SystemSleep ) SystemSleep -- ;
	CVS( nlaPutLED( Sys->system_timer ) ; )
	if( !rom_dma_flag ) pdExecPeripheralServer() ;
	jamma_read() ;
	pl_sw_set() ;
	return 0 ;
}

#endif

#ifdef TARGET_DC
/****************************************************************/
/*			Set the system up: the hardware, the libraries,		*/
/*			the screen for the cable, the controls, the disc,	*/
/*			the console's settings and clock, the interrupts,	*/
/*			the sound, the card, the stream players and the		*/
/*			files kept in memory								*/
/****************************************************************/
void system_init( void )
{
	Float work[129] ;
	int i ;
	Sint32 ret ;

	set_imask( 14 ) ;
	nlSetIntrStack( _ISTACK_END ) ;
	syHwInit() ;
	syMallocInit( HEAP_ADRS, 0x4800 ) ;
	switch( syCblCheck() ){
	case SYE_CBL_VGA :
		nlInitLibraryDC( 0, 0x80, 1 ) ;
		break ;
	case SYE_CBL_NTSC :
		nlInitLibraryDC( 9, 0x80, 1 ) ;
		break ;
	case SYE_CBL_PAL :
		nlInitLibraryDC( VER_JPDC( 19, 9 ), 0x80, 1 ) ;
		break ;
	}
	nlSysSetTextureSize( 0x100000 ) ;
	set_imask( 14 ) ;
	syHwInit2() ;
	pdInitPeripheral( 0, peri_recv_buff, peri_send_buff ) ;
	pdKbdInit() ;
	set_imask( 0 ) ;
	nlSysMetricsInit() ;
	syStartGlobalConstructor() ;
	nlSysUseLatency2V() ;
	nlSysSetDirectListTypeLatency2V( 0 ) ;
	nlSysSetVertexBufferBaseAddress( VERTEX_BUFF_ADRS ) ;
	nlSysCreatePunchBuffer( 0x10000 ) ;
	nlCreateVertexBuffer( 0, 0x4000, 0x24000, 0x4000 ) ;
	nlInitPrint() ;
	nlPrnIndentOn() ;
	nlSetBackColor( 0, 0, 0 ) ;
	nlSetBorderColor( 0 ) ;
	nlInitCommonTexture( common_tex_work, 0xc00, 0x1000 ) ;
	nlInitSprite( sprite_work, 0xc00, 0x1000 ) ;
	nlInitPalette( palette_work, 64 ) ;
	nlSpriteSetImaginaryScreenSize( 640.0f, 480.0f ) ;
	nlPaletteDirectMode( 1 ) ;
	nlSetPaletteMode( 0 ) ;
	nlInitMatrix( ( MATRIX * )matrix_stack, 64 ) ;
	nlMatrixMode( 3 ) ;
	nlUnitMatrix() ;
	nlPerspective( 0x1d28, 1.3333334f, 0.3f, 12000.0f ) ;
	nlMatrixMode( 1 ) ;
	for( i = 0 ; i < 129 ; i ++ ) work[i] = 0.0f ;
	nlFogTableColor( 0x101010 ) ;
	nlFogDensity( 0xff09 ) ;
	adxt[0] = ( ADXT )-1 ;
	adxt[1] = ( ADXT )-1 ;
	adxt[2] = ( ADXT )-1 ;
	adxf = ( ADXF )-1 ;
	ADXT_Init() ;
	for( i = 0x100 ; i > 0 ; i -- ){
		ret = gdFsInit( 8, gdfs_work, 0x400, gdfs_dirbuf ) ;
		if( ret == GDD_ERR_TRAYOPEND || ret == GDD_ERR_UNITATTENT ) system_exit() ;
		else if( ret == GDD_ERR_OK ) break ;
	}
	if( !i ) system_exit() ;
	gdFsEntryErrFuncAll( gd_err_func, NULL ) ;
	gdFsEntryErrFuncAll( gd_err_func, NULL ) ;
	cfg_work = CFG_WORK_ADRS ;
	syCfgInit( cfg_work ) ;
	syRtcInit() ;
	nlObjPutInit() ;
	nlObjPutInitTexture() ;
	nlObjPutMvSetIntensity( 0xff ) ;
	nlObjPutMvSetMode( 2 ) ;
	nlDispStripInit() ;
	nlInitInterruptDC() ;
	nlSetIntrFunction( 1, VBlankInIrq ) ;
	nlSetIntrFunction( 0, vblank_func ) ;
	nlLightInit() ;
	nlLightMode( 0 ) ;
	nlLightSwitch( 0, 1 ) ;
	file_load( 0, SND_DRIVER_ADRS, 1 ) ;
	sound_dummy( SND_DRIVER_ADRS ) ;
	nlsndInit( SND_DRIVER_ADRS, 0 ) ;
	com_sound_load( 0 ) ;
	sound_init() ;
	vms_init() ;
	CVS_DC( ngp_link_init() ; )
	option_conf_set( 0 ) ;
	quick_msg_init() ;
	adxt[0] = NULL ;
	adxt[1] = NULL ;
	adxt[2] = NULL ;
	nlsndStreamInit( 3, 1, 0 ) ;
	if( adxt[0] = ADXT_Create( 1, adxt_work0, 0x23084 ) ) ADXT_SetAutoRcvr( adxt[0], 1 ) ;
	if( adxt[1] = ADXT_Create( 1, adxt_work1, 0x23084 ) ) ADXT_SetAutoRcvr( adxt[1], 1 ) ;
	if( adxt[2] = ADXT_Create( 2, adxt_work2, 0x458c4 ) ) ADXT_SetAutoRcvr( adxt[2], 1 ) ;
	file_load_reloc( FILE_FONT, SYS_FONT_ADRS ) ;
	file_load_reloc( FILE_DEBUG, SYS_SPR_ADRS ) ;
	file_load( VER_WEST( FILE_SPR_LEV, FILE_SPR_LVU ), LEV_SPR_ADRS, 1 ) ;
	file_load( FILE_DC22TEX, JOIN_TEX_ADRS, 1 ) ;
	file_load( FILE_DC22POL, JOIN_OBJ_ADRS, 1 ) ;
	obj_file_reloc( JOIN_OBJ_ADRS, JOIN_TEX_ADRS ) ;
	file_load_reloc( FILE_SPR_NLD, JOIN_SPR_ADRS ) ;
	NOT_CVS_WEST( net_info_init() ; )
	com_data_init() ;
	memset( &load_w, 0, sizeof( LOAD_CTRL ) ) ;
	CVS_DC( disc_err0 = 1 ; disc_err1 = 1 ; disc_err2 = 1 ; disc_err3 = 1 ; )	/* until System_Init checks the disc */
}

/****************************************************************/
/*			The reset keys (the four attack buttons held,		*/
/*			START pressed) or the network's: in the attract		*/
/*			(game 0) ask for the way out, in a game (1) go		*/
/*			back to the attract									*/
/****************************************************************/
int CS_SoftResetCheck( int game )
{
	int ret ;
	NOT_CVS_WEST( int i ; )
	int side ;

	ret = 0 ;
	if( net_exit_flag ) goto end ;
	if( vms_work.task_flag == 1 ) goto end ;
	CVS_DC( if( ngp_busy ) goto end ; )
	for( side = 0 ; side < 2 ; side ++ ){
		if( Sys->cs_mode_flag == HOME_NETWORK && net_play_flag ){
			if( Sys->cs_player_flag != 1 << side ) continue ;
		}
		if( ( ( Psw[side].new & KEY_ATCK ) == KEY_ATCK && ( Psw[side].on & KEY_START ) ) NOT_CVS_DC( || kbd_reset_ck() ) ){
			ret = 1 ;
			switch( game ){
			case 0 :
				CS_ResetReq = 1 ;
				break ;
			case 1 :
#ifdef CVS1_WEST
				CS_SoftReset( 1 ) ;
#else
				if( Sys->cs_mode_flag != HOME_NETWORK ) CS_SoftReset( 1 ) ;
				else {
					CS_SoftReset( 1 ) ;
					SystemSleep = 0 ;
					i = 1800 ;		/* half a minute for the network to let go */
					while( -- i ){
						if( net_exit_ck() ){
							SystemSleep = 30 ;
							SysTransReset() ;
							goto end ;
						}
						nlWaitVSync() ;
					}
					system_exit() ;
				}
#endif
				break ;
			}
		}
	}
end:
	net_exit_flag = 0 ;
	return ret ;
}

/****************************************************************/
/*			Back to the attract: the tasks, the screen, the		*/
/*			loading, the sound and the pads' shaking stop		*/
/****************************************************************/
void CS_SoftReset( int trans )
{
	SystemSleep = 30 ;
	Sys->game_status = PLAY_DEMO ;
	Sys->r_no_0 = 1 ;
	Sys->r_no_1 = 0 ;
	Sys->r_no_2 = 0 ;
	Sys->r_no_3 = 0 ;
	Sys->r_no_4 = 0 ;
	Sys->r_no_5 = 0 ;
	Sys->r_no_6 = 0 ;
	Sys->r_no_7 = 0 ;
	Sys->attract_step = 6 ;
	PRO( Sys->cs_mode_flag = 0 ; )
	PRO( net_kbd.key = 0 ; )
	vms_work.add_points[0] = 0 ;
	SysTransReset() ;
	work_init() ;
	net_exit_step = 0 ;
	screen_stop_flag = 1 ;
	sprite_keep_flag = 1 ;
	mode_file_flag = 0 ;
	here_busy_flag = 0 ;
	back_color_tbl_set( 15 ) ;
	if( trans != 2 ) AdjustScreen() ;
	sound_stop_all() ;
	sound_all_off() ;
	sound_unlock() ;
	Vib_stop() ;
	NOT_CVS_JP( msg_step = 0 ; )
	PRO( vms_work.save_step = 0 ; )
}

/****************************************************************/
/*			The options to the settings; mode 0 takes the		*/
/*			sound from the console's settings, 2 gives it to	*/
/*			them												*/
/****************************************************************/
void option_conf_set( int mode )
{
	Sint32 snd ;

	conf_difficulty = CS_Option_Work.nando ;
	conf_timer_type = 3 - CS_Option_Work.timer_level ;
	conf_damage_level = CS_Option_Work.damage_level ;
	conf_speed_fix = CS_Option_Work.turbo_mode ;
	PRO( conf_turbo_level = CS_Option_Work.turbo_level ; )
	if( !mode ){
		syCfgGetSoundMode( &snd ) ;
		CS_Option_Work.sound_type = snd ^ 1 ;
	} else if( mode == 2 ) syCfgSetSoundMode( CS_Option_Work.sound_type ? 0 : 1 ) ;
	conf_stereo = CS_Option_Work.sound_type ;
	if( CS_Option_Work.sound_type ) stereo_set() ;
	else mono_set() ;
	CS_ConfigSet() ;
}

/****************************************************************/
/*			The settings copied into Sys						*/
/****************************************************************/
void CS_ConfigSet( void )
{
	Sys->stereo = conf_stereo ;
	Sys->demo_sound = 1 ;
	Sys->cont_enable = 1 ;
	Sys->voice_type = 0 ;
	Sys->renda_level = conf_difficulty ;
	Sys->time_speed = 1 ;
	Sys->damage_level = conf_damage_level ;
	Sys->vms_mode = 0 ;
	Sys->vm_write = 0 ;
	Sys->speed_fix = conf_speed_fix ;
	PRO( Sys->turbo_level = conf_turbo_level ; )
	Sys->event_flag = 0 ;
	Sys->no_challenge_flag = 0 ;
	Sys->round_time_no = conf_timer_type ;
}

/*==============================================================*/
/*			The sides' switches for the frame (the training's	*/
/*			dummy gets its own), and the fighters' from them	*/
/*==============================================================*/
void pl_sw_set( void )
{
	int side ;
	Uint16 sw ;

	Csw[0].repeat = Psw[0].repeat ;
	Csw[1].repeat = Psw[1].repeat ;
	if( CS_Train_Work.dummy_side > 0 ){
		side = 2 - CS_Train_Work.dummy_side ;
		switch( CS_Train_Work.dummy_act ){
		case 0 :
			sw = 0 ;
			break ;
		case 1 :
			sw = KEY_DOWN ;
			break ;
		case 2 :
			sw = KEY_UP ;
			break ;
		}
		Csw[side].old = Csw[side].new ;
		Csw[side].new = sw ;
		Csw[side].on = ~Csw[side].old & Csw[side].new ;
		Csw[side].off = Csw[side].old & ~Csw[side].new ;
		sw_data_conv_sub( CS_Train_Work.dummy_side - 1 ) ;
	} else {
		sw_data_conv_sub( 0 ) ;
		sw_data_conv_sub( 1 ) ;
	}
	if( Sys->replay_status == REPLAY_PLAY || Sys->replay_status == REPLAY_NET_PLAY ) Replay_play_main() ;
	else if( Sys->replay_fight || Sys->replay_status != REPLAY_END ){
		player_work[0].pl_io_buff.new = Csw[0].new ;
		player_work[0].pl_io_buff.old = Csw[0].old ;
		player_work[0].pl_io_buff.on1 = player_work[0].pl_io_buff.on ;
		player_work[0].pl_io_buff.on = Csw[0].on ;
		player_work[0].pl_io_buff.off = Csw[0].off ;
		player_work[0].pl_io_buff.trg = player_work[0].pl_io_buff.new ^ player_work[0].pl_io_buff.old ;
		player_work[0].pl_io_repeat = Csw[0].repeat ;
		player_work[1].pl_io_buff.new = Csw[1].new ;
		player_work[1].pl_io_buff.old = Csw[1].old ;
		player_work[1].pl_io_buff.on1 = player_work[1].pl_io_buff.on ;
		player_work[1].pl_io_buff.on = Csw[1].on ;
		player_work[1].pl_io_buff.off = Csw[1].off ;
		player_work[1].pl_io_buff.trg = player_work[1].pl_io_buff.new ^ player_work[1].pl_io_buff.old ;
		player_work[1].pl_io_repeat = Csw[1].repeat ;
	}
	Replay_record_main() ;
	pl_sw_buff_set( &player_work[0] ) ;
	pl_sw_buff_set( &player_work[1] ) ;
	pl_sp_buff_set( &player_work[0] ) ;
	pl_sp_buff_set( &player_work[1] ) ;
}

/*==============================================================*/
/*			A fighter's stick and buttons, left and right		*/
/*			turned when it faces left							*/
/*==============================================================*/
static void pl_sw_buff_set( PLAYER_WORK *w )
{
	w->pl_sw_buff.old = w->pl_sw_buff.new ;
	w->pl_sw_repeat = w->pl_io_repeat ;
	if( w->chr_dir ){
		switch( w->pl_io_buff.new & KEY_LR ){
		case KEY_RIGHT :
			w->pl_sw_buff.new = w->pl_io_buff.new & ( Uint16 )~KEY_LR | KEY_LEFT ;
			break ;
		case KEY_LEFT :
			w->pl_sw_buff.new = w->pl_io_buff.new & ( Uint16 )~KEY_LR | KEY_RIGHT ;
			break ;
		default :
			w->pl_sw_buff.new = w->pl_io_buff.new ;
			break ;
		}
		switch( w->pl_io_buff.on & KEY_LR ){
		case KEY_RIGHT :
			w->pl_sw_buff.on = w->pl_io_buff.on & ( Uint16 )~KEY_LR | KEY_LEFT ;
			break ;
		case KEY_LEFT :
			w->pl_sw_buff.on = w->pl_io_buff.on & ( Uint16 )~KEY_LR | KEY_RIGHT ;
			break ;
		default :
			w->pl_sw_buff.on = w->pl_io_buff.on ;
			break ;
		}
		switch( w->pl_io_buff.off & KEY_LR ){
		case KEY_RIGHT :
			w->pl_sw_buff.off = w->pl_io_buff.off & ( Uint16 )~KEY_LR | KEY_LEFT ;
			break ;
		case KEY_LEFT :
			w->pl_sw_buff.off = w->pl_io_buff.off & ( Uint16 )~KEY_LR | KEY_RIGHT ;
			break ;
		default :
			w->pl_sw_buff.off = w->pl_io_buff.off ;
			break ;
		}
		w->pl_sw_buff.trg = w->pl_sw_buff.new ^ w->pl_sw_buff.old ;
	} else {
		w->pl_sw_buff.new = w->pl_io_buff.new ;
		w->pl_sw_buff.on = w->pl_io_buff.on ;
		w->pl_sw_buff.off = w->pl_io_buff.off ;
		w->pl_sw_buff.trg = w->pl_sw_buff.new ^ w->pl_sw_buff.old ;
	}
}

/*==============================================================*/
/*			The same for the special moves' commands, turned	*/
/*			while the opponent is on the fighter's left			*/
/*==============================================================*/
static void pl_sp_buff_set( PLAYER_WORK *w )
{
	w->pl_sp_buff.old = w->pl_sp_buff.new ;
	if( w->pl_chr_dir ){
		switch( w->pl_io_buff.new & KEY_LR ){
		case KEY_RIGHT :
			w->pl_sp_buff.new = w->pl_io_buff.new & ( Uint16 )~KEY_LR | KEY_LEFT ;
			break ;
		case KEY_LEFT :
			w->pl_sp_buff.new = w->pl_io_buff.new & ( Uint16 )~KEY_LR | KEY_RIGHT ;
			break ;
		default :
			w->pl_sp_buff.new = w->pl_io_buff.new ;
			break ;
		}
		switch( w->pl_io_buff.on & KEY_LR ){
		case KEY_RIGHT :
			w->pl_sp_buff.on = w->pl_io_buff.on & ( Uint16 )~KEY_LR | KEY_LEFT ;
			break ;
		case KEY_LEFT :
			w->pl_sp_buff.on = w->pl_io_buff.on & ( Uint16 )~KEY_LR | KEY_RIGHT ;
			break ;
		default :
			w->pl_sp_buff.on = w->pl_io_buff.on ;
			break ;
		}
		switch( w->pl_io_buff.off & KEY_LR ){
		case KEY_RIGHT :
			w->pl_sp_buff.off = w->pl_io_buff.off & ( Uint16 )~KEY_LR | KEY_LEFT ;
			break ;
		case KEY_LEFT :
			w->pl_sp_buff.off = w->pl_io_buff.off & ( Uint16 )~KEY_LR | KEY_RIGHT ;
			break ;
		default :
			w->pl_sp_buff.off = w->pl_io_buff.off ;
			break ;
		}
		w->pl_sp_buff.trg = w->pl_sp_buff.new ^ w->pl_sp_buff.old ;
	} else {
		w->pl_sp_buff.new = w->pl_io_buff.new ;
		w->pl_sp_buff.on = w->pl_io_buff.on ;
		w->pl_sp_buff.off = w->pl_io_buff.off ;
		w->pl_sp_buff.trg = w->pl_sp_buff.new ^ w->pl_sp_buff.old ;
	}
}

/*==============================================================*/
/*			The side's pad (or in a network game, the keys		*/
/*			received) turned into the game's keys by its key	*/
/*			config, with the newly pressed and released			*/
/*==============================================================*/
static void sw_data_conv_sub( int id )
{
	KEY_CONF *conf ;
	Uint16 wk, cid ;
	int ctr ;

	for( ctr = 0 ; ctr < 6 ; ctr ++ ){
		if( net_play_flag && Sys->cs_mode_flag == HOME_NETWORK ) key_bit[id][ctr] = net_game_sw[id].new & key_bit_tbl[ctr] ;
		else key_bit[id][ctr] = Psw[id].new & key_bit_tbl[ctr] ;
	}
	wk = 0 ;
	if( net_play_flag && Sys->cs_mode_flag == HOME_NETWORK ){
		if( !( SEL_PLAYER & 1 << id ) ) conf = &CS_net_vsconf->key ;
		else conf = &CS_Option_Work.key_conf[Sys->cs_player_flag - 1] ;
	} else conf = &CS_Option_Work.key_conf[id] ;
	for( ctr = 0 ; ctr < 6 ; ctr ++ ){
		if( key_bit[id][ctr] ){
			cid = conf->key[ctr] ;
			wk |= key_conf_tbl[cid] ;
		}
	}
	Csw[id].old = Csw[id].new ;
	if( net_play_flag && Sys->cs_mode_flag == HOME_NETWORK ) Csw[id].new = wk | ( net_game_sw[id].new & ( KEY_START | KEY_LEVER ) ) ;
	else Csw[id].new = wk | ( Psw[id].new & ( KEY_START | KEY_LEVER ) ) ;
	Csw[id].on = ~Csw[id].old & Csw[id].new ;
	Csw[id].off = Csw[id].old & ~Csw[id].new ;
}

/*==============================================================*/
/*			A disc error: an opened door or a changed disc		*/
/*			asks for the way out								*/
/*==============================================================*/
static void gd_err_func( void *obj, Sint32 err )
{
	if( err == GDD_ERR_TRAYOPEND || err == GDD_ERR_UNITATTENT ) CS_ResetReq = 1 ;
}

/****************************************************************/
/*			Each frame, ask the drive for its state or read		*/
/*			the answer: an open door or no disc asks for the	*/
/*			way out												*/
/****************************************************************/
void gd_door_ck( void )
{
	Sint32 ret ;

	if( !gd_drv_req ){
		ret = gdFsReqDrvStat() ;
		if( ret == GDD_ERR_OK ) gd_drv_req = 1 ;
		if( ret == GDD_ERR_TRAYOPEND || ret == GDD_ERR_UNITATTENT ) CS_ResetReq = 1 ;
	} else {
		gd_sys_hn = gdFsGetSysHn() ;
		ret = gdFsGetStat( gd_sys_hn ) ;
		if( ret != GDD_STAT_BUSY ) gd_drv_req = 0 ;
		ret = gdFsGetDrvStat() ;
		if( ret == GDD_DRVSTAT_OPEN || ret == GDD_DRVSTAT_NODISC ) CS_ResetReq = 1 ;
	}
}

/*==============================================================*/
/*			Read a file from the disc, again until it is read;	*/
/*			an open door or a read error asks for the way out;	*/
/*			returns its sectors, or -1							*/
/*==============================================================*/
static Sint32 file_read( const FILE_DATA *file, void *adrs )
{
	Sint32 nsct ;
	Sint32 time ;
	int i ;
	Sint32 ret ;

retry :
	for( ; ; ){		/* a once-through block */
		gd_drv_req = 1 ;
		if( 0 ) gd_drv_req = 1 ;	/* makes no code: it turns the order the compiler works in */
		adxf = ADXF_Open( file->name, NULL ) ;
		if( !adxf ) return -1 ;
		nsct = ( file->size + 0x7ff ) / 0x800 ;
		ADXF_ReadNw32( adxf, nsct, adrs ) ;
		time = i = 0 ;
		do {
			while( i ++ < 1 ) ;
			i = 0 ;
			time = time + 1 ;
			gd_drv_req = 0 ;
			ret = gdFsReqDrvStat() ;
			if( ret == GDD_ERR_TRAYOPEND || ret == GDD_ERR_UNITATTENT ) goto err ;
			if( ( ret = ADXF_GetStat( adxf ) ) == ADXF_STAT_READEND ) goto end ;
			if( ret == ADXF_STAT_ERROR ){
				ADXF_Stop( adxf ) ;
				ADXF_Close( adxf ) ;
				if( 0 ) ADXF_Close( adxf ) ;	/* makes no code: it turns the order the compiler works in */
				if( 0 ) ADXF_Close( adxf ) ;	/* makes no code: it turns the order the compiler works in */
				adxf = NULL ;
				goto err ;
			}
		} while( ret && time <= 18000000 ) ;
		ADXF_Close( adxf ) ;
		adxf = NULL ;
		break ;
	}
	goto retry ;
end:
	ADXF_Close( adxf ) ;
	return nsct ;
err:
	Vib_stop() ;
	nlWaitVSync() ;
	CS_ResetReq = 2 ;
	exit_wait() ;
	system_exit() ;
	return -1 ;
}
#else
/****************************************************************/
/*			The start-up: the hardware, the libraries, the		*/
/*			screen, the I/O boards, the backup data, the		*/
/*			sound and the data kept in memory; a bad backup		*/
/*			or boot ROM stops here; test is set when the test	*/
/*			menu is wanted										*/
/****************************************************************/
void system_init( int test )
{
	Float work[129] ;
	int i ;
	int backup_err, eeprom_err ;

	set_imask( 14 ) ;
	syHwInit_NAOMI() ;
	nlaGetBootFlag() ;
	sys_flag = nlaGetSystemFlag() ;
	if( sys_flag->DisplayMode == NLA_DISPLAY_31K ) nlInitLibrary( 0, 0x80, 1 ) ;
	else nlInitLibrary( 9, 0x80, 1 ) ;
	nlSysSetTextureSize( 0x300000 ) ;
	set_imask( 14 ) ;
	syHwInit2() ;
	set_imask( 0 ) ;
	nlSysMetricsInit() ;
	nlSysUseLatency2V() ;
	nlSysSetDirectListTypeLatency2V( 0 ) ;
	nlSysSetVertexBufferBaseAddress( VERTEX_BUFF_ADRS ) ;
	nlSysCreatePunchBuffer( 0x10000 ) ;
	nlCreateVertexBuffer( 0, 0x4000, 0x24000, 0x4000 ) ;
	nlSysSetTimeOutCount( 10, 0 ) ;
	nlInitFont( print_font ) ;
	nlInitPrint() ;
	nlPrnIndentOn() ;
	nlSetBackColor( 0, 0, 0 ) ;
	nlSetBorderColor( 0 ) ;
	nlInitCommonTexture( common_tex_work, 0xc00, 0x1000 ) ;
	nlInitSprite( sprite_work, 0xc00, 0x1000 ) ;
	nlInitPalette( palette_work, 64 ) ;
	nlSpriteSetImaginaryScreenSize( 640.0f, 480.0f ) ;
	nlPaletteDirectMode( 1 ) ;
	nlSetPaletteMode( 0 ) ;
	nlInitMatrix( ( MATRIX * )matrix_stack, 64 ) ;
	nlMatrixMode( 3 ) ;
	nlUnitMatrix() ;
	nlPerspective( 0x1d28, 1.3333334f, 0.3f, 12000.0f ) ;
	nlMatrixMode( 1 ) ;
	for( i = 0 ; i < 129 ; i ++ ) work[i] = 0.0f ;
	nlFogTableColor( 0x101010 ) ;
	nlFogDensity( 0xff09 ) ;
	nlSetFontSize( 16, 16 ) ;
	if( !test ){
		nlLocate( 12, 14 ) ;
		nlPrintf( "LOADING GAME NOW...\n" ) ;
	} else {
		nlLocate( 8, 10 ) ;
		nlPrintf( "LOADING GAME TEST NOW...\n" ) ;
	}
	nlWaitVSync() ;
	i = 2000000 ;
	while( i -- ) ;
	nlSetFontSize( 8, 8 ) ;
	set_imask( 14 ) ;
	pdInitPeripheral( 0, peri_recv_buff, peri_send_buff ) ;
	nlaInitSystem() ;
	nlaJAMMAInit() ;
	nlaJAMMACreditInit() ;
	jamma_cnt = nlaJAMMANodes ;
	if( !jamma_cnt ) jamma_err = 1 ;
	else {
		jamma_err = 0 ;
		nlaJAMMASetPrimaryNode( 1 ) ;
#ifdef CVS1
		if( nlaJAMMAInfo[1].Switch[0] < 2 || nlaJAMMAInfo[1].Switch[1] < 10 || nlaJAMMAInfo[1].Coin < 2 ) jamma_err = 2 ;
		if( jamma_cnt == 2 ){
			if( nlaJAMMAInfo[2].Switch[0] < 2 || nlaJAMMAInfo[2].Switch[1] < 10 || nlaJAMMAInfo[2].Coin < 2 ) jamma_err = 2 ;
		}
#else
		if( jamma_cnt >= 2 ){
			if( nlaJAMMAInfo[1].Switch[0] < 1 || nlaJAMMAInfo[1].Switch[1] < 10 || nlaJAMMAInfo[1].Coin < 2 ) jamma_err = 2 ;
			if( nlaJAMMAInfo[2].Switch[0] < 2 || nlaJAMMAInfo[2].Switch[1] < 10 || nlaJAMMAInfo[2].Coin < 2 ) jamma_err = 2 ;
		} else if( nlaJAMMAInfo[1].Switch[0] < 2 || nlaJAMMAInfo[1].Switch[1] < 10 || nlaJAMMAInfo[1].Coin < 2 ) jamma_err = 2 ;
#endif
	}
	set_imask( 0 ) ;
	if( test ) nlaInTestMode() ;
	nlaROMTypeSet( 1, 0 ) ;
	credit_conf = nlaGetCreditConf() ;
	nlaGetCreditData( &credit_info ) ;
	backup_err = backup_init() ;
	eeprom_err = sys_set_load() ;
	if( backup_err || eeprom_err ){
		nlSetFontSize( 16, 16 ) ;
		nlLocate( 2, 16 ) ;
		if( backup_err && eeprom_err ) nlPrintf( "BACKUP RAM AND EEPROM ERROR.\n" ) ;
		else if( backup_err ) nlPrintf( "BACKUP RAM ERROR.\n" ) ;
		else nlPrintf( "EEPROM ERROR.\n" ) ;
		nlWaitVSync() ;
		i = 2000000 ;
		while( i -- ) ;
		while( 1 ) ;
	}
	nlSetFontSize( 16, 16 ) ;
	if( !nlaCheckReleaseBootROM() ){
		nlLocate( 16, 14 ) ;
		nlPrintf( "WARNNING !!\n" ) ;
		nlLocate( 2, 16 ) ;
		nlPrintf( "THIS BOOT ROM IS NOT A REGULAR ROM.\n" ) ;
		nlWaitVSync() ;
		i = 2000000 ;
		while( i -- ) ;
		while( 1 ) ;
	}
#ifndef CVS1
	nlDispStripInit() ;
	nlInitInterrupt() ;
	nlSetIntrFunction( 1, VBlankInIrq ) ;
	nlSetIntrFunction( 0, vblank_func ) ;
	i = 2000000 ;
	while( i -- ) ;
#endif
	file_load( 0, SND_DRIVER_ADRS, 1 ) ;
	sound_dummy( SND_DRIVER_ADRS ) ;
	PRO( set_imask( 14 ) ; )
	nlsndInit( SND_DRIVER_ADRS, 0x200 ) ;
	PRO( set_imask( 0 ) ; )
	PRO( rom_dma_flag = 1 ; )
	com_sound_load( 0 ) ;
	PRO( rom_dma_flag = 0 ; )
	sound_init() ;
	if( conf_stereo ) stereo_set() ;
	else mono_set() ;
	vms_init() ;
	vms_open_set() ;
	nlObjPutInit() ;
	nlObjPutInitTexture() ;
	nlObjPutMvSetIntensity( 0xff ) ;
	nlObjPutMvSetMode( 2 ) ;
	CVS( nlDispStripInit() ; )
	nlLightInit() ;
	nlLightMode( 0 ) ;
	nlLightSwitch( 0, 1 ) ;
	nlObjPutMvInit( 0x80 ) ;
	nlObjPutMvSetMode( 1 ) ;
	rom_dma_flag = 1 ;
	cache_inv( CHAR_LZ_ADRS, CHAR_LZ_SIZE ) ;
	nlaReadROMDMA( 0x240000, ( char * )CHAR_LZ_ADRS, CHAR_LZ_SIZE, 0 ) ;
	cache_purge( CHAR_LZ_ADRS, CHAR_LZ_SIZE ) ;
	country_data_load() ;
	file_load_reloc( FILE_FONT, SYS_FONT_ADRS ) ;
	file_load_reloc( FILE_DEBUG, SYS_SPR_ADRS ) ;
	file_set( SCENE_COMMON ) ;
	com_data_init() ;
	rom_dma_flag = 0 ;
#ifdef CVS1
	nlInitInterrupt() ;
	nlSetIntrFunction( 1, VBlankInIrq ) ;
	nlSetIntrFunction( 0, vblank_func ) ;
#endif
	load_speed_set() ;
}

/****************************************************************/
/*			The test button: start the test menu's task			*/
/****************************************************************/
int test_sw_ck( void )
{
	int ret = 0 ;

	if( ( sys_sw.new & SYS_SW_TEST ) || ( board_sw.new & BOARD_SW_TEST ) ){
		SystemSleep = 3 ;
		Sys->game_status = PLAY_TEST ;
		Sys->r_no_0 = 3 ;
		Sys->r_no_1 = 0 ;
		Sys->r_no_2 = 0 ;
		Sys->r_no_3 = 0 ;
		Sys->r_no_4 = 0 ;
		Sys->r_no_5 = 0 ;
		Sys->r_no_6 = 0 ;
		ret = 1 ;
	}
	return ret ;
}

/****************************************************************/
/*			Go to the boot ROM's test menu						*/
/****************************************************************/
void test_mode_jump( void )
{
	volatile int i ;

	nlSetFontSize( 16, 16 ) ;
	nlLocate( 8, 10 ) ;
	nlPrintColor( -1 ) ;
	nlSetBackColor( 0, 0, 0 ) ;
	nlPrintf( "LOADING TEST MODE NOW...\n" ) ;
	nlWaitVSync() ;
	nlWaitVSync() ;
	nlInitInterrupt() ;
	nlSetIntrFunction( 1, NULL ) ;
	i = 16500000 ;
	while( i -- ) ;
	nlaJumpTestMode() ;
}

/****************************************************************/
/* both start buttons and the first side's light punch held with the service switch clears the
   book-keeping */
void book_clear_ck( void )
{
	if( ( Psw[0].new & KEY_START ) && ( Psw[1].new & KEY_START )
	 && ( Psw[0].new & KEY_LP ) && ( board_sw.new & BOARD_SW_SERVICE ) ){
		book.coin_all = 0 ;
		book.service_all = 0 ;
		book.play_all = 0 ;
		book.coin = 0 ;
		book.service = 0 ;
		book.play = 0 ;
		book.play_time = 0 ;
		book_save = 1 ;
	}
}

/****************************************************************/
void book_count_clear( void )
{
	book.coin = 0 ;
	book.service = 0 ;
	book.play = 0 ;
	book.play_time = 0 ;
	book_save = 1 ;
}

/****************************************************************/
/*			Count a game played									*/
/****************************************************************/
void book_play_add( void )
{
	book.play ++ ;
	book.play_all ++ ;
	book_save = 1 ;
}

/****************************************************************/
/*			Count the coins and service credits put in since	*/
/*			the last frame, and save the book-keeping			*/
/****************************************************************/
void book_coin_ck( void )
{
	NLA_BACKUP_BANK bank ;

	nlaGetBackupData( &bank ) ;
	if( coin_old != bank.credit.TotalCoin ){
		book.coin += bank.credit.TotalCoin - coin_old ;
		book.coin_all += bank.credit.TotalCoin - coin_old ;
		coin_old = bank.credit.TotalCoin ;
		book_save = 1 ;
	}
	if( service_old != bank.credit.ServiceCredit ){
		book.service += bank.credit.ServiceCredit - service_old ;
		book.service_all += bank.credit.ServiceCredit - service_old ;
		service_old = bank.credit.ServiceCredit ;
		book_save = 1 ;
	}
	nlaUpdateSystemBackup() ;
	if( book_save ){
		nlaUpdateUserBackup() ;
		if( book_save == 1 ){
			if( credit_conf->CoinFlag != NLA_FREEPLAY ){
				sound_unlock() ;
				CpSnd_cm_sd_Req( SYS_SE_COIN, 8 ) ;
			}
		}
	}
	book_save = 0 ;
}

/*==============================================================*/
/*			The book-keeping in the backup memory: start it		*/
/*			again if it is new or not the game's; 1 if the		*/
/*			memory can't be used								*/
/*==============================================================*/
static int backup_init( void )
{
	NLA_BACKUP_BANK bank ;
	int ret ;

	book.id = 0 ;
	ret = nlaInitUserBackup( 32, ( char * )&book ) ;
	if( ret == -1 ) return 1 ;
	if( ret == 3 || book.id != BOOK_ID ){
		book.id = BOOK_ID ;
		book.coin_all = 0 ;
		book.service_all = 0 ;
		book.play_all = 0 ;
		book.coin = 0 ;
		book.service = 0 ;
		book.play = 0 ;
		book.play_time = 0 ;
		nlaUpdateUserBackup() ;
	}
	book_save = 0 ;
	nlaGetBackupData( &bank ) ;
	coin_old = bank.credit.TotalCoin ;
	service_old = bank.credit.ServiceCredit ;
	return 0 ;
}

static const SYS_SET sys_set_tbl[8] = {
	{ BOOK_ID, 0, 1, 0, 1, 0, 1, 1, 1 },
	{ BOOK_ID, 1, 1, 0, 1, 0, 1, 1, 1 },
	{ BOOK_ID, 2, 1, 0, 1, 0, 1, 1, 1 },
	{ BOOK_ID, 3, 1, 0, 1, 0, 3, 1, 1 },
	{ BOOK_ID, 4, 1, 0, 1, 0, 1, 1, 1 },
	{ BOOK_ID, 5, 1, 0, 1, 0, 1, 1, 1 },
	{ BOOK_ID, 6, 1, 0, 1, 0, 1, 1, 1 },
	{ BOOK_ID, 7, 1, 0, 1, 0, 1, 1, 1 },
} ;

/*==============================================================*/
/*			The settings of the country the board is set to		*/
/*==============================================================*/
static void sys_set_init( void )
{
	const SYS_SET *tbl = &sys_set_tbl[sys_flag->Country] ;

	SYS_SET_COPY( &sys_set, tbl )
	CONF_SET()
}

/****************************************************************/
void sys_set_get( SYS_SET *set )
{
	const SYS_SET *tbl = &sys_set_tbl[sys_flag->Country] ;

	SYS_SET_COPY( set, tbl )
}

/****************************************************************/
/*			Set the settings again, and wait with the			*/
/*			interrupts off while they are written				*/
/****************************************************************/
void sys_set_save( void )
{
	volatile int i ;
	int mask ;

	sys_set_init() ;
	mask = get_imask() ;
	set_imask( 14 ) ;
	nlaUpdateUserEEPROM() ;
	i = 20000000 ;
	while( i -- ) ;
	set_imask( mask ) ;
}

/****************************************************************/
/*			Read the settings from the EEPROM; start them		*/
/*			again if they are new, another game's or out of		*/
/*			range												*/
/****************************************************************/
int sys_set_load( void )
{
	int err ;
	int ret ;

	err = 0 ;
	sys_set.id = 0 ;
	ret = nlaInitUserEEPROM( 20, ( char * )&sys_set ) ;
	if( ret == 3 || sys_set.id != BOOK_ID || sys_set.country != sys_flag->Country ) err = 1 ;
	else {
		CONF_SET()
		if( conf_country < 0 || conf_country >= 5 ) err = 1 ;
		if( conf_stereo < 0 || conf_stereo >= 2 ) err = 1 ;
		if( conf_demo_sound_half < 0 || conf_demo_sound_half >= 2 ) err = 1 ;
		if( conf_cont_enable < 0 || conf_cont_enable >= 2 ) err = 1 ;
		if( conf_voice_type < 0 || conf_voice_type >= 2 ) err = 1 ;
		if( conf_difficulty < 0 || conf_difficulty >= 8 ) err = 1 ;
		if( conf_damage_level < 0 || conf_damage_level >= 4 ) err = 1 ;
		if( conf_time_speed < 0 || conf_time_speed >= 4 ) err = 1 ;
		if( conf_vms_mode < 0 || conf_vms_mode >= 3 ) err = 1 ;
		if( conf_vm_write < 0 || conf_vm_write >= 2 ) err = 1 ;
		if( conf_speed_fix < 0 || conf_speed_fix >= 3 ) err = 1 ;
		if( conf_event_flag < 0 || conf_event_flag >= 2 ) err = 1 ;
		if( conf_no_challenge_flag < 0 || conf_no_challenge_flag >= 2 ) err = 1 ;
		if( conf_open_lv < 0 || conf_open_lv >= 8 ) err = 1 ;
	}
	if( err ) sys_set_save() ;
	return 0 ;
}

/*==============================================================*/
/*			Print a list of messages, up to the one whose x		*/
/*			is past the screen									*/
/*==============================================================*/
static void msg_disp( const MES_WORK *msg )
{
	while( msg->x < 100 ){
		mes_font_disp( msg ) ;
		msg ++ ;
	}
}

static const MES_WORK title_jpn[] = {
	{ 11, 8, 0, VER( "    CAPCOM VS SNK PRO", "      CAPCOM VS SNK" ) },
	{ 11, 10, 0, "  MILLENNIUM FIGHT 2000" },
	{ 11, 12, 0, VER( "       0 1 0 5 0 2", "       0 0 0 9 0 4" ) },
	{ 11, 14, 0, "        J A P A N" },
	{ 0xff }
} ;

static const MES_WORK title_usa[] = {
	{ 11, 8, 1, VER( "    CAPCOM VS SNK PRO", "      CAPCOM VS SNK" ) },
	{ 11, 10, 1, "  MILLENNIUM FIGHT 2000" },
	{ 11, 12, 1, VER( "       0 1 0 5 0 2", "       0 0 0 9 0 4" ) },
	{ 11, 14, 1, "          U S A" },
	{ 0xff }
} ;

static const MES_WORK title_asia[] = {
	{ 11, 8, 4, VER( "    CAPCOM VS SNK PRO", "      CAPCOM VS SNK" ) },
	{ 11, 10, 4, "  MILLENNIUM FIGHT 2000" },
	{ 11, 12, 4, VER( "       0 1 0 5 0 2", "       0 0 0 9 0 4" ) },
	{ 11, 14, 4, "         A S I A" },
	{ 0xff }
} ;

static const MES_WORK title_euro[] = {
	{ 11, 8, 5, VER( "    CAPCOM VS SNK PRO", "      CAPCOM VS SNK" ) },
	{ 11, 10, 5, "  MILLENNIUM FIGHT 2000" },
	{ 11, 12, 5, VER( "       0 1 0 5 0 2", "       0 0 0 9 0 4" ) },
	{ 11, 14, 5, "         E U R O" },
	{ 0xff }
} ;

static const MES_WORK warning_jpn[] = {
	{ 17, 4, 0, "WARNING" },
	{ 4, 7, 0, "This game is for use in Japan only." },
	{ 4, 9, 0, "Sales, export or operation outside this" },
	{ 4, 11, 0, "country may be construed as " },
	{ 4, 13, 0, "copyright and trademark infringement " },
	{ 4, 15, 0, " and is strictly prohibited." },
	{ 4, 17, 0, "Violators are subject to severe penalties" },
	{ 4, 19, 0, "and will be prosecuted to the full extent " },
	{ 4, 21, 0, "of the law." },
	{ 0xff }
} ;

static const MES_WORK warning_usa[] = {
	{ 17, 4, 1, "WARNING" },
	{ 4, 7, 1, "This game is for use in the United States of" },
	{ 4, 9, 1, "America and Canada only." },
	{ 4, 11, 1, "Sales, export or operation outside these" },
	{ 4, 13, 1, "countries may be construed as copyright and" },
	{ 4, 15, 1, "trademark infringement and is strictly" },
	{ 4, 17, 1, "prohibited." },
	{ 4, 19, 1, "Violators are subject to severe penalties" },
	{ 4, 21, 1, "and will be prosecuted to the full extent" },
	{ 4, 23, 1, "of the law." },
	{ 0xff }
} ;

static const MES_WORK warning_euro[] = {
	{ 17, 4, 5, "WARNING" },
	{ 4, 7, 5, "This game is for use in the European " },
	{ 4, 9, 5, "countries only." },
	{ 4, 11, 5, "Sales, export or operation outside these" },
	{ 4, 13, 5, "countries may be construed as copyright and" },
	{ 4, 15, 5, "trademark infringement and is strictly" },
	{ 4, 17, 5, "prohibited." },
	{ 4, 19, 5, "Violators are subject to severe penalties" },
	{ 4, 21, 5, "and will be prosecuted to the full extent" },
	{ 4, 23, 5, "of the law." },
	{ 0xff }
} ;

static const MES_WORK warning_asia[] = {
	{ 17, 4, 4, "WARNING" },
	{ 4, 7, 4, "This game is for use in the South-East Asia " },
	{ 4, 9, 4, " countries only." },
	{ 4, 11, 4, "Sales, export or operation outside these" },
	{ 4, 13, 4, "countries may be construed as copyright and" },
	{ 4, 15, 4, "trademark infringement and is strictly" },
	{ 4, 17, 4, "prohibited." },
	{ 4, 19, 4, "Violators are subject to severe penalties" },
	{ 4, 21, 4, "and will be prosecuted to the full extent" },
	{ 4, 23, 4, "of the law." },
	{ 0xff }
} ;

static const MES_WORK *title_tbl[8] = {
	title_jpn, title_usa, title_euro, title_asia, title_jpn, title_jpn, title_jpn, title_jpn
} ;

static const MES_WORK *warning_tbl[8] = {
	warning_jpn, warning_usa, warning_euro, warning_asia, warning_jpn, warning_jpn, warning_jpn, warning_jpn
} ;

/****************************************************************/
/*			The screens shown at start-up: the title and the	*/
/*			country's warning, each for three seconds or		*/
/*			until a button is pressed; an I/O board that is		*/
/*			missing or too small stops the game here			*/
/****************************************************************/
void warning_disp( void )
{
	const MES_WORK *msg ;
	int i ;

	Palette_Init() ;
	Texture_Init() ;
	if( !jamma_err ){
		nlWaitVSync() ;
		book_clear_ck() ;
		nlWaitVSync() ;
	}
	i = 180 ;
	msg = title_tbl[sys_flag->Country] ;
	do {
		if( test_sw_ck() ) test_mode_jump() ;
		msg_disp( msg ) ;
		nlWaitVSync() ;
		i -- ;
		if( Psw[0].new & KEY_ATCK ) i = 0 ;
	} while( i ) ;
	if( jamma_err == 1 ){
		while( 1 ){
			if( test_sw_ck() ) test_mode_jump() ;
			nlSetFontSize( 16, 16 ) ;
			nlPrintColor( 0xffff0000 ) ;
			nlLocate( 18, 10 ) ;
			nlPrintf( "ERROR." ) ;
			nlLocate( 9, 12 ) ;
			nlPrintf( "JAMMA I/O BOARD NOT FOUND." ) ;
			nlWaitVSync() ;
		}
	}
	if( jamma_err == 2 ){
		while( 1 ){
			if( test_sw_ck() ) test_mode_jump() ;
			nlSetFontSize( 16, 16 ) ;
			nlPrintColor( 0xffff0000 ) ;
			nlLocate( 18, 10 ) ;
			nlPrintf( "ERROR." ) ;
			nlLocate( 6, 12 ) ;
			nlPrintf( "JAMMA I/O BOARD(S) DON'T HAVE\n" ) ;
			nlPrintf( "ENOUGH SWITCHES OR FUNCTIONS." ) ;
			nlWaitVSync() ;
		}
	}
	i = 180 ;
	msg = warning_tbl[sys_flag->Country] ;
	do {
		if( test_sw_ck() ) test_mode_jump() ;
		msg_disp( msg ) ;
		nlWaitVSync() ;
		i -- ;
		if( Psw[0].new & KEY_ATCK ) i = 0 ;
	} while( i ) ;
}

/****************************************************************/
/*			The I/O boards' error counts, to watch for a bad	*/
/*			connection											*/
/****************************************************************/
void jamma_err_init( void )
{
	int i ;

	jamma_err_timer = 3600 ;
	for( i = 0 ; i < 8 ; i ++ ){
		jamma_err_cnt1[i] = nlaJAMMAAcknowError[1][i] ;
		if( jamma_cnt == 2 ) jamma_err_cnt2[i] = nlaJAMMAAcknowError[2][i] ;
	}
}

/****************************************************************/
/*			A minute after the start, too many new errors		*/
/*			stop the game with a message						*/
/****************************************************************/
void jamma_err_ck( void )
{
	int i ;
	int err ;

	if( !jamma_err_timer ) return ;
	jamma_err_timer -- ;
	if( jamma_err_timer ) return ;
	for( i = 0 ; i < 8 ; i ++ ){
		err = 0 ;
		if( nlaJAMMAAcknowError[1][i] - jamma_err_cnt1[i] > 720 ) err = 1 ;
		if( jamma_cnt == 2 ){
			if( nlaJAMMAAcknowError[2][i] - jamma_err_cnt2[i] > 720 ) err = 1 ;
		}
		if( err ){
			nlSetBackColor( 0, 0, 0 ) ;
			for( ;; ){
				if( test_sw_ck() ) test_mode_jump() ;
				nlSetFontSize( 16, 16 ) ;
				nlPrintColor( 0xffff0000 ) ;
				nlLocate( 18, 10 ) ;
				nlPrintf( "ERROR." ) ;
				nlLocate( 11, 12 ) ;
				nlPrintf( " JAMMA I/O BOARD(S)\n" ) ;
				nlPrintf( "BAD CONNECTION ERROR." ) ;
				nlWaitVSync() ;
			}
		}
	}
}

/****************************************************************/
/*			A side can start: in free play always, which		*/
/*			counts a game, else when it has the credits			*/
/****************************************************************/
Sint8 credit_enough_ck( int side, int cont )
{
	int ret = 0 ;

	if( credit_conf->CoinFlag == NLA_FREEPLAY ){
		ret = 1 ;
		ret <<= side ;
		book_play_add() ;
	} else if( nlaCheckCreditEnough( side, cont ) ) ret = 1 << side ;
	return ret ;
}

/****************************************************************/
/*			The credit display: "CREDIT(S) n" and the coins		*/
/*			towards the next credit, for each side that has		*/
/*			its own credits; nothing in free play				*/
/****************************************************************/
void credit_str_set( void )
{
	char *s ;

	nlaGetCreditData( &credit_info ) ;
	if( credit_conf->CoinFlag != NLA_FREEPLAY ){
		s = credit_str1 ;
		s += sprintf( s, "CREDIT(S) " ) ;
		if( !credit_info.Player[0].Credit ){
			if( credit_info.Player[0].BaseRate != 1 ){
				if( credit_info.Player[0].Remain ) s += sprintf( s, "%1d/%1d", credit_info.Player[0].Remain, credit_info.Player[0].BaseRate ) ;
				else s += sprintf( s, "0/%1d", credit_info.Player[0].BaseRate ) ;
			} else s += sprintf( s, "0" ) ;
		} else {
			s += sprintf( s, "%1d ", credit_info.Player[0].Credit ) ;
			if( credit_info.Player[0].BaseRate != 1 && credit_info.Player[0].Remain ){
				s += sprintf( s, "%1d/%1d", credit_info.Player[0].Remain, credit_info.Player[0].BaseRate ) ;
			}
		}
		*s = 0 ;
		if( !credit_conf->ChuteType ) return ;
		s = credit_str2 ;
		s += sprintf( s, "CREDIT(S) " ) ;
		if( !credit_info.Player[1].Credit ){
			if( credit_info.Player[1].BaseRate != 1 ){
				if( credit_info.Player[1].Remain ) s += sprintf( s, "%1d/%1d", credit_info.Player[1].Remain, credit_info.Player[1].BaseRate ) ;
				else s += sprintf( s, "0/%1d", credit_info.Player[1].BaseRate ) ;
			} else s += sprintf( s, "0" ) ;
		} else {
			s += sprintf( s, "%1d ", credit_info.Player[1].Credit ) ;
			if( credit_info.Player[1].BaseRate != 1 && credit_info.Player[1].Remain ){
				s += sprintf( s, "%1d/%1d", credit_info.Player[1].Remain, credit_info.Player[1].BaseRate ) ;
			}
		}
		*s = 0 ;
	}
}

/* the keys of the cartridge's coded files, three words each, ended by -1. The original's loader looks them
   up; nothing in Pro reads them */
static const Uint32 crypt_key0[] = {
	0x0ead, 0xe480, 0xe47c, 0x0492, 0x78a8, 0x78a4, -1
} ;
static const Uint32 crypt_key1[] = {
	0xad8c, 0xeca0, 0xec9c, 0x923d, 0x9520, 0x951c, 0x4a65, 0x9f40, 0x9f3c, 0x9958, 0xdbe0, 0xdbdc,
	0x8216, 0xcb40, 0xcb3c, 0xaa91, 0xe920, 0xe91c, 0xd007, 0x5e94, 0x5e90, -1
} ;
static const Uint32 crypt_key2[] = {
	0x8c2a, 0x8760, 0x875c, 0x3d3e, 0x8260, 0x825c, 0x65b7, 0xa0c0, 0xa0bc, 0x5896, 0xd7e0, 0xd7dc,
	0x16d2, 0xa8e0, 0xa8dc, 0x9147, 0x8460, 0x845c, 0x07ac, 0xb500, 0xb4fc, 0xee67, 0xcec0, 0xcebc,
	0xeb63, 0x4cfc, 0x4cf8, -1
} ;
static const Uint32 crypt_key3[] = {
	0x2a04, 0xd6e0, 0xd6dc, 0x3e41, 0xc920, 0xc91c, 0xb7af, 0xa540, 0xa53c, 0x9651, 0xccc0, 0xccbc,
	0xd208, 0xc120, 0xc11c, 0x4769, 0x97a8, 0x97a4, -1
} ;

/* the minutes the game must have run for each level of the opening */
#define OPEN_TIME1	20160
#define OPEN_TIME2	30240
#define OPEN_TIME3	40320
#define OPEN_TIME4	50400
#define OPEN_TIME5	60480
#define OPEN_TIME6	70560
static Uint32 open_time_tbl[8] = {
	0, OPEN_TIME1, OPEN_TIME2, OPEN_TIME3, OPEN_TIME4, OPEN_TIME5, OPEN_TIME6, OPEN_TIME6
} ;

static const Uint32 *crypt_key_tbl[4] = {
	crypt_key0, crypt_key1, crypt_key2, crypt_key3
} ;

/* the build date as a number: never called, so the compiler leaves it out and only its data is left */
static const char month_str[] = "JanFebMarAprMayJunJulAugSepOctNovDec" ;
static const char date_str[] = VER( "May 02 2001", "Sep 08 2000" ) ;
static Uint32 tmr_now ;	/* the timer's count this frame */
static char ver_str[12] ;

static void ver_str_set( void )
{
	int i ;

	for( i = 0 ; i < 11 ; i ++ ){
		if( month_str[i * 3] == date_str[0] && month_str[i * 3 + 1] == date_str[1]
		 && month_str[i * 3 + 2] == date_str[2] ) break ;
	}
	sprintf( ver_str, "%02d", i + 1 ) ;
}

/****************************************************************/
/*			The time the game has run, from the timer: a		*/
/*			minute in the book-keeping every 60 seconds			*/
/****************************************************************/
void play_time_ck( void )
{
	tmr_now = syTmrGenGetCount() ;
	if( tmr_now - tmr_last >= 0xbebc ){
		tmr_last = tmr_now ;
		play_sec ++ ;
		if( play_sec >= 60 ){
			play_sec = 0 ;
			sys_open_init() ;
			book.play_time ++ ;
			book_save = -1 ;
		}
	}
}

/****************************************************************/
/*			Everything open, and the play time the opening's	*/
/*			level gives at least								*/
/****************************************************************/
#ifdef CVS1
void sys_open_init( void )
{
	int i ;
	int level ;
	const Uint32 *time ;

	level = 0 ;
	Sys->open_player[0] = 0x3fff1fff ;
	Sys->open_player[1] = 1 ;
	Sys->open_player[2] = 0 ;
	Sys->open_player[3] = 0 ;
	Sys->open_player[4] = 0 ;
	Sys->open_player[5] = 0 ;
	Sys->open_flag[5] = 0 ;
	Sys->open_flag[6] = 0 ;
	Sys->open_flag[3] = 0 ;
	Sys->open_flag[0] = 0 ;
	Sys->open_flag[1] = 0 ;
	Sys->open_flag[2] = 0 ;
	Sys->open_flag[4] = 0 ;
	Sys->open_flag[7] = 0 ;
	for( i = 0 ; i < 8 ; i ++ ){
		if( Sys->open_lv >= i ){
			time = &open_time_tbl[i] ;
			if( book.play_time < *time ) book.play_time = *time ;
		}
	}
	if( 0 ) level += i ;	/* no code: turns the choice of registers */
	if( book.play_time >= OPEN_TIME1 ){
		level = 1 ;
		Sys->open_flag[0] = 1 ;
	}
	if( book.play_time >= OPEN_TIME2 ){
		level = 2 ;
		Sys->open_player[4] = -1 ;
		Sys->open_player[5] = -1 ;
		Sys->open_flag[1] = 1 ;
		Sys->open_flag[2] = 1 ;
	}
	if( book.play_time >= OPEN_TIME3 ){
		level = 3 ;
		Sys->open_player[2] |= 0x11800870 ;
	}
	if( book.play_time >= OPEN_TIME4 ){
		level = 4 ;
		Sys->open_player[2] |= 0x28280180 ;
		Sys->open_player[3] |= 1 ;
		Sys->open_flag[4] = 1 ;
	}
	if( book.play_time >= OPEN_TIME5 ){
		level = 5 ;
		Sys->open_player[2] |= 0x0411100e ;
	}
	if( book.play_time >= OPEN_TIME6 ){
		level = 6 ;
		Sys->open_player[2] |= 0x82468601 ;
		Sys->open_player[0] |= 0x80008000 ;
	}
	if( Sys->open_lv == 7 ){
		level = 7 ;
		Sys->open_player[0] |= 0x40006000 ;
	}
	Sys->open_level = level ;
}
#else
void sys_open_init( void )
{
	int i ;

	Sys->open_player[0] = -1 ;
	Sys->open_player[1] = 7 ;
	Sys->open_player[2] = -1 ;
	Sys->open_player[3] = 7 ;
	Sys->open_player[4] = -1 ;
	Sys->open_player[5] = 7 ;
	Sys->open_flag[5] = 0 ;
	Sys->open_flag[6] = 0 ;
	Sys->open_flag[3] = 0 ;
	Sys->open_flag[0] = 1 ;
	Sys->open_flag[1] = 1 ;
	Sys->open_flag[2] = 1 ;
	Sys->open_flag[4] = 1 ;
	Sys->open_flag[7] = 0 ;
	for( i = 0 ; i < 8 ; i ++ ){
		if( Sys->open_lv >= i ){
			if( book.play_time < open_time_tbl[i] ) book.play_time = open_time_tbl[i] ;
		}
	}
	Sys->open_level = 7 ;
}
#endif

/****************************************************************/
/*			Read every file kept in memory to its place			*/
/****************************************************************/
void file_ram_load( void )
{
	const Uint32 *ram ;
	int i ;

	file_ram_no = 0 ;
	ram = file_ram_tbl ;
	for( i = 0 ; i < FILE_MAX ; i ++, ram ++ ){
		if( *ram ) file_load( i, ( void * )*ram, 2 ) ;
	}
}

/****************************************************************/
/*			Read the next file kept in memory again from the	*/
/*			ROM, through the queue, one a call					*/
/****************************************************************/
void file_ram_load_req( void )
{
	const Uint32 *ram ;
	LOAD_REQ *req ;
	Uint32 no ;

	if( LoadBusyCheck() ) return ;
	no = file_ram_no ;
	ram = &file_ram_tbl[no] ;
	req = &ld_req[load_w.put] ;
	if( *ram && !( stream_tbl[no].adrs & 0x80000000 ) ){
		req->no = no | LOAD_ROM ;
		req->adrs = ( Uint8 * )*ram ;
		load_w.put ++ ;
		load_w.put &= 31 ;
		load_w.flag = 1 ;
		if( 0 ) load_w.flag ;	/* makes no code: it turns the compiler's choice of registers */
	}
	file_ram_no ++ ;
	if( file_ram_no >= FILE_MAX ) file_ram_no = 0 ;
}

#endif

#ifdef TARGET_DC
/****************************************************************/
/*			Read a file to adrs, trying it up to six times,		*/
/*			and with a, make the cache see it; returns its size	*/
/****************************************************************/
Uint32 file_load( Sint32 no, void *adrs, Sint32 a )
{
	const FILE_DATA *file ;
	int i ;
	Sint32 ret ;

	PRO( i = 0 ; )
	file = &stream_tbl[no] ;
	cache_inv( adrs, file->size ) ;
#ifndef CVS1_DC
	do {		/* a read that fails is tried five times more */
		ret = file_read( file, adrs ) ;
		if( ret != -1 || i >= 5 ) break ;
		i ++ ;
	} while( 1 ) ;
#else
	file_read( file, adrs ) ;
#endif
	if( a ) cache_purge( adrs, file->size ) ;
	return file->size ;
}
#else
#ifdef CVS1
/* an encrypted file's keys: 1 if it has none */
static int crypt_key_get( int no, const Uint32 **key )
{
	int ret ;

	ret = 0 ;
	switch( no ){
	case 0x152 :
		*key = crypt_key_tbl[0] ;
		break ;
	case 0x108 :
		*key = crypt_key_tbl[1] ;
		break ;
	case 0x104 :
		*key = crypt_key_tbl[2] ;
		break ;
	case 0x107 :
		*key = crypt_key_tbl[3] ;
		break ;
	default :
		ret = 1 ;
		break ;
	}
	return ret ;
}

/****************************************************************/
/*			Read a file to adrs, and with a, make the cache		*/
/*			see it; returns its size							*/
/****************************************************************/
Uint32 file_load( Sint32 no, void *adrs, Sint32 a )
{
	const FILE_DATA *file ;
	const Uint32 *key, *k ;	/* the file's keys, three words a block: the seed, the size read and the size it unpacks to */
	Uint8 *dst, *src ;
	int size ;
	int err ;
	Uint32 seed ;
	Uint32 *ram ;

	rom_dma_flag = 1 ;
	file = &stream_tbl[no] ;
	ram = file_ram_tbl ;
	err = 0 ;
	if( ram[0] && a != 2 ){
		memcpy( adrs, ( void * )ram[0], file->size ) ;
	} else {
		if( file->adrs & ( 0x7fffffff + 1 ) ){
			dst = adrs ;
			if( !( err = crypt_key_get( no, &key ) ) ){
				if( 0 ) file ++ ;	/* no code: turns the choice of registers */
				src = CRYPT_ADRS ;
				cache_inv( adrs, file->size ) ;
				nlaReadROMDMA( file->adrs & 0x7fffffff, ( char * )src, file->size, 0 ) ;
				nlaPFSBAccessBank( 0 ) ;
				size = 0 ;
				while( key[0] != -1 ){
					nlaPFSBDecodeRequest( CRYPT_CHIP_ADRS, src, key[1] ) ;
					seed = ( k = key )[0] ;
					nlaPFSBDecodeRead( CRYPT_CHIP_ADRS, dst, k[2], seed ) ;
					dst += ( k = key )[2] ;
					src += k[1] ;
					size += k[2] ;
					key += 3 ;
				}
				cache_purge( dst, ( size & -32 ) + 32 ) ;
				rom_dma_flag = 0 ;
				return size ;
			}
		}
		if( err < 0 ){
			if( 0 ) k = 0 ;	/* no code, as in the other arm: turns the choice of registers */
			dst = CRYPT_ADRS ;
			cache_inv( dst, file->size ) ;
			nlaReadROMDMA( file->adrs & 0x7fffffff, ( char * )dst, file->size, 0 ) ;
			if( a ) cache_purge( dst, file->size ) ;
			lz_unpack16( dst, adrs ) ;
			rom_dma_flag = 0 ;
			return file->size ;
			if( 0 ) k = 0 ;	/* no code */
		} else {
			if( 0 ) k = 0 ;	/* no code */
			cache_inv( adrs, file->size ) ;
			nlaReadROMDMA( file->adrs & 0x7fffffff, adrs, file->size, 0 ) ;
		}
	}
	if( a ) cache_purge( adrs, file->size ) ;
	rom_dma_flag = 0 ;
	return file->size ;
}
#else
/****************************************************************/
/*			Read a file to adrs, and with a, make the cache		*/
/*			see it; returns its size							*/
/****************************************************************/
Uint32 file_load( Sint32 no, void *adrs, Sint32 a )
{
	const FILE_DATA *file ;

	rom_dma_flag = 1 ;
	file = &stream_tbl[no] ;
	if( file_ram_tbl[0] && a != 2 ){
		memcpy( adrs, ( void * )file_ram_tbl[0], file->size ) ;
	} else {
		if( 0 ) cache_purge( ( void * )file_ram_tbl[0], a ) ;	/* makes no code: without it the compiler keeps other values in registers */
		cache_inv( adrs, file->size ) ;
		nlaReadROMDMA( file->adrs & 0x7fffffff, adrs, file->size, 0 ) ;
	}
	if( a ) cache_purge( adrs, file->size ) ;
	rom_dma_flag = 0 ;
	return file->size ;
}
#endif

#endif

/****************************************************************/
/*			Put a file in the queue								*/
/****************************************************************/
void LoadBinReq( Uint32 no, void *adrs )
{
	LOAD_REQ *req ;

	req = &ld_req[load_w.put] ;
	req->no = no ;
	req->adrs = adrs ;
	load_w.put ++ ;
	load_w.put &= 31 ;
	load_w.flag = 1 ;
}

/****************************************************************/
Sint32 LoadBusyCheck( void )
{
	return load_w.flag ;
}

#ifdef TARGET_DC
/****************************************************************/
/*			The file is in the queue							*/
/****************************************************************/
int LoadBusyCheckOnce( Uint32 no )
{
	LOAD_CTRL *ld = &load_w ;
	LOAD_REQ *req ;
	int i ;

	req = &ld_req[ld->get] ;
	for( i = ld->get ; i <= ld->put ; i ++ ){
		if( req->no == no ) return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			Empty the queue, closing the file being read		*/
/****************************************************************/
void load_init( void )
{
	if( LoadBusyCheck() && adxf && adxf != ( ADXF )-1 ) ADXF_Close( adxf ) ;
	memset( &load_w, 0, sizeof( LOAD_CTRL ) ) ;
}

/****************************************************************/
/*			Each frame, start the queue's first file or see		*/
/*			whether it is read									*/
/****************************************************************/
void load_main( void )
{
	LOAD_CTRL *ld = &load_w ;
	LOAD_REQ *req ;
	const FILE_DATA *file ;
	Sint32 stat ;
	Sint32 nsct ;

	if( ld->get == ld->put ) return ;
	switch( ld->step ){
	case 0 :
		ld->step ++ ;
		req = &ld_req[ld->get] ;
		file = &stream_tbl[req->no] ;
		adxf = ADXF_Open( file->name, NULL ) ;
		if( !adxf ){
			adxf = ( ADXF )-1 ;
			goto err ;
		}
		nsct = ( file->size + 0x7ff ) / 0x800 ;
		ADXF_ReadNw32( adxf, nsct, req->adrs ) ;
		stat = ADXF_GetStat( adxf ) ;
		ld->stat = stat ;
		if( !stat || stat == ADXF_STAT_ERROR ) goto err ;
		break ;
	case 1 :
		stat = ADXF_GetStat( adxf ) ;
		ld->stat = stat ;
		if( stat == ADXF_STAT_READEND ){
			ld->step = 0 ;
			ADXF_Stop( adxf ) ;
			ADXF_Close( adxf ) ;
			adxf = ( ADXF )-1 ;
			ld->get ++ ;
			ld->get &= 31 ;
			if( ld->get == ld->put ) ld->flag = 0 ;
			ld->retry = 0 ;
		}
		if( !stat || stat == ADXF_STAT_ERROR ) goto err ;
		break ;
	case 2 :
		ld->step = 0 ;
		ld->retry ++ ;
		break ;
	}
	return ;
err:
	ld->step = 2 ;
	if( adxf && adxf != ( ADXF )-1 ) ADXF_Close( adxf ) ;
	adxf = ( ADXF )-1 ;
}

/****************************************************************/
/*			The options' screen position: the picture moved		*/
/*			there once it changes								*/
/****************************************************************/
void AdjustScreen( void )
{
	if( CS_Option_Work.adjust_x != vms_work.adjust_x || CS_Option_Work.adjust_y != vms_work.adjust_y ){
		CS_Option_Work.adjust_x = vms_work.adjust_x ;
		CS_Option_Work.adjust_y = vms_work.adjust_y ;
		CS_Option_Work.adjust_flag = vms_work.adjust_flag ;
		option_conf_set( 1 ) ;
		nlSetWindowSize( 0.0f, 0.0f, 640.0f, 480.0f ) ;
		nlSetBackColor( 0, 0, 0 ) ;
		nlWaitVSync() ;
		nlSetWindowSize( 0.0f, 0.0f, 640.0f, 480.0f ) ;
		nlSetBackColor( 0, 0, 0 ) ;
		nlWaitVSync() ;
		nlSetWindowSize( CS_Option_Work.adjust_x, CS_Option_Work.adjust_y, 640.0f, 480.0f ) ;
	}
}

/****************************************************************/
/*			The replay's file begun: the match's settings, the	*/
/*			teams and their text, and the recording started		*/
/****************************************************************/
void Replay_record( void )
{
	SYS_RTC_DATE date ;
	int side, i ;

	syRtcGetDate( &date ) ;
	ReplayWork.info.year = date.year ;
	ReplayWork.info.month = date.month ;
	ReplayWork.info.day = date.day ;
	ReplayWork.info.hour = date.hour ;
	ReplayWork.info.minute = date.minute ;
	ReplayWork.info.second = date.second ;
	ReplayWork.info.week = date.dayofweek ;
	ReplayWork.info.net_flag = Sys->cs_mode_flag == HOME_NETWORK ? 1 : 0 ;
	rec_cnt[0] = 0 ;
	rec_cnt[1] = 0 ;
	rec_frame[0] = 0 ;
	rec_frame[1] = 0 ;
	ReplayWork.krnd = RndGet() ;
	ReplayWork.stage_type = stage_type ;
	ReplayWork.key_max_idx[0] = 0 ;
	ReplayWork.key_max_idx[1] = 0 ;
	for( side = 0 ; side < 2 ; side ++ ){
		for( i = 0 ; i < 4 ; i ++ ){
			ReplayWork.info.pl_type[side][i] = player_work[side].team_pl_type[i] ;
			ReplayWork.pl_col[side][i] = player_work[side].team_color[i] ;
			ReplayWork.pl_ex[side][i] = player_work[side].team_ex[i] ;
			ReplayWork.pl_ratio[side][i] = player_work[side].team_ratio[i] ;
		}
		ReplayWork.info.pl_num[side] = player_work[side].team_cnt ;
		ReplayWork.pl_mode[side][0] = player_work[side].groove ;
	}
	ReplayWork.turbo_mode = Sys->speed_fix ;
	ReplayWork.turbo_level = VER( Sys->turbo_level, Sys->turbo_speed ) ;
	ReplayWork.damage_level = Sys->damage_level ;
	ReplayWork.time_speed = Sys->time_speed ;
	ReplayWork.timer_level = Sys->round_time_no ;
	ReplayWork.run_dash_ok = Sys->dash_ok << 1 | Sys->run_ok & 1 ;
	ReplayWork.gauge_recover = Sys->gauge_recover ;
	ReplayWork.bgm_type = Sys->bgm_type ;
	ReplayWork.round_mode = Sys->round_mode ;
	ReplayWork.info.be_flag = 1 ;
	ReplayWork.crc_align = 0 ;
	Replay_common_init() ;
	rec_skip = 1 ;
	replay_over = 0 ;

	/* the text: the match's kind, its player and its date */
	sprintf( ReplayWork.bt_str, "BT=%1c,", '0' + ReplayWork.info.net_flag ) ;
	sprintf( ReplayWork.au_str, "AU=%1c,", '0' + ( ReplayWork.info.net_flag ? USER_PL_ID : 0 ) ) ;
	sprintf( ReplayWork.dt_str, "DT=%04d%02d%02d%02d%02d,", ReplayWork.info.year, ReplayWork.info.month, ReplayWork.info.day,
			ReplayWork.info.hour, ReplayWork.info.minute, ReplayWork.info.second ) ;

	/* side 1: its team, and its player and rank */
	sprintf( &ReplayWork.up_data[0], "1P=%3s:%3s:%3s:%3s:%1c:%1c:%1c:%1c:%1c:%1c:%1c:%1c:%1c:%1c:%1c:%1c:%1c:",
			chr_name_tbl[( Uint8 )ReplayWork.info.pl_type[0][0]],
			ReplayWork.info.pl_type[0][1] != -1 ? chr_name_tbl[( Uint8 )ReplayWork.info.pl_type[0][1]] : "XXX",
			ReplayWork.info.pl_type[0][2] != -1 ? chr_name_tbl[( Uint8 )ReplayWork.info.pl_type[0][2]] : "XXX",
			ReplayWork.info.pl_type[0][3] != -1 ? chr_name_tbl[( Uint8 )ReplayWork.info.pl_type[0][3]] : "XXX",
			'0' + ReplayWork.pl_mode[0][0],
			'0' + ReplayWork.pl_col[0][0], '0' + ReplayWork.pl_col[0][1], '0' + ReplayWork.pl_col[0][2], '0' + ReplayWork.pl_col[0][3],
			'0' + ReplayWork.pl_ex[0][0], '0' + ReplayWork.pl_ex[0][1], '0' + ReplayWork.pl_ex[0][2], '0' + ReplayWork.pl_ex[0][3],
			'0' + ReplayWork.pl_ratio[0][0], '0' + ReplayWork.pl_ratio[0][1], '0' + ReplayWork.pl_ratio[0][2], '0' + ReplayWork.pl_ratio[0][3] ) ;
	if( ReplayWork.info.net_flag ){
		sprintf( &ReplayWork.up_data[45], "%-18s:%-8s:%1c,", USER_PL_ID ? net_riv_handle : net_my_handle,
				USER_PL_ID ? net_riv_id : net_my_id, USER_PL_ID ? rank_tbl[net_riv_rank] : rank_tbl[USER_RANK] ) ;
	} else sprintf( &ReplayWork.up_data[45], "XXXXXXXXXXXXXXXXXX:XXXXXXXX:X," ) ;

	/* and side 2 */
	sprintf( &ReplayWork.up_data[75], "2P=%3s:%3s:%3s:%3s:%1c:%1c:%1c:%1c:%1c:%1c:%1c:%1c:%1c:%1c:%1c:%1c:%1c:",
			chr_name_tbl[( Uint8 )ReplayWork.info.pl_type[1][0]],
			ReplayWork.info.pl_type[1][1] != -1 ? chr_name_tbl[( Uint8 )ReplayWork.info.pl_type[1][1]] : "XXX",
			ReplayWork.info.pl_type[1][2] != -1 ? chr_name_tbl[( Uint8 )ReplayWork.info.pl_type[1][2]] : "XXX",
			ReplayWork.info.pl_type[1][3] != -1 ? chr_name_tbl[( Uint8 )ReplayWork.info.pl_type[1][3]] : "XXX",
			'0' + ReplayWork.pl_mode[1][0],
			'0' + ReplayWork.pl_col[1][0], '0' + ReplayWork.pl_col[1][1], '0' + ReplayWork.pl_col[1][2], '0' + ReplayWork.pl_col[1][3],
			'0' + ReplayWork.pl_ex[1][0], '0' + ReplayWork.pl_ex[1][1], '0' + ReplayWork.pl_ex[1][2], '0' + ReplayWork.pl_ex[1][3],
			'0' + ReplayWork.pl_ratio[1][0], '0' + ReplayWork.pl_ratio[1][1], '0' + ReplayWork.pl_ratio[1][2], '0' + ReplayWork.pl_ratio[1][3] ) ;
	if( ReplayWork.info.net_flag ){
		sprintf( &ReplayWork.up_data[120], "%-18s:%-8s:%1c,", USER_PL_ID ? net_my_handle : net_riv_handle,
				USER_PL_ID ? net_my_id : net_riv_id, USER_PL_ID ? rank_tbl[USER_RANK] : rank_tbl[net_riv_rank] ) ;
	} else sprintf( &ReplayWork.up_data[120], "XXXXXXXXXXXXXXXXXX:XXXXXXXX:X," ) ;
	syCfgGetIndividualID( ( Sint8 * )ReplayWork.pIID ) ;
	Sys->replay_status = REPLAY_REC ;
}

/****************************************************************/
/*			The recording ended: each side's last keys written	*/
/****************************************************************/
void Replay_record_pause( void )
{
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		NOT_CVS_JP( if( rec_cnt[i] >= REPLAY_KEY_MAX ) continue ; )
		Replay_record_sub( i ) ;
	}
	Sys->replay_status = REPLAY_END ;
}

/****************************************************************/
/*			The recording ended with the match, and its			*/
/*			winner kept											*/
/****************************************************************/
void replay_net_end( void )
{
	Replay_record_pause() ;
	Sys->replay_status = 0 ;
	ReplayWork.winner = Sys->win_player ;
}

/*==============================================================*/
/*			The side's keys of the frame before written, with	*/
/*			the frames they were held							*/
/*==============================================================*/
static void Replay_record_sub( int i )
{
	Uint16 key ;

	key = 0 ;
	if( player_work[i].pl_io_buff.old & KEY_UP ) key |= REPLAY_KEY_UP ;
	if( player_work[i].pl_io_buff.old & KEY_DOWN ) key |= REPLAY_KEY_DOWN ;
	if( player_work[i].pl_io_buff.old & KEY_LEFT ) key |= REPLAY_KEY_LEFT ;
	if( player_work[i].pl_io_buff.old & KEY_RIGHT ) key |= REPLAY_KEY_RIGHT ;
	if( player_work[i].pl_io_buff.old & KEY_LP ) key |= REPLAY_KEY_LP ;
	if( player_work[i].pl_io_buff.old & KEY_HP ) key |= REPLAY_KEY_HP ;
	if( player_work[i].pl_io_buff.old & KEY_LK ) key |= REPLAY_KEY_LK ;
	if( player_work[i].pl_io_buff.old & KEY_HK ) key |= REPLAY_KEY_HK ;
	if( player_work[i].pl_io_buff.old & KEY_START ) key |= REPLAY_KEY_START ;
	ReplayWork.key[i][rec_cnt[i]] = key ;
	if( rec_frame[i] ){
		if( rec_frame[i] > REPLAY_KEY_TIME ){
			ReplayWork.key[i][rec_cnt[i]] |= REPLAY_KEY_LONG ;
			ReplayWork.key[i][rec_cnt[i] + 1] = rec_frame[i] ;
			rec_cnt[i] += 2 ;
		} else {
			ReplayWork.key[i][rec_cnt[i]] |= rec_frame[i] & REPLAY_KEY_TIME ;
			rec_cnt[i] ++ ;
		}
		rec_frame[i] = 0 ;
	} else rec_cnt[i] ++ ;
	ReplayWork.key_max_idx[i] = rec_cnt[i] ;
}

/****************************************************************/
/*			Each side's keys recorded as they change			*/
/****************************************************************/
void Replay_record_main( void )
{
	int side ;

	if( ( Sys->replay_status != REPLAY_REC && Sys->cs_mode_flag != HOME_NETWORK ) || CS_Pause_Work.pause_flag ) return ;
	if( rec_skip ){
		rec_skip = 0 ;
		return ;
	}
	for( side = 0 ; side < 2 ; side ++ ){
		if( rec_cnt[side] >= REPLAY_KEY_MAX ) continue ;
		if( player_work[side].pl_io_buff.old != player_work[side].pl_io_buff.new || rec_frame[side] >= 0xffff ) Replay_record_sub( side ) ;
		else rec_frame[side] ++ ;
	}
}

/****************************************************************/
/*			The match's settings from the replay's, as its		*/
/*			playback starts										*/
/****************************************************************/
void Replay_play_set( void )
{
	int side, i ;

	play_cnt[0] = 0 ;
	play_cnt[1] = 0 ;
	rec_frame[0] = 0 ;
	rec_frame[1] = 0 ;
	play_now[0] = 0 ;
	play_now[1] = 0 ;
	stage_type = ReplayWork.stage_type ;
	PRO( Sys->turbo_speed = 3 ; )
	Sys->speed_fix = ReplayWork.turbo_mode ;
	VER( Sys->turbo_level, Sys->turbo_speed ) = ReplayWork.turbo_level ;
	Sys->damage_level = ReplayWork.damage_level ;
	Sys->time_speed = ReplayWork.time_speed ;
	Sys->round_time_no = ReplayWork.timer_level ;
	Sys->run_ok = ReplayWork.run_dash_ok & 1 ;
	Sys->dash_ok = ReplayWork.run_dash_ok >> 1 & 1 ;
	Sys->gauge_recover = ReplayWork.gauge_recover ;
	Sys->bgm_type = ReplayWork.bgm_type ;
	Sys->round_mode = ReplayWork.round_mode ;
	for( side = 0 ; side < 2 ; side ++ ){
		memset( &player_work[side], 0, sizeof( PLAYER_WORK ) ) ;
		player_work[side].team_cnt = ReplayWork.info.pl_num[side] ;
		player_work[side].groove = ReplayWork.pl_mode[side][0] ;
		for( i = 0 ; i < 4 ; i ++ ){
			player_work[side].team_pl_type[i] = ReplayWork.info.pl_type[side][i] ;
			player_work[side].team_color[i] = ReplayWork.pl_col[side][i] ;
			player_work[side].team_ex[i] = ReplayWork.pl_ex[side][i] ;
			player_work[side].team_ratio[i] = ReplayWork.pl_ratio[side][i] ;
			player_work[side].team_order[i] = player_work[side].team_cnt > i ? i : -1 ;
		}
	}
	Sys->replay_status = REPLAY_END ;
}

/****************************************************************/
/*			The replay's playback begun							*/
/****************************************************************/
void replay_play_init( void )
{
	Sys->replay_status = ReplayWork.info.net_flag ? REPLAY_NET_PLAY : REPLAY_PLAY ;
	play_cnt[0] = 0 ;
	play_cnt[1] = 0 ;
	rec_frame[0] = 0 ;
	rec_frame[1] = 0 ;
	play_now[0] = 0 ;
	play_now[1] = 0 ;
	RndSet( ReplayWork.krnd ) ;
	Replay_common_init() ;
	replay_over = 0 ;
	play_key[0].new = 0 ;
	play_key[1].new = 0 ;
	rec_skip = 1 ;
}

/*==============================================================*/
/*			The side's next keys played back, as the fighter's	*/
/*			keys, with the newly pressed and released			*/
/*==============================================================*/
static void Replay_play_sub( int side )
{
	Uint16 key ;

	play_key[side].old = play_key[side].new ;
	if( play_cnt[side] > ReplayWork.key_max_idx[side] ) play_key[side].new = 0 ;
	else if( rec_frame[side] == 0 ){
		key = 0 ;
		if( ReplayWork.key[side][play_cnt[side]] & REPLAY_KEY_UP ) key |= KEY_UP ;
		if( ReplayWork.key[side][play_cnt[side]] & REPLAY_KEY_DOWN ) key |= KEY_DOWN ;
		if( ReplayWork.key[side][play_cnt[side]] & REPLAY_KEY_LEFT ) key |= KEY_LEFT ;
		if( ReplayWork.key[side][play_cnt[side]] & REPLAY_KEY_RIGHT ) key |= KEY_RIGHT ;
		if( ReplayWork.key[side][play_cnt[side]] & REPLAY_KEY_LP ) key |= KEY_LP ;
		if( ReplayWork.key[side][play_cnt[side]] & REPLAY_KEY_HP ) key |= KEY_HP ;
		if( ReplayWork.key[side][play_cnt[side]] & REPLAY_KEY_LK ) key |= KEY_LK ;
		if( ReplayWork.key[side][play_cnt[side]] & REPLAY_KEY_HK ) key |= KEY_HK ;
		if( ReplayWork.key[side][play_cnt[side]] & REPLAY_KEY_START ) key |= KEY_START ;
		play_key[side].new = play_now[side] = key ;
		if( ReplayWork.key[side][play_cnt[side]] & REPLAY_KEY_LONG ){
			rec_frame[side] = ReplayWork.key[side][play_cnt[side] + 1] ;
			play_cnt[side] += 2 ;
		} else {
			rec_frame[side] = ReplayWork.key[side][play_cnt[side]] & REPLAY_KEY_TIME ;
			play_cnt[side] ++ ;
		}
	} else {
		rec_frame[side] -- ;
		play_key[side].new = play_now[side] ;
	}
	play_key[side].on = ~play_key[side].old & play_key[side].new ;
	play_key[side].off = play_key[side].old & ~play_key[side].new ;
	player_work[side].pl_io_buff.new = play_key[side].new ;
	player_work[side].pl_io_buff.old = play_key[side].old ;
	player_work[side].pl_io_buff.on1 = player_work[side].pl_io_buff.on ;
	player_work[side].pl_io_buff.on = play_key[side].on ;
	player_work[side].pl_io_buff.off = play_key[side].off ;
	player_work[side].pl_io_buff.trg = player_work[side].pl_io_buff.new ^ player_work[side].pl_io_buff.old ;
	player_work[side].pl_io_repeat = play_key[side].repeat ;
	key_repeat( &play_key[side] ) ;
}

/****************************************************************/
/*			Each side's keys played back						*/
/****************************************************************/
void Replay_play_main( void )
{
	int side ;

	if( CS_Pause_Work.pause_flag ) return ;
	for( side = 0 ; side < 2 ; side ++ ) Replay_play_sub( side ) ;
}

/****************************************************************/
/*			No replay											*/
/****************************************************************/
void Replay_stop( void )
{
	Sys->replay_status = 0 ;
}

/*==============================================================*/
/*			The random numbers and the timers started again,	*/
/*			and both sides' keys taken as changed				*/
/*==============================================================*/
static void Replay_common_init( void )
{
	RndInit() ;
	nlRandomSeed( 99 ) ;
	Sys->system_timer = Sys->game_timer = Sys->game_timer0 = Sys->wave_ang = 0 ;
	Sys->slow_busy_flag = 0 ;
	Sys->slow_timer0 = 0 ;
	Sys->slow_timer1 = 0 ;
	Sys->slow_timer2 = 0 ;
	Csw[0].new = 0 ;
	Csw[1].new = 0 ;
}

/****************************************************************/
/*			The replay's end: the keys recorded full, or played	*/
/*			back to their end									*/
/****************************************************************/
int Replay_status( void )
{
	if( Sys->replay_status == REPLAY_REC ){
		if( rec_cnt[0] >= REPLAY_KEY_MAX || rec_cnt[1] >= REPLAY_KEY_MAX ) return -1 ;
	}
	else if( Sys->replay_status == REPLAY_PLAY || Sys->replay_status == REPLAY_NET_PLAY ){
		if( play_cnt[0] > ReplayWork.key_max_idx[0] || play_cnt[1] > ReplayWork.key_max_idx[1] ) return -1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			Does nothing										*/
/****************************************************************/
void replay_dummy( void )
{
}
#else
/*==============================================================*/
/*			Time reads from the ROM and copies in memory, for	*/
/*			the queue's share of each frame						*/
/*==============================================================*/
static void load_speed_set( void )
{
	int i ;
	Sint32 time ;

	memset( &load_w, 0, sizeof( load_w ) ) ;
	time = 0 ;
	for( i = 0 ; i < 8 ; i ++ ){
		nlSysMetricsCpuPowerStart() ;
		cache_inv( LOAD_TEST_ADRS, 0x1000 ) ;
		nlaReadROMDMA( 0x1000000, ( char * )LOAD_TEST_ADRS, 0x1000, 0 ) ;
		time += nlSysMetricsCpuPowerGet() ;
	}
	load_w.rom_speed = time / 8 ;
	time = 0 ;
	for( i = 0 ; i < 8 ; i ++ ){
		nlSysMetricsCpuPowerStart() ;
		memcpy( LOAD_TEST_ADRS, LOAD_TEST_SRC_ADRS, 0x2000 ) ;
		time += nlSysMetricsCpuPowerGet() ;
	}
	load_w.ram_speed = time / 8 ;
}

/****************************************************************/
/*			Empty the queue										*/
/****************************************************************/
void load_init( void )
{
	LOAD_CTRL *ld = &load_w ;

	ld->get = 0 ;
	ld->put = 0 ;
	ld->step = 0 ;
	ld->flag = 0 ;
	ld->done = 0 ;
}

/****************************************************************/
/*			Each frame, read as much of the queue's first		*/
/*			file as the frame's spare time allows				*/
/****************************************************************/
void load_main( void )
{
	LOAD_REQ *req ;
	const FILE_DATA *file ;
	const Uint32 *ram ;
	Uint8 *dst ;
	Sint32 time ;
	Sint32 size ;
	int end ;
	LOAD_CTRL *ld = &load_w ;

	if( ld->get == ld->put ) return ;
	switch( ld->step ){
	case 0:
		ld->step ++ ;
		ld->done = 0 ;
		break ;
	case 1:
		req = &ld_req[ld->get] ;
		file = &stream_tbl[req->no & 0x7fff] ;
		ram = &file_ram_tbl[req->no & 0x7fff] ;
		end = 1 ;
		if( *ram && !( req->no & LOAD_ROM ) ){
			time = 15000 - nlSysMetricsCpuPowerGet() ;
			if( time < ld->ram_speed ) return ;
			time = time / ld->ram_speed * 0x2000 ;
			size = ( file->size + 31 ) / 32 * 32 - ld->done ;
			if( size > time ){
				size = time ;
				end = 0 ;
			}
			dst = req->adrs + ld->done ;
			memcpy( dst, ( Uint8 * )*ram + ld->done, size ) ;
			ld->done += size ;
		} else {
			time = 15000 - nlSysMetricsCpuPowerGet() ;
			if( time < ld->rom_speed ) return ;
			time = time / ld->rom_speed * 0x1000 ;
			size = file->size - ld->done ;
			if( size > time ){
				size = time ;
				end = 0 ;
			}
			dst = req->adrs + ld->done ;
			cache_inv( dst, size ) ;
			nlaReadROMDMA( file->adrs + ld->done, ( char * )dst, size, 0 ) ;
			cache_inv( dst, size ) ;
			ld->done += size ;
		}
		if( end ){
			ld->step = 0 ;
			ld->get ++ ;
			ld->get &= 31 ;
			if( ld->get == ld->put ) ld->flag = 0 ;
		}
		break ;
	}
}

/*==============================================================*/
/*			The country's data, read from the ROM to where it	*/
/*			is kept: Japan's, or the rest's						*/
/*==============================================================*/
#ifdef CVS1
static void country_data_load( void )
{
	if( !conf_country ){
		cache_inv( COUNTRY_DATA0_ADRS, 0x2c000 ) ;
		nlaReadROMDMA( 0x380000, ( char * )COUNTRY_DATA0_ADRS, 0x2c000, 0 ) ;
		cache_purge( COUNTRY_DATA0_ADRS, 0x2c000 ) ;
		cache_inv( COUNTRY_DATA1_ADRS, 0x1000 ) ;
		nlaReadROMDMA( 0x3c0000, ( char * )COUNTRY_DATA1_ADRS, 0x1000, 0 ) ;
		cache_purge( COUNTRY_DATA1_ADRS, 0x1000 ) ;
		cache_inv( COUNTRY_DATA2_ADRS, 0x1000 ) ;
		nlaReadROMDMA( 0x3c2000, ( char * )COUNTRY_DATA2_ADRS, 0x1000, 0 ) ;
		cache_purge( COUNTRY_DATA2_ADRS, 0x1000 ) ;
	} else {
		cache_inv( COUNTRY_DATA0_ADRS, 0x2c000 ) ;
		nlaReadROMDMA( 0x3b0000, ( char * )COUNTRY_DATA0_ADRS, 0x2c000, 0 ) ;
		cache_purge( COUNTRY_DATA0_ADRS, 0x2c000 ) ;
		cache_inv( COUNTRY_DATA1_ADRS, 0x1000 ) ;
		nlaReadROMDMA( 0x3c1000, ( char * )COUNTRY_DATA1_ADRS, 0x1000, 0 ) ;
		cache_purge( COUNTRY_DATA1_ADRS, 0x1000 ) ;
		cache_inv( COUNTRY_DATA2_ADRS, 0x1000 ) ;
		nlaReadROMDMA( 0x3c3000, ( char * )COUNTRY_DATA2_ADRS, 0x1000, 0 ) ;
		cache_purge( COUNTRY_DATA2_ADRS, 0x1000 ) ;
	}
	cache_inv( COUNTRY_DATA3_ADRS, 0xa000 ) ;
	nlaReadROMDMA( 0x3c4000, ( char * )COUNTRY_DATA3_ADRS, 0xa000, 0 ) ;
	cache_purge( COUNTRY_DATA3_ADRS, 0xa000 ) ;
}
#else
static void country_data_load( void )
{
	if( !conf_country ){
		cache_inv( COUNTRY_DATA0_ADRS, 0x31000 ) ;
		nlaReadROMDMA( 0x380000, ( char * )COUNTRY_DATA0_ADRS, 0x31000, 0 ) ;
		cache_purge( COUNTRY_DATA0_ADRS, 0x31000 ) ;
		cache_inv( COUNTRY_DATA1_ADRS, 0x1000 ) ;
		nlaReadROMDMA( 0x3c0000, ( char * )COUNTRY_DATA1_ADRS, 0x1000, 0 ) ;
		cache_purge( COUNTRY_DATA1_ADRS, 0x1000 ) ;
		cache_inv( COUNTRY_DATA2_ADRS, 0x2000 ) ;
		nlaReadROMDMA( 0x3c2000, ( char * )COUNTRY_DATA2_ADRS, 0x2000, 0 ) ;
		cache_purge( COUNTRY_DATA2_ADRS, 0x2000 ) ;
	} else {
		cache_inv( COUNTRY_DATA0_ADRS, 0x31000 ) ;
		nlaReadROMDMA( 0x3b1000, ( char * )COUNTRY_DATA0_ADRS, 0x31000, 0 ) ;
		cache_purge( COUNTRY_DATA0_ADRS, 0x31000 ) ;
		cache_inv( COUNTRY_DATA1_ADRS, 0x1000 ) ;
		nlaReadROMDMA( 0x3c1000, ( char * )COUNTRY_DATA1_ADRS, 0x1000, 0 ) ;
		cache_purge( COUNTRY_DATA1_ADRS, 0x1000 ) ;
		cache_inv( COUNTRY_DATA2_ADRS, 0x2000 ) ;
		nlaReadROMDMA( 0x3c4000, ( char * )COUNTRY_DATA2_ADRS, 0x2000, 0 ) ;
		cache_purge( COUNTRY_DATA2_ADRS, 0x2000 ) ;
	}
}
#endif
#endif

#ifdef CVS1_DC
#define DISC_WORD_CK	disc_word_ck0
#include "disc_word_ck.h"
#endif
