/* libsnd: the NAOMI library's sound driver calls, in its version 0.95 of Feb 2000. Loads the
   sound CPU's program and the sound packs into the AICA's memory and talks to the driver through
   a mailbox there, a word at a time over the G2 bus; sets up the streams, and copies blocks into
   the sound memory by the G2 bus's DMA. */
#include "nlsnd.h"

/* the sound memory as the main CPU sees it, the G2 bus's view of it, and the uncached area */
#define NLSND_RAM	0xA0800000
#define NLSND_G2_BASE	0x5F800000
#define P2_AREA		0xA0000000

/* the AICA's registers: the sound CPU's reset, the memory mode and the interrupts */
#define G2_STATUS	( ( volatile Uint32 * )0xA05F688C )
#define SND_CTRL	( ( Uint32 * )0xA0702C00 )
#define SND_MODE	( ( Uint32 * )0xA0702800 )
#define SND_INT		( ( Uint32 * )0xA070289C )

/* the mailbox words */
#define SND_RAM_MODE	( ( Uint32 * )0xA0800050 )
#define SND_READY	( ( Uint32 * )0xA080005C )
#define SND_PORT_ID( port )	( ( Uint32 * )0xA0800060 + ( port ) )
#define SND_MEM_SIZE	( ( Uint32 * )0xA0800088 )
#define SND_STREAM_MEM	( ( Uint32 * )0xA080008C )
#define SND_MOVE_DST	( ( Uint32 * )0xA0800090 )
#define SND_MOVE_SRC	( ( Uint32 * )0xA0800094 )
#define SND_MOVE_SIZE	( ( Uint32 * )0xA0800098 )
#define SND_STREAM_MONO	( ( Uint32 * )0xA08000A0 )
#define SND_STREAM_STEREO	( ( Uint32 * )0xA08000A4 )
#define SND_STREAM_UNIT	( ( Uint32 * )0xA08000A8 )
#define SND_LOAD_GO	( ( Uint32 * )0xA08000B0 )
#define SND_LOAD_ACK	( ( Uint32 * )0xA08000B4 )
#define SND_STATUS	( ( Uint32 * )0xA08000E8 )
#define SND_REQ_COUNT	( ( Uint32 * )0xA08000EC )
#define SND_RING_BASE	( ( Uint32 * )0xA0800400 )
#define SND_RING_END	( ( Uint32 * )0xA0800500 )

/* the driver's word for where its table of its state is, read by offset from its header */
#define SND_DRV_INFO_OFS	0xC8

/* the word of a pack's head in the sound memory that says how much room it takes */
#define SND_PACK_SIZE( start )	( ( Uint32 * )( ( start ) + 8 ) )

/* how many ports hold a pack, how many streams there are and how many handles of copies */
#define SND_PORTS	8
#define SND_STREAMS	8
#define SND_G2_HANDLES	16

/* how many polls of the mailbox before giving up (a block move may take longer, the keys of a
   stream's channels less) */
#define SND_TIMEOUT	0x400000
#define SND_MOVE_TIMEOUT	0x1000000
#define SND_KEY_TIMEOUT	0x40000

#define SND_ERR_TIMEOUT	-256

/* the oldest driver the library takes: its version, a thousand times over */
#define SND_DRIVER_MIN	0x6f4

/* the requests: the bit that marks one, the status, the one that has the driver take a pack and
   the ones of the streams (their number in the bits above the code) */
#define SND_REQ_VALID	0x80
#define SND_REQ_STATUS	0x2000a0
#define SND_REQ_PACK	0x18a0
#define SND_REQ_STREAM_INIT	0xa1
#define SND_REQ_STREAM( s, code )	( ( ( Sint16 )( s ) << 12 ) + ( code ) )
#define SND_REQ_STREAM_START	0x1a1
#define SND_REQ_STREAM_STOP	0x2a1

/* the system commands: the volumes, the fades and the rest, by their codes */
#define SND_TOTAL_VOLUME	0x01a0
#define SND_SYS_02A0		0x02a0
#define SND_SYS_03A0		0x03a0
#define SND_SONG_VOLUME		0x04a0
#define SND_SYS_05A0		0x05a0
#define SND_SYS_06A0		0x06a0
#define SND_SYS_07A0		0x07a0
#define SND_FADE_IN		0x09a0
#define SND_FADE_OUT		0x0aa0
#define SND_SE_VOLUME		0x10a0
#define SND_SYS_11A0		0x11a0
#define SND_SYS_19A0		0x19a0
#define SND_SYS_1BA0		0x1ba0
#define SND_SYS_1CA0		0x1ca0
#define SND_SYS_28A0		0x28a0
#define SND_SYS_29A0		0x29a0
#define SND_SYS_30A0		0x30a0

/* the system commands with their parameter: the one
   sent before a port's pack is reloaded */
#define SND_SYS_RELOAD		0x1100a0

/* the commands of a MIDI channel */
#define SND_MIDICH_01B0		0x01b0
#define SND_MIDICH_02B0		0x02b0
#define SND_MIDICH_07B0		0x07b0
#define SND_MIDICH_0AB0		0x0ab0
#define SND_MIDICH_0CB0		0x0cb0
#define SND_MIDICH_0DB0		0x0db0
#define SND_MIDICH_VOLUME	0x27b0
#define SND_MIDICH_PAN		0x2ab0
#define SND_MIDICH_2CB0		0x2cb0
#define SND_MIDICH_2DB0		0x2db0
#define SND_MIDICH_40B0		0x40b0
#define SND_MIDICH_41B0		0x41b0
#define SND_MIDICH_78B0		0x78b0
#define SND_MIDICH_7BB0		0x7bb0

/* the commands of the ICS, the FX and the GD-ROM's sound */
#define SND_ICS_00A5		0x00a5
#define SND_ICS_00A6		0x00a6
#define SND_ICS_00A7		0x00a7
#define SND_ICS_10A5		0x10a5
#define SND_ICS_10A7		0x10a7
#define SND_ICS_20A5		0x20a5
#define SND_ICS_30A5		0x30a5
#define SND_ICS_40A5		0x40a5
#define SND_ICS_50A5		0x50a5
#define SND_ICS_70A5		0x70a5
#define SND_FX_00A4		0x00a4
#define SND_FX_10A4		0x10a4
#define SND_FX_20A4		0x20a4
#define SND_FX_70A4		0x70a4
#define SND_GD_00A3		0x00a3

/* a load or free by slices: the step in the low byte, and what it does above it (a copy from
   memory, a free, or a pack the caller writes), and whether it writes the room the pack takes
   into its head at the end */
#define SND_LOAD_STEP		0x00ff
#define SND_LOAD_MODE		0x7f00
#define SND_LOAD_COPY		0x0000
#define SND_LOAD_FREE		0x0100
#define SND_LOAD_WRITE		0x1000
#define SND_LOAD_LOCK		0x8000
#define SND_LOAD_WRITING	( SND_LOAD_WRITE | 4 )

/* the stream's buffers as the driver shares them out */
#define SND_STREAM_MAX_SIZE	0x4000

/* the state of a handle of a copy that is open */
#define SND_G2_OPEN		0x0001

/* what a handle's copy is doing: done */
#define SND_G2_DONE		0x100

/* the driver's table of where the parts of its state are (from NLSND_RAM), and the status of its
   last sequence */
typedef struct SNDINFO {
	Uint32	pack;		/* the packs' settings, 8 words each */
	Uint32	midich;		/* each port's MIDI channels, 16 words each */
	Uint32	ch;		/* the channels' settings, 16 words each */
	Uint32	song;		/* the songs, 12 words each */
	Sint32	seq_status;
} SNDINFO;

