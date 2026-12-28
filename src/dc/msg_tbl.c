/* The memory card's messages, which the home menus' window shows (net_mode.c). */
#include "dc.h"

extern char **msg_tbl[MSG_MAX] ;

/* each message's lines */
#ifndef CVS1_WEST
const Sint8 msg_line_num[MSG_MAX] = {
	3, 1, 1, 2, 2, 1, 1, 2, 1, 2, 1, 2, 1, 2, 2, 3, 2, 2, 5, 5, 2, 2, 2, 1, 1, 1, 2, 2, 3,
} ;
#else
const Sint8 msg_line_num[MSG_MAX] = {
	3, 2, 1, 2, 3, 1, 1, 3, 1, 3, 1, 3, 1, 3, 3, 4, 4, 3, 5, 5, 3, 4, 3, 2, 1, 1, 2, 2, 6,
} ;
#endif
/* and its window: 0 closes by any button, 1 yes or no, 2 stays, 3 a choice of two data, 4 closes by
   itself, 5 yes or no with yes chosen */
const Sint8 msg_kind_tbl[MSG_MAX] = {
	5, 0, 1, 1, 2, 4, 0, 0, 1, 2, 0, 0, 0, 2, 2, 4, 0, 0, 3, 3, 1, 1, 1, 0, 4, 1, 0, 1, 1,
} ;

#ifndef CVS1_WEST
/* the messages */
static char *msg_mes00[3] = {
	"ネットワークに入ると、セーブしていない",
	"データが失われることがあります。",
	"セーブしますか？",
} ;
static char *msg_mes01[1] = {
	"メモリーカードがささっていません",
} ;
static char *msg_mes02[1] = {
	"セーブしますか？",
} ;
static char *msg_mes03[2] = {
	"すでにファイルが存在します",
	"上書きしますか？",
} ;
static char *msg_mes04[2] = {
	"セーブ中です・・・電源を切ったり",
	"メモリーカードを抜いたりしないでください",
} ;
static char *msg_mes05[1] = {
	"セーブしました",
} ;
static char *msg_mes06[1] = {
	"正しくセーブできませんでした",
} ;
static char *msg_mes07[2] = {
	"正しくセーブできませんでした",
	"オートセーブを解除します",
} ;
static char *msg_mes08[1] = {
	"ロードしますか？",
} ;
static char *msg_mes09[2] = {
	"ロード中です・・・電源を切ったり",
	"メモリーカードを抜いたりしないでください",
} ;
static char *msg_mes10[1] = {
	"正しくロードできませんでした",
} ;
static char *msg_mes11[2] = {
	"正しくロードできませんでした",
	"オートセーブを解除します",
} ;
static char *msg_mes12[1] = {
	"ポート　　のメモリーカードを使用します",
} ;
static char *msg_mes13[2] = {
	"オートセーブ中です…電源を切ったり",
	"メモリーカードを抜いたりしないでください",
} ;
static char *msg_mes14[2] = {
	"   ＶＳ．",
	"獲得しました",
} ;
static char *msg_mes15[3] = {
	"空きブロックが不足しています",
	"セーブ行うには９ブロックの",
	"空きがあるメモリーカードが必要です",
} ;
static char *msg_mes16[2] = {
	"ポート　　のメモリーカードが抜かれています",
	"オートセーブを解除します",
} ;
static char *msg_mes17[2] = {
	"オートセーブできませんでした",
	"オートセーブを解除します",
} ;
static char *msg_mes18[5] = {
	"セーブするファイルを選んでください",
	"　",
	"　",
	"　",
	"　",
} ;
static char *msg_mes19[5] = {
	"ロードするファイルを選んでください",
	"　",
	"　",
	"　",
	"　",
} ;
static char *msg_mes20[2] = {
	"現在作成中のカラーは破棄されますが",
	"このカラーに変更しますか？",
} ;
static char *msg_mes21[2] = {
	"現在作成中のカラーは破棄されますが",
	"キャラクター選択画面に戻りますか？",
} ;
static char *msg_mes22[2] = {
	"現在作成中のカラーは破棄されますが",
	"COLOR EDIT MODEを終了しますか？",
} ;
static char *msg_mes23[1] = {
	"システムファイルがありません",
} ;
static char *msg_mes24[1] = {
	"ロードしました",
} ;
static char *msg_mes25[1] = {
	"アップロードファイルを作成しますか？",
} ;
static char *msg_mes26[2] = {
	"作成には　ブロックの",
	"空きがあるメモリーカードが必要です。",
} ;
static char *msg_mes27[3] = {
	"システムデータをロードせずにカラーエディット",
	"するとデータが破損する場合があります。",
	"カラーエディットしますか？",
} ;

