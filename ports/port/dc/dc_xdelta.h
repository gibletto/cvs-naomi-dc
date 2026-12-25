/* dc_xdelta.h  Parts of an xdelta3 delta's result, made in memory (dc_xdelta.c) */
#ifndef DC_XDELTA_H
#define DC_XDELTA_H

#include <stdint.h>

typedef struct DC_XDELTA DC_XDELTA;
/* n bytes of the source from at on; 0 when they can't be read */
typedef int (*DC_XDELTA_SOURCE)(void* user, uint32_t at, uint8_t* to, uint32_t n);

/* the delta stays the caller's, kept until the close; NULL when it is not one this reads */
DC_XDELTA* dc_xdelta_open(const uint8_t* delta, uint32_t n, DC_XDELTA_SOURCE source, void* user);
int dc_xdelta_read(DC_XDELTA* x, uint32_t at, uint8_t* to, uint32_t n);     /* the result's bytes; 0 when it fails */
void dc_xdelta_close(DC_XDELTA* x);

#endif