/* a port's pack in the sound memory: its id, where it starts and how much room it takes */
typedef struct SNDSLOT {
	Sint32	id;		/* -1 when free */
	Uint32	start;
	Sint32	size;
} SNDSLOT;

/* what the main CPU shares with the driver of a stream, in the mailbox */
typedef struct SNDSTREAMBOX {
	Uint32	status;		/* 0x40 and 0x80 while the driver plays it */
	Uint32	ch[2];		/* the addresses of its channels' registers */
	Uint32	buf[2];		/* where its buffers are in the sound memory */
	Uint32	pos;		/* where the driver is in them */
	Uint32	unk_18[2];
	SNDSTREAMHD hd;
} SNDSTREAMBOX;

#define SND_STREAM_BOX	( ( SNDSTREAMBOX * )0xA0800100 )

/* a stream: its state, its format and where its buffers and its words in the mailbox are */
typedef struct SNDSTREAM {
	Sint8	state;		/* -1 when there is none, 0 when free and 1 when open */
	Sint8	playing;
	Sint16	bits;
	Uint32	buf[2];		/* its buffers, as the main CPU sees them */
	Uint32	freq;
	Uint32	*pos;		/* its words in the mailbox */
	Uint32	*ch;
	SNDSTREAMBOX *box;
} SNDSTREAM;

/* a load or free by slices that nlsndPackLoadStatus goes on with */
typedef struct SNDLOAD {
	Sint32	state;
	Sint32	chunk;		/* how many words a step moves */
	Uint32	size;		/* the room the pack takes, its negative for a free */
	Uint32	left;		/* how many bytes are still to move */
	Sint32	after;		/* how many bytes of packs are behind it, that move to make room */
	Uint8	*src;
	Sint32	dst;
	Uint32	start;		/* where its pack starts in the sound memory */
	Sint32	unk_20;
} SNDLOAD;

const char nlsnd_version[] = "libsnd0.95-20000201";
static const char nlsnd_tag[] = "DTPK";

static volatile Sint32 snd_busy;
static Uint32 *snd_ring;
static SNDINFO *snd_info;
static Uint32 snd_base;
static Uint32 *snd_free_top;	/* the driver's word for the first byte of sound memory it leaves free */
static Uint32 snd_ram_size;
static Sint32 snd_used;
static Sint32 snd_stream_size;
static SNDLOAD snd_load_work;
static SNDLOAD *snd_load;
static Sint32 snd_g2_mode;
static Uint32 snd_driver_version;
static SNDSTREAM snd_stream[SND_STREAMS];
static SNDSLOT snd_slot[SND_PORTS];
static SNDG2HANDLE snd_g2_handle[SND_G2_HANDLES];

/* Writes a word of the AICA's memory or registers, once the G2 bus has room. */
Sint32 nlsndG2Write( Sint32 data, void *adr )
{
	while ( *G2_STATUS & 0x31 )
		;
	*( volatile Uint32 * )adr = data;
	return 0;
}

/* Reads one. */
Sint32 nlsndG2Read( void *adr )
{
	while ( *G2_STATUS & 0x31 )
		;
	return *( volatile Uint32 * )adr;
}

/* Writes a block of words. */
Sint32 nlsndG2WriteBlock( register volatile Uint32 *src, register Uint32 *dst, Sint32 num )
{
	Sint32 i;

	for ( i = 0 ; i < num ; i++, src++, dst++ )
		nlsndG2Write( *src, dst );
	return 0;
}

/* The steps of a pack load: has the driver take the request of a pack, */
Sint32 nlsnd_PL_WaitRequest( void )
{
	Sint32 i;

	for ( i = 0 ; i < SND_TIMEOUT ; i++ )
		if ( nlsndSeqRequest( SND_REQ_PACK ) == 0 )
			return 0;
	return SND_ERR_TIMEOUT;
}

/* waits for it to be ready for the pack, */
Sint32 nlsnd_PL_WaitAica1( void )
{
	Sint32 i;

	for ( i = 0 ; i < SND_TIMEOUT ; i++ )
		if ( nlsndG2Read( SND_LOAD_ACK ) )
			return 0;
	return SND_ERR_TIMEOUT;
}

/* waits for the packs behind it to have moved, */
Sint32 nlsnd_PL_WaitBlockMove( void )
{
	Sint32 i;

	for ( i = 0 ; i < SND_MOVE_TIMEOUT ; i++ )
		if ( nlsndBlockMoveStatus() == 0 )
			return 0;
	return SND_ERR_TIMEOUT;
}

/* and tells it the pack is there, and waits for it to have taken it. */
Sint32 nlsnd_PL_WaitAica2andGo( void )
{
	Sint32 i;

	nlsndG2Write( 1, SND_LOAD_GO );
	for ( i = 0 ; i < SND_TIMEOUT ; i++ )
		if ( nlsndG2Read( SND_LOAD_ACK ) == 0 )
			goto done;
	return SND_ERR_TIMEOUT;
done:
	nlsndG2Write( 0, SND_LOAD_GO );
	return 0;
}

/* Has the driver move a block of the sound memory. */
Sint32 nlsndBlockMove( Uint32 dst, Uint32 src, Uint32 size )
{
	Sint32 i;
	Sint32 j;

	nlsndG2Write( dst + NLSND_G2_BASE, SND_MOVE_DST );
	nlsndG2Write( src + NLSND_G2_BASE, SND_MOVE_SRC );
	nlsndG2Write( size, SND_MOVE_SIZE );
	for ( i = 0 ; i < SND_TIMEOUT ; i++ )
		if ( nlsndG2Read( SND_MOVE_SIZE ) )
			goto ready;
	goto timeout;
ready:
	for ( j = 0 ; j < SND_TIMEOUT ; j++ )
		if ( nlsndSeqRequest( SND_REQ_STATUS ) == 0 )
			goto done;
timeout:
	return SND_ERR_TIMEOUT;
done:
	return 0;
}

/* Whether the block move is still going on. */
Sint32 nlsndBlockMoveStatus( void )
{
	if ( nlsndG2Read( SND_MOVE_SIZE ) )
		return 1;
	return 0;
}

/* Checks a pack and its port before it is loaded: the pack's tag, the port's number and use, the
   room in the sound memory (size, when given, is the room the load takes) and a load in progress. */
Sint32 nlsndCheckPackLoadError( SNDPACKHD *pack, Sint32 port, Sint32 size )
{
	const char *tag;
	const char *magic;
	Sint32 i;
	Sint32 mem;
	Sint32 len;

	if ( port < 0 || port >= SND_PORTS )
		return -1;
	magic = pack->magic;
	tag = nlsnd_tag;
	for ( i = 0 ; i < 4 ; i++ )
		if ( *magic++ != *tag++ )
			return -2;
	if ( snd_slot[port].id != -1 )
		return -3;
	len = pack->size;
	mem = nlsndG2Read( SND_MEM_SIZE );
	if ( size != 0 ) {
		if ( ( size & 3 ) != 0 || size < len )
			return -6;
		else
			len = size;
	}
	if ( len + snd_used > mem )
		return -4;
	if ( snd_load->state )
		return -5;
	return 0;
}

/* The same before a pack is reloaded into the port that holds one, in the room it has. */
Sint32 nlsndCheckPackReloadError( SNDPACKHD *pack, Sint32 port )
{
	Sint32 size;
	const char *tag;
	char *magic;
	Sint32 i;

	if ( port < 0 || port >= SND_PORTS )
		return -1;
	magic = pack->magic;
	tag = nlsnd_tag;
	for ( i = 0 ; i < 4 ; i++ )
		if ( *magic++ != *tag++ )
			return -2;
	if ( snd_slot[port].id == -1 )
		return -3;
	size = pack->size;
	if ( snd_slot[port].size < size )
		return -4;
	if ( snd_load->state )
		return -5;
	return 0;
}

