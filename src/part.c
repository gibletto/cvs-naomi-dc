/* A part's sprite set from its picture: the picture's place by the work, turned by the sprite's
   angle (or not, in the second forms), its texture flipped with the work and its size; and a
   part's pictures stepped through by their frames. */
#include "libc.h"
#include "part.h"

/****************************************************************/
/*			A picture set, turned by the sprite's angle			*/
/****************************************************************/
void part_cel_set( PLAYER_WORK *w, const PART_CEL *cel, const VEC2 *scale )
{
	VEC3 src, dst ;
	Float x, y, u0, u1 ;

	w->tile.sprno = cel->sprno ;
	if( w->chr_dir == 1 ) w->tile.attr |= 0x10 ;
	x = cel->x * scale->x ;
	y = cel->y * scale->y ;
	if( w->tile.attr & 0x10 ) src.x = x ;
	else src.x = -x ;
	src.y = y ;
	src.z = 0.0f ;
	nlPushMatrix( NULL ) ;
	nlUnitMatrix( ) ;
	nlRotateAZ( w->tile.ang ) ;
	nlCalcPoint( &src, &dst ) ;
	nlPopMatrix( 1 ) ;
	x = dst.x ;
	y = dst.y ;
	if( w->tile.attr & 0x10 ){
		u0 = -cel->u1 + 1.0f ;
		u1 = -cel->u0 + 1.0f ;
	} else {
		u0 = cel->u0 ;
		u1 = cel->u1 ;
	}
	PIX( w->xyz.x ) += x ;
	PIX( w->xyz.y ) += y ;
	w->tile.u0 = u0 ;
	w->tile.u1 = u1 ;
	w->tile.v0 = cel->v0 ;
	w->tile.v1 = cel->v1 ;
	x = w->tile.u1 - w->tile.u0 ;
	y = w->tile.v1 - w->tile.v0 ;
	w->scale.x = fabs( x * scale->x ) ;
	w->scale.y = fabs( y * scale->y ) ;
	w->tile.listType = -1 ;
}

/* the same, not turned */
void part_cel_set2( PLAYER_WORK *w, const PART_CEL *cel, VEC2 *scale )
{
	VEC3 src, dst ;	/* not used */
	Float x, y, u0, u1 ;

	w->tile.sprno = cel->sprno ;
	if( w->chr_dir == 1 ) w->tile.attr |= 0x10 ;
	x = cel->x * scale->x ;
	y = cel->y * scale->y ;
	if( !( w->tile.attr & 0x10 ) ) x *= -1.0f ;
	if( w->tile.attr & 0x10 ){
		u0 = -cel->u1 + 1.0f ;
		u1 = -cel->u0 + 1.0f ;
	} else {
		u0 = cel->u0 ;
		u1 = cel->u1 ;
	}
	PIX( w->xyz.x ) += x ;
	PIX( w->xyz.y ) += y ;
	w->tile.u0 = u0 ;
	w->tile.u1 = u1 ;
	w->tile.v0 = cel->v0 ;
	w->tile.v1 = cel->v1 ;
	x = w->tile.u1 - w->tile.u0 ;
	y = w->tile.v1 - w->tile.v0 ;
	w->scale.x = fabs( x * scale->x ) ;
	w->scale.y = fabs( y * scale->y ) ;
	w->tile.listType = -1 ;
}

/****************************************************************/
/*			A part's pictures, not turned						*/
/****************************************************************/
void part_anm_init2( PLAYER_WORK *w, const PART_ANM *anm )
{
	w->cg_ctr = 0 ;
	w->spr_no = 0 ;
	w->tile.listType = -1 ;
}

