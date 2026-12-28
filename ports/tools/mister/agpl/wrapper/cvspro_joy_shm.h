// Pads shared from MiSTer_CVSPRO to the game. joy_mask bits are the game's
// buttons (on Pinedra's core the wrapper maps its buttons to them): 0 right,
// 1 left, 2 down, 3 up, 4 LP, 5 HP, 7 LK, 8 HK, 10 Start, 11 Coin,
// 12 Test, 13 Service. The game's first start unpacking its
// data is shown on the OSD from unpack_*: a game sees them when the page is
// that long. The game's netplay puts its state there too (net_*, a line in
// note), for the wrapper's Netplay page; and the pause and the game's
// settings are asked for and shown there (pause_*, set_*). Bit 14 is the
// pad's Pause button.
#ifndef CVSPRO_JOY_SHM_H
#define CVSPRO_JOY_SHM_H

#include <stdint.h>

#define CVSPRO_JOY_SHM_PATH    "/dev/shm/cvspro-joy"
#define CVSPRO_JOY_SHM_MAGIC   0x50535643u   /* "CVSP" */
#define CVSPRO_JOY_SHM_VERSION 1
#define CVSPRO_JOY_PLAYERS     2
#define CVSPRO_SET_VALUES      24

typedef struct {
	uint32_t magic;
	uint32_t version;
	uint32_t joy_mask[CVSPRO_JOY_PLAYERS];
	int8_t   left_stick_x[CVSPRO_JOY_PLAYERS];
	int8_t   left_stick_y[CVSPRO_JOY_PLAYERS];
	int8_t   right_stick_x[CVSPRO_JOY_PLAYERS];
	int8_t   right_stick_y[CVSPRO_JOY_PLAYERS];
	uint32_t unpack_kb, unpack_kb_total;   // none while the total is 0
	char     unpack_name[32];
	uint32_t note_serial;
	char     note[96];
	uint32_t net_state;              // CVSPRO_NET_*, and 0x100 delay-based, 0x200 another version seen, the delay << 16
	uint32_t net_ping;               // ms, ~0 unknown
	char     net_code[24];           // this side's room code, or ""
	uint32_t pause_asked;            // one more each time Pause is chosen on the OSD
	uint32_t pause_state;            // the game's CVSPRO_PAUSE_*
	uint32_t set_asked;              // a setting asked for: a serial << 16, CVSPRO_SET_* << 8, the value
	uint32_t set_taken;              // the serial of the last one the game took
	uint32_t set_state;              // the game's CVSPRO_SETS_* bits
	int8_t   set_value[CVSPRO_SET_VALUES]; // each CVSPRO_SET_* as saved
} MisterJoyShm;

enum { CVSPRO_NET_OFF, CVSPRO_NET_CONNECTING, CVSPRO_NET_PLAYING, CVSPRO_NET_OVER };
#define CVSPRO_NET_OTHER 0x200         // connecting: another version seen on this network (never which)
#define CVSPRO_NET_EXIT 20             // a netplay run's exit: the game started again as it was
#define CVSPRO_RESTART_EXIT 21         // the game asked to be started again (a new crop needs it)

// the pause: running, paused, or not now (netplay, a replay, the test program)
enum { CVSPRO_PAUSE_RUNNING, CVSPRO_PAUSE_PAUSED, CVSPRO_PAUSE_NET, CVSPRO_PAUSE_SCRIPT, CVSPRO_PAUSE_TEST };
// the settings page: volume= (0 to 100), crop= (-1: none), then three acts, the defaults, a
// restart and the test menu opened, then country= (0 auto, 1 usa, 2 japan, 3 export, 4 korea, 5 australia)
#define CVSPRO_SETS 11                 // the arcade's settings, set_value[0] on (the game's test_settings.h, TS_*)
// each as the test menu keeps it (JOIN 1: off; BATTLE is always -1: this game has none)
enum { CVSPRO_SET_DIFFICULTY, CVSPRO_SET_DAMAGE, CVSPRO_SET_TIMER, CVSPRO_SET_SPEED, CVSPRO_SET_CONTINUE, CVSPRO_SET_JOIN,
	CVSPRO_SET_EVENT, CVSPRO_SET_SOUND, CVSPRO_SET_DEMO, CVSPRO_SET_FREEPLAY, CVSPRO_SET_BATTLE };
enum { CVSPRO_SET_VOLUME = 12, CVSPRO_SET_CROP = 13, CVSPRO_SET_DEFAULTS = 14, CVSPRO_SET_RESTART = 15,
	CVSPRO_SET_TEST = 16, CVSPRO_SET_REGION = 17, CVSPRO_SET_LOBBY = 18, CVSPRO_SET_NETSTATS = 19,
	CVSPRO_SET_PALETTES = 20, CVSPRO_SET_GAME = 21, CVSPRO_SET_UNLOCK = 22, CVSPRO_SET_FOUND = 23 };
// LOBBY: 1 opens the online lobby, 0 leaves its match (its value: 1 in one); NETSTATS: 0 none, 1 names, 2 ping, 3 all;
// PALETTES (custom_colors=): 0 all, 1 mine, 2 off; UNLOCK (unlock=): 1 all, 0 earned; GAME: the version played (0 Pro's
// arcade, 1 its Dreamcast, 2 the original's arcade, 3 to 5 its discs: Japan, the USA, Europe); FOUND: a bit for each
// version whose data is there
#define CVSPRO_SETS_SHOWN   1          // set_value holds the arcade's settings
#define CVSPRO_SETS_NET     2          // not now: netplay (both sides play the host's)
#define CVSPRO_SETS_SCRIPT  4          // not now: a replay or a test runs
#define CVSPRO_SETS_TEST    8          // not now: the test program is on
#define CVSPRO_SETS_WAITING 16         // saved, taken at the game's next start (crop too)
#define CVSPRO_SETS_DC      32         // the Dreamcast version: its settings are its own
#define CVSPRO_SETS_VOLUME  64         // set_value has the volume
#define CVSPRO_SETS_UNLOCK  128        // the original Capcom vs. SNK: set_value has its unlock
#define CVSPRO_SETS_TESTMENU 256       // the game opens its test menu when asked
#define CVSPRO_SETS_REGION  512        // set_value has the region (the arcade's)
#define CVSPRO_SETS_LOBBY   1024       // the game has the online lobby
#define CVSPRO_SETS_PALETTES 2048      // set_value has the palettes shown

#endif