/* Puts a pack into its port's slot, after the packs before it, and moves the packs behind it up
   by its size. Gives back where it starts and, in *after, how long the packs behind it are. */
Uint32 nlsndPackLoadInit( Sint32 port, Sint32 id, Sint32 size, Sint32 *after )
{
	Sint32 i;
	Uint32 start;
	Sint32 behind;

	snd_used += size;
	snd_slot[port].id = id;
	snd_slot[port].size = size;
	nlsndG2Write( id, SND_PORT_ID( port ) );
	start = behind = 0;
	for ( i = port - 1 ; i >= 0 ; i-- ) {
		if ( snd_slot[i].id != -1 ) {
			start = snd_slot[i].start + snd_slot[i].size;
			break;
		}
	}
	if ( start == 0 )
		start = snd_base;
	snd_slot[port].start = start;
	for ( i = port + 1 ; i < SND_PORTS ; i++ ) {
		if ( snd_slot[i].id != -1 ) {
			behind += snd_slot[i].size;
			snd_slot[i].start += size;
		}
	}
	*after = behind;
	return start;
}

/* Checks a port before its pack is freed: the port's number, that it holds a pack and that no
   load is going on. */
Sint32 nlsndCheckPackFreeError( Sint32 port )
{
	if ( port < 0 || port >= SND_PORTS )
		return -1;
	if ( snd_slot[port].id == -1 )
		return -2;
	if ( snd_load->state )
		return -3;
	return 0;
}

/* Takes a pack out of its port's slot and moves the packs behind it down by its size. Gives back
   where the first of them started and, in *after, how long they are. */
Uint32 nlsndPackFreeInit( Sint32 port, Sint32 size, Sint32 *after )
{
	Sint32 i;
	Uint32 first;
	Sint32 behind;

	snd_used -= size;
	snd_slot[port].id = -1;
	nlsndG2Write( -1, SND_PORT_ID( port ) );
	first = behind = 0;
	for ( i = port + 1 ; i < SND_PORTS ; i++ ) {
		if ( snd_slot[i].id != -1 ) {
			if ( first == 0 )
				first = snd_slot[i].start;
			behind += snd_slot[i].size;
			snd_slot[i].start -= size;
		}
	}
	*after = behind;
	return first;
}

/* Starts the sound CPU with its program, for the memory of a board (0 for 2M, 0x200 for 8M). */
Sint32 nlsndInit( SNDDRIVER *driver, Sint32 mode )
{
	Uint32 size;
	Sint32 i;
	Sint32 val;
	Sint32 p;
	Uint32 *port_id;
	Uint32 *ctrl;

	snd_driver_version = nlsndG2Read( &driver->version );
	if ( snd_driver_version < SND_DRIVER_MIN )
		return -1;
	if ( mode == 0 )
		snd_ram_size = 0x200000;
	else if ( mode == 0x200 )
		snd_ram_size = 0x800000;
	else
		return -2;
	ctrl = SND_CTRL;
	if ( 0 )
		nlsndG2Read( ctrl );	/* makes no code */
	val = nlsndG2Read( ctrl );
	val = ( val & 0xfffe ) | 1;
	nlsndG2Write( val, ctrl );
	nlsndG2Write( mode, SND_MODE );
	val = nlsndG2Read( ctrl );
	val = ( val & 0xfffe ) | 1;
	nlsndG2Write( val, ctrl );
	size = nlsndG2Read( &driver->size );
	nlsndG2WriteBlock( ( Uint32 * )driver, ( void * )NLSND_RAM, size >> 2 );
	nlsndG2Write( mode, SND_RAM_MODE );
	port_id = SND_PORT_ID( 0 );
	for ( p = SND_PORTS ; p > 0 ; p-- ) {
		nlsndG2Write( -1, port_id );
		port_id++;
	}
	val = nlsndG2Read( ctrl );
	val &= 0xfffe;
	nlsndG2Write( val, ctrl );
	for ( i = 0 ; i < SND_PORTS ; i++ ) {
		snd_slot[i].id = -1;
		snd_slot[i].start = 0;
		snd_slot[i].size = 0;
	}
	for ( i = 0 ; i < SND_STREAMS ; i++ ) {
		snd_stream[i].state = -1;
		snd_stream[i].playing = 0;
		snd_stream[i].buf[0] = snd_stream[i].buf[1] = -1;
	}
	snd_base = driver->base_ofs + NLSND_RAM;
	snd_free_top = ( Uint32 * )( driver->free_ofs + NLSND_RAM + 0x10 );
	snd_info = ( SNDINFO * )( *( Uint32 * )( ( Uint32 )driver + SND_DRV_INFO_OFS ) + NLSND_RAM );
	snd_ring = SND_RING_BASE;
	snd_used = 0;
	snd_busy = 0;
	snd_load = &snd_load_work;
	snd_load->state = 0;
	for ( i = 0 ; i < SND_TIMEOUT ; i++ )
		if ( nlsndG2Read( SND_READY ) )
			goto ready;
	return SND_ERR_TIMEOUT;
ready:
	val = nlsndG2Read( SND_INT );
	val &= 0x7f7;
	nlsndG2Write( val, SND_INT );
	return 0;
}

/* Loads a pack into a port, and waits for the driver to take it. */
Sint32 nlsndPackLoad( SNDPACKHD *pack, Sint32 port )
{
	Sint32 error;
	Sint32 after;
	Uint32 start;
	Uint32 size;

	if ( ( error = nlsndCheckPackLoadError( pack, port, 0 ) ) != 0 )
		return error;
	size = pack->size;
	start = nlsndPackLoadInit( port, pack->id, size, &after );
	if ( ( error = nlsnd_PL_WaitRequest() ) != 0 )
		return error;
	if ( ( error = nlsnd_PL_WaitAica1() ) != 0 )
		return error;
	if ( after ) {
		if ( ( error = nlsndBlockMove( start, start + size, after ) ) != 0 )
			return error;
		if ( ( error = nlsnd_PL_WaitBlockMove() ) != 0 )
			return error;
	}
	nlsndG2WriteBlock( ( Uint32 * )pack, ( void * )start, size >> 2 );
	if ( ( error = nlsnd_PL_WaitAica2andGo() ) != 0 )
		return error;
	return 0;
}

/* The same in a room of the size asked for, that a bigger pack can be reloaded into later. */
Sint32 nlsndPackLoadLock( SNDPACKHD *pack, Sint32 port, register Sint32 lock )
{
	Sint32 error;
	Sint32 after;
	Uint32 start;
	Uint32 size;

	if ( lock == 0 )
		return -6;
	if ( ( error = nlsndCheckPackLoadError( pack, port, lock ) ) != 0 )
		return error;
	size = pack->size;
	start = nlsndPackLoadInit( port, pack->id, lock, &after );
	if ( ( error = nlsnd_PL_WaitRequest() ) != 0 )
		return error;
	if ( ( error = nlsnd_PL_WaitAica1() ) != 0 )
		return error;
	if ( after ) {
		if ( ( error = nlsndBlockMove( start, start + lock, after ) ) != 0 )
			return error;
		if ( ( error = nlsnd_PL_WaitBlockMove() ) != 0 )
			return error;
	}
	nlsndG2WriteBlock( ( Uint32 * )pack, ( void * )start, size >> 2 );
	nlsndG2Write( lock, SND_PACK_SIZE( start ) );
	if ( ( error = nlsnd_PL_WaitAica2andGo() ) != 0 )
		return error;
	return 0;
}

