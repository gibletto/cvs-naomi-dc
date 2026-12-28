/* The frame's drawing: the works of a list by their kind (a model, a sprite, a strip, a line model), a
   stage's background and models, the fighters and their shadows, the debug marks and the scenes. */
#include "system.h"
#include "disp.h"
#include "nl.h"
#include "work.h"
#include "scr.h"
#include "hit_work.h"
#include "fog.h"
#include "fade.h"
#include "scene.h"
#include "key.h"
#include "light.h"
#include "libc.h"
#include "sprite.h"

extern void scr_matrix_set_pl( PLAYER_WORK *w ) ;	/* scr.c's takes a CAM_PARAM */
extern int dbg_flag_ck( int col, int row ) ;	/* sys_debug.c's takes and returns Sint8 */
extern int pl_sprite_disp( PLAYER_WORK *w ) ;	/* a fighter's pictures drawn: how many */
extern void nlLineBlendFunc( Sint32 src, Sint32 dst ) ;
extern void nlLineSetThickness( Float thick ) ;
extern void nlMultiLineUseViewMatrix( void *obj ) ;
extern void nlMultiLineUseViewMatrixTrnsl( void *obj ) ;
extern void nlDispStripSetPalette( Sint32 no ) ;
extern void nlDispStripTex( Sint32 num, NLVERTEX03 *vt, Sint32 txtnum ) ;
extern void nlDispStripTexOfs( Sint32 num, NLVERTEX03 *vt, Sint32 txtnum ) ;
extern void nlDispStripTexOfsTrnsl( Sint32 num, NLVERTEX03 *vt, Sint32 txtnum ) ;
extern Uint16 back_alpha ;	/* the backdrop's fade, 0 to 255 */
extern Uint16 back_kind ;	/* the backdrop's way of being drawn */
NLVERTEX03 shadow_vtx[4] ;	/* a cell of a fighter's shadow */
Sint8 scene_tile_tbl[256][4] ;	/* each cell of the tiled backdrop: its model */
Float scene_tile_z ;
extern void scr_2d_matrix_set( void ) ;
extern void scr_fix_matrix_set( void ) ;
extern void scr_matrix_set2( void ) ;
extern void scr_matrix_set3( void ) ;
extern void scr_matrix_set4( void ) ;
extern void scr_matrix_set5( void ) ;
extern void scr_matrix_set_noshift( void ) ;
extern void scr_far_matrix_set( void ) ;
extern void scene_matrix_set( void ) ;
extern void scene_matrix_set2( void ) ;
extern void staff_name_disp( PLAYER_WORK *w ) ;
extern void nlMultiViewMatrix( void ) ;
extern void nlScale( Float x, Float y, Float z ) ;
extern void nlObjPutCheapEnvMap( void *obj ) ;
extern void nlDispStrip( Sint32 num, NLVERTEX00 *vt ) ;
extern void nlSingleLine( VEC3 *p1, VEC3 *p0, Uint32 col ) ;
extern void nlSingleLineUseViewMatrix( VEC3 *p1, VEC3 *p0, Uint32 col ) ;
extern void nlScaleVector( VEC3 *dst, VEC3 *src, Float k ) ;
extern void nlSetUserTileClip( Sint32 x0, Sint32 y0, Sint32 x1, Sint32 y1, Sint32 mask ) ;
extern void nlSetGP_TileClip( Sint32 mode ) ;
extern void nlFlushTileClip( Sint32 mode, Sint32 list ) ;
extern void nlSetGP_FogControl( Sint32 mode ) ;
extern void WinCntDisp( void ) ;
#ifdef TARGET_DC
extern void net_msg_disp( void ) ;
void net_win_disp( void ) ;
#endif
extern void scr_2d_matrix_set2( void ) ;
extern const Float *tile_zoom_tbl[15] ;	/* each stage's draw ratios of its layers */

#define VIEW_MASK	0x700	/* trans_type's camera */

/* never read: a debug grid's numbers and lines */
Sint32 grid_flag[5] = { 0, 1, 0, 0, 0 } ;
Float grid_step_tbl[6] = { 1.0f, 17.0f, 20.0f, 23.0f, 26.0f, 320.0f } ;
VEC3 grid_vtx[11] = {
	{ 0.0f, 320.0f, 0.0f }, { -320.0f, 0.0f, -320.0f }, { 320.0f, 0.0f, -320.0f },
	{ -320.0f, 0.0f, 320.0f }, { 320.0f, 0.0f, 320.0f }, { -320.0f, 0.0f, -320.0f },
	{ -320.0f, 0.0f, 320.0f }, { 320.0f, 0.0f, -320.0f }, { 320.0f, 0.0f, 320.0f },
	{ -320.0f, 0.0f, 0.0f }, { 320.0f, 0.0f, 0.0f }
} ;

Sint32 grid_step_no = 0 ;	/* the debug guides' spacing */
Sint32 grid_kind_no = 0 ;	/* and their kind */

/* the strips of the fade over the scene */
NLVERTEX00 fade_vtx_a[4] = {
	{ 0.0f, 0.0f, 0.01f, 0x00ffffff },
	{ 0.0f, 480.0f, 0.01f, 0x00ffffff },
	{ 640.0f, 0.0f, 0.01f, 0x00ffffff },
	{ 640.0f, 480.0f, 0.01f, 0x00ffffff }
} ;
NLVERTEX00 fade_vtx_b[4] = {
	{ 0.0f, 0.0f, 0.01f, 0x00000000 },
	{ 0.0f, 480.0f, 0.01f, 0x00000000 },
	{ 640.0f, 0.0f, 0.01f, 0x00000000 },
	{ 640.0f, 480.0f, 0.01f, 0x00000000 }
} ;
NLVERTEX00 scene_vtx[4] = {
	{ 0.0f, 0.0f, 0.5f, 0xffffffff },
	{ 0.0f, 480.0f, 0.5f, 0xffffffff },
	{ 640.0f, 0.0f, 0.5f, 0xffffffff },
	{ 640.0f, 480.0f, 0.5f, 0xffffffff }
} ;

Float obj_scale_max( VEC3 *scale ) ;
void stage_back_disp( void ) ;
static void bg_layer_disp( void ) ;
static void stage_obj_disp( void ) ;
static void shadow_place( PLAYER_WORK *w, NLVERTEX03 *vtx, PL_LIGHT *light ) ;
Sint32 disp_prio_no( PLAYER_WORK *w ) ;
void dbg_guide_disp( void ) ;
static void line_disp( PLAYER_WORK *w ) ;
static void strip_disp( PLAYER_WORK *w ) ;
static void ef_disp( PLAYER_WORK *w ) ;
static void ef_disp2( PLAYER_WORK *w ) ;
static void tile_disp( PLAYER_WORK *w ) ;
void flash_disp( PLAYER_WORK *w ) ;
static void dbg_pos_disp( void ) ;
static void cross_disp( VEC3 *v, Uint32 col ) ;
void cross_scale_disp( VEC3 *v, Uint32 col ) ;
void cross_eye_disp( VEC3 *v, Uint32 col ) ;
static void grid_disp( void ) ;
void grid_disp2( void ) ;
static void scene_tile_disp( void ) ;
static void scene_tile_disp2( void ) ;
static Sint32 pl_prio_a( PLAYER_WORK *w ) ;
static Sint32 pl_prio_b( PLAYER_WORK *w ) ;

/* a work's place and size as the camera sees them: list 6's are 2D, put before the stage's camera */
#define KIND_PLACE() \
	if( w->chain_no == 6 ){ \
		eye = &scr_work.eye[1] ; \
		x = -( eye->x * 1.975f ) + eye->x ; \
		y = ( -eye->y + 95.0f ) * 1.975f + eye->y + 224.0f ; \
		pos.x = x + w->pos.x * 1.975f ; \
		pos.y = y + w->pos.y * 1.975f ; \
		pos.z = w->pos.z + -793.0f ; \
		scl.x = w->scale.x * 0.1975f ; \
		scl.y = w->scale.y * 0.1975f ; \
		scl.z = 0.0f ; \
	} else { \
		pos.x = w->pos.x ; \
		pos.y = w->pos.y ; \
		pos.z = w->pos.z ; \
		scl.x = w->scale.x ; \
		scl.y = w->scale.y ; \
		scl.z = w->scale.z ; \
	}

/* its own turns */
#define KIND_ROT() \
	if( w->draw_type & OBJ_ROT_Z ) nlRotateAZ( w->rot[2] ) ; \
	if( w->draw_type & OBJ_ROT_Y ) nlRotateAY( w->rot[1] ) ; \
	if( w->draw_type & OBJ_ROT_X ) nlRotateAX( w->rot[0] )

/* its place, its turn to the camera or its own, and its size */
#define KIND_MATRIX() \
	if( w->draw_type & OBJ_POS ) nlTranslateV( &pos ) ; \
	if( w->draw_type & OBJ_FACE ){ \
		d.x = scr_work.eye[1].x - w->pos.x ; \
		d.y = scr_work.eye[1].y - w->pos.y ; \
		d.z = scr_work.eye[1].z - w->pos.z ; \
		nlRotateAY( nlArcTan( d.x / d.z ) ) ; \
		if( w->draw_type & OBJ_ROT_Z ) nlRotateAZ( w->rot[2] ) ; \
	} else { \
		KIND_ROT() ; \
	} \
	KIND_SCALE( &scl )

#define KIND_SCALE( scale ) \
	if( w->draw_type & OBJ_SCALE ){ \
		nlScaleV( scale ) ; \
		nlSetScaleFactor( obj_scale_max( scale ) ) ; \
	}

/* its fade colour, lit by the ambient light if it says so */
#define KIND_FADE() \
	if( w->draw_type & OBJ_FADE_COL ){ \
		r = w->col.r ; \
		g = w->col.g ; \
		b = w->col.b ; \
	} else { \
		r = 1.0f ; \
		g = 1.0f ; \
		b = 1.0f ; \
	} \
	if( w->draw_type & OBJ_AMB ){ \
		r *= bright_work.rate[1] ; \
		g *= bright_work.rate[2] ; \
		b *= bright_work.rate[3] ; \
	} \
	nlObjPutSetFadeColor( r, g, b )

#define KIND_PUT() \
	if( w->draw_type & OBJ_TRNSL ) nlObjPutUseViewMatrixTrnsl( w->obj, w->col.a ) ; \
	else nlObjPutUseViewMatrix( w->obj )

/****************************************************************/
/*			The largest of a scale's three parts				*/
/****************************************************************/
Float obj_scale_max( VEC3 *scale )
{
	Float max ;

	max = scale->x ;
	if( scale->y > max ) max = scale->y ;
	if( scale->z > max ) max = scale->z ;
	return max ;
}

