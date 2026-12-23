/* nlbezier: a point on a Bezier curve, the sum of the control points weighted by the Bernstein polynomials. */
#include "../libnaomi/nlvec.h"

/* the curve's description: the control points' count is behind a pointer */
typedef struct NLBEZIER {
	Sint32	unk_00;
	Sint32	*count;
} NLBEZIER;

extern Sint32 nlCombination( Sint32 n, Sint32 k );
extern Float pow( Float x, Float y );

void nlBezierCurve( const NLVECTOR3 *point, Float *out, const NLBEZIER *curve, Float t )
{
	Sint32 n, i;
	Float u, s;
	Float p, q;
	Float *o;
	Sint32 c;
	Float b;

	s = t;
	u = 1.0f - s;
	o = out;
	n = *curve->count - 1;
	o[0] = 0.0f;
	o[1] = 0.0f;
	o[2] = 0.0f;
	for( i = 0; i <= n; i++ ){
		c = nlCombination( n, i );
		p = pow( s, i );
		q = pow( u, n - i );
		b = c * p * q;
		o[0] += point[i].x * b;
		o[1] += point[i].y * b;
		o[2] += point[i].z * b;
	}
}