/* Puts a pack in the place of a port's pack, in the room that one has. */
Sint32 nlsndPackReload( SNDPACKHD *pack, Sint32 port )
{
	Sint32 error;
	Sint32 i;
	Sint32 id;
	Uint32 size;

	if ( ( error = nlsndCheckPackReloadError( pack, port ) ) != 0 )
		return error;
	for ( i = 0 ; i < SND_TIMEOUT ; i++ )
		if ( nlsndSystemControl( port, SND_SYS_RELOAD, 0 ) == 0 )
			goto stopped;
	return SND_ERR_TIMEOUT;
stopped:
	size = pack->size;
	id = pack->id;
	snd_slot[port].id = id;
	*( volatile Uint32 * )SND_PORT_ID( port ) = id;	/* without waiting for the bus */
	if ( ( error = nlsnd_PL_WaitRequest() ) != 0 )
		return error;
	if ( ( error = nlsnd_PL_WaitAica1() ) != 0 )
		return error;
	nlsndG2WriteBlock( ( Uint32 * )pack, ( void * )snd_slot[port].start, size >> 2 );
	nlsndG2Write( snd_slot[port].size, SND_PACK_SIZE( snd_slot[port].start ) );
	if ( ( error = nlsnd_PL_WaitAica2andGo() ) != 0 )
		return error;
	return 0;
}

/* Starts a load in the background: nlsndPackLoadStatus moves the pack chunk words at a time. */
Sint32 nlsndPackLoadBG( SNDPACKHD *pack, Sint32 port, Sint32 chunk )
{
	Sint32 error;
	Sint32 size;
	Sint32 after;

	if ( ( error = nlsndCheckPackLoadError( pack, port, 0 ) ) != 0 )
		return error;
	size = pack->size;
	snd_load->dst = nlsndPackLoadInit( port, pack->id, size, &after );
	snd_load->src = ( Uint8 * )pack;
	snd_load->state = SND_LOAD_COPY | 1;
	snd_load->chunk = chunk;
	snd_load->size = snd_load->left = size;
	snd_load->after = after;
	return 0;
}

/* The same in a room of the size asked for. */
Sint32 nlsndPackLoadLockBG( SNDPACKHD *pack, Sint32 port, Sint32 chunk, Sint32 lock )
{
	Sint32 error;
	Sint32 size;
	Sint32 after;

	if ( lock == 0 )
		return -6;
	if ( ( error = nlsndCheckPackLoadError( pack, port, lock ) ) != 0 )
		return error;
	size = lock;
	snd_load->dst = snd_load->start = nlsndPackLoadInit( port, pack->id, size, &after );
	snd_load->src = ( Uint8 * )pack;
	snd_load->state = SND_LOAD_LOCK | SND_LOAD_COPY | 1;
	snd_load->chunk = chunk;
	snd_load->size = lock;
	snd_load->left = pack->size;
	snd_load->after = after;
	return 0;
}

/* The same for a reload. */
Sint32 nlsndPackReloadBG( SNDPACKHD *pack, Sint32 port, Sint32 chunk )
{
	Sint32 error;
	Sint32 i;
	Sint32 id;

	if ( ( error = nlsndCheckPackReloadError( pack, port ) ) != 0 )
		return error;
	for ( i = 0 ; i < SND_TIMEOUT ; i++ )
		if ( nlsndSystemControl( port, SND_SYS_RELOAD, 0 ) == 0 )
			goto stopped;
	return SND_ERR_TIMEOUT;
stopped:
	id = pack->id;
	snd_slot[port].id = id;
	nlsndG2Write( id, SND_PORT_ID( port ) );
	snd_load->dst = snd_load->start = snd_slot[port].start;
	snd_load->src = ( Uint8 * )pack;
	snd_load->state = SND_LOAD_LOCK | SND_LOAD_COPY | 1;
	snd_load->chunk = chunk;
	snd_load->size = snd_slot[port].size;
	snd_load->left = pack->size;
	snd_load->after = 0;
	return 0;
}

/* The same for a pack that the caller sends with nlsndPackLoad_Write. */
Sint32 nlsndPackLoad_Open( SNDPACKHD *pack, Sint32 port, Sint32 chunk )
{
	Sint32 error;
	Sint32 size;
	Sint32 id;
	Sint32 after;

	if ( ( error = nlsndCheckPackLoadError( pack, port, 0 ) ) != 0 )
		return error;
	size = pack->size;
	id = pack->id;
	snd_load->dst = nlsndPackLoadInit( port, id, size, &after );
	snd_load->state = SND_LOAD_WRITE | 1;
	snd_load->chunk = chunk;
	snd_load->size = snd_load->left = size;
	snd_load->after = after;
	return 0;
}

/* Takes a slice of the pack. Gives back 1 while more is due, 0 when the pack is whole. */
Sint32 nlsndPackLoad_Write( void *data )
{
	SNDLOAD *load;
	Uint32 words;

	load = snd_load;
	if ( load->state != SND_LOAD_WRITING )
		return -1;
	if ( load->left < load->chunk * 4 )
		words = load->left >> 2;
	else
		words = load->chunk;
	nlsndG2WriteBlock( ( Uint32 * )data, ( Uint32 * )load->dst, words );
	if ( ( snd_load->left -= words * 4 ) == 0 ) {
		nlsndG2Write( 1, SND_LOAD_GO );
		snd_load->state++;
		return 0;
	}
	snd_load->dst += words * 4;
	return 1;
}

/* Goes on with the load or free in the background. Gives back -1 when there is none, 1 while it
   is going on and 0 when it is done. */
Sint32 nlsndPackLoadStatus( void )
{
	Uint32 n;
	Sint32 mode;

	switch ( snd_load->state & SND_LOAD_STEP ) {
	case 0:
		return -1;
		break;
	case 1:
		if ( nlsnd_PL_WaitRequest() )
			return 1;
		snd_load->state++;
		return 1;
		break;
	case 2:
		if ( nlsndG2Read( SND_LOAD_ACK ) == 0 ) {
			return 1;
			break;
		}
		if ( snd_load->after )
			nlsndBlockMove( snd_load->dst, snd_load->dst + snd_load->size, snd_load->after );
		snd_load->state++;
		return 1;
		break;
	case 3:
		if ( nlsndBlockMoveStatus() ) {
			return 1;
			break;
		}
		snd_load->state++;
	case 4:
		mode = snd_load->state & SND_LOAD_MODE;
		if ( mode == SND_LOAD_COPY ) {
			if ( snd_load->left < snd_load->chunk * 4 )
				n = ( Uint32 )snd_load->left >> 2;
			else
				n = snd_load->chunk;
			nlsndG2WriteBlock( ( Uint32 * )snd_load->src, ( Uint32 * )snd_load->dst, n );
			if ( ( snd_load->left -= n * 4 ) == 0 ) {
				if ( snd_load->state & SND_LOAD_LOCK )
					nlsndG2Write( snd_load->size, SND_PACK_SIZE( snd_load->start ) );
				nlsndG2Write( 1, SND_LOAD_GO );
				snd_load->state++;
				return 1;
			}
			snd_load->dst += n * 4;
			snd_load->src += n * 4;
			return 1;
			break;
		} else if ( mode == SND_LOAD_FREE ) {
			nlsndG2Write( 1, SND_LOAD_GO );
			snd_load->state += 1;
			return 1;
		}
		return 0;
		break;
	case 5:
		if ( nlsndG2Read( SND_LOAD_ACK ) )
			return 1;
		nlsndG2Write( 0, SND_LOAD_GO );
		snd_load->state = 0;
		return 0;
	}
}

