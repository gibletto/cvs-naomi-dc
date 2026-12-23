/* The parts of the Dreamcast library (Shinobi) this game calls: the controllers, the hardware's
   start-up and the timers; on the Dreamcast also the keyboard, the disc, the console's settings
   and the memory cards. */
#ifndef SHINOBI_H
#define SHINOBI_H

#include "types.h"

typedef struct PDS_PERIPHERALINFO {
	Uint32	type;		/* 000: what it is: a bit for each PDD_DEVTYPE_, 0 nothing there */
	Uint8	unk_04[0x76 - 0x4];
	Uint16	max_pow;	/* 076: the most current it draws */
} PDS_PERIPHERALINFO;

typedef struct PDS_PERIPHERAL {
	Uint32	unk_00;
	Uint32	support;	/* 004: the buttons it has */
	Uint32	on;		/* 008: those held */
	Uint8	unk_0c[0x18 - 0xc];
	Uint16	r;		/* 018: how far the right trigger is pulled */
	Uint16	l;		/* 01a: and the left */
	Sint16	x1;		/* 01c: the stick */
	Sint16	y1;
	Uint8	unk_20[0x30 - 0x20];
	PDS_PERIPHERALINFO	*info;	/* 030 */
} PDS_PERIPHERAL;

#define PDD_DEVTYPE_CONTROLLER	1
#define PDD_DEVTYPE_VIBRATION	0x100

/* a vibration pack's setting: its unit, how it vibrates, its power, frequency and steps */
typedef struct PDS_VIBPARAM {
	Uint8	unit;
	Uint8	flag;
	Sint8	power;
	Uint8	freq;
	Uint8	inc;
	Uint8	unk_05[3];
} PDS_VIBPARAM;

#define PDD_DGT_TC	( 1 << 0 )
#define PDD_DGT_TB	( 1 << 1 )
#define PDD_DGT_TA	( 1 << 2 )
#define PDD_DGT_ST	( 1 << 3 )
#define PDD_DGT_KU	( 1 << 4 )
#define PDD_DGT_KD	( 1 << 5 )
#define PDD_DGT_KL	( 1 << 6 )
#define PDD_DGT_KR	( 1 << 7 )
#define PDD_DGT_TZ	( 1 << 8 )
#define PDD_DGT_TY	( 1 << 9 )
#define PDD_DGT_TX	( 1 << 10 )
#define PDD_DGT_TR	( 1 << 16 )
#define PDD_DGT_TL	( 1 << 17 )

/* the keyboard's shift keys, a bit each */
#define PDD_KEY_CTRL_LCTRL	( 1 << 0 )
#define PDD_KEY_CTRL_LSHIFT	( 1 << 1 )
#define PDD_KEY_CTRL_LALT	( 1 << 2 )
#define PDD_KEY_CTRL_LGUI	( 1 << 3 )
#define PDD_KEY_CTRL_RCTRL	( 1 << 4 )
#define PDD_KEY_CTRL_RSHIFT	( 1 << 5 )
#define PDD_KEY_CTRL_RALT	( 1 << 6 )

/* some of its keys' codes, the same on every keyboard */
#define PDD_KEYUS_A	0x04
#define PDD_KEYUS_RETURN	0x28
#define PDD_KEYUS_ESC	0x29
#define PDD_KEYUS_BACKSPACE	0x2a
#define PDD_KEYUS_TAB	0x2b
#define PDD_KEYUS_SPACE	0x2c
#define PDD_KEYUS_BSLASH	0x31
#define PDD_KEYUS_CAPSLOCK	0x39
#define PDD_KEYUS_F1	0x3a
#define PDD_KEYUS_F2	0x3b
#define PDD_KEYUS_F3	0x3c
#define PDD_KEYUS_F4	0x3d
#define PDD_KEYUS_F5	0x3e
#define PDD_KEYUS_F6	0x3f
#define PDD_KEYUS_F7	0x40
#define PDD_KEYUS_F8	0x41
#define PDD_KEYUS_PAUSE	0x48
#define PDD_KEYUS_INSERT	0x49
#define PDD_KEYUS_HOME	0x4a
#define PDD_KEYUS_PGUP	0x4b
#define PDD_KEYUS_DEL	0x4c
#define PDD_KEYUS_END	0x4d
#define PDD_KEYUS_PGDN	0x4e
#define PDD_KEYUS_RIGHT	0x4f
#define PDD_KEYUS_LEFT	0x50
#define PDD_KEYUS_DOWN	0x51
#define PDD_KEYUS_UP	0x52
#define PDD_KEYUS_PAD_NUMLOCK	0x53

