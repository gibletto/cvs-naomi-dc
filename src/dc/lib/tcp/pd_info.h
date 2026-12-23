/* A packet driver's description of itself (driver_info). */
#ifndef PD_INFO_H
#define PD_INFO_H

typedef struct {
	long version;
	unsigned char class;
	unsigned char type;
	unsigned char number;
	char *name;
	char functionality;
} PD_DRIVER_INFO;

#endif
