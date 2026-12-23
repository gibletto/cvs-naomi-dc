/* The files of a scene: its models and their textures (tex_load.c). */
#ifndef SCENE_H
#define SCENE_H

#include "types.h"
#include "nl.h"

/* a scene's header: its models, how many, and their textures, ended by one of width 0 */
typedef struct SCENE_HEAD {
	void	**obj ;		/* 000: the scene's models */
	Sint32	cnt ;		/* 004: how many */
	NLthd	*thd ;		/* 008: their textures */
} SCENE_HEAD ;

/* the scenes' models: each kind's loaded file, NULL none */

extern Uint32 file_load_reloc( Sint32 no, void *adrs ) ;
extern void file_load_raw( Sint32 no, void *adrs ) ;
extern void obj_file_reloc( void *data, Uint8 *adrs ) ;

#endif