char **msg_tbl[MSG_MAX] = {
	msg_mes00, msg_mes01, msg_mes02, msg_mes03, msg_mes04, msg_mes05, msg_mes06,
	msg_mes07, msg_mes08, msg_mes09, msg_mes10, msg_mes11, msg_mes12, msg_mes13,
	msg_mes14, msg_mes15, msg_mes16, msg_mes17, msg_mes18, msg_mes19, msg_mes20,
	msg_mes21, msg_mes22, msg_mes23, msg_mes24, msg_mes25, msg_mes26, msg_mes03,
	msg_mes27,
} ;
#else
/* the messages */
static char *msg_mes00[3] = {
	"No Network Mode",
	"Why do you see this message?",
	"KOROSU!!",
} ;
static char *msg_mes01[2] = {
	"Memory Card could not be",
	"found.",
} ;
static char *msg_mes02[1] = {
	"OK to save?",
} ;
static char *msg_mes03[2] = {
	"A file already exists.",
	"OK to overwrite?",
} ;
static char *msg_mes04[3] = {
	"Now saving... Do not power",
	"down or remove the Memory",
	"Card.",
} ;
static char *msg_mes05[1] = {
	"Save complete!",
} ;
static char *msg_mes06[1] = {
	"Save canceled.",
} ;
static char *msg_mes07[3] = {
	"Save canceled. The game data",
	"will not be saved",
	"automatically.",
} ;
static char *msg_mes08[1] = {
	"OK to load?",
} ;
static char *msg_mes09[3] = {
	"Now loading... Do not power",
	"down or remove the Memory",
	"Card.",
} ;
static char *msg_mes10[1] = {
	"Load canceled.",
} ;
static char *msg_mes11[3] = {
	"Load canceled.",
	"The game data will not be",
	"saved automatically.",
} ;
static char *msg_mes12[1] = {
	"Port  , Slot   used.",
} ;
static char *msg_mes13[3] = {
	"Now saving... Do not power",
	"down or remove the Memory",
	"Card!",
} ;
static char *msg_mes14[3] = {
	"You got",
	"    \"vs.\"",
	"points!",
} ;
static char *msg_mes15[4] = {
	"Not enough free blocks to",
	"save.    blocks of free memory",
	"are required on a Memory Card",
	"to save a game data.",
} ;
static char *msg_mes16[4] = {
	"The Memory Card in Slot   of",
	"Port   has been removed.",
	"The game data will not be",
	"saved automatically.",
} ;
static char *msg_mes17[3] = {
	"Auto-save canceled.",
	"The game data will not be",
	"saved automatically.",
} ;
static char *msg_mes18[5] = {
	"Select a file to save.",
	"　",
	"　",
	"　",
	"　",
} ;
static char *msg_mes19[5] = {
	"Select a file to load.",
	"　",
	"　",
	"　",
	"　",
} ;
static char *msg_mes20[3] = {
	"OK to drop the color you are",
	"editing, and change back to",
	"this color?",
} ;
static char *msg_mes21[4] = {
	"OK to drop the color you are",
	"editing, and return back to",
	"the character selection",
	"screen?",
} ;
static char *msg_mes22[3] = {
	"OK to drop the color you are",
	"editing, and exit the Color",
	"Edit Mode?",
} ;
static char *msg_mes23[2] = {
	"The System File could not be",
	"found.",
} ;
static char *msg_mes24[1] = {
	"Load complete!",
} ;
static char *msg_mes25[1] = {
	"アップロードファイルを作成しますか？",
} ;
static char *msg_mes26[2] = {
	"作成には　ブロックの",
	"空きがあるメモリーカードが必要です。",
} ;
static char *msg_mes27[6] = {
	"WARNING: If you EDIT the color",
	"of the characters without",
	"loading the System Data first,",
	"the System Data may be fatally",
	"damaged. Okay to execute the",
	"COLOR EDIT?",
} ;

char **msg_tbl[MSG_MAX] = {
	msg_mes00, msg_mes01, msg_mes02, msg_mes03, msg_mes04, msg_mes05, msg_mes06,
	msg_mes07, msg_mes08, msg_mes09, msg_mes10, msg_mes11, msg_mes12, msg_mes13,
	msg_mes14, msg_mes15, msg_mes16, msg_mes17, msg_mes18, msg_mes19, msg_mes20,
	msg_mes21, msg_mes22, msg_mes23, msg_mes24, msg_mes25, msg_mes26, msg_mes03,
	msg_mes27,
} ;
#endif
