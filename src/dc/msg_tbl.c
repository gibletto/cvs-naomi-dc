/* The memory card's messages, which the home menus' window shows (net_mode.c). */
#include "dc.h"

extern char **msg_tbl[MSG_MAX] ;

/* each message's lines */
const Sint8 msg_line_num[MSG_MAX] = {
	3, 1, 1, 2, 2, 1, 1, 2, 1, 2, 1, 2, 1, 2, 2, 3, 2, 2, 5, 5, 2, 2, 2, 1, 1, 1, 2, 2, 3,
} ;
/* and its window: 0 closes by any button, 1 yes or no, 2 stays, 3 a choice of two data, 4 closes by
   itself, 5 yes or no with yes chosen */
const Sint8 msg_kind_tbl[MSG_MAX] = {
	5, 0, 1, 1, 2, 4, 0, 0, 1, 2, 0, 0, 0, 2, 2, 4, 0, 0, 3, 3, 1, 1, 1, 0, 4, 1, 0, 1, 1,
} ;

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
