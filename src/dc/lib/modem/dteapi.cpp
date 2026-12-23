/* dteapi: the modem library's DTE device, as the application's DDAL drives it: opening and closing the
   modem, the events passed down, the buffers and registers passed up, and the timer's main call. */
#include "dte_buf.h"

/* __DATE__ and __TIME__ when Sega built the module */
#define DTEAPI_DATE	"Jun 14 2000"
#define DTEAPI_TIME	"11:37:22"

static const char *const version = "\nmodem Ver 1.0309 Build:" DTEAPI_DATE " " DTEAPI_TIME "\n";

extern "C" {
void *memset( void *s, int c, unsigned long n );
void *memcpy( void *dst, const void *src, unsigned long n );
}

/* the modem's control register, as the DDAL keeps it */
struct dteModemControlRegister {
	unsigned char line;		/* bit 0 DTR, bit 1 RTS */
	unsigned char format;		/* the character's length, stop bits, parity and break */
	short speed;
};

/* the modem's status register, passed up to the DDAL */
struct dteModemStatusRegister {
	unsigned char line;
	unsigned char unk_01;
	unsigned char unk_02;
	unsigned char unk_03;
};

/* a buffer of the DTE's, and how much of it was filled or emptied */
struct ddalDataTransfer {
	unsigned char *buf;
	unsigned long size;
};

/* the events the DDAL passes down, and the ones it asks for */
union _DTEDEV_SETEVENT {
	unsigned long all;
	struct {
		unsigned long tx : 1;		/* bytes to send */
		unsigned long rx : 1;		/* room for bytes */
		unsigned long comm : 1;		/* the settings changed */
		unsigned long unk_3 : 1;
		unsigned long unk_4 : 1;
		unsigned long purge_tx : 1;
		unsigned long purge_rx : 1;
		unsigned long open : 1;
	} b;
	unsigned long unk[2];
};

/* the calls the DTE makes on the DDAL */
struct DDAL_API {
	unsigned long *(*GetTxBuffer)( ddalDataTransfer *p );
	unsigned long *(*SetRxBuffer)( ddalDataTransfer *p );
	void (*SetModemStatusRegister)( dteModemStatusRegister *st );
	dteModemControlRegister *(*GetModemControlRegister)( void );
	void (*SetEventMask)( _DTEDEV_SETEVENT *ev );
};

struct SegaOptionalInterface;

struct _DTEDEV_OPEN {
	void *host;
	unsigned char unk_04[16];
	DDAL_API *ddal;
	SegaOptionalInterface *opt;
};

struct _DTEDEV_CLOSE;

/* the calls the DDAL makes on the DTE */
struct DTEDEV_API {
	long (*Open)( _DTEDEV_OPEN *op );
	long (*Close)( _DTEDEV_CLOSE *cl );
	void (*SetEvent)( _DTEDEV_SETEVENT *ev );
};

/* the data pump's shared memory, as the serial port's model sees it */
class CommonMemoryInformation {
public:
	CommonMemoryInformation();
	~CommonMemoryInformation();
	unsigned long unk_00;
	DTE_BUFFER *buffer;
	unsigned char unk_08[0x54];
};

/* a value for one of the serial port model's registers */
class Mcr {
public:
	Mcr() { reg = &val; *reg = 0; }
	void Set( unsigned char v ) { *reg = v; }
	unsigned char val;
	unsigned char *reg;
};

/* which of the serial port's registers changed */
class Md {
public:
	Md() { reg = &val; *reg = 0; }
	union {
		unsigned char val;
		struct {			/* bit-fields fill a byte from the top */
			unsigned char lcr : 1;	/* 0x80 */
			unsigned char mcr : 1;	/* 0x40 */
			unsigned char unk_0 : 6;
		} b;
	};
	unsigned char *reg;
};

struct SCC_PC_PORT {
	unsigned char unk_00[0x58];
	unsigned char purge_tx;
	unsigned char purge_rx;
};

struct SCC_PC_REGS {
	unsigned char unk_00[0x41];
	volatile unsigned char unk_41;
	volatile unsigned char unk_42;
};

