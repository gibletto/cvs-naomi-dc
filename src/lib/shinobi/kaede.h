/* kaede.h: what kdapi_.c needs of the Maple library (kd*): a device's state, what it can do, and the driver's modes. */
#ifndef KAEDE_H
#define KAEDE_H

#include "types.h"

/* the first socket of each port */
#define KDD_DEV_A0	0
#define KDD_DEV_B0	6
#define KDD_DEV_C0	12
#define KDD_DEV_D0	18

/* what a device can do, a bit each */
#define KDD_FUNC_CONTROLLER	0x00000001
#define KDD_FUNC_STORAGE	0x00000002
#define KDD_FUNC_LCD		0x00000004
#define KDD_FUNC_TIMER		0x00000008
#define KDD_FUNC_SOUNDINPUT	0x00000010
#define KDD_FUNC_ARGUN		0x00000020
#define KDD_FUNC_LIGHTGUN	0x00000080
#define KDD_FUNC_VIBRATION	0x00000100

#define KDD_RES_DATATRANSFER	0x08	/* a response: the data asked for */

/* driver modes of kdSetDriverMode */
#define KDD_MODE_OPTIMIZE	0
#define KDD_MODE_NOPCOUNT	1
#define KDD_MODE_TIMEOUT	2
#define KDD_MODE_SPEED		3
#define KDD_MODE_DREQCOUNT	4
#define KDD_MODE_DEVENDIAN	5
#define KDD_MODE_DEBUG		6
#define KDD_MODE_ROOTPLAY	7
#define KDD_MODE_GUNMODE	8
#define KDD_MODE_AUTOFLASH	9

/* a port's state, as the driver keeps it */
typedef struct {
	Uint32	unk_00[2];
} KDS_PORT;

/* a device's state, copied from the driver's each frame */
typedef struct {
	Uint8	on;
	Uint8	old;
	Uint8	connect;
	Uint8	remove;
	Uint8	response;
	Uint8	dst_ap;
	Uint8	src_ap;
	Uint8	datasize;
	void	*recvdata;
	Sint32	errcode;
	Uint8	unk_10[8];
} KDS_DEVICE;

/* what a device says it is: its functions, and four bytes on each of up to three */
typedef struct {
	Uint32	function;
	Uint8	fd[3][4];
	Uint8	unk_10[0x68];
} KDS_DEVICEINFO;

/* those four bytes read, a struct for each function */
typedef struct {
	Uint32	button;
} KDS_CONTROLLERINFO;

typedef struct {
	Uint16	partition;
	Uint16	blocksize;
	Uint16	writecount;
	Uint8	direction;
	Uint8	normally;
} KDS_LCDINFO;

typedef struct {
	Uint16	partition;
	Uint16	blocksize;
	Uint16	writecount;
	Uint16	readcount;
	Uint16	removable;
	Uint16	unk_0a;
} KDS_STORAGEINFO;

typedef struct {
	Uint8	write_timer;
	Uint8	read_timer;
	Uint8	button;
	Uint8	alarm;
} KDS_TIMERINFO;

typedef struct {
	Uint32	function;
} KDS_SIPINFO;

typedef struct {
	Uint32	button;
} KDS_GUNINFO;

typedef struct {
	Uint32	vn;
	Uint32	se;
} KDS_VIBRATIONINFO;

/* the frames sent and received, and what went wrong */
typedef struct {
	Uint32	send_count;
	Uint32	recv_count;
	Uint32	vbin_count;
	Uint32	dmaend_count;
	Uint32	cannot_send_count;
	Uint32	unk_14;
	Uint32	total_vover_count;
	Uint32	error_count[4];
	Uint16	send_line[2];
	Uint16	recv_line[2];
	Uint16	vover_count[2];
	Uint32	job_blocked_count;
	Uint32	unk_3c;
} KDS_SYSTEMINFO;

/* called once a command is answered */
typedef void ( *KD_CALLBACK )( Sint32 device, Sint32 seqno, KDS_DEVICE *dev, KDS_DEVICEINFO *info );

/* those called above their definitions */
extern Sint32 kdSendFrame( void );
extern Sint32 kdRecvFrame( void );
extern const KDS_DEVICE *kdGetDevice( Sint32 device );
extern const KDS_DEVICEINFO *kdGetDeviceInfo( Sint32 device );
extern Sint32 kdGetStatus( Sint32 device, Sint32 seq );

#endif