/*==============================================================*/
/*			Kind 2: a model, with the stage						*/
/*==============================================================*/
static void disp_kind2( PLAYER_WORK *w )
{
	VEC3 pos ;
	VEC3 scl ;
	VEC3 d ;
	VEC3 *eye ;
	Float x, y ;
	Float r, g, b ;
	Float k ;

	if( w->chain_no == 6 ){
		eye = &scr_work.eye[1] ;
		x = -( eye->x * 1.975f ) + eye->x ;
		y = ( -eye->y + 95.0f ) * 1.975f + eye->y + 224.0f ;
		k = 812.3573f / eye->z ;
		if( stage_type == 12 ) x *= ( Float )w->rate_x ;
		pos.x = ( x + w->pos.x * 1.975f ) * k ;
		pos.y = ( y + w->pos.y * 1.975f ) * k ;
		pos.z = w->pos.z + -793.0f ;
		scl.x = w->scale.x * k * 0.1975f ;
		scl.y = w->scale.y * k * 0.1975f ;
		scl.z = 0.0f ;
		pos.y += k * 177.0f + -177.0f ;
	} else {
		pos.x = w->pos.x ;
		pos.y = w->pos.y ;
		pos.z = w->pos.z ;
		scl.x = w->scale.x ;
		scl.y = w->scale.y ;
		scl.z = w->scale.z ;
	}
	nlPushMatrix( 0 ) ;
	nlUnitMatrix() ;
	scr_matrix_set() ;
	nlObjPutSetFadeColor( bright_work.rate[1], bright_work.rate[2], bright_work.rate[3] ) ;
	KIND_MATRIX() ;
	KIND_FADE() ;
	KIND_PUT() ;
	nlPopMatrix( 1 ) ;
}

/*==============================================================*/
/*			Kind 6: the same in the far camera					*/
/*==============================================================*/
static void disp_kind6( PLAYER_WORK *w )
{
	VEC3 pos ;
	VEC3 scl ;
	VEC3 d ;
	VEC3 *eye ;
	Float x, y ;
	Float r, g, b ;

	KIND_PLACE() ;
	nlPushMatrix( 0 ) ;
	nlUnitMatrix() ;
	scr_matrix_set() ;
	scr_far_matrix_set() ;
	nlObjPutSetFadeColor( bright_work.rate[1], bright_work.rate[2], bright_work.rate[3] ) ;
	KIND_MATRIX() ;
	KIND_FADE() ;
	KIND_PUT() ;
	nlPopMatrix( 1 ) ;
}

/*==============================================================*/
/*			Kind 7: the same, a shine over it					*/
/*==============================================================*/
static void disp_kind7( PLAYER_WORK *w )
{
	VEC3 pos ;
	VEC3 scl ;
	VEC3 d ;
	VEC3 *eye ;
	Float x, y ;
	Float r, g, b ;

	KIND_PLACE() ;
	nlPushMatrix( 0 ) ;
	nlUnitMatrix() ;
	scr_matrix_set() ;
	nlObjPutSetFadeColor( bright_work.rate[1], bright_work.rate[2], bright_work.rate[3] ) ;
	KIND_MATRIX() ;
	KIND_FADE() ;
	nlMultiViewMatrix() ;
	if( w->draw_type & OBJ_TRNSL ){
		nlObjPutCheapEnvMap( w->obj ) ;
		nlObjPutTrnsl( w->obj, w->col.a ) ;
	} else {
		nlObjPutCheapEnvMap( w->obj ) ;
		nlObjPut( w->obj ) ;
	}
	nlPopMatrix( 1 ) ;
}

/*==============================================================*/
/*			Kind 8: the same in the fifth camera				*/
/*==============================================================*/
static void disp_kind8( PLAYER_WORK *w )
{
	VEC3 pos ;
	VEC3 scl ;
	VEC3 d ;
	VEC3 *eye ;
	Float x, y ;
	Float r, g, b ;

	KIND_PLACE() ;
	nlPushMatrix( 0 ) ;
	nlUnitMatrix() ;
	scr_matrix_set5() ;
	nlObjPutSetFadeColor( bright_work.rate[1], bright_work.rate[2], bright_work.rate[3] ) ;
	KIND_MATRIX() ;
	KIND_FADE() ;
	KIND_PUT() ;
	nlPopMatrix( 1 ) ;
}

/*==============================================================*/
/*			Kind 9: a model in the camera trans_type names		*/
/*==============================================================*/
static void disp_kind9( PLAYER_WORK *w )
{
	VEC3 pos ;
	VEC3 scl ;
	VEC3 d ;
	VEC3 *eye ;
	Float x, y ;
	Float r, g, b ;

	KIND_PLACE() ;
	nlPushMatrix( 0 ) ;
	nlUnitMatrix() ;
	if( w->draw_type & OBJ_OWN_MTX ) nlMultiMatrix( &work_mtx[w->pl_no] ) ;
	switch( w->trans_type & VIEW_MASK ){
	case 0 :
	case 0x600 :
	case 0x700 :
		scr_matrix_set() ;
		break ;
	case 0x100 :
		scr_matrix_set2() ;
		break ;
	case 0x200 :
		scr_matrix_set3() ;
		break ;
	case 0x300 :
		scr_matrix_set4() ;
		break ;
	case 0x400 :
		scene_matrix_set() ;
		break ;
	case 0x500 :
		scene_matrix_set2() ;
		break ;
	}
	nlObjPutSetFadeColor( bright_work.rate[1], bright_work.rate[2], bright_work.rate[3] ) ;
	if( w->draw_type & OBJ_POS ) nlTranslateV( &pos ) ;
	if( w->draw_type & OBJ_FACE ){
		switch( w->trans_type & VIEW_MASK ){
		case 0 :
		case 0x400 :
		case 0x500 :
		case 0x600 :
		case 0x700 :
			d.x = scr_work.eye[1].x - w->pos.x ;
			d.y = scr_work.eye[1].y - w->pos.y ;
			d.z = scr_work.eye[1].z - w->pos.z ;
			break ;
		case 0x100 :
			d.x = scr_work.eye[1].x - w->pos.x ;
			d.y = scr_work.eye[1].y - w->pos.y ;
			d.z = scr_work.eye[1].z - w->pos.z ;
			break ;
		case 0x200 :
			d.x = scr_work.eye[1].x - w->pos.x ;
			d.y = scr_work.eye[1].y - w->pos.y ;
			d.z = scr_work.eye[1].z - w->pos.z ;
			break ;
		case 0x300 :
			d.x = scr_work.eye[3].x - w->pos.x ;
			d.y = scr_work.eye[3].y - w->pos.y ;
			d.z = scr_work.eye[3].z - w->pos.z ;
			break ;
		}
		nlRotateAY( nlArcTan( d.x / d.z ) ) ;
		if( w->draw_type & OBJ_ROT_Z ) nlRotateAZ( w->rot[2] ) ;
	} else {
		KIND_ROT() ;
	}
	KIND_SCALE( &scl )
	KIND_FADE() ;
	KIND_PUT() ;
	nlPopMatrix( 1 ) ;
}

/*==============================================================*/
/*			Kind 10: the same, turned to it on each axis		*/
/*==============================================================*/
static void disp_kind10( PLAYER_WORK *w )
{
	int n ;
	Float r, g, b ;

	switch( w->trans_type & VIEW_MASK ){
	case 0 :
	case 0x700 :
		scr_matrix_set() ;
		break ;
	case 0x100 :
		scr_matrix_set2() ;
		break ;
	case 0x200 :
		scr_matrix_set3() ;
		break ;
	case 0x300 :
		scr_matrix_set4() ;
		break ;
	case 0x400 :
		scene_matrix_set() ;
		break ;
	case 0x500 :
		scene_matrix_set2() ;
		break ;
	case 0x600 :
		scr_2d_view_set() ;
		break ;
	}
	nlPushMatrix( 0 ) ;
	nlUnitMatrix() ;
	if( w->draw_type & OBJ_OWN_MTX ) nlMultiMatrix( &work_mtx[w->pl_no] ) ;
	if( w->draw_type & OBJ_POS ) nlTranslateV( &w->pos ) ;
	n = 1 ;
	if( w->trans_type & 0x300 ) n = 3 ;
	if( w->draw_type & OBJ_FACE ){
		VEC3 d ;

		d.x = scr_work.eye[n].x - w->pos.x ;
		d.z = scr_work.eye[n].z - w->pos.z ;
		nlRotateAY( nlArcTan( d.x / d.z ) ) ;
	}
	if( w->draw_type & OBJ_FACE_X ){
		VEC3 d ;

		d.y = scr_work.eye[n].y - w->pos.y ;
		d.z = scr_work.eye[n].z - w->pos.z ;
		nlRotateAX( nlArcTan( -d.y / d.z ) ) ;
	}
	KIND_ROT() ;
	KIND_SCALE( &w->scale )
	KIND_FADE() ;
	KIND_PUT() ;
	nlPopMatrix( 1 ) ;
}

/*==============================================================*/
/*			Kind 11: a line of the staff roll					*/
/*==============================================================*/
static void disp_kind11( PLAYER_WORK *w )
{
	switch( w->trans_type & VIEW_MASK ){
	case 0 :
	case 0x600 :
	case 0x700 :
		scr_matrix_set() ;
		break ;
	case 0x100 :
		scr_matrix_set2() ;
		break ;
	case 0x200 :
		scr_matrix_set3() ;
		break ;
	case 0x300 :
		scr_matrix_set4() ;
		break ;
	case 0x400 :
		scene_matrix_set() ;
		break ;
	case 0x500 :
		scene_matrix_set2() ;
		break ;
	}
	staff_name_disp( w ) ;
}

/****************************************************************/
/*			The stage: its models, then its sprites				*/
/****************************************************************/
void stage_back_disp( void )
{
	if( Sys->akebono_timer != 0 ) return ;
	if( bg_work.disp == 0 ) return ;
	if( bg_work.head ) stage_obj_disp() ;
	if( bg_work.layer ) bg_layer_disp() ;
}