/* Frees a port's pack, and waits for the driver. */
Sint32 nlsndPackFree( Sint32 port )
{
	Sint32 error;
	Sint32 after;
	Sint32 size;
	Uint32 first;

	if ( ( error = nlsndCheckPackFreeError( port ) ) != 0 )
		return error;
	size = snd_slot[port].size;
	first = nlsndPackFreeInit( port, size, &after );
	if ( ( error = nlsnd_PL_WaitRequest() ) != 0 )
		return error;
	if ( ( error = nlsnd_PL_WaitAica1() ) != 0 )
		return error;
	if ( first ) {
		if ( ( error = nlsndBlockMove( first, first - size, after ) ) != 0 )
			return error;
		if ( ( error = nlsnd_PL_WaitBlockMove() ) != 0 )
			return error;
	}
	if ( ( error = nlsnd_PL_WaitAica2andGo() ) != 0 )
		return error;
	return 0;
}

/* Starts a free that nlsndPackLoadStatus goes on with. */
Sint32 nlsndPackFreeBG( Sint32 port )
{
	Sint32 error;
	Sint32 after;
	Sint32 size;

	if ( ( error = nlsndCheckPackFreeError( port ) ) != 0 )
		return error;
	size = snd_slot[port].size;
	snd_load->dst = nlsndPackFreeInit( port, size, &after );
	snd_load->state = SND_LOAD_FREE | 1;
	snd_load->size = -size;
	snd_load->after = after;
	return 0;
}

/* Sends one of the system's commands for a pack. The parameter goes into the request in the
   place the command wants it. */
Sint32 nlsndSystemControl( Uint16 pack, Uint32 command, Sint32 param )
{
	Uint32 request;

	request = ( ( pack & 15 ) << 24 ) + command;
	if ( command & 0xff00 ) {
		switch ( command ) {
		case SND_TOTAL_VOLUME:
		case SND_SONG_VOLUME:
		case SND_FADE_IN:
		case SND_FADE_OUT:
		case SND_SE_VOLUME:
		case SND_SYS_19A0:
		case SND_SYS_1CA0:
			request += ( param & 127 ) << 16;
			break;
		case SND_SYS_05A0:
		case SND_SYS_06A0:
		case SND_SYS_07A0:
		case SND_SYS_11A0:
			request += ( ( param + 64 ) & 127 ) << 16;
			break;
		case SND_SYS_1BA0:
			request += ( param & 15 ) << 16;
			break;
		case SND_SYS_30A0:
		case SND_SYS_28A0:
		case SND_SYS_29A0:
			request += ( ( param - 1 ) & 15 ) << 16;
			break;
		case SND_SYS_02A0:
		case SND_SYS_03A0:
			break;
		default:
			return -2;
		}
	}
	return nlsndSeqRequest( request );
}

/* The same for a MIDI channel of the pack. */
Sint32 nlsndControlChange( Uint32 pack, Uint32 midich, Uint32 command, Sint32 param )
{
	Uint32 request;

	request = ( ( pack & 15 ) << 24 ) + ( ( midich - 1 ) & 15 ) + command;
	switch ( command ) {
	case SND_MIDICH_01B0:
	case SND_MIDICH_02B0:
	case SND_MIDICH_07B0:
	case SND_MIDICH_VOLUME:
	case SND_MIDICH_40B0:
	case SND_MIDICH_41B0:
		request += ( param & 127 ) << 16;
		break;
	case SND_MIDICH_0AB0:
	case SND_MIDICH_PAN:
		request += ( ( param + 64 ) & 127 ) << 16;
		break;
	case SND_MIDICH_0CB0:
	case SND_MIDICH_2CB0:
	case SND_MIDICH_0DB0:
	case SND_MIDICH_2DB0:
		request += ( param & 15 ) << 16;
		break;
	case SND_MIDICH_78B0:
	case SND_MIDICH_7BB0:
		break;
	default:
		return -2;
	}
	return nlsndSeqRequest( request );
}

/* The same for the pack's ICS. */
Sint32 nlsndIcsControl( Uint32 pack, Uint32 command, Sint32 param )
{
	Uint32 base;
	Uint32 level;
	Uint32 request;
	Sint32 error;

	base = pack & 15;
	base <<= 8;
	request = base;
	request += command;
	level = ( param & 127 ) << 16;
	switch ( command ) {
	case SND_ICS_00A5:
		request = ( ( param & 0x7f00 ) << 8 ) + base + SND_ICS_70A5;
		if ( ( error = nlsndSeqRequest( request ) ) != 0 )
			return error;
		request = base + level + SND_ICS_00A5;
		break;
	case SND_ICS_10A5:
		request += level;
		break;
	case SND_ICS_20A5:
	case SND_ICS_30A5:
	case SND_ICS_40A5:
	case SND_ICS_00A7:
	case SND_ICS_10A7:
		request += ( ( param + 64 ) & 127 ) << 16;
		break;
	case SND_ICS_50A5:
		request += ( param & 15 ) << 16;
		break;
	case SND_ICS_00A6:
		level += ( param & 0x80 ) << 5;
		request += level;
		break;
	default:
		return -2;
	}
	return nlsndSeqRequest( request );
}

/* The same for the pack's FX. */
Sint32 nlsndFxControl( Uint32 pack, Uint32 command, Sint32 param )
{
	Uint32 request;
	Sint32 error;

	request = ( ( pack & 15 ) << 8 ) + command;
	switch ( command ) {
	case SND_FX_00A4:
		request = ( ( param & 0x7f00 ) << 8 ) + SND_FX_70A4;
		if ( ( error = nlsndSeqRequest( request ) ) != 0 )
			return error;
		request = ( ( param & 127 ) << 16 ) + SND_FX_00A4;
		break;
	case SND_FX_10A4:
		request += ( param & 15 ) << 16;
		break;
	case SND_FX_20A4:
		request += ( ( param + 64 ) & 127 ) << 16;
		break;
	default:
		return -2;
	}
	return nlsndSeqRequest( request );
}

/* The same for the GD-ROM's sound: sends the request and then its second half. */
Sint32 nlsndGdControl( Uint32 command, Sint32 param )
{
	Uint32 request;
	Sint32 error;

	request = command;
	switch ( command ) {
	case SND_GD_00A3:
		request += ( param & 15 ) << 16;
		if ( ( error = nlsndSeqRequest( request ) ) != 0 )
			return error;
		request += 0x100;
		return nlsndSeqRequest( request );
	default:
		return -2;
	}
}

/* Puts a request in the driver's ring of them. Gives back -1 when the ring is full, -2 when it
   isn't a request and -3 while another call is putting one. */
Sint32 nlsndSeqRequest( Uint32 request )
{
	Sint32 result;

	result = 0;
	if ( snd_busy )
		return -3;
	snd_busy = -1;
	if ( !( request & SND_REQ_VALID ) ) {
		result = -2;
		goto done;
	}
	if ( nlsndG2Read( snd_ring ) ) {
		result = -1;
		goto done;
	}
	nlsndG2Write( request, snd_ring );
	snd_ring++;
	if ( snd_ring == SND_RING_END )
		snd_ring = SND_RING_BASE;
done:
	snd_busy = 0;
	return result;
}

/* A pack's setting: its song volume or its SE volume. */
Sint32 nlsndGetPackInfo( Uint32 port, Uint32 command )
{
	Uint32 *info;

	if ( port >= SND_PORTS )
		return -128;
	info = ( Uint32 * )( NLSND_RAM + nlsndG2Read( &snd_info->pack ) );
	info += port * 8 + 5;
	switch ( command ) {
	case SND_SONG_VOLUME:
		return nlsndG2Read( info ) & 127;
	case SND_SE_VOLUME:
		return ( nlsndG2Read( info ) & 0x7f00 ) >> 8;
	}
	return -128;
}

