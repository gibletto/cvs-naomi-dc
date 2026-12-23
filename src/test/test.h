/* The test program's own work and routines. */
#ifndef TEST_H
#define TEST_H

#define SYS_HALF	0x60	/* SystemWork is cleared in two halves: at power on, and for each game */

extern Uint32 peri_bit ;	/* what is in each side's Dreamcast port (peri_ck) */

/* test_sys.c */
extern const SYS_SET sys_set_tbl[8] ;	/* each country's settings */

/* test_mode.c */
extern void test_main( void ) ;	/* the test menus, once a frame */

#endif