/*==============================================================*/
/*			The background's layers of sprites					*/
/*==============================================================*/
static void bg_layer_disp( void )
{
	NLsprarg arg ;
	BG_LAYER *layer ;
	const BG_SPR *spr, *top ;
	Float x, y, z, k ;

	scr_matrix_set() ;
	arg.ang = 0 ;
	arg.trnsl = 1.0f ;
	arg.listType = -1 ;
	arg.attr = 0x2805 ;
	nlObjPutSetFadeColor( 1.0f, 1.0f, 1.0f ) ;
	layer = bg_work.layer ;
	for( ; ; ){
next :		/* a goto, not continue: the compiler sets the loop out otherwise */
		top = layer->spr ;
		if( ( spr = top ) == NULL ) break ;
		if( !layer->disp ){
			layer ++ ;
			goto next ;
		}
		z = layer->z + scr_work.eye[1].z * 0.1f ;
		if( stage_type == 0 || stage_type == 14 ){
			arg.trnsl = layer->trnsl ;
			nlSetTrnslMode( layer->src_mode, layer->dst_mode ) ;
		}
		for( ; ; ){
			if( spr->sprno == 0 || spr->sprno == -1 ) break ;
			k = scr_work.eye[1].z / 812.3573f ;
			x = ( spr->x + layer->x + -320.0f ) / k + 320.0f ;
			y = ( spr->y + layer->y + -429.0f ) / k + 429.0f ;
			if( stage_type == 1 || stage_type == 14 ){
				if( st_demo_step != ST_DEMO_END ) k *= 0.99f ;
			}
			/* always so: none is passed over for being off the screen's sides */
			if( !( x + 256.0f < 0.0f && x + 256.0f > 896.0f ) ){
				arg.sprno = spr->sprno ;
#ifdef TARGET_DC
				arg.x = x + CS_Option_Work.adjust_x ;
				arg.y = y + CS_Option_Work.adjust_y ;
#else
				arg.x = x ;
				arg.y = y ;
#endif
				arg.z = z ;
				arg.u0 = spr->u0 ;
				arg.v0 = spr->v0 ;
				arg.u1 = spr->u1 ;
				arg.v1 = spr->v1 ;
				arg.zm_x = spr->zm_x * ( arg.u1 - arg.u0 ) ;
				arg.zm_y = spr->zm_y * ( arg.v1 - arg.v0 ) ;
				arg.zm_x /= k ;
				arg.zm_y /= k ;
				arg.trnsl = layer->trnsl ;
				nlSprPut( &arg ) ;
				z += 0.0005f ;
				spr ++ ;
			}
		}
		layer ++ ;
	}
	nlSetTrnslMode( 4, 5 ) ;
}

/*==============================================================*/
/*			The stage's models, as list 6's are placed			*/
/*==============================================================*/
static void stage_obj_disp( void )
{
	VEC3 *eye ;
	Float x, y, k ;
	int type ;
	int i ;

	/* one statement, and the stage's own work read through its buffer below: the compiler loads them in this order */
	eye = &scr_work.eye[1], x = -( eye->x * 1.975f ) + eye->x ;
	y = ( -eye->y + 95.0f ) * 1.975f + eye->y + 224.0f ;
	type = stage_type ;
	if( type == 2 ) x = ( -( scr_work.eye[1].x * 1.975f ) + scr_work.eye[1].x ) * 0.79f ;
	if( 0 ) y = eye->y ;	/* makes no code: it turns the order the compiler works in */
	else k = 812.3573f / scr_work.eye[1].z ;
	x *= k ;
	y = y * k + k * 177.0f + -177.0f ;
	if( type != 5 ) scr_matrix_set() ;
	else scr_matrix_set_noshift() ;
	nlPushMatrix( 0 ) ;
	nlUnitMatrix() ;
	nlObjPutSetFadeColor( bright_work.rate[1], bright_work.rate[2], bright_work.rate[3] ) ;
	switch( stage_type ){
	case 4 :	/* one of two, by its show */
		if( ( ( ST04_WORK * )stage_work.ex.buf )->mode & 16 ) i = 1 ;
		else i = 0 ;
		nlUnitMatrix() ;
		nlTranslate( x, y, -793.0f ) ;
		nlScale( k * 0.1975f, k * 0.1975f, 0.0f ) ;
		nlObjPutUseViewMatrix( stage_head->obj[i] ) ;
		break ;
	case 5 : {	/* scrolled by, and faded in after the intro */
		ST05_WORK *sw = ( ST05_WORK * )stage_work.ex.buf ;

		stage_work.scroll = sw->scroll ;
		nlTranslate( stage_work.scroll, 0.0f, -793.0f ) ;
		nlScale( k * 0.1975f, k * 0.1975f, 0.0f ) ;
		for( i = 0 ; i < stage_head->cnt ; i ++ ){
			if( st_demo_step == ST_DEMO_END ) nlObjPutUseViewMatrix( stage_head->obj[i] ) ;
			else if( st_demo_step == 2 ) nlObjPutUseViewMatrixTrnsl( stage_head->obj[i], sw->trnsl ) ;
		}
		break ;
	}
	default :
		nlTranslate( x, y, -793.0f ) ;
		nlScale( k * 0.1975f, k * 0.1975f, 0.0f ) ;
		nlSetScaleFactor( 0.1975f ) ;
		for( i = 0 ; i < stage_head->cnt ; i ++ ) nlObjPutUseViewMatrix( stage_head->obj[i] ) ;
		break ;
	}
	nlPopMatrix( 1 ) ;
}

/****************************************************************/
/*			A fighter's shadow by a light: the pictures drawn for	*/
/*			him, turned over, fainter further from the floor	*/
/****************************************************************/
void pl_light_disp( PLAYER_WORK *w, PL_LIGHT *light )
{
	NLsprarg *spr ;
	Uint32 alpha, len ;

	if( Sys->akebono_timer == -1 ) return ;
	nlSetCommonTextureOffset( 0 ) ;
	nlSetCommonTextureOffset( 0 ) ;
	if( w->pl_id == 0 ){
		spr = SPR_KEEP0 ;
		nlLocate( 10, 2 ) ;
	} else {
		spr = SPR_KEEP1 ;
		nlLocate( 40, 2 ) ;
	}
	for( ; ; ){
		if( spr->sprno == -1 ) break ;
		if( spr->ang == 0 ){
			if( ( spr->attr & 15 ) == NLSPR_DISP_LT || ( spr->attr & 15 ) == NLSPR_DISP_LB ) shadow_vtx[0].x = spr->x ;
			else shadow_vtx[0].x = spr->x - spr->zm_x * 32.0f ;
			if( ( spr->attr & 15 ) == NLSPR_DISP_LB || ( spr->attr & 15 ) == NLSPR_DISP_RB ) shadow_vtx[0].y = spr->y - spr->zm_y * 32.0f ;
			else shadow_vtx[0].y = spr->y ;
			shadow_vtx[1].x = shadow_vtx[0].x ;
			shadow_vtx[1].y = shadow_vtx[0].y + spr->zm_y * 32.0f ;
			shadow_vtx[2].x = shadow_vtx[0].x + spr->zm_x * 32.0f ;
			shadow_vtx[2].y = shadow_vtx[0].y ;
			shadow_vtx[3].x = shadow_vtx[0].x + spr->zm_x * 32.0f ;
			shadow_vtx[3].y = shadow_vtx[0].y + spr->zm_y * 32.0f ;
		} else {
		switch( spr->attr & 15 ){
		case NLSPR_DISP_LT :
			shadow_vtx[0].x = spr->x ;
			shadow_vtx[0].y = spr->y ;
			shadow_vtx[1].x = spr->x + nlCos( spr->ang ) * 0.0f + spr->zm_y * nlSin( spr->ang ) * 32.0f ;
			shadow_vtx[1].y = spr->y - nlSin( spr->ang ) * 0.0f + spr->zm_y * nlCos( spr->ang ) * 32.0f ;
			shadow_vtx[2].x = spr->x + spr->zm_x * nlCos( spr->ang ) * 32.0f + nlSin( spr->ang ) * 0.0f ;
			shadow_vtx[2].y = spr->y - spr->zm_x * nlSin( spr->ang ) * 32.0f + nlCos( spr->ang ) * 0.0f ;
			shadow_vtx[3].x = spr->x + spr->zm_x * nlCos( spr->ang ) * 32.0f + spr->zm_y * nlSin( spr->ang ) * 32.0f ;
			shadow_vtx[3].y = spr->y - spr->zm_x * nlSin( spr->ang ) * 32.0f + spr->zm_y * nlCos( spr->ang ) * 32.0f ;
			break ;
		case NLSPR_DISP_LB :
			shadow_vtx[0].x = spr->x + nlCos( spr->ang ) * 0.0f - spr->zm_y * nlSin( spr->ang ) * 32.0f ;
			shadow_vtx[0].y = spr->y - nlSin( spr->ang ) * 0.0f - spr->zm_y * nlCos( spr->ang ) * 32.0f ;
			shadow_vtx[1].x = spr->x ;
			shadow_vtx[1].y = spr->y ;
			shadow_vtx[2].x = spr->x + spr->zm_x * nlCos( spr->ang ) * 32.0f - spr->zm_y * nlSin( spr->ang ) * 32.0f ;
			shadow_vtx[2].y = spr->y - spr->zm_x * nlSin( spr->ang ) * 32.0f - spr->zm_y * nlCos( spr->ang ) * 32.0f ;
			shadow_vtx[3].x = spr->x + spr->zm_x * nlCos( spr->ang ) * 32.0f + nlSin( spr->ang ) * 0.0f ;
			shadow_vtx[3].y = spr->y - spr->zm_x * nlSin( spr->ang ) * 32.0f + nlCos( spr->ang ) * 0.0f ;
			break ;
		case NLSPR_DISP_RT :
			shadow_vtx[0].x = spr->x - spr->zm_x * nlCos( spr->ang ) * 32.0f + nlSin( spr->ang ) * 0.0f ;
			shadow_vtx[0].y = spr->y + spr->zm_x * nlSin( spr->ang ) * 32.0f + nlCos( spr->ang ) * 0.0f ;
			shadow_vtx[1].x = spr->x - spr->zm_x * nlCos( spr->ang ) * 32.0f + spr->zm_y * nlSin( spr->ang ) * 32.0f ;
			shadow_vtx[1].y = spr->y + spr->zm_x * nlSin( spr->ang ) * 32.0f + spr->zm_y * nlCos( spr->ang ) * 32.0f ;
			shadow_vtx[2].x = spr->x ;
			shadow_vtx[2].y = spr->y ;
			shadow_vtx[3].x = spr->x + nlCos( spr->ang ) * 0.0f + spr->zm_y * nlSin( spr->ang ) * 32.0f ;
			shadow_vtx[3].y = spr->y - nlSin( spr->ang ) * 0.0f + spr->zm_y * nlCos( spr->ang ) * 32.0f ;
			break ;
		case NLSPR_DISP_RB :
			shadow_vtx[0].x = spr->x - spr->zm_x * nlCos( spr->ang ) * 32.0f - spr->zm_y * nlSin( spr->ang ) * 32.0f ;
			shadow_vtx[0].y = spr->y + spr->zm_x * nlSin( spr->ang ) * 32.0f - spr->zm_y * nlCos( spr->ang ) * 32.0f ;
			shadow_vtx[1].x = spr->x - spr->zm_x * nlCos( spr->ang ) * 32.0f + nlSin( spr->ang ) * 0.0f ;
			shadow_vtx[1].y = spr->y + spr->zm_x * nlSin( spr->ang ) * 32.0f + nlCos( spr->ang ) * 0.0f ;
			shadow_vtx[2].x = spr->x + nlCos( spr->ang ) * 0.0f - spr->zm_y * nlSin( spr->ang ) * 32.0f ;
			shadow_vtx[2].y = spr->y - nlSin( spr->ang ) * 0.0f - spr->zm_y * nlCos( spr->ang ) * 32.0f ;
			shadow_vtx[3].x = spr->x ;
			shadow_vtx[3].y = spr->y ;
			break ;
		}
		}
		shadow_vtx[0].z = spr->z - w->obj_prio + 26.0f ;
		shadow_vtx[1].z = spr->z - w->obj_prio + 26.0f ;
		shadow_vtx[2].z = spr->z - w->obj_prio + 26.0f ;
		shadow_vtx[3].z = spr->z - w->obj_prio + 26.0f ;
		alpha = ( Uint8 )( light->col >> 24 ) ;
		len = nlRoundOff( fabs( shadow_vtx[0].y + -429.0f ) ) ;
		if( alpha > len ) alpha -= len ;
		else alpha = 0 ;
		len = alpha * w->tile.trnsl ;
		shadow_vtx[0].col = ( len << 24 ) | ( light->col & 0xffffff ) ;
		alpha = ( Uint8 )( light->col >> 24 ) ;
		len = nlRoundOff( fabs( shadow_vtx[1].y + -429.0f ) ) ;
		if( alpha > len ) alpha -= len ;
		else alpha = 0 ;
		len = alpha * w->tile.trnsl ;
		shadow_vtx[1].col = ( len << 24 ) | ( light->col & 0xffffff ) ;
		alpha = ( Uint8 )( light->col >> 24 ) ;
		len = nlRoundOff( fabs( shadow_vtx[2].y + -429.0f ) ) ;
		if( alpha > len ) alpha -= len ;
		else alpha = 0 ;
		len = alpha * w->tile.trnsl ;
		shadow_vtx[2].col = ( len << 24 ) | ( light->col & 0xffffff ) ;
		alpha = ( Uint8 )( light->col >> 24 ) ;
		len = nlRoundOff( fabs( shadow_vtx[3].y + -429.0f ) ) ;
		if( alpha > len ) alpha -= len ;
		else alpha = 0 ;
		len = alpha * w->tile.trnsl ;
		shadow_vtx[3].col = ( len << 24 ) | ( light->col & 0xffffff ) ;
		shadow_vtx[0].ofs = 0xff000000 ;
		shadow_vtx[1].ofs = 0xff000000 ;
		shadow_vtx[2].ofs = 0xff000000 ;
		shadow_vtx[3].ofs = 0xff000000 ;
		switch( spr->attr & 0x30 ){
		case NLSPR_FLIP_H :
			shadow_vtx[0].u = -spr->u0 + 1.0f ;
			shadow_vtx[0].v = -spr->v0 + 1.0f ;
			shadow_vtx[1].u = -spr->u0 + 1.0f ;
			shadow_vtx[1].v = -spr->v1 + 1.0f ;
			shadow_vtx[2].u = -spr->u1 + 1.0f ;
			shadow_vtx[2].v = -spr->v0 + 1.0f ;
			shadow_vtx[3].u = -spr->u1 + 1.0f ;
			shadow_vtx[3].v = -spr->v1 + 1.0f ;
			break ;
		case NLSPR_FLIP_V :
			shadow_vtx[0].u = spr->u0 ;
			shadow_vtx[0].v = spr->v0 ;
			shadow_vtx[1].u = spr->u0 ;
			shadow_vtx[1].v = spr->v1 ;
			shadow_vtx[2].u = spr->u1 ;
			shadow_vtx[2].v = spr->v0 ;
			shadow_vtx[3].u = spr->u1 ;
			shadow_vtx[3].v = spr->v1 ;
			break ;
		case NLSPR_FLIP_H | NLSPR_FLIP_V :
			shadow_vtx[0].u = -spr->u0 + 1.0f ;
			shadow_vtx[0].v = spr->v0 ;
			shadow_vtx[1].u = -spr->u0 + 1.0f ;
			shadow_vtx[1].v = spr->v1 ;
			shadow_vtx[2].u = -spr->u1 + 1.0f ;
			shadow_vtx[2].v = spr->v0 ;
			shadow_vtx[2].u = -spr->u1 + 1.0f ;	/* 3 is left as it was */
			shadow_vtx[3].v = spr->v1 ;
			break ;
		default :
			shadow_vtx[0].u = spr->u0 ;
			shadow_vtx[0].v = -spr->v0 + 1.0f ;
			shadow_vtx[1].u = spr->u0 ;
			shadow_vtx[1].v = -spr->v1 + 1.0f ;
			shadow_vtx[2].u = spr->u1 ;
			shadow_vtx[2].v = -spr->v0 + 1.0f ;
			shadow_vtx[3].u = spr->u1 ;
			shadow_vtx[3].v = -spr->v1 + 1.0f ;
			break ;
		}
		shadow_place( w, shadow_vtx, light ) ;
#ifdef TARGET_DC
		shadow_vtx[0].y += CS_Option_Work.adjust_y ;
		shadow_vtx[1].y += CS_Option_Work.adjust_y ;
		shadow_vtx[2].y += CS_Option_Work.adjust_y ;
		shadow_vtx[3].y += CS_Option_Work.adjust_y ;
#endif
		nlDispStripSetPalette( w->obj_color ) ;
		nlDispStripTexOfsTrnsl( 4, shadow_vtx, spr->sprno ) ;
		spr ++ ;
	}
}

