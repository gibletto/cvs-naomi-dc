/* misc: PPP's words in the network's byte order: puts a 32- or 16-bit value at p, high byte first,
   and gives back where it ends, or reads one back. */

static char unk_00[5];		/* not used */

unsigned char *PP_put32( unsigned char *p, unsigned long v )
{
	*p++ = v >> 24;
	*p++ = v >> 16;
	*p++ = v >> 8;
	*p++ = v;
	return p;
}

unsigned char *PP_put16( unsigned char *p, unsigned short v )
{
	*p++ = v >> 8;
	*p++ = v;
	return p;
}

unsigned short PP_get16( unsigned char *p )
{
	unsigned short v;

	v = *p++ << 8;
	v |= *p;
	return v;
}

unsigned long PP_get32( unsigned char *p )
{
	unsigned long v;

	v = *p++;
	v <<= 8;
	v |= *p++;
	v <<= 8;
	v |= *p++;
	v <<= 8;
	v |= *p;
	return v;
}