/* the first socket of each of the console's four ports */
#define PDD_PORT_A0	0
#define PDD_PORT_B0	6
#define PDD_PORT_C0	12
#define PDD_PORT_D0	18

extern void pdInitPeripheral( Sint32 logic, void *recvbuf, void *sendbuf ) ;
extern PDS_PERIPHERAL *pdGetPeripheral( Uint32 port ) ;
extern void pdExecPeripheralServer( void ) ;
extern PDS_PERIPHERALINFO *pdGetPeripheralInfo( Uint32 port ) ;
extern Sint32 pdVibMxIsReady( Uint32 port ) ;
extern Sint32 pdVibMxStart( Uint32 port, const PDS_VIBPARAM *param ) ;
extern Sint32 pdVibMxStop( Uint32 port ) ;

extern void syHwInit_NAOMI( void ) ;
extern void syHwInit2( void ) ;

/* the general timer */
extern void syTmrGenSetClock( Uint32 clock ) ;
extern void syTmrGenStart( void ) ;
extern Uint32 syTmrGenGetCount( void ) ;
extern Uint32 syTmrGenCountToMicro( Uint32 count, Sint32 clock_no ) ;

/* the free-running timer */
extern Uint32 syTmrGetCount( void ) ;
extern Uint32 syTmrDiffCount( Uint32 a, Uint32 b ) ;
extern Uint32 syTmrCountToMicro( Uint32 count ) ;

/* what syCblCheck finds on the video cable */
#define SYE_CBL_NTSC	0
#define SYE_CBL_VGA	1
#define SYE_CBL_PAL	2

extern Sint32 syCblCheck( void ) ;

/* the Dreamcast program's own calls: the keyboard, the disc, the console's settings and clock, the
   start-up and the way out */
extern void pdExitPeripheral( void ) ;
extern void pdKbdInit( void ) ;
extern void pdKbdExit( void ) ;

typedef struct PDS_KEYBOARDINFO {	/* a keyboard's state */
	Uint8	ctrl;		/* 000: the shift keys held */
	Uint8	unk_01;
	Uint8	key[6];		/* 002: the keys down */
} PDS_KEYBOARDINFO;

extern const PDS_KEYBOARDINFO *pdKbdGetData( Uint32 port ) ;

/* the disc's files (gdFs) */
typedef struct GDS_FS_HANDLE *GDFS ;	/* an open file */
typedef void ( *GDFS_ERRFUNC )( void *obj, Sint32 err ) ;

/* what a file is doing (gdFsGetStat) */
#define GDD_STAT_BUSY	4

/* the errors that mean the disc is gone */
#define GDD_ERR_OK	0
#define GDD_ERR_TRAYOPEND	( -23 )	/* the door was opened */
#define GDD_ERR_UNITATTENT	( -33 )	/* the disc was changed */

/* the drive (gdFsGetDrvStat) */
#define GDD_DRVSTAT_OPEN	6
#define GDD_DRVSTAT_NODISC	7

extern Sint32 gdFsInit( Sint32 max_open, void *work, Sint32 max_dirent, void *dirbuf ) ;
extern void gdFsFinish( void ) ;
extern Sint32 gdFsGetStat( GDFS gdfs ) ;
extern GDFS gdFsGetSysHn( void ) ;	/* the library's own handle, which the drive requests use */
extern Sint32 gdFsGetDrvStat( void ) ;
extern Sint32 gdFsReqDrvStat( void ) ;
extern void gdFsEntryErrFuncAll( GDFS_ERRFUNC func, void *obj ) ;