/*==============================================================*/
/*			A cell of the shadow turned to its light, about the feet	*/
/*==============================================================*/
static void shadow_place( PLAYER_WORK *w, NLVERTEX03 *vtx, PL_LIGHT *light )
{
	VEC3 src ;
	VEC3 dst ;
	MATRIX mtx ;	/* unused */
	Float sx, sy, sz ;
	Float k ;
	int i ;

	nlScreenPoint( ( PIX( w->xyz.x ) + w->pl_yure_x ) * 1.6666666f, PIX( w->xyz.y ) * 2.1428571f, w->pos.z, &sx, &sy, &sz ) ;
	k = scr_work.eye[1].z / 812.3573f ;
	sx = ( sx + -320.0f ) / k + 320.0f ;
	sy = ( sy + -240.0f ) / k + 240.0f ;
#ifdef TARGET_DC
	sx += CS_Option_Work.adjust_x ;
	sy += CS_Option_Work.adjust_y ;
#endif
	nlPushMatrix( 0 ) ;
	nlUnitMatrix() ;
	nlScale( 1.0f, light->len, 1.0f ) ;
	nlRotateAY( light->ang_y ) ;
	nlRotateAX( light->ang_x ) ;
	for( i = 0 ; i < 4 ; i ++ ){
		src.x = vtx[i].x - sx ;
#ifdef TARGET_DC
		src.y = vtx[i].y + -189.0f / k - scr_work.eye[1].y - CS_Option_Work.adjust_y + -145.0f ;
#else
		src.y = vtx[i].y + -189.0f / k - scr_work.eye[1].y + -145.0f ;
#endif
		src.z = 0.0f ;
		nlCalcPoint( &src, &dst ) ;
		vtx[i].x = dst.x + sx ;
#ifdef TARGET_DC
		vtx[i].y = dst.y - -189.0f / k + scr_work.eye[1].y + CS_Option_Work.adjust_y + 145.0f ;
#else
		vtx[i].y = dst.y - -189.0f / k + scr_work.eye[1].y + 145.0f ;
#endif
	}
	nlPopMatrix( 1 ) ;
}

/****************************************************************/
/*			A fighter's sprite									*/
/****************************************************************/
void pl_disp( PLAYER_WORK *w )
{
	char name[32] ;	/* the debug line's text was built here (its code is gone) */
	Float sx, sy, sz ;
	Float k ;

	if( !w->disp_flag ) return ;
	scr_matrix_set() ;
	nlMakeModelViewProjectMatrix( 640.0f, 480.0f ) ;
	nlScreenPoint( ( PIX( w->xyz.x ) + w->pl_yure_x ) * 1.6666666f, PIX( w->xyz.y ) * 2.1428571f, scr_work.eye[0].z + -812.3573f, &sx, &sy, &sz ) ;
	if( !w->square_flag ){
		w->tile.zm_x = w->scale.x * 2.0f ;
		w->tile.zm_y = w->scale.y * 2.0f ;
	} else {
		w->tile.zm_x = w->scale.x * 1.6666666f ;
		w->tile.zm_y = w->scale.y * 2.1428571f ;
	}
	k = scr_work.eye[1].z / 812.3573f ;
	w->tile.zm_x /= k ;
	w->tile.zm_y /= k ;
	sx = ( sx + -320.0f ) / k + 320.0f ;
	sy = ( sy + -433.39996f ) / k + 433.39996f ;
#ifdef TARGET_DC
	w->tile.x = sx + CS_Option_Work.adjust_x ;
	w->tile.y = sy + CS_Option_Work.adjust_y ;
#else
	w->tile.x = sx ;
	w->tile.y = sy ;
#endif
	w->tile.z = w->obj_prio + scr_work.eye[1].z * 0.1f ;
	Sys->sys_transnum += pl_sprite_disp( w ) ;
	if( dbg_flag_ck( 0, 6 ) ){
		nlLocate( w->id * 40 + 1, 2 ) ;
		nlPrintf( "TABLE NO = %3X\n", w->table_no ) ;
		nlPrintf( "CHAR  NO = %3X\n", w->chrno ) ;
	}
}

/****************************************************************/
/*			Draw the works of a list, each by its kind			*/
/****************************************************************/
void list_disp( Uint8 list )
{
	PLAYER_WORK *w ;

	w = Work_chain_top[list] ;
	if( !w ) return ;
	do {
		if( w->disp_flag ){
			switch( w->trans_type & 15 ){
			case 0 :
				ef_disp( w ) ;
				break ;
			case 1 :
				tile_disp( w ) ;
				break ;
			case 2 :
				disp_kind2( w ) ;
				break ;
			case 3 :
				strip_disp( w ) ;
				break ;
			case 4 :
				ef_disp2( w ) ;
				break ;
			case 5 :
				line_disp( w ) ;
				break ;
			case 6 :
				disp_kind6( w ) ;
				break ;
			case 7 :
				disp_kind7( w ) ;
				break ;
			case 8 :
				disp_kind8( w ) ;
				break ;
			case 9 :
				disp_kind9( w ) ;
				break ;
			case 10 :
				disp_kind10( w ) ;
				break ;
			case 11 :
				disp_kind11( w ) ;
				break ;
			}
		}
		w = w->work_next ;
	} while( w ) ;
}

