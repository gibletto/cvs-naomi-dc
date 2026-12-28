/* The works (hit_work.c): the pool every effect and object takes its work from, and the lists that
   run them each frame. */
#ifndef HIT_WORK_H
#define HIT_WORK_H

#include "pl_work.h"

#define WORK_MAX	300	/* works in the pool */
#define WORK_SIZE	VER( 0x1cc, 0x1c0 )	/* each one's size: an effect's work is the start of a PLAYER_WORK */
typedef struct { Uint8 buff[WORK_SIZE]; } WORK_BUFF;	/* one work of the pool */
#define LIST_MAX	10	/* lists of works */
#define LIST_HITCK	1	/* the list of the shots, that the hit check runs over */

/* Pull_work()'s flag: where the work joins its list */
#define LIST_TOP	0
#define LIST_END	1
#define LIST_BEHIND	2	/* after m_work */
#define LIST_BEFORE	3	/* before m_work */


extern void work_init( void );
extern void Work_chain_init( Uint8 chain_no );
extern void Work_move( Uint8 chain_no );
extern PLAYER_WORK *Pull_work( PLAYER_WORK *m_work, Uint8 chain_no, Uint8 flag );	/* a free work, or 0 */
extern void Work_trans( Uint8 chain_no );
extern void Player_trans( void );
extern void Push_work( PLAYER_WORK *work );	/* gives a work back to the pool */

#ifndef WORK_ORDER	/* work.c lays these out in its own order */
extern WORK_BUFF Global_work[WORK_MAX] ;
extern PLAYER_WORK *Work_free_top ;	/* the free works, taken from the top */
extern PLAYER_WORK *Work_free_end ;
extern PLAYER_WORK *Work_chain_top[LIST_MAX] ;	/* each list, from its first work */
extern PLAYER_WORK *Work_chain_end[LIST_MAX] ;	/* and from its last */
extern Sint16 Work_chain_ctr[LIST_MAX] ;
extern Sint16 Work_free_ctr ;
#endif

#endif