/* a head as a stream starts out: 8 bits, one channel, 22050 Hz and full volume */
static const Uint8 snd_hd_default[64] = {
	'S', 'P', 'S', 'D', 0x00, 0x01, 0x00, 0x04, 0x01, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0x00,
	0xf7, 0x1f, 0xf7, 0x1f, 0xf7, 0x1f, 0xf7, 0x1f, 0xf7, 0x1f, 0x00, 0x00, 0x00, 0x00, 0x04, 0x01,
	0x00, 0x00, 0x00, 0x78, 0xdf, 0x07, 0x1f, 0x3c, 0x00, 0x00, 0x22, 0x56, 0x00, 0x00, 0x00, 0x00,
	0x0f, 0x7f, 0x00, 0x00, 0x0f, 0x7f, 0x00, 0x00, 0x0f, 0x7f, 0x00, 0x00, 0x0f, 0x7f, 0x00, 0x00
};

/* the pans of a MIDI channel by the driver's code for them */
static const Sint8 pan_tbl[32] = {
	0, 4, 8, 12, 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 56, 60,
	0, -4, -8, -12, -16, -20, -24, -28, -32, -36, -40, -44, -48, -52, -56, -60
};

/* A MIDI channel's setting, as nlsndControlChange set it. */
Sint32 nlsndGetMidiChInfo( Uint32 port, Sint32 midich, Uint32 command )
{
	Uint32 *ch;
	Sint32 slot;
	Sint32 n;
	Uint32 *adr;
	Sint8 pan;

	if ( port >= SND_PORTS )
		return -128;
	n = midich - 1;
	if ( n < 0 || n >= 16 )
		return -128;
	adr = ( Uint32 * )( NLSND_RAM + nlsndG2Read( &snd_info->midich ) );
	adr += port * 16 + n;
	if ( ( slot = nlsndG2Read( adr ) & 0xff ) == 0xff )
		return -129;
	ch = ( Uint32 * )( NLSND_RAM + nlsndG2Read( &snd_info->ch ) );
	ch += ( slot & 63 ) * 16;
	switch ( command ) {
	case SND_MIDICH_01B0:
		return nlsndG2Read( ch + 5 ) & 127;
	case SND_MIDICH_02B0:
		return ( nlsndG2Read( ch + 5 ) & 0x7f00 ) >> 8;
	case SND_MIDICH_VOLUME:
		return ( Sint16 )( ( nlsndG2Read( ch + 2 ) & 0x7f0000 ) >> 16 );
	case SND_MIDICH_PAN:
		pan = ( nlsndG2Read( ch + 2 ) & 0x1f000000 ) >> 24;
		return pan_tbl[pan];
	}
	return -128;
}

/* Takes the driver's last sequence status, and clears it. */
Sint32 nlsndDriverSeqStatus( void )
{
	Sint32 *adr;
	Sint32 status;

	adr = &snd_info->seq_status;
	if ( ( status = nlsndG2Read( adr ) ) != 0 )
		nlsndG2Write( 0, adr );
	return status;
}

/* Whether a pack's song plays: 0x100 when it does, 0x101 when it is paused and 0 when not. */
Sint32 nlsndDriverSongStatus( Sint32 pack )
{
	Uint32 *song;
	Sint32 i;
	Sint32 status;
	Sint32 result;

	song = ( Uint32 * )( NLSND_RAM + nlsndG2Read( &snd_info->song ) );
	for ( i = 0 ; i < 16 ; i++ ) {
		status = nlsndG2Read( song ) & 0xff;
		if ( status & 0x80 ) {
			if ( ( Sint16 )( ( nlsndG2Read( song ) & 0xff0000 ) >> 16 ) == pack ) {
				result = 0x100;
				if ( status & 1 )
					result = 0x101;
				return result;
			}
		}
		song += 12;
	}
	return 0;
}

/* How many requests the driver has got. */
Sint32 nlsndDriverMidiReqNum( void )
{
	return nlsndG2Read( SND_REQ_COUNT );
}

/* The driver's status word. */
Sint32 nlsndDriverStatus( void )
{
	return nlsndG2Read( SND_STATUS );
}

/* How much of the sound memory is left for packs. */
Sint32 nlsndRemainMem( void )
{
	return nlsndG2Read( SND_MEM_SIZE ) - snd_used;
}

/* The library's version, as a text. */
const char *nlsndVersion( void )
{
	return nlsnd_version;
}

/* Sets up the streams: how many of one buffer and of two. The sound memory the packs leave is
   shared out between their buffers, from the end. */
Sint32 nlsndStreamInit( Sint16 mono, Sint16 stereo, Sint16 mode )
{
	SNDSTREAMBOX *box;
	Uint32 mem;
	Uint32 size;
	Sint32 unit;
	Sint32 start;
	Sint16 count;
	Sint16 i;

	if ( mode )
		return -2;
	if ( ( count = mono + stereo * 2 ) > SND_STREAMS )
		return -1;
	for ( i = 0 ; i < SND_STREAMS ; i++ )
		if ( snd_stream[i].state == 1 )
			return -3;
	nlsndG2Write( mono, SND_STREAM_MONO );
	nlsndG2Write( stereo, SND_STREAM_STEREO );
	size = nlsndG2Read( SND_STREAM_MEM );
	if ( count ) {
		if ( 0 ) ;	/* makes no code: it turns the compiler's choice of registers */
		size -= count * 64;
		if ( ( snd_stream_size = size / count & 0x7fffffe0 ) > SND_STREAM_MAX_SIZE )
			snd_stream_size = SND_STREAM_MAX_SIZE;
		unit = snd_stream_size + 64;
		start = nlsndG2Read( snd_free_top );
		if ( start & 31 )
			start = ( start & -32 ) + 32;
		mem = snd_ram_size - unit - start;
		box = SND_STREAM_BOX;
	} else {
		snd_stream_size = unit = 0;
	}
	nlsndG2Write( unit, SND_STREAM_UNIT );
	for ( i = 0 ; i < mono ; i++ ) {
		snd_stream[i].state = snd_stream[i].playing = 0;
		snd_stream[i].box = box;
		snd_stream[i].buf[0] = NLSND_RAM + mem;
		nlsndG2Write( mem, &box->buf[0] );
		mem -= unit;
		snd_stream[i].buf[1] = 0;
		nlsndG2Write( 0, &box->buf[1] );
		snd_stream[i].pos = &box->pos;
		snd_stream[i].ch = &box->ch[0];
		box++;
	}
	for ( ; i < mono + stereo ; i++ ) {
		snd_stream[i].state = snd_stream[i].playing = 0;
		snd_stream[i].box = box;
		snd_stream[i].buf[1] = NLSND_RAM + mem;
		nlsndG2Write( mem, &box->buf[1] );
		mem -= unit;
		snd_stream[i].buf[0] = NLSND_RAM + mem;
		nlsndG2Write( mem, &box->buf[0] );
		mem -= unit;
		snd_stream[i].pos = &box->pos;
		snd_stream[i].ch = &box->ch[0];
		box++;
	}
	for ( ; i < SND_STREAMS ; i++ ) {
		snd_stream[i].state = -1;
		snd_stream[i].playing = 0;
		snd_stream[i].buf[0] = snd_stream[i].buf[1] = -1;
	}
	nlsndSeqRequest( SND_REQ_STREAM_INIT );
	return 0;
}

/* Gives back a stream's head and, in *size, how big its buffers are. */
SNDSTREAMHD *nlsndStreamGetHdInfo( SNDSTREAMHD *hd, Sint32 *size )
{
	*size = hd->blocks << 4;
	return hd;
}

/* Gives the stream its head. */
void nlsndStreamSetHdInfo( Sint16 stream, SNDSTREAMHD *hd )
{
	void *dst;
	void *src;
	Sint16 format;

	if ( snd_stream[stream].state != 1 )
		return;
	if ( snd_stream[stream].playing != 0 )
		return;
	src = hd;
	dst = &SND_STREAM_BOX[stream].hd;
	nlsndG2WriteBlock( src, dst, sizeof( SNDSTREAMHD ) / 4 );
	snd_stream[stream].freq = hd->freq;
	format = hd->format;
	switch ( format ) {
	case 0:
		snd_stream[stream].bits = 16;
		break;
	case 1:
		snd_stream[stream].bits = 8;
		break;
	case 2:
	case 3:
		snd_stream[stream].bits = 4;
		break;
	default:
		return;
	}
}

