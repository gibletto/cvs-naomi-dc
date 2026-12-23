/* The computer's scripts (data/emNN_*.c) as words: each command is a word, its group in the high byte
   and its number in the low one, then the words it reads. emsub1.c has the routine for each command.

   A script starts with a word saying what it does when the fighter gets up (RC_), then its
   commands; it ends in one of the GO_ commands, then a fill to the next four bytes. A command
   from CMD_IF opens a block that CMD_ENDIF closes, with a CMD_ELSE between: where the condition
   fails the commands up to the else or the end are passed over. A distance is in dots between the
   fighters, a time in steps of the fight, a level the computer's level of play (pl_nando, 0 to 31). */
#ifndef CPU_CMD_H
#define CPU_CMD_H

/* a script's first word: as it gets up (enemy_reset) */
#define RC_GO_ON		0	/* its script goes on */
#define RC_RESTART		1	/* its first script starts again */
#define RC_RANDOM		2	/* either, by chance */

/* the fill to the next four bytes, after a script's last command (the assembler's) */
#define CMD_FILL		0x0009

/* group 0: the waits. A dodge (em_yoke) may break into any but ANSWER_WAIT, ONE_WAIT, TIME_WAIT and
   FREE_WAIT */
#define CMD_WAIT( time )	0x0000, ( time )
#define CROUCH_WAIT		0x0001	/* crouching down, unless it already crouches */
#define STAND_WAIT		0x0002	/* standing up, unless it already stands */
#define EM_AIR_WAIT		0x0003	/* while the opponent is in the air */
#define EM_HIGH_WAIT( y )	0x0004, ( y )	/* until the opponent falls to y over the floor */
#define EM_ATCK_COPY		0x0005	/* an attack by the one the opponent is making (auto_atck_set) */
#define EM_ATCK_WAIT( time )	0x0006, ( time )	/* a wait for one to answer the same way */
#define EM_SHOT_WAIT( dist )	0x0007, ( dist )	/* while the opponent's shot is farther than dist */
#define ANSWER_WAIT		0x0008	/* a time to react, by the level of play and by chance (hansya_set) */
#define SHOT_OUT_WAIT		0x0009	/* while its own shot is out */
#define EM_CATCH_WAIT		0x000a	/* until the opponent could be thrown: standing free, or dizzy */
#define COUNT_WAIT		0x000b	/* as ANSWER_WAIT, but a dodge may break in */
#define ONE_WAIT		0x000c	/* a step */
#define TIME_WAIT( time )	0x000d, ( time )	/* as CMD_WAIT, with no dodge */
#define NEAR_WAIT( dist, time )	0x000e, ( dist ), ( time )	/* until the opponent is no farther than dist, for no more than time */
#define FAR_WAIT( dist, time )	0x000f, ( dist ), ( time )	/* until it is farther */
#define EM_CATCH_WAIT2		0x0010	/* as EM_CATCH_WAIT, and its time safe from throws is over */
#define DIST_ATCK		0x0011	/* an attack by the opponent's distance and height (pl0f_auto_atck) */
#define FREE_WAIT		0x0012	/* a step, standing */

/* group 1: walks, dashes, runs and rolls */
#define WALK_NEAR( dist )	0x0100, ( dist )	/* walking in to dist */
#define WALK_FAR( dist )	0x0101, ( dist )	/* walking back to dist */
#define WALK_DIST( dist )	0x0102, ( dist )	/* either, to dist */
#define WALK_F_TIME( time )	0x0103, ( time )	/* walking forward for a time */
#define WALK_B_TIME( time )	0x0104, ( time )	/* walking back */
#define WALK_NEAR_TIME( dist, time )	0x0105, ( dist ), ( time )	/* to dist, for no more than time */
#define WALK_FAR_TIME( dist, time )	0x0106, ( dist ), ( time )
#define WALK_DIST_TIME( dist, time )	0x0107, ( dist ), ( time )
#define CMD_ROLL		0x0108	/* a roll (pl_escape_set) */
#define DASH_F			0x0109	/* a dash forward, while dashes are on (dash_ok) */
#define DASH_B			0x010a	/* a dash back */
#define RUN_TIME( time )	0x010b, ( time )	/* a run for a time, while runs are on (run_ok) */
#define RUN_NEAR( dist )	0x010c, ( dist )	/* a run in to dist */

/* An attack (em_atck_read): 0x000f the stick (1 back, 2 forward, 4 down, 8 up); 0x0400 a kick, else a punch; 0xe000 the
   strength. A special move has 0x0800, a super combo 0x1000, and its number in 0x03f0; any other
   attack has its kind in 0x00f0 and 0x0100 for one made crouching, 0x0200 in the air. */

/* group 2: jumps, with an attack, how (the way in the high byte, 0 up, 1 forward, 0xff back,
   and in the low when the attack comes) and what that needs: 0 and 1 within a distance, 2 after a time, 3 within a distance
   (the high byte) and a height (the low) */
#define CMD_JUMP( atck, how, when )	0x0200, ( atck ), ( how ), ( when )
#define CMD_JUMP_1( atck, how, when )	0x0201, ( atck ), ( how ), ( when )	/* the same */
#define JUMP_SKIP( atck, how, when )	0x0202, ( atck ), ( how ), ( when )	/* none: its words passed over */
#define JUMP_CATCH( throw, how, when )	0x0203, ( throw ), ( how ), ( when )	/* with a throw in the air, as CMD_THROW's */