/* the serial port the DTE side of the modem is modelled as */
class SCC_PC {
public:
	SCC_PC();
	void SetCmi( CommonMemoryInformation *cmi );
	void InitCom_Memory( void );
	void SetMCR( Mcr *mcr );
	void SetLCR( unsigned char lcr );
	void Delta_BaudRate( unsigned char speed );
	void SendInt( Md *md );
	unsigned long unk_00;
	unsigned long unk_04;
	SCC_PC_PORT *port;
	SCC_PC_REGS *regs;
};

void DspDbSetApi( SegaOptionalInterface *api );
void targetSetOptApi( SegaOptionalInterface *api );
void targetOpen( void );
void targetClose( void );
char target_test_dp( void );
void OpenPacing( void );
void MainPacingFunc( void );
void SecondPacingFunc( void );
void sysmainOpen( void );
void sysmainCall( void );
void sysmainClose( void );
void TCI_timer( void );
void vxd_esc_seq_timr( void );
void break_check( void );
void dp_interrupt( void );
unsigned short BL_GetBlackListBuffer( unsigned char **buf );
void osifHookTimerIntr( char on, void (*func)( void * ) );
void osifHookDataPumpIntr( char on, void (*func)( void * ) );

SCC_PC *glbScc_Pc;
DDAL_API *ddalApi;
void *Host;
SCC_PC *Scc_Pc;
CommonMemoryInformation *Cmi;
CommonMemoryInformation CmiStatic;
SCC_PC Scc_Pc_Static;
DTEDEV_API Api;
dteModemControlRegister McrShadow;	/* the control register as last applied */
unsigned char ModemReady;

/* Open's answers when it fails */
#define OPEN_NO_DDAL	4	/* no DDAL calls given */
#define OPEN_NO_PORT	0x200	/* no serial port */
#define OPEN_NO_PUMP	0x40	/* the data pump does not answer */

#define TICK_CALL	17	/* the timer's ticks a call */
#define TICK_STEP	10	/* and a step */

static unsigned long tick_count = 0;	/* the timer's ticks */
static char first_open = 1;		/* no black list kept yet */
static unsigned char black_list[0x963];	/* the black list, kept while the modem is closed */

long Open( _DTEDEV_OPEN *op );
long Close( _DTEDEV_CLOSE *cl );
void SetEvent( _DTEDEV_SETEVENT *ev );

extern "C" DTEDEV_API *dteGetApi( void )
{
	Api.Open = Open;
	Api.Close = Close;
	Api.SetEvent = SetEvent;
	return &Api;
}

extern "C" void ModemIntrCall( void *arg )
{
	dp_interrupt();
}

static char tick( void );

extern "C" void ModemMainCall( void *arg )
{
	if( ModemReady ) {
		tick_count += TICK_CALL;
		while( tick() ) {
			TCI_timer();
			vxd_esc_seq_timr();
			break_check();
		}
		MainPacingFunc();
		sysmainCall();
		SecondPacingFunc();
	}
}

/* takes a step of the timer's ticks, if there is one */
static char tick( void )
{
	char step;

	if( tick_count / TICK_STEP ) {
		step = 1;
		tick_count -= TICK_STEP;
	} else {
		step = 0;
	}
	return step;
}

static void black_list_load( void );
static void black_list_save( void );

long Open( _DTEDEV_OPEN *op )
{
	_DTEDEV_SETEVENT mask;

	ModemReady = 0;
	Host = op->host;
	DspDbSetApi( op->opt );
	targetSetOptApi( op->opt );
	ddalApi = op->ddal;
	if( ddalApi == 0 )
		return OPEN_NO_DDAL;
	targetOpen();
	Cmi = &CmiStatic;
	Cmi->buffer = &Buffer_memory;
	memset( &McrShadow, 0, sizeof( McrShadow ) );
	Scc_Pc = &Scc_Pc_Static;
	Scc_Pc->SetCmi( Cmi );
	if( Scc_Pc != 0 )
		glbScc_Pc = Scc_Pc;
	else
		return OPEN_NO_PORT;
	Scc_Pc->InitCom_Memory();
	if( target_test_dp() == 0 ) {
		Cmi = 0;
		Scc_Pc = 0;
		glbScc_Pc = 0;
		return OPEN_NO_PUMP;
	}
	OpenPacing();
	sysmainOpen();
	black_list_load();
	Scc_Pc->regs->unk_41 = 0;
	Scc_Pc->regs->unk_42 = 0;
	mask.all = 0xffffffff;
	ddalApi->SetEventMask( &mask );
	osifHookTimerIntr( 1, ModemMainCall );
	first_open = 0;
	return 0;
}

