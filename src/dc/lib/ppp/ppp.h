/* What the PPP stack's modules share: the link, its protocols' options, a packet, and the open request. */
#ifndef PPP_H
#define PPP_H

/* the link's protocols, in PP_ppp_str.fsm */
#define LCP		0
#define PAP		1
#define IPCP	2
#define CHAP	3

#define FSM_OPENED	5		/* a protocol's state: open */

/* the link's phase (PP_ppp_str.phase) */
#define PHASE_DEAD		0	/* down */
#define PHASE_LCP		1	/* LCP opening */
#define PHASE_AP		2	/* the login */
#define PHASE_READY		3	/* IPCP opening, then open */

/* a packet */
typedef struct {
	unsigned char *data;
	unsigned short len;
	char unk_06[0x92];
} MBUF;

/* a protocol's state machine */
typedef struct {
	unsigned char state;
	char unk_01[47];
	void *pdv;			/* the protocol's own options */
} PPP_FSM;

/* the link (pppcon) */
typedef struct {
	unsigned char phase;		/* PHASE_DEAD ... */
	PPP_FSM fsm[4];			/* LCP, PAP, IPCP and CHAP */
	char unk_D4[8];
	long out_octets;		/* bytes sent */
	long out_flags;			/* frames sent */
	short out_ncp[4];		/* frames out, by protocol */
	short out_error;		/* frames that could not be sent */
	short out_memory;		/* frames with no room for their header */
	long in_octets;
	long in_flags;
	short in_ncp[4];		/* frames in, by protocol */
	short in_unknown;		/* frames of protocols the link does not know */
	short in_checksum;
	short in_frame;
	short in_error;			/* frames dropped */
	short in_memory;		/* rejects that could not be sent */
	char unk_10A[2];
} PPP_STR;

/* one side of LCP's options */
typedef struct {
	char unk_00[28];
	short work;				/* the options in force */
	char unk_1E[2];
	unsigned long accm;		/* the control characters to escape */
	unsigned short authentication;	/* the protocol the login is made by */
	char unk_26[14];
} LCP_SIDE;

typedef struct {
	LCP_SIDE local;
	LCP_SIDE remote;
} LCP_PDV;

/* one side of IPCP's options */
typedef struct {
	long unk_00[2];
	unsigned long address;
	unsigned long other;		/* the other side's address, as this side has it */
	long unk_10[2];
	unsigned long dns1;
	unsigned long dns2;
	long unk_20[2];
	short work;				/* the options in force */
	short unk_2A;
	long unk_2C[3];
	unsigned char slot_compress;
	char unk_39[3];
	long unk_3C[4];
} IPCP_SIDE;

typedef struct {
	IPCP_SIDE local;
	IPCP_SIDE remote;
	void *slhcp;			/* VJ compression's state */
} IPCP_PDV;

/* LCP's options as the open request gives them (PP_pkd_lcp_open) */
typedef struct {
	unsigned long accm;		/* the control characters to escape */
	short acfcomp;
	unsigned short recognize;
	long magic_number;
	short mru;
	short protocomp;
	char *login;
	char *password;
} PPP_LCP_PARAM;

/* the modem's settings (PP_ComOpen) */
typedef struct {
	long port;		/* only port 0 opens */
	long parity;
	long stop;
	long unk_0C;
	long speed;
	long databit;
	short unk_18;
} PP_COM_PARAM;

/* the serial port's settings */
typedef struct {
	short speed;
	short stop;
	short parity;
	short databit;
	short flow;
	long reserved_1;
	long reserved_2;
} PPP_SERIAL;

/* the telephone's settings */
typedef struct {
	short dialtype;			/* 0 tone, else pulse */
	short outside_line;
	short timeout;			/* seconds */
	short dial_retry;
	short dial_interval;
	char *outside_number;
	long reserved_1;
	long reserved_2;
} PPP_TELEPHONE;

/* the link's */
typedef struct {
	unsigned long his_ip;
	unsigned long my_ip;
	short recognize;		/* how the login is checked: 0 PAP, 1 a script, 2 CHAP, 4 as the peer asks */
	short mru;
	long magic_number;
	short acfcomp;
	short protocomp;
	short vjcomp;
	long reserved_1;
	long reserved_2;
} PPP_CONNECTION;

/* an open request */
typedef struct {
	PPP_SERIAL *serial;
	PPP_TELEPHONE *telephone;
	PPP_CONNECTION *connection;
	char *login_script1;		/* the modem's */
	char *login_script2;		/* the provider's */
	char *telephone_number;
	char *login;
	char *password;
	char *signup;
	long reserved_1;
	long reserved_2;
} PPP_OPEN_PARAM;

/* PP_GetPPPStatus' */
typedef struct {
	unsigned char my_ip[4];
	unsigned char his_ip[4];
	unsigned char my_dns1[4];
	unsigned char my_dns2[4];
	unsigned char his_dns1[4];
	unsigned char his_dns2[4];
	long out_octets;		/* the link's counts: bytes and frames sent */
	long out_flags;
	long out_ncp[4];		/* by protocol: LCP, PAP, IPCP and CHAP */
	long out_error;
	short out_memory;
	long in_octets;			/* and received */
	long in_flags;
	short in_ncp[4];
	short in_unknown;
	short in_checksum;
	short in_frame;
	short in_error;
	short in_memory;
} PPP_STATUS;

/* the same, kept for the library's callers */
typedef struct {
	unsigned char my_ip[4];
	unsigned char his_ip[4];
	unsigned char my_dns1[4];
	unsigned char my_dns2[4];
	unsigned char his_dns1[4];
	unsigned char his_dns2[4];
	long out_octets;
	long out_flags;
	short out_ncp[4];
	short out_error;
	short out_memory;
	long in_octets;
	long in_flags;
	short in_ncp[4];
	short in_unknown;
	short in_checksum;
	short in_frame;
	short in_error;
	short in_memory;
} PPP_ADDR_INFO;

#endif