/*==============================================================*/
/*			A line model drawn at the work's place				*/
/*==============================================================*/
static void line_disp( PLAYER_WORK *w )
{
	Float thick ;
	VEC3 scl ;

	thick = w->scale.x ;
	scl.x = 1.0f ;
	scl.y = 1.0f ;
	if( w->scale.z <= 0.0f ) scl.z = 1.0f ;
	else scl.z = w->scale.z ;
	nlLineBlendFunc( w->src_mode, w->dst_mode ) ;
	nlPushMatrix( 0 ) ;
	nlUnitMatrix() ;
	scr_matrix_set_pl( w ) ;
	if( w->draw_type & OBJ_SCALE ){
		nlLineSetThickness( thick ) ;
		nlScaleV( &scl ) ;
		nlSetScaleFactor( obj_scale_max( &scl ) ) ;
	}
	if( w->draw_type & OBJ_ROT_Z ) nlRotateAZ( w->rot[2] ) ;
	if( w->draw_type & OBJ_TRNSL ) nlMultiLineUseViewMatrixTrnsl( w->obj ) ;
	else nlMultiLineUseViewMatrix( w->obj ) ;
	nlPopMatrix( 1 ) ;
	nlLineBlendFunc( 4, 5 ) ;
}

/*==============================================================*/
/*			A strip model: its vertices copied and drawn		*/
/*==============================================================*/
static void strip_disp( PLAYER_WORK *w )
{
	Uint8 buf[24 * sizeof( NLVERTEX03 )] ;	/* a copy of its vertices, of either kind */
	NLVERTEX03 *src ;
	NLVERTEX00 *src0 ;
	NLVERTEX03 *dst ;
	NLVERTEX00 *dst0 ;
	int i, num ;
	Sint32 tex_no ;

	num = w->vtx_num ;
	if( player_work[0].pl_special_req | player_work[1].pl_special_req ) nlSetGP_FogControl( 2 ) ;
	nlSetTrnslMode( w->src_mode, w->dst_mode ) ;
	if( w->obj_color ) nlDispStripSetPalette( w->obj_color ) ;
	if( w->draw_type & OBJ_STRIP_TEX ){
		src = w->obj ;
		tex_no = w->tile.sprno ;
		dst = ( NLVERTEX03 * )buf ;
#ifdef TARGET_DC
		for( i = 0 ; i < num ; i ++ ){
			dst[i] = src[i] ;
			dst[i].x += CS_Option_Work.adjust_x ;
			dst[i].y += CS_Option_Work.adjust_y ;
		}
#else
		for( i = 0 ; i < num ; i ++ ) dst[i] = src[i] ;
#endif
		if( w->draw_type & OBJ_TRNSL ){
			if( w->draw_type & OBJ_UV_SCROLL ) nlDispStripTexOfsTrnsl( num, dst, tex_no ) ;
			else nlDispStripTexTrnsl( num, dst, tex_no ) ;
		} else {
			if( w->draw_type & OBJ_UV_SCROLL ) nlDispStripTexOfs( num, dst, tex_no ) ;
			else nlDispStripTex( num, dst, tex_no ) ;
		}
	} else {
		src0 = w->obj ;
		dst0 = ( NLVERTEX00 * )buf ;
#ifdef TARGET_DC
		for( i = 0 ; i < num ; i ++ ){
			dst0[i] = src0[i] ;
			dst0[i].x += CS_Option_Work.adjust_x ;
			dst0[i].y += CS_Option_Work.adjust_y ;
		}
#else
		for( i = 0 ; i < num ; i ++ ) dst0[i] = src0[i] ;
#endif
		if( w->draw_type & OBJ_TRNSL ) nlDispStripTrnsl( num, dst0 ) ;
		else nlDispStrip( num, dst0 ) ;
	}
	nlSetTrnslMode( 4, 5 ) ;
	if( player_work[0].pl_special_req | player_work[1].pl_special_req ) nlSetGP_FogControl( 0 ) ;
}

/*==============================================================*/
/*			An effect's sprite at the work's place				*/
/*==============================================================*/
static void ef_disp( PLAYER_WORK *w )
{
	Float sx, sy, sz ;
	Float k ;
	Uint16 no ;

	nlScreenPoint( w->pos.x * 1.6666666f, w->pos.y * 2.1428571f, scr_work.eye[0].z + -812.3573f, &sx, &sy, &sz ) ;
	k = scr_work.eye[1].z / 812.3573f ;
	sx = ( sx + -320.0f ) / k + 320.0f ;
	sy = ( sy + -433.39996f ) / k + 433.39996f ;
#ifdef TARGET_DC
	w->tile.x = sx + CS_Option_Work.adjust_x ;
	w->tile.y = sy + CS_Option_Work.adjust_y ;
#else
	w->tile.x = sx ;
	w->tile.y = sy ;
#endif
	no = disp_prio_no( w ) ;
	w->tile.z = scr_work.eye[1].z * 0.1f + prio_z[no] ;
	w->tile.zm_x = w->scale.x * 1.6666666f ;
	w->tile.zm_y = w->scale.y * 2.1428571f ;
	w->tile.zm_x /= k ;
	w->tile.zm_y /= k ;
	nlSetTrnslMode( w->src_mode, w->dst_mode ) ;
	Sys->sys_transnum += ef_sprite_disp( w ) ;
	prio_z[no] += Sys->sys_transnum * 0.0005f ;
	nlSetTrnslMode( 4, 5 ) ;
}

/*==============================================================*/
/*			The same, at twice its size							*/
/*==============================================================*/
static void ef_disp2( PLAYER_WORK *w )
{
	Float sx, sy, sz ;
	Float k ;
	Uint16 no ;

	nlScreenPoint( w->pos.x * 1.6666666f, w->pos.y * 2.1428571f, scr_work.eye[0].z + -812.3573f, &sx, &sy, &sz ) ;
	k = scr_work.eye[1].z / 812.3573f ;
	sx = ( sx + -320.0f ) / k + 320.0f ;
	sy = ( sy + -433.39996f ) / k + 433.39996f ;
#ifdef TARGET_DC
	w->tile.x = sx + CS_Option_Work.adjust_x ;
	w->tile.y = sy + CS_Option_Work.adjust_y ;
#else
	w->tile.x = sx ;
	w->tile.y = sy ;
#endif
	no = disp_prio_no( w ) ;
	w->tile.z = scr_work.eye[1].z * 0.1f + prio_z[no] ;
	w->tile.zm_x = w->scale.x * 2.0f ;
	w->tile.zm_y = w->scale.y * 2.0f ;
	w->tile.zm_x /= k ;
	w->tile.zm_y /= k ;
	nlSetTrnslMode( w->src_mode, w->dst_mode ) ;
	Sys->sys_transnum += ef_sprite_disp( w ) ;
	prio_z[no] += Sys->sys_transnum * 0.0005f ;
	nlSetTrnslMode( 4, 5 ) ;
}

/*==============================================================*/
/*			A picture of its own, by nlSprPut					*/
/*==============================================================*/
static void tile_disp( PLAYER_WORK *w )
{
	Float k ;
	Float sx, sy, sz ;
	Float ratio ;
	int n ;

	n = ( Uint16 )disp_prio_no( w ) ;
	if( !( w->trans_type & 0x80 ) ){
		if( w->draw_type & OBJ_SPR_TBL ){
#ifdef TARGET_DC
			w->tile.x = w->pos.x + CS_Option_Work.adjust_x ;
			w->tile.y = w->pos.y + CS_Option_Work.adjust_y ;
#else
			w->tile.x = w->pos.x ;
			w->tile.y = w->pos.y ;
#endif
			w->tile.zm_x = w->scale.x ;
			w->tile.zm_y = w->scale.y ;
			w->tile.z = prio_z[n] + scr_work.eye[1].z * 0.1f ;
		}
		else {
			nlScreenPoint( w->pos.x * 1.6666666f, w->pos.y * 2.1428571f, scr_work.eye[1].z + -812.3573f, &sx, &sy, &sz ) ;
			k = scr_work.eye[1].z / 812.3573f ;
			sx = ( sx + -320.0f ) / k + 320.0f ;
			sy = ( sy + -433.39996f ) / k + 433.39996f ;
#ifdef TARGET_DC
			w->tile.x = sx + CS_Option_Work.adjust_x ;
			w->tile.y = sy + CS_Option_Work.adjust_y ;
#else
			w->tile.x = sx ;
			w->tile.y = sy ;
#endif
			w->tile.z = prio_z[n] + scr_work.eye[1].z * 0.1f ;
			w->tile.zm_x = w->scale.x ;
			w->tile.zm_y = w->scale.y ;
			w->tile.zm_x /= k ;
			w->tile.zm_y /= k ;
		}
	} else {
		ratio = tile_zoom_tbl[stage_type][( ( Sint32 )w->trans_type & 0x30 ) >> 4] ;
		if( w->draw_type & OBJ_SPR_TBL ){
#ifdef TARGET_DC
			w->tile.x = w->pos.x + CS_Option_Work.adjust_x ;
			w->tile.y = w->pos.y + CS_Option_Work.adjust_y ;
#else
			w->tile.x = w->pos.x ;
			w->tile.y = w->pos.y ;
#endif
			w->tile.zm_x = w->scale.x ;
			w->tile.zm_y = w->scale.y ;
			w->tile.z = prio_z[n] + scr_work.eye[1].z * 0.1f ;
		}
		else {
			k = scr_work.eye[1].z / 812.3573f ;
			sx = w->pos.x - nlRoundOff( scr_work.eye[1].x * ratio ) ;
			sy = w->pos.y + nlRoundOff( scr_work.eye[1].y + -95.0f ) ;
#ifdef TARGET_DC
			sx = ( sx + -320.0f ) / k + CS_Option_Work.adjust_x + 320.0f ;
			sy = ( sy + -429.0f ) / k + CS_Option_Work.adjust_y + 429.0f ;
#else
			sx = ( sx + -320.0f ) / k + 320.0f ;
			sy = ( sy + -429.0f ) / k + 429.0f ;
#endif
			w->tile.x = sx ;
			w->tile.y = sy ;
			w->tile.zm_x = w->scale.x ;
			w->tile.zm_y = w->scale.y ;
			w->tile.z = prio_z[n] + scr_work.eye[1].z * 0.1f ;
			w->tile.zm_x /= k ;
			w->tile.zm_y /= k ;
		}
	}
	if( w->tile.attr & 0x2000 ) nlObjPutSetFadeColor( w->col.r, w->col.g, w->col.b ) ;
	nlSetTrnslMode( w->src_mode, w->dst_mode ) ;
	nlSprPut( &w->tile ) ;
	nlSetTrnslMode( 4, 5 ) ;
	Sys->sys_transnum ++ ;
	prio_z[n] += Sys->sys_transnum * 0.0005f ;
}

