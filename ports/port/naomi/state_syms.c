/*
 * state_syms.c  The executable's programs' names (port/tools/state_syms.py), for the state checksum that every host
 * makes the same; only netplay needs them, and a build without it (3DS, PSP) leaves them out for the memory
 */

#include "naomi_state.h"

#if defined(CVSPRO_ARCADE) && defined(CVSPRO_NETPLAY)
extern const STATE_SYM arc_state_syms[];
extern const unsigned arc_state_nsyms;
#endif
#if defined(CVSPRO_DC) && defined(CVSPRO_NETPLAY)
extern const STATE_SYM dc_state_syms[];
extern const unsigned dc_state_nsyms;
#endif

#if defined(CVSPRO_CVS1) && defined(CVSPRO_NETPLAY)
extern const STATE_SYM cvs1_state_syms[];
extern const unsigned cvs1_state_nsyms;
#endif
#if defined(CVSPRO_CVS1DC) && defined(CVSPRO_NETPLAY)
extern const STATE_SYM cvs1dc_state_syms[], cvs1us_state_syms[], cvs1eu_state_syms[];
extern const unsigned cvs1dc_state_nsyms, cvs1us_state_nsyms, cvs1eu_state_nsyms;
#endif

const STATE_SYM* state_syms(const HOST_PROGRAM* p, unsigned* n) {
    (void)p;
#if defined(CVSPRO_ARCADE) && defined(CVSPRO_NETPLAY)
    if (p == &arc_program) {
        *n = arc_state_nsyms;
        return arc_state_syms;
    }
#endif
#if defined(CVSPRO_DC) && defined(CVSPRO_NETPLAY)
    if (p == &dc_program) {
        *n = dc_state_nsyms;
        return dc_state_syms;
    }
#endif
#if defined(CVSPRO_CVS1) && defined(CVSPRO_NETPLAY)
    if (p == &cvs1_program) {
        *n = cvs1_state_nsyms;
        return cvs1_state_syms;
    }
#endif
#if defined(CVSPRO_CVS1DC) && defined(CVSPRO_NETPLAY)
    if (p == &cvs1dc_program) {
        *n = cvs1dc_state_nsyms;
        return cvs1dc_state_syms;
    }
    if (p == &cvs1us_program) {
        *n = cvs1us_state_nsyms;
        return cvs1us_state_syms;
    }
    if (p == &cvs1eu_program) {
        *n = cvs1eu_state_nsyms;
        return cvs1eu_state_syms;
    }
#endif
    *n = 0;
    return NULL;
}