long Close( _DTEDEV_CLOSE *cl )
{
	sysmainClose();
	Cmi = 0;
	Scc_Pc = 0;
	glbScc_Pc = 0;
	osifHookTimerIntr( 0, 0 );
	osifHookDataPumpIntr( 0, 0 );
	targetClose();
	black_list_save();
	ModemReady = 0;
	return 1;
}

static void SetControlRegister( dteModemControlRegister *cr );

void SetEvent( _DTEDEV_SETEVENT *ev )
{
	if( ev->b.tx ) {
	}
	if( ev->b.rx ) {
	}
	if( ev->b.comm ) {
		if( ModemReady )
			SetControlRegister( ddalApi->GetModemControlRegister() );
	}
	if( ev->b.unk_3 ) {
	}
	if( ev->b.unk_4 ) {
	}
	if( ev->b.purge_tx )
		glbScc_Pc->port->purge_tx = 1;
	if( ev->b.purge_rx )
		glbScc_Pc->port->purge_rx = 1;
	if( ev->b.open )
		ModemReady = 1;
}

unsigned long *dteGetTxBuffer( ddalDataTransfer *p )
{
	static unsigned long size;
	static unsigned long left;
	static volatile long calls;	/* set at the first call */

	if( calls == 0 ) {
		calls++;
	} else {
	}
	if( p->size == 0 || ModemReady == 0 ) {
		if( 0 ) { if( ModemReady ) if( ModemReady ) ; }	/* makes no code: it turns the compiler's choice of registers */
		size = 0;
		left = 1;
		return &size;
	}
	return ddalApi->GetTxBuffer( p );
}

unsigned long *dteSetRxBuffer( ddalDataTransfer *p )
{
	static unsigned long size;
	static unsigned long left;
	static volatile long calls;	/* set at the first call */

	if( calls == 0 )
		calls++;
	if( 0 ) { ; } else { ; }	/* makes no code: it turns the compiler's choice of registers */
	if( !ModemReady ) {
		size = 0;
		left = 0;
		return &size;
	}
	return ddalApi->SetRxBuffer( p );
}

void dteSetModemStatusRegister( dteModemStatusRegister *st )
{
	if( !ModemReady )
		return;
	ddalApi->SetModemStatusRegister( st );
}

/* applies the DDAL's control register to the serial port: its lines, its format and its speed */
static void SetControlRegister( dteModemControlRegister *cr )
{
	Md md;

	if( cr->line != McrShadow.line ) {
		Mcr mcr;

		McrShadow.line = cr->line;
		*mcr.reg = cr->line;
		glbScc_Pc->SetMCR( &mcr );
		md.b.mcr = 1;
		glbScc_Pc->SendInt( &md );
	}
	if( cr->format != McrShadow.format ) {
		McrShadow.format = cr->format;
		glbScc_Pc->SetLCR( cr->format );
		md.b.lcr = 1;
		glbScc_Pc->SendInt( &md );
	}
	if( cr->speed != McrShadow.speed ) {
		McrShadow.speed = cr->speed;
		glbScc_Pc->Delta_BaudRate( cr->speed );
	}
}

/* puts back the black list kept at the last close */
static void black_list_load( void )
{
	unsigned char *buf;
	unsigned short size;

	if( first_open == 0 ) {
		size = BL_GetBlackListBuffer( &buf );
		memcpy( buf, black_list, size );
	}
}

/* keeps the black list while the modem is closed */
static void black_list_save( void )
{
	unsigned char *buf;
	unsigned short size;

	size = BL_GetBlackListBuffer( &buf );
	memcpy( black_list, buf, size );
}