/*==============================================================*/
/*			A flat red picture over the screen					*/
/*==============================================================*/
void flash_disp( PLAYER_WORK *w )
{
	NLsprarg arg ;
	Float sx, sy, sz ;
	Float ratio, k ;

	if( !( w->trans_type & 0x80 ) ){
		nlScreenPoint( w->pos.x * 1.6666666f, w->pos.y * 2.1428571f, 0.0f, &sx, &sy, &sz ) ;
		k = scr_work.eye[1].z / 812.3573f ;
		sx = ( sx + -320.0f ) / k + 320.0f ;
		sy = ( sy + -240.0f ) / k + 240.0f ;
	}
	else if( w->draw_type & OBJ_SPR_TBL ){
		sx = w->pos.x ;
		sy = w->pos.y ;
	}
	else {
		ratio = tile_zoom_tbl[stage_type][( ( Sint32 )w->trans_type & 0x30 ) >> 4] ;
		k = scr_work.eye[1].z / 812.3573f ;
		sx = w->pos.x - nlRoundOff( scr_work.eye[1].x * ratio ) ;
		sy = w->pos.y + nlRoundOff( scr_work.eye[1].y + -95.0f ) ;
		sx = ( sx + -320.0f ) / k + 320.0f ;
		sy = ( sy + -240.0f ) / k + 240.0f ;
	}
	arg.x = sx ;
	arg.y = sy ;
	arg.z = 1.0f ;
	arg.zm_x = 2.0f ;
	arg.zm_y = 2.0f ;
	arg.u0 = 0.0f ;
	arg.v0 = 0.0f ;
	arg.u1 = 1.0f ;
	arg.v1 = 1.0f ;
	arg.ang = 0 ;
	arg.trnsl = 1.0f ;
	arg.listType = -1 ;
	arg.attr = 0x200a ;
	arg.sprno = 2 ;
	nlObjPutSetFadeColor( 1.0f, 0.0f, 0.0f ) ;
	nlSprPut( &arg ) ;
}

/*==============================================================*/
/*			The models of a list drawn at their places			*/
/*==============================================================*/
void obj_list_disp( Uint8 list )
{
	PLAYER_WORK *w ;
	VEC3 pos, scl ;	/* unused */
	VEC3 d ;
	Float r, g, b ;

	nlObjPutSetGlobalAmbience( bright_work.rate[0] ) ;
	nlObjPutSetFadeColor( bright_work.rate[1], bright_work.rate[2], bright_work.rate[3] ) ;
	w = Work_chain_top[list] ;
	if( !w ) return ;
	do {
		if( w->disp_flag ){
			if( w->chain_no != 5 ) scr_2d_matrix_set() ;
			else scr_2d_matrix_set2() ;
			nlPushMatrix( 0 ) ;
			nlUnitMatrix() ;
			if( w->draw_type & OBJ_POS ) nlTranslateV( &w->pos ) ;
			if( w->draw_type & OBJ_FACE ){
				d.x = scr_work.eye[1].x - w->pos.x ;
				d.y = scr_work.eye[1].y - w->pos.y ;
				d.z = scr_work.eye[1].z - w->pos.z ;
				nlRotateAY( nlArcTan( d.x / d.z ) ) ;
				if( w->draw_type & OBJ_ROT_Z ) nlRotateAZ( w->rot[2] ) ;
			} else {
				if( w->draw_type & OBJ_ROT_Z ) nlRotateAZ( w->rot[2] ) ;
				if( w->draw_type & OBJ_ROT_Y ) nlRotateAY( w->rot[1] ) ;
				if( w->draw_type & OBJ_ROT_X ) nlRotateAX( w->rot[0] ) ;
			}
			if( w->draw_type & OBJ_SCALE ){
				nlScaleV( &w->scale ) ;
				nlSetScaleFactor( obj_scale_max( &w->scale ) ) ;
			}
			if( w->draw_type & OBJ_FADE_COL ){
				r = w->col.r ;
				g = w->col.g ;
				b = w->col.b ;
			} else {
				r = 1.0f ;
				g = 1.0f ;
				b = 1.0f ;
			}
			nlObjPutSetFadeColor( r, g, b ) ;
			if( w->draw_type & OBJ_TRNSL ) nlObjPutUseViewMatrixTrnsl( w->obj, w->col.a ) ;
			else nlObjPutUseViewMatrix( w->obj ) ;
			nlPopMatrix( 1 ) ;
		}
		w = w->work_next ;
	} while( w ) ;
}

/****************************************************************/
/*			The stage's drawing: the fighters, the lists		*/
/****************************************************************/
void disp_stage_obj( void )
{
	Sint8 i ;
	Sint32 j ;

	nlObjPutSetGlobalAmbience( 1.0f ) ;
	if( !dbg_flag_ck( 1, 2 ) ) stage_back_disp() ;
	for( i = 0 ; i < 2 ; i ++ ){
		if( !dbg_flag_ck( 1, i ) ){
			pl_disp( &player_work[i] ) ;
			if( stg_light_tbl[stage_type].cnt != 0 ){
				pl_light_set( &player_work[i] ) ;
				for( j = 0 ; j < stg_light_tbl[stage_type].cnt ; j ++ ) pl_light_disp( &player_work[i], &pl_light[i][j] ) ;
			}
		}
	}
	if( !dbg_flag_ck( 1, 3 ) ){
		obj_list_disp( 5 ) ;
		WinCntDisp() ;
	}
	list_disp( 1 ) ;
	list_disp( 2 ) ;
	list_disp( 3 ) ;
	if( !dbg_flag_ck( 1, 2 ) ){
		if( !Sys->akebono_timer ){
			if( !player_work[0].pl_special_req && !player_work[1].pl_special_req ) list_disp( 6 ) ;
			else if( player_work[0].pl_special_req != 0 ){
				if( player_work[0].pl_ism_flag == 0 ) list_disp( 6 ) ;
			} else {
				if( player_work[1].pl_ism_flag == 0 ) list_disp( 6 ) ;
			}
		}
	}
	list_disp( 9 ) ;
	list_disp( 4 ) ;
	if( dbg_flag_ck( 2, 5 ) ) grid_disp() ;
	if( dbg_flag_ck( 2, 6 ) ) dbg_guide_disp() ;
	if( dbg_mode & 4 ) dbg_pos_disp() ;
#ifdef TARGET_DC
	net_msg_disp() ;
	net_win_disp() ;
#endif
}

/*==============================================================*/
/*			The debug marks: the grid and each fighter's place	*/
/*==============================================================*/
static void dbg_pos_disp( void )
{
	VEC3 v ;
	PLAYER_WORK *w ;
	Sint8 i ;

	grid_disp() ;
	dbg_guide_disp() ;
	for( i = 0 ; i < 2 ; i ++ ){
		w = &player_work[i] ;
		v.x = w->pos.x ;
		v.y = w->pos.y ;
		v.z = 0.0f ;
		cross_disp( &v, 0xffff0000 ) ;
	}
}

/*==============================================================*/
/*			A cross of three lines at a place					*/
/*==============================================================*/
static void cross_disp( VEC3 *v, Uint32 col )
{
	VEC3 p1, p0 ;

	scr_matrix_set() ;
	nlLineSetThickness( 3.0f ) ;
	p1.x = v->x + -10.0f ;
	p1.y = v->y ;
	p1.z = v->z ;
	p0.x = v->x + 10.0f ;
	p0.y = v->y ;
	p0.z = v->z ;
	nlUnitMatrix() ;
	nlSingleLineUseViewMatrix( &p1, &p0, col ) ;
	p1.x = v->x ;
	p1.y = v->y + -10.0f ;
	p1.z = v->z ;
	p0.x = v->x ;
	p0.y = v->y + 10.0f ;
	p0.z = v->z ;
	nlUnitMatrix() ;
	nlSingleLineUseViewMatrix( &p1, &p0, col ) ;
	p1.x = v->x ;
	p1.y = v->y ;
	p1.z = v->z + -10.0f ;
	p0.x = v->x ;
	p0.y = v->y ;
	p0.z = v->z + 10.0f ;
	nlUnitMatrix() ;
	nlSingleLineUseViewMatrix( &p1, &p0, col ) ;
}

/*==============================================================*/
/*			The same cross, its ends scaled by 10				*/
/*==============================================================*/
void cross_scale_disp( VEC3 *v, Uint32 col )
{
	VEC3 p1, p0 ;

	scr_matrix_set() ;
	nlLineSetThickness( 3.0f ) ;
	p1.x = v->x + -10.0f ;
	p1.y = v->y ;
	p1.z = v->z ;
	p0.x = v->x + 10.0f ;
	p0.y = v->y ;
	p0.z = v->z ;
	nlScaleVector( &p1, &p1, 10.0f ) ;
	nlScaleVector( &p0, &p0, 10.0f ) ;
	nlUnitMatrix() ;
	nlSingleLineUseViewMatrix( &p1, &p0, col ) ;
	p1.x = v->x ;
	p1.y = v->y + -10.0f ;
	p1.z = v->z ;
	p0.x = v->x ;
	p0.y = v->y + 10.0f ;
	p0.z = v->z ;
	nlScaleVector( &p1, &p1, 10.0f ) ;
	nlScaleVector( &p0, &p0, 10.0f ) ;
	nlUnitMatrix() ;
	nlSingleLineUseViewMatrix( &p1, &p0, col ) ;
	p1.x = v->x ;
	p1.y = v->y ;
	p1.z = v->z + -10.0f ;
	p0.x = v->x ;
	p0.y = v->y ;
	p0.z = v->z + 10.0f ;
	nlScaleVector( &p1, &p1, 10.0f ) ;
	nlScaleVector( &p0, &p0, 10.0f ) ;
	nlUnitMatrix() ;
	nlSingleLineUseViewMatrix( &p1, &p0, col ) ;
}

/*==============================================================*/
/*			The same cross, from the camera's depth				*/
/*==============================================================*/
void cross_eye_disp( VEC3 *v, Uint32 col )
{
	VEC3 p1, p0 ;

	nlLineSetThickness( 3.0f ) ;
	p1.x = v->x + -10.0f ;
	p1.y = v->y ;
	p1.z = v->z - scr_work.eye[1].z ;
	p0.x = v->x + 10.0f ;
	p0.y = v->y ;
	p0.z = v->z - scr_work.eye[1].z ;
	nlUnitMatrix() ;
	nlSingleLine( &p1, &p0, col ) ;
	p1.x = v->x ;
	p1.y = v->y + -10.0f ;
	p1.z = v->z - scr_work.eye[1].z ;
	p0.x = v->x ;
	p0.y = v->y + 10.0f ;
	p0.z = v->z - scr_work.eye[1].z ;
	nlUnitMatrix() ;
	nlSingleLine( &p1, &p0, col ) ;
	p1.x = v->x ;
	p1.y = v->y ;
	p1.z = v->z - scr_work.eye[1].z + -10.0f ;
	p0.x = v->x ;
	p0.y = v->y ;
	p0.z = v->z - scr_work.eye[1].z + 10.0f ;
	nlSingleLine( &p1, &p0, col ) ;
}

