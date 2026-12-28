/* The network game's windows: the menu of the way out, the messages and their answers, the pages'
   cursors and pictures, the six quick messages, a call's window, the page of a fight's result, the
   change of rank and the server's line of text. */
#include "dc.h"
#include "net_work.h"
#include "fade.h"
#include "font.h"
#include "key.h"
#include "nl.h"
#include "scene.h"
#include "shinobi.h"
#include "work.h"
#include "net_menu.h"
#include "net_sub.h"
#include "obj_uv.h"
#include "libc.h"
#include "sound.h"
#include "tex_load.h"
#include "o_sub1.h"

/* the work of a page of choices, and of a call's window */
typedef struct NET_WIN {
	Uint8	r_no[4];	/* 000: its steps */
	Sint8	timer;		/* 004 */
	Uint8	unk_005[3];
	Uint8	act;		/* 008: what its pictures are to do: 1 come in, 2 and 3 be shown or hidden, 4 flash */
	Uint8	end;		/* 009: those that have done it; a call's window: its answers are up */
	Uint8	cursor;		/* 00a: the choice under the cursor */
	Uint8	unk_00b[0x20 - 0x0b];
} NET_WIN;

/* a line of a message */
typedef struct NET_MSG {
	Uint16	col;		/* 000: its font colour */
	Float	x, y;		/* 004 */
	char	*str;		/* 00c */
	Sint16	end;		/* 010: 1 on its last line; 2 on a line drawn by hand */
} NET_MSG;

extern void check_kinsi( char *str ) ;
extern Sint32 net_call_dummy( int a, int b, int c ) ;	/* empty, 1 */
extern void net_init_dummy( void ) ;	/* empty */

extern Sint16 rank_set_tbl[] ;	/* the ranks' pictures */
extern Uint8 page_col_tbl[] ;	/* the font's colour for each of the text's */
extern NET_WIN dcon_free_w ;	/* net_task.c's 32 bytes, as this module's messages use them */
extern Sint8 HC_R_No_0, HC_R_No_1, HC_R_No_2, HC_R_No_3 ;
extern char net_tel_name[] ;	/* what the number dialled is, */
extern char net_tel_no[] ;	/* and the number */

static Uint8 nfc_unused[2] ;	/* not used */
Sint8 net_mes_ans ;	/* the message answered */
static Sint16 nfc_blink ;	/* a blink's timer */
static Uint8 net_six_col ;	/* the quick messages' grid: the cursor's column */
static Uint8 net_six_row ;	/* and row */