/* Gives back the start of one of the stream's buffers and, in *size, how big it is. */
Uint32 nlsndStreamGetBufInfo( Sint16 stream, Sint16 side, Sint32 *size )
{
	if ( snd_stream[stream].state != 1 )
		return 0;
	*size = snd_stream_size;
	return snd_stream[stream].buf[side];
}

/* The frequency the stream plays at. */
Uint32 nlsndStreamGetFreq( Sint16 stream )
{
	if ( snd_stream[stream].state != 1 )
		return 0;
	return snd_stream[stream].freq;
}

/* How many bits a sample of the stream has. */
Sint32 nlsndStreamGetBitSize( Sint16 stream )
{
	if ( snd_stream[stream].state != 1 )
		return 0;
	return snd_stream[stream].bits;
}

/* Where the driver is in the stream's buffers. */
Sint32 nlsndStreamGetPlayPos( Sint16 stream )
{
	Sint32 pos;

	if ( snd_stream[stream].state != 1 || snd_stream[stream].playing == 0 )
		return 0;
	pos = nlsndG2Read( snd_stream[stream].pos );
	return pos;
}

/* Takes a free stream: type 1 is one of a buffer and type 2 one of two. Gives back its number,
   or -1 when there is none. */
Sint16 nlsndStreamOpen( Sint16 type )
{
	Sint16 i;
	Sint16 found;

	if ( 0 ) {	/* makes no code: it turns the compiler's choice of registers */
		snd_stream[i].state = 1;
		return i;
	}
	found = 0;
	if ( type == 1 ) {
		for ( i = 0 ; i < SND_STREAMS ; i++ ) {
			if ( snd_stream[i].state == 0 && snd_stream[i].buf[1] == 0 ) {
				found = 1;
				break;
			}
		}
	} else if ( type == 2 ) {
		for ( i = 0 ; i < SND_STREAMS ; i++ ) {
			if ( snd_stream[i].state == 0 && snd_stream[i].buf[1] != 0 ) {
				found = 1;
				break;
			}
		}
	} else
		return -1;
	if ( found == 0 )
		return -1;
	snd_stream[i].state = 1;
	return i;
}

/* Gives the stream back. */
void nlsndStreamClose( Sint16 stream )
{
	if ( snd_stream[stream].state != 1 )
		return;
	if ( snd_stream[stream].playing != 0 )
		return;
	else
		snd_stream[stream].state = 0;
}

/* Starts the stream playing. */
void nlsndStreamStart( Sint16 stream )
{
	Uint32 request;

	if ( snd_stream[stream].state == 1 ) {
		if ( !snd_stream[stream].playing ) {
			request = SND_REQ_STREAM( stream, SND_REQ_STREAM_START );
			nlsndSeqRequest( request );
			snd_stream[stream].playing = 1;
		}
	}
}

/* Stops the stream: waits for the driver to give its channels, and keys them off. */
void nlsndStreamStop( Sint16 stream )
{
	Uint32 *format;
	Uint32 request;
	Uint32 *ch;
	register Uint32 reg;
	register Uint32 reg2;
	register Sint32 val;
	register Sint32 val2;
	Uint32 n;

	if ( snd_stream[stream].state != 1 )
		return;
	if ( snd_stream[stream].playing ) {
		format = ( Uint32 * )&SND_STREAM_BOX->hd.format + stream * ( sizeof( SNDSTREAMBOX ) / 4 );
		request = SND_REQ_STREAM( stream, SND_REQ_STREAM_STOP );
		ch = snd_stream[stream].ch;
		for ( n = 0 ; n < SND_KEY_TIMEOUT ; n++ )
			if ( nlsndG2Read( ch ) )
				goto first;
		goto stop;
first:
		reg = nlsndG2Read( ch );
		reg = reg | P2_AREA;
		val = nlsndG2Read( ( void * )reg );
		val = val & 0x7ff;
		nlsndG2Write( val, ( void * )reg );
		if ( ( nlsndG2Read( format ) & 0x300 ) == 0x100 ) {	/* two channels */
			ch = snd_stream[stream].ch + 1;
			for ( n = 0 ; n < SND_KEY_TIMEOUT ; n++ )
				if ( nlsndG2Read( ch ) )
					goto second;
			goto stop;
second:
			reg2 = nlsndG2Read( ch );
			reg2 = reg2 | P2_AREA;
			val2 = nlsndG2Read( ( void * )reg2 );
			val2 = val2 & 0x7ff;
			nlsndG2Write( val2, ( void * )reg2 );
		}
		val = val | 0x8000;
		nlsndG2Write( val, ( void * )reg );
stop:
		nlsndSeqRequest( request );
		snd_stream[stream].playing = 0;
	}
}

/* Whether the stream plays: 1 when it was started or the driver plays it, 2 when the driver
   says 0x40. */
Sint32 nlsndStreamIsPlaying( Sint16 stream )
{
	volatile Sint32 status;

	if ( snd_stream[stream].state == 1 ) {
		if ( !snd_stream[stream].playing ) {
			status = nlsndG2Read( &snd_stream[stream].box->status );
			if ( status & 0x40 )
				return 2;
			if ( status & 0x80 )
				return 1;
			return 0;
		}
		return 1;
	}
	return 0;
}

void nlsndStreamPause( Sint16 stream )
{
}

void nlsndStreamContinue( Sint16 stream )
{
}

/* Fills in a head as a stream starts out. */
void nlsndStreamGenerateHdInfo( SNDSTREAMHD *hd )
{
	const Uint8 *src;
	Uint8 *dst;
	Sint32 i;

	src = snd_hd_default;
	dst = ( Uint8 * )hd;
	for ( i = 64 ; i > 0 ; i-- )
		*dst++ = *src++;
}

/* Sets the octave and the frequency number the stream plays at. */
void nlsndStreamSetHdOctFns( SNDSTREAMHD *hd, Sint16 oct, Uint16 fns )
{
	Uint16 *p = &hd->octfns;

	*p = ( oct << 11 ) | fns;
}

/* Sets how many channels the stream has: 1, 2 or 4. */
void nlsndStreamSetHdChs( SNDSTREAMHD *hd, Sint16 chs )
{
	char *p;

	p = &hd->chs;
	switch ( chs ) {
	case 1:
		*p &= 0x80;
		break;
	case 2:
		*p = ( *p & 0x80 ) | 1;
		break;
	case 4:
		*p = ( *p & 0x80 ) | 2;
		break;
	default:
		return;
	}
}

/* the head as bytes: a channel is 4 of them from 0x30 (gain, volume, pan, fx) */
void nlsndStreamSetHdVol( Uint8 *hd, Sint16 ch, Sint32 vol )
{
	*( hd + ch * 4 + 49 ) = vol;
}

void nlsndStreamSetHdPan( Uint8 *hd, Sint16 ch, Sint32 pan )
{
	*( hd + ch * 4 + 50 ) = pan;
}

/* Sets how many bits a sample has: 4, 8 or 16, in the head's byte 8 (the format). */
void nlsndStreamSetHdBitSize( Uint8 *hd, Sint16 bits )
{
	Uint8 *p;

	p = hd;
	switch ( bits ) {
	case 4:
		p[8] = 3;
		break;
	case 8:
		p[8] = 1;
		break;
	case 16:
		p[8] = 0;
		break;
	}
	return;
}