/*==============================================================*/
/*			The debug floor grid, 640 apart						*/
/*==============================================================*/
static void grid_disp( void )
{
	VEC3 p1, p0 ;
	int i ;

	scr_matrix_set() ;
	nlLineSetThickness( 1.0f ) ;
	for( i = -6400 ; i <= 6400 ; i += 640 ){
		p1.x = i ;
		p0.x = i ;
		p1.y = 0.0f ;
		p0.y = 0.0f ;
		p1.z = -6400.0f ;
		p0.z = 6400.0f ;
		nlUnitMatrix() ;
		nlSingleLineUseViewMatrix( &p1, &p0, 0xff00ffff ) ;
	}
	for( i = -6400 ; i <= 6400 ; i += 640 ){
		p1.x = -6400.0f ;
		p0.x = 6400.0f ;
		p1.y = 0.0f ;
		p0.y = 0.0f ;
		p1.z = i ;
		p0.z = i ;
		nlUnitMatrix() ;
		nlSingleLineUseViewMatrix( &p1, &p0, 0xff00ffff ) ;
	}
}

/*==============================================================*/
/*			The finer grid, 64 apart							*/
/*==============================================================*/
void grid_disp2( void )
{
	VEC3 p1, p0 ;
	int i ;

	scr_matrix_set() ;
	for( i = -640 ; i <= 640 ; i += 64 ){
		p1.x = i ;
		p0.x = i ;
		p1.y = 0.0f ;
		p0.y = 0.0f ;
		p1.z = -640.0f ;
		p0.z = 640.0f ;
		nlUnitMatrix() ;
		nlSingleLineUseViewMatrix( &p1, &p0, 0xff00ff00 ) ;
	}
	for( i = -640 ; i <= 640 ; i += 64 ){
		p1.x = -640.0f ;
		p0.x = 640.0f ;
		p1.y = 0.0f ;
		p0.y = 0.0f ;
		p1.z = i ;
		p0.z = i ;
		nlUnitMatrix() ;
		nlSingleLineUseViewMatrix( &p1, &p0, 0xff00ff00 ) ;
	}
}

/*==============================================================*/
/*			The debug screen guides: a grid in screen space		*/
/*			that stays with the camera or a fighter				*/
/*==============================================================*/
void dbg_guide_disp( void )
{
	Float sx, sy, hi, sz, ox, oy ;
	VEC3 b, a ;
	Float dx, dy, x, y, lo ;
	Sint32 step ;
	Float rate_x ;	/* from the stage's width to the screen's */
	Uint32 col ;

	nlLineSetThickness( 1.0f ) ;
	scr_2d_matrix_set() ;
	if( Psw[0].on & KEY_K3 ) grid_step_no = ( grid_step_no + 1 ) % 6 ;
	if( Psw[0].on & KEY_P3 ) grid_kind_no = ( grid_kind_no + 1 ) % 3 ;
	switch( grid_step_no ){
	case 0 :
		step = 16 ;
		dx = 1.6f ;
		dy = 1.6f ;
		break ;
	case 1 :
		step = 32 ;
		dx = 3.2f ;
		dy = 3.2f ;
		break ;
	case 2 :
		step = 64 ;
		dx = 6.4f ;
		dy = 6.4f ;
		break ;
	case 3 :
		step = ( int )nlRoundOff( 26.666666f ) ;
		dx = 2.6666667f ;
		dy = 3.4285715f ;
		break ;
	case 4 :
		step = ( int )nlRoundOff( 53.333332f ) ;
		dx = 5.3333335f ;
		dy = 6.857143f ;
		break ;
	case 5 :
		step = ( int )nlRoundOff( 106.666664f ) ;
		dx = 10.666667f ;
		dy = 13.714286f ;
		break ;
	}
	rate_x = 1.6666666f ;
	switch( grid_kind_no ){
	case 0 :
		ox = ( ( int )nlRoundOff( scr_work.eye[0].x ) % step ) / 10.0f ;
		oy = 0.0f ;
		col = 0xff00ffff ;
		break ;
	case 1 :
		nlScreenPoint( player_work[0].pos.x * rate_x, player_work[0].pos.y * 2.1428571f, player_work[0].pos.z, &sx, &sy, &sz ) ;
		ox = -( Float )( ( int )nlRoundOff( sx ) % step ) / 10.0f ;
		oy = ( ( int )nlRoundOff( sy ) % step ) / 10.0f ;
		col = 0xffff00ff ;
		break ;
	case 2 :
		nlScreenPoint( player_work[1].pos.x * rate_x, player_work[1].pos.y * 2.1428571f, player_work[1].pos.z, &sx, &sy, &sz ) ;
		ox = -( Float )( ( int )nlRoundOff( sx ) % step ) / 10.0f ;
		oy = ( ( int )nlRoundOff( sy ) % step ) / 10.0f ;
		col = 0xffffff00 ;
		break ;
	}
	for( x = -32.0f - ox, hi = 32.0f - ox ; x <= hi ; x += dx ){
		b.x = x ;
		a.x = x ;
		b.y = 24.0f ;
		a.y = -24.0f ;
		b.z = -32.0f ;
		a.z = -32.0f ;
		nlUnitMatrix() ;
		nlSingleLine( &b, &a, col ) ;
	}
	for( lo = -24.0f - oy, y = 24.0f - oy ; lo <= y ; lo += dy ){
		b.x = 32.0f ;
		a.x = -32.0f ;
		b.y = lo ;
		a.y = lo ;
		b.z = -32.0f ;
		a.z = -32.0f ;
		nlUnitMatrix() ;
		nlSingleLine( &b, &a, col ) ;
	}
}

/*==============================================================*/
/*			The brightness back to full, set as the models'		*/
/*			ambience and fade colour							*/
/*==============================================================*/
#define BRIGHT_FULL() \
	bright_work.rate[0] = 1.0f ; \
	bright_work.rate[1] = 1.0f ; \
	bright_work.rate[2] = 1.0f ; \
	bright_work.rate[3] = 1.0f ; \
	nlObjPutSetGlobalAmbience( bright_work.rate[0] ) ; \
	nlObjPutSetFadeColor( bright_work.rate[1], bright_work.rate[2], bright_work.rate[3] )

#define BRIGHT_DIM() \
	bright_work.rate[0] = 0.3f ; \
	bright_work.rate[1] = 0.3f ; \
	bright_work.rate[2] = 0.3f ; \
	bright_work.rate[3] = 0.3f ; \
	nlObjPutSetGlobalAmbience( bright_work.rate[0] ) ; \
	nlObjPutSetFadeColor( bright_work.rate[1], bright_work.rate[2], bright_work.rate[3] )

/* the strips' alpha set to the backdrop's fade */
#define STRIP_ALPHA( vt ) \
	for( i = 0 ; i < 4 ; i ++ ) ( vt )[i].col = ( ( vt )[i].col & 0xffffff ) | ( back_alpha << 24 )

/*==============================================================*/
/*			The backdrop of a scene								*/
/*==============================================================*/
void back_disp( void )
{
	int i ;

	BRIGHT_FULL() ;
	nlPushMatrix( 0 ) ;
	nlUnitMatrix() ;
	scr_matrix_set() ;
	switch( back_kind ){
	case 0 :
		nlObjPutUseViewMatrix( scene_head->obj[0] ) ;
		if( back_alpha != 0 ){
			STRIP_ALPHA( fade_vtx_a ) ;
			nlDispStripTrnsl( 4, fade_vtx_a ) ;
		}
		break ;
	case 1 :
		list_disp( 4 ) ;
		scr_matrix_set() ;
		nlTranslate( 0.0f, 0.0f, scr_work.eye[2].z ) ;
		nlObjPutUseViewMatrix( scene_head->obj[1] ) ;
		nlTranslate( 0.0f, 0.0f, -300.0f ) ;
		nlObjPutUseViewMatrix( scene_head->obj[1] ) ;
		nlTranslate( 0.0f, 0.0f, -300.0f ) ;
		nlObjPutUseViewMatrix( scene_head->obj[1] ) ;
		if( back_alpha != 0 ){
			STRIP_ALPHA( fade_vtx_a ) ;
			nlDispStripTrnsl( 4, fade_vtx_a ) ;
		}
		break ;
	case 2 :
		list_disp( 4 ) ;
		scr_matrix_set() ;
		nlTranslate( 0.0f, 0.0f, scr_work.eye[2].z ) ;
		nlObjPutUseViewMatrix( scene_head->obj[1] ) ;
		nlTranslate( 0.0f, 0.0f, -300.0f ) ;
		nlObjPutUseViewMatrix( scene_head->obj[1] ) ;
		nlTranslate( 0.0f, 0.0f, -300.0f ) ;
		nlObjPutUseViewMatrix( scene_head->obj[1] ) ;
		if( back_alpha != 0 ){
			STRIP_ALPHA( fade_vtx_a ) ;
			nlDispStripTrnsl( 4, fade_vtx_a ) ;
		}
		break ;
	}
	nlPopMatrix( 1 ) ;
}

/*==============================================================*/
/*			Which of a fighter's priorities a work takes		*/
/*==============================================================*/
static Sint32 pl_prio_a( PLAYER_WORK *w )
{
	if( w->obj_prio == 17.0f ) return 24 ;
	else if( w->obj_prio == 20.0f ) return 26 ;
	else if( w->obj_prio == 23.0f ) return 28 ;
	return 24 ;
}

static Sint32 pl_prio_b( PLAYER_WORK *w )
{
	if( w->obj_prio == 17.0f ) return 25 ;
	else if( w->obj_prio == 20.0f ) return 27 ;
	else if( w->obj_prio == 23.0f ) return 29 ;
	return 31 ;
}

/*==============================================================*/
/*			The place of a work in prio_z						*/
/*==============================================================*/
Sint32 disp_prio_no( PLAYER_WORK *w )
{
	switch( w->obj_prio ){
	case -1 :
		return pl_prio_a( &player_work[0] ) ;
		break ;
	case -3 :
		return pl_prio_a( &player_work[1] ) ;
	case -5 :
		return 24 ;
	case -2 :
		return pl_prio_b( &player_work[0] ) ;
		break ;
	case -4 :
		return pl_prio_b( &player_work[1] ) ;
	case -6 :
		return 31 ;
	default :
		return w->obj_prio ;
	}
}

/*==============================================================*/
/*			The fight's lists inside the tile clips				*/
/*==============================================================*/
void clip_disp( void )
{
	BRIGHT_FULL() ;
	nlSetUserTileClip( 0, 0, 9, 14, 15 ) ;
	nlSetGP_TileClip( 2 ) ;
	list_disp( 2 ) ;
	nlFlushTileClip( 15, 2 ) ;
	nlSetUserTileClip( 0, 0, 9, 14, 15 ) ;
	nlSetGP_TileClip( 3 ) ;
	list_disp( 3 ) ;
	nlFlushTileClip( 15, 3 ) ;
	nlSetUserTileClip( 0, 0, 9, 14, 15 ) ;
	nlSetGP_TileClip( 0 ) ;
	list_disp( 4 ) ;
}

