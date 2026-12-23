/* A 512 by 512 picture drawn from four 256 by 256 textures, in five ways (nothing calls it). */
#include "nl.h"

static void stage_pic_disp0( void ) ;
static void stage_pic_disp1( void ) ;
static void stage_pic_disp2( void ) ;
static void stage_pic_disp3( void ) ;
static void stage_pic_disp4( void ) ;

/* the picture's four quarters, by rows and by columns */
static VEC2 pic_pos0[4] = { { 0.0f, 0.0f }, { 0.0f, 256.0f }, { 256.0f, 0.0f }, { 256.0f, 256.0f } } ;
static VEC2 pic_pos[4] = { { 0.0f, 0.0f }, { 256.0f, 0.0f }, { 0.0f, 256.0f }, { 256.0f, 256.0f } } ;

/****************************************************************/
/*			A 512 by 512 picture from four textures, of the		*/
/*			kind no (nothing calls it)							*/
/****************************************************************/
void stage_pic_disp( Uint8 no )
{
	if( no == 0 ) stage_pic_disp0() ;
	else if( no == 1 ) stage_pic_disp1() ;
	else if( no == 2 ) stage_pic_disp2() ;
	else if( no == 3 ) stage_pic_disp3() ;
	else stage_pic_disp4() ;
}

static void stage_pic_disp0( void )
{
	NLsprarg spr ;
	int i ;

	spr.u0 = 0.0f ;
	spr.u1 = 1.0f ;
	spr.v0 = 0.0f ;
	spr.v1 = 1.0f ;
	spr.ang = 0 ;
	spr.trnsl = 1.0f ;
	spr.listType = -1 ;
	spr.attr = 5 ;
	spr.z = 100.0f ;
	spr.zm_x = 1.0f ;
	spr.zm_y = 1.0f ;
	for( i = 0 ; i < 4 ; i ++ ){
		spr.sprno = 0x550 + i ;
		spr.x = pic_pos[i].x ;
		spr.y = pic_pos[i].y ;
		nlSprPut( &spr ) ;
	}
}

/* one texture, at twice its size */
static void stage_pic_disp1( void )
{
	NLsprarg spr ;

	spr.u0 = 0.0f ;
	spr.u1 = 1.0f ;
	spr.v0 = 0.0f ;
	spr.v1 = 1.0f ;
	spr.ang = 0 ;
	spr.trnsl = 1.0f ;
	spr.listType = -1 ;
	spr.attr = 5 ;
	spr.sprno = 0x554 ;
	spr.x = 0.0f ;
	spr.y = 0.0f ;
	spr.z = 100.0f ;
	spr.zm_x = 2.0f ;
	spr.zm_y = 2.0f ;
	nlSprPut( &spr ) ;
}

static void stage_pic_disp2( void )
{
	NLsprarg spr ;
	int i ;

	spr.u0 = 0.0f ;
	spr.u1 = 1.0f ;
	spr.v0 = 0.0f ;
	spr.v1 = 1.0f ;
	spr.ang = 0 ;
	spr.trnsl = 1.0f ;
	spr.listType = -1 ;
	spr.attr = 5 ;
	spr.z = 100.0f ;
	spr.zm_x = 1.0f ;
	spr.zm_y = 1.0f ;
	for( i = 0 ; i < 4 ; i ++ ){
		spr.sprno = 0x555 + i ;
		spr.x = pic_pos[i].x ;
		spr.y = pic_pos[i].y ;
		nlSprPut( &spr ) ;
	}
}

/* the top two in palette 32, the bottom two in 48 */
static void stage_pic_disp3( void )
{
	NLsprarg spr ;
	int i ;

	spr.u0 = 0.0f ;
	spr.u1 = 1.0f ;
	spr.v0 = 0.0f ;
	spr.v1 = 1.0f ;
	spr.ang = 0 ;
	spr.trnsl = 1.0f ;
	spr.listType = -1 ;
	spr.attr = 5 ;
	spr.z = 100.0f ;
	spr.zm_x = 1.0f ;
	spr.zm_y = 1.0f ;
	for( i = 0 ; i < 4 ; i ++ ){
		spr.sprno = 0x559 + i ;
		spr.x = pic_pos[i].x ;
		spr.y = pic_pos[i].y ;
		nlSprPut( &spr ) ;
		if( i < 2 ) nlSpriteChangePalette( 0x559 + i, 32 ) ;
		else nlSpriteChangePalette( 0x559 + i, 48 ) ;
	}
}

/* four textures of the other kinds, the last from its middle */
static void stage_pic_disp4( void )
{
	NLsprarg spr ;

	spr.u0 = 0.0f ;
	spr.u1 = 1.0f ;
	spr.v0 = 0.0f ;
	spr.v1 = 1.0f ;
	spr.ang = 0 ;
	spr.trnsl = 1.0f ;
	spr.listType = -1 ;
	spr.attr = 5 ;
	spr.z = 100.0f ;
	spr.zm_x = 1.0f ;
	spr.zm_y = 1.0f ;
	spr.sprno = 0x553 ;
	spr.x = 0.0f ;
	spr.y = 0.0f ;
	nlSprPut( &spr ) ;
	spr.sprno = 0x558 ;
	spr.x = 256.0f ;
	spr.y = 0.0f ;
	spr.attr = 0x1005 ;
	nlSprPut( &spr ) ;
	spr.sprno = 0x55c ;
	spr.x = 0.0f ;
	spr.y = 256.0f ;
	spr.attr = 5 ;
	nlSprPut( &spr ) ;
	nlSpriteChangePalette( 0x55c, 48 ) ;
	spr.u0 = 0.5f ;
	spr.u1 = 1.0f ;
	spr.v0 = 0.5f ;
	spr.v1 = 1.0f ;
	spr.sprno = 0x554 ;
	spr.x = 256.0f ;
	spr.y = 256.0f ;
	nlSprPut( &spr ) ;
}