static NET_MSG dialog_str00[] = {	/* message 1 */
	{ 3, 236.0f, 132.0f, "ハンドルネーム", 0 },
	{ 3, 272.0f, 180.0f, "電話番号", 0 },
	{ 3, 236.0f, 228.0f, "メールアドレス", 0 },
	{ 0, 200.0f, 300.0f, "は必ず入力して下さい", 1 },
} ;
static NET_MSG dialog_str01[] = {	/* message 2 */
	{ 0, 224.0f, 132.0f, "情報を登録中です", 0 },
	{ 0, 200.0f, 180.0f, "しばらくお待ち下さい", 0 },
	{ 0, 236.0f, 252.0f, "電源を切ったり", 0 },
	{ 0, 104.0f, 276.0f, "ディスクドアを開けたりしないで下さい", 0 },
	{ 4, 128.0f, 324.0f, "スタートボタンを１秒間以上押すと", 0 },
	{ 4, 224.0f, 348.0f, "キャンセルします", 1 },
} ;
static NET_MSG dialog_str02[] = {	/* message 3 */
	{ 0, 164.0f, 156.0f, "電話番号が正しくありません", 0 },
	{ 0, 164.0f, 276.0f, "お使いの電話番号を確認して", 0 },
	{ 0, 188.0f, 300.0f, "もう一度入力して下さい", 1 },
} ;
static NET_MSG dialog_str03[] = {	/* message 4 */
	{ 2, 224.0f, 132.0f, "今月の予想料金が", 0 },
	{ 2, 140.0f, 180.0f, "設定された料金上限を超えました", 0 },
	{ 2, 152.0f, 276.0f, "ＯＰＴＩＯＮの「課金情報」で", 0 },
	{ 2, 200.0f, 300.0f, "料金を確認して下さい", 1 },
} ;
static NET_MSG dialog_str04[] = {	/* message 5 */
	{ 0, 212.0f, 132.0f, "使用している本体が", 0 },
	{ 0, 164.0f, 180.0f, "登録時のものではありません", 0 },
	{ 0, 164.0f, 276.0f, "新たに登録しなおして下さい", 1 },
} ;
static NET_MSG dialog_str05[] = {	/* message 6 */
	{ 0, 212.0f, 204.0f, "接続に成功しました", 1 },
} ;
static NET_MSG dialog_str06[] = {	/* message 7 */
	{ 0, 212.0f, 204.0f, "接続に失敗しました", 1 },
} ;
#ifdef CVS1
static NET_MSG dialog_str07[] = {	/* message 8 */
	{ 0, 176.0f, 156.0f, "ダイヤルできませんでした", 0 },
	{ 0, 200.0f, 252.0f, "モジュラーケーブルが", 0 },
	{ 0, 188.0f, 276.0f, "本体につながっているか", 0 },
	{ 0, 188.0f, 300.0f, "モデムの設定が正しいか", 0 },
	{ 0, 236.0f, 324.0f, "確認して下さい", 1 },
} ;
#else
static NET_MSG dialog_str07[] = {	/* message 8 */
	{ 0, 200.0f, 108.0f, "接続できませんでした", 0 },
	{ 0, 200.0f, 156.0f, "モジュラーケーブルが", 0 },
	{ 0, 188.0f, 180.0f, "本体につながっているか", 0 },
	{ 0, 104.0f, 204.0f, "モデムの設定が正しいか確認して下さい", 0 },
	{ 0, 140.0f, 252.0f, "また、接続先を確認してください", 0 },
	{ 0, 128.0f, 276.0f, "正しい接続先であるにもかかわらず", 0 },
	{ 0, 104.0f, 300.0f, "反応がない場合はＤＣサポートセンター", 0 },
	{ 0, 200.0f, 324.0f, "にお問い合わせ下さい", 1 },
} ;
#endif
static NET_MSG dialog_str08[] = {	/* message 9 */
	{ 0, 140.0f, 132.0f, "サーバーに接続できませんでした", 0 },
	{ 0, 212.0f, 228.0f, "パスワードが違うか", 0 },
	{ 0, 104.0f, 252.0f, "サーバーが混雑しているかもしれません", 0 },
	{ 0, 188.0f, 300.0f, "セガプロバイダーの場合", 0 },
	{ 0, 152.0f, 324.0f, "「課金情報」を確認して下さい", 1 },
} ;
static NET_MSG dialog_str09[] = {	/* message 10 */
	{ 0, 260.0f, 156.0f, "話し中です", 0 },
	{ 0, 164.0f, 252.0f, "しばらく時間をおいて下さい", 0 },
	{ 0, 188.0f, 300.0f, "モデムの設定が正しいか", 0 },
	{ 0, 236.0f, 324.0f, "確認して下さい", 1 },
} ;
static NET_MSG dialog_str10[] = {	/* message 11 */
	{ 0, 152.0f, 156.0f, "システムデータが複数あります", 0 },
	{ 0, 128.0f, 204.0f, "どのポートのデータを使用しますか？", 0 },
	{ 0, 284.0f, 290.0f, "Ａ－１", 0 },
	{ 0, 284.0f, 324.0f, "Ａ－２", 1 },
} ;
static NET_MSG dialog_str11[] = {	/* message 12 */
	{ 0, 140.0f, 132.0f, "ただいま対戦相手を捜しています", 0 },
	{ 0, 200.0f, 228.0f, "しばらくお待ち下さい", 1 },
} ;
static NET_MSG dialog_str12[] = {	/* message 13 */
	{ 0, 152.0f, 204.0f, "カプコンＩＤが間違っています", 1 },
} ;
static NET_MSG dialog_str13[] = {	/* message 14 */
	{ 0, 212.0f, 204.0f, "対戦を断られました", 1 },
} ;
static NET_MSG dialog_str14[] = {	/* message 15 */
	{ 0, 104.0f, 156.0f, "適当な対戦相手が見つかりませんでした", 0 },
	{ 0, 128.0f, 228.0f, "対戦ジャンルや選択方法を変えるか", 0 },
	{ 0, 116.0f, 300.0f, "しばらくしてから再度ためして下さい", 1 },
} ;
static NET_MSG dialog_str15[] = {	/* message 16 */
#ifdef CVS1
	{ 0, 188.0f, 156.0f, "ＫＤＤ回線で接続中です", 0 },
#else
	{ 0, 176.0f, 156.0f, "ＫＤＤＩ回線で接続中です", 0 },
#endif
	{ 0, 200.0f, 204.0f, "しばらくお待ち下さい", 0 },
	{ 0, 104.0f, 276.0f, "対戦中は電源を切ったりしないで下さい", 1 },
} ;
static NET_MSG dialog_str16[] = {	/* message 17 */
	{ 0, 128.0f, 180.0f, "回線が不安定なため切断されました", 0 },
	{ 4, 188.0f, 252.0f, "Ａボタンを押して下さい", 1 },
} ;
static NET_MSG dialog_str17[] = {	/* message 18 */
	{ 0, 140.0f, 156.0f, "対戦相手に迷惑がかかりますので", 0 },
	{ 0, 140.0f, 276.0f, "対戦中にリセットしないで下さい", 1 },
} ;
static NET_MSG dialog_str18[] = {	/* message 19 */
	{ 0, 140.0f, 156.0f, "対戦相手に迷惑がかかりますので", 0 },
	{ 0, 188.0f, 228.0f, "対戦中にディスクドアを", 0 },
	{ 0, 224.0f, 300.0f, "開かないで下さい", 1 },
} ;
static NET_MSG dialog_str19[] = {	/* message 20 */
	{ 0, 200.0f, 204.0f, "再対戦は断られました", 1 },
} ;
static NET_MSG dialog_str20[] = {	/* message 21 */
	{ 0, 164.0f, 156.0f, "カプコンＩＤ：", 0 },
	{ 0, 236.0f, 300.0f, "を登録しました", 1 },
	{ 4, 164.0f, 156.0f, "ダミー", 2 },
} ;
static NET_MSG dialog_str21[] = {	/* message 22 */
	{ 0, 164.0f, 132.0f, "カプコンＩＤ：", 0 },
	{ 0, 188.0f, 228.0f, "を登録できませんでした", 0 },
	{ 0, 152.0f, 300.0f, "これ以上ＩＤを登録できません", 0 },
	{ 0, 152.0f, 324.0f, "ＩＤの編集をおこなって下さい", 1 },
	{ 4, 164.0f, 132.0f, "ダミー", 2 },
} ;
static NET_MSG dialog_str22[] = {	/* message 23 */
	{ 0, 212.0f, 132.0f, "登録が完了しました", 0 },
	{ 0, 188.0f, 204.0f, "あなたのカプコンＩＤは", 0 },
	{ 0, 296.0f, 300.0f, "です", 1 },
	{ 4, 248.0f, 252.0f, "ダミー", 2 },
} ;
static NET_MSG dialog_str23[] = {	/* message 24 */
	{ 0, 176.0f, 132.0f, "プロバイダーＡＰに接続中", 0 },
	{ 0, 224.0f, 252.0f, "にダイヤル中です", 0 },
	{ 4, 128.0f, 300.0f, "スタートボタンを１秒間以上押すと", 0 },
	{ 4, 224.0f, 324.0f, "キャンセルします", 1 },
} ;
static NET_MSG dialog_str24[] = {	/* message 25 */
	{ 0, 140.0f, 180.0f, "登録内容を変更していいですか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str25[] = {	/* message 26 */
	{ 0, 164.0f, 228.0f, "は現在、通信対戦サーバーに", 0 },
	{ 0, 152.0f, 300.0f, "接続していないか、対戦中です", 1 },
} ;
static NET_MSG dialog_str26[] = {	/* message 27 */
	{ 0, 152.0f, 108.0f, "接続中は通信料金がかかります", 0 },
	{ 0, 104.0f, 132.0f, "なお、セガプロバイダーで０９９０から", 0 },
	{ 0, 116.0f, 156.0f, "始まる電話番号の場合、ダイヤルＱ２", 0 },
	{ 0, 140.0f, 180.0f, "として通話料の他に３分１０円の", 0 },
	{ 0, 212.0f, 204.0f, "接続料がかかります", 0 },
	{ 0, 152.0f, 228.0f, "ネットワークに接続しますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str27[] = {	/* message 28 */
	{ 0, 308.0f, 84.0f, "", 1 },
} ;
static NET_MSG dialog_str28[] = {	/* message 29 */
	{ 0, 140.0f, 156.0f, "メモリーカードをチェック中です", 0 },
	{ 0, 140.0f, 276.0f, "電源を切ったりメモリーカードを", 0 },
	{ 0, 188.0f, 300.0f, "抜いたりしないで下さい", 1 },
} ;
static NET_MSG dialog_str29[] = {	/* message 30 */
	{ 0, 152.0f, 204.0f, "正しくロードできませんでした", 1 },
} ;
static NET_MSG dialog_str30[] = {	/* message 31 */
	{ 0, 224.0f, 156.0f, "同じプレイヤーと", 0 },
	{ 0, 188.0f, 204.0f, "もう一度対戦しますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str31[] = {	/* message 32 */
	{ 0, 164.0f, 132.0f, "カプコンＩＤ：", 0 },
	{ 0, 188.0f, 228.0f, "のＩＤを登録しますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
	{ 4, 164.0f, 132.0f, "ダミー", 2 },
} ;
static NET_MSG dialog_str32[] = {	/* message 33 */
	{ 0, 224.0f, 156.0f, "ゲームに戻ります", 0 },
	{ 0, 128.0f, 204.0f, "回線を切断してもよろしいですか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str33[] = {	/* message 34 */
	{ 0, 140.0f, 156.0f, "メモリーカードをチェック中です", 0 },
	{ 0, 140.0f, 276.0f, "電源を切ったりメモリーカードを", 0 },
	{ 0, 188.0f, 300.0f, "抜いたりしないで下さい", 1 },
} ;
static NET_MSG dialog_str34[] = {	/* message 35 */
	{ 0, 152.0f, 156.0f, "正しくセーブできませんでした", 0 },
	{ 0, 164.0f, 276.0f, "登録済みのメモリーカードを", 0 },
	{ 0, 152.0f, 300.0f, "ポートＡ－１に接続して下さい", 1 },
} ;
static NET_MSG dialog_str35[] = {	/* message 36 */
	{ 0, 176.0f, 180.0f, "通信対戦を終了しますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str36[] = {	/* message 37 */
	{ 0, 188.0f, 156.0f, "モデムが見つかりません", 0 },
	{ 0, 188.0f, 276.0f, "モデムが外れていないか", 0 },
	{ 0, 236.0f, 300.0f, "確認して下さい", 1 },
} ;
static NET_MSG dialog_str37[] = {	/* message 38 */
	{ 0, 104.0f, 156.0f, "サーバーが混雑しているかもしれません", 0 },
	{ 0, 152.0f, 276.0f, "次の電話番号に電話をかけます", 1 },
} ;
static NET_MSG dialog_str38[] = {	/* message 39 */
	{ 0, 140.0f, 156.0f, "サーバーに接続できませんでした", 0 },
	{ 0, 188.0f, 228.0f, "接続先を確認して下さい", 0 },
	{ 0, 200.0f, 276.0f, "接続先が正しいときは", 0 },
	{ 0, 188.0f, 300.0f, "ＤＣサポートセンターに", 0 },
	{ 0, 212.0f, 324.0f, "お問い合わせ下さい", 1 },
} ;
static NET_MSG dialog_str39[] = {	/* message 40 */
	{ 0, 140.0f, 156.0f, "現在接続先が大変混み合っており", 0 },
	{ 0, 212.0f, 204.0f, "電話がかかりません", 0 },
	{ 0, 140.0f, 276.0f, "モデムの設定が正しいか確認して", 0 },
	{ 0, 224.0f, 300.0f, "しばらくしてから", 0 },
	{ 0, 164.0f, 324.0f, "もう一度おかけなおし下さい", 1 },
} ;
static NET_MSG dialog_str40[] = {	/* message 41 */
	{ 0, 140.0f, 156.0f, "サーバーに接続できませんでした", 0 },
	{ 0, 164.0f, 228.0f, "ログインＩＤ、パスワードが", 0 },
	{ 0, 188.0f, 252.0f, "正しいか確認して下さい", 0 },
	{ 0, 164.0f, 300.0f, "サーバーがメンテナンス中の", 0 },
	{ 0, 224.0f, 324.0f, "可能性もあります", 1 },
} ;
static NET_MSG dialog_str41[] = {	/* message 42 */
	{ 0, 164.0f, 156.0f, "一定時間入力が無かったため", 0 },
	{ 0, 212.0f, 204.0f, "回線を切断しました", 0 },
	{ 4, 188.0f, 276.0f, "Ａボタンを押して下さい", 1 },
} ;
static NET_MSG dialog_str42[] = {	/* message 43 */
	{ 0, 188.0f, 180.0f, "相手の反応がありません", 0 },
	{ 0, 116.0f, 252.0f, "何らかの原因で回線を切断されました", 1 },
} ;
static NET_MSG dialog_str43[] = {	/* message 44 */
	{ 0, 164.0f, 156.0f, "ＮＥＴファイルが登録された", 0 },
	{ 0, 224.0f, 228.0f, "メモリーカードを", 0 },
	{ 0, 152.0f, 300.0f, "ポートＡ－１に接続して下さい", 1 },
} ;
static NET_MSG dialog_str44[] = {	/* message 45 */
	{ 0, 236.0f, 156.0f, "ポートＡ－１に", 0 },
	{ 0, 176.0f, 228.0f, "６ブロック以上空きがある", 0 },
	{ 0, 140.0f, 300.0f, "メモリーカードを接続して下さい", 1 },
} ;
static NET_MSG dialog_str45[] = {	/* message 46 */
	{ 0, 116.0f, 132.0f, "登録内容を変更してよろしいですか？", 0 },
	{ 0, 128.0f, 204.0f, "ＮＥＴファイルは対応するゲームで", 0 },
	{ 0, 224.0f, 228.0f, "共通して使えます", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str46[] = {	/* message 47 */
	{ 0, 128.0f, 108.0f, "電話回線を使って情報を登録します", 0 },
	{ 0, 128.0f, 132.0f, "登録後、ネットワークに接続します", 0 },
	{ 0, 152.0f, 156.0f, "接続中は通信料金がかかります", 0 },
	{ 0, 104.0f, 180.0f, "なお、セガプロバイダーで０９９０から", 0 },
	{ 0, 116.0f, 204.0f, "始まる電話番号の場合、ダイヤルＱ２", 0 },
	{ 0, 140.0f, 228.0f, "として通話料の他に３分１０円の", 0 },
	{ 0, 104.0f, 252.0f, "接続料がかかります。よろしいですか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str47[] = {	/* message 48 */
	{ 0, 164.0f, 204.0f, "正しく登録できませんでした", 1 },
} ;
static NET_MSG dialog_str48[] = {	/* message 49 */
	{ 0, 224.0f, 132.0f, "ＮＥＴファイルに", 0 },
	{ 0, 200.0f, 180.0f, "設定を保存しています", 0 },
	{ 0, 140.0f, 276.0f, "電源を切ったりメモリーカードを", 0 },
	{ 0, 188.0f, 300.0f, "抜いたりしないで下さい", 1 },
} ;
static NET_MSG dialog_str49[] = {	/* message 50 */
	{ 0, 236.0f, 204.0f, "セーブしました", 1 },
} ;
static NET_MSG dialog_str50[] = {	/* message 51 */
	{ 0, 236.0f, 204.0f, "ロードしました", 1 },
} ;
static NET_MSG dialog_str51[] = {	/* message 52 */
	{ 0, 164.0f, 180.0f, "このモードを終了しますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str52[] = {	/* message 53 */
	{ 0, 188.0f, 204.0f, "対戦を申し込んでいます", 1 },
} ;
static NET_MSG dialog_str53[] = {	/* message 54 */
	{ 0, 212.0f, 204.0f, "接続を中断しました", 1 },
} ;
static NET_MSG dialog_str54[] = {	/* message 55 */
	{ 0, 116.0f, 132.0f, "ログインパスワードを入力して下さい", 0 },
	{ 0, 116.0f, 228.0f, "ユーザー名：                      ", 0 },
	{ 0, 116.0f, 276.0f, "パスワード：                      ", 1 },
} ;
static NET_MSG dialog_str55[] = {	/* message 56 */
	{ 4, 164.0f, 156.0f, "「通信対戦」モード終了まで", 0 },
	{ 4, 188.0f, 180.0f, "メモリーカードを絶対に", 0 },
	{ 4, 224.0f, 204.0f, "抜かないで下さい", 0 },
	{ 4, 188.0f, 276.0f, "Ａボタンを押して下さい", 1 },
} ;
static NET_MSG dialog_str56[] = {	/* message 57 */
	{ 0, 152.0f, 132.0f, "正しくロードできませんでした", 0 },
	{ 0, 176.0f, 204.0f, "通信対戦を終了しますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str57[] = {	/* message 58 */
	{ 0, 236.0f, 132.0f, "ポートＡ－１に", 0 },
	{ 0, 176.0f, 156.0f, "６ブロック以上空きがある", 0 },
	{ 0, 140.0f, 180.0f, "メモリーカードを接続して下さい", 0 },
	{ 0, 176.0f, 228.0f, "通信対戦を終了しますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str58[] = {	/* message 59 */
	{ 0, 104.0f, 132.0f, "ログインパスワードが入力されてません", 0 },
	{ 0, 176.0f, 204.0f, "通信対戦を終了しますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str59[] = {	/* message 60 */
	{ 0, 164.0f, 132.0f, "カプコンＩＤ：", 0 },
	{ 0, 140.0f, 228.0f, "のＩＤを削除してもいいですか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
	{ 4, 164.0f, 132.0f, "ダミー", 2 },
} ;
static NET_MSG dialog_str60[] = {	/* message 61 */
	{ 0, 104.0f, 132.0f, "あなたのカプコンＩＤや通信相手のＩＤ", 0 },
	{ 0, 140.0f, 180.0f, "などメモリーカードの登録情報を", 0 },
	{ 0, 140.0f, 228.0f, "全て消去してもよろしいですか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str61[] = {	/* message 62 */
	{ 0, 152.0f, 180.0f, "元のメモリーカードを接続して", 0 },
	{ 0, 188.0f, 228.0f, "Ａボタンを押して下さい", 1 },
} ;
static NET_MSG dialog_str62[] = {	/* message 63 */
	{ 0, 176.0f, 132.0f, "正しくセーブされないので", 0 },
	{ 0, 236.0f, 180.0f, "先に進めません", 0 },
	{ 0, 176.0f, 228.0f, "通信対戦を終了しますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str63[] = {	/* message 64 */
	{ 0, 152.0f, 132.0f, "元のメモリーカードがないので", 0 },
	{ 0, 236.0f, 180.0f, "接続できません", 0 },
	{ 0, 176.0f, 228.0f, "通信対戦を終了しますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str64[] = {	/* message 65 */
	{ 0, 152.0f, 132.0f, "正しくセーブできませんでした", 0 },
	{ 0, 164.0f, 180.0f, "このモードを終了しますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str65[] = {	/* message 66 */
	{ 0, 212.0f, 204.0f, "登録しませんでした", 1 },
} ;
static NET_MSG dialog_str66[] = {	/* message 67 */
	{ 0, 224.0f, 204.0f, "はビジー状態です", 0 },
	{ 0, 224.0f, 252.0f, "しばらくしてから", 0 },
	{ 0, 176.0f, 300.0f, "再度チャレンジして下さい", 1 },
} ;
static NET_MSG dialog_str67[] = {	/* message 68 */
	{ 0, 152.0f, 204.0f, "モデムからの応答がありません", 1 },
} ;
static NET_MSG dialog_str68[] = {	/* message 69 */
	{ 0, 200.0f, 108.0f, "データをロードします", 0 },
	{ 0, 140.0f, 132.0f, "メモリーカードを拡張ソケットに", 0 },
	{ 0, 248.0f, 156.0f, "入れて下さい", 0 },
	{ 4, 128.0f, 204.0f, "                      Ａ－１", 0 },
	{ 4, 128.0f, 228.0f, "                      Ａ－１か２", 0 },
	{ 0, 128.0f, 204.0f, "ＮＥＴファイル      ＝", 0 },
	{ 0, 128.0f, 228.0f, "システムファイル　　＝", 0 },
	{ 4, 236.0f, 300.0f, "準備ができたら", 0 },
	{ 4, 152.0f, 324.0f, "スタートボタンを押して下さい", 1 },
} ;
static NET_MSG dialog_str69[] = {	/* message 70 */
	{ 0, 188.0f, 132.0f, "データをロードしました", 0 },
	{ 0, 152.0f, 204.0f, "ＮＥＴファイル      ＝", 0 },
	{ 0, 152.0f, 228.0f, "システムファイル　　＝", 0 },
	{ 0, 176.0f, 324.0f, "のデータが設定されました", 1 },
} ;
static NET_MSG dialog_str70[] = {	/* message 71 */
	{ 0, 164.0f, 204.0f, "入室条件を満たしていません", 1 },
} ;
static NET_MSG dialog_str71[] = {	/* message 72 */
	{ 0, 176.0f, 204.0f, "この対戦ルームは満員です", 1 },
} ;
static NET_MSG dialog_str72[] = {	/* message 73 */
	{ 0, 140.0f, 228.0f, "サーバーに接続できませんでした", 0 },
	{ 0, 104.0f, 300.0f, "サーバーが混雑しているかもしれません", 1 },
} ;
static NET_MSG dialog_str73[] = {	/* message 74 */
	{ 0, 200.0f, 204.0f, "相手は切断されました", 1 },
} ;
static NET_MSG dialog_str74[] = {	/* message 75 */
	{ 0, 140.0f, 156.0f, "サーバーに接続できませんでした", 0 },
	{ 0, 140.0f, 252.0f, "モデムの設定が正しいか確認して", 0 },
	{ 0, 164.0f, 300.0f, "もう一度おかけなおし下さい", 1 },
} ;
static NET_MSG dialog_str75[] = {	/* message 76 */
	{ 0, 200.0f, 156.0f, "接続できませんでした", 0 },
	{ 0, 140.0f, 252.0f, "モデムの設定が正しいか確認して", 0 },
	{ 0, 164.0f, 300.0f, "もう一度おかけなおし下さい", 1 },
} ;
static NET_MSG dialog_str76[] = {	/* message 77 */
	{ 0, 152.0f, 156.0f, "システムファイルがありません", 0 },
	{ 4, 104.0f, 252.0f, "Ａ－１か２", 0 },
	{ 0, 104.0f, 252.0f, "          にシステムファイルの入った", 0 },
	{ 0, 188.0f, 276.0f, "メモリーカードを入れて", 0 },
	{ 0, 188.0f, 300.0f, "Ａボタンを押して下さい", 1 },
} ;
static NET_MSG dialog_str77[] = {	/* message 78 */
	{ 0, 140.0f, 132.0f, "現在接続先が大変混み合っており", 0 },
	{ 0, 212.0f, 156.0f, "電話がかかりません", 0 },
	{ 0, 224.0f, 204.0f, "再接続しますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str78[] = {	/* message 79 */
	{ 0, 188.0f, 180.0f, "相手の反応がありません", 0 },
	{ 0, 116.0f, 252.0f, "何らかの原因で接続できませんでした", 1 },
} ;
static NET_MSG dialog_str79[] = {	/* message 80 */
	{ 0, 140.0f, 156.0f, "サーバーに接続できませんでした", 0 },
	{ 0, 212.0f, 252.0f, "カプコンサーバーが", 0 },
	{ 0, 164.0f, 300.0f, "混雑しているかもしれません", 1 },
} ;
static NET_MSG dialog_str80[] = {	/* message 81 */
	{ 0, 152.0f, 228.0f, "カプコンサーバーに接続中です", 1 },
} ;
static NET_MSG dialog_str81[] = {	/* message 82 */
	{ 0, 200.0f, 180.0f, "回線が混雑しています", 0 },
	{ 0, 164.0f, 228.0f, "次の番号でかけ直しますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str82[] = {	/* message 83 */
	{ 0, 152.0f, 228.0f, "電話番号が登録されていません", 1 },
} ;
static NET_MSG dialog_str83[] = {	/* message 84 */
	{ 0, 152.0f, 180.0f, "前回の戦いのリプレイデータを", 0 },
	{ 0, 164.0f, 228.0f, "ファイルにセーブしますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str84[] = {	/* message 85 */
	{ 0, 188.0f, 180.0f, "セーブを終了しますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str85[] = {	/* message 86 */
	{ 0, 224.0f, 180.0f, "上書きしますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str86[] = {	/* message 87 */
	{ 0, 188.0f, 180.0f, "新規でセーブしますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str87[] = {	/* message 88 */
	{ 0, 104.0f, 132.0f, "Ａ－１にささっているメモリーカードに", 0 },
	{ 0, 140.0f, 156.0f, "ＮＥＴファイルを新規作成します", 0 },
	{ 0, 224.0f, 204.0f, "よろしいですか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str88[] = {	/* message 89 */
	{ 0, 116.0f, 228.0f, "は現在、この対戦ルームにはいません", 1 },
} ;
static NET_MSG dialog_str89[] = {	/* message 90 */
	{ 0, 200.0f, 156.0f, "回線が混雑しています", 0 },
	{ 0, 224.0f, 252.0f, "しばらくしてから", 0 },
	{ 0, 164.0f, 300.0f, "もう一度おかけなおし下さい", 1 },
} ;
static NET_MSG dialog_str90[] = {	/* message 91 */
	{ 0, 152.0f, 228.0f, "はメッセージを受け取りました", 1 },
} ;
static NET_MSG dialog_str91[] = {	/* message 92 */
	{ 0, 224.0f, 228.0f, "メッセージ送信中", 1 },
} ;
static NET_MSG dialog_str92[] = {	/* message 93 */
	{ 0, 164.0f, 132.0f, "カプコンＩＤ：", 0 },
	{ 0, 104.0f, 228.0f, "のメッセージを次回から拒否しますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
	{ 4, 164.0f, 132.0f, "ダミー", 2 },
} ;
static NET_MSG dialog_str93[] = {	/* message 94 */
	{ 0, 164.0f, 156.0f, "カプコンＩＤ：", 0 },
	{ 0, 104.0f, 300.0f, "のメッセージは次回から受け取りません", 1 },
	{ 4, 164.0f, 156.0f, "ダミー", 2 },
} ;
static NET_MSG dialog_str94[] = {	/* message 95 */
	{ 0, 188.0f, 228.0f, "相手の反応がありません", 1 },
} ;
static NET_MSG dialog_str95[] = {	/* message 96 */
	{ 0, 164.0f, 132.0f, "カプコンＩＤ：", 0 },
	{ 0, 140.0f, 228.0f, "の対戦を次回から拒否しますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
	{ 4, 164.0f, 132.0f, "ダミー", 2 },
} ;
static NET_MSG dialog_str96[] = {	/* message 97 */
	{ 0, 164.0f, 156.0f, "カプコンＩＤ：", 0 },
	{ 0, 164.0f, 300.0f, "の対戦を次回から拒否します", 1 },
	{ 4, 164.0f, 156.0f, "ダミー", 2 },
} ;
static NET_MSG dialog_str97[] = {	/* message 98 */
	{ 0, 128.0f, 228.0f, "これよりトーナメントを開始します", 1 },
} ;
static NET_MSG dialog_str98[] = {	/* message 99 */
	{ 0, 164.0f, 180.0f, "トーナメント情報取得中です", 0 },
	{ 0, 140.0f, 252.0f, "しばらくそのままでお待ち下さい", 1 },
} ;
static NET_MSG dialog_str99[] = {	/* message 100 */
	{ 0, 116.0f, 228.0f, "相手がいないため不戦勝になりました", 1 },
} ;
static NET_MSG dialog_str100[] = {	/* message 101 */
	{ 0, 224.0f, 228.0f, "対戦を開始します", 1 },
} ;
static NET_MSG dialog_str101[] = {	/* message 102 */
	{ 0, 200.0f, 228.0f, "次の対戦を開始します", 1 },
} ;
static NET_MSG dialog_str102[] = {	/* message 103 */
	{ 0, 116.0f, 180.0f, "只今、トーナメントが行われています", 0 },
	{ 0, 116.0f, 252.0f, "時間をおいて再エントリーして下さい", 1 },
} ;
static NET_MSG dialog_str103[] = {	/* message 104 */
	{ 0, 128.0f, 228.0f, "トーナメントは開催されていません", 1 },
} ;
static NET_MSG dialog_str104[] = {	/* message 105 */
	{ 0, 104.0f, 180.0f, "エントリー条件が満たされていないため", 0 },
	{ 0, 200.0f, 252.0f, "エントリーできません", 1 },
} ;
static NET_MSG dialog_str105[] = {	/* message 106 */
	{ 0, 200.0f, 228.0f, "全試合が終了しました", 1 },
} ;
static NET_MSG dialog_str106[] = {	/* message 107 */
	{ 0, 224.0f, 156.0f, "お疲れさまでした", 0 },
	{ 0, 116.0f, 252.0f, "これでトーナメントは終了いたします", 0 },
	{ 0, 152.0f, 300.0f, "またの参加をお待ちしています", 1 },
} ;
static NET_MSG dialog_str107[] = {	/* message 108 */
	{ 0, 104.0f, 180.0f, "一定時間でサーバーに戻れなかったので", 0 },
	{ 0, 224.0f, 252.0f, "失格となりました", 1 },
} ;
static NET_MSG dialog_str108[] = {	/* message 109 */
	{ 0, 188.0f, 180.0f, "参加者が足りませんので", 0 },
	{ 0, 128.0f, 252.0f, "トーナメントは不成立になりました", 1 },
} ;
static NET_MSG dialog_str109[] = {	/* message 110 */
	{ 0, 164.0f, 228.0f, "優勝者が決まりませんでした", 1 },
} ;
static NET_MSG dialog_str110[] = {	/* message 111 */
	{ 0, 188.0f, 180.0f, "登録拒否数オーバーです", 0 },
	{ 0, 140.0f, 252.0f, "これ以上、拒否者登録できません", 1 },
} ;
static NET_MSG dialog_str111[] = {	/* message 112 */
	{ 0, 152.0f, 180.0f, "ギャラリーモードで入りました", 0 },
	{ 0, 104.0f, 252.0f, "開催中のトーナメントの経過が見れます", 0 },
	{ 0, 140.0f, 276.0f, "トーナメントへの参加希望の方は", 0 },
	{ 0, 176.0f, 300.0f, "次回開催までお待ち下さい", 1 },
} ;
static NET_MSG dialog_str112[] = {	/* message 113 */
	{ 0, 116.0f, 132.0f, "トーナメントモードを退場しますか？", 0 },
	{ 0, 164.0f, 180.0f, "一度退場すると次回開催まで", 0 },
	{ 0, 200.0f, 204.0f, "入場できなくなります", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_dummy[] = {	/* message 0 */
	{ 0, 308.0f, 84.0f, "", 1 },
} ;
static NET_MSG *dialog_table[114] = {	/* the messages, by number */
	dialog_dummy, dialog_str00, dialog_str01, dialog_str02, dialog_str03,
	dialog_str04, dialog_str05, dialog_str06, dialog_str07, dialog_str08,
	dialog_str09, dialog_str10, dialog_str11, dialog_str12, dialog_str13,
	dialog_str14, dialog_str15, dialog_str16, dialog_str17, dialog_str18,
	dialog_str19, dialog_str20, dialog_str21, dialog_str22, dialog_str23,
	dialog_str24, dialog_str25, dialog_str26, dialog_str27, dialog_str28,
	dialog_str29, dialog_str30, dialog_str31, dialog_str32, dialog_str33,
	dialog_str34, dialog_str35, dialog_str36, dialog_str37, dialog_str38,
	dialog_str39, dialog_str40, dialog_str41, dialog_str42, dialog_str43,
	dialog_str44, dialog_str45, dialog_str46, dialog_str47, dialog_str48,
	dialog_str49, dialog_str50, dialog_str51, dialog_str52, dialog_str53,
	dialog_str54, dialog_str55, dialog_str56, dialog_str57, dialog_str58,
	dialog_str59, dialog_str60, dialog_str61, dialog_str62, dialog_str63,
	dialog_str64, dialog_str65, dialog_str66, dialog_str67, dialog_str68,
	dialog_str69, dialog_str70, dialog_str71, dialog_str72, dialog_str73,
	dialog_str74, dialog_str75, dialog_str76, dialog_str77, dialog_str78,
	dialog_str79, dialog_str80, dialog_str81, dialog_str82, dialog_str83,
	dialog_str84, dialog_str85, dialog_str86, dialog_str87, dialog_str88,
	dialog_str89, dialog_str90, dialog_str91, dialog_str92, dialog_str93,
	dialog_str94, dialog_str95, dialog_str96, dialog_str97, dialog_str98,
	dialog_str99, dialog_str100, dialog_str101, dialog_str102, dialog_str103,
	dialog_str104, dialog_str105, dialog_str106, dialog_str107, dialog_str108,
	dialog_str109, dialog_str110, dialog_str111, dialog_str112,
} ;
Float net_mes_pict_y[2] = { -61.0f, -95.0f } ;	/* the cursor's y on each answer to a message */
Float dialog_pos_tbl2[2] = { -110.0f, 110.0f } ;	/* its x on each choice of the search's */
Float dialog_pos_tbl3[3] = { 0.0f, -149.0f, 149.0f } ;	/* and on each choice after a game */
Float net_win_dummy_0[2] = { 128.0f, 104.0f } ;	/* not used */
Float net_sel_pos_y0[4] = { 16.0f, -34.0f, -84.0f, -134.0f } ;	/* a page's cursor's y on each choice, */
Float net_sel_pos_y1[4] = { 16.0f, -34.0f, -84.0f, -134.0f } ;	/* and on the second's */
Float mmenu_cur_pos[3] = { -164.0f, 0.0f, 164.0f } ;	/* the menu of three's choices' x */
Sint16 net_win_dummy_1[2] = { 296, 304 } ;	/* not used */
Sint8 mess_in_ok_tbl[8] = { 0, 0, 0, 0, 0, 0, -1, 0 } ;	/* the grid's places shut, two to a row */
Float mess_in_pos_tbl[16] = {	/* the cursor's place on the grid: x and y, two to a row */
	-145.0f, 75.0f, 145.0f, 75.0f,
	-145.0f, -10.0f, 145.0f, -10.0f,
	-145.0f, -95.0f, 145.0f, -95.0f,
	140.0f, -190.0f, 140.0f, -190.0f,
} ;
Float net_mess_pos_tbl[6][2] = {	/* the texts' places */
	{ 78.0f, 184.0f }, { 370.0f, 184.0f },
	{ 78.0f, 270.0f }, { 370.0f, 270.0f },
	{ 78.0f, 354.0f }, { 370.0f, 354.0f },
} ;
Float hc_pos_tbl[] = { -150.0f, -145.0f, 0.0f, -145.0f, 150.0f, -145.0f } ;	/* the cursor on each answer to a call */
Float net_result_pos[10][2][2] = {	/* the works' places on each side */
	{ { -155.0f, 70.0f }, { 155.0f, 70.0f } },	/* the records */
	{ { 0.0f, 0.0f }, { 0.0f, 0.0f } },
	{ { -80.0f, 127.0f }, { 240.0f, 127.0f } },	/* the ranks, after a game */
	{ { -80.0f, 127.0f }, { 240.0f, 127.0f } },	/* and after the match */
	{ { 151.0f, 186.0f }, { 484.0f, 186.0f } },
	{ { 0.0f, 0.0f }, { 0.0f, 0.0f } },
	{ { 57.0f, 234.0f }, { 390.0f, 234.0f } },
	{ { 0.0f, 0.0f }, { 0.0f, 0.0f } },
	{ { 45.0f, 281.0f }, { 378.0f, 281.0f } },
	{ { 0.0f, 0.0f }, { 0.0f, 0.0f } },
} ;
Float re_xy_tbl[2][10] = {	/* each side's lines, x and y: the name, this match's record, the word, the record in all */
	{ 65.0f, 152.0f, 44.0f, 182.0f, 44.0f, 220.0f, 44.0f, 250.0f, 0.0f, 0.0f },
	{ 383.0f, 152.0f, 380.0f, 182.0f, 380.0f, 220.0f, 380.0f, 250.0f, 0.0f, 0.0f },
} ;
Float re_cursor_pos_x_tbl[2][2] = { { -224.0f, -95.0f }, { 95.0f, 224.0f } } ;	/* each side's cursor on each choice */
Float win_lose_pos_tbl[2][2] = { { -160.0f, -65.0f }, { 160.0f, -65.0f } } ;	/* the marks of the winner and the loser */
#ifdef CVS1_JP
Float net_win_dummy_2[6] = { 0.0f, 0.0f, 40.0f, 10.0f, 40.0f, -10.0f } ;	/* not used */
#else
Float net_win_dummy_2[8] = { 0.0f, 1.0f, 0.0f, 0.0f, 40.0f, 10.0f, 40.0f, -10.0f } ;	/* not used */
#endif

static void tk_mmenu_mv00( PLAYER_WORK *w ) ;
static void tk_mmenu_mv01( PLAYER_WORK *w ) ;
static void tk_dialog_mv00( PLAYER_WORK *w ) ;
static void tk_dialog_mv01( PLAYER_WORK *w ) ;
static void tk_dialog_mv02( PLAYER_WORK *w ) ;
static void tk_dialog_mv03( PLAYER_WORK *w ) ;
static void tk_dialog_mv04( PLAYER_WORK *w ) ;
static void tk_page_mv( PLAYER_WORK *w ) ;
static void tk_ms_cursor( PLAYER_WORK *w ) ;
static void tk_herecome_mv( PLAYER_WORK *w ) ;
static void tk_message_mv( PLAYER_WORK *w ) ;
static void tk_page_end_mv( PLAYER_WORK *w ) ;
static void tk_progress_mv( PLAYER_WORK *w ) ;
static void tk_progress_waku( PLAYER_WORK *w ) ;
void tk_plate_re( PLAYER_WORK *w ) ;
void cm_1line_font( PLAYER_WORK *w ) ;
void font_disp_type0( PLAYER_WORK *w ) ;
void font_disp_type1( PLAYER_WORK *w ) ;
void cm_1line_icon( PLAYER_WORK *w ) ;
Sint32 icon_disp_type0( PLAYER_WORK *w ) ;
Sint32 icon_disp_type1( PLAYER_WORK *w ) ;
void cm_1line_kabe( PLAYER_WORK *w ) ;

/* empty: nothing calls it */
void tk_mmenu_dummy( void )
{
}

/* the menu of three choices dropped in from the top, one moved to, and lifted away */
static void tk_mmenu_mv00( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->pos.x = 0.0f ;
		w->pos.y = -60.0f ;
		w->pos.z = 3.0f ;
		w->spd.y = 6.0f ;
		if( COM_R_No_1 == 13 ) w->type = 2 ;
		else w->type = 0 ;
		break ;
	case 1 :
		switch( w->routine_1 ){
		case 0 :
			w->pos.y += w->spd.y ;
			if( w->pos.y >= 0.0f ){
				w->routine_1 ++ ;
				w->pos.y = 0.0f ;
			}
			else if( tk_sw_on_ck( 0x220 ) || VS_SEARCH_FLAG ){
				w->routine_1 = 3 ;
				Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
			}
			break ;
		case 1 :
			if( tk_sw_on_ck( 0x48 ) ){
				w->routine_1 ++ ;
				w->timer0 = 16 ;
				Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
				ROOM_EXIT_FLAG = w->type + 1 ;
			}
			else if( tk_sw_on_ck( 0x220 ) || VS_SEARCH_FLAG ){
				w->routine_1 = 3 ;
				Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
			}
			if( COM_R_No_1 == 13 ) w->type = 2 ;
			else tk_lever_ck( &w->type, 2, SEL_LR_STOP ) ;
			break ;
		case 2 :
			if( w->timer0 -- ) break ;
			w->routine_1 ++ ;
		case 3 :
			if( ( w->pos.y -= w->spd.y ) <= -60.0f ){
				w->routine_0 ++ ;
				w->routine_1 ++ ;
				w->pos.y = -60.0f ;
				TASK_ACT_FLAG = 0 ;
			}
		}
		break ;
	case 2 :
		tk_eff_release( w ) ;
		break ;
	}
}

/* the cursor of the menu of three, or (type 1) a choice shut on it, dropped in with the menu */
static void tk_mmenu_mv01( PLAYER_WORK *w )
{
	PLAYER_WORK *pw = w->ef_w ;

	switch( w->routine_0 ){
	case 0 :
		if( !w->type ) w->pos.x = mmenu_cur_pos[pw->type] ;
		else w->pos.x = mmenu_cur_pos[w->pl_no] ;
		w->pos.x = mmenu_cur_pos[pw->type] ;
		w->routine_0 ++ ;
		w->pos.y = -260.0f ;
		w->pos.z = 3.0f ;
		w->spd.y = 6.0f ;
		break ;
	case 1 :
		if( !w->type ) w->pos.x = mmenu_cur_pos[pw->type] ;
		else w->pos.x = mmenu_cur_pos[w->pl_no] ;
		switch( w->routine_1 ){
		case 0 :
			tk_bright_sub( w ) ;
			if( ( w->pos.y += w->spd.y ) >= -200.0f ){
				w->routine_1 ++ ;
				w->pos.y = -200.0f ;
			}
			else if( tk_sw_on_ck( 0x220 ) || VS_SEARCH_FLAG ) w->routine_1 = 3 ;
			break ;
		case 1 :
			tk_bright_sub( w ) ;
			if( tk_sw_on_ck( 0x48 ) ){
				w->routine_1 ++ ;
				w->atari_ok_bit = 0 ;
				w->damage_max = 0 ;
			}
			else if( tk_sw_on_ck( 0x220 ) || VS_SEARCH_FLAG ) w->routine_1 = 3 ;
			break ;
		case 2 :
			if( !tk_kettei_sub( w ) ) break ;
			if( !w->type ){
				w->routine_0 ++ ;
				break ;
			}
			w->routine_1 ++ ;
		case 3 :
			tk_bright_sub( w ) ;
			if( ( w->pos.y -= w->spd.y ) <= -260.0f ){
				w->routine_0 ++ ;
				w->pos.y = -260.0f ;
			}
		}
		break ;
	case 2 :
		tk_eff_release( w ) ;
		break ;
	}
}

/* the menu of three set going, its shut choices by the screen it is called from */
void tk_taskbar_disp( void )
{
	PLAYER_WORK *w ;
	PLAYER_WORK *ew ;
	Uint8 kind ;
	int i ;

	TASK_ACT_FLAG = -1 ;
	ROOM_EXIT_FLAG = 0 ;
	w = tk_eff_set( 11, tk_mmenu_mv00 ) ;
	ew = tk_eff_set( 27, tk_mmenu_mv01 ) ;
	ew->ef_w = w ;
	ew->type = 0 ;
	if( COM_R_No_1 == 13 ) kind = 6 ;
	else kind = 0 ;
	for( i = 0 ; i < 3 ; i ++ ){
		if( 4 >> i & kind ){
			ew = tk_eff_set( 28, tk_mmenu_mv01 ) ;
			ew->ef_w = w ;
			ew->type = 1 ;
			ew->pl_no = i ;
		}
	}
}

/* a message window, message no */
void tk_disp_dialog( Sint8 no )
{
	PLAYER_WORK *w ;

	net_mes_ans = -1 ;
	dialog_act = 1 ;
	w = tk_eff_set( 8, tk_dialog_mv00 ) ;
	w->pl_no = no ;
}

/* the same, with a cursor on the answer *p */
void tk_disp_dialog2( Sint8 no, Sint8 *p )
{
	PLAYER_WORK *w ;

	net_mes_ans = -1 ;
	dialog_act = 1 ;
	w = tk_eff_set( 8, tk_dialog_mv00 ) ;
	w->pl_no = no ;
	w = tk_eff_set( 26, tk_dialog_mv01 ) ;
	w->pl_no = no ;
	w->ef_w = ( PLAYER_WORK * )p ;
}

/* the search for a rival, with a cursor on the choice *p */
void tk_disp_dialog_matching( Sint8 *p )
{
	PLAYER_WORK *w ;

	net_mes_ans = -1 ;
	dialog_act = 1 ;
	w = tk_eff_set( 55, tk_dialog_mv02 ) ;
	w->ef_w = ( PLAYER_WORK * )p ;
	w = tk_eff_set( 27, tk_dialog_mv03 ) ;
	w->ef_w = ( PLAYER_WORK * )p ;
}

/* a message window, with three numbers for its message */
void net_mes_set_num( Sint8 no, Uint8 a, Uint8 b, Uint8 c )
{
	PLAYER_WORK *w ;

	net_mes_ans = -1 ;
	dialog_act = 1 ;
	w = tk_eff_set( 8, tk_dialog_mv00 ) ;
	w->pl_no = no ;
	w->muteki_flag = a ;	/* the numbers are kept in fields a window has no use for */
	w->muteki_timer = b ;
	w->atck_level = c ;
}

/* a message window for riv, with a cursor on the answer *p */
void tk_erase_ID_dialog( Sint8 no, Sint8 *p, NET_RIVAL *riv )
{
	PLAYER_WORK *w ;

	net_mes_ans = -1 ;
	dialog_act = 1 ;
	w = tk_eff_set( 8, tk_dialog_mv00 ) ;
	w->pl_no = no ;
	w->ef_w = ( PLAYER_WORK * )riv ;
	w = tk_eff_set( 26, tk_dialog_mv01 ) ;
	w->pl_no = no ;
	w->ef_w = ( PLAYER_WORK * )p ;
}

/* the choice after a game put up */
void tk_disp_dialog5( Sint8 *p )
{
	PLAYER_WORK *w ;

	net_mes_ans = -1 ;
	dialog_act = 1 ;
	tk_bg_set() ;
	w = tk_eff_set( 65, tk_page_mv ) ;
	w->ef_w = ( PLAYER_WORK * )p ;
	w->pl_no = 3 ;
	w = tk_eff_set( 27, tk_dialog_mv04 ) ;
	w->ef_w = ( PLAYER_WORK * )p ;
}

/* a call's window put up once a page has gone: nothing calls it */
void tk_page_end_set( NET_WIN *win )
{
	PLAYER_WORK *w ;

	w = tk_eff_set( 98, tk_page_end_mv ) ;
	w->ef_w = ( PLAYER_WORK * )win ;
}

/* the bar of *p percent put up */
void tk_progress_set( Uint8 *p )
{
	PLAYER_WORK *w ;

	w = tk_eff_set( 41, tk_progress_waku ) ;
	w->ef_w = ( PLAYER_WORK * )p ;
	w = tk_eff_set( 40, tk_progress_mv ) ;
	w->ef_w = ( PLAYER_WORK * )p ;
	w->draw_type |= OBJ_SCALE ;
	w->scale.x = 0.0f ;
	w->scale.y = w->scale.z = 1.0f ;
	w->pos.x = -120.0f ;
}

/* the answer to the message windows */
void tk_erase_dialog( int no )
{
	net_mes_ans = no ;
}

/* a message window: opened, its message drawn, and shut once its answer comes */
static void tk_dialog_mv00( PLAYER_WORK *w )
{
	NET_MSG *msg ;
	NET_RIVAL *riv ;
	NET_ENTRY *ent ;
	char str[80] ;		/* a line put together: an id or a name, full-width */
	char name[40] ;	/* a tournament player's id, full-width */
	Uint8 len ;
	char *zen ;		/* the line, or a title */
	char *id ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->pos.z = 2.0f ;
		w->draw_type |= OBJ_SCALE | OBJ_TRNSL ;
		w->scale.x = w->scale.y = 0.02f ;
		w->scale.z = 1.0f ;
		w->col.a = 0.9f ;
		w->timer0 = 16 ;
	case 1 :
		w->timer0 -- ;
		w->scale.x = nlCos( w->timer0 * 0x400 ) ;
		if( w->timer0 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 16 ;
	case 2 :
		w->timer0 -- ;
		w->scale.y = nlCos( w->timer0 * 0x400 ) ;
		if( w->timer0 ) break ;
		w->routine_0 ++ ;
		w->draw_type &= ~OBJ_SCALE ;
		nfc_blink = 63 ;
	case 3 :
		if( net_mes_ans == w->pl_no ){
			w->routine_0 = 4 ;
			w->routine_1 = 0 ;
		}
		w->timer0 ++ ;
		w->col.a = 0.9f + 0.05f * nlSin( w->timer0 * 0x400 ) ;
		msg = dialog_table[w->pl_no] ;
		if( w->pl_no == 81 ){
			if( !nfc_blink -- ) nfc_blink = 63 ;
			if( nfc_blink & 0x20 ){
				while( !msg->end ){
					font_col_set( msg->col ) ;
					font_puts( msg->x, msg->y, 2.0f, msg->str ) ;
					msg ++ ;
				}
				font_col_set( msg->col ) ;
				font_puts( msg->x, msg->y, 2.0f, msg->str ) ;
			}
		}
		else {
			while( !msg->end ){
				font_col_set( msg->col ) ;
				font_puts( msg->x, msg->y, 2.0f, msg->str ) ;
				msg ++ ;
			}
			font_col_set( msg->col ) ;
			font_puts( msg->x, msg->y, 2.0f, msg->str ) ;
		}
		switch( zen = str, w->pl_no ){
		case 23 :
			msg ++ ;
			font_str_zen( net_my_id, zen ) ;
			font_col_set( msg->col ) ;
			font_puts( msg->x, msg->y, 2.0f, zen ) ;
			break ;
		case 24 :
			font_col_set( 3 ) ;
			if( !nfc_blink -- ) nfc_blink = 63 ;
			strcpy( name, net_tel_no ) ;
			font_str_zen( name, str ) ;
			len = strlen( name ) ;
			if( nfc_blink & 0x20 ) font_puts( ( Float )( 320 - len * 24 / 2 ), 180.0f, 2.0f, str ) ;
			strcpy( name, net_tel_name ) ;
			font_str_zen( name, str ) ;
			len = strlen( name ) ;
			if( nfc_blink & 0x20 ) font_puts( ( Float )( 320 - len * 24 / 2 ), 204.0f, 2.0f, str ) ;
			break ;
		case 26 :
		case 89 :
		case 67 :
		case 91 :
			font_str_zen( SEARCH_ID, zen ) ;
			font_col_set( 4 ) ;
			font_puts( 248.0f, 156.0f, 2.0f, zen ) ;
			break ;
		case 55 :
			if( !( net_isp->flag & 1 ) ) strcpy( str, net_isp->set_0.id ) ;
			else strcpy( str, net_isp->set_1.id ) ;
			len = strlen( str ) ;
			if( len <= 20 ){
				font_col_set( 0 ) ;
				font_puts( 262.0f, 228.0f, 2.0f, str ) ;
			}
			else {
				str[20] = 0 ;
				font_col_set( 0 ) ;
				font_puts( 262.0f, 228.0f, 2.0f, str ) ;
				font_puts( 502.0f, 228.0f, 2.0f, "…" ) ;
			}
			break ;
		case 60 :
			msg ++ ;
			riv = ( NET_RIVAL * )w->ef_w ;
			font_str_zen( riv->id, zen ) ;
			font_col_set( msg->col ) ;
			font_puts( msg->x + 168.0f, msg->y, 2.0f, zen ) ;
			len = strlen( riv->handle ) ;
			font_col_set( 4 ) ;
			font_puts( ( Float )( 320 - len * 24 / 2 / 2 ) - 24.0f, 180.0f, 2.0f, riv->handle ) ;
			font_col_set( 0 ) ;
			font_puts( ( Float )( ( len / 2 - 1 ) * 24 ) + ( Float )( 320 - len * 24 / 2 / 2 ), 180.0f, 2.0f, "さん" ) ;
			break ;
		case 32 :
		case 22 :
			msg ++ ;
			font_str_zen( net_riv_id, zen ) ;
			font_col_set( msg->col ) ;
			font_puts( msg->x + 168.0f, msg->y, 2.0f, zen ) ;
			len = strlen( net_riv_handle ) ;
			font_col_set( 4 ) ;
			font_puts( ( Float )( 320 - len * 24 / 2 / 2 ) - 24.0f, 180.0f, 2.0f, net_riv_handle ) ;
			font_col_set( 0 ) ;
			font_puts( ( Float )( ( len / 2 - 1 ) * 24 ) + ( Float )( 320 - len * 24 / 2 / 2 ), 180.0f, 2.0f, "さん" ) ;
			break ;
		case 21 :
			msg ++ ;
			font_str_zen( net_riv_id, zen ) ;
			font_col_set( msg->col ) ;
			font_puts( msg->x + 168.0f, msg->y, 2.0f, zen ) ;
			len = strlen( net_riv_handle ) ;
			font_col_set( 4 ) ;
			font_puts( ( Float )( 320 - len * 24 / 2 / 2 ) - 24.0f, msg->y + 72.0f, 2.0f, net_riv_handle ) ;
			font_col_set( 0 ) ;
			font_puts( ( Float )( ( len / 2 - 1 ) * 24 ) + ( Float )( 320 - len * 24 / 2 / 2 ), msg->y + 72.0f, 2.0f, "さん" ) ;
			break ;
		case 93 :
		case 96 :
			msg ++ ;
			font_str_zen( net_riv_id, zen ) ;
			font_col_set( msg->col ) ;
			font_puts( msg->x + 168.0f, msg->y, 2.0f, zen ) ;
			len = strlen( net_riv_handle ) ;
			font_col_set( 4 ) ;
			font_puts( ( Float )( 320 - len * 24 / 2 / 2 ) - 24.0f, msg->y + 48.0f, 2.0f, net_riv_handle ) ;
			font_col_set( 0 ) ;
			font_puts( ( Float )( ( len / 2 - 1 ) * 24 ) + ( Float )( 320 - len * 24 / 2 / 2 ), msg->y + 48.0f, 2.0f, "さん" ) ;
			break ;
		case 94 :
		case 97 :
			msg ++ ;
			font_str_zen( net_riv_id, zen ) ;
			font_col_set( msg->col ) ;
			font_puts( msg->x + 168.0f, msg->y, 2.0f, zen ) ;
			len = strlen( net_riv_handle ) ;
			if( 0 ) strlen( name ) ;	/* makes no code: one more use of name, for its register */
			font_col_set( 4 ) ;
			font_puts( ( Float )( 320 - len * 24 / 2 / 2 ) - 24.0f, msg->y + 72.0f, 2.0f, net_riv_handle ) ;
			font_col_set( 0 ) ;
			font_puts( ( Float )( ( len / 2 - 1 ) * 24 ) + ( Float )( 320 - len * 24 / 2 / 2 ), msg->y + 72.0f, 2.0f, "さん" ) ;
			break ;
		case 70 :
			font_col_set( 4 ) ;
			switch( w->muteki_flag ){
			case 0 :
				font_puts( 416.0f, 204.0f, 2.0f, "なし" ) ;
				break ;
			default :
				font_puts( 416.0f, 204.0f, 2.0f, "Ａ－１" ) ;
				break ;
			}
			switch( w->muteki_timer ){
			case 0 :
				font_puts( 416.0f, 228.0f, 2.0f, "Ａ－１" ) ;
				break ;
			default :
				font_puts( 416.0f, 228.0f, 2.0f, "Ａ－２" ) ;
				break ;
			}
			break ;
		case 28 :
			nfc_blink -- ;
			if( nfc_blink & 2 ) font_col_set( 2 ) ;
			else font_col_set( 4 ) ;
			font_puts( 140.0f, 94.0f, 2.0f, "Ｃｏｎｇｒａｔｕｌａｔｉｏｎ！" ) ;
			font_col_set( 0 ) ;
			font_puts( ( Float )( 320 - strlen( net_tour_text ) * 24 / 2 / 2 ), 138.0f, 2.0f, ( char * )net_tour_text ) ;
			font_zoom_set( 1.0f, 1.0f ) ;
			font_col_set( 25 ) ;
			font_puts( 300.8f, 178.0f, 2.0f, "優勝" ) ;
			font_zoom_set( 0.8f, 0.8f ) ;
			font_col_set( 3 ) ;
			font_puts( 291.2f, 310.0f, 2.0f, "準優勝" ) ;
			font_col_set( 0 ) ;
			if( net_tour_top[0].block && net_tour_top[0].place ){
				ent = &net_tour_entry[net_tour_top[0].block - 1][net_tour_top[0].place - 1] ;
				font_zoom_set( 2.0f, 2.0f ) ;
				strcpy( str, ent->handle ) ;
				zen = str ;
				font_puts( -( ( Float )strlen( zen ) * 24.0f * 2.0f / 2.0f / 2.0f ) + 320.0f, 208.0f, 2.0f, zen ) ;
				font_zoom_set( 1.5f, 1.5f ) ;
				memcpy( zen, ent->id, 6 ) ;
				str[6] = 0 ;
				font_str_zen( zen, id = name ) ;
				sprintf( zen, "（%s）", id ) ;
				font_puts( 176.0f, 258.0f, 2.0f, zen ) ;
			}
			if( net_tour_top[1].block && net_tour_top[1].place ){
				ent = &net_tour_entry[net_tour_top[1].block - 1][net_tour_top[1].place - 1] ;
				font_zoom_set( 1.2f, 1.2f ) ;
				strcpy( str, ent->handle ) ;
				zen = str ;
				font_puts( -( ( Float )strlen( zen ) * 24.0f * 1.2f / 2.0f / 2.0f ) + 320.0f, 335.0f, 2.0f, zen ) ;
				font_zoom_set( 0.8f, 0.8f ) ;
				memcpy( zen, ent->id, 6 ) ;
				str[6] = 0 ;
				font_str_zen( zen, id = name ) ;
				sprintf( zen, "（%s）", id ) ;
				font_puts( 243.2f, 365.0f, 2.0f, zen ) ;
			}
			font_zoom_set( 1.0f, 1.0f ) ;
			break ;
		}
		break ;
	case 4 :
		switch( w->routine_1 ){
		case 0 :
			w->routine_1 ++ ;
			w->draw_type &= ~OBJ_TRNSL ;
			w->draw_type |= OBJ_SCALE ;
			w->scale.x = w->scale.y = 1.0f ;
			w->timer0 = 12 ;
		case 1 :
			w->timer0 -- ;
			w->scale.x = 1.0f + 0.7f * nlCos( w->timer0 * 0x555 ) ;
			w->scale.y = 1.0f - nlCos( w->timer0 * 0x555 ) ;
			if( w->timer0 ) break ;
			w->disp_flag = 0 ;
			w->routine_1 ++ ;
			if( net_mes_ans != -1 ) dialog_act = 0 ;
			tk_eff_release( w ) ;
			break ;
		}
		break ;
	}
}

/* the cursor on a message's answers */
static void tk_dialog_mv01( PLAYER_WORK *w )
{
	Uint8 *no = ( Uint8 * )w->ef_w ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
		w->draw_type |= OBJ_SCALE | OBJ_FADE_COL ;
		w->col.r = w->col.g = w->col.b = 0.2f ;
		w->scale.x = 1.0f ;
		w->scale.y = 0.7f ;
		w->scale.z = 1.0f ;
		w->pos.x = 0.0f ;
		w->pos.y = net_mes_pict_y[*no] ;
		w->pos.z = 7.0f ;
		w->timer0 = 32 ;
		break ;
	case 1 :
		if( -- w->timer0 ) break ;
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		break ;
	case 2 :
		w->pos.y = net_mes_pict_y[*no] ;
		w->col.r = w->col.g = w->col.b = 0.2f + 0.2f * nlSin( ++ w->timer0 * 0x800 ) ;
		if( tk_sw_on_ck( 0x48 ) ){
			w->routine_0 ++ ;
			w->atari_ok_bit = 0 ;
			w->damage_max = 0 ;
		}
		if( net_mes_ans == w->pl_no ) tk_eff_release( w ) ;
		break ;
	case 3 :
		if( tk_kettei_sub( w ) ) w->routine_0 ++ ;
	default :
		tk_kettei_sub( w ) ;
		if( net_mes_ans == w->pl_no ) tk_eff_release( w ) ;
		break ;
	}
}

/* the search's window */
static void tk_dialog_mv02( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
		w->pos.x = 0.0f ;
		w->pos.y = 0.0f ;
		w->pos.z = 7.0f ;
		w->timer0 = 32 ;
	case 1 :
		if( -- w->timer0 ) break ;
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
	case 2 :
		if( net_mes_ans == 12 ) tk_eff_release( w ) ;
		break ;
	}
}

/* the cursor on the choice to stop the search */
static void tk_dialog_mv03( PLAYER_WORK *w )
{
	Uint8 *no = ( Uint8 * )w->ef_w ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
		w->draw_type |= OBJ_SCALE ;
		w->scale.x = 1.3f ;
		w->scale.y = 1.0f ;
		w->scale.z = 1.0f ;
		w->pos.x = dialog_pos_tbl2[*no] ;
		w->pos.y = -130.0f ;
		w->pos.z = 7.0f ;
		w->timer0 = 32 ;
	case 1 :
		if( -- w->timer0 ) break ;
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
	case 2 :
		if( net_mes_ans == 12 ){
			tk_eff_release( w ) ;
			return ;
		}
		w->pos.x = dialog_pos_tbl2[*no] ;
		tk_bright_sub( w ) ;
		if( Wait_cancel_flag ){
			w->routine_0 ++ ;
			w->atari_ok_bit = 0 ;
			w->damage_max = 0 ;
		}
		break ;
	case 3 :
		tk_kettei_sub( w ) ;
		if( Wait_cancel_flag == 0 ){
			w->routine_0 -- ;
			w->atari_ok_bit = 0 ;
			break ;
		}
		if( Wait_cancel_flag != 2 ) break ;
		w->routine_0 ++ ;
	default :
		tk_kettei_sub( w ) ;
		if( net_mes_ans == w->pl_no ){
			tk_eff_release( w ) ;
			return ;
		}
	}
	w->atck_level = *no ;
}

/* the cursor on the choice after a game, and the seconds left to choose */
static void tk_dialog_mv04( PLAYER_WORK *w )
{
	Uint8 *no = ( Uint8 * )w->ef_w ;
	char zen[8] ;
	char str[8] ;
	Sint16 t ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->draw_type |= OBJ_FADE_COL ;
		w->scale.x = 1.3f ;
		w->scale.y = 1.0f ;
		w->scale.z = 1.0f ;
		w->col.r = w->col.g = w->col.b = 0.2f ;
		w->pos.x = dialog_pos_tbl3[*no] ;
		w->pos.x = 0.0f ;
		w->pos.y = -6.0f ;
		w->damage_max = 0 ;
		w->atari_ok_bit = 0 ;
	case 1 :
		w->routine_0 ++ ;
	case 2 :
		w->pos.x = dialog_pos_tbl3[*no] ;
		tk_bright_sub( w ) ;
		if( PS_shot_flag ){
			w->routine_0 ++ ;
			w->atari_ok_bit = 0 ;
			w->damage_max = 0 ;
		}
		break ;
	case 3 :
		if( tk_kettei_sub( w ) ) w->routine_0 ++ ;
		if( net_mes_ans != w->pl_no ) break ;
		tk_eff_release( w ) ;
		return ;
	default :
		tk_kettei_sub( w ) ;
		if( net_mes_ans != w->pl_no ) break ;
		tk_eff_release( w ) ;
		return ;
	}
	w->atck_level = *no ;
	if( w->pl_no == 0 && w->routine_0 < 3 ){
		t = dcon_tk_w.timer[0] ;
		if( t < 0 ) t = 0 ;
		font_col_set( 4 ) ;
		sprintf( &str[0], "%2d", ( Uint16 )( t / 60 ) ) ;
		font_str_zen( &str[0], &zen[0] ) ;
		font_puts( 288.0f, 164.0f, 2.0f, &zen[0] ) ;
	}
}

/* the note that the match can be saved */
void tk_disp_user03( PLAYER_WORK *w )
{
	NOT_CVS_JP( char str[64] ; )	/* not used */

	font_col_set( 0 ) ;
	font_puts( 30.0f, 402.0f, 2.0f, "「対戦終了」で今の試合データがセーブ可能！！" ) ;
}

/* the first page of choices put up, its cursor by *p */
void net_sel_set_0( Uint8 *p )
{
	PLAYER_WORK *w ;

	w = tk_eff_set( 13, tk_page_mv ) ;
	w->pl_no = 3 ;
	w = tk_eff_set( 26, tk_page_mv ) ;
	w->pl_no = 4 ;
	w->ef_w = ( PLAYER_WORK * )p ;
	switch( net_line_kind ){
	case 0 :
	case 2 :
		w = tk_eff_set( 24, tk_page_mv ) ;
		w->pl_no = 3 ;
		w->pos.x = 0.0f ;
		w->pos.y = -34.0f ;
		break ;
	}
	tk_bg_set() ;
}

/* the second */
void net_sel_set_1( Uint8 *p )
{
	PLAYER_WORK *w ;

	w = tk_eff_set( 16, tk_page_mv ) ;
	w->pl_no = 3 ;
	w = tk_eff_set( 26, tk_page_mv ) ;
	w->pl_no = 5 ;
	w->ef_w = ( PLAYER_WORK * )p ;
	switch( net_line_kind ){
	case 0 :
		w = tk_eff_set( 24, tk_page_mv ) ;
		w->pl_no = 3 ;
		w->pos.x = 0.0f ;
		w->pos.y = -84.0f ;
		w = tk_eff_set( 24, tk_page_mv ) ;
		w->pl_no = 3 ;
		w->pos.x = 0.0f ;
		w->pos.y = -34.0f ;
	}
	tk_bg_set() ;
}

/* the quick messages */
static void net_six_disp( void )
{
	Float *p ;
	int i ;

	font_col_set( 1 ) ;
	p = net_mess_pos_tbl[0] ;
	for( i = 0 ; i < 6 ; i ++ ){
		font_puts( p[0], p[1], 857.0f, net_six_texts[i] ) ;
		p = p + 2 ;
	}
}

/* the six quick messages typed: 1 when kept, 2 when backed out of, 0 until then */
Sint16 nwSetMenu_BalloonMessage( NET_WIN *file )
{
	PLAYER_WORK *w ;
	Sint32 ret ;

	switch( file->r_no[0] ){
	case 0 :
		file->r_no[1] ++ ;
		file->timer = 20 ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
		tk_bg_set() ;
		file->r_no[0] ++ ;
		file->r_no[1] = 0 ;
		net_six_col = net_six_row = file->act = 0 ;
		w = tk_eff_set( 20, tk_page_mv ) ;
		w->pl_no = 3 ;
		w->ef_w = ( PLAYER_WORK * )file ;
		w = tk_eff_set( 26, tk_page_mv ) ;
		w->pl_no = 6 ;
		w->ef_w = ( PLAYER_WORK * )file ;
	case 1 :
		switch( file->r_no[1] ){
		case 0 :
			if( -- file->timer ) break ;
			file->r_no[1] ++ ;
			file->r_no[2] = file->r_no[3] = 0 ;
		case 1 :
			tk_lever_ck_tou( &net_six_col, &net_six_row, 2, 4, mess_in_ok_tbl ) ;
			if( tk_sw_on_ck( 0x48 ) || net_kbd.key == PDD_KEYUS_RETURN ){
				Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
				if( net_six_row == 3 ){
					file->r_no[0] ++ ;
					file->r_no[1] = 0 ;
				}
				else {
					file->act = 1 ;
					file->r_no[1] = 2 ;
					file->r_no[2] = 0 ;
				}
			}
			else if( tk_sw_on_ck( 0x20 ) ){
				Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
				file->r_no[0] = 3 ;
				file->r_no[1] = 0 ;
			}
			break ;
		case 2 :
			switch( file->r_no[2] ){
			case 0 :
				kb_input_init( 0, 0, ( char * )net_six_texts[net_six_row * 2 + net_six_col], 16, 3 ) ;
				kb_input_sub() ;
				file->r_no[2] = 1 ;
				break ;
			case 1 :
				if( ( ret = kb_input_sub() ) == 1 ){
					check_kinsi( net_six_texts[net_six_row * 2 + net_six_col] ) ;
					file->r_no[1] = 1 ;
					file->r_no[2] = 0 ;
				}
				else if( ret == -1 ){
					file->r_no[1] = 1 ;
					file->r_no[2] = 0 ;
				}
				break ;
			}
			break ;
		}
		break ;
	case 2 :
		switch( file->r_no[1] ){
		case 0 :
			file->r_no[1] ++ ;
			dcon_tk_w.timer[0] = 20 ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			break ;
		case 1 :
			if( -- dcon_tk_w.timer[0] > 0 ) break ;
			file->r_no[1] ++ ;
		default :
			return 1 ;
		}
		break ;
	case 3 :
		switch( file->r_no[1] ){
		case 0 :
			file->timer = 20 ;
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			file->r_no[1] = 1 ;
			break ;
		case 1 :
			if( -- file->timer ) break ;
			file->r_no[1] = 2 ;
			Dcon_Work_Init() ;
		case 2 :
			return 2 ;
		}
		break ;
	}
	net_six_disp() ;
	return 0 ;
}

/* the page before the network game, going on or out: 1 on, 2 out, 0 until then */
Sint16 net_start_sel( NET_WIN *file )
{
	PLAYER_WORK *w ;

	switch( file->r_no[0] ){
	case 0 :
		if( !file->r_no[1] ){
			file->r_no[1] ++ ;
			file->timer = 20 ;
			screen_fade_set( -1, 20, SCREEN_FADE_IN ) ;
			tk_bg_set() ;
		}
		if( -- file->timer ) break ;
		file->r_no[0] ++ ;
		file->r_no[1] = 0 ;
		break ;
	case 1 :
		switch( file->r_no[1] ){
		case 0 :
			file->r_no[1] ++ ;
			file->cursor = 1 ;
			w = tk_eff_set( 11, tk_page_mv ) ;
			w->pl_no = 0 ;
			w->ef_w = ( PLAYER_WORK * )file ;
			w = tk_eff_set( 12, tk_page_mv ) ;
			w->pl_no = 1 ;
			w->ef_w = ( PLAYER_WORK * )file ;
			w = tk_eff_set( 26, tk_page_mv ) ;
			w->pl_no = 2 ;
			w->ef_w = ( PLAYER_WORK * )file ;
			file->act = 1 ;
			file->end = 0 ;
			break ;
		case 1 :
			if( file->end == 3 ){
				file->r_no[1] ++ ;
				file->act = 0 ;
			}
			break ;
		case 2 :
			if( tk_sw_on_ck( KEY_DOWN ) ){
				file->r_no[1] ++ ;
				file->act = 2 ;
				file->end = 0 ;
				Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
			}
			else if( tk_sw_on_ck( 0x20 ) ){
				file->r_no[0] ++ ;
				file->end = 1 ;
				file->cursor = 1 ;
				Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
			}
			break ;
		case 3 :
			if( file->end == 3 ){
				file->r_no[1] ++ ;
				file->act = 0 ;
			}
			break ;
		case 4 :
			if( tk_sw_on_ck( KEY_UP ) ){
				file->r_no[1] = 1 ;
				file->act = 3 ;
				file->end = 0 ;
				Sound_Heart_SYSTEM( 0, SYS_SE_CURSOR ) ;
			}
			else if( tk_sw_on_ck( 0x20 ) ){
				file->r_no[1] = 1 ;
				file->act = 3 ;
				file->end = 0 ;
				Sound_Heart_SYSTEM( 0, SYS_SE_CANCEL ) ;
			}
			else if( tk_sw_on_ck( 0x48 ) ){
				file->r_no[0] ++ ;
				file->act = 4 ;
				file->end = 0 ;
				Sound_Heart_SYSTEM( 0, SYS_SE_DECIDE ) ;
			}
			else tk_lever_ck( &file->cursor, 1, SEL_LR_STOP ) ;
			break ;
		}
		break ;
	case 2 :
		if( !file->end ) break ;
		file->r_no[0] ++ ;
		file->r_no[1] = 0 ;
	case 3 :
		switch( file->r_no[1] ){
		case 0 :
			file->r_no[1] ++ ;
			if( !file->cursor ) screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			else screen_fade_set( -1, 20, SCREEN_FADE_OUT ) ;
			file->timer = 20 ;
		case 1 :
			if( -- file->timer ) break ;
			file->r_no[1] ++ ;
		case 2 :
			return file->cursor + 1 ;
		}
		break ;
	}
	return 0 ;
}

/* a page's works, by number: 0 to 2 the page before the network game's two halves and its cursor, 3 a
   still picture, 4 and 5 the pages of choices' cursors, 6 the quick messages' */
static void tk_page_mv( PLAYER_WORK *w )
{
	NET_WIN *file = ( NET_WIN * )w->ef_w ;
	Uint8 *no ;

	switch( w->pl_no ){
	case 0 :
		switch( w->routine_0 ){
		case 0 :
			w->routine_0 ++ ;
			w->pos.y = -400.0f ;
			w->pos.z = 0.0f ;
			w->pos.x = 0.0f ;
			break ;
		case 1 :
			switch( w->routine_1 ){
			case 0 :
				if( !file->act ) break ;
				w->routine_1 ++ ;
				break ;
			case 1 :
				switch( file->act ){
				case 1 :
					w->routine_1 ++ ;
					w->spd.y = 10.0f ;
					w->spd.x = 0.0f ;	/* where it stops */
					break ;
				case 2 :
					w->routine_1 += 2 ;
					w->disp_flag = 0 ;
					file->end ++ ;
					break ;
				case 3 :
					w->routine_1 += 2 ;
					w->disp_flag = 1 ;
					file->end ++ ;
					break ;
				default :
					w->routine_1 += 2 ;
					break ;
				}
				break ;
			case 2 :
				w->pos.y += w->spd.y ;
				if( w->pos.y < w->spd.x ) break ;
				w->pos.y = w->spd.x ;
				w->routine_1 ++ ;
				file->end ++ ;
				break ;
			case 3 :
				if( file->act ) break ;
				w->routine_1 = 0 ;
				break ;
			}
			break ;
		}
		break ;
	case 1 :
		switch( w->routine_0 ){
		case 0 :
			w->routine_0 ++ ;
			w->disp_flag = 0 ;
			w->pos.y = 0.0f ;
			w->pos.z = 0.0f ;
			break ;
		case 1 :
			switch( w->routine_1 ){
			case 0 :
				if( !file->act ) break ;
				w->routine_1 ++ ;
				break ;
			case 1 :
				w->routine_1 ++ ;
				if( file->act == 4 ) break ;
				file->end ++ ;
				if( file->act == 2 ) w->disp_flag = 1 ;
				if( file->act == 3 ) w->disp_flag = 0 ;
				break ;
			case 2 :
				if( file->act ) break ;
				w->routine_1 = 0 ;
				break ;
			}
			break ;
		}
		break ;
	case 2 :
		if( !file->cursor ) w->pos.x = -128.0f ;
		else w->pos.x = 128.0f ;
		switch( w->routine_0 ){
		case 0 :
			w->routine_0 ++ ;
			w->disp_flag = 0 ;
			w->pos.y = -176.0f ;
			w->pos.z = 3.0f ;
			break ;
		case 1 :
			tk_bright_sub( w ) ;
			switch( w->routine_1 ){
			case 0 :
				if( !file->act ) break ;
				w->routine_1 ++ ;
				break ;
			case 1 :
				w->routine_1 ++ ;
				file->end ++ ;
				if( file->act == 2 ) w->disp_flag = 1 ;
				else if( file->act == 3 ) w->disp_flag = 0 ;
				else if( file->act == 4 ){
					w->routine_0 ++ ;
					w->atari_ok_bit = 0 ;
					file->end = 0 ;
					w->damage_max = 0 ;
					w->disp_flag = 1 ;
				}
				break ;
			case 2 :
				if( file->act ) break ;
				w->routine_1 = 0 ;
			}
			break ;
		case 2 :
			file->end = tk_kettei_sub( w ) ;
			break ;
		}
		break ;
	case 3 :
		if( w->routine_0 ) break ;
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		break ;
	case 4 :
		no = ( Uint8 * )w->ef_w ;
		switch( w->routine_0 ){
		case 0 :
			w->routine_0 ++ ;
			w->disp_flag = 1 ;
		case 1 :
			w->pos.y = net_sel_pos_y0[*no] ;
			if( 0 ) no = NULL ;	/* makes no code: it turns the compiler's choice of registers */
			else tk_bright_sub( w ) ;
			if( !net_sel_ok ) break ;
			else if( !dialog_act ){
				w->routine_0 ++ ;
				w->atari_ok_bit = 0 ;
				w->damage_max = 0 ;
			}
			break ;
		case 2 :
			tk_kettei_sub( w ) ;
			break ;
		}
		break ;
	case 5 :
		no = ( Uint8 * )w->ef_w ;
		switch( w->routine_0 ){
		case 0 :
			w->routine_0 ++ ;
			w->disp_flag = 1 ;
			w->timer0 = 20 ;
		case 1 :
			w->pos.y = net_sel_pos_y1[*no] ;
			tk_bright_sub( w ) ;
			if( !( -- w->timer0 ) ) w->routine_0 ++ ;
			break ;
		case 2 :
			w->pos.y = net_sel_pos_y1[*no] ;
			tk_bright_sub( w ) ;
			if( tk_sw_on_ck( 0x48 ) ){
				w->routine_0 ++ ;
				w->atari_ok_bit = 0 ;
				w->damage_max = 0 ;
			}
			break ;
		case 3 :
			if( tk_kettei_sub( w ) ) w->routine_0 ++ ;
			break ;
		}
		break ;
	case 6 :
		switch( w->routine_0 ){
		case 0 :
			w->routine_0 ++ ;
			w->disp_flag = 1 ;
		case 1 :
			w->pos.x = mess_in_pos_tbl[net_six_row * 4 + net_six_col * 2] ;
			w->pos.y = mess_in_pos_tbl[net_six_row * 4 + net_six_col * 2 + 1] ;
			tk_bright_sub( w ) ;
			break ;
		case 2 :
			break ;
		}
		break ;
	}
}

/* the cursor on a call's two answers, side by side: nothing calls it */
void tk_ms_cursor2( PLAYER_WORK *w )
{
	NET_WIN *win = &dcon_free_w ;

	if( !win->end ) w->disp_flag = 0 ;
	else w->disp_flag = 1 ;
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->draw_type |= OBJ_SCALE ;
		w->scale.x = 1.3f ;
		w->scale.y = w->scale.z = 1.0f ;
		w->pos.y = -145.0f ;
		w->pos.z = 2.0f ;
	case 1 :
		if( !HC_cursor ) w->pos.x = -113.0f ;
		else w->pos.x = 113.0f ;
		tk_bright_sub( w ) ;
		if( tk_sw_on_ck( 0x48 ) && HC_input_ok ){
			w->routine_0 ++ ;
			w->atari_ok_bit = 0 ;
			w->damage_max = 0 ;
		}
		if( HC_ng_flag ){
			w->routine_0 ++ ;
			w->atari_ok_bit = 0 ;
			w->damage_max = 0 ;
			w->pos.x = 113.0f ;
		}
		break ;
	case 2 :
		if( tk_kettei_sub( w ) ) w->routine_0 ++ ;
		break ;
	}
}

/* the cursor on a call's three answers */
static void tk_ms_cursor( PLAYER_WORK *w )
{
	NET_WIN *win = &dcon_free_w ;

	if( !win->end ) w->disp_flag = 0 ;
	else w->disp_flag = 1 ;
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->draw_type |= OBJ_SCALE ;
		w->scale.x = 1.1f ;
		w->scale.y = 1.3f ;
		w->scale.z = 1.0f ;
		w->pos.y = -145.0f ;
		w->pos.z = 2.0f ;
	case 1 :
		w->pos.x = hc_pos_tbl[HC_cursor * 2] ;
		w->pos.y = hc_pos_tbl[HC_cursor * 2 + 1] ;
		tk_bright_sub( w ) ;
		if( tk_sw_on_ck( 0x48 ) && HC_input_ok ){
			w->routine_0 ++ ;
			w->atari_ok_bit = 0 ;
			w->damage_max = 0 ;
		}
		if( HC_ng_flag ){
			w->routine_0 ++ ;
			w->atari_ok_bit = 0 ;
			w->damage_max = 0 ;
			w->pos.x = 113.0f ;
		}
		break ;
	case 2 :
		tk_kettei_sub( w ) ;
		break ;
	}
}

/* a call's window opened, its answer waited for and the window shut */
static void tk_herecome_mv( PLAYER_WORK *w )
{
	NET_WIN *win = &dcon_free_w ;
	char str[40] ;
	Uint8 len ;
	Uint8 i ;
	Sint32 row ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->draw_type |= OBJ_ROT_Z | OBJ_SCALE | OBJ_FADE_COL ;
		w->scale.x = w->scale.y = 0.02f ;
		w->col.r = w->col.g = w->col.b = 0.0f ;
		w->timer0 = 92 ;
		net_bgm_on = 0 ;
		tk_eff_set( 27, tk_ms_cursor ) ;
		song_req( SONG_JOIN ) ;
	case 1 :
		w->timer0 -- ;
		w->scale.x = 1.0f - nlSin( w->timer0 * 534 ) ;
		w->scale.y = 1.0f - nlSin( w->timer0 * 534 ) ;
		w->col.r = w->col.g = w->col.b = 1.0f - nlSin( w->timer0 * 534 ) ;
		w->rot[2] = w->timer0 * 3 * 0x800 ;
		if( w->timer0 ) break ;
		w->routine_0 ++ ;
		w->draw_type &= ~( OBJ_ROT_Z | OBJ_SCALE | OBJ_FADE_COL ) ;
		win->end = 1 ;
		break ;
	case 2 :
		if( tk_sw_on_ck( 0x48 ) && HC_input_ok ){
			if( HC_cursor == 1 ){
				w->routine_0 ++ ;
				w->routine_3 = 1 ;
				song_req( SONG_MENU ) ;
				net_bgm_on = 1 ;
			}
			else {
				w->routine_0 ++ ;
				w->routine_3 = 0 ;
				w->timer0 = 16 ;
				if( HC_cursor ) song_req( SONG_MENU ) ;
			}
		}
		else if( HC_ng_flag ){
			w->routine_0 ++ ;
			w->routine_3 = 0 ;
			w->timer0 = 16 ;
			song_req( SONG_MENU ) ;
		}
		len = strlen( net_riv_handle ) ;
		font_col_set( 17 ) ;
		font_puts( ( Float )( 320 - len * 24 / 2 / 2 ), 140.0f, 856.0f, net_riv_handle ) ;
		font_col_set( 1 ) ;
		len = strlen( net_riv_mes ) ;
		if( len > 48 ) len = 48 ;
		row = 0 ;
		for( i = 0 ; i * 24 < len ; i ++ ){
			strncpy( str, &net_riv_mes[i * 24], 24 ) ;
			str[24] = 0 ;
			font_puts( 176.0f, ( Float )( row * 24 + 204 ), 856.0f, str ) ;
			row ++ ;
		}
		break ;
	case 3 :
		len = strlen( net_riv_handle ) ;
		font_col_set( 17 ) ;
		font_puts( ( Float )( 320 - len * 24 / 2 / 2 ), 140.0f, 856.0f, net_riv_handle ) ;
		font_col_set( 1 ) ;
		len = strlen( net_riv_mes ) ;
		if( len > 48 ) len = 48 ;
		row = 0 ;
		for( i = 0 ; i * 24 < len ; i ++ ){
			strncpy( str, &net_riv_mes[i * 24], 24 ) ;
			str[24] = 0 ;
			font_puts( 176.0f, ( Float )( row * 24 + 204 ), 856.0f, str ) ;
			row ++ ;
		}
		if( w->routine_3 ) break ;
		if( -- w->timer0 ) break ;
		w->routine_0 ++ ;
		w->draw_type |= OBJ_SCALE ;
		w->scale.x = w->scale.y = w->scale.z = 1.0f ;
		w->timer0 = 8 ;
		net_bgm_on = 1 ;
	case 4 :
		w->timer0 -- ;
		w->scale.x = 1.0f - nlCos( w->timer0 * 0x800 ) ;
		if( w->timer0 ) break ;
		w->routine_0 ++ ;
	default :
		tk_eff_release( w ) ;
		break ;
	}
}

/* the same for the second kind of call, its colours by whether it is CAPCOM's own */
static void tk_message_mv( PLAYER_WORK *w )
{
	NET_WIN *win = &dcon_free_w ;
	char str[40] ;
	Uint8 len ;
	Uint8 i ;
	Sint32 row, pos ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->draw_type |= OBJ_ROT_Z | OBJ_SCALE | OBJ_FADE_COL ;
		w->scale.x = w->scale.y = 0.02f ;
		w->col.r = w->col.g = w->col.b = 0.0f ;
		w->timer0 = 92 ;
		net_bgm_on = 0 ;
		tk_eff_set( 27, tk_ms_cursor ) ;
		bgm_req( 12 ) ;
	case 1 :
		w->timer0 -- ;
		w->scale.x = 1.0f - nlSin( w->timer0 * 534 ) ;
		w->scale.y = 1.0f - nlSin( w->timer0 * 534 ) ;
		w->col.r = w->col.g = w->col.b = 1.0f - nlSin( w->timer0 * 534 ) ;
		w->rot[2] = w->timer0 * 3 * 0x800 ;
		if( w->timer0 ) break ;
		w->routine_0 ++ ;
		w->draw_type &= ~( OBJ_ROT_Z | OBJ_SCALE | OBJ_FADE_COL ) ;
		win->end = 1 ;
		break ;
	case 2 :
		if( tk_sw_on_ck( 0x48 ) && HC_input_ok ){
			if( HC_cursor == 1 ){
				w->routine_0 ++ ;
				w->routine_3 = 1 ;
				net_bgm_on = 1 ;
			}
			else {
				w->routine_0 ++ ;
				w->routine_3 = 0 ;
				w->timer0 = 16 ;
			}
		}
		else if( HC_ng_flag ){
			w->routine_0 ++ ;
			w->routine_3 = 0 ;
			w->timer0 = 16 ;
		}
		len = strlen( net_riv_handle ) ;
#ifdef CVS1
		font_col_set( 17 ) ;
#else
		if( strncmp( net_riv_id, "CAPCOM", 6 ) ) font_col_set( 17 ) ;
		else font_col_set( 16 ) ;
#endif
		font_puts( ( Float )( 320 - len * 24 / 2 / 2 ), 140.0f, 856.0f, net_riv_handle ) ;
#ifdef CVS1
		font_col_set( 1 ) ;
#else
		if( strncmp( net_riv_id, "CAPCOM", 6 ) ) font_col_set( 1 ) ;
		else font_col_set( 16 ) ;
#endif
		len = strlen( net_riv_mes ) ;
		if( len > 48 ) len = 48 ;
		row = 0 ;
		pos = 0 ;
		i = 0 ;
		while( i * 24 < len ){
			strncpy( str, &net_riv_mes[pos], 24 ) ;
			str[24] = 0 ;
			font_puts( 176.0f, ( Float )( row * 24 + 204 ), 856.0f, str ) ;
			i ++ ;
			row ++ ;
			pos += 24 ;
		}
		break ;
	case 3 :
		len = strlen( net_riv_handle ) ;
		font_col_set( 17 ) ;
		font_puts( ( Float )( 320 - len * 24 / 2 / 2 ), 140.0f, 856.0f, net_riv_handle ) ;
		font_col_set( 1 ) ;
		len = strlen( net_riv_mes ) ;
		if( len > 48 ) len = 48 ;
		row = 0 ;
		pos = 0 ;
		i = 0 ;
		while( i * 24 < len ){
			strncpy( str, &net_riv_mes[pos], 24 ) ;
			str[24] = 0 ;
			font_puts( 176.0f, ( Float )( row * 24 + 204 ), 856.0f, str ) ;
			i ++ ;
			row ++ ;
			pos += 24 ;
		}
		if( w->routine_3 ) break ;
		if( -- w->timer0 ) break ;
		w->routine_0 ++ ;
		w->draw_type |= OBJ_SCALE ;
		w->scale.x = w->scale.y = w->scale.z = 1.0f ;
		w->timer0 = 8 ;
		net_bgm_on = 1 ;
	case 4 :
		w->timer0 -- ;
		w->scale.x = 1.0f - nlCos( w->timer0 * 0x800 ) ;
		if( w->timer0 ) break ;
		w->routine_0 ++ ;
	default :
		tk_eff_release( w ) ;
		break ;
	}
}

/* the window and its works set going, by the kind of call */
void fight_appear( void )
{
	memset( &dcon_free_w, 0, sizeof( NET_WIN ) ) ;
	Dcon_Work_Init() ;
	fade_init() ;
	TASK_ACT_FLAG = 0 ;
	ROOM_EXIT_FLAG = 0 ;
	net_mes_ans = -1 ;
	dialog_act = kbd_act_flag = 0 ;
	if( VS_SEARCH_FLAG == 1 ) tk_eff_set( 20, tk_herecome_mv ) ;
	else tk_eff_set( 64, tk_message_mv ) ;
	tk_bg_set() ;
	net_time_disp() ;
	HC_ng_flag = 0 ;
	HC_input_ok = 0 ;
	HC_ng_timer = 0 ;
	HC_cursor = 0 ;
	HC_cursor1 = 0 ;
	HC_R_No_0 = 0 ;
	HC_R_No_1 = 0 ;
	HC_R_No_2 = 0 ;
	HC_R_No_3 = 0 ;
}

/* the window's answers are up (its callers pass 0 for no, which goes unused) */
Sint32 herecome_open( int no )
{
	NET_WIN *win = &dcon_free_w ;

	return win->end ;
}

/* a page waited for, then a call's window put up */
static void tk_page_end_mv( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	NET_WIN *file = ( NET_WIN * )w->ef_w ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->pos.x = 0.0f ;
		w->pos.y = 0.0f ;
		break ;
	case 1 :
		if( w->pl_no != 1 ) break ;
		w->routine_0 ++ ;
		break ;
	case 2 :
		if( file->act != 1 ) break ;
		w->routine_0 ++ ;
		w->pl_no = 2 ;
	case 3 :
		break ;
	case 4 :
		Dcon_Work_Init() ;
		net_init_dummy() ;
		TASK_ACT_FLAG = 0 ;
		ROOM_EXIT_FLAG = 0 ;
		net_mes_ans = -1 ;
		dialog_act = kbd_act_flag = 0 ;
		HC_input_ok = 0 ;
		ew = tk_eff_set( 20, tk_herecome_mv ) ;
		ew->ef_w = ( PLAYER_WORK * )file ;
		tk_bg_set() ;
		net_time_disp() ;
		net_exit_dummy() ;
		net_call_dummy( 0, 0xff, 0 ) ;
		break ;
	}
}

/* a still work */
static void tk_still_mv( PLAYER_WORK *w )
{
}

/* the mark on the player's side, blinking */
void tk_side_vs( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->draw_type |= OBJ_TRNSL ;
		w->pos.y = 0.0f ;
	case 1 :
		if( USER_PL_ID == 0 ) w->pos.x = -160.0f ;
		else w->pos.x = 160.0f ;
		w->timer0 ++ ;
		w->col.a = 0.5f + 0.5f * nlSin( w->timer0 * 0x800 ) ;
		break ;
	}
}

/* a side's rank on the page of the game's result */
void vs_rank_set( Sint8 side )
{
	PLAYER_WORK *w ;
	Sint8 n ;

	/* the rival's rank for the side that isn't ours, side taken as a truth value */
	if( !USER_PL_ID ? !!side : side == 0 ) n = net_riv_rank ;
	else n = USER_RANK ;
	if( n >= 20 ) n = 19 ;
	w = tk_eff_set( rank_set_tbl[n], tk_still_mv ) ;
	w->pos.x = net_result_pos[2][side][0] ;
	w->pos.y = net_result_pos[2][side][1] ;
	w->pl_no = side ;
	w->type = 0 ;
	w->atck_level = n ;
}

/* a side's rank on the page after the match */
void re_rank_set( Sint8 side )
{
	PLAYER_WORK *w ;
	Sint8 n ;

	/* the rival's rank for the side that isn't ours, side taken as a truth value */
	if( !USER_PL_ID ? !!side : side == 0 ) n = net_riv_rank ;
	else n = USER_RANK ;
	if( n >= 20 ) n = 19 ;
	w = tk_eff_set( rank_set_tbl[n], tk_still_mv ) ;
	w->pos.x = net_result_pos[3][side][0] ;
	w->pos.y = net_result_pos[3][side][1] ;
	w->pl_no = side ;
	w->type = 0 ;
	w->atck_level = n ;
}

/* the page of the game's result put up */
void vs_char_set( void )
{
	PLAYER_WORK *w ;

	Palette_Init() ;
	Texture_Init() ;
	file_set( SCENE_NET_RESULT ) ;
	nfInit( 2 ) ;
	tk_bg_set() ;
	tk_eff_set( Play_Junle + 4, tk_still_mv ) ;
	tk_eff_set( 12, tk_still_mv ) ;
	w = tk_eff_set( -1, tk_plate_re ) ;
	w->pl_no = 0 ;
	w->type = 0 ;
	w = tk_eff_set( -1, tk_plate_re ) ;
	w->pl_no = 1 ;
	w->type = 0 ;
	vs_rank_set( 0 ) ;
	vs_rank_set( 1 ) ;
	tk_eff_set( 11, tk_side_vs ) ;
}

/* the mark of the game's winner or loser on a side */
void tk_WinLose_re( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->routine_1 = 0 ;
		w->pos.x = win_lose_pos_tbl[w->pl_no][0] ;
		w->pos.y = win_lose_pos_tbl[w->pl_no][1] ;
	case 1 :
		break ;
	}
}

/* a side's cursor on playing again or ending, and the seconds left to choose */
void tk_cursor_re( PLAYER_WORK *w )
{
	char zen[8] ;
	char str[8] ;
	Sint16 t ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->routine_1 = 0 ;
		w->pos.y = -121.0f ;
		w->pos.z = 0.0f ;
	case 1 :
		if( !w->routine_1 ){
			if( w->type == USER_PL_ID ){
				t = rebattle_timer ;
				if( t < 0 ) t = 0 ;
				font_col_set( 4 ) ;
				sprintf( &str[0], "%2d", ( Uint16 )( t / 60 ) ) ;
				font_str_zen( &str[0], &zen[0] ) ;
				font_puts( 554.0f, 402.0f, 857.0f, &zen[0] ) ;
			}
			if( net_cont_ans[w->type] == 0 ){
				w->pos.x = re_cursor_pos_x_tbl[w->pl_no][net_cont_cur[w->type]] ;
				tk_bright_sub( w ) ;
			}
			else {
				w->routine_1 ++ ;
				w->pos.x = re_cursor_pos_x_tbl[w->pl_no][net_cont_cur[w->type]] ;
				w->atari_ok_bit = 0 ;
				w->damage_max = 0 ;
			}
		}
		else {
			w->pos.x = re_cursor_pos_x_tbl[w->pl_no][net_cont_cur[w->type]] ;
			if( tk_kettei_sub( w ) ) w->routine_0 ++ ;
		}
		break ;
	case 2 :
#ifndef CVS1
		w->pos.x = re_cursor_pos_x_tbl[w->pl_no][net_cont_cur[w->type]] ;
#endif
		tk_kettei_sub( w ) ;
		break ;
	}
}

/* a side's name, title and records: this match's and in all, or in all before it */
void tk_plate_re( PLAYER_WORK *w )
{
	char *title[2] ;
	Uint16 win[4] ;
	Uint16 lose[4] ;
	Sint8 i ;
	Uint16 len ;
	Uint16 game[4] ;
	char str[48] ;

	if( !USER_PL_ID ){
		title[0] = net_my_handle ;
		title[1] = net_riv_handle ;
		win[0] = USER_WIN ;
		win[1] = VS_USER_WIN ;
		win[2] = WIN_CNT ;
		win[3] = LOSE_CNT ;
		lose[0] = USER_LOSE ;
		lose[1] = VS_USER_LOSE ;
		lose[2] = LOSE_CNT + DRAW_CNT ;
		lose[3] = WIN_CNT + DRAW_CNT ;
	}
	else {
		title[1] = net_my_handle ;
		title[0] = net_riv_handle ;
		win[1] = USER_WIN ;
		win[0] = VS_USER_WIN ;
		win[3] = WIN_CNT ;
		win[2] = LOSE_CNT ;
		lose[1] = USER_LOSE ;
		lose[0] = VS_USER_LOSE ;
		lose[3] = LOSE_CNT + DRAW_CNT ;
		lose[2] = WIN_CNT + DRAW_CNT ;
	}
	for( i = 0 ; i < 4 ; i ++ ){
		game[i] = win[i] + lose[i] ;
		if( game[i] > 9999 ) game[i] = 9999 ;
		if( win[i] > 9999 ) win[i] = 9999 ;
		if( lose[i] > 9999 ) lose[i] = 9999 ;
	}
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->pos.x = net_result_pos[0][w->pl_no][0] ;
		if( 0 ) ;	/* makes no code: it turns the compiler's choice of registers */
		w->pos.y = net_result_pos[0][w->pl_no][1] ;
		if( w->type ){
			PLAYER_WORK *mark ;
			Sint16 no ;
			Sint32 winner ;

			winner = win_player_get() ;
			if( w->pl_no == winner ) no = 13 ;
			else no = 14 ;
			mark = tk_eff_set( no, tk_WinLose_re ) ;
			mark->pl_no = w->pl_no ;
			mark->type = no ;
		}
	case 1 :
		switch( w->pl_no ){
		case 0 :
		case 1 :
			len = strlen( title[w->pl_no] ) / 2 ;
			font_col_set( VER( 4, 27 ) ) ;
			font_puts( re_xy_tbl[w->pl_no][0] + ( Float )( ( 8 - len ) * 24 / 2 ), re_xy_tbl[w->pl_no][1], 857.0f, title[w->pl_no] ) ;
			if( Play_Junle == 0 && w->type ){
				font_col_set( VER( 0, 29 ) ) ;
				sprintf( str, "%4d戦%4d勝%4d敗", game[w->pl_no + 2], win[w->pl_no + 2], lose[w->pl_no + 2] ) ;
				font_puts( re_xy_tbl[w->pl_no][2], re_xy_tbl[w->pl_no][3], 857.0f, str ) ;
			}
			font_col_set( VER( 0, 29 ) ) ;
			font_puts( re_xy_tbl[w->pl_no][4], re_xy_tbl[w->pl_no][5], 857.0f, "累計" ) ;
			if( Play_Junle != 0 || CS_net_rule->net_no_record ){
				sprintf( str, "%4d戦%4d勝%4d敗", game[w->pl_no] - game[w->pl_no + 2], win[w->pl_no] - win[w->pl_no + 2], lose[w->pl_no] - lose[w->pl_no + 2] ) ;
				font_puts( re_xy_tbl[w->pl_no][6], re_xy_tbl[w->pl_no][7], 857.0f, str ) ;
			}
			else {
				sprintf( str, "%4d戦%4d勝%4d敗", game[w->pl_no], win[w->pl_no], lose[w->pl_no] ) ;
				font_puts( re_xy_tbl[w->pl_no][6], re_xy_tbl[w->pl_no][7], 857.0f, str ) ;
			}
			break ;
		}
		break ;
	}
}

/* a still work, behind a choice that is shut */
static void tk_plate_mv( PLAYER_WORK *w )
{
}

/* the page after the match put up */
void result_char_set( void )
{
	PLAYER_WORK *w ;

	tk_bg_set() ;
	tk_eff_set( 15, tk_disp_user03 ) ;
	if( BATTLE_CNT >= MAX_REBATTLE || Play_Junle != 0 ){
		w = tk_eff_set( 28, tk_plate_mv ) ;
		w->pos.x = re_cursor_pos_x_tbl[0][0] ;
		w->pos.y = -121.0f ;
		w = tk_eff_set( 28, tk_plate_mv ) ;
		w->pos.x = re_cursor_pos_x_tbl[1][0] ;
		w->pos.y = -121.0f ;
	}
	tk_eff_set( 11, tk_side_vs ) ;
	w = tk_eff_set( 0, tk_plate_re ) ;
	w->pl_no = 0 ;
	w->type = 1 ;
	w->disp_flag = 0 ;
	w = tk_eff_set( 0, tk_plate_re ) ;
	w->pl_no = 1 ;
	w->type = 1 ;
	w->disp_flag = 0 ;
	re_rank_set( 0 ) ;
	re_rank_set( 1 ) ;
	w = tk_eff_set( 27, tk_cursor_re ) ;
	w->pl_no = 0 ;
	w->type = 0 ;
	w = tk_eff_set( 27, tk_cursor_re ) ;
	w->pl_no = 1 ;
	w->type = 1 ;
}

/* a model's texture scrolled by x and y a frame, in w's speed */
static void rank_uv_move( PLAYER_WORK *w, Float x, Float y )
{
	FLOAT_BITS ub, vb ;	/* vb is not used */
	Float u, v ;
	Sint32 low ;
	void *src, *dst ;

	w->spd.x += ( x < 0.0f ) ? -x : x ;
	w->spd.y += ( y < 0.0f ) ? -y : y ;
	if( w->spd.x >= 1.0f ) w->spd.x -= 1.0f ;
	if( w->spd.y >= 1.0f ) w->spd.y -= 1.0f ;
	src = cont_head->obj[w->type0] ;
	dst = scene_head->obj[w->type0] ;
	obj_uv_begin( src, dst ) ;
	while( obj_uv_next() == 0 ){
		obj_uv_get( &u, &v ) ;
		ub.f = u ;
		low = ub.i & 1 ;
		if( x > 0.0f ) ub.f += w->spd.x ;
		else ub.f -= w->spd.x ;
		ub.i = ub.i & ~1 | low ;
		u = ub.f ;
		obj_uv_put( &u, &v ) ;
	}
}

/* the change of rank's back, faded in and scrolled */
static void tk_rank_bg_mv( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->disp_flag = 1 ;
		w->routine_0 ++ ;
		w->draw_type |= OBJ_TRNSL ;
		w->timer0 = 0 ;
		w->spd.y = 0.0f ;
		w->spd.x = 0.0f ;
		obj_uv_clear( scene_head->obj[w->type0] ) ;
		break ;
	case 1 :
		w->timer0 ++ ;
		w->col.a = nlSin( w->timer0 * 0x4000 / 30 ) ;
		if( w->timer0 >= 30 ) w->routine_0 ++ ;
	case 2 :
		rank_uv_move( w, 0.01f, 0.0f ) ;
		break ;
	case 6 :
		tk_eff_release( w ) ;
		break ;
	}
}

/* the rank left (type0 0), gone after a time, and the one reached (type0 1), faded in */
static void tk_rank_mv( PLAYER_WORK *w )
{
	if( !w->type0 ){
		switch( w->routine_0 ){
		case 0 :
			if( -- w->timer ) break ;
			w->disp_flag = 1 ;
			w->routine_0 ++ ;
			w->draw_type |= OBJ_TRNSL ;
			w->timer0 = 0 ;
			w->col.a = 0.0f ;
			w->pos.z = 5.0f ;
			break ;
		case 1 :
			w->timer0 ++ ;
			w->col.a = nlSin( w->timer0 * 0x4000 / 10 ) ;
			if( w->timer0 >= 10 ){
				w->routine_0 ++ ;
				w->timer0 = 0 ;
			}
			break ;
		case 2 :
			if( w->timer0 ++ >= 30 ){
				w->routine_0 ++ ;
				w->timer0 = 20 ;
			}
			break ;
		case 3 :
			w->timer0 -- ;
			w->col.a = nlSin( w->timer0 * 0x4000 / 20 ) ;
			if( w->timer0 < 0 ){
				w->disp_flag = 0 ;
				w->routine_0 ++ ;
			}
			break ;
		case 4 :
			tk_eff_release( w ) ;
			break ;
		}
	}
	else {
		switch( w->routine_0 ){
		case 0 :
			if( -- w->timer ) break ;
			w->disp_flag = 1 ;
			w->routine_0 ++ ;
			w->draw_type |= OBJ_TRNSL ;
			w->timer0 = 0 ;
			w->col.a = 0.0f ;
			w->pos.z = 5.0f ;
			break ;
		case 1 :
			w->timer0 ++ ;
			w->col.a = nlSin( w->timer0 * 0x4000 / 120 ) ;
			if( w->timer0 >= 120 ){
				w->routine_0 ++ ;
				w->timer0 = 0 ;
			}
			break ;
		case 2 :
			break ;
		}
	}
}

/* the light behind the rank reached: it turns and grows, bright then gone */
static void tk_rank_light_mv( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		if( -- w->timer ) break ;
		w->disp_flag = 1 ;
		w->routine_0 ++ ;
		w->draw_type |= OBJ_ROT_Z | OBJ_SCALE | OBJ_FADE_COL ;
		w->timer0 = 0 ;
		w->pos.z = 4.9f ;
		w->col.r = w->col.g = w->col.b = 0.0f ;
		w->scale.x = w->scale.y = 0.5f ;
		w->scale.z = 1.0f ;
		w->timer1 = 0 ;
		w->timer = 0 ;
		break ;
	case 1 :
		w->timer0 += 2 ;
		w->rot[2] = w->timer0 * 0x10000 / 360 ;
		w->timer ++ ;
		w->scale.x = w->scale.y = 0.5f + ( Float )w->timer * 1.5f / 120.0f ;
		if( ++ w->timer1 < 10 ) w->col.r = w->col.g = w->col.b = nlSin( w->timer1 * 0x4000 / 10 ) ;
		else {
			w->timer1 = 0 ;
			w->routine_0 ++ ;
			w->col.r = w->col.g = w->col.b = 1.0f ;
		}
		break ;
	case 2 :
		w->timer0 += 2 ;
		w->rot[2] = w->timer0 * 0x10000 / 360 ;
		w->timer ++ ;
		w->scale.x = w->scale.y = 0.5f + ( Float )w->timer * 1.5f / 120.0f ;
		if( ++ w->timer1 >= 80 ){
			w->timer1 = 0 ;
			w->routine_0 ++ ;
		}
		break ;
	case 3 :
		w->timer0 += 2 ;
		w->rot[2] = w->timer0 * 0x10000 / 360 ;
		w->timer ++ ;
		w->scale.x = w->scale.y = 0.5f + ( Float )w->timer * 1.5f / 120.0f ;
		if( ++ w->timer1 < 30 ) w->col.r = w->col.g = w->col.b = 1.0f - nlSin( w->timer1 * 0x4000 / 30 ) ;
		else {
			w->routine_0 ++ ;
			w->col.r = w->col.g = w->col.b = 0.0f ;
		}
		break ;
	case 4 :
		tk_eff_release( w ) ;
		break ;
	}
}

/* the words on the change of rank, faded in */
static void tk_rank_str_mv( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		if( -- w->timer ) break ;
		w->routine_0 ++ ;
		w->timer0 = 0 ;
		break ;
	case 1 :
		w->timer0 ++ ;
		w->col.a = nlSin( w->timer0 * 0x4000 / 120 ) ;
		if( w->timer0 >= 120 ){
			w->routine_0 ++ ;
			w->timer0 = 0 ;
		}
	case 2 :
		font_zoom_set( 1.0f, 1.0f ) ;
		font_col_set( 0 ) ;
		font_trnsl_set( w->col.a ) ;
		if( !w->type0 ) font_puts( 238.0f, 350.0f, 2.0f, "ランクアップ！！" ) ;
		else font_puts( 238.0f, 350.0f, 2.0f, "ランクダウン！！" ) ;
		font_trnsl_set( 1.0f ) ;
		break ;
	}
}

/* the page of a rank lost, from the rank old */
void rank_down_set( Sint8 old )
{
	PLAYER_WORK *w ;

	song_req( SONG_RANK_DOWN ) ;
	tk_disp_dialog( 0 ) ;
	w = tk_eff_set( 107, tk_rank_bg_mv ) ;
	w->timer = 0 ;
	w->disp_flag = 0 ;
	w->type0 = 107 ;
	w = tk_eff_set( rank_set_tbl[old], tk_rank_mv ) ;
	w->timer = 32 ;
	w->disp_flag = 0 ;
	w->type0 = 0.0f ? 1 : 0 ;	/* always 0: the test only decides which register holds it */
	w = tk_eff_set( rank_set_tbl[USER_RANK], tk_rank_mv ) ;
	w->timer = 82 ;
	w->disp_flag = 0 ;
	w->type0 = 1 ;
	w = tk_eff_set( 0, tk_rank_str_mv ) ;
	w->timer = 82 ;
	w->disp_flag = 0 ;
	w->type0 = 1 ;
}

/* the page of a rank reached, from the rank old */
void rank_up_set( Sint8 old )
{
	PLAYER_WORK *w ;

	song_req( SONG_RANK_UP ) ;
	tk_disp_dialog( 0 ) ;
	w = tk_eff_set( 106, tk_rank_bg_mv ) ;
	w->timer = 0 ;
	w->disp_flag = 0 ;
	w->type0 = 106 ;
	w = tk_eff_set( rank_set_tbl[old], tk_rank_mv ) ;
	w->timer = 32 ;
	w->disp_flag = 0 ;
	w->type0 = 0.0f ? 1 : 0 ;	/* always 0: the test only decides which register holds it */
	w = tk_eff_set( 0x87, tk_rank_light_mv ) ;
	w->timer = 72 ;
	w->disp_flag = 0 ;
	w = tk_eff_set( rank_set_tbl[USER_RANK], tk_rank_mv ) ;
	w->timer = 82 ;
	w->disp_flag = 0 ;
	w->type0 = 1 ;
	w = tk_eff_set( 0, tk_rank_str_mv ) ;
	w->timer = 82 ;
	w->disp_flag = 0 ;
	w->type0 = 1.0f ? 0 : 1 ;	/* 0, by a float test that always holds */
}

/* a bar, as long as the percent it is given, gone past 100 */
static void tk_progress_mv( PLAYER_WORK *w )
{
	Uint8 *p = ( Uint8 * )w->ef_w ;

	if( *p > 100 ){
		tk_eff_release( w ) ;
		return ;
	}
	w->scale.x = ( Float )*p * 1.0f / 100.0f ;
}

/* and its frame */
static void tk_progress_waku( PLAYER_WORK *w )
{
	Uint8 *p = ( Uint8 * )w->ef_w ;

	if( *p > 100 ) tk_eff_release( w ) ;
}

/* the picture shown as a side waits for the other */
void net_wait_obj( Sint8 no )
{
	PLAYER_WORK *w ;

	if( !no ) w = tk_eff_set( 29, tk_page_mv ) ;
	else w = tk_eff_set( 30, tk_page_mv ) ;
	w->pl_no = 3 ;
}

/* the server's page shown: its frames and its text */
void disp_1line_set( Uint8 flag )
{
	PLAYER_WORK *w ;

	if( !flag ) FONT_MOVE_END = 0 ;
	w = tk_eff_set( 0, cm_1line_icon ) ;
	w->disp_flag = 0 ;
	w = tk_eff_set( 0, cm_1line_kabe ) ;
	w->disp_flag = 0 ;
	w = tk_eff_set( 0, cm_1line_font ) ;
	w->disp_flag = 0 ;
}

/* the page's text, by how its head says it is shown */
void cm_1line_font( PLAYER_WORK *w )
{
	if( PUB_DATA_OK == 0 ) return ;
	switch( NET_PUB_PTR->page_head[PUB_CURRENT_NO][1] ){
	case 0 :
		font_disp_type0( w ) ;
		break ;
	case 1 :
		font_disp_type1( w ) ;
		break ;
	}
}

/* the text from s drawn at w's place, each letter in the colour before it: mode 0 as many letters
   as w's timer has left, mode 1 up to the end of its part */
void disp_font_1line( PLAYER_WORK *w, char *s, Uint8 mode )
{
	char buf[4] ;
	Float x ;
	int n ;
	int c ;

	x = w->pos.x ;
	switch( mode ){
	case 0 :
		while( *s ){
			c = *s ++ ;
			if( c < 4 ) continue ;
#ifdef CVS1
			font_col_set( page_col_tbl[c - 4] ) ;
#else
			if( c > 11 ) c = 11 ;
			font_col_set( page_col_tbl[c] ) ;
#endif
			n = 0 ;
			buf[n ++] = *s ++ ;
			if( SJIS_1ST( ( Uint8 )buf[n - 1] ) ) buf[n ++] = *s ++ ;
			if( w->timer0 - n < 0 ) return ;
			w->timer0 -= n ;
			buf[n] = 0 ;
			font_puts( x, w->pos.y, 859.0f, buf ) ;
			x += n * 12 ;
		}
		break ;
	case 1 :
		while( *s != 0 && *s != 1 ){
			c = *s ++ ;
			if( c < 4 ) continue ;
#ifdef CVS1
			font_col_set( page_col_tbl[c - 4] ) ;
#else
			if( c > 11 ) c = 11 ;
			font_col_set( page_col_tbl[c] ) ;
#endif
			n = 0 ;
			buf[n ++] = *s ++ ;
			if( SJIS_1ST( ( Uint8 )buf[n - 1] ) ) buf[n ++] = *s ++ ;
			buf[n] = 0 ;
			font_puts( x, w->pos.y, 859.0f, buf ) ;
			x += n * 12 ;
		}
		break ;
	}
}

/* the page's text run past from the right, a letter dropped as it goes off the left */
void font_disp_type0( PLAYER_WORK *w )
{
	char *p ;

	switch( w->routine_0 ){
	case 0 :
		w->spd.x = -( Float )NET_PUB_PTR->page_head[PUB_CURRENT_NO][3] ;
		w->routine_0 ++ ;
		p = NET_PUB_PTR->page_text[PUB_CURRENT_NO] ;
		w->ef_w = ( PLAYER_WORK * )p ;
		w->pos.x = 576.0f ;
		w->pos.y = 390.0f ;
	case 1 :
		p = ( char * )w->ef_w ;
		switch( *p ){
		case 0 :
			w->routine_0 ++ ;
			return ;
		case 1 :
		case 2 :
		case 3 :
			p ++ ;
			break ;
		}
		if( SJIS_1ST( ( Uint8 )p[1] ) ){
			if( w->pos.x <= 40.0f ){
				w->pos.x = 64.0f ;
				p += 3 ;
			}
			w->ef_w = ( PLAYER_WORK * )p ;
		}
		else if( w->pos.x <= 52.0f ){
			w->pos.x = 64.0f ;
			p += 2 ;
			w->ef_w = ( PLAYER_WORK * )p ;
		}
		else {
			w->ef_w = ( PLAYER_WORK * )p ;
		}
		w->pos.x += w->spd.x ;
		w->timer0 = ( 576.0f - w->pos.x ) / 12.0f + 2.0f ;
		disp_font_1line( w, p, 0 ) ;
		break ;
	case 2 :
		FONT_MOVE_END = 1 ;
		w->routine_0 ++ ;
		break ;
	case 3 :
		if( !FONT_MOVE_END ) w->routine_0 = 0 ;
		if( FONT_MOVE_END == 0xff ) tk_eff_release( w ) ;
		break ;
	}
}

/* the page's text a part at a time, each held for the page's time */
void font_disp_type1( PLAYER_WORK *w )
{
	char *p ;

	switch( w->routine_0 ){
	case 0 :
		w->spd.x = 0.0f ;
		w->routine_0 ++ ;
		p = NET_PUB_PTR->page_text[PUB_CURRENT_NO] ;
		w->ef_w = ( PLAYER_WORK * )p ;
		w->pos.x = 96.0f ;
		w->pos.y = 390.0f ;
		w->timer0 = NET_PUB_PTR->page_head[PUB_CURRENT_NO][3] ;
	case 1 :
		p = ( char * )w->ef_w ;
		if( -- w->timer0 < 0 ){
			while( *p != 0 && *p != 1 ){
				p ++ ;
				if( SJIS_1ST( ( Uint8 )*p ) ) p ++ ;
				p ++ ;
			}
			if( !*p ++ ){
				w->routine_0 ++ ;
				break ;
			}
			w->timer0 = NET_PUB_PTR->page_head[PUB_CURRENT_NO][3] ;
			w->ef_w = ( PLAYER_WORK * )p ;
		}
		disp_font_1line( w, p, 1 ) ;
		break ;
	case 2 :
		FONT_MOVE_END = 1 ;
		w->routine_0 ++ ;
		break ;
	case 3 :
		if( !FONT_MOVE_END ) w->routine_0 = 0 ;
		if( FONT_MOVE_END == 0xff ) tk_eff_release( w ) ;
		break ;
	}
}

/* the page's first frame, two sprites blinking */
void cm_1line_icon( PLAYER_WORK *w )
{
	NLsprarg spr ;
	Float x, y ;
	int i ;
	Sint32 blink ;

	if( NET_PUB_PTR->page_frames[PUB_CURRENT_NO][0] == 0 || PUB_DATA_OK == 0 ) return ;
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->routine_1 = 0 ;
		break ;
	case 1 :
		if( FONT_MOVE_END == 0xff ){
			tk_eff_release( w ) ;
			return ;
		}
		break ;
	}
	switch( NET_PUB_PTR->page_head[PUB_CURRENT_NO][0] ){
	case 0 :
		blink = icon_disp_type0( w ) ;
		break ;
	case 1 :
		blink = icon_disp_type1( w ) ;
		break ;
	}
	nlSetTrnslMode( 4, 5 ) ;
	x = 0.0f + CS_Option_Work.adjust_x ;
	y = 0.0f + CS_Option_Work.adjust_y ;
	spr.y = y + 386.0f ;
	spr.z = 857.0f ;
	spr.ang = 0 ;
	spr.trnsl = 1.0f ;
	spr.listType = 2 ;
	spr.attr = NLSPR_DISP_LT | NLSPR_FLIP_V ;
	spr.base_color = 0 ;
	spr.offset_color = 0 ;
	spr.u0 = spr.v0 = 0.0f ;
	spr.zm_y = spr.u1 = spr.v1 = 1.0f ;
	spr.zm_x = 1.0f ;
	for( i = 0 ; i < 2 ; i ++ ){
		spr.sprno = PUB_CURRENT_NO * 5 + i + blink + 0x530 ;
		spr.x = ( Float )( i * 32 ) + x + 32.0f ;
		nlSprPut( &spr ) ;
	}
}

/* no blink */
Sint32 icon_disp_type0( PLAYER_WORK *w )
{
	return 0 ;
}

/* a blink as slow as the page's head says: 0 or 2 */
Sint32 icon_disp_type1( PLAYER_WORK *w )
{
	switch( w->routine_1 ){
	case 0 :
		w->timer = NET_PUB_PTR->page_head[PUB_CURRENT_NO][2] ;
		w->routine_1 ++ ;
		w->type = 0 ;
	case 1 :
		if( -- w->timer <= 0 ){
			w->type ^= 1 ;
			w->timer = NET_PUB_PTR->page_head[PUB_CURRENT_NO][2] ;
		}
		break ;
	}
	return w->type * 2 ;
}

/* the page's second frame, a row of 18 sprites */
void cm_1line_kabe( PLAYER_WORK *w )
{
	NLsprarg spr ;
	Float x, y ;
	int i ;

	if( NET_PUB_PTR->page_frames[PUB_CURRENT_NO][1] == 0 || PUB_DATA_OK == 0 ) return ;
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		break ;
	case 1 :
		if( FONT_MOVE_END == 0xff ){
			tk_eff_release( w ) ;
			return ;
		}
		break ;
	}
	nlSetTrnslMode( 4, 5 ) ;
	x = 0.0f + CS_Option_Work.adjust_x ;
	y = 0.0f + CS_Option_Work.adjust_y ;
	spr.y = y + 386.0f ;
	spr.z = 860.0f ;
	spr.ang = 0 ;
	spr.trnsl = 1.0f ;
	spr.listType = 2 ;
	spr.attr = NLSPR_DISP_LT | NLSPR_FLIP_V ;
	spr.base_color = 0 ;
	spr.offset_color = 0 ;
	spr.u0 = spr.v0 = 0.0f ;
	spr.v1 = 1.0f ;
	spr.u1 = 1.0f ;
	spr.sprno = PUB_CURRENT_NO * 5 + 0x534 ;
	spr.zm_y = 1.0f ;
	spr.zm_x = 1.0f ;
	for( i = 0 ; i < 18 ; i ++ ){
		if( i == 17 || i == 0 || i == 1 ) spr.z = 858.0f ;
		else spr.z = 860.0f ;
		spr.x = ( Float )( i * 32 ) + x + 32.0f ;
		nlSprPut( &spr ) ;
	}
}
