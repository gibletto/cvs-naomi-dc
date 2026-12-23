/* A model's texture coordinates, read and moved (obj_uv.c). */
#ifndef OBJ_UV_H
#define OBJ_UV_H

#include "nl.h"
#include "types.h"

/* a model's vertex: where it stands, its normal and where it reads its texture */
typedef struct OBJ_VTX {
	VEC3	pos;
	VEC3	nrm;
	Float	u, v;
} OBJ_VTX;

/* a material of a model: a polygon header, then its vertices */
typedef struct OBJ_MAT {
	Uint32	ctrl;		/* 00 */
	Uint32	isp;		/* 04 */
	Uint32	tsp;		/* 08: the blend modes are its top six bits */
	Uint32	tcw;		/* 0c */
	Sint32	unk_10[4];
	Sint32	tex_no;		/* 20 */
	Sint32	flag;		/* 24: -2 for strips of 14 words a vertex */
	Sint32	unk_28;
	Uint32	col[4];		/* 2c: its alpha, red, green and blue (float words) */
	Sint32	unk_3c[4];
	Sint32	size;		/* 4c: of the vertices after the header */
	Uint8	data[4];	/* 50 */
} OBJ_MAT;

#define OBJ_MAT_NEXT( m )	( ( OBJ_MAT * )( ( m )->data + ( m )->size ) )

/* obj_uv.c */
extern int obj_uv_next( void ) ;	/* 0 while there is another */
extern int obj_uv_pos_get( VEC3 *v ) ;
extern int obj_uv_get( Float *u, Float *v ) ;
extern int obj_uv_pos_put( VEC3 *v ) ;
extern int obj_uv_put( Float *u, Float *v ) ;
extern int obj_uv_begin() ;	/* ( int *src, int *obj ): a cursor over the vertices of obj, read from src; wipe.c passes a struct */
extern void obj_uv_clear( int *obj ) ;	/* a model's texture put back */
extern int *obj_uv_ptr( void ) ;	/* where the cursor's vertex is read */
extern void obj_mat_flag_set( int *obj, Sint32 flag ) ;	/* a word of each of a model's materials */
extern void obj_tex_no_get( int *obj, Sint32 *no ) ;

/* s_play.c */
extern void obj_uv_scroll( int *obj, Float du, Float dv ) ;	/* a model's texture moved */

#endif
