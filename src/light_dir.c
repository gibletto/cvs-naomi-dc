/* The light's direction for the models, sent each frame by light_no. */
#include "nl.h"
#include "work.h"

static VEC3 light_dir_tbl[2] = {
	{ 0.0f, 1.0f, 1.0f },
	{ -0.5f, 0.25f, 1.0f },
} ;

/****************************************************************/
/*			The light for this frame, the first one's again		*/
/*			unless something asks for the other					*/
/****************************************************************/
void light_dir_set( void )
{
	nlObjPutSetLightDirectionV( &light_dir_tbl[light_no] ) ;
	switch( light_no ){
	case 0 :
		nlLightType( 0, 2 ) ;
		break ;
	case 1 :
		nlLightType( 0, 4 ) ;
		break ;
	}
	light_no = 0 ;
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "light_dir.c" End of File	*/