/*==============================================================*/
/*			A scene: its list and the fade over it				*/
/*==============================================================*/
void scene_disp( void )
{
	BRIGHT_FULL() ;
	nlPushMatrix( 0 ) ;
	nlUnitMatrix() ;
	scr_matrix_set() ;
	list_disp( 4 ) ;
	if( Sys->scene_fade == 1 ) nlDispStrip( 4, fade_vtx_b ) ;
	else if( Sys->scene_fade == 2 ) nlDispStrip( 4, fade_vtx_a ) ;
	nlPopMatrix( 1 ) ;
}

/*==============================================================*/
/*			The same, dimmed, in the camera it already has		*/
/*==============================================================*/
void scene_disp_a( void )
{
	BRIGHT_DIM() ;
	nlPushMatrix( 0 ) ;
	nlUnitMatrix() ;
	list_disp( 4 ) ;
	if( Sys->scene_fade == 1 ) nlDispStrip( 4, fade_vtx_b ) ;
	else if( Sys->scene_fade == 2 ) nlDispStrip( 4, fade_vtx_a ) ;
	nlPopMatrix( 1 ) ;
}

/*==============================================================*/
/*			The backdrop's 16 by 16 models, each at its cell	*/
/*==============================================================*/
static void scene_tile_disp( void )
{
	int i ;
	Float step_x, step_y ;	/* a cell's size */

	step_x = 1.6f ;
	step_y = 1.2f ;
	nlPushMatrix( 0 ) ;
	for( i = 0 ; i < 256 ; i ++ ){
		nlUnitMatrix() ;
		scr_matrix_set3() ;
		nlTranslate( -12.0f + ( i % 16 ) * step_x, 9.0f - ( i / 16 ) * step_y, scene_tile_z ) ;
		nlObjPutUseViewMatrix( scene_head->obj[scene_tile_tbl[i][1]] ) ;
	}
	nlPopMatrix( 1 ) ;
}

/*==============================================================*/
/*			The same without the cells the fighters stand in	*/
/*==============================================================*/
static void scene_tile_disp2( void )
{
	int i ;
	Float step_x, step_y ;	/* a cell's size */

	step_x = 1.6f ;
	step_y = 1.2f ;
	nlPushMatrix( 0 ) ;
	for( i = 0 ; i < 256 ; i ++ ){
		switch( i ){
		case 102 : case 103 : case 104 : case 105 :
		case 118 : case 119 : case 120 : case 121 :
		case 134 : case 135 : case 136 : case 137 :
		case 150 : case 151 : case 152 : case 153 :
			break ;
		default :
			nlUnitMatrix() ;
			scr_matrix_set3() ;
			nlTranslate( -12.0f + ( i % 16 ) * step_x, 9.0f - ( i / 16 ) * step_y, scene_tile_z ) ;
			nlObjPutUseViewMatrix( scene_head->obj[scene_tile_tbl[i][1]] ) ;
			break ;
		}
	}
	nlPopMatrix( 1 ) ;
}

/*==============================================================*/
/*			A scene, dimmed, with the tiled backdrop behind		*/
/*==============================================================*/
void scene_disp_b( void )
{
	BRIGHT_DIM() ;
	nlPushMatrix( 0 ) ;
	nlUnitMatrix() ;
	scr_matrix_set() ;
	list_disp( 4 ) ;
	if( Sys->sel_scene_step >= 4 ) scene_tile_disp2() ;
	else if( Sys->sel_scene_step >= 3 ) scene_tile_disp() ;
	if( Sys->scene_fade == 1 ) nlDispStrip( 4, fade_vtx_b ) ;
	else if( Sys->scene_fade == 2 ) nlDispStrip( 4, fade_vtx_a ) ;
	nlPopMatrix( 1 ) ;
}

/*==============================================================*/
/*			The models of list 5, dimmed						*/
/*==============================================================*/
void scene_disp_c( void )
{
	BRIGHT_DIM() ;
	nlPushMatrix( 0 ) ;
	nlUnitMatrix() ;
	scr_matrix_set() ;
	obj_list_disp( 5 ) ;
	nlPopMatrix( 1 ) ;
}

/*==============================================================*/
/*			List 7, in the fog									*/
/*==============================================================*/
void fog_list_disp( void )
{
	nlSetGP_FogControl( 2 ) ;
	list_disp( 7 ) ;
	nlSetGP_FogControl( 0 ) ;
}

/*==============================================================*/
/*			The screen's box, in the fade's colour				*/
/*==============================================================*/
void scene_disp_box( void )
{
	int i ;

	for( i = 0 ; i < 4 ; i ++ ) scene_vtx[i].col = ScreenWork.color ;
	nlSetGP_FogControl( 2 ) ;
	nlDispStripCoordMode( 0 ) ;
	nlDispStripTrnsl( 4, scene_vtx ) ;
	nlSetGP_FogControl( 0 ) ;
}

/*==============================================================*/
/*			The wipe's models									*/
/*==============================================================*/
void wipe_disp( void )
{
	obj_list_disp( 8 ) ;
}

/*==============================================================*/
/*			The models of a list, as obj_list_disp, with the	*/
/*			camera fixed and the strips of kind 10 drawn		*/
/*==============================================================*/
static void fix_obj_list_disp( Uint8 list )
{
	PLAYER_WORK *w ;
	VEC3 pos, scl ;	/* unused */
	VEC3 d ;
	Float r, g, b ;

	BRIGHT_FULL() ;
	w = Work_chain_top[list] ;
	if( !w ) return ;
	/* never done, and makes no code: it turns the compiler's choice of registers in the loop */
	if( 0 ){
		nlPushMatrix( 0 ) ;
		nlUnitMatrix() ;
		if( w->draw_type & OBJ_POS ) nlTranslateV( &w->pos ) ;
		if( w->draw_type & OBJ_SCALE ) nlScaleV( &w->scale ) ;
	}
	do {
		if( w->disp_flag ){
			if( ( w->trans_type & 15 ) == 10 ) disp_kind10( w ) ;
			else {
				scr_fix_matrix_set() ;
				nlPushMatrix( 0 ) ;
				nlUnitMatrix() ;
				if( w->draw_type & OBJ_POS ) nlTranslateV( &w->pos ) ;
				if( w->draw_type & OBJ_FACE ){
					d.x = scr_work.eye[1].x - w->pos.x ;
					d.y = scr_work.eye[1].y - w->pos.y ;
					d.z = scr_work.eye[1].z - w->pos.z ;
					nlRotateAY( nlArcTan( d.x / d.z ) ) ;
					if( w->draw_type & OBJ_ROT_Z ) nlRotateAZ( w->rot[2] ) ;
				} else {
					if( w->draw_type & OBJ_ROT_Z ) nlRotateAZ( w->rot[2] ) ;
					if( w->draw_type & OBJ_ROT_Y ) nlRotateAY( w->rot[1] ) ;
					if( w->draw_type & OBJ_ROT_X ) nlRotateAX( w->rot[0] ) ;
				}
				if( w->draw_type & OBJ_SCALE ){
					nlScaleV( &w->scale ) ;
					nlSetScaleFactor( obj_scale_max( &w->scale ) ) ;
				}
				if( w->draw_type & OBJ_FADE_COL ){
					r = w->col.r ;
					g = w->col.g ;
					b = w->col.b ;
				} else {
					r = 1.0f ;
					g = 1.0f ;
					b = 1.0f ;
				}
				nlObjPutSetFadeColor( r, g, b ) ;
				if( w->draw_type & OBJ_TRNSL ) nlObjPutUseViewMatrixTrnsl( w->obj, w->col.a ) ;
				else nlObjPutUseViewMatrix( w->obj ) ;
				nlPopMatrix( 1 ) ;
			}
		}
		w = w->work_next ;
	} while( w ) ;
}

/*==============================================================*/
/*			List 4's models in the fixed camera					*/
/*==============================================================*/
void fix_disp( void )
{
	BRIGHT_FULL() ;
	nlPushMatrix( 0 ) ;
	nlUnitMatrix() ;
	fix_obj_list_disp( 4 ) ;
	nlPopMatrix( 1 ) ;
}

/*==============================================================*/
/*			The wipe's works run, then drawn					*/
/*==============================================================*/
void wipe_move_disp( void )
{
	Work_move( 8 ) ;
	BRIGHT_FULL() ;
	list_disp( 8 ) ;
}

#ifdef TARGET_DC
/* for one, two and three rounds to win */
static Float win_scale_tbl[3] = { 4.0f, 3.0f, 2.0f } ;
static Float win_x_tbl[3] = { -580.0f, -590.0f, -600.0f } ;
static Float win_step_tbl[3] = { 100.0f, 75.0f, 50.0f } ;

/****************************************************************/
/*		One mark of the rounds won, lit if it is				*/
/****************************************************************/
void net_win_put( int on, VEC3 pos )
{
	VEC3 scl ;
	Float col ;

	scl.x = win_scale_tbl[Sys->round_mode - 1] ;
	scl.y = win_scale_tbl[Sys->round_mode - 1] ;
	scl.z = 1.0f ;
	nlPushMatrix( 0 ) ;
	nlUnitMatrix() ;
	nlTranslateV( &pos ) ;
	nlScaleV( &scl ) ;
	nlSetScaleFactor( obj_scale_max( &scl ) ) ;
	col = on * 0.7f + 0.3f ;
	nlObjPutSetFadeColor( col, col, col ) ;
	nlObjPutUseViewMatrix( effect_head->obj[140] ) ;
	nlPopMatrix( 1 ) ;
}

/****************************************************************/
/*		The rounds each side has won, in a single match			*/
/****************************************************************/
void net_win_disp( void )
{
	VEC3 pos ;
	int i ;
	int on ;

	if( Sys->round == 0 && Sys->r_no_4 < 5 ) return ;
	if( screen_fade_ck() ) return ;
	if( Sys->r_no_2 != 2 ) return ;
	if( !Sys->round_mode ) return ;
	if( effect_head == NULL ) return ;
	scr_2d_matrix_set2() ;
	pos.x = win_x_tbl[Sys->round_mode - 1] ;
	pos.y = 570.0f ;
	pos.z = -810.0f ;
	for( i = 0 ; i < Sys->round_mode + 1 ; i ++ ){
		on = i < player_work[0].round_win_cnt ? 1 : 0 ;
		net_win_put( on, pos ) ;
		pos.x += win_step_tbl[Sys->round_mode - 1] ;
	}
	pos.x = -win_x_tbl[Sys->round_mode - 1] ;
	for( i = 0 ; i < Sys->round_mode + 1 ; i ++ ){
		on = i < player_work[1].round_win_cnt ? 1 : 0 ;
		net_win_put( on, pos ) ;
		pos.x -= win_step_tbl[Sys->round_mode - 1] ;
	}
}
#endif