/* the console's settings in its flash memory */
extern Sint32 syCfgInit( void *work ) ;
extern Sint32 syCfgExit( void ) ;
extern Sint32 syCfgSetSoundMode( Sint32 mode ) ;
extern Sint32 syCfgGetSoundMode( Sint32 *mode ) ;
extern Sint32 syCfgGetIndividualID( Sint8 *id ) ;

extern Sint32 syRtcInit( void ) ;

extern void *_ISTACK_END ;	/* the top of the interrupts' stack, from the start-up module */
extern void syStartGlobalConstructor( void ) ;
extern void syStartGlobalDestructor( void ) ;
extern void syHwInit( void ) ;
extern void syHwFinish( void ) ;
extern void syMallocInit( void *heap, Uint32 size ) ;
extern void syMallocFinish( void ) ;
extern void syBtExit( void ) ;	/* back to the console's own menu */

/* the clock */
typedef struct SYS_RTC_DATE {
	Uint16	year;
	Uint8	month, day, hour, minute, second, dayofweek;
	Uint8	ageofmoon;
} SYS_RTC_DATE;

extern Sint32 syRtcGetDate( SYS_RTC_DATE *date ) ;

/* a memory card's screen */
extern Sint32 pdVmsLcdIsReady( Uint32 id ) ;
extern Sint32 pdLcdGetDirection( Uint32 id ) ;
extern Sint32 pdVmsLcdWrite( Uint32 id, Uint8 *bitmap, Sint32 dir ) ;

/* the backup library: what a call finds out about a file, and the header a file is made from */
typedef struct BU_FILE_INFO {
	Uint8	unk_00[10];
	Uint16	year;		/* 00a: when the file was saved */
	Uint8	month, day, hour, minute, second, week;
	Uint8	unk_13;
} BU_FILE_INFO;

typedef struct BU_FILE_HEAD {
	char	vms_name[18];	/* 000: the name the card's menu shows */
	char	comment[34];	/* 012 */
	Uint8	pal[16];	/* 034 */
	void	*icon;		/* 044: the icon's colours */
	void	*icon_data;	/* 048: and its pixels */
	Uint16	icon_cnt;	/* 04c */
	Uint16	icon_spd;	/* 04e */
	Sint32	visual_data;	/* 050 */
	Uint16	visual_type;	/* 054 */
	void	*data;		/* 058: what is saved */
	Uint32	size;		/* 05c: and its size */
} BU_FILE_HEAD;

#define BU_ERR_BUSY		( -255 )	/* 0xff01 */
#define BU_ERR_03		( -253 )	/* 0xff03 */
#define BU_ERR_NOT_FOUND	( -251 )	/* 0xff05 */
#define BU_ERR_BAD_IMAGE	( -224 )	/* 0xff20: buAnalyzeBackupFileImage found no header */

extern Sint32 buInit( Sint32 blocks, Sint32 drives, void *work, void ( *func )( void ) ) ;
extern Sint32 buSetCompleteCallback( Sint32 ( *func )( Sint32, Sint32, Sint32, Sint32 ) ) ;
extern Sint32 buMountDisk( Sint32 port, void *work, Sint32 size ) ;
extern Sint32 buUnmount( Sint32 port ) ;
extern Sint32 buGetDiskFree( Sint32 port, Sint32 type ) ;
extern Sint32 buIsExistFile( Sint32 port, const char *name ) ;
extern Sint32 buGetFileInfo( Sint32 port, const char *name, BU_FILE_INFO *info ) ;
extern Sint32 buGetFileSize( Sint32 port, const char *name ) ;
extern Sint32 buLoadFile( Sint32 port, const char *name, void *buf, Uint32 blocks ) ;
extern Sint32 buSaveFile( Sint32 port, const char *name, void *image, Uint32 blocks, void *date, Uint32 flag ) ;
extern Sint32 buMakeBackupFileImage( void *image, BU_FILE_HEAD *head ) ;
extern Sint32 buAnalyzeBackupFileImage( BU_FILE_HEAD *head, void *image ) ;

/* the cache written back or emptied (cache.src) */
extern void cache_purge( void *adrs, Uint32 size ) ;
extern void cache_inv( void *adrs, Uint32 size ) ;

#endif
