/* The fighters' files and where they go, one for each character or side (tex_load.c), and their places
   at the start of a round. */
#include "pl_work.h"
#include "chrmove.h"

const Uint16 pl_file_tbl[35] = {	/* each character's file */
#ifdef TARGET_DC
	73, 74, 75, 76, 77, 78, 79, 80, 81, 82,
	83, 84, 85, 86, 87, 88, 89, 90, 91, 92,
	93, 94, 95, 96, 97, 98, 99, 100, 101, 102,
	103, 104, 105, 106, 107,
#else
	3, 4, 5, 6, 7, 8, 9, 10, 11, 12,
	13, 14, 15, 16, 17, 18, 19, 20, 21, 22,
	23, 24, 25, 26, 27, 28, 29, 30, 31, 32,
	33, 34, 35, 36, 37,
#endif
} ;

#ifdef TARGET_DC
const Uint16 pl_tbl_file_tbl[35] = {	/* its animations' */
	3, 4, 5, 6, 7, 8, 9, 10, 11, 12,
	13, 14, 15, 16, 17, 18, 19, 20, 21, 22,
	23, 24, 25, 26, 27, 28, 29, 30, 31, 32,
	33, 34, 35, 36, 37,
} ;
const Uint16 pl_hit_file_tbl[35] = {	/* its boxes' */
	38, 39, 40, 41, 42, 43, 44, 45, 46, 47,
	48, 49, 50, 51, 52, 53, 54, 55, 56, 57,
	58, 59, 60, 61, 62, 63, 64, 65, 66, 67,
	68, 69, 70, 71, 72,
} ;
const Uint16 pl_em_file_tbl[35] = {	/* and the computer's scripts' */
	656, 657, 658, 659, 660, 661, 662, 663, 664, 665,
	666, 667, 668, 669, 670, 671, 672, 673, 674, 675,
	676, 677, 678, 679, 680, 681, 682, 683, 684, 685,
	686, 687, 688, 689, 690,
} ;
Uint8 * const pl_tbl_adrs[4] = { ( Uint8 * )0x0c750000, ( Uint8 * )0x0c8d0000, ( Uint8 * )0x0ca50000, ( Uint8 * )0x0cbd0000 } ;	/* where each side's go, two more for the next to fight */
Uint8 * const pl_hit_adrs[4] = { ( Uint8 * )0x0c760000, ( Uint8 * )0x0c8e0000, ( Uint8 * )0x0ca60000, ( Uint8 * )0x0cbe0000 } ;
Uint8 * const pl_em_adrs[4] = { ( Uint8 * )0x0c76a000, ( Uint8 * )0x0c8ea000, ( Uint8 * )0x0ca6a000, ( Uint8 * )0x0cbea000 } ;
#endif
Sint32 * const pl_ram_tbl[4] = { ( Sint32 * )0x0c600000, ( Sint32 * )0x0c780000, ( Sint32 * )0x0c900000, ( Sint32 * )0x0ca80000 } ;	/* where each side's file goes, two more for the next to fight */
const Sint8 pl_color_tbl[4] = { 0x10, 0x18, 0x20, 0x28 } ;	/* and its palette */
const Float pl_side_rate_tbl[4] = { 17.0f, 20.0f, 17.0f, 20.0f } ;	/* read by nothing now */

const XYZ pl_init_pos_tbl[2] = {
	{ -0x640000, 0, 0 },
	{ 0x640000, 0, 0 },
} ;
const Sint32 pl_2d_pos_tbl[2][3] = {	/* places in the screen's own dots, read by nothing now */
	{ 240, 28, 100 },
	{ 400, 28, 102 },
} ;