/* group 3 */
#define CMD_ATCK( atck )	0x0300, ( atck )
#define ATCK_REQ( atck )	0x0301, ( atck )	/* the same; the next command may cancel it as it hits */
#define CMD_CHARGE( time )	0x0302, ( time )	/* the gauge charged, in the SNK groove */

/* groups 4 and 5: a special move and a super combo, if the character can */
#define CMD_SPECIAL( atck )	0x0400, ( atck )
#define CMD_SUPER( atck )	0x0500, ( atck )
#define SUPER_SKIP( atck )	0x0501, ( atck )	/* none: its word passed over */

/* group 6: a block, on one of the conditions below */
#define CMD_IF( cond )		0x0600, cond
#define CMD_ELSE		0x0601
#define CMD_ENDIF		0x0602

/* group 7: the second set of scripts started from this one */
#define SCRIPT_1		0x0700	/* this script kept as its first */
#define SCRIPT_1_RANDOM		0x0701	/* the same, by the chances in a table */

/* group 8: a guard, while the opponent attacks (the low byte is not read) */
#define CMD_GUARD		0x0800
#define CMD_GUARD_1		0x0801

/* group 9: the answers it may give (bits of em_eye_flag, data/emNN_answer.c), above a level of play,
   and its dodges */
#define ANSWER_ON( level, bits )	0x0900, ( level ), ( bits )
#define ANSWER_OFF( level, bits )	0x0901, ( level ), ( bits )
#define YOKE_ON			0x0902
#define YOKE_OFF		0x0903

/* group 10: a choice: the commands of the first case whose condition holds, to its break */
#define CMD_SELECT( cond )	0x0a00, cond	/* its start, with its first case */
#define CMD_CASE( cond )	0x0a01, cond
#define CMD_OTHERS		0x0a02
#define CMD_BREAK		0x0a03
#define CMD_ENDSELECT		0x0a04

/* group 11: a throw, or the attack if it does not take: the button in the high byte, 0 on the floor or 1 in the air in the low */
#define CMD_THROW( throw )	0x0b00, ( throw )

/* group 12: a script of the sub part (data/emNN_sub.c) by its number, and the return from one */
#define CMD_SUB( no )		0x0c00, ( no )
#define SUB_RETURN		0x0c01

/* the end of a script: to the second set, back to the first, or either by chance */
#define GO_ATCK			0xff00
#define GO_TAIKI		0xff01
#define GO_RANDOM		0xff02

/* the conditions of CMD_IF, by their number (em_read60_tbl), then the words each reads */
#define IS_NEAR( dist )		0, ( dist )	/* the opponent no farther than dist */
#define IS_FAR( dist )		1, ( dist )	/* no nearer */
#define IS_RANDOM		2	/* one time in two */
#define IS_GAUGE( n )		3, ( n )	/* the gauge: 48 a super combo, 96 two levels, 144 a level 3; in the SNK groove 96 is low vitality or a full gauge */
#define IS_EM_AIR		4	/* the opponent in the air */
#define IS_EM_SIT		5	/* the opponent crouching */
#define IS_EM_DOWN		6	/* the opponent down, or thrown */
#define IS_EM_SHOT		7	/* the opponent's shot out */
#define IS_EM_SHOT_FAR( dist )	8, ( dist )	/* and farther than dist */
#define IS_EM_SHOT_NEAR( dist )	9, ( dist )	/* no shot of its farther than dist */
#define IS_EM_ATCK		10	/* the opponent attacking */
#define IS_EM_JUMP_F		11	/* the opponent's jump forward */
#define IS_EM_JUMP_V		12	/* straight up */
#define IS_EM_JUMP_B		13	/* back */
#define IS_EM_CATCH		14	/* the opponent could be thrown, as EM_CATCH_WAIT's */
#define IS_LEVEL_LE( level )	15, ( level )	/* the level of play no higher than level */
#define IS_LEVEL_GE( level )	16, ( level )	/* no lower */
#define IS_NO_SHOT		17	/* no shot of its own out */
#define IS_EM_LIFE( life )	18, ( life )	/* the opponent's vitality below life */
#define IS_EM_LIFE_LOW		19	/* below its own */
#define IS_EM_RISE		20	/* the opponent rising in a jump */
#define IS_EM_FALL		21	/* falling */
#define IS_EM_LOW( y )		22, ( y )	/* the opponent no higher than y */
#define IS_EM_HIGH( y )		23, ( y )	/* no lower */
#define IS_NONE_24		24	/* never */
#define IS_NONE_25		25	/* never */
#define IS_LIFE( life )		26, ( life )	/* its own vitality below life */
#define IS_RANDOM_4		27	/* one time in four */
#define IS_EM_CHAR( no )	28, ( no )	/* the opponent the character no */
#define IS_CHAR( no )		29, ( no )	/* itself */
#define IS_HIT			30	/* its attack has hit */
#define IS_HIT_37		37	/* the same */
#define IS_NONE_38		38	/* never */
#define IS_EX			39	/* itself the EX form (ex_flag) */
#define IS_GROOVE( no )		40, ( no )	/* its groove: 0 Capcom's, 1 SNK's */
#define IS_CHANCE( n )		41, ( n )	/* n + 1 times in 32 */

#endif