/* Sets the FX channel and level of every channel. */
void nlsndStreamSetHdFx( SNDSTREAMHD *hd, Sint16 fxlv, Sint16 fxch )
{
	Uint8 *p;
	Sint32 fx;
	Sint32 i;

	p = &hd->ch[0].fx;
	fx = ( fxlv << 4 ) | fxch;
	for ( i = 0 ; i < 4 ; i++ ) {
		*p = fx;
		p += sizeof( hd->ch[0] );
	}
}

void nlsndStreamSetHdGain( SNDSTREAMHD *hd, Sint32 gain )
{
	Uint8 *p;
	Sint32 i;

	p = &hd->ch[0].gain;
	for ( i = 0 ; i < 4 ; i++ ) {
		*p = gain;
		p += sizeof( hd->ch[0] );
	}
}

/* Reads one of a head's values: 0 the frequency, 1 the bits of a sample, 2 the samples of a
   channel, 3 the size, 4 the channels, 5 and 6 the volume and pan of a channel, 7 and 8 the FX
   channel and level, 9 and 10 the loop. Like the Set routines, it reads the head as bytes. */
Sint32 nlsndStreamGetParam( SNDSTREAMHD *hd, Sint32 param, Sint16 ch )
{
	Sint32 size;
	Sint32 chs;
	Sint32 bits;

	if ( 0 )	/* a check of ch, switched off */
		if ( ch < 0 )
			return -1;
	size = hd->size;
	switch ( hd->chs & 3 ) {
	case 0:
		chs = 1;
		break;
	case 1:
		chs = 2;
		break;
	case 2:
		chs = 4;
		break;
	}
	switch ( ( Sint8 )hd->format ) {
	case 0:
		bits = 16;
		break;
	case 1:
		bits = 8;
		break;
	case 2:
	case 3:
		bits = 4;
		break;
	}
	switch ( param ) {
	case 0:
		return ( ( Uint16 * )hd )[21];
	case 1:
		return bits;
	case 2:
		return size * 8 / bits / chs;
	case 3:
		return size;
	case 4:
		return chs;
	case 5:
		return *( ( Uint8 * )hd + ch * 4 + 49 );
	case 6:
		return *( ( Uint8 * )hd + ch * 4 + 50 );
	case 7:
		return ( ( Uint8 * )hd )[51] & 15;
	case 8:
		return ( ( ( Uint8 * )hd )[51] & 0xf0 ) >> 4;
	case 9:
		if ( ( ( Uint8 * )hd )[31] )
			return 0;
		if ( ( size = hd->loop >> 6 ) == 0 )
			return 1;
		return size;
	case 10:
		return ( ( Uint8 * )hd )[30];
	default:
		return -1;
	}
}

/* Changes the volume of a channel of the stream. */
void nlsndStreamChgVol( Sint16 stream, Sint16 ch, Sint16 vol )
{
	Uint32 req;

	if ( snd_stream[stream].state == 1 ) {
		req = ( ( stream << 12 ) | ( vol << 16 ) | 0xa2 ) + ( ch << 11 );
		nlsndSeqRequest( req );
	}
}

void nlsndStreamChgVolBias( Sint16 stream, Sint16 bias )
{
	Uint32 req;

	if ( snd_stream[stream].state == 1 ) {
		req = ( stream << 12 ) | ( ( bias + 64 ) << 16 ) | 0xca1;
		nlsndSeqRequest( req );
	}
}

void nlsndStreamChgPan( Sint16 stream, Sint16 ch, Sint16 pan )
{
	Uint32 req;

	if ( snd_stream[stream].state == 1 ) {
		req = ( ( stream << 12 ) | ( pan << 16 ) | 0x1a2 ) + ( ch << 11 );
		nlsndSeqRequest( req );
	}
}

void nlsndStreamTranspose( Sint16 stream, Sint16 oct )
{
	Uint32 req;

	if ( snd_stream[stream].state == 1 ) {
		req = ( stream << 12 ) | ( ( oct + 64 ) << 16 ) | 0x8a1;
		nlsndSeqRequest( req );
	}
}

void nlsndStreamDetune( Sint16 stream, Sint16 fns )
{
	Uint32 req;

	if ( snd_stream[stream].state == 1 ) {
		req = ( stream << 12 ) | ( ( fns + 64 ) << 16 ) | 0x9a1;
		nlsndSeqRequest( req );
	}
}

/* Changes the FX the stream is sent to: its level and its channel, for both buffers of a stream
   of two. */
void nlsndStreamChgFx( Sint16 stream, Sint16 fxch, Sint16 fxlv )
{
	Uint32 level;
	Uint32 send;

	if ( snd_stream[stream].state == 1 ) {
		level = ( stream << 12 ) | ( fxlv << 16 ) | 0x2a2;
		nlsndSeqRequest( level );
		send = ( fxch << 16 ) | ( stream << 12 ) | 0x3a2;
		nlsndSeqRequest( send );
		if ( snd_stream[stream].buf[1] != 0 ) {
			level += 0x800;
			nlsndSeqRequest( level );
			send += 0x800;
			nlsndSeqRequest( send );
		}
	}
}

void nlsndStreamChgFilter( Sint16 stream, Sint16 cutoff, Sint16 q )
{
	Uint32 req;

	if ( snd_stream[stream].state == 1 ) {
		req = ( stream << 12 ) | ( cutoff << 16 ) | 0xaa1;
		nlsndSeqRequest( req );
		req = ( q << 16 ) | ( stream << 12 ) | 0xba1;
		nlsndSeqRequest( req );
	}
}

/* Clears the handles of the copies and has them done by the CPU. */
void nlsndG2DmaInit( void )
{
	Sint32 i;
	SNDG2HANDLE *h = snd_g2_handle;

	for ( i = SND_G2_HANDLES ; i > 0 ; i-- ) {
		h->state = 0;
		h++;
	}
	snd_g2_mode = 0;
}

/* Has the copies done by the CPU, mode 0: the only one this version takes. */
void nlsndSetG2TransMode( Sint32 mode )
{
	if ( mode == 0 )
		snd_g2_mode = mode;
}

Sint32 nlsndGetG2TransMode( void )
{
	return snd_g2_mode;
}

/* Takes a handle that is free, or gives back 0 when there is none. */
SNDG2HANDLE *nlsndG2DmaHandleOpen( void )
{
	register Sint32 i;
	SNDG2HANDLE *h = snd_g2_handle;

	for ( i = 0 ; i < SND_G2_HANDLES ; i++, h++ ) {
		if ( h->state == 0 ) {
			h->state = 1;
			return h;
		}
	}
	return 0;
}

Sint32 nlsndG2DmaHandleClose( SNDG2HANDLE *handle )
{
	if ( handle->state == 1 ) {
		handle->state = 0;
		return 0;
	}
	return -1;
}

/* Copies a block into the sound memory. All of it has to be on a 32 byte line. */
Sint32 nlsndG2DmaRequest( SNDG2HANDLE *handle, Uint32 *src, Uint32 *dst, Uint32 size )
{
	if ( handle->state != 1 )
		return -1;
	if ( ( Uint32 )src & 31 )
		return -2;
	if ( ( Uint32 )dst & 31 )
		return -3;
	if ( size & 31 )
		return -4;
	if ( snd_g2_mode == 0 )
		nlsndG2WriteBlock( src, dst, size >> 2 );
	else if ( snd_g2_mode != 1 )
		return -5;
	return 0;
}

/* Whether the copy is done: 0x100 when the CPU did it. */
Sint32 nlsndG2DmaGetStatus( SNDG2HANDLE *handle )
{
	if ( handle->state != 1 )
		return -1;
	if ( snd_g2_mode == 0 )
		return 0x100;
	if ( snd_g2_mode != 1 )
		return -5;
	return 0;
}