/* its picture this frame, set: -1 on the last frame of its last picture */
int part_anm_move2( PLAYER_WORK *w, const PART_ANM *anm, VEC2 *scale )
{
	const PART_CEL *cel, *now ;
	Sint8 flag ;
	Float x, y, u0, u1 ;

	cel = anm->cel ;
	flag = 0 ;
	w->spr_no ++ ;
	if( w->cg_ctr == anm->num - 1 ){
		if( w->spr_no == cel[w->cg_ctr].time ) flag = -1 ;
	}
	if( w->spr_no > cel[w->cg_ctr].time ){
		w->spr_no = 0 ;
		w->cg_ctr ++ ;
		if( w->cg_ctr == anm->num ) w->cg_ctr = 0 ;
	}
	if( w->chr_dir == 1 ) w->tile.attr |= 0x10 ;
	else w->tile.attr &= ~0x10 ;
	x = ( now = &cel[w->cg_ctr] )->x * scale->x ;	/* now set where it is first read */
	y = now->y * scale->y ;
	if( !( w->tile.attr & 0x10 ) ) x *= -1.0f ;
	if( w->tile.attr & 0x10 ){
		u0 = -cel[w->cg_ctr].u1 + 1.0f ;
		u1 = -cel[w->cg_ctr].u0 + 1.0f ;
	} else {
		u0 = cel[w->cg_ctr].u0 ;
		u1 = cel[w->cg_ctr].u1 ;
	}
	PIX( w->xyz.x ) += x ;
	PIX( w->xyz.y ) += y ;
	w->tile.u0 = u0 ;
	w->tile.u1 = u1 ;
	w->tile.v0 = cel[w->cg_ctr].v0 ;
	w->tile.v1 = cel[w->cg_ctr].v1 ;
	w->tile.sprno = cel[w->cg_ctr].sprno ;
	x = cel[w->cg_ctr].u1 - cel[w->cg_ctr].u0 ;
	y = cel[w->cg_ctr].v1 - cel[w->cg_ctr].v0 ;
	w->scale.x = x * scale->x ;
	w->scale.y = y * scale->y ;
	return flag ;
}

/****************************************************************/
/*			A part's pictures, turned							*/
/****************************************************************/
void part_anm_init( PLAYER_WORK *w, const PART_ANM *anm )
{
	w->cg_ctr = 0 ;
	w->spr_no = 0 ;
	w->tile.listType = -1 ;
}

/* its picture this frame, set: -1 when it starts again */
int part_anm_move( PLAYER_WORK *w, const PART_ANM *anm, VEC2 *scale )
{
	VEC3 src, dst ;
	const PART_CEL *cel ;
	Sint8 flag ;
	Float x, y, u0, u1 ;

	cel = anm->cel ;
	flag = 0 ;
	if( ++ w->spr_no >= cel[w->cg_ctr].time ){
		w->spr_no = 0 ;
		if( ++ w->cg_ctr >= anm->num ){
			flag = -1 ;
			w->cg_ctr = 0 ;
		}
	}
	if( w->chr_dir == 1 ) w->tile.attr |= 0x10 ;
	else w->tile.attr &= ~0x10 ;
	x = cel[w->cg_ctr].x * scale->x ;
	y = cel[w->cg_ctr].y * scale->y ;
	if( w->tile.attr & 0x10 ) src.x = x ;
	else src.x = -x ;
	src.y = y ;
	src.z = 0.0f ;
	nlPushMatrix( NULL ) ;
	nlUnitMatrix( ) ;
	nlRotateAZ( w->tile.ang ) ;
	nlCalcPoint( &src, &dst ) ;
	nlPopMatrix( 1 ) ;
	x = dst.x ;
	y = dst.y ;
	if( w->tile.attr & 0x10 ){
		u0 = -cel[w->cg_ctr].u1 + 1.0f ;
		u1 = -cel[w->cg_ctr].u0 + 1.0f ;
	} else {
		u0 = cel[w->cg_ctr].u0 ;
		u1 = cel[w->cg_ctr].u1 ;
	}
	PIX( w->xyz.x ) += x ;
	PIX( w->xyz.y ) += y ;
	w->tile.u0 = u0 ;
	w->tile.u1 = u1 ;
	w->tile.v0 = cel[w->cg_ctr].v0 ;
	w->tile.v1 = cel[w->cg_ctr].v1 ;
	w->tile.sprno = cel[w->cg_ctr].sprno ;
	x = cel[w->cg_ctr].u1 - cel[w->cg_ctr].u0 ;
	y = cel[w->cg_ctr].v1 - cel[w->cg_ctr].v0 ;
	w->scale.x = x * scale->x ;
	w->scale.y = y * scale->y ;
	return flag ;
}
