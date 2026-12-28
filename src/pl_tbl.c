/* The fighters' files and where they go, one for each character or side (tex_load.c), and their places
   at the start of a round. */
#include "pl_work.h"
#include "chrmove.h"
#include "file_no.h"

const Uint16 pl_file_tbl[PL_MAX] = {	/* each character's file */
#ifdef TARGET_DC
	FILE_PL00PAK, FILE_PL01PAK, FILE_PL02PAK, FILE_PL03PAK, FILE_PL04PAK, FILE_PL05PAK, FILE_PL06PAK,
	FILE_PL07PAK, FILE_PL08PAK, FILE_PL09PAK, FILE_PL0APAK, FILE_PL0BPAK, FILE_PL0CPAK, FILE_PL0DPAK,
	FILE_PL0EPAK, FILE_PL0FPAK, FILE_PL10PAK, FILE_PL11PAK, FILE_PL12PAK, FILE_PL13PAK, FILE_PL14PAK,
	FILE_PL15PAK, FILE_PL16PAK, FILE_PL17PAK, FILE_PL18PAK, FILE_PL19PAK, FILE_PL1APAK, FILE_PL1BPAK,
	FILE_PL1CPAK, FILE_PL1DPAK, FILE_PL1EPAK, FILE_PL1FPAK, FILE_PL20PAK,
#ifndef CVS1
	FILE_PL21PAK, FILE_PL22PAK
#endif
#else
	3, 4, 5, 6, 7, 8, 9, 10, 11, 12,
	13, 14, 15, 16, 17, 18, 19, 20, 21, 22,
	23, 24, 25, 26, 27, 28, 29, 30, 31, 32,
	33, 34, 35,
#ifndef CVS1
	36, 37,
#endif
#endif
} ;

#ifdef TARGET_DC
const Uint16 pl_tbl_file_tbl[PL_MAX] = {	/* its animations' */
	FILE_PL00_TBL, FILE_PL01_TBL, FILE_PL02_TBL, FILE_PL03_TBL, FILE_PL04_TBL, FILE_PL05_TBL, FILE_PL06_TBL,
	FILE_PL07_TBL, FILE_PL08_TBL, FILE_PL09_TBL, FILE_PL0A_TBL, FILE_PL0B_TBL, FILE_PL0C_TBL, FILE_PL0D_TBL,
	FILE_PL0E_TBL, FILE_PL0F_TBL, FILE_PL10_TBL, FILE_PL11_TBL, FILE_PL12_TBL, FILE_PL13_TBL, FILE_PL14_TBL,
	FILE_PL15_TBL, FILE_PL16_TBL, FILE_PL17_TBL, FILE_PL18_TBL, FILE_PL19_TBL, FILE_PL1A_TBL, FILE_PL1B_TBL,
	FILE_PL1C_TBL, FILE_PL1D_TBL, FILE_PL1E_TBL, FILE_PL1F_TBL, FILE_PL20_TBL,
#ifndef CVS1
	FILE_PL21_TBL, FILE_PL22_TBL
#endif
} ;
const Uint16 pl_hit_file_tbl[PL_MAX] = {	/* its boxes' */
	FILE_PL00_HIT, FILE_PL01_HIT, FILE_PL02_HIT, FILE_PL03_HIT, FILE_PL04_HIT, FILE_PL05_HIT, FILE_PL06_HIT,
	FILE_PL07_HIT, FILE_PL08_HIT, FILE_PL09_HIT, FILE_PL0A_HIT, FILE_PL0B_HIT, FILE_PL0C_HIT, FILE_PL0D_HIT,
	FILE_PL0E_HIT, FILE_PL0F_HIT, FILE_PL10_HIT, FILE_PL11_HIT, FILE_PL12_HIT, FILE_PL13_HIT, FILE_PL14_HIT,
	FILE_PL15_HIT, FILE_PL16_HIT, FILE_PL17_HIT, FILE_PL18_HIT, FILE_PL19_HIT, FILE_PL1A_HIT, FILE_PL1B_HIT,
	FILE_PL1C_HIT, FILE_PL1D_HIT, FILE_PL1E_HIT, FILE_PL1F_HIT, FILE_PL20_HIT,
#ifndef CVS1
	FILE_PL21_HIT, FILE_PL22_HIT
#endif
} ;
const Uint16 pl_em_file_tbl[PL_MAX] = {	/* and the computer's scripts' */
	FILE_EM00_DAT, FILE_EM01_DAT, FILE_EM02_DAT, FILE_EM03_DAT, FILE_EM04_DAT, FILE_EM05_DAT, FILE_EM06_DAT,
	FILE_EM07_DAT, FILE_EM08_DAT, FILE_EM09_DAT, FILE_EM0A_DAT, FILE_EM0B_DAT, FILE_EM0C_DAT, FILE_EM0D_DAT,
	FILE_EM0E_DAT, FILE_EM0F_DAT, FILE_EM10_DAT, FILE_EM11_DAT, FILE_EM12_DAT, FILE_EM13_DAT, FILE_EM14_DAT,
	FILE_EM15_DAT, FILE_EM16_DAT, FILE_EM17_DAT, FILE_EM18_DAT, FILE_EM19_DAT, FILE_EM1A_DAT, FILE_EM1B_DAT,
	FILE_EM1C_DAT, FILE_EM1D_DAT, FILE_EM1E_DAT, FILE_EM1F_DAT, FILE_EM20_DAT,
#ifndef CVS1
	FILE_EM21_DAT, FILE_EM22_DAT
#endif
} ;
Uint8 * const pl_tbl_adrs[4] = { ( Uint8 * )0x0c750000, ( Uint8 * )0x0c8d0000, ( Uint8 * )0x0ca50000, ( Uint8 * )0x0cbd0000 } ;	/* where each side's go, two more for the next to fight */
Uint8 * const pl_hit_adrs[4] = { ( Uint8 * )0x0c760000, ( Uint8 * )0x0c8e0000, ( Uint8 * )0x0ca60000, ( Uint8 * )0x0cbe0000 } ;
Uint8 * const pl_em_adrs[4] = { ( Uint8 * )0x0c76a000, ( Uint8 * )0x0c8ea000, ( Uint8 * )0x0ca6a000, ( Uint8 * )0x0cbea000 } ;
#endif
Sint32 * const pl_ram_tbl[4] = { ( Sint32 * )0x0c600000, ( Sint32 * )0x0c780000, ( Sint32 * )0x0c900000, ( Sint32 * )0x0ca80000 } ;	/* where each side's file goes, two more for the next to fight */
const Sint8 pl_color_tbl[4] = { 0x10, 0x18, 0x20, 0x28 } ;	/* and its palette */
const Float pl_side_rate_tbl[4] = { 17.0f, 20.0f, 17.0f, 20.0f } ;	/* read by nothing now */

const XYZ pl_init_pos_tbl[2] = {
	{ SPD( -100 ), 0, 0 },
	{ SPD( 100 ), 0, VER( 0, 2 ) },
} ;
const VER( Sint32, Float ) pl_2d_pos_tbl[2][3] = {	/* places in the screen's own dots, read by nothing now */
	{ 240, 28, 100 },
	{ 400, 28, 102 },
} ;
