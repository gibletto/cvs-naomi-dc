/* nlcomb: the number of ways to choose k of n. */
#include "types.h"

Sint32 nlCombination( Sint32 n, Sint32 k )
{
	Sint32 den = 1, num = 1;

	while( k != 0 ){
		den *= k;
		num *= n - k + 1;
		k--;
	}
	return num / den;
}
