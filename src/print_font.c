/* The font nlPrintf draws with: ASCII's 128 characters, 8 by 8, white with a black shadow. The control
   characters are solid blocks. A file of data alone. */
#include "types.h"

#define o	0x0000	/* clear */
#define s	0x8000	/* the shadow */
#define W	0xffff	/* the letter */

Uint16 print_font[128][8 * 8] = {
	{
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o
	},
	{
		s, s, s, s, s, s, s, s,
		s, s, s, s, s, s, s, s,
		s, s, s, s, s, s, s, s,
		s, s, s, s, s, s, s, s,
		s, s, s, s, s, s, s, s,
		s, s, s, s, s, s, s, s,
		s, s, s, s, s, s, s, s,
		s, s, s, s, s, s, s, s
	},
	{
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W
	},
	{
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W
	},
	{
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W
	},
	{
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W
	},
	{
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W
	},
	{
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W
	},
	{
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W
	},
	{
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W
	},
	{
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W
	},
	{
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W
	},
	{
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W
	},
	{
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W
	},
	{
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W
	},
	{
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W,
		W, W, W, W, W, W, W, W
	},
	{
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o
	},
	{
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o
	},
	{
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o
	},
	{
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o
	},
	{
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o
	},
	{
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o
	},
	{
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o
	},
	{
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o
	},
	{
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o
	},
	{
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o
	},
	{
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o
	},
	{
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o
	},
	{
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o
	},
	{
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o
	},
	{
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o
	},
	{
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o
	},
	{	/* space */
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o
	},
	{	/* ! */
		o, o, W, W, o, o, o, o,
		o, o, W, W, s, o, o, o,
		o, o, W, W, s, o, o, o,
		o, o, W, W, s, o, o, o,
		o, o, o, s, s, o, o, o,
		o, o, W, W, o, o, o, o,
		o, o, W, W, s, o, o, o,
		o, o, o, s, s, o, o, o
	},
	{	/* " */
		o, o, W, o, W, o, o, o,
		o, o, W, s, W, s, o, o,
		o, o, W, s, W, s, o, o,
		o, o, o, s, o, s, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o
	},
	{	/* # */
		o, o, o, o, o, o, o, o,
		o, o, W, o, o, W, o, o,
		o, W, W, W, W, W, W, o,
		o, o, W, s, s, W, s, s,
		o, o, W, s, o, W, s, o,
		o, W, W, W, W, W, W, o,
		o, o, W, s, s, W, s, s,
		o, o, o, s, o, o, s, o
	},
	{	/* $ */
		o, o, o, W, o, o, o, o,
		o, W, W, W, W, W, o, o,
		W, W, s, W, s, W, W, o,
		o, W, W, W, s, o, s, s,
		o, o, s, W, W, W, o, o,
		W, W, o, W, s, W, W, o,
		o, W, W, W, W, W, s, s,
		o, o, s, W, s, s, s, o
	},
	{	/* % */
		o, o, o, o, o, o, o, o,
		o, W, W, o, o, o, W, o,
		o, W, W, s, o, W, o, s,
		o, o, s, s, W, o, s, o,
		o, o, o, W, o, s, o, o,
		o, o, W, o, s, W, W, o,
		o, W, o, s, o, W, W, s,
		o, o, s, o, o, o, s, s
	},
	{	/* & */
		o, o, W, o, o, o, o, o,
		o, W, o, W, o, o, o, o,
		o, o, W, o, s, o, o, o,
		o, W, o, W, o, o, W, o,
		W, o, s, o, W, W, o, s,
		W, s, o, o, W, W, s, o,
		o, W, W, W, o, s, W, o,
		o, o, s, s, s, o, o, s
	},
	{	/* ' */
		o, o, o, W, W, o, o, o,
		o, o, o, o, W, s, o, o,
		o, o, o, W, o, s, o, o,
		o, o, o, o, s, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o
	},
	{	/* ( */
		o, o, o, o, o, o, o, o,
		o, o, o, o, W, o, o, o,
		o, o, o, W, o, s, o, o,
		o, o, o, W, s, o, o, o,
		o, o, o, W, s, o, o, o,
		o, o, o, W, s, o, o, o,
		o, o, o, o, W, o, o, o,
		o, o, o, o, o, s, o, o
	},
	{	/* ) */
		o, o, o, o, o, o, o, o,
		o, o, o, W, o, o, o, o,
		o, o, o, o, W, o, o, o,
		o, o, o, o, W, s, o, o,
		o, o, o, o, W, s, o, o,
		o, o, o, o, W, s, o, o,
		o, o, o, W, o, s, o, o,
		o, o, o, o, s, o, o, o
	},
	{	/* asterisk */
		o, o, o, W, o, o, o, o,
		o, W, o, W, s, W, o, o,
		o, o, W, W, W, o, s, o,
		o, o, o, W, s, s, o, o,
		o, o, W, W, W, o, o, o,
		o, W, o, W, s, W, o, o,
		o, o, s, W, s, o, s, o,
		o, o, o, o, s, o, o, o
	},
	{	/* + */
		o, o, o, W, o, o, o, o,
		o, o, o, W, s, o, o, o,
		o, o, o, W, s, o, o, o,
		W, W, W, W, W, W, W, o,
		o, s, s, W, s, s, s, s,
		o, o, o, W, s, o, o, o,
		o, o, o, W, s, o, o, o,
		o, o, o, o, s, o, o, o
	},
	{	/* , */
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, W, W, o, o, o,
		o, o, o, W, W, s, o, o,
		o, o, o, o, W, s, o, o,
		o, o, o, W, o, s, o, o,
		o, o, o, o, s, o, o, o
	},
	{	/* - */
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		W, W, W, W, W, W, W, o,
		o, s, s, s, s, s, s, s,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o
	},
	{	/* . */
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, W, W, o, o, o,
		o, o, o, W, W, s, o, o,
		o, o, o, o, s, s, o, o
	},
	{	/* slash */
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, W, o, o,
		o, o, o, o, W, o, s, o,
		o, o, o, W, o, s, o, o,
		o, o, W, o, s, o, o, o,
		o, W, o, s, o, o, o, o,
		o, o, s, o, o, o, o, o
	},
	{	/* 0 */
		o, W, W, W, W, W, o, o,
		W, o, s, s, s, W, W, o,
		W, s, o, o, o, W, W, s,
		W, s, o, o, o, W, W, s,
		W, s, o, o, o, W, W, s,
		W, s, o, o, o, W, W, s,
		o, W, W, W, W, W, s, s,
		o, o, s, s, s, s, s, o
	},
	{	/* 1 */
		o, o, o, W, W, o, o, o,
		o, o, W, W, W, s, o, o,
		o, o, o, W, W, s, o, o,
		o, o, o, W, W, s, o, o,
		o, o, o, W, W, s, o, o,
		o, o, o, W, W, s, o, o,
		o, o, o, W, W, s, o, o,
		o, o, o, o, s, s, o, o
	},
	{	/* 2 */
		o, W, W, W, W, W, o, o,
		W, o, s, s, s, W, W, o,
		o, s, o, o, o, W, W, s,
		o, o, o, W, W, W, s, s,
		o, W, W, W, s, s, s, o,
		W, W, s, s, s, o, o, o,
		W, W, W, W, W, W, W, o,
		o, s, s, s, s, s, s, s
	},
	{	/* 3 */
		o, W, W, W, W, W, o, o,
		W, o, s, s, s, W, W, o,
		o, s, o, o, o, W, W, s,
		o, o, W, W, W, W, s, s,
		o, o, o, s, s, W, W, o,
		W, o, o, o, o, W, W, s,
		o, W, W, W, W, W, s, s,
		o, o, s, s, s, s, s, o
	},
	{	/* 4 */
		o, o, o, o, W, W, o, o,
		o, o, o, W, W, W, s, o,
		o, o, W, o, W, W, s, o,
		o, W, o, s, W, W, s, o,
		W, o, s, o, W, W, s, o,
		W, W, W, W, W, W, W, o,
		o, s, s, s, W, W, s, s,
		o, o, o, o, o, s, s, o
	},
	{	/* 5 */
		W, W, W, W, W, W, o, o,
		W, W, s, s, s, s, s, o,
		W, W, W, W, W, W, o, o,
		W, W, s, s, s, W, W, o,
		o, s, s, o, o, W, W, s,
		W, o, o, o, o, W, W, s,
		o, W, W, W, W, W, s, s,
		o, o, s, s, s, s, s, o
	},
	{	/* 6 */
		o, o, W, W, W, o, o, o,
		o, W, W, s, s, s, o, o,
		W, W, W, W, W, W, o, o,
		W, W, s, s, s, W, W, o,
		W, W, s, o, o, W, W, s,
		W, W, s, o, o, W, W, s,
		o, W, W, W, W, W, s, s,
		o, o, s, s, s, s, s, o
	},
	{	/* 7 */
		W, W, W, W, W, W, W, o,
		o, s, s, s, s, W, W, s,
		o, o, o, o, W, W, s, s,
		o, o, o, W, W, s, s, o,
		o, o, o, W, W, s, o, o,
		o, o, o, W, W, s, o, o,
		o, o, o, W, W, s, o, o,
		o, o, o, o, s, s, o, o
	},
	{	/* 8 */
		o, W, W, W, W, W, o, o,
		W, W, s, s, s, W, W, o,
		W, W, s, o, o, W, W, s,
		o, W, W, W, W, W, s, s,
		W, W, s, s, s, W, W, o,
		W, W, s, o, o, W, W, s,
		o, W, W, W, W, W, s, s,
		o, o, s, s, s, s, s, o
	},
	{	/* 9 */
		o, W, W, W, W, W, o, o,
		W, W, s, s, s, W, W, o,
		W, W, s, o, o, W, W, s,
		W, W, s, o, o, W, W, s,
		o, W, W, W, W, W, W, s,
		o, o, s, s, W, W, s, s,
		o, o, W, W, W, s, s, o,
		o, o, o, s, s, s, o, o
	},
	{	/* : */
		o, o, o, o, o, o, o, o,
		o, o, o, W, W, o, o, o,
		o, o, o, W, W, s, o, o,
		o, o, o, o, s, s, o, o,
		o, o, o, W, W, o, o, o,
		o, o, o, W, W, s, o, o,
		o, o, o, o, s, s, o, o,
		o, o, o, o, o, o, o, o
	},
	{	/* ; */
		o, o, o, o, o, o, o, o,
		o, o, o, W, W, o, o, o,
		o, o, o, W, W, s, o, o,
		o, o, o, o, s, s, o, o,
		o, o, o, W, W, o, o, o,
		o, o, o, o, W, s, o, o,
		o, o, o, W, o, s, o, o,
		o, o, o, o, s, o, o, o
	},
	{	/* < */
		o, o, o, o, o, W, o, o,
		o, o, o, o, W, o, s, o,
		o, o, o, W, o, s, o, o,
		o, o, W, o, s, o, o, o,
		o, o, o, W, o, o, o, o,
		o, o, o, o, W, o, o, o,
		o, o, o, o, o, W, o, o,
		o, o, o, o, o, o, s, o
	},
	{	/* = */
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		W, W, W, W, W, W, W, o,
		o, s, s, s, s, s, s, s,
		W, W, W, W, W, W, W, o,
		o, s, s, s, s, s, s, s,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o
	},
	{	/* > */
		o, o, o, W, o, o, o, o,
		o, o, o, o, W, o, o, o,
		o, o, o, o, o, W, o, o,
		o, o, o, o, o, o, W, o,
		o, o, o, o, o, W, o, s,
		o, o, o, o, W, o, s, o,
		o, o, o, W, o, s, o, o,
		o, o, o, o, s, o, o, o
	},
	{	/* ? */
		o, o, W, W, W, o, o, o,
		o, W, o, s, s, W, o, o,
		o, W, s, o, o, W, s, o,
		o, o, s, o, W, o, s, o,
		o, o, o, W, o, s, o, o,
		o, o, o, o, s, o, o, o,
		o, o, o, W, o, o, o, o,
		o, o, o, o, s, o, o, o
	},
	{	/* @ */
		o, o, W, W, W, W, o, o,
		o, W, o, s, s, s, W, o,
		W, o, s, W, W, o, o, W,
		W, s, W, o, s, s, o, W,
		W, s, W, s, o, o, o, W,
		W, s, o, W, W, o, o, W,
		o, W, o, o, s, s, W, o,
		o, o, W, W, W, W, o, s
	},
	{	/* A */
		o, o, o, W, W, o, o, o,
		o, o, W, o, W, W, o, o,
		o, W, o, s, o, W, W, o,
		W, o, s, o, o, W, W, s,
		W, W, W, W, W, W, W, s,
		W, s, s, s, s, W, W, s,
		W, s, o, o, o, W, W, s,
		o, s, o, o, o, o, s, s
	},
	{	/* B */
		W, W, W, W, W, W, o, o,
		W, W, s, s, s, s, W, o,
		W, W, s, o, o, o, W, s,
		W, W, W, W, W, W, o, s,
		W, W, s, s, s, s, W, o,
		W, W, s, o, o, o, W, s,
		W, W, W, W, W, W, o, s,
		o, s, s, s, s, s, s, o
	},
	{	/* C */
		o, o, W, W, W, W, o, o,
		o, W, W, s, s, s, W, o,
		W, W, s, s, o, o, o, s,
		W, W, s, o, o, o, o, o,
		W, W, s, o, o, o, o, o,
		o, W, W, o, o, o, W, o,
		o, o, W, W, W, W, o, s,
		o, o, o, s, s, s, s, o
	},
	{	/* D */
		W, W, W, W, W, o, o, o,
		W, W, s, s, s, W, o, o,
		W, W, s, o, o, o, W, o,
		W, W, s, o, o, o, W, s,
		W, W, s, o, o, o, W, s,
		W, W, s, o, o, W, o, s,
		W, W, W, W, W, o, s, o,
		o, s, s, s, s, s, o, o
	},
	{	/* E */
		W, W, W, W, W, W, W, o,
		W, W, s, s, s, s, s, s,
		W, W, s, o, o, o, o, o,
		W, W, W, W, W, W, o, o,
		W, W, s, s, s, s, s, o,
		W, W, s, o, o, o, o, o,
		W, W, W, W, W, W, W, o,
		o, s, s, s, s, s, s, s
	},
	{	/* F */
		W, W, W, W, W, W, W, o,
		W, W, s, s, s, s, s, s,
		W, W, s, o, o, o, o, o,
		W, W, W, W, W, W, o, o,
		W, W, s, s, s, s, s, o,
		W, W, s, o, o, o, o, o,
		W, W, s, o, o, o, o, o,
		o, s, s, o, o, o, o, o
	},
	{	/* G */
		o, o, W, W, W, W, o, o,
		o, W, W, s, s, s, W, o,
		W, W, s, s, o, o, o, s,
		W, W, s, W, W, W, W, o,
		W, W, s, o, s, W, W, s,
		o, W, W, o, o, W, W, s,
		o, o, W, W, W, W, W, s,
		o, o, o, s, s, s, s, s
	},
	{	/* H */
		W, W, o, o, o, o, W, o,
		W, W, s, o, o, o, W, s,
		W, W, s, o, o, o, W, s,
		W, W, W, W, W, W, W, s,
		W, W, s, s, s, s, W, s,
		W, W, s, o, o, o, W, s,
		W, W, s, o, o, o, W, s,
		o, s, s, o, o, o, o, s
	},
	{	/* I */
		o, o, W, W, o, o, o, o,
		o, o, W, W, s, o, o, o,
		o, o, W, W, s, o, o, o,
		o, o, W, W, s, o, o, o,
		o, o, W, W, s, o, o, o,
		o, o, W, W, s, o, o, o,
		o, o, W, W, s, o, o, o,
		o, o, o, s, s, o, o, o
	},
	{	/* J */
		o, o, o, o, o, W, W, o,
		o, o, o, o, o, W, W, s,
		o, o, o, o, o, W, W, s,
		o, o, o, o, o, W, W, s,
		W, W, o, o, o, W, W, s,
		W, W, s, o, o, W, W, s,
		o, W, W, W, W, W, s, s,
		o, o, s, s, s, s, s, o
	},
	{	/* K */
		W, W, o, o, o, W, o, o,
		W, W, s, o, W, o, s, o,
		W, W, s, W, o, s, o, o,
		W, W, W, W, s, o, o, o,
		W, W, s, W, W, o, o, o,
		W, W, s, o, W, W, o, o,
		W, W, s, o, o, W, W, o,
		o, s, s, o, o, o, s, s
	},
	{	/* L */
		W, W, o, o, o, o, o, o,
		W, W, s, o, o, o, o, o,
		W, W, s, o, o, o, o, o,
		W, W, s, o, o, o, o, o,
		W, W, s, o, o, o, o, o,
		W, W, s, o, o, o, o, o,
		W, W, W, W, W, W, W, o,
		o, s, s, s, s, s, s, s
	},
	{	/* M */
		W, o, o, o, o, o, W, o,
		W, W, o, o, o, W, W, s,
		W, W, W, o, W, W, W, s,
		W, s, W, W, W, W, W, s,
		W, s, o, W, s, W, W, s,
		W, s, o, o, s, W, W, s,
		W, s, o, o, o, W, W, s,
		o, s, o, o, o, o, s, s
	},
	{	/* N */
		W, W, o, o, o, o, W, o,
		W, W, W, o, o, o, W, s,
		W, W, W, W, o, o, W, s,
		W, W, s, W, W, o, W, s,
		W, W, s, o, W, W, W, s,
		W, W, s, o, o, W, W, s,
		W, W, s, o, o, o, W, s,
		o, s, s, o, o, o, o, s
	},
	{	/* O */
		o, o, W, W, W, o, o, o,
		o, W, W, s, s, W, o, o,
		W, W, s, s, o, o, W, o,
		W, W, s, o, o, o, W, s,
		W, W, s, o, o, o, W, s,
		o, W, W, o, o, W, o, s,
		o, o, W, W, W, o, s, o,
		o, o, o, s, s, s, o, o
	},
	{	/* P */
		W, W, W, W, W, W, s, o,
		W, W, s, s, s, s, W, o,
		W, W, s, o, o, o, W, s,
		W, W, W, W, W, W, o, s,
		W, W, s, s, s, s, s, o,
		W, W, s, o, o, o, o, o,
		W, W, s, o, o, o, o, o,
		o, s, s, o, o, o, o, o
	},
	{	/* Q */
		o, o, W, W, W, o, o, o,
		o, W, W, s, s, W, o, o,
		W, W, s, s, o, o, W, o,
		W, W, s, o, o, o, W, s,
		W, W, s, W, W, o, W, s,
		o, W, W, o, s, W, o, s,
		o, o, W, W, W, o, W, o,
		o, o, o, s, s, s, o, s
	},
	{	/* R */
		W, W, W, W, W, W, o, o,
		W, W, s, s, s, W, W, o,
		W, W, s, o, o, W, W, s,
		W, W, W, W, W, W, s, s,
		W, W, s, s, W, W, s, o,
		W, W, s, o, o, W, W, o,
		W, W, s, o, o, W, W, s,
		o, s, s, o, o, o, s, s
	},
	{	/* S */
		o, W, W, W, W, W, o, o,
		W, W, s, s, s, s, W, o,
		W, W, s, o, o, o, o, s,
		o, W, W, W, W, W, o, o,
		o, o, s, s, s, s, W, o,
		W, W, o, o, o, o, W, s,
		o, W, W, W, W, W, o, s,
		o, o, s, s, s, s, s, o
	},
	{	/* T */
		W, W, W, W, W, W, W, W,
		o, s, s, W, W, s, s, s,
		o, o, o, W, W, s, o, o,
		o, o, o, W, W, s, o, o,
		o, o, o, W, W, s, o, o,
		o, o, o, W, W, s, o, o,
		o, o, o, W, W, s, o, o,
		o, o, o, o, s, s, o, o
	},
	{	/* U */
		W, W, o, o, o, o, W, o,
		W, W, s, o, o, o, W, s,
		W, W, s, o, o, o, W, s,
		W, W, s, o, o, o, W, s,
		W, W, s, o, o, o, W, s,
		W, W, s, o, o, o, W, s,
		o, W, W, W, W, W, o, s,
		o, o, s, s, s, s, s, o
	},
	{	/* V */
		W, W, o, o, o, o, W, o,
		W, W, s, o, o, o, W, s,
		W, W, s, o, o, W, o, s,
		o, W, W, o, o, W, s, o,
		o, W, W, s, W, o, s, o,
		o, o, W, W, W, s, o, o,
		o, o, W, W, s, s, o, o,
		o, o, o, s, s, o, o, o
	},
	{	/* W */
		W, W, o, o, o, o, W, o,
		W, W, s, o, o, o, W, s,
		W, W, s, W, o, o, W, s,
		W, W, W, W, W, o, W, s,
		W, W, W, s, W, W, W, s,
		W, W, s, s, o, W, W, s,
		W, s, s, o, o, o, W, s,
		o, s, o, o, o, o, o, s
	},
	{	/* X */
		W, W, o, o, o, o, W, W,
		o, W, W, o, o, W, o, s,
		o, o, W, W, W, o, s, o,
		o, o, o, W, W, s, o, o,
		o, o, W, o, W, W, o, o,
		o, W, o, s, o, W, W, o,
		W, W, s, o, o, o, W, W,
		o, s, s, o, o, o, o, s
	},
	{	/* Y */
		W, W, o, o, o, o, o, W,
		o, W, W, o, o, o, W, o,
		o, o, W, W, o, W, o, s,
		o, o, o, W, W, o, s, o,
		o, o, o, W, W, s, o, o,
		o, o, o, W, W, s, o, o,
		o, o, o, W, W, s, o, o,
		o, o, o, o, s, s, o, o
	},
	{	/* Z */
		W, W, W, W, W, W, W, o,
		s, s, s, s, W, W, s, s,
		o, o, o, W, W, s, s, o,
		o, o, W, W, s, s, o, o,
		o, W, W, s, s, o, o, o,
		W, W, s, s, o, o, o, o,
		W, W, W, W, W, W, W, o,
		o, s, s, s, s, s, s, s
	},
	{	/* [ */
		o, o, W, W, W, W, o, o,
		o, o, W, W, s, s, s, o,
		o, o, W, W, s, o, o, o,
		o, o, W, W, s, o, o, o,
		o, o, W, W, s, o, o, o,
		o, o, W, W, s, o, o, o,
		o, o, W, W, W, W, o, o,
		o, o, o, s, s, s, s, o
	},
	{	/* backslash */
		W, o, o, o, o, o, o, o,
		o, W, o, o, o, o, o, o,
		o, o, W, o, o, o, o, o,
		o, o, o, W, o, o, o, o,
		o, o, o, o, W, o, o, o,
		o, o, o, o, o, W, o, o,
		o, o, o, o, o, o, W, o,
		o, o, o, o, o, o, o, s
	},
	{	/* ] */
		o, o, W, W, W, W, o, o,
		o, o, o, s, W, W, s, o,
		o, o, o, o, W, W, s, o,
		o, o, o, o, W, W, s, o,
		o, o, o, o, W, W, s, o,
		o, o, o, o, W, W, s, o,
		o, o, W, W, W, W, s, o,
		o, o, o, s, s, s, s, o
	},
	{	/* ^ */
		o, o, o, o, o, o, o, o,
		o, o, o, W, o, o, o, o,
		o, o, W, o, W, o, o, o,
		o, W, o, s, o, W, o, o,
		o, o, s, o, o, o, s, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o
	},
	{	/* _ */
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		W, W, W, W, W, W, W, o,
		o, s, s, s, s, s, s, s
	},
	{	/* ` */
		o, o, o, W, W, o, o, o,
		o, o, o, W, s, s, o, o,
		o, o, o, o, W, o, o, o,
		o, o, o, o, o, s, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o
	},
	{	/* a */
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, W, W, W, W, o, o,
		o, o, o, s, s, W, W, o,
		o, o, W, W, W, W, W, s,
		o, W, s, s, s, W, W, s,
		o, o, W, W, W, W, W, s,
		o, o, o, s, s, s, s, s
	},
	{	/* b */
		o, W, W, o, o, o, o, o,
		o, W, W, s, o, o, o, o,
		o, W, W, W, W, W, o, o,
		o, W, W, s, s, s, W, o,
		o, W, W, s, o, o, W, s,
		o, W, W, s, o, o, W, s,
		o, W, W, W, W, W, o, s,
		o, o, s, s, s, s, s, o
	},
	{	/* c */
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, W, W, W, W, o, o,
		o, W, W, s, s, s, W, o,
		o, W, W, s, o, o, o, s,
		o, W, W, s, o, o, W, o,
		o, o, W, W, W, W, o, s,
		o, o, o, s, s, s, s, o
	},
	{	/* d */
		o, o, o, o, o, W, W, o,
		o, o, o, o, o, W, W, s,
		o, o, W, W, W, W, W, s,
		o, W, o, s, s, W, W, s,
		o, W, s, o, o, W, W, s,
		o, W, s, o, o, W, W, s,
		o, o, W, W, W, W, W, s,
		o, o, o, s, s, s, s, s
	},
	{	/* e */
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, W, W, W, W, o, o,
		o, W, W, s, s, s, W, o,
		o, W, W, W, W, W, W, s,
		o, W, W, s, s, s, s, s,
		o, o, W, W, W, W, o, o,
		o, o, o, s, s, s, s, o
	},
	{	/* f */
		o, o, o, o, W, W, W, o,
		o, o, o, W, W, s, s, s,
		o, W, W, W, W, W, W, o,
		o, o, s, W, W, s, s, s,
		o, o, o, W, W, s, o, o,
		o, o, o, W, W, s, o, o,
		o, o, o, W, W, s, o, o,
		o, o, o, o, s, s, o, o
	},
	{	/* g */
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, W, W, W, W, o, o,
		o, W, o, s, s, W, W, o,
		o, W, s, o, o, W, W, s,
		o, o, W, W, W, W, W, s,
		o, o, o, s, s, W, W, s,
		o, o, W, W, W, W, s, s
	},
	{	/* h */
		o, W, W, o, o, o, o, o,
		o, W, W, s, o, o, o, o,
		o, W, W, W, W, W, o, o,
		o, W, W, s, s, s, W, o,
		o, W, W, s, o, o, W, s,
		o, W, W, s, o, o, W, s,
		o, W, W, s, o, o, W, s,
		o, o, s, s, o, o, o, s
	},
	{	/* i */
		o, o, o, W, W, o, o, o,
		o, o, o, o, s, s, o, o,
		o, o, o, W, W, o, o, o,
		o, o, o, W, W, s, o, o,
		o, o, o, W, W, s, o, o,
		o, o, o, W, W, s, o, o,
		o, o, o, W, W, s, o, o,
		o, o, o, o, s, s, o, o
	},
	{	/* j */
		o, o, o, W, W, o, o, o,
		o, o, o, o, s, s, o, o,
		o, o, o, W, W, o, o, o,
		o, o, o, W, W, s, o, o,
		o, o, o, W, W, s, o, o,
		o, o, o, W, W, s, o, o,
		o, o, o, W, W, s, o, o,
		o, W, W, W, s, s, o, o
	},
	{	/* k */
		o, W, W, o, o, o, o, o,
		o, W, W, s, o, o, o, o,
		o, W, W, s, o, W, W, o,
		o, W, W, s, W, W, s, s,
		o, W, W, W, W, s, s, o,
		o, W, W, s, W, W, o, o,
		o, W, W, s, o, W, W, o,
		o, o, s, s, o, o, s, s
	},
	{	/* l */
		o, o, W, W, W, o, o, o,
		o, o, o, W, W, s, o, o,
		o, o, o, W, W, s, o, o,
		o, o, o, W, W, s, o, o,
		o, o, o, W, W, s, o, o,
		o, o, o, W, W, s, o, o,
		o, o, o, W, W, s, o, o,
		o, o, o, o, s, s, o, o
	},
	{	/* m */
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, W, W, W, o, W, o, o,
		o, W, W, s, W, o, W, o,
		o, W, W, s, W, s, W, s,
		o, W, W, s, W, s, W, s,
		o, W, W, s, W, s, W, s,
		o, o, s, s, o, s, o, s
	},
	{	/* n */
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, W, W, W, W, W, o, o,
		o, W, W, s, s, s, W, o,
		o, W, W, s, o, o, W, s,
		o, W, W, s, o, o, W, s,
		o, W, W, s, o, o, W, s,
		o, o, s, s, o, o, o, s
	},
	{	/* o */
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, W, W, W, W, o, o,
		o, W, W, s, s, s, W, o,
		o, W, W, s, o, o, W, s,
		o, W, W, s, o, o, W, s,
		o, o, W, W, W, W, o, s,
		o, o, o, s, s, s, s, o
	},
	{	/* p */
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, W, W, W, W, W, o, o,
		o, W, W, s, s, s, W, o,
		o, W, W, s, o, o, W, s,
		o, W, W, W, W, W, o, s,
		o, W, W, s, s, s, s, o,
		o, W, W, s, o, o, o, o
	},
	{	/* q */
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, W, W, W, W, W, o,
		o, W, o, s, s, W, W, s,
		o, W, s, o, o, W, W, s,
		o, o, W, W, W, W, W, s,
		o, o, o, s, s, W, W, s,
		o, o, o, o, o, W, W, s
	},
	{	/* r */
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, W, W, o, W, W, o,
		o, o, W, W, W, o, s, s,
		o, o, W, W, s, s, o, o,
		o, o, W, W, s, o, o, o,
		o, o, W, W, s, o, o, o,
		o, o, o, s, s, o, o, o
	},
	{	/* s */
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, W, W, W, W, o, o,
		o, W, W, s, s, s, s, o,
		o, o, W, W, W, W, o, o,
		o, o, o, s, s, W, W, o,
		o, W, W, W, W, W, s, s,
		o, o, s, s, s, s, s, o
	},
	{	/* t */
		o, o, o, o, o, o, o, o,
		o, o, o, W, W, o, o, o,
		o, W, W, W, W, W, W, o,
		o, o, s, W, W, s, s, s,
		o, o, o, W, W, s, o, o,
		o, o, o, W, W, s, o, o,
		o, o, o, o, W, W, W, o,
		o, o, o, o, o, s, s, s
	},
	{	/* u */
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, W, o, o, o, W, W, o,
		o, W, s, o, o, W, W, s,
		o, W, s, o, o, W, W, s,
		o, W, s, o, o, W, W, s,
		o, o, W, W, W, W, W, s,
		o, o, o, s, s, s, s, s
	},
	{	/* v */
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, W, o, o, o, W, W, o,
		o, W, s, o, o, W, W, s,
		o, W, s, o, o, W, W, s,
		o, o, W, o, W, W, s, s,
		o, o, o, W, W, s, s, o,
		o, o, o, o, s, s, o, o
	},
	{	/* w */
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, W, W, o, o, o, W, o,
		o, W, W, s, W, o, W, s,
		o, W, W, s, W, s, W, s,
		o, W, W, s, W, s, W, s,
		o, o, W, W, o, W, o, s,
		o, o, o, s, s, o, s, o
	},
	{	/* x */
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, W, o, o, o, W, W, o,
		o, o, W, o, W, W, s, s,
		o, o, o, W, W, s, s, o,
		o, o, W, W, W, W, o, o,
		o, W, W, s, s, W, W, o,
		o, o, s, s, o, o, s, s
	},
	{	/* y */
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, W, o, o, o, W, W, o,
		o, W, s, o, o, W, W, s,
		o, W, s, o, o, W, W, s,
		o, o, W, W, W, W, W, s,
		o, o, o, s, s, W, W, s,
		o, W, W, W, W, W, s, s
	},
	{	/* z */
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, W, W, W, W, W, W, o,
		o, o, s, s, W, W, s, s,
		o, o, o, W, W, s, s, o,
		o, o, W, W, s, s, o, o,
		o, W, W, W, W, W, W, o,
		o, o, s, s, s, s, s, s
	},
	{	/* { */
		o, o, o, o, W, o, o, o,
		o, o, o, W, o, s, o, o,
		o, o, o, W, s, o, o, o,
		o, o, W, o, s, o, o, o,
		o, o, o, W, o, o, o, o,
		o, o, o, W, s, o, o, o,
		o, o, o, o, W, o, o, o,
		o, o, o, o, o, s, o, o
	},
	{	/* | */
		o, o, o, W, o, o, o, o,
		o, o, o, W, s, o, o, o,
		o, o, o, W, s, o, o, o,
		o, o, o, W, s, o, o, o,
		o, o, o, W, s, o, o, o,
		o, o, o, W, s, o, o, o,
		o, o, o, W, s, o, o, o,
		o, o, o, o, s, o, o, o
	},
	{	/* } */
		o, o, W, o, o, o, o, o,
		o, o, o, W, o, o, o, o,
		o, o, o, W, s, o, o, o,
		o, o, o, o, W, o, o, o,
		o, o, o, W, o, s, o, o,
		o, o, o, W, s, o, o, o,
		o, o, W, o, s, o, o, o,
		o, o, o, s, o, o, o, o
	},
	{	/* ~ */
		o, o, o, o, o, o, o, o,
		o, o, W, W, o, o, W, o,
		o, W, o, s, W, W, o, s,
		o, o, s, o, o, s, s, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o,
		o, o, o, o, o, o, o, o
	},
	{
		o, o, o, o, o, o, o, o,
		o, W, W, W, W, W, s, o,
		o, s, s, s, s, W, s, o,
		o, o, o, o, o, W, s, o,
		o, o, o, o, W, W, W, s,
		o, o, o, o, o, W, s, o,
		o, o, o, o, o, s, o, o,
		o, o, o, o, o, o, o, o
	}
} ;
