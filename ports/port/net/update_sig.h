#ifndef UPDATE_SIG_H
#define UPDATE_SIG_H

/*
 * update_sig.c  A release's package and its signature (PACKAGE.sig), checked against the maintainer's public key
 */

#include <stddef.h>

/* 1 when SIG_TEXT (128 hex digits) is the maintainer's signature of the N bytes at DATA, a package called NAME */
int update_signed(const unsigned char* data, size_t n, const char* name, const char* sig_text);

/* PACKAGE's file against PACKAGE.sig beside it, for the MiSTer's update script: 0 good, 1 not, 2 a file missing */
int update_check_file(const char* package);

#endif
