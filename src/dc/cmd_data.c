/* The training's command lists: over each the fighter's name, then its commands, each its name and its signs. A
   file of data alone, linked after link_mode; train_menu.c shows them. */
#include "ver.h"
#include "types.h"

#define CMD_LIST_MAX	VER( 61, 59 )	/* the fighters' lists, the extra versions' too */

#ifndef CVS1_WEST
/* the three lines over each list, a fighter's extra version having its own */
static char *cmd_head00[3] = { "　", "　　リュウ", "　" } ;
static char *cmd_head01[3] = { "エキストラキャラ", "　殺意の波動に", "　目覚めたリュウ" } ;
static char *cmd_head02[3] = { "　", "　　　ケン", "　" } ;
static char *cmd_head03[3] = { "エキストラキャラ", "　　　ケン", "　" } ;
static char *cmd_head04[3] = { "　", "　　チュンリー", "　" } ;
static char *cmd_head05[3] = { "エキストラキャラ", "　　チュンリー", "\t" } ;
static char *cmd_head06[3] = { "　", "　　ガイル", "　" } ;
static char *cmd_head07[3] = { "エキストラキャラ", "　　ガイル", "\t" } ;
static char *cmd_head08[3] = { "　", "　　ザンギエフ", "　" } ;
static char *cmd_head09[3] = { "エキストラキャラ", "　　ザンギエフ", "\t" } ;
static char *cmd_head10[3] = { "　", "　　ダルシム", "　" } ;
static char *cmd_head11[3] = { "エキストラキャラ", "　　ダルシム", "\t" } ;
static char *cmd_head12[3] = { "　", "　　Ｅ．ホンダ", "　" } ;
static char *cmd_head13[3] = { "エキストラキャラ", "　　Ｅ．ホンダ", "\t" } ;
static char *cmd_head14[3] = { "　", "　　ブランカ", "　" } ;
static char *cmd_head15[3] = { "エキストラキャラ", "　　ブランカ", "\t" } ;
static char *cmd_head16[3] = { "　", "　Ｍ．バイソン", "　" } ;
static char *cmd_head17[3] = { "エキストラキャラ", "　Ｍ．バイソン", "\t" } ;
static char *cmd_head18[3] = { "　", "　　バルログ", "　" } ;
static char *cmd_head19[3] = { "エキストラキャラ", "　　バルログ", "\t" } ;
static char *cmd_head20[3] = { "　", "　　サガット", "　" } ;
static char *cmd_head21[3] = { "エキストラキャラ", "　　サガット", "\t" } ;
static char *cmd_head22[3] = { "　", "　　　ベガ", "　" } ;
static char *cmd_head23[3] = { "エキストラキャラ", "　　　ベガ", "\t" } ;
static char *cmd_head24[3] = { "　", "　　サクラ", "　" } ;
static char *cmd_head25[3] = { "エキストラキャラ", "　　サクラ", "\t" } ;
static char *cmd_head26[3] = { "　", "　　キャミィ", "　" } ;
static char *cmd_head27[3] = { "エキストラキャラ", "　　キャミィ", "\t" } ;
static char *cmd_head28[3] = { "　", "　　モリガン", "　" } ;
static char *cmd_head29[3] = { "　", "　　ゴウキ", "　" } ;
static char *cmd_head30[3] = { "　", "　　キョウ", "　" } ;
static char *cmd_head31[3] = { "エキストラキャラ", "　　キョウ", "\t" } ;
static char *cmd_head32[3] = { "　", "　　イオリ", "　" } ;
static char *cmd_head33[3] = { "エキストラキャラ", "ツキノヨルオロチノ", "チニクルフイオリ" } ;
static char *cmd_head34[3] = { "　", "　　テリー", "　" } ;
static char *cmd_head35[3] = { "エキストラキャラ", "　　テリー", "\t" } ;
static char *cmd_head36[3] = { "　", "　　リョウ", "　" } ;
static char *cmd_head37[3] = { "エキストラキャラ", "　　リョウ", "\t" } ;
static char *cmd_head38[3] = { "　", "　　　マイ", "　" } ;
static char *cmd_head39[3] = { "エキストラキャラ", "　　　マイ", "　" } ;
static char *cmd_head40[3] = { "　", "　　　キム", "　" } ;
static char *cmd_head41[3] = { "エキストラキャラ", "　　　キム", "\t" } ;
static char *cmd_head42[3] = { "　", "　　ギース", "　" } ;
static char *cmd_head43[3] = { "エキストラキャラ", "　　ギース", "\t" } ;
static char *cmd_head44[3] = { "　", "　　ヤマザキ", "　" } ;
static char *cmd_head45[3] = { "エキストラキャラ", "　　ヤマザキ", "\t" } ;
static char *cmd_head46[3] = { "　", "　　ライデン", "　" } ;
static char *cmd_head47[3] = { "エキストラキャラ", "　　ライデン", "\t" } ;
static char *cmd_head48[3] = { "　", "　　ルガール", "　" } ;
static char *cmd_head49[3] = { "エキストラキャラ", "　　ルガール", "\t" } ;
static char *cmd_head50[3] = { "　", "　　バイス", "　" } ;
static char *cmd_head51[3] = { "エキストラキャラ", "　　バイス", "\t" } ;
static char *cmd_head52[3] = { "　", "　　ベニマル", "　" } ;
static char *cmd_head53[3] = { "エキストラキャラ", "　　ベニマル", "\t" } ;
static char *cmd_head54[3] = { "　", "　　　ユリ", "　" } ;
static char *cmd_head55[3] = { "エキストラキャラ", "　　　ユリ", "\t" } ;
static char *cmd_head56[3] = { "　", "　　キング", "　" } ;
static char *cmd_head57[3] = { "エキストラキャラ", "　　キング", "\t" } ;
static char *cmd_head58[3] = { "　", "　　ナコルル", "　" } ;
#ifndef CVS1
static char *cmd_head59[3] = { "　", "　　ダン", "　" } ;
static char *cmd_head60[3] = { "　", "　　ジョー東", "　" } ;
#endif
char **cmd_head_tbl[CMD_LIST_MAX] = {
	cmd_head00, cmd_head01, cmd_head02, cmd_head03, cmd_head04, cmd_head05, cmd_head06, cmd_head07,
	cmd_head08, cmd_head09, cmd_head10, cmd_head11, cmd_head12, cmd_head13, cmd_head14, cmd_head15,
	cmd_head16, cmd_head17, cmd_head18, cmd_head19, cmd_head20, cmd_head21, cmd_head22, cmd_head23,
	cmd_head24, cmd_head25, cmd_head26, cmd_head27, cmd_head28, cmd_head29, cmd_head30, cmd_head31,
	cmd_head32, cmd_head33, cmd_head34, cmd_head35, cmd_head36, cmd_head37, cmd_head38, cmd_head39,
	cmd_head40, cmd_head41, cmd_head42, cmd_head43, cmd_head44, cmd_head45, cmd_head46, cmd_head47,
	cmd_head48, cmd_head49, cmd_head50, cmd_head51, cmd_head52, cmd_head53, cmd_head54, cmd_head55,
	cmd_head56, cmd_head57, cmd_head58,
#ifndef CVS1
	cmd_head59, cmd_head60,
#endif
} ;

/* the commands' names */
static char *cmd_name000[1] = { "波動拳" } ;
static char *cmd_name001[1] = { "灼熱波動拳" } ;
static char *cmd_name002[1] = { "昇龍拳" } ;
static char *cmd_name003[1] = { "(空中)竜巻旋風脚" } ;
static char *cmd_name004[1] = { "真空波動拳" } ;
static char *cmd_name005[1] = { "真空竜巻旋風脚" } ;
static char *cmd_name006[1] = { "真・昇龍拳" } ;
static char *cmd_name007[1] = { "阿修羅閃空" } ;
static char *cmd_name008[1] = { "滅殺豪波動" } ;
static char *cmd_name009[1] = { "滅殺豪昇龍" } ;
static char *cmd_name010[1] = { "瞬獄殺" } ;
static char *cmd_name011[1] = { "前方転身" } ;
static char *cmd_name012[1] = { "龍閃脚" } ;
static char *cmd_name013[1] = { "昇龍裂破" } ;
static char *cmd_name014[1] = { "神龍拳" } ;
static char *cmd_name015[1] = { "疾風迅雷脚" } ;
static char *cmd_name016[1] = { "鉈落とし蹴り" } ;
static char *cmd_name017[1] = { "鎌払い蹴り" } ;
static char *cmd_name018[1] = { "大外回し蹴り" } ;
static char *cmd_name019[1] = { "稲妻かかと割り" } ;
static char *cmd_name020[1] = { "昇龍裂破" } ;
static char *cmd_name021[1] = { "気功拳" } ;
static char *cmd_name022[1] = { "百裂脚" } ;
static char *cmd_name023[1] = { "天昇脚" } ;
static char *cmd_name024[1] = { "スピニングバードキック" } ;
static char *cmd_name025[1] = { "気功掌" } ;
static char *cmd_name026[1] = { "千裂脚" } ;
static char *cmd_name027[1] = { "覇山天昇脚" } ;
static char *cmd_name028[1] = { "(空中)スピニングバードキック" } ;
static char *cmd_name029[1] = { "千裂脚" } ;
static char *cmd_name030[1] = { "スピニングホーネットキック" } ;
static char *cmd_name031[1] = { "ソニックブーム" } ;
static char *cmd_name032[1] = { "サマーソルトキック" } ;
static char *cmd_name033[1] = { "サマーソルトストライク" } ;
static char *cmd_name034[1] = { "トータルワイプアウト" } ;
static char *cmd_name035[1] = { "ダブルラリアット" } ;
static char *cmd_name036[1] = { "クイックダブルラリアット" } ;
static char *cmd_name037[1] = { "ハイスピードダブルラリアット" } ;
static char *cmd_name038[1] = { "バニシングフラット" } ;
static char *cmd_name039[1] = { "スクリューパイルドライバー" } ;
static char *cmd_name040[1] = { "アトミックスープレックス" } ;
static char *cmd_name041[1] = { "フライングパワーボム" } ;
static char *cmd_name042[1] = { "ファイナルアトミックバスター" } ;
static char *cmd_name043[1] = { "エリアルロシアンスラム" } ;
static char *cmd_name044[1] = { "ヨガファイア" } ;
static char *cmd_name045[1] = { "ヨガフレイム" } ;
static char *cmd_name046[1] = { "ヨガブラスト" } ;
static char *cmd_name047[1] = { "ヨガテレポート" } ;
static char *cmd_name048[1] = { "ヨガボルケイノ" } ;
static char *cmd_name049[1] = { "ヨガストリーム" } ;
static char *cmd_name050[1] = { "ヨガテンペスト" } ;
static char *cmd_name051[1] = { "百裂張り手" } ;
static char *cmd_name052[1] = { "スーパー頭突き" } ;
static char *cmd_name053[1] = { "スーパー百貫落とし" } ;
static char *cmd_name054[1] = { "大銀杏投げ" } ;
static char *cmd_name055[1] = { "鬼無双" } ;
static char *cmd_name056[1] = { "大蛇砕き" } ;
static char *cmd_name057[1] = { "エレクトリックサンダー" } ;
static char *cmd_name058[1] = { "ローリングアタック" } ;
static char *cmd_name059[1] = { "バックステップローリング" } ;
static char *cmd_name060[1] = { "バーチカルローリング" } ;
static char *cmd_name061[1] = { "シャウトオブアース" } ;
static char *cmd_name062[1] = { "グランドシェイブローリング" } ;
static char *cmd_name063[1] = { "ダイレクトライトニング" } ;
static char *cmd_name064[1] = { "サプライズフォワード" } ;
static char *cmd_name065[1] = { "サプライズバック" } ;
static char *cmd_name066[1] = { "ダッシュストレート" } ;
static char *cmd_name067[1] = { "ダッシュアッパー" } ;
static char *cmd_name068[1] = { "ダッシュグランドストレート" } ;
static char *cmd_name069[1] = { "ダッシュグランドアッパー" } ;
static char *cmd_name070[1] = { "ターンパンチ" } ;
static char *cmd_name071[1] = { "バッファローヘッドバット" } ;
static char *cmd_name072[1] = { "クレイジーバッファロー" } ;
static char *cmd_name073[1] = { "ギガトンブロー" } ;
static char *cmd_name074[1] = { "ローリングクリスタルフラッシュ" } ;
static char *cmd_name075[1] = { "スカイハイクロー" } ;
static char *cmd_name076[1] = { "フライングバルセロナアタック" } ;
static char *cmd_name077[1] = { "イズナドロップ" } ;
static char *cmd_name078[1] = { "スカーレットテラー" } ;
static char *cmd_name079[1] = { "ローリングイズナドロップ" } ;
static char *cmd_name080[1] = { "スカーレットミラージュ" } ;
static char *cmd_name081[1] = { "レッドインパクト" } ;
static char *cmd_name082[1] = { "バックスラッシュ" } ;
static char *cmd_name083[1] = { "ショートバックスラッシュ" } ;
static char *cmd_name084[1] = { "フライングバルセロナスペシャル" } ;
CVS( static char *cmd_name290[1] = { "ピレネーリッジハウリング" } ; )
static char *cmd_name085[1] = { "タイガーショット" } ;
static char *cmd_name086[1] = { "グランドタイガーショット" } ;
static char *cmd_name087[1] = { "タイガークラッシュ" } ;
static char *cmd_name088[1] = { "タイガーアッパーカット" } ;
static char *cmd_name089[1] = { "タイガージェノサイド" } ;
static char *cmd_name090[1] = { "タイガーレイド" } ;
static char *cmd_name091[1] = { "タイガーキャノン" } ;
static char *cmd_name092[1] = { "グランドタイガーキャノン" } ;
static char *cmd_name093[1] = { "サイコバニッシュ" } ;
static char *cmd_name094[1] = { "サイコインパクト" } ;
static char *cmd_name095[1] = { "ダブルニープレス" } ;
static char *cmd_name096[1] = { "ヘッドプレス" } ;
static char *cmd_name097[1] = { "サマーソルトスカルダイバー" } ;
static char *cmd_name098[1] = { "デビルリバース" } ;
static char *cmd_name099[1] = { "ニープレスナイトメア" } ;
static char *cmd_name100[1] = { "ハートブレイクディスピアー" } ;
static char *cmd_name101[1] = { "サイコクラッシャーアタック" } ;
static char *cmd_name102[1] = { "波動掌" } ;
static char *cmd_name103[1] = { "紅桜拳" } ;
static char *cmd_name104[1] = { "桜華脚" } ;
static char *cmd_name105[1] = { "春風連脚" } ;
static char *cmd_name106[1] = { "春一旋" } ;
static char *cmd_name107[1] = { "咲桜拳" } ;
static char *cmd_name108[1] = { "(空中)春風脚" } ;
static char *cmd_name109[1] = { "乱れ桜" } ;
static char *cmd_name110[1] = { "春一番" } ;
static char *cmd_name111[1] = { "スパイラルアロー" } ;
static char *cmd_name112[1] = { "キャノンスパイク" } ;
static char *cmd_name113[1] = { "フーリガンコンビネーション(HC)" } ;
static char *cmd_name114[1] = { "フェイタルレッグツイスター" } ;
static char *cmd_name115[1] = { "クロスシザーズプレッシャー" } ;
static char *cmd_name116[1] = { "レイザーエッジスライサー" } ;
static char *cmd_name117[1] = { "アクセルスピンナックル" } ;
static char *cmd_name118[1] = { "スピンドライブスマッシャー" } ;
static char *cmd_name119[1] = { "リバースシャフトブレイカー" } ;
static char *cmd_name120[1] = { "キャノンストライク" } ;
static char *cmd_name121[1] = { "(空中)ソウルフィスト" } ;
static char *cmd_name122[1] = { "シャドウブレイド" } ;
static char *cmd_name123[1] = { "ベクタードレイン" } ;
static char *cmd_name124[1] = { "(空中)バルキリーターン" } ;
static char *cmd_name125[1] = { "(空中)ダークネスイリュージョン" } ;
static char *cmd_name126[1] = { "カーディナルブレイド" } ;
static char *cmd_name127[1] = { "豪波動拳" } ;
static char *cmd_name128[1] = { "斬空波動拳" } ;
static char *cmd_name129[1] = { "灼熱波動拳" } ;
static char *cmd_name130[1] = { "豪昇龍拳" } ;
static char *cmd_name131[1] = { "(空中)竜巻斬空脚" } ;
static char *cmd_name132[1] = { "瞬獄殺" } ;
static char *cmd_name133[1] = { "滅殺豪波動" } ;
static char *cmd_name134[1] = { "滅殺豪昇龍" } ;
static char *cmd_name135[1] = { "天魔豪斬空" } ;
static char *cmd_name136[1] = { "百式・鬼焼き" } ;
static char *cmd_name137[1] = { "弐百拾弐式・琴月  陽" } ;
static char *cmd_name138[1] = { "R.E.D.KicK(七百七式･独楽屠り)" } ;
static char *cmd_name139[1] = { "百拾四式・荒咬み" } ;
static char *cmd_name140[1] = { "百弐拾八式・九傷" } ;
static char *cmd_name141[1] = { "百弐拾七式・八錆" } ;
static char *cmd_name142[1] = { "百弐拾五式・七瀬" } ;
static char *cmd_name143[1] = { "外式・砌穿ち" } ;
static char *cmd_name144[1] = { "裏百八式・大蛇薙" } ;
static char *cmd_name145[1] = { "最終決戦奥義”無式”(三神技の壱)" } ;
static char *cmd_name146[1] = { "百八式・闇払い" } ;
static char *cmd_name147[1] = { "百壱式・朧車" } ;
static char *cmd_name148[1] = { "七拾五式  改" } ;
static char *cmd_name149[1] = { "百八式・闇払い" } ;
static char *cmd_name150[1] = { "百式・鬼焼き" } ;
static char *cmd_name151[1] = { "百弐拾七式・葵花" } ;
static char *cmd_name152[1] = { "弐百拾弐式・琴月  陰" } ;
static char *cmd_name153[1] = { "屑風" } ;
static char *cmd_name154[1] = { "裏百八式・八酒杯" } ;
static char *cmd_name155[1] = { "禁千弐百拾壱式・八稚女" } ;
static char *cmd_name156[1] = { "裏百式・鬼焔" } ;
static char *cmd_name157[1] = { "パワーウェイブ" } ;
static char *cmd_name158[1] = { "バーンナックル" } ;
static char *cmd_name159[1] = { "クラックシュート" } ;
static char *cmd_name160[1] = { "ライジングタックル" } ;
static char *cmd_name161[1] = { "パワーゲイザー" } ;
static char *cmd_name162[1] = { "バスターウルフ" } ;
static char *cmd_name163[1] = { "パワーダンク" } ;
static char *cmd_name164[1] = { "虎煌拳" } ;
static char *cmd_name165[1] = { "(空中)虎煌拳" } ;
CVS( static char *cmd_name291[1] = { "空中虎煌拳" } ; )
static char *cmd_name166[1] = { "虎咆" } ;
static char *cmd_name167[1] = { "飛燕疾風脚" } ;
static char *cmd_name168[1] = { "暫烈拳" } ;
static char *cmd_name169[1] = { "覇王翔吼拳" } ;
static char *cmd_name170[1] = { "龍虎乱舞" } ;
static char *cmd_name171[1] = { "極限流連舞拳" } ;
static char *cmd_name172[1] = { "猛虎雷神刹" } ;
static char *cmd_name173[1] = { "天地覇煌拳" } ;
static char *cmd_name174[1] = { "花蝶扇" } ;
static char *cmd_name175[1] = { "龍炎舞" } ;
static char *cmd_name176[1] = { "ムササビの舞" } ;
static char *cmd_name177[1] = { "ムササビの舞" } ;
static char *cmd_name178[1] = { "必殺忍蜂" } ;
static char *cmd_name179[1] = { "超必殺忍蜂" } ;
static char *cmd_name180[1] = { "水鳥の舞" } ;
static char *cmd_name181[1] = { "陽炎の舞" } ;
static char *cmd_name182[1] = { "不知火流奥義 紅朱雀" } ;
static char *cmd_name183[1] = { "半月斬" } ;
static char *cmd_name184[1] = { "飛翔脚" } ;
static char *cmd_name185[1] = { "飛燕斬" } ;
static char *cmd_name186[1] = { "覇気脚" } ;
static char *cmd_name187[1] = { "鳳凰脚" } ;
static char *cmd_name188[1] = { "鳳凰天舞脚" } ;
static char *cmd_name189[1] = { "空砂塵" } ;
static char *cmd_name190[1] = { "鳳凰飛天脚" } ;
static char *cmd_name191[1] = { "烈風拳" } ;
static char *cmd_name192[1] = { "ダブル烈風拳" } ;
static char *cmd_name193[1] = { "疾風拳" } ;
static char *cmd_name194[1] = { "上段当て身投げ" } ;
static char *cmd_name195[1] = { "中段当て身投げ" } ;
static char *cmd_name196[1] = { "下段当て身投げ" } ;
static char *cmd_name197[1] = { "レイジングストーム" } ;
static char *cmd_name198[1] = { "デッドリーレイブ" } ;
static char *cmd_name199[1] = { "邪影拳" } ;
static char *cmd_name200[1] = { "裁きの匕首" } ;
static char *cmd_name201[1] = { "蛇使い 上段" } ;
static char *cmd_name202[1] = { "蛇使い 中段" } ;
static char *cmd_name203[1] = { "蛇使い 下段" } ;
static char *cmd_name204[1] = { "蛇だまし" } ;
static char *cmd_name205[1] = { "サドマゾ" } ;
static char *cmd_name206[1] = { "倍返し" } ;
static char *cmd_name207[1] = { "爆弾パチキ" } ;
static char *cmd_name208[1] = { "砂かけ" } ;
static char *cmd_name209[1] = { "ギロチン" } ;
static char *cmd_name210[1] = { "ドリル" } ;
static char *cmd_name211[1] = { "毒手" } ;
static char *cmd_name212[1] = { "ヤキ入れ" } ;
static char *cmd_name213[1] = { "ジャイアントボム" } ;
static char *cmd_name214[1] = { "毒霧" } ;
static char *cmd_name215[1] = { "スーパードロップキック" } ;
static char *cmd_name216[1] = { "サンダークラッシュボム" } ;
static char *cmd_name217[1] = { "コンビネーション・ボディブロー" } ;
static char *cmd_name218[1] = { "ヘッドバッド" } ;
static char *cmd_name219[1] = { "フロントスープレックス" } ;
static char *cmd_name220[1] = { "デストラクションドロップ" } ;
static char *cmd_name221[1] = { "ファイアーブレス" } ;
static char *cmd_name222[1] = { "ジャンピングラリアットドロップ" } ;
static char *cmd_name223[1] = { "クレイジートレイン" } ;
static char *cmd_name224[1] = { "カイザーウェイブ" } ;
static char *cmd_name225[1] = { "ゴッドプレス" } ;
static char *cmd_name226[1] = { "ダークバリヤー" } ;
static char *cmd_name227[1] = { "ジェノサイドカッター" } ;
static char *cmd_name228[1] = { "ギガンテックプレッシャー" } ;
static char *cmd_name229[1] = { "ジェノサイド・ヘブン" } ;
static char *cmd_name230[1] = { "(空中)ダークスマッシュ" } ;
static char *cmd_name231[1] = { "ルガールエクスキュージョン" } ;
static char *cmd_name232[1] = { "ダークバリヤー" } ;
static char *cmd_name233[1] = { "ネイルボム" } ;
static char *cmd_name234[1] = { "ゴアフェスト" } ;
static char *cmd_name235[1] = { "ディーサイド" } ;
static char *cmd_name236[1] = { "アウトレイジ" } ;
static char *cmd_name237[1] = { "レイヴナス" } ;
static char *cmd_name238[1] = { "トランキュリティー" } ;
static char *cmd_name239[1] = { "ネガティブゲイン" } ;
static char *cmd_name240[1] = { "ウイザリングサーフェス" } ;
static char *cmd_name241[1] = { "メイヘム" } ;
static char *cmd_name242[1] = { "ディーサイド・スレイヤー" } ;
static char *cmd_name243[1] = { "雷靭拳" } ;
static char *cmd_name244[1] = { "雷靭拳・対空" } ;
static char *cmd_name245[1] = { "居合い蹴り" } ;
static char *cmd_name246[1] = { "真空片手駒" } ;
static char *cmd_name247[1] = { "雷光拳" } ;
static char *cmd_name248[1] = { "雷光拳・対空" } ;
static char *cmd_name249[1] = { "電影スパーク" } ;
static char *cmd_name250[1] = { "紅丸コレダー" } ;
static char *cmd_name251[1] = { "エレクトリッガー" } ;
static char *cmd_name252[1] = { "砕破" } ;
static char *cmd_name253[1] = { "雷煌拳" } ;
static char *cmd_name254[1] = { "百烈びんた" } ;
static char *cmd_name255[1] = { "飛燕鳳凰脚" } ;
static char *cmd_name256[1] = { "空牙(ユリちょうアッパー）" } ;
static char *cmd_name257[1] = { "裏空牙(ダブルユリちょうアッパー)" } ;
static char *cmd_name258[1] = { "飛燕烈孔" } ;
static char *cmd_name259[1] = { "ベノムストライク" } ;
static char *cmd_name260[1] = { "ダブルストライク" } ;
static char *cmd_name261[1] = { "猛襲脚" } ;
static char *cmd_name262[1] = { "飛び２段膝蹴り" } ;
static char *cmd_name263[1] = { "トラップショット" } ;
static char *cmd_name264[1] = { "イリュージョンダンス" } ;
CVS( static char *cmd_name292[1] = { "ヴァイパーストライク" } ; )
static char *cmd_name265[1] = { "サプライズローズ" } ;
static char *cmd_name266[1] = { "トルネードキック" } ;
static char *cmd_name267[1] = { "サイレントフラッシュ" } ;
static char *cmd_name268[1] = { "アンヌムツベ" } ;
static char *cmd_name269[1] = { "レラムツベ" } ;
static char *cmd_name270[1] = { "アムベヤトロ" } ;
static char *cmd_name271[1] = { "シチカプエトゥ" } ;
static char *cmd_name272[1] = { "ママハハ(鷹)につかまる" } ;
static char *cmd_name273[1] = { "ママハハ(鷹)つかまり攻撃" } ;
static char *cmd_name274[1] = { "ママハハ(鷹)から降りる" } ;
static char *cmd_name275[1] = { "シチカプアイ" } ;
static char *cmd_name276[1] = { "カムイムツベ" } ;
static char *cmd_name277[1] = { "シリコロカムイノミ" } ;
static char *cmd_name278[1] = { "シチカプカムイイルシカ" } ;
#ifndef CVS1
static char *cmd_name279[1] = { "我道拳" } ;
static char *cmd_name280[1] = { "晃龍拳" } ;
static char *cmd_name281[1] = { "(空中)断空脚" } ;
static char *cmd_name282[1] = { "震空我道拳" } ;
static char *cmd_name283[1] = { "晃龍烈火" } ;
static char *cmd_name284[1] = { "必勝無頼拳" } ;
static char *cmd_name285[1] = { "挑発伝説" } ;
static char *cmd_name286[1] = { "ハリケーンアッパー" } ;
static char *cmd_name287[1] = { "タイガーキック" } ;
static char *cmd_name288[1] = { "スラッシュキック" } ;
static char *cmd_name289[1] = { "スクリューアッパー" } ;
#endif

/* each list's */
static char **cmd_names00[7] = {	/* Ryu */
	cmd_name000, cmd_name001, cmd_name002, cmd_name003, cmd_name004, cmd_name005, cmd_name006,
} ;
static char **cmd_names01[9] = {	/* Evil Ryu */
	cmd_name000, cmd_name001, cmd_name002, cmd_name003, cmd_name007, cmd_name007, cmd_name004, cmd_name009,
	cmd_name010,
} ;
static char **cmd_names02[8] = {	/* Ken */
	cmd_name000, cmd_name002, cmd_name003, cmd_name011, cmd_name012, cmd_name013, cmd_name014, cmd_name015,
} ;
#ifdef CVS1
static char **cmd_names03[8] = {	/* Ken (extra) */
	cmd_name000, cmd_name002, cmd_name003, cmd_name016, cmd_name017, cmd_name018, cmd_name019, cmd_name020,
} ;
#else
static char **cmd_names03[8] = {	/* Ken (extra) */
	cmd_name000, cmd_name002, cmd_name003, cmd_name016, cmd_name017, cmd_name018, cmd_name019, cmd_name013,
} ;
#endif
static char **cmd_names04[7] = {	/* Chun Li */
	cmd_name021, cmd_name022, cmd_name023, cmd_name024, cmd_name025, cmd_name026, cmd_name027,
} ;
static char **cmd_names05[4] = {	/* Chun Li (extra) */
	cmd_name022, cmd_name028, cmd_name029, cmd_name030,
} ;
static char **cmd_names06[4] = {	/* Guile */
	cmd_name031, cmd_name032, cmd_name033, cmd_name034,
} ;
static char **cmd_names07[3] = {	/* Guile (extra) */
	cmd_name031, cmd_name032, cmd_name033,
} ;
static char **cmd_names08[8] = {	/* Zangief */
	cmd_name035, cmd_name036, cmd_name038, cmd_name039, cmd_name040, cmd_name041, cmd_name042, cmd_name043,
} ;
static char **cmd_names09[4] = {	/* Zangief (extra) */
	cmd_name035, cmd_name037, cmd_name039, cmd_name042,
} ;
static char **cmd_names10[7] = {	/* Dhalsim */
	cmd_name044, cmd_name045, cmd_name046, cmd_name047, cmd_name047, cmd_name048, cmd_name049,
} ;
static char **cmd_names11[6] = {	/* Dhalsim (extra) */
	cmd_name044, cmd_name045, cmd_name046, cmd_name047, cmd_name047, cmd_name050,
} ;
static char **cmd_names12[6] = {	/* Honda */
	cmd_name051, cmd_name052, cmd_name053, cmd_name054, cmd_name055, cmd_name056,
} ;
static char **cmd_names13[4] = {	/* Honda (extra) */
	cmd_name051, cmd_name052, cmd_name053, cmd_name055,
} ;
#ifdef CVS1
static char **cmd_names14[8] = {	/* Blanka */
	cmd_name057, cmd_name058, cmd_name059, cmd_name060, cmd_name064, cmd_name065, cmd_name063, cmd_name061,
} ;
#else
static char **cmd_names14[5] = {	/* Blanka */
	cmd_name058, cmd_name059, cmd_name057, cmd_name063, cmd_name061,
} ;
#endif
#ifdef CVS1
static char **cmd_names15[5] = {	/* Blanka (extra) */
	cmd_name057, cmd_name058, cmd_name064, cmd_name065, cmd_name062,
} ;
#else
static char **cmd_names15[6] = {	/* Blanka (extra) */
	cmd_name058, cmd_name060, cmd_name057, cmd_name064, cmd_name065, cmd_name062,
} ;
#endif
static char **cmd_names16[8] = {	/* Balrog */
	cmd_name066, cmd_name067, cmd_name068, cmd_name069, cmd_name070, cmd_name071, cmd_name072, cmd_name073,
} ;
static char **cmd_names17[4] = {	/* Balrog (extra) */
	cmd_name066, cmd_name067, cmd_name070, cmd_name072,
} ;
static char **cmd_names18[11] = {	/* Vega */
	cmd_name074, cmd_name075, cmd_name076, cmd_name077, cmd_name078, cmd_name082, cmd_name083, cmd_name084,
	cmd_name079, cmd_name080, cmd_name081,
} ;
static char **cmd_names19[8] = {	/* Vega (extra) */
	cmd_name074, cmd_name075, cmd_name076, cmd_name077, cmd_name078, cmd_name082, cmd_name083, cmd_name079,
} ;
static char **cmd_names20[6] = {	/* Sagat */
	cmd_name085, cmd_name086, cmd_name087, cmd_name088, cmd_name089, cmd_name090,
} ;
static char **cmd_names21[6] = {	/* Sagat (extra) */
	cmd_name085, cmd_name086, cmd_name087, cmd_name088, cmd_name091, cmd_name092,
} ;
static char **cmd_names22[8] = {	/* Bison */
	cmd_name093, cmd_name094, cmd_name095, cmd_name096, cmd_name097, cmd_name097, cmd_name099, cmd_name100,
} ;
static char **cmd_names23[6] = {	/* Bison (extra) */
	cmd_name101, cmd_name095, cmd_name096, cmd_name097, cmd_name098, cmd_name099,
} ;
static char **cmd_names24[6] = {	/* Sakura */
	cmd_name102, cmd_name103, cmd_name104, cmd_name105, cmd_name004, cmd_name106,
} ;
static char **cmd_names25[6] = {	/* Sakura (extra) */
	cmd_name000, cmd_name107, cmd_name108, cmd_name109, cmd_name004, cmd_name110,
} ;
static char **cmd_names26[8] = {	/* Cammy */
	cmd_name111, cmd_name112, cmd_name113, cmd_name114, cmd_name115, cmd_name116, cmd_name117, cmd_name118,
} ;
#ifdef CVS1
static char **cmd_names27[9] = {	/* Cammy (extra) */
	cmd_name112, cmd_name113, cmd_name114, cmd_name115, cmd_name116, cmd_name120, cmd_name120, cmd_name118,
	cmd_name119,
} ;
#else
static char **cmd_names27[5] = {	/* Cammy (extra) */
	cmd_name111, cmd_name112, cmd_name120, cmd_name118, cmd_name119,
} ;
#endif
static char **cmd_names28[6] = {	/* Morrigan */
	cmd_name121, cmd_name122, cmd_name123, cmd_name124, cmd_name126, cmd_name125,
} ;
static char **cmd_names29[11] = {	/* Akuma */
	cmd_name127, cmd_name128, cmd_name129, cmd_name130, cmd_name131, cmd_name007, cmd_name007, cmd_name133,
	cmd_name134, cmd_name135, cmd_name132,
} ;
static char **cmd_names30[10] = {	/* Kyo */
	cmd_name136, cmd_name137, cmd_name138, cmd_name139, cmd_name140, cmd_name141, cmd_name142, cmd_name143,
	cmd_name144, cmd_name145,
} ;
static char **cmd_names31[6] = {	/* Kyo (extra) */
	cmd_name146, cmd_name136, cmd_name137, cmd_name147, cmd_name148, cmd_name144,
} ;
static char **cmd_names32[7] = {	/* Iori */
	cmd_name149, cmd_name150, cmd_name151, cmd_name152, cmd_name153, cmd_name154, cmd_name155,
} ;
static char **cmd_names33[6] = {	/* Orochi Iori */
	cmd_name149, cmd_name150, cmd_name151, cmd_name152, cmd_name156, cmd_name155,
} ;
static char **cmd_names34[6] = {	/* Terry */
	cmd_name157, cmd_name158, cmd_name159, cmd_name160, cmd_name161, cmd_name162,
} ;
static char **cmd_names35[6] = {	/* Terry (extra) */
	cmd_name157, cmd_name158, cmd_name159, cmd_name163, cmd_name161, cmd_name162,
} ;
static char **cmd_names36[6] = {	/* Ryo */
	cmd_name165, cmd_name166, cmd_name167, cmd_name168, cmd_name169, cmd_name170,
} ;
static char **cmd_names37[8] = {	/* Ryo (extra) */
	cmd_name164, cmd_name166, cmd_name171, cmd_name167, cmd_name172, cmd_name169, cmd_name170, cmd_name173,
} ;
static char **cmd_names38[7] = {	/* Mai */
	cmd_name174, cmd_name175, cmd_name176, cmd_name177, cmd_name178, cmd_name179, cmd_name182,
} ;
static char **cmd_names39[7] = {	/* Mai (extra) */
	cmd_name174, cmd_name175, cmd_name176, cmd_name177, cmd_name181, cmd_name179, cmd_name180,
} ;
static char **cmd_names40[6] = {	/* Kim */
	cmd_name183, cmd_name184, cmd_name185, cmd_name186, cmd_name187, cmd_name188,
} ;
static char **cmd_names41[6] = {	/* Kim (extra) */
	cmd_name183, cmd_name184, cmd_name189, cmd_name186, cmd_name187, cmd_name190,
} ;
static char **cmd_names42[8] = {	/* Geese */
	cmd_name191, cmd_name192, cmd_name193, cmd_name194, cmd_name195, cmd_name196, cmd_name197, cmd_name198,
} ;
static char **cmd_names43[7] = {	/* Geese (extra) */
	cmd_name191, cmd_name192, cmd_name194, cmd_name195, cmd_name199, cmd_name197, cmd_name198,
} ;
static char **cmd_names44[11] = {	/* Yamazaki */
	cmd_name200, cmd_name201, cmd_name202, cmd_name203, cmd_name204, cmd_name205, cmd_name206, cmd_name211,
	cmd_name212, cmd_name209, cmd_name210,
} ;
static char **cmd_names45[11] = {	/* Yamazaki (extra) */
	cmd_name200, cmd_name201, cmd_name202, cmd_name203, cmd_name204, cmd_name205, cmd_name206, cmd_name207,
	cmd_name208, cmd_name209, cmd_name210,
} ;
static char **cmd_names46[9] = {	/* Raiden */
	cmd_name213, cmd_name214, cmd_name215, cmd_name216, cmd_name217, cmd_name218, cmd_name219, cmd_name220,
	cmd_name221,
} ;
static char **cmd_names47[7] = {	/* Raiden (extra) */
	cmd_name213, cmd_name214, cmd_name215, cmd_name216, cmd_name222, cmd_name220, cmd_name223,
} ;
static char **cmd_names48[7] = {	/* Rugal */
	cmd_name191, cmd_name224, cmd_name225, cmd_name226, cmd_name227, cmd_name228, cmd_name229,
} ;
static char **cmd_names49[6] = {	/* Rugal (extra) */
	cmd_name230, cmd_name231, cmd_name227, cmd_name232, cmd_name228, cmd_name229,
} ;
static char **cmd_names50[8] = {	/* Vice */
	cmd_name233, cmd_name234, cmd_name235, cmd_name236, cmd_name237, cmd_name238, cmd_name239, cmd_name240,
} ;
static char **cmd_names51[8] = {	/* Vice (extra) */
	cmd_name233, cmd_name241, cmd_name235, cmd_name236, cmd_name237, cmd_name242, cmd_name239, cmd_name240,
} ;
static char **cmd_names52[6] = {	/* Benimaru */
	cmd_name243, cmd_name243, cmd_name245, cmd_name246, cmd_name247, cmd_name249,
} ;
static char **cmd_names53[8] = {	/* Benimaru (extra) */
	cmd_name243, cmd_name244, cmd_name246, cmd_name245, cmd_name250, cmd_name247, cmd_name248, cmd_name251,
} ;
static char **cmd_names54[7] = {	/* Yuri */
	cmd_name164, cmd_name256, cmd_name257, cmd_name253, cmd_name254, cmd_name169, cmd_name258,
} ;
static char **cmd_names55[6] = {	/* Yuri (extra) */
	cmd_name164, cmd_name252, cmd_name253, cmd_name254, cmd_name169, cmd_name255,
} ;
static char **cmd_names56[7] = {	/* King */
	cmd_name259, cmd_name260, cmd_name265, cmd_name263, cmd_name266, cmd_name264, cmd_name267,
} ;
static char **cmd_names57[6] = {	/* King (extra) */
	cmd_name259, cmd_name261, cmd_name262, cmd_name263, cmd_name264, cmd_name260,
} ;
static char **cmd_names58[11] = {	/* Nakoruru */
	cmd_name268, cmd_name269, cmd_name270, cmd_name271, cmd_name272, cmd_name273, cmd_name274, cmd_name275,
	cmd_name276, cmd_name278, cmd_name277,
} ;
#ifndef CVS1
static char **cmd_names59[7] = {	/* Dan */
	cmd_name279, cmd_name280, cmd_name281, cmd_name282, cmd_name283, cmd_name284, cmd_name285,
} ;
static char **cmd_names60[4] = {	/* Joe */
	cmd_name286, cmd_name287, cmd_name288, cmd_name289,
} ;
#endif
char ***cmd_name_tbl[CMD_LIST_MAX] = {
	cmd_names00, cmd_names01, cmd_names02, cmd_names03, cmd_names04, cmd_names05, cmd_names06, cmd_names07,
	cmd_names08, cmd_names09, cmd_names10, cmd_names11, cmd_names12, cmd_names13, cmd_names14, cmd_names15,
	cmd_names16, cmd_names17, cmd_names18, cmd_names19, cmd_names20, cmd_names21, cmd_names22, cmd_names23,
	cmd_names24, cmd_names25, cmd_names26, cmd_names27, cmd_names28, cmd_names29, cmd_names30, cmd_names31,
	cmd_names32, cmd_names33, cmd_names34, cmd_names35, cmd_names36, cmd_names37, cmd_names38, cmd_names39,
	cmd_names40, cmd_names41, cmd_names42, cmd_names43, cmd_names44, cmd_names45, cmd_names46, cmd_names47,
	cmd_names48, cmd_names49, cmd_names50, cmd_names51, cmd_names52, cmd_names53, cmd_names54, cmd_names55,
	cmd_names56, cmd_names57, cmd_names58,
#ifndef CVS1
	cmd_names59, cmd_names60,
#endif
} ;

/* that a command takes level 3 and the max, in Japanese and in English; only the original reads it */
char *cmd_max_mes[2] = { "Ｌｖ３＆ＭＡＸ専用", VER( "Lv3 & MAX ONLY", "Ｌｖ３＆ＭＡＸ" ) } ;

/* the width of each sign and word, of a screen of 1; only the original reads it */
Float cmd_width_tbl[VER( 78, 77 )] = {
	0.1037f, 0.1037f, 0.1037f, 0.1037f, 0.1037f, 0.1037f, 0.1037f, 0.1037f, 0.1037f, 0.1037f,
	0.1037f, 0.1037f, 0.1037f, 0.1037f, 0.1037f, 0.1037f, 0.1037f, 0.1037f, 0.1037f, 0.1037f,
	0.1037f, 0.1037f, 0.1037f, 0.0644f, 0.0415f, 0.0415f, 0.1296f, 0.1037f, 0.1037f, 0.1214f,
	0.0607f, 0.0607f, 0.3643f, 0.1012f, 0.3238f, 0.2226f, 0.3643f, 0.0607f, 0.1822f, 0.1214f,
	0.3846f, 0.2837f, 0.4048f, 0.1619f, 0.4048f, 0.4453f, 0.44f, 0.2631f, 0.3441f, 0.096f,
	0.2496f, 0.192f, 0.2496f, 0.1152f, 0.288f, 0.288f, 0.288f, 0.1728f, 0.1728f, 0.096f,
	0.2496f, 0.192f, 0.2496f, 0.1152f, 0.1037f, 0.1037f, 0.1037f, 0.1037f, 0.1037f, 0.1037f,
	0.08096f, 0.1037f, 0.081f, 0.081f, 0.081f, 0.081f, 0.081f, PRO( 0.1037f )
} ;

/* the commands: the kind (1 a super, 2 one of level 3 and the max), then the signs up to 0xff */
static Uint8 cmd_data000[7] = { 0, 5, 23, 21, 33, 22, 0xff } ;	/* 波動拳 */
static Uint8 cmd_data001[3] = { 0, 13, 0xff } ;	/* 波動拳 */
static Uint8 cmd_data002[7] = { 0, 10, 23, 21, 33, 22, 0xff } ;	/* 灼熱波動拳 */
static Uint8 cmd_data003[7] = { 0, 7, 23, 21, 33, 22, 0xff } ;	/* 昇龍拳 */
static Uint8 cmd_data004[10] = { 0, 24, 29, 25, 66, 23, 27, 33, 28, 0xff } ;	/* (空中)竜巻旋風脚 */
static Uint8 cmd_data005[8] = { 1, 5, 5, 23, 21, 33, 22, 0xff } ;	/* 真空波動拳 */
static Uint8 cmd_data006[8] = { 2, 5, 5, 23, 21, 33, 22, 0xff } ;	/* 天地覇煌拳 */
static Uint8 cmd_data007[8] = { 1, 66, 66, 23, 27, 33, 28, 0xff } ;	/* 真空竜巻旋風脚 */
static Uint8 cmd_data008[10] = { 1, 66, 66, 23, 27, 33, 28, 37, 32, 0xff } ;	/* リバースシャフトブレイカー */
static Uint8 cmd_data009[8] = { 2, 66, 66, 23, 27, 33, 28, 0xff } ;	/* 疾風迅雷脚 */
static Uint8 cmd_data010[9] = { 2, 5, 1, 3, 23, 27, 33, 28, 0xff } ;	/* 真・昇龍拳 */
static Uint8 cmd_data011[9] = { 1, 5, 1, 3, 23, 27, 33, 28, 0xff } ;	/* エリアルロシアンスラム */
static Uint8 cmd_data012[3] = { 1, 6, 0xff } ;	/* 神龍拳 */
static Uint8 cmd_data013[7] = { 0, 66, 23, 27, 33, 28, 0xff } ;	/* クラックシュート */
static Uint8 cmd_data014[8] = { 1, 68, 68, 23, 21, 33, 22, 0xff } ;	/* 真空波動拳 */
static Uint8 cmd_data015[9] = { 1, 5, 1, 3, 23, 21, 33, 22, 0xff } ;	/* 滅殺豪昇龍 */
static Uint8 cmd_data016[7] = { 2, 21, 21, 2, 27, 22, 0xff } ;	/* 瞬獄殺 */
static Uint8 cmd_data017[10] = { 2, 24, 29, 25, 21, 21, 2, 27, 22, 0xff } ;	/* (空中)ダークネスイリュージョン */
static Uint8 cmd_data018[7] = { 0, 66, 23, 21, 33, 22, 0xff } ;	/* 前方転身 */
static Uint8 cmd_data019[7] = { 0, 7, 23, 27, 33, 28, 0xff } ;	/* タイガークラッシュ */
static Uint8 cmd_data020[9] = { 0, 2, 3, 1, 23, 27, 33, 28, 0xff } ;	/* 鉈落とし蹴り */
static Uint8 cmd_data021[7] = { 0, 5, 23, 27, 33, 28, 0xff } ;	/* 鎌払い蹴り */
static Uint8 cmd_data022[7] = { 0, 10, 23, 27, 33, 28, 0xff } ;	/* 大外回し蹴り */
static Uint8 cmd_data023[3] = { 0, 49, 0xff } ;	/* 稲妻かかと割り */
static Uint8 cmd_data024[6] = { 0, 27, 33, 28, 32, 0xff } ;	/* 百裂脚 */
static Uint8 cmd_data025[7] = { 0, 18, 23, 27, 33, 28, 0xff } ;	/* 天昇脚 */
static Uint8 cmd_data026[7] = { 0, 20, 23, 27, 33, 28, 0xff } ;	/* スピニングバードキック */
static Uint8 cmd_data027[10] = { 0, 24, 29, 25, 20, 23, 27, 33, 28, 0xff } ;	/* not used */
static Uint8 cmd_data028[10] = { 0, 24, 29, 25, 18, 23, 27, 33, 28, 0xff } ;	/* (空中)スピニングバードキック */
static Uint8 cmd_data029[8] = { 1, 20, 9, 23, 27, 33, 28, 0xff } ;	/* 千裂脚 */
static Uint8 cmd_data030[10] = { 1, 16, 3, 64, 65, 23, 27, 33, 28, 0xff } ;	/* 覇山天昇脚 */
static Uint8 cmd_data031[7] = { 0, 20, 23, 21, 33, 22, 0xff } ;	/* ソニックブーム */
static Uint8 cmd_data032[8] = { 1, 20, 9, 23, 21, 33, 22, 0xff } ;	/* トータルワイプアウト */
static Uint8 cmd_data033[11] = { 1, 20, 9, 23, 21, 33, 22, 24, 43, 25, 0xff } ;	/* グランドシェイブローリング */
static Uint8 cmd_data034[6] = { 0, 21, 23, 22, 35, 0xff } ;	/* ダブルラリアット */
static Uint8 cmd_data035[6] = { 0, 27, 23, 28, 35, 0xff } ;	/* クイックダブルラリアット */
static Uint8 cmd_data036[7] = { 0, 2, 23, 27, 28, 35, 0xff } ;	/* サプライズフォワード */
static Uint8 cmd_data037[7] = { 0, 69, 23, 27, 28, 35, 0xff } ;	/* サプライズバック */
static Uint8 cmd_data038[7] = { 0, 14, 23, 21, 33, 22, 0xff } ;	/* スクリューパイルドライバー */
static Uint8 cmd_data039[10] = { 0, 24, 34, 25, 14, 23, 27, 33, 28, 0xff } ;	/* アトミックスープレックス */
static Uint8 cmd_data040[7] = { 0, 14, 23, 27, 33, 28, 0xff } ;	/* フライングパワーボム */
static Uint8 cmd_data041[8] = { 1, 14, 14, 23, 21, 33, 22, 0xff } ;	/* ファイナルアトミックバスター */
static Uint8 cmd_data042[8] = { 2, 14, 14, 23, 21, 33, 22, 0xff } ;	/* 大蛇砕き */
static Uint8 cmd_data043[7] = { 0, 68, 23, 21, 33, 22, 0xff } ;	/* ヨガフレイム */
static Uint8 cmd_data044[7] = { 0, 68, 23, 27, 33, 28, 0xff } ;	/* ヨガブラスト */
static Uint8 cmd_data045[10] = { 0, 7, 24, 67, 25, 23, 21, 22, 35, 0xff } ;	/* 阿修羅閃空 */
static Uint8 cmd_data046[10] = { 0, 7, 24, 67, 25, 23, 27, 28, 35, 0xff } ;	/* 阿修羅閃空 */
static Uint8 cmd_data047[8] = { 0, 5, 5, 23, 27, 33, 28, 0xff } ;	/* ダブルストライク */
static Uint8 cmd_data048[8] = { 1, 5, 5, 23, 27, 33, 28, 0xff } ;	/* ヨガボルケイノ */
static Uint8 cmd_data049[3] = { 2, 0, 0xff } ;	/* シリコロカムイノミ */
static Uint8 cmd_data050[8] = { 1, 10, 10, 23, 21, 33, 22, 0xff } ;	/* ヨガテンペスト */
static Uint8 cmd_data051[6] = { 0, 21, 33, 22, 32, 0xff } ;	/* 百裂張り手 */
static Uint8 cmd_data052[3] = { 1, 71, 0xff } ;	/* シャウトオブアース */
static Uint8 cmd_data053[8] = { 0, 15, 3, 23, 21, 33, 22, 0xff } ;	/* ダッシュグランドストレート */
static Uint8 cmd_data054[8] = { 0, 15, 3, 23, 27, 33, 28, 0xff } ;	/* ダッシュグランドアッパー */
static Uint8 cmd_data055[3] = { 0, 50, 0xff } ;	/* ターンパンチ */
static Uint8 cmd_data056[3] = { 1, 51, 0xff } ;	/* クレイジーバッファロー */
static Uint8 cmd_data057[8] = { 2, 20, 9, 23, 27, 33, 28, 0xff } ;	/* ギガトンブロー */
static Uint8 cmd_data058[7] = { 0, 18, 23, 21, 33, 22, 0xff } ;	/* バッファローヘッドバット */
static Uint8 cmd_data059[3] = { 0, 26, 0xff } ;	/* スカイハイクロー */
static Uint8 cmd_data060[3] = { 0, 52, 0xff } ;	/* フライングバルセロナアタック */
static Uint8 cmd_data061[3] = { 0, 53, 0xff } ;	/* イズナドロップ */
static Uint8 cmd_data062[8] = { 0, 16, 2, 23, 27, 33, 28, 0xff } ;	/* スカーレットテラー */
static Uint8 cmd_data063[3] = { 1, 12, 0xff } ;	/* フライングバルセロナスペシャル */
static Uint8 cmd_data064[3] = { 1, 54, 0xff } ;	/* ローリングイズナドロップ */
static Uint8 cmd_data065[8] = { 2, 20, 9, 23, 21, 33, 22, 0xff } ;	/* レッドインパクト */
static Uint8 cmd_data066[8] = { 0, 5, 65, 23, 27, 33, 28, 0xff } ;	/* タイガークラッシュ */
static Uint8 cmd_data067[6] = { 0, 40, 21, 33, 22, 0xff } ;	/* サマーソルトスカルダイバー */
static Uint8 cmd_data068[3] = { 0, 4, 0xff } ;	/* not used */
static Uint8 cmd_data069[3] = { 0, 74, 0xff } ;	/* サマーソルトスカルダイバー */
static Uint8 cmd_data070[10] = { 0, 24, 66, 23, 27, 33, 28, 25, 72, 0xff } ;	/* 春風連脚 */
static Uint8 cmd_data071[11] = { 0, 64, 1, 3, 2, 65, 23, 21, 33, 22, 0xff } ;	/* フーリガンコンビネーション(HC) */
static Uint8 cmd_data072[3] = { 0, 56, 0xff } ;	/* フェイタルレッグツイスター */
static Uint8 cmd_data073[3] = { 0, 57, 0xff } ;	/* クロスシザーズプレッシャー */
static Uint8 cmd_data074[3] = { 0, 55, 0xff } ;	/* レイザーエッジスライサー */
#ifdef CVS1
static Uint8 cmd_data142[3] = { 0, 8, 0xff } ;	/* not used */
#endif
static Uint8 cmd_data075[3] = { 1, 75, 0xff } ;	/* (空中)バルキリーターン */
static Uint8 cmd_data076[10] = { 0, 24, 29, 25, 5, 23, 21, 33, 22, 0xff } ;	/* (空中)ソウルフィスト */
static Uint8 cmd_data077[9] = { 1, 38, 5, 5, 23, 21, 33, 22, 0xff } ;	/* 天魔豪斬空 */
static Uint8 cmd_data078[3] = { 0, 58, 0xff } ;	/* 百弐拾八式・九傷 */
static Uint8 cmd_data079[3] = { 0, 59, 0xff } ;	/* 百弐拾七式・八錆 */
static Uint8 cmd_data080[3] = { 0, 60, 0xff } ;	/* 百弐拾五式・七瀬 */
static Uint8 cmd_data081[3] = { 0, 61, 0xff } ;	/* 外式・砌穿ち */
static Uint8 cmd_data082[7] = { 0, 67, 23, 27, 33, 28, 0xff } ;	/* 龍閃脚 */
static Uint8 cmd_data083[7] = { 0, 67, 23, 21, 33, 22, 0xff } ;	/* 猛虎雷神刹 */
static Uint8 cmd_data084[11] = { 0, 5, 23, 27, 33, 28, 37, 27, 33, 28, 0xff } ;	/* 七拾五式  改 */
static Uint8 cmd_data085[8] = { 1, 66, 10, 23, 21, 33, 22, 0xff } ;	/* not used */
static Uint8 cmd_data086[11] = { 1, 66, 10, 23, 21, 33, 22, 24, 43, 25, 0xff } ;	/* 裏百八式・八酒杯 */
static Uint8 cmd_data087[11] = { 1, 66, 10, 23, 21, 33, 22, 24, 43, 25, 0xff } ;	/* 裏百八式・大蛇薙 */
static Uint8 cmd_data088[10] = { 0, 24, 66, 23, 21, 33, 22, 25, 70, 0xff } ;	/* 百弐拾七式・葵花 */
static Uint8 cmd_data089[8] = { 0, 68, 2, 23, 21, 33, 22, 0xff } ;	/* 屑風 */
static Uint8 cmd_data090[8] = { 1, 5, 68, 23, 21, 33, 22, 0xff } ;	/* 禁千弐百拾壱式・八稚女 */
static Uint8 cmd_data091[9] = { 1, 66, 64, 2, 23, 21, 33, 22, 0xff } ;	/* パワーゲイザー */
static Uint8 cmd_data092[9] = { 0, 2, 69, 2, 23, 21, 33, 22, 0xff } ;	/* 暫烈拳 */
static Uint8 cmd_data093[8] = { 1, 2, 10, 23, 21, 33, 22, 0xff } ;	/* 覇王翔吼拳 */
static Uint8 cmd_data094[9] = { 1, 2, 69, 68, 23, 27, 33, 28, 0xff } ;	/* 飛燕鳳凰脚 */
static Uint8 cmd_data095[8] = { 1, 66, 10, 23, 27, 33, 28, 0xff } ;	/* 超必殺忍蜂 */
static Uint8 cmd_data096[7] = { 0, 66, 23, 21, 33, 22, 0xff } ;	/* not used */
static Uint8 cmd_data097[3] = { 0, 62, 0xff } ;	/* 飛燕斬 */
static Uint8 cmd_data098[8] = { 0, 1, 1, 23, 27, 33, 28, 0xff } ;	/* 覇気脚 */
static Uint8 cmd_data099[9] = { 1, 66, 64, 2, 23, 27, 33, 28, 0xff } ;	/* 鳳凰脚 */
static Uint8 cmd_data100[9] = { 1, 38, 66, 66, 23, 21, 33, 22, 0xff } ;	/* 不知火流奥義 紅朱雀 */
static Uint8 cmd_data101[9] = { 1, 38, 5, 68, 23, 27, 33, 28, 0xff } ;	/* not used */
static Uint8 cmd_data102[5] = { 0, 5, 23, 21, 0xff } ;	/* 烈風拳 */
static Uint8 cmd_data103[5] = { 0, 5, 23, 22, 0xff } ;	/* ダブル烈風拳 */
static Uint8 cmd_data104[8] = { 0, 5, 23, 22, 37, 22, 32, 0xff } ;	/* 雷靭拳 */
static Uint8 cmd_data105[8] = { 0, 38, 66, 23, 21, 33, 22, 0xff } ;	/* ムササビの舞 */
static Uint8 cmd_data106[5] = { 0, 68, 23, 21, 0xff } ;	/* 上段当て身投げ */
static Uint8 cmd_data107[5] = { 0, 68, 23, 22, 0xff } ;	/* 中段当て身投げ */
static Uint8 cmd_data108[5] = { 0, 68, 23, 27, 0xff } ;	/* 下段当て身投げ */
static Uint8 cmd_data109[9] = { 1, 64, 68, 3, 23, 21, 33, 22, 0xff } ;	/* レイジングストーム */
static Uint8 cmd_data110[3] = { 2, 63, 0xff } ;	/* デッドリーレイブ */
static Uint8 cmd_data111[8] = { 0, 66, 23, 21, 24, 43, 25, 0xff } ;	/* 蛇使い 上段 */
static Uint8 cmd_data112[8] = { 0, 66, 23, 22, 24, 43, 25, 0xff } ;	/* 蛇使い 中段 */
static Uint8 cmd_data113[8] = { 0, 66, 23, 27, 24, 43, 25, 0xff } ;	/* 蛇使い 下段 */
static Uint8 cmd_data114[4] = { 0, 44, 28, 0xff } ;	/* 蛇だまし */
#ifdef CVS1
static Uint8 cmd_data115[11] = { 1, 2, 69, 64, 1, 3, 23, 21, 33, 22, 0xff } ;	/* ギロチン */
#else
static Uint8 cmd_data115[12] = { 1, 2, 69, 64, 1, 3, 2, 23, 21, 33, 22, 0xff } ;	/* not used */
#endif
static Uint8 cmd_data116[3] = { 1, 73, 0xff } ;	/* ドリル */
static Uint8 cmd_data117[3] = { 1, 11, 0xff } ;	/* ドリル */
static Uint8 cmd_data118[10] = { 0, 67, 23, 21, 33, 22, 24, 43, 25, 0xff } ;	/* 毒手 */
static Uint8 cmd_data119[6] = { 0, 27, 33, 28, 36, 0xff } ;	/* スーパードロップキック */
static Uint8 cmd_data120[8] = { 0, 45, 66, 23, 21, 33, 22, 0xff } ;	/* ヘッドバッド */
static Uint8 cmd_data121[8] = { 0, 45, 66, 23, 27, 33, 28, 0xff } ;	/* フロントスープレックス */
static Uint8 cmd_data122[8] = { 1, 14, 14, 23, 27, 33, 28, 0xff } ;	/* デストラクションドロップ */
static Uint8 cmd_data123[11] = { 0, 2, 10, 23, 21, 33, 22, 24, 43, 25, 0xff } ;	/* カイザーウェイブ */
static Uint8 cmd_data124[8] = { 1, 68, 68, 23, 27, 33, 28, 0xff } ;	/* ネガティブゲイン */
static Uint8 cmd_data125[8] = { 1, 5, 68, 23, 27, 33, 28, 0xff } ;	/* イリュージョンダンス */
static Uint8 cmd_data126[11] = { 1, 2, 69, 2, 3, 1, 23, 27, 33, 28, 0xff } ;	/* ダブルストライク */
static Uint8 cmd_data127[6] = { 0, 47, 7, 23, 22, 0xff } ;	/* 裏空牙(ダブルユリちょうアッパー) */
static Uint8 cmd_data128[9] = { 0, 69, 64, 1, 23, 21, 33, 22, 0xff } ;	/* アンヌムツベ */
static Uint8 cmd_data129[8] = { 0, 48, 21, 33, 22, 33, 27, 0xff } ;	/* ママハハ(鷹)つかまり攻撃 */
static Uint8 cmd_data130[4] = { 0, 48, 28, 0xff } ;	/* ママハハ(鷹)から降りる */
static Uint8 cmd_data131[8] = { 0, 48, 5, 23, 21, 33, 22, 0xff } ;	/* シチカプアイ */
static Uint8 cmd_data132[8] = { 0, 48, 66, 23, 21, 33, 22, 0xff } ;	/* カムイムツベ */
static Uint8 cmd_data133[8] = { 1, 66, 66, 23, 21, 33, 22, 0xff } ;	/* 電影スパーク */
static Uint8 cmd_data134[8] = { 0, 38, 5, 23, 27, 33, 28, 0xff } ;	/* 飛翔脚 */
static Uint8 cmd_data135[8] = { 0, 38, 5, 23, 21, 33, 22, 0xff } ;	/* 斬空波動拳 */
static Uint8 cmd_data136[8] = { 0, 38, 66, 23, 27, 33, 28, 0xff } ;	/* 桜華脚 */
static Uint8 cmd_data137[9] = { 1, 38, 5, 68, 23, 27, 33, 28, 0xff } ;	/* 鳳凰天舞脚 */
static Uint8 cmd_data138[3] = { 0, 76, 0xff } ;	/* 真空片手駒 */
#ifndef CVS1
static Uint8 cmd_data139[8] = { 1, 5, 5, 23, 27, 23, 78, 0xff } ;	/* 挑発伝説 */
static Uint8 cmd_data140[5] = { 0, 5, 23, 78, 0xff } ;	/* not used */
static Uint8 cmd_data141[5] = { 0, 66, 23, 78, 0xff } ;	/* not used */
#endif

/* each list's */
static Uint8 *cmd_datas00[7] = {	/* Ryu */
	cmd_data000, cmd_data002, cmd_data003, cmd_data004, cmd_data005, cmd_data007, cmd_data010,
} ;
static Uint8 *cmd_datas01[9] = {	/* Evil Ryu */
	cmd_data000, cmd_data002, cmd_data003, cmd_data004, cmd_data045, cmd_data046, cmd_data014, cmd_data015,
	cmd_data016,
} ;
#ifdef CVS1
static Uint8 *cmd_datas02[8] = {	/* Ken */
	cmd_data000, cmd_data003, cmd_data004, cmd_data018, cmd_data019, cmd_data015, cmd_data012, cmd_data009,
} ;
#else
static Uint8 *cmd_datas02[8] = {	/* Ken */
	cmd_data000, cmd_data003, cmd_data004, cmd_data018, cmd_data082, cmd_data015, cmd_data012, cmd_data009,
} ;
#endif
static Uint8 *cmd_datas03[8] = {	/* Ken (extra) */
	cmd_data000, cmd_data003, cmd_data004, cmd_data020, cmd_data021, cmd_data022, cmd_data023, cmd_data015,
} ;
static Uint8 *cmd_datas04[7] = {	/* Chun Li */
	cmd_data002, cmd_data024, cmd_data025, cmd_data026, cmd_data005, cmd_data029, cmd_data030,
} ;
static Uint8 *cmd_datas05[4] = {	/* Chun Li (extra) */
	cmd_data024, cmd_data028, cmd_data029, cmd_data030,
} ;
static Uint8 *cmd_datas06[4] = {	/* Guile */
	cmd_data031, cmd_data025, cmd_data030, cmd_data032,
} ;
static Uint8 *cmd_datas07[3] = {	/* Guile (extra) */
	cmd_data031, cmd_data025, cmd_data030,
} ;
static Uint8 *cmd_datas08[8] = {	/* Zangief */
	cmd_data034, cmd_data035, cmd_data003, cmd_data038, cmd_data039, cmd_data040, cmd_data041, cmd_data011,
} ;
static Uint8 *cmd_datas09[4] = {	/* Zangief (extra) */
	cmd_data034, cmd_data035, cmd_data038, cmd_data041,
} ;
static Uint8 *cmd_datas10[7] = {	/* Dhalsim */
	cmd_data000, cmd_data043, cmd_data044, cmd_data045, cmd_data046, cmd_data048, cmd_data005,
} ;
static Uint8 *cmd_datas11[6] = {	/* Dhalsim (extra) */
	cmd_data000, cmd_data002, cmd_data022, cmd_data045, cmd_data046, cmd_data050,
} ;
static Uint8 *cmd_datas12[6] = {	/* Honda */
	cmd_data051, cmd_data031, cmd_data025, cmd_data038, cmd_data032, cmd_data042,
} ;
static Uint8 *cmd_datas13[4] = {	/* Honda (extra) */
	cmd_data051, cmd_data031, cmd_data025, cmd_data032,
} ;
#ifdef CVS1
static Uint8 *cmd_datas14[8] = {	/* Blanka */
	cmd_data051, cmd_data031, cmd_data026, cmd_data025, cmd_data036, cmd_data037, cmd_data032, cmd_data052,
} ;
#else
static Uint8 *cmd_datas14[5] = {	/* Blanka */
	cmd_data031, cmd_data026, cmd_data051, cmd_data032, cmd_data052,
} ;
#endif
#ifdef CVS1
static Uint8 *cmd_datas15[5] = {	/* Blanka (extra) */
	cmd_data051, cmd_data031, cmd_data036, cmd_data037, cmd_data033,
} ;
#else
static Uint8 *cmd_datas15[6] = {	/* Blanka (extra) */
	cmd_data031, cmd_data025, cmd_data051, cmd_data036, cmd_data037, cmd_data033,
} ;
#endif
static Uint8 *cmd_datas16[8] = {	/* Balrog */
	cmd_data031, cmd_data026, cmd_data053, cmd_data054, cmd_data055, cmd_data058, cmd_data056, cmd_data057,
} ;
static Uint8 *cmd_datas17[4] = {	/* Balrog (extra) */
	cmd_data031, cmd_data026, cmd_data055, cmd_data056,
} ;
static Uint8 *cmd_datas18[11] = {	/* Vega */
	cmd_data031, cmd_data059, cmd_data060, cmd_data061, cmd_data062, cmd_data034, cmd_data035, cmd_data063,
	cmd_data064, cmd_data029, cmd_data065,
} ;
static Uint8 *cmd_datas19[8] = {	/* Vega (extra) */
	cmd_data031, cmd_data059, cmd_data060, cmd_data061, cmd_data062, cmd_data034, cmd_data035, cmd_data064,
} ;
static Uint8 *cmd_datas20[6] = {	/* Sagat */
	cmd_data000, cmd_data021, cmd_data019, cmd_data003, cmd_data005, cmd_data007,
} ;
static Uint8 *cmd_datas21[6] = {	/* Sagat (extra) */
	cmd_data000, cmd_data021, cmd_data066, cmd_data003, cmd_data005, cmd_data048,
} ;
#ifdef CVS1
static Uint8 *cmd_datas22[8] = {	/* Bison */
	cmd_data003, cmd_data031, cmd_data026, cmd_data025, cmd_data067, cmd_data068, cmd_data029, cmd_data032,
} ;
#else
static Uint8 *cmd_datas22[8] = {	/* Bison */
	cmd_data003, cmd_data031, cmd_data026, cmd_data025, cmd_data067, cmd_data069, cmd_data029, cmd_data032,
} ;
#endif
static Uint8 *cmd_datas23[6] = {	/* Bison (extra) */
	cmd_data031, cmd_data026, cmd_data025, cmd_data067, cmd_data069, cmd_data029,
} ;
static Uint8 *cmd_datas24[6] = {	/* Sakura */
	cmd_data000, cmd_data003, cmd_data136, cmd_data070, cmd_data005, cmd_data007,
} ;
static Uint8 *cmd_datas25[6] = {	/* Sakura (extra) */
	cmd_data001, cmd_data003, cmd_data004, cmd_data048, cmd_data005, cmd_data007,
} ;
static Uint8 *cmd_datas26[8] = {	/* Cammy */
	cmd_data021, cmd_data019, cmd_data071, cmd_data072, cmd_data073, cmd_data074, cmd_data043, cmd_data011,
} ;
#ifdef CVS1
static Uint8 *cmd_datas27[9] = {	/* Cammy (extra) */
	cmd_data019, cmd_data071, cmd_data072, cmd_data073, cmd_data074, cmd_data142, cmd_data136, cmd_data011,
	cmd_data008,
} ;
#else
static Uint8 *cmd_datas27[5] = {	/* Cammy (extra) */
	cmd_data021, cmd_data019, cmd_data136, cmd_data011, cmd_data008,
} ;
#endif
static Uint8 *cmd_datas28[6] = {	/* Morrigan */
	cmd_data076, cmd_data003, cmd_data043, cmd_data075, cmd_data015, cmd_data017,
} ;
static Uint8 *cmd_datas29[11] = {	/* Akuma */
	cmd_data000, cmd_data135, cmd_data043, cmd_data003, cmd_data004, cmd_data045, cmd_data046, cmd_data014,
	cmd_data015, cmd_data077, cmd_data016,
} ;
static Uint8 *cmd_datas30[10] = {	/* Kyo */
	cmd_data003, cmd_data044, cmd_data082, cmd_data000, cmd_data078, cmd_data079, cmd_data080, cmd_data081,
	cmd_data087, cmd_data005,
} ;
static Uint8 *cmd_datas31[6] = {	/* Kyo (extra) */
	cmd_data000, cmd_data003, cmd_data044, cmd_data082, cmd_data084, cmd_data087,
} ;
static Uint8 *cmd_datas32[7] = {	/* Iori */
	cmd_data000, cmd_data003, cmd_data088, cmd_data044, cmd_data089, cmd_data086, cmd_data090,
} ;
static Uint8 *cmd_datas33[6] = {	/* Orochi Iori */
	cmd_data000, cmd_data003, cmd_data088, cmd_data044, cmd_data015, cmd_data090,
} ;
static Uint8 *cmd_datas34[6] = {	/* Terry */
	cmd_data000, cmd_data018, cmd_data013, cmd_data058, cmd_data091, cmd_data048,
} ;
static Uint8 *cmd_datas35[6] = {	/* Terry (extra) */
	cmd_data000, cmd_data018, cmd_data013, cmd_data019, cmd_data091, cmd_data048,
} ;
static Uint8 *cmd_datas36[6] = {	/* Ryo */
	cmd_data076, cmd_data003, cmd_data062, cmd_data092, cmd_data093, cmd_data090,
} ;
static Uint8 *cmd_datas37[8] = {	/* Ryo (extra) */
	cmd_data000, cmd_data003, cmd_data043, cmd_data062, cmd_data083, cmd_data093, cmd_data090, cmd_data006,
} ;
static Uint8 *cmd_datas38[7] = {	/* Mai */
	cmd_data000, cmd_data018, cmd_data105, cmd_data058, cmd_data022, cmd_data095, cmd_data100,
} ;
static Uint8 *cmd_datas39[7] = {	/* Mai (extra) */
	cmd_data000, cmd_data018, cmd_data105, cmd_data058, cmd_data025, cmd_data095, cmd_data005,
} ;
static Uint8 *cmd_datas40[6] = {	/* Kim */
	cmd_data013, cmd_data134, cmd_data097, cmd_data098, cmd_data099, cmd_data137,
} ;
static Uint8 *cmd_datas41[6] = {	/* Kim (extra) */
	cmd_data013, cmd_data134, cmd_data058, cmd_data098, cmd_data099, cmd_data048,
} ;
static Uint8 *cmd_datas42[8] = {	/* Geese */
	cmd_data102, cmd_data103, cmd_data105, cmd_data106, cmd_data107, cmd_data108, cmd_data109, cmd_data110,
} ;
static Uint8 *cmd_datas43[7] = {	/* Geese (extra) */
	cmd_data102, cmd_data103, cmd_data106, cmd_data107, cmd_data044, cmd_data109, cmd_data110,
} ;
#ifdef CVS1
static Uint8 *cmd_datas44[11] = {	/* Yamazaki */
	cmd_data003, cmd_data111, cmd_data112, cmd_data113, cmd_data114, cmd_data022, cmd_data000, cmd_data118,
	cmd_data019, cmd_data115, cmd_data116,
} ;
#else
static Uint8 *cmd_datas44[11] = {	/* Yamazaki */
	cmd_data003, cmd_data111, cmd_data112, cmd_data113, cmd_data114, cmd_data022, cmd_data000, cmd_data118,
	cmd_data019, cmd_data093, cmd_data116,
} ;
#endif
static Uint8 *cmd_datas45[11] = {	/* Yamazaki (extra) */
	cmd_data003, cmd_data111, cmd_data112, cmd_data113, cmd_data114, cmd_data022, cmd_data000, cmd_data089,
	cmd_data019, cmd_data005, cmd_data117,
} ;
static Uint8 *cmd_datas46[9] = {	/* Raiden */
	cmd_data031, cmd_data043, cmd_data119, cmd_data040, cmd_data083, cmd_data120, cmd_data121, cmd_data122,
	cmd_data014,
} ;
static Uint8 *cmd_datas47[7] = {	/* Raiden (extra) */
	cmd_data031, cmd_data043, cmd_data119, cmd_data040, cmd_data003, cmd_data122, cmd_data005,
} ;
static Uint8 *cmd_datas48[7] = {	/* Rugal */
	cmd_data000, cmd_data123, cmd_data043, cmd_data022, cmd_data019, cmd_data090, cmd_data048,
} ;
static Uint8 *cmd_datas49[6] = {	/* Rugal (extra) */
	cmd_data076, cmd_data043, cmd_data019, cmd_data022, cmd_data090, cmd_data048,
} ;
static Uint8 *cmd_datas50[8] = {	/* Vice */
	cmd_data002, cmd_data089, cmd_data022, cmd_data013, cmd_data136, cmd_data019, cmd_data124, cmd_data005,
} ;
static Uint8 *cmd_datas51[8] = {	/* Vice (extra) */
	cmd_data002, cmd_data018, cmd_data022, cmd_data013, cmd_data136, cmd_data019, cmd_data124, cmd_data005,
} ;
static Uint8 *cmd_datas52[6] = {	/* Benimaru */
	cmd_data102, cmd_data104, cmd_data021, cmd_data138, cmd_data005, cmd_data133,
} ;
static Uint8 *cmd_datas53[8] = {	/* Benimaru (extra) */
	cmd_data000, cmd_data003, cmd_data044, cmd_data021, cmd_data089, cmd_data005, cmd_data048, cmd_data014,
} ;
static Uint8 *cmd_datas54[7] = {	/* Yuri */
	cmd_data000, cmd_data003, cmd_data127, cmd_data021, cmd_data044, cmd_data093, cmd_data015,
} ;
static Uint8 *cmd_datas55[6] = {	/* Yuri (extra) */
	cmd_data000, cmd_data018, cmd_data021, cmd_data092, cmd_data093, cmd_data094,
} ;
static Uint8 *cmd_datas56[7] = {	/* King */
	cmd_data021, cmd_data047, cmd_data019, cmd_data082, cmd_data044, cmd_data125, cmd_data007,
} ;
static Uint8 *cmd_datas57[6] = {	/* King (extra) */
	cmd_data021, cmd_data013, cmd_data019, cmd_data082, cmd_data125, cmd_data126,
} ;
static Uint8 *cmd_datas58[11] = {	/* Nakoruru */
	cmd_data128, cmd_data000, cmd_data043, cmd_data022, cmd_data013, cmd_data129, cmd_data130, cmd_data131,
	cmd_data132, cmd_data014, cmd_data049,
} ;
#ifndef CVS1
static Uint8 *cmd_datas59[7] = {	/* Dan */
	cmd_data000, cmd_data003, cmd_data004, cmd_data005, cmd_data048, cmd_data007, cmd_data139,
} ;
static Uint8 *cmd_datas60[4] = {	/* Joe */
	cmd_data002, cmd_data019, cmd_data022, cmd_data005,
} ;
#endif
Uint8 **cmd_data_tbl[CMD_LIST_MAX] = {
	cmd_datas00, cmd_datas01, cmd_datas02, cmd_datas03, cmd_datas04, cmd_datas05, cmd_datas06, cmd_datas07,
	cmd_datas08, cmd_datas09, cmd_datas10, cmd_datas11, cmd_datas12, cmd_datas13, cmd_datas14, cmd_datas15,
	cmd_datas16, cmd_datas17, cmd_datas18, cmd_datas19, cmd_datas20, cmd_datas21, cmd_datas22, cmd_datas23,
	cmd_datas24, cmd_datas25, cmd_datas26, cmd_datas27, cmd_datas28, cmd_datas29, cmd_datas30, cmd_datas31,
	cmd_datas32, cmd_datas33, cmd_datas34, cmd_datas35, cmd_datas36, cmd_datas37, cmd_datas38, cmd_datas39,
	cmd_datas40, cmd_datas41, cmd_datas42, cmd_datas43, cmd_datas44, cmd_datas45, cmd_datas46, cmd_datas47,
	cmd_datas48, cmd_datas49, cmd_datas50, cmd_datas51, cmd_datas52, cmd_datas53, cmd_datas54, cmd_datas55,
	cmd_datas56, cmd_datas57, cmd_datas58,
#ifndef CVS1
	cmd_datas59, cmd_datas60,
#endif
} ;

/* the commands of each list */
Sint8 cmd_num_tbl[CMD_LIST_MAX] = {
	7, 9, 8, 8, 7, 4, 4, 3, 8, 4, 7, 6, 6, 4, VER( 5, 8 ), VER( 6, 5 ),
	8, 4, 11, 8, 6, 6, 8, 6, 6, 6, 8, VER( 5, 9 ), 6, 11, 10, 6,
	7, 6, 6, 6, 6, 8, 7, 7, 6, 6, 8, 7, 11, 11, 9, 7,
	7, 6, 8, 8, 6, 8, 7, 6, 7, 6, 11,
#ifndef CVS1
	7, 4,
#endif
} ;
#else
/* the western discs': the names in romaji and English, many on two lines, and the signs of commands other
   than the Japanese versions' */

/* the three lines over each list, a fighter's extra version having its own */
static char *cmd_head00[3] = { "　", "　　　ＲＹＵ", "　" } ;
static char *cmd_head01[3] = { "　　ＥＸＴＲＡ", "　　　ＲＹＵ", "　" } ;
static char *cmd_head02[3] = { "　", "　　　ＫＥＮ", "　" } ;
static char *cmd_head03[3] = { "　　ＥＸＴＲＡ", "　　　ＫＥＮ", "　" } ;
static char *cmd_head04[3] = { "　", "　ＣＨＵＮ－ＬＩ", "　" } ;
static char *cmd_head05[3] = { "　　ＥＸＴＲＡ", "　ＣＨＵＮ－ＬＩ", "\t" } ;
static char *cmd_head06[3] = { "　", "　　ＧＵＩＬＥ", "　" } ;
static char *cmd_head07[3] = { "　　ＥＸＴＲＡ", "　　ＧＵＩＬＥ", "\t" } ;
static char *cmd_head08[3] = { "　", "　ＺＡＮＧＩＥＦ", "　" } ;
static char *cmd_head09[3] = { "　　ＥＸＴＲＡ", "　ＺＡＮＧＩＥＦ", "\t" } ;
static char *cmd_head10[3] = { "　", "　ＤＨＡＬＳＩＭ", "　" } ;
static char *cmd_head11[3] = { "　　ＥＸＴＲＡ", "　ＤＨＡＬＳＩＭ", "\t" } ;
static char *cmd_head12[3] = { "　", "　Ｅ．ＨＯＮＤＡ", "　" } ;
static char *cmd_head13[3] = { "　　ＥＸＴＲＡ", "　Ｅ．ＨＯＮＤＡ", "\t" } ;
static char *cmd_head14[3] = { "　", "　ＢＬＡＮＫＡ", "　" } ;
static char *cmd_head15[3] = { "　　ＥＸＴＲＡ", "　ＢＬＡＮＫＡ", "\t" } ;
static char *cmd_head16[3] = { "　", "　ＢＡＬＲＯＧ", "　" } ;
static char *cmd_head17[3] = { "　　ＥＸＴＲＡ", "　ＢＡＬＲＯＧ", "\t" } ;
static char *cmd_head18[3] = { "　", "　　ＶＥＧＡ", "　" } ;
static char *cmd_head19[3] = { "　　ＥＸＴＲＡ", "　　ＶＥＧＡ", "\t" } ;
static char *cmd_head20[3] = { "　", "　　ＳＡＧＡＴ", "　" } ;
static char *cmd_head21[3] = { "　　ＥＸＴＲＡ", "　　ＳＡＧＡＴ", "\t" } ;
static char *cmd_head22[3] = { "　", "　Ｍ．ＢＩＳＯＮ", "　" } ;
static char *cmd_head23[3] = { "　　ＥＸＴＲＡ", "　Ｍ．ＢＩＳＯＮ", "\t" } ;
static char *cmd_head24[3] = { "　", "　ＳＡＫＵＲＡ", "　" } ;
static char *cmd_head25[3] = { "　　ＥＸＴＲＡ", "　ＳＡＫＵＲＡ", "\t" } ;
static char *cmd_head26[3] = { "　", "　　ＣＡＭＭＹ", "　" } ;
static char *cmd_head27[3] = { "　　ＥＸＴＲＡ", "　　ＣＡＭＭＹ", "\t" } ;
static char *cmd_head28[3] = { "　", "ＭＯＲＲＩＧＡＮ", "　" } ;
static char *cmd_head29[3] = { "　", "　　ＡＫＵＭＡ", "　" } ;
static char *cmd_head30[3] = { "　", "　　　ＫＹＯ", "　" } ;
static char *cmd_head31[3] = { "　　ＥＸＴＲＡ", "　　　ＫＹＯ", "\t" } ;
static char *cmd_head32[3] = { "　", "　　ＩＯＲＩ", "　" } ;
static char *cmd_head33[3] = { "　　ＥＸＴＲＡ", "　　ＩＯＲＩ", "　" } ;
static char *cmd_head34[3] = { "　", "　　ＴＥＲＲＹ", "　" } ;
static char *cmd_head35[3] = { "　　ＥＸＴＲＡ", "　　ＴＥＲＲＹ", "\t" } ;
static char *cmd_head36[3] = { "　", "　　　ＲＹＯ", "　" } ;
static char *cmd_head37[3] = { "　　ＥＸＴＲＡ", "　　　ＲＹＯ", "\t" } ;
static char *cmd_head38[3] = { "　", "　　　ＭＡＩ", "　" } ;
static char *cmd_head39[3] = { "　　ＥＸＴＲＡ", "　　　ＭＡＩ", "　" } ;
static char *cmd_head40[3] = { "　", "　　　ＫＩＭ", "　" } ;
static char *cmd_head41[3] = { "　　ＥＸＴＲＡ", "　　　ＫＩＭ", "\t" } ;
static char *cmd_head42[3] = { "　", "　　ＧＥＥＳＥ", "　" } ;
static char *cmd_head43[3] = { "　　ＥＸＴＲＡ", "　　ＧＥＥＳＥ", "\t" } ;
static char *cmd_head44[3] = { "　", "ＹＡＭＡＺＡＫＩ", "　" } ;
static char *cmd_head45[3] = { "　　ＥＸＴＲＡ", "ＹＡＭＡＺＡＫＩ", "\t" } ;
static char *cmd_head46[3] = { "　", "　ＲＡＩＤＥＮ", "　" } ;
static char *cmd_head47[3] = { "　　ＥＸＴＲＡ", "　ＲＡＩＤＥＮ", "\t" } ;
static char *cmd_head48[3] = { "　", "　　ＲＵＧＡＬ", "　" } ;
static char *cmd_head49[3] = { "　　ＥＸＴＲＡ", "　　ＲＵＧＡＬ", "\t" } ;
static char *cmd_head50[3] = { "　", "　　ＶＩＣＥ", "　" } ;
static char *cmd_head51[3] = { "　　ＥＸＴＲＡ", "　　ＶＩＣＥ", "\t" } ;
static char *cmd_head52[3] = { "　", "ＢＥＮＩＭＡＲＵ", "　" } ;
static char *cmd_head53[3] = { "　　ＥＸＴＲＡ", "ＢＥＮＩＭＡＲＵ", "\t" } ;
static char *cmd_head54[3] = { "　", "　　ＹＵＲＩ", "　" } ;
static char *cmd_head55[3] = { "　　ＥＸＴＲＡ", "　　ＹＵＲＩ", "\t" } ;
static char *cmd_head56[3] = { "　", "　　ＫＩＮＧ", "　" } ;
static char *cmd_head57[3] = { "　　ＥＸＴＲＡ", "　　ＫＩＮＧ", "\t" } ;
static char *cmd_head58[3] = { "　", "ＮＡＫＯＲＵＲＵ", "　" } ;
char **cmd_head_tbl[CMD_LIST_MAX] = {
	cmd_head00, cmd_head01, cmd_head02, cmd_head03, cmd_head04, cmd_head05, cmd_head06, cmd_head07,
	cmd_head08, cmd_head09, cmd_head10, cmd_head11, cmd_head12, cmd_head13, cmd_head14, cmd_head15,
	cmd_head16, cmd_head17, cmd_head18, cmd_head19, cmd_head20, cmd_head21, cmd_head22, cmd_head23,
	cmd_head24, cmd_head25, cmd_head26, cmd_head27, cmd_head28, cmd_head29, cmd_head30, cmd_head31,
	cmd_head32, cmd_head33, cmd_head34, cmd_head35, cmd_head36, cmd_head37, cmd_head38, cmd_head39,
	cmd_head40, cmd_head41, cmd_head42, cmd_head43, cmd_head44, cmd_head45, cmd_head46, cmd_head47,
	cmd_head48, cmd_head49, cmd_head50, cmd_head51, cmd_head52, cmd_head53, cmd_head54, cmd_head55,
	cmd_head56, cmd_head57, cmd_head58,
} ;

/* the commands' names */
static char *cmd_name000[1] = { "Hadouken" } ;
static char *cmd_name001[1] = { "Shakunetsu Hadouken" } ;
static char *cmd_name002[1] = { "Shouryuken" } ;
static char *cmd_name003[2] = { "（Air）", "Tatsumaki Senpukyaku" } ;
static char *cmd_name004[1] = { "Shinku Hadouken" } ;
static char *cmd_name005[2] = { "Shinku Tatsumaki", " Senpukyaku" } ;
static char *cmd_name006[1] = { "Shin Shouryuken" } ;
static char *cmd_name007[2] = { "Ashura Senku", "Messatsu Gouhadou" } ;
static char *cmd_name008[1] = { "Messatsu Goushouryu" } ;
static char *cmd_name009[1] = { "Shungokusatsu" } ;
static char *cmd_name010[1] = { "Front Rolling Move" } ;
static char *cmd_name011[1] = { "Ryusenkyaku" } ;
static char *cmd_name012[1] = { "Shouryureppa" } ;
static char *cmd_name013[1] = { "Shinryuken" } ;
static char *cmd_name014[1] = { "Shippu Jinraikyaku" } ;
static char *cmd_name015[1] = { "Nataotoshi Kick" } ;
static char *cmd_name016[1] = { "Kamabarai Kick" } ;
static char *cmd_name017[1] = { "Oosotomawashi Kick" } ;
static char *cmd_name018[1] = { "Inazuma Kakato Kick" } ;
static char *cmd_name019[1] = { "Kikouken" } ;
static char *cmd_name020[1] = { "Hyakuretsukyaku" } ;
static char *cmd_name021[1] = { "Tenshoukyaku" } ;
static char *cmd_name022[1] = { "Spinning Bird Kick" } ;
static char *cmd_name023[1] = { "Kikoushou" } ;
static char *cmd_name024[1] = { "Senretsukyaku" } ;
static char *cmd_name025[1] = { "Hazan Tenshoukyaku" } ;
static char *cmd_name026[2] = { "（Air）", "Spinning Bird Kick" } ;
static char *cmd_name027[1] = { "Senretsukyaku" } ;
static char *cmd_name028[1] = { "Spinning Hornet Kick" } ;
static char *cmd_name029[1] = { "Sonic Boom" } ;
static char *cmd_name030[1] = { "Somersault Kick" } ;
static char *cmd_name031[1] = { "Somersault Strike" } ;
static char *cmd_name032[1] = { "Total Wipeout" } ;
static char *cmd_name033[1] = { "Double Lariat" } ;
static char *cmd_name034[1] = { "Quick Double Lariat" } ;
static char *cmd_name035[1] = { "High Speed Double Lariat" } ;
static char *cmd_name036[1] = { "Vanishing Flat" } ;
static char *cmd_name037[1] = { "Screw Pile Driver" } ;
static char *cmd_name038[1] = { "Atomic Suplex" } ;
static char *cmd_name039[1] = { "Flying Power Bomb" } ;
static char *cmd_name040[1] = { "Final Atomic Buster" } ;
static char *cmd_name041[1] = { "Aerial Russian Slam" } ;
static char *cmd_name042[1] = { "Yoga Fire" } ;
static char *cmd_name043[1] = { "Yoga Flame" } ;
static char *cmd_name044[1] = { "Yoga Blast" } ;
static char *cmd_name045[1] = { "Yoga Teleport" } ;
static char *cmd_name046[1] = { "Yoga Volcano" } ;
static char *cmd_name047[1] = { "Yoga Stream" } ;
static char *cmd_name048[1] = { "Yoga Tempest" } ;
static char *cmd_name049[1] = { "Hyakuretsu Harite" } ;
static char *cmd_name050[1] = { "Super Zutsuki" } ;
static char *cmd_name051[1] = { "Super Hyakkan Otoshi" } ;
static char *cmd_name052[1] = { "Ooichou Nage" } ;
static char *cmd_name053[1] = { "Onimusou" } ;
static char *cmd_name054[1] = { "Orochi Kudaki" } ;
static char *cmd_name055[1] = { "Electric Thunder" } ;
static char *cmd_name056[1] = { "Rolling Attack" } ;
static char *cmd_name057[1] = { "Back Step Rolling" } ;
static char *cmd_name058[1] = { "Vertical Rolling" } ;
static char *cmd_name059[1] = { "Shout of Earth" } ;
static char *cmd_name060[1] = { "Ground Shave Rolling" } ;
static char *cmd_name061[1] = { "Direct Lightning" } ;
static char *cmd_name062[1] = { "Surprise Forward" } ;
static char *cmd_name063[1] = { "Surprise Back" } ;
static char *cmd_name064[1] = { "Dash Straight" } ;
static char *cmd_name065[1] = { "Dash Uppercut" } ;
static char *cmd_name066[1] = { "Dash Ground Straight" } ;
static char *cmd_name067[1] = { "Dash Ground Uppercut" } ;
static char *cmd_name068[1] = { "Turn Punch" } ;
static char *cmd_name069[1] = { "Buffalo Head Butt" } ;
static char *cmd_name070[1] = { "Crazy Buffalo" } ;
static char *cmd_name071[1] = { "Gigaton Blow" } ;
static char *cmd_name072[1] = { "Rolling Crystal Flash" } ;
static char *cmd_name073[1] = { "Sky High Claw" } ;
static char *cmd_name074[1] = { "Flying Barcelona Attack" } ;
static char *cmd_name075[1] = { "Izuna Drop" } ;
static char *cmd_name076[1] = { "Scarlet Terror" } ;
static char *cmd_name077[1] = { "Rolling Izuna Drop" } ;
static char *cmd_name078[1] = { "Scarlet Mirage" } ;
static char *cmd_name079[1] = { "Red Impact" } ;
static char *cmd_name080[1] = { "Back Slash" } ;
static char *cmd_name081[1] = { "Short Back Slash" } ;
static char *cmd_name082[1] = { "Flying Barcelona Special" } ;
static char *cmd_name083[1] = { "Tiger Shot" } ;
static char *cmd_name084[1] = { "Ground Tiger Shot" } ;
static char *cmd_name085[1] = { "Tiger Crush" } ;
static char *cmd_name086[1] = { "Tiger Uppercut" } ;
static char *cmd_name087[1] = { "Tiger Destroyer" } ;
static char *cmd_name088[1] = { "Tiger Raid" } ;
static char *cmd_name089[1] = { "Tiger Cannon" } ;
static char *cmd_name090[1] = { "Ground Tiger Cannon" } ;
static char *cmd_name091[1] = { "Psycho Vanish" } ;
static char *cmd_name092[1] = { "Psycho Impact" } ;
static char *cmd_name093[1] = { "Double Knee Press" } ;
static char *cmd_name094[1] = { "Head Press" } ;
static char *cmd_name095[1] = { "Somersault Skull Diver" } ;
static char *cmd_name096[1] = { "Devil Reverse" } ;
static char *cmd_name097[1] = { "Knee Press Nightmare" } ;
static char *cmd_name098[1] = { "Heartbreak Despair" } ;
static char *cmd_name099[1] = { "Psycho Crusher Attack" } ;
static char *cmd_name100[1] = { "Hadoushou" } ;
static char *cmd_name101[1] = { "Kououken" } ;
static char *cmd_name102[1] = { "Oukakyaku" } ;
static char *cmd_name103[1] = { "Shunpu Renkyaku" } ;
static char *cmd_name104[1] = { "Haruissen" } ;
static char *cmd_name105[1] = { "Shououken" } ;
static char *cmd_name106[2] = { "（Air）", "Shunpukyaku" } ;
static char *cmd_name107[1] = { "Midarezakura" } ;
static char *cmd_name108[1] = { "Haruichiban" } ;
static char *cmd_name109[1] = { "Spiral Arrow" } ;
static char *cmd_name110[1] = { "Cannon Spike" } ;
static char *cmd_name111[1] = { "Hooligan Combination（HC）" } ;
static char *cmd_name112[1] = { "Fatal Leg Twister" } ;
static char *cmd_name113[1] = { "Cross Scissors Pressure" } ;
static char *cmd_name114[1] = { "Razor Edge Slicer" } ;
static char *cmd_name115[1] = { "Axel Spinning Knuckle" } ;
static char *cmd_name116[1] = { "Spin Drive Smasher" } ;
static char *cmd_name117[1] = { "Reverse Shaft Breaker" } ;
static char *cmd_name118[1] = { "Cannon Strike" } ;
static char *cmd_name119[1] = { "（Air)Soul Fist" } ;
static char *cmd_name120[1] = { "Shadow Blade" } ;
static char *cmd_name121[1] = { "Vector Drain" } ;
static char *cmd_name122[1] = { "（Air)Valkyrie Turn" } ;
static char *cmd_name123[2] = { "（Air)", "Darkness Illusion" } ;
static char *cmd_name124[1] = { "Cardinal Blade" } ;
static char *cmd_name125[1] = { "Gouhadouken" } ;
static char *cmd_name126[1] = { "Zanku Hadouken" } ;
static char *cmd_name127[1] = { "Shakunetsu Hadouken" } ;
static char *cmd_name128[1] = { "Goushouryuken" } ;
static char *cmd_name129[2] = { "（Air)", "Tatsumaki Zankukyaku" } ;
static char *cmd_name130[1] = { "Shungokusatsu" } ;
static char *cmd_name131[1] = { "Messatsu Gouhadou" } ;
static char *cmd_name132[1] = { "Messatsu Goushouryu" } ;
static char *cmd_name133[1] = { "Tenma Gouzanku" } ;
static char *cmd_name134[1] = { "Fire Ball" } ;
static char *cmd_name135[1] = { "Crescent Slash" } ;
static char *cmd_name136[1] = { "R.E.D. Kick" } ;
static char *cmd_name137[1] = { "Wicked Chew" } ;
static char *cmd_name138[1] = { "Nine Scars Maker" } ;
static char *cmd_name139[1] = { "Rusting Eight Combos" } ;
static char *cmd_name140[1] = { "Seven Hurting Combos" } ;
static char *cmd_name141[1] = { "Flashing Slash" } ;
static char *cmd_name142[1] = { "Serpent Wave" } ;
static char *cmd_name143[1] = { "Final Showdown" } ;
static char *cmd_name144[1] = { "Dark Thrust" } ;
static char *cmd_name145[1] = { "Spinning Kick" } ;
static char *cmd_name146[1] = { "New Wave Smash" } ;
static char *cmd_name147[1] = { "Dark Thrust" } ;
static char *cmd_name148[1] = { "Fire Ball" } ;
static char *cmd_name149[1] = { "Deadly Flower" } ;
static char *cmd_name150[1] = { "Dark Crescent Slice" } ;
static char *cmd_name151[1] = { "Dust Gale" } ;
static char *cmd_name152[1] = { "One-For-The-Road Blast" } ;
static char *cmd_name153[1] = { "Maiden Masher" } ;
static char *cmd_name154[1] = { "Fire Wave" } ;
static char *cmd_name155[1] = { "Power Wave" } ;
static char *cmd_name156[1] = { "Burning Knuckles" } ;
static char *cmd_name157[1] = { "Crack Shot" } ;
static char *cmd_name158[1] = { "Rising Tackle" } ;
static char *cmd_name159[1] = { "Power Geyser" } ;
static char *cmd_name160[1] = { "Buster Wolf" } ;
static char *cmd_name161[1] = { "Power Dunk" } ;
static char *cmd_name162[1] = { "Tiger Flame Punch" } ;
static char *cmd_name163[2] = { "（Air）", "Tiger Flame Punch" } ;
static char *cmd_name164[1] = { "Koho" } ;
static char *cmd_name165[2] = { "Lightning Legs", " Knockout Kick" } ;
static char *cmd_name166[1] = { "Zan Retsu Ken" } ;
static char *cmd_name167[1] = { "Haoh Sho Koh Ken" } ;
static char *cmd_name168[1] = { "Ryuko Ranbu" } ;
static char *cmd_name169[1] = { "Kyoku Gen Kick Dance" } ;
static char *cmd_name170[2] = { "Crazy Tiger Thunder", " Attack" } ;
static char *cmd_name171[1] = { "Tenchi Haohken" } ;
static char *cmd_name172[1] = { "Kacho Sen" } ;
static char *cmd_name173[1] = { "Ryu En Bu" } ;
static char *cmd_name174[1] = { "Flying Squirrel Dance" } ;
static char *cmd_name175[1] = { "Flying Squirrel Dance" } ;
static char *cmd_name176[1] = { "Deadly Ninja Bees" } ;
static char *cmd_name177[1] = { "Super Deadly Ninja Bees" } ;
static char *cmd_name178[1] = { "Swan's Fandango" } ;
static char *cmd_name179[1] = { "Sun Fire Samba" } ;
static char *cmd_name180[1] = { "Crimson Firebird Diver" } ;
static char *cmd_name181[1] = { "Crescent Moon Slice" } ;
static char *cmd_name182[1] = { "Flying Kick" } ;
static char *cmd_name183[1] = { "Flying Slice" } ;
static char *cmd_name184[1] = { "Spirit of Conquest Kick" } ;
static char *cmd_name185[1] = { "Phoenix Flattener" } ;
static char *cmd_name186[1] = { "Super Phoenix Kick" } ;
static char *cmd_name187[1] = { "Sand Blaster" } ;
static char *cmd_name188[1] = { "Phoenix Kick Tornado" } ;
static char *cmd_name189[1] = { "Wind Slice" } ;
static char *cmd_name190[1] = { "Double Wind Slice" } ;
static char *cmd_name191[1] = { "Gale Slash" } ;
static char *cmd_name192[1] = { "Upper Body Blow" } ;
static char *cmd_name193[1] = { "Middle Body Blow" } ;
static char *cmd_name194[1] = { "Lower Body Blow" } ;
static char *cmd_name195[1] = { "Raising Storm" } ;
static char *cmd_name196[1] = { "Deadly Rave" } ;
static char *cmd_name197[1] = { "Evil Shadow Smasher" } ;
static char *cmd_name198[1] = { "Hydra's Judgment" } ;
static char *cmd_name199[1] = { "Serpent Slash（Upper)" } ;
static char *cmd_name200[1] = { "Serpent Slash（Middle)" } ;
static char *cmd_name201[1] = { "Serpent Slash（Lower)" } ;
static char *cmd_name202[1] = { "Serpent's Feint" } ;
static char *cmd_name203[1] = { "Taunt & Counter" } ;
static char *cmd_name204[1] = { "Double Return" } ;
static char *cmd_name205[1] = { "Bomb Bopper" } ;
static char *cmd_name206[1] = { "Sand Scattering" } ;
static char *cmd_name207[1] = { "Guillotine" } ;
static char *cmd_name208[1] = { "Drill" } ;
static char *cmd_name209[1] = { "Poison Tentacles" } ;
static char *cmd_name210[1] = { "Flight of Tempering" } ;
static char *cmd_name211[1] = { "Giant Bomb" } ;
static char *cmd_name212[1] = { "Poison Spray" } ;
static char *cmd_name213[1] = { "Super Drop Kick" } ;
static char *cmd_name214[1] = { "Thunder Crush Bomb" } ;
static char *cmd_name215[2] = { "Raiden Combination", " -Body Blow" } ;
static char *cmd_name216[1] = { "Head Butt" } ;
static char *cmd_name217[1] = { "Front Suplex" } ;
static char *cmd_name218[1] = { "Destruction Drop" } ;
static char *cmd_name219[1] = { "Flame Breath" } ;
static char *cmd_name220[1] = { "Jumping Lariat Drop" } ;
static char *cmd_name221[1] = { "Crazy Train" } ;
static char *cmd_name222[1] = { "Kaiser Wave" } ;
static char *cmd_name223[1] = { "Super Press" } ;
static char *cmd_name224[1] = { "Dark Barrier" } ;
static char *cmd_name225[1] = { "Destroyer Cutter" } ;
static char *cmd_name226[1] = { "Gigantic Pressure" } ;
static char *cmd_name227[1] = { "Total Annihilation" } ;
static char *cmd_name228[1] = { "（Air）Dark Smash" } ;
static char *cmd_name229[1] = { "Rugal Execution" } ;
static char *cmd_name230[1] = { "Dark Barrier" } ;
static char *cmd_name231[1] = { "Nail Bomb" } ;
static char *cmd_name232[1] = { "Gore Fest" } ;
static char *cmd_name233[1] = { "Da Cide" } ;
static char *cmd_name234[1] = { "Outrage" } ;
static char *cmd_name235[1] = { "Rave Fest" } ;
static char *cmd_name236[1] = { "Tranquility" } ;
static char *cmd_name237[1] = { "Negative Gain" } ;
static char *cmd_name238[1] = { "Withering Force" } ;
static char *cmd_name239[1] = { "Mayhem" } ;
static char *cmd_name240[1] = { "Da Cide Slayer" } ;
static char *cmd_name241[1] = { "Lightning Fist" } ;
static char *cmd_name242[1] = { "Lightning Fist（Anti-Air）" } ;
static char *cmd_name243[1] = { "Iaido Kick" } ;
static char *cmd_name244[1] = { "Shinku Katategoma" } ;
static char *cmd_name245[1] = { "Blast Flash" } ;
static char *cmd_name246[1] = { "Blast Flash（Anti-Air）" } ;
static char *cmd_name247[1] = { "Discharge Spark" } ;
static char *cmd_name248[1] = { "Benimaru Corridor Crunch" } ;
static char *cmd_name249[1] = { "Elec-Trigger" } ;
static char *cmd_name250[1] = { "Saiha" } ;
static char *cmd_name251[1] = { "Rai Oh Ken" } ;
static char *cmd_name252[1] = { "The 100 Blows" } ;
static char *cmd_name253[1] = { "Flying Phoenix Kick" } ;
static char *cmd_name254[1] = { "Yuri Super Upper" } ;
static char *cmd_name255[1] = { "Yuri Double Uppers" } ;
static char *cmd_name256[1] = { "Scalding Steam Blast" } ;
static char *cmd_name257[1] = { "Venom Strike" } ;
static char *cmd_name258[1] = { "Double Strike" } ;
static char *cmd_name259[1] = { "Moshu Kyaku" } ;
static char *cmd_name260[2] = { "Stepping", " Double Knee Kicks" } ;
static char *cmd_name261[1] = { "Trap Shot" } ;
static char *cmd_name262[1] = { "Illusion Dance" } ;
static char *cmd_name263[1] = { "Surprise Rose" } ;
static char *cmd_name264[1] = { "Tornado Kick" } ;
static char *cmd_name265[1] = { "Silent Flash" } ;
static char *cmd_name266[1] = { "Annu Mutsube" } ;
static char *cmd_name267[1] = { "Lela Mutsube" } ;
static char *cmd_name268[1] = { "Amube Yatoro" } ;
static char *cmd_name269[1] = { "Shichikapu Etu Brute" } ;
static char *cmd_name270[1] = { "Mamahaha Grab" } ;
static char *cmd_name271[1] = { "Mamahaha Slash" } ;
static char *cmd_name272[1] = { "Mamahaha Release" } ;
static char *cmd_name273[1] = { "Shichikapu Ai" } ;
static char *cmd_name274[1] = { "Kamui Mutsube" } ;
static char *cmd_name275[1] = { "Shirikoro Kamui Nomi" } ;
static char *cmd_name276[1] = { "Shichikapu Kamui Irushika" } ;

/* each list's */
static char **cmd_names00[7] = {	/* Ryu */
	cmd_name000, cmd_name001, cmd_name002, cmd_name003, cmd_name004, cmd_name005, cmd_name006,
} ;
static char **cmd_names01[9] = {	/* Evil Ryu */
	cmd_name000, cmd_name001, cmd_name002, cmd_name003, cmd_name007, cmd_name007, cmd_name004, cmd_name008,
	cmd_name009,
} ;
static char **cmd_names02[8] = {	/* Ken */
	cmd_name000, cmd_name002, cmd_name003, cmd_name010, cmd_name011, cmd_name012, cmd_name013, cmd_name014,
} ;
static char **cmd_names03[8] = {	/* Ken (extra) */
	cmd_name000, cmd_name002, cmd_name003, cmd_name015, cmd_name016, cmd_name017, cmd_name018, cmd_name012,
} ;
static char **cmd_names04[7] = {	/* Chun Li */
	cmd_name019, cmd_name020, cmd_name021, cmd_name022, cmd_name023, cmd_name024, cmd_name025,
} ;
static char **cmd_names05[4] = {	/* Chun Li (extra) */
	cmd_name020, cmd_name026, cmd_name027, cmd_name028,
} ;
static char **cmd_names06[4] = {	/* Guile */
	cmd_name029, cmd_name030, cmd_name031, cmd_name032,
} ;
static char **cmd_names07[3] = {	/* Guile (extra) */
	cmd_name029, cmd_name030, cmd_name031,
} ;
static char **cmd_names08[8] = {	/* Zangief */
	cmd_name033, cmd_name034, cmd_name036, cmd_name037, cmd_name038, cmd_name039, cmd_name040, cmd_name041,
} ;
static char **cmd_names09[4] = {	/* Zangief (extra) */
	cmd_name033, cmd_name035, cmd_name037, cmd_name040,
} ;
static char **cmd_names10[7] = {	/* Dhalsim */
	cmd_name042, cmd_name043, cmd_name044, cmd_name045, cmd_name045, cmd_name046, cmd_name047,
} ;
static char **cmd_names11[6] = {	/* Dhalsim (extra) */
	cmd_name042, cmd_name043, cmd_name044, cmd_name045, cmd_name045, cmd_name048,
} ;
static char **cmd_names12[6] = {	/* Honda */
	cmd_name049, cmd_name050, cmd_name051, cmd_name052, cmd_name053, cmd_name054,
} ;
static char **cmd_names13[4] = {	/* Honda (extra) */
	cmd_name049, cmd_name050, cmd_name051, cmd_name053,
} ;
static char **cmd_names14[8] = {	/* Blanka */
	cmd_name055, cmd_name056, cmd_name057, cmd_name058, cmd_name062, cmd_name063, cmd_name061, cmd_name059,
} ;
static char **cmd_names15[5] = {	/* Blanka (extra) */
	cmd_name055, cmd_name056, cmd_name062, cmd_name063, cmd_name060,
} ;
static char **cmd_names16[8] = {	/* Balrog */
	cmd_name064, cmd_name065, cmd_name066, cmd_name067, cmd_name068, cmd_name069, cmd_name070, cmd_name071,
} ;
static char **cmd_names17[4] = {	/* Balrog (extra) */
	cmd_name064, cmd_name065, cmd_name068, cmd_name070,
} ;
static char **cmd_names18[11] = {	/* Vega */
	cmd_name072, cmd_name073, cmd_name074, cmd_name075, cmd_name076, cmd_name080, cmd_name081, cmd_name082,
	cmd_name077, cmd_name078, cmd_name079,
} ;
static char **cmd_names19[8] = {	/* Vega (extra) */
	cmd_name072, cmd_name073, cmd_name074, cmd_name075, cmd_name076, cmd_name080, cmd_name081, cmd_name077,
} ;
static char **cmd_names20[6] = {	/* Sagat */
	cmd_name083, cmd_name084, cmd_name085, cmd_name086, cmd_name087, cmd_name088,
} ;
static char **cmd_names21[6] = {	/* Sagat (extra) */
	cmd_name083, cmd_name084, cmd_name085, cmd_name086, cmd_name089, cmd_name090,
} ;
static char **cmd_names22[8] = {	/* Bison */
	cmd_name091, cmd_name092, cmd_name093, cmd_name094, cmd_name095, cmd_name095, cmd_name097, cmd_name098,
} ;
static char **cmd_names23[6] = {	/* Bison (extra) */
	cmd_name099, cmd_name093, cmd_name094, cmd_name095, cmd_name096, cmd_name097,
} ;
static char **cmd_names24[6] = {	/* Sakura */
	cmd_name100, cmd_name101, cmd_name102, cmd_name103, cmd_name004, cmd_name104,
} ;
static char **cmd_names25[6] = {	/* Sakura (extra) */
	cmd_name000, cmd_name105, cmd_name106, cmd_name107, cmd_name004, cmd_name108,
} ;
static char **cmd_names26[8] = {	/* Cammy */
	cmd_name109, cmd_name110, cmd_name111, cmd_name112, cmd_name113, cmd_name114, cmd_name115, cmd_name116,
} ;
static char **cmd_names27[9] = {	/* Cammy (extra) */
	cmd_name110, cmd_name111, cmd_name112, cmd_name113, cmd_name114, cmd_name118, cmd_name118, cmd_name116,
	cmd_name117,
} ;
static char **cmd_names28[6] = {	/* Morrigan */
	cmd_name119, cmd_name120, cmd_name121, cmd_name122, cmd_name124, cmd_name123,
} ;
static char **cmd_names29[11] = {	/* Akuma */
	cmd_name125, cmd_name126, cmd_name127, cmd_name128, cmd_name129, cmd_name007, cmd_name007, cmd_name131,
	cmd_name132, cmd_name133, cmd_name130,
} ;
static char **cmd_names30[10] = {	/* Kyo */
	cmd_name134, cmd_name135, cmd_name136, cmd_name137, cmd_name138, cmd_name139, cmd_name140, cmd_name141,
	cmd_name142, cmd_name143,
} ;
static char **cmd_names31[6] = {	/* Kyo (extra) */
	cmd_name144, cmd_name134, cmd_name135, cmd_name145, cmd_name146, cmd_name142,
} ;
static char **cmd_names32[7] = {	/* Iori */
	cmd_name147, cmd_name148, cmd_name149, cmd_name150, cmd_name151, cmd_name152, cmd_name153,
} ;
static char **cmd_names33[6] = {	/* Orochi Iori */
	cmd_name147, cmd_name148, cmd_name149, cmd_name150, cmd_name154, cmd_name153,
} ;
static char **cmd_names34[6] = {	/* Terry */
	cmd_name155, cmd_name156, cmd_name157, cmd_name158, cmd_name159, cmd_name160,
} ;
static char **cmd_names35[6] = {	/* Terry (extra) */
	cmd_name155, cmd_name156, cmd_name157, cmd_name161, cmd_name159, cmd_name160,
} ;
static char **cmd_names36[6] = {	/* Ryo */
	cmd_name163, cmd_name164, cmd_name165, cmd_name166, cmd_name167, cmd_name168,
} ;
static char **cmd_names37[8] = {	/* Ryo (extra) */
	cmd_name162, cmd_name164, cmd_name169, cmd_name165, cmd_name170, cmd_name167, cmd_name168, cmd_name171,
} ;
static char **cmd_names38[7] = {	/* Mai */
	cmd_name172, cmd_name173, cmd_name174, cmd_name175, cmd_name176, cmd_name177, cmd_name180,
} ;
static char **cmd_names39[7] = {	/* Mai (extra) */
	cmd_name172, cmd_name173, cmd_name174, cmd_name175, cmd_name179, cmd_name177, cmd_name178,
} ;
static char **cmd_names40[6] = {	/* Kim */
	cmd_name181, cmd_name182, cmd_name183, cmd_name184, cmd_name185, cmd_name186,
} ;
static char **cmd_names41[6] = {	/* Kim (extra) */
	cmd_name181, cmd_name182, cmd_name187, cmd_name184, cmd_name185, cmd_name188,
} ;
static char **cmd_names42[8] = {	/* Geese */
	cmd_name189, cmd_name190, cmd_name191, cmd_name192, cmd_name193, cmd_name194, cmd_name195, cmd_name196,
} ;
static char **cmd_names43[7] = {	/* Geese (extra) */
	cmd_name189, cmd_name190, cmd_name192, cmd_name193, cmd_name197, cmd_name195, cmd_name196,
} ;
static char **cmd_names44[11] = {	/* Yamazaki */
	cmd_name198, cmd_name199, cmd_name200, cmd_name201, cmd_name202, cmd_name203, cmd_name204, cmd_name209,
	cmd_name210, cmd_name207, cmd_name208,
} ;
static char **cmd_names45[11] = {	/* Yamazaki (extra) */
	cmd_name198, cmd_name199, cmd_name200, cmd_name201, cmd_name202, cmd_name203, cmd_name204, cmd_name205,
	cmd_name206, cmd_name207, cmd_name208,
} ;
static char **cmd_names46[9] = {	/* Raiden */
	cmd_name211, cmd_name212, cmd_name213, cmd_name214, cmd_name215, cmd_name216, cmd_name217, cmd_name218,
	cmd_name219,
} ;
static char **cmd_names47[7] = {	/* Raiden (extra) */
	cmd_name211, cmd_name212, cmd_name213, cmd_name214, cmd_name220, cmd_name218, cmd_name221,
} ;
static char **cmd_names48[7] = {	/* Rugal */
	cmd_name189, cmd_name222, cmd_name223, cmd_name224, cmd_name225, cmd_name226, cmd_name227,
} ;
static char **cmd_names49[6] = {	/* Rugal (extra) */
	cmd_name228, cmd_name229, cmd_name225, cmd_name230, cmd_name226, cmd_name227,
} ;
static char **cmd_names50[8] = {	/* Vice */
	cmd_name231, cmd_name232, cmd_name233, cmd_name234, cmd_name235, cmd_name236, cmd_name237, cmd_name238,
} ;
static char **cmd_names51[8] = {	/* Vice (extra) */
	cmd_name231, cmd_name239, cmd_name233, cmd_name234, cmd_name235, cmd_name240, cmd_name237, cmd_name238,
} ;
static char **cmd_names52[6] = {	/* Benimaru */
	cmd_name241, cmd_name241, cmd_name243, cmd_name244, cmd_name245, cmd_name247,
} ;
static char **cmd_names53[8] = {	/* Benimaru (extra) */
	cmd_name241, cmd_name242, cmd_name244, cmd_name243, cmd_name248, cmd_name245, cmd_name246, cmd_name249,
} ;
static char **cmd_names54[7] = {	/* Yuri */
	cmd_name162, cmd_name254, cmd_name255, cmd_name251, cmd_name252, cmd_name167, cmd_name256,
} ;
static char **cmd_names55[6] = {	/* Yuri (extra) */
	cmd_name162, cmd_name250, cmd_name251, cmd_name252, cmd_name167, cmd_name253,
} ;
static char **cmd_names56[7] = {	/* King */
	cmd_name257, cmd_name258, cmd_name263, cmd_name261, cmd_name264, cmd_name262, cmd_name265,
} ;
static char **cmd_names57[6] = {	/* King (extra) */
	cmd_name257, cmd_name259, cmd_name260, cmd_name261, cmd_name262, cmd_name258,
} ;
static char **cmd_names58[11] = {	/* Nakoruru */
	cmd_name266, cmd_name267, cmd_name268, cmd_name269, cmd_name270, cmd_name271, cmd_name272, cmd_name273,
	cmd_name274, cmd_name276, cmd_name275,
} ;
char ***cmd_name_tbl[CMD_LIST_MAX] = {
	cmd_names00, cmd_names01, cmd_names02, cmd_names03, cmd_names04, cmd_names05, cmd_names06, cmd_names07,
	cmd_names08, cmd_names09, cmd_names10, cmd_names11, cmd_names12, cmd_names13, cmd_names14, cmd_names15,
	cmd_names16, cmd_names17, cmd_names18, cmd_names19, cmd_names20, cmd_names21, cmd_names22, cmd_names23,
	cmd_names24, cmd_names25, cmd_names26, cmd_names27, cmd_names28, cmd_names29, cmd_names30, cmd_names31,
	cmd_names32, cmd_names33, cmd_names34, cmd_names35, cmd_names36, cmd_names37, cmd_names38, cmd_names39,
	cmd_names40, cmd_names41, cmd_names42, cmd_names43, cmd_names44, cmd_names45, cmd_names46, cmd_names47,
	cmd_names48, cmd_names49, cmd_names50, cmd_names51, cmd_names52, cmd_names53, cmd_names54, cmd_names55,
	cmd_names56, cmd_names57, cmd_names58,
} ;

/* that a command takes level 3 and the max */
char *cmd_max_mes[2] = { "Ｌｖ３＆ＭＡＸ専用", "Lv3 & MAX ONLY" } ;

/* the width of each sign and word, of a screen of 1 */
Float cmd_width_tbl[78] = {
	0.1037f, 0.1037f, 0.1037f, 0.1037f, 0.1037f, 0.1037f, 0.1037f, 0.1037f, 0.1037f, 0.1037f,
	0.1037f, 0.1037f, 0.1037f, 0.1037f, 0.1037f, 0.26f, 0.18f, 0.32f, 0.1037f, 0.02f,
	0.1f, 0.1037f, 0.1037f, 0.0643f, 0.0415f, 0.0415f, 0.1296f, 0.1037f, 0.1037f, 0.18f,
	0.2f, 0.22f, 0.26f, 0.1012f, 0.67f, 0.02f, 0.44f, 0.22f, 0.2f, 0.73f,
	0.18f, 0.26f, 0.27f, 0.32f, 0.49f, 0.36f, 0.5f, 0.52f, 0.52f, 0.096f,
	0.2496f, 0.192f, 0.2496f, 0.1152f, 0.288f, 0.288f, 0.288f, 0.1728f, 0.1728f, 0.096f,
	0.2496f, 0.192f, 0.2496f, 0.1152f, 0.1037f, 0.1037f, 0.1037f, 0.1037f, 0.1037f, 0.1037f,
	0.081f, 0.1037f, 0.081f, 0.081f, 0.081f, 0.081f, 0.081f, 0.1037f,
} ;

/* the commands: the kind (1 a super, 2 one of level 3 and the max), then the signs up to 0xff */
static Uint8 cmd_data000[7] = { 0, 5, 23, 21, 33, 22, 0xff } ;	/* Hadouken */
static Uint8 cmd_data001[3] = { 0, 13, 0xff } ;	/* Hadouken */
static Uint8 cmd_data002[7] = { 0, 10, 23, 21, 33, 22, 0xff } ;	/* Shakunetsu Hadouken */
static Uint8 cmd_data003[7] = { 0, 7, 23, 21, 33, 22, 0xff } ;	/* Shouryuken */
static Uint8 cmd_data004[10] = { 0, 24, 29, 25, 66, 23, 27, 33, 28, 0xff } ;	/* （Air） Tatsumaki Senpukyaku */
static Uint8 cmd_data005[8] = { 1, 5, 5, 23, 21, 33, 22, 0xff } ;	/* Shinku Hadouken */
static Uint8 cmd_data006[8] = { 2, 5, 5, 23, 21, 33, 22, 0xff } ;	/* Tenchi Haohken */
static Uint8 cmd_data007[8] = { 1, 66, 66, 23, 27, 33, 28, 0xff } ;	/* Shinku Tatsumaki Senpukyaku */
static Uint8 cmd_data008[17] = { 1, 37, 66, 66, 23, 27, 33, 28, 77, 16, 30, 27, 33, 28, 77, 32, 0xff } ;	/* Reverse Shaft Breaker */
static Uint8 cmd_data009[8] = { 2, 66, 66, 23, 27, 33, 28, 0xff } ;	/* Shippu Jinraikyaku */
static Uint8 cmd_data010[9] = { 2, 5, 1, 3, 23, 27, 33, 28, 0xff } ;	/* Shin Shouryuken */
static Uint8 cmd_data011[9] = { 1, 5, 1, 3, 23, 27, 33, 28, 0xff } ;	/* Aerial Russian Slam */
static Uint8 cmd_data012[3] = { 1, 6, 0xff } ;	/* Shinryuken */
static Uint8 cmd_data013[7] = { 0, 66, 23, 27, 33, 28, 0xff } ;	/* Crack Shot */
static Uint8 cmd_data014[8] = { 1, 68, 68, 23, 21, 33, 22, 0xff } ;	/* Shinku Hadouken */
static Uint8 cmd_data015[9] = { 1, 5, 1, 3, 23, 21, 33, 22, 0xff } ;	/* Messatsu Goushouryu */
static Uint8 cmd_data016[7] = { 2, 21, 21, 2, 27, 22, 0xff } ;	/* Shungokusatsu */
static Uint8 cmd_data017[10] = { 2, 24, 29, 25, 21, 21, 2, 27, 22, 0xff } ;	/* （Air) Darkness Illusion */
static Uint8 cmd_data018[7] = { 0, 66, 23, 21, 33, 22, 0xff } ;	/* Front Rolling Move */
static Uint8 cmd_data019[7] = { 0, 7, 23, 27, 33, 28, 0xff } ;	/* Ryusenkyaku */
static Uint8 cmd_data020[9] = { 0, 2, 3, 1, 23, 27, 33, 28, 0xff } ;	/* Nataotoshi Kick */
static Uint8 cmd_data021[7] = { 0, 5, 23, 27, 33, 28, 0xff } ;	/* Kamabarai Kick */
static Uint8 cmd_data022[7] = { 0, 10, 23, 27, 33, 28, 0xff } ;	/* Oosotomawashi Kick */
static Uint8 cmd_data023[3] = { 0, 49, 0xff } ;	/* Inazuma Kakato Kick */
static Uint8 cmd_data024[8] = { 0, 30, 77, 27, 33, 28, 32, 0xff } ;	/* Hyakuretsukyaku */
static Uint8 cmd_data025[12] = { 0, 1, 24, 15, 25, 18, 77, 23, 27, 33, 28, 0xff } ;	/* Tenshoukyaku */
static Uint8 cmd_data026[12] = { 0, 69, 24, 15, 25, 2, 77, 23, 27, 33, 28, 0xff } ;	/* Spinning Bird Kick */
static Uint8 cmd_data027[10] = { 0, 24, 29, 25, 20, 23, 27, 33, 28, 0xff } ;	/* not used */
static Uint8 cmd_data028[15] = { 0, 24, 29, 25, 1, 24, 15, 25, 18, 77, 23, 27, 33, 28, 0xff } ;	/* （Air） Spinning Bird Kick */
static Uint8 cmd_data029[13] = { 1, 69, 24, 15, 25, 2, 9, 77, 23, 27, 33, 28, 0xff } ;	/* Senretsukyaku */
static Uint8 cmd_data030[14] = { 1, 64, 24, 15, 25, 3, 64, 65, 77, 23, 27, 33, 28, 0xff } ;	/* Hazan Tenshoukyaku */
static Uint8 cmd_data031[12] = { 0, 69, 24, 15, 25, 2, 77, 23, 21, 33, 22, 0xff } ;	/* Sonic Boom */
static Uint8 cmd_data032[13] = { 1, 69, 24, 15, 25, 2, 9, 77, 23, 21, 33, 22, 0xff } ;	/* Total Wipeout */
static Uint8 cmd_data033[18] = { 1, 69, 24, 15, 25, 2, 9, 77, 23, 21, 33, 22, 77, 24, 43, 15, 25, 0xff } ;	/* Ground Shave Rolling */
static Uint8 cmd_data034[6] = { 0, 30, 21, 23, 22, 0xff } ;	/* Double Lariat */
static Uint8 cmd_data035[6] = { 0, 30, 27, 23, 28, 0xff } ;	/* Quick Double Lariat */
static Uint8 cmd_data036[8] = { 0, 2, 16, 30, 27, 23, 28, 0xff } ;	/* Surprise Forward */
static Uint8 cmd_data037[8] = { 0, 69, 16, 30, 27, 23, 28, 0xff } ;	/* Surprise Back */
static Uint8 cmd_data038[7] = { 0, 14, 23, 21, 33, 22, 0xff } ;	/* Screw Pile Driver */
static Uint8 cmd_data039[11] = { 0, 24, 34, 25, 77, 14, 23, 27, 33, 28, 0xff } ;	/* Atomic Suplex */
static Uint8 cmd_data040[7] = { 0, 14, 23, 27, 33, 28, 0xff } ;	/* Flying Power Bomb */
static Uint8 cmd_data041[8] = { 1, 14, 14, 23, 21, 33, 22, 0xff } ;	/* Final Atomic Buster */
static Uint8 cmd_data042[8] = { 2, 14, 14, 23, 21, 33, 22, 0xff } ;	/* Orochi Kudaki */
static Uint8 cmd_data043[7] = { 0, 68, 23, 21, 33, 22, 0xff } ;	/* Yoga Flame */
static Uint8 cmd_data044[7] = { 0, 68, 23, 27, 33, 28, 0xff } ;	/* Yoga Blast */
static Uint8 cmd_data045[13] = { 0, 7, 24, 67, 25, 23, 77, 16, 30, 21, 23, 22, 0xff } ;	/* Ashura Senku Messatsu Gouhadou */
static Uint8 cmd_data046[13] = { 0, 7, 24, 67, 25, 23, 77, 16, 30, 27, 23, 28, 0xff } ;	/* Ashura Senku Messatsu Gouhadou */
static Uint8 cmd_data047[8] = { 0, 5, 5, 23, 27, 33, 28, 0xff } ;	/* Double Strike */
static Uint8 cmd_data048[8] = { 1, 5, 5, 23, 27, 33, 28, 0xff } ;	/* Yoga Volcano */
static Uint8 cmd_data049[3] = { 2, 0, 0xff } ;	/* Shirikoro Kamui Nomi */
static Uint8 cmd_data050[8] = { 1, 10, 10, 23, 21, 33, 22, 0xff } ;	/* Yoga Tempest */
static Uint8 cmd_data051[8] = { 0, 30, 77, 21, 33, 22, 32, 0xff } ;	/* Hyakuretsu Harite */
static Uint8 cmd_data052[3] = { 1, 71, 0xff } ;	/* Shout of Earth */
static Uint8 cmd_data053[12] = { 0, 69, 24, 15, 25, 3, 77, 23, 21, 33, 22, 0xff } ;	/* Dash Ground Straight */
static Uint8 cmd_data054[12] = { 0, 69, 24, 15, 25, 3, 77, 23, 27, 33, 28, 0xff } ;	/* Dash Ground Uppercut */
static Uint8 cmd_data055[3] = { 0, 50, 0xff } ;	/* Turn Punch */
static Uint8 cmd_data056[3] = { 1, 51, 0xff } ;	/* Crazy Buffalo */
static Uint8 cmd_data057[13] = { 2, 69, 24, 15, 25, 2, 9, 77, 23, 27, 33, 28, 0xff } ;	/* Gigaton Blow */
static Uint8 cmd_data058[12] = { 0, 1, 24, 15, 25, 18, 77, 23, 21, 33, 22, 0xff } ;	/* Buffalo Head Butt */
static Uint8 cmd_data059[3] = { 0, 26, 0xff } ;	/* Sky High Claw */
static Uint8 cmd_data060[3] = { 0, 52, 0xff } ;	/* Flying Barcelona Attack */
static Uint8 cmd_data061[3] = { 0, 53, 0xff } ;	/* Izuna Drop */
static Uint8 cmd_data062[12] = { 0, 64, 24, 15, 25, 2, 77, 23, 27, 33, 28, 0xff } ;	/* Scarlet Terror */
static Uint8 cmd_data063[3] = { 1, 12, 0xff } ;	/* Flying Barcelona Special */
static Uint8 cmd_data064[3] = { 1, 54, 0xff } ;	/* Rolling Izuna Drop */
static Uint8 cmd_data065[13] = { 2, 69, 24, 15, 25, 2, 9, 77, 23, 21, 33, 22, 0xff } ;	/* Red Impact */
static Uint8 cmd_data066[8] = { 0, 5, 65, 23, 27, 33, 28, 0xff } ;	/* Tiger Crush */
static Uint8 cmd_data067[11] = { 0, 37, 35, 40, 30, 35, 77, 21, 33, 22, 0xff } ;	/* Somersault Skull Diver */
static Uint8 cmd_data068[3] = { 0, 4, 0xff } ;	/* not used */
static Uint8 cmd_data069[3] = { 0, 74, 0xff } ;	/* Somersault Skull Diver */
static Uint8 cmd_data070[10] = { 0, 24, 66, 23, 27, 33, 28, 25, 72, 0xff } ;	/* Shunpu Renkyaku */
static Uint8 cmd_data071[11] = { 0, 64, 1, 3, 2, 65, 23, 21, 33, 22, 0xff } ;	/* Hooligan Combination（HC） */
static Uint8 cmd_data072[3] = { 0, 56, 0xff } ;	/* Fatal Leg Twister */
static Uint8 cmd_data073[3] = { 0, 57, 0xff } ;	/* Cross Scissors Pressure */
static Uint8 cmd_data074[3] = { 0, 55, 0xff } ;	/* Razor Edge Slicer */
static Uint8 cmd_data075[3] = { 0, 8, 0xff } ;	/* Cannon Strike */
static Uint8 cmd_data076[3] = { 1, 75, 0xff } ;	/* （Air)Valkyrie Turn */
static Uint8 cmd_data077[10] = { 0, 24, 29, 25, 5, 23, 21, 33, 22, 0xff } ;	/* （Air)Soul Fist */
static Uint8 cmd_data078[11] = { 1, 5, 5, 23, 21, 33, 22, 77, 38, 29, 0xff } ;	/* Tenma Gouzanku */
static Uint8 cmd_data079[3] = { 0, 58, 0xff } ;	/* Nine Scars Maker */
static Uint8 cmd_data080[3] = { 0, 59, 0xff } ;	/* Rusting Eight Combos */
static Uint8 cmd_data081[3] = { 0, 60, 0xff } ;	/* Seven Hurting Combos */
static Uint8 cmd_data082[3] = { 0, 61, 0xff } ;	/* Flashing Slash */
static Uint8 cmd_data083[7] = { 0, 67, 23, 27, 33, 28, 0xff } ;	/* R.E.D. Kick */
static Uint8 cmd_data084[7] = { 0, 67, 23, 21, 33, 22, 0xff } ;	/* Crazy Tiger Thunder Attack */
static Uint8 cmd_data085[13] = { 0, 37, 5, 23, 27, 33, 28, 19, 77, 27, 33, 28, 0xff } ;	/* New Wave Smash */
static Uint8 cmd_data086[8] = { 1, 66, 10, 23, 21, 33, 22, 0xff } ;	/* not used */
static Uint8 cmd_data087[13] = { 1, 66, 10, 23, 21, 33, 22, 77, 24, 43, 15, 25, 0xff } ;	/* One-For-The-Road Blast */
static Uint8 cmd_data088[13] = { 1, 66, 10, 23, 21, 33, 22, 77, 24, 43, 15, 25, 0xff } ;	/* Serpent Wave */
static Uint8 cmd_data089[10] = { 0, 24, 66, 23, 21, 33, 22, 25, 70, 0xff } ;	/* Deadly Flower */
static Uint8 cmd_data090[8] = { 0, 68, 2, 23, 21, 33, 22, 0xff } ;	/* Dust Gale */
static Uint8 cmd_data091[8] = { 1, 5, 68, 23, 21, 33, 22, 0xff } ;	/* Maiden Masher */
static Uint8 cmd_data092[9] = { 1, 66, 64, 2, 23, 21, 33, 22, 0xff } ;	/* Power Geyser */
static Uint8 cmd_data093[9] = { 0, 2, 69, 2, 23, 21, 33, 22, 0xff } ;	/* Zan Retsu Ken */
static Uint8 cmd_data094[8] = { 1, 2, 10, 23, 21, 33, 22, 0xff } ;	/* Haoh Sho Koh Ken */
static Uint8 cmd_data095[9] = { 1, 2, 69, 68, 23, 27, 33, 28, 0xff } ;	/* Flying Phoenix Kick */
static Uint8 cmd_data096[8] = { 1, 66, 10, 23, 27, 33, 28, 0xff } ;	/* Super Deadly Ninja Bees */
static Uint8 cmd_data097[7] = { 0, 66, 23, 21, 33, 22, 0xff } ;	/* not used */
static Uint8 cmd_data098[3] = { 0, 62, 0xff } ;	/* Flying Slice */
static Uint8 cmd_data099[8] = { 0, 1, 1, 23, 27, 33, 28, 0xff } ;	/* Spirit of Conquest Kick */
static Uint8 cmd_data100[9] = { 1, 66, 64, 2, 23, 27, 33, 28, 0xff } ;	/* Phoenix Flattener */
static Uint8 cmd_data101[11] = { 1, 66, 66, 23, 21, 33, 22, 77, 38, 29, 0xff } ;	/* Crimson Firebird Diver */
static Uint8 cmd_data102[9] = { 1, 38, 5, 68, 23, 27, 33, 28, 0xff } ;	/* not used */
static Uint8 cmd_data103[5] = { 0, 5, 23, 21, 0xff } ;	/* Wind Slice */
static Uint8 cmd_data104[5] = { 0, 5, 23, 22, 0xff } ;	/* Double Wind Slice */
static Uint8 cmd_data105[13] = { 0, 5, 23, 22, 77, 24, 43, 32, 77, 20, 22, 25, 0xff } ;	/* Lightning Fist */
static Uint8 cmd_data106[10] = { 0, 66, 23, 21, 33, 22, 77, 38, 29, 0xff } ;	/* Flying Squirrel Dance */
static Uint8 cmd_data107[5] = { 0, 68, 23, 21, 0xff } ;	/* Upper Body Blow */
static Uint8 cmd_data108[5] = { 0, 68, 23, 22, 0xff } ;	/* Middle Body Blow */
static Uint8 cmd_data109[5] = { 0, 68, 23, 27, 0xff } ;	/* Lower Body Blow */
static Uint8 cmd_data110[9] = { 1, 64, 68, 3, 23, 21, 33, 22, 0xff } ;	/* Raising Storm */
static Uint8 cmd_data111[3] = { 2, 63, 0xff } ;	/* Deadly Rave */
static Uint8 cmd_data112[10] = { 0, 66, 23, 21, 77, 24, 43, 15, 25, 0xff } ;	/* Serpent Slash（Upper) */
static Uint8 cmd_data113[10] = { 0, 66, 23, 22, 77, 24, 43, 15, 25, 0xff } ;	/* Serpent Slash（Middle) */
static Uint8 cmd_data114[10] = { 0, 66, 23, 27, 77, 24, 43, 15, 25, 0xff } ;	/* Serpent Slash（Lower) */
static Uint8 cmd_data115[9] = { 0, 35, 44, 35, 77, 38, 17, 28, 0xff } ;	/* Serpent's Feint */
static Uint8 cmd_data116[11] = { 1, 2, 69, 64, 1, 3, 23, 21, 33, 22, 0xff } ;	/* Guillotine */
static Uint8 cmd_data117[3] = { 1, 73, 0xff } ;	/* Drill */
static Uint8 cmd_data118[3] = { 1, 11, 0xff } ;	/* Drill */
static Uint8 cmd_data119[12] = { 0, 67, 23, 21, 33, 22, 77, 24, 43, 15, 25, 0xff } ;	/* Poison Tentacles */
static Uint8 cmd_data120[8] = { 0, 15, 27, 33, 28, 77, 36, 0xff } ;	/* Super Drop Kick */
static Uint8 cmd_data121[12] = { 0, 37, 35, 45, 35, 77, 66, 23, 21, 33, 22, 0xff } ;	/* Head Butt */
static Uint8 cmd_data122[12] = { 0, 37, 35, 45, 35, 77, 66, 23, 27, 33, 28, 0xff } ;	/* Front Suplex */
static Uint8 cmd_data123[8] = { 1, 14, 14, 23, 27, 33, 28, 0xff } ;	/* Destruction Drop */
static Uint8 cmd_data124[12] = { 0, 2, 10, 23, 21, 33, 22, 77, 24, 46, 25, 0xff } ;	/* Kaiser Wave */
static Uint8 cmd_data125[8] = { 1, 68, 68, 23, 27, 33, 28, 0xff } ;	/* Negative Gain */
static Uint8 cmd_data126[8] = { 1, 5, 68, 23, 27, 33, 28, 0xff } ;	/* Illusion Dance */
static Uint8 cmd_data127[11] = { 1, 2, 69, 2, 3, 1, 23, 27, 33, 28, 0xff } ;	/* Double Strike */
static Uint8 cmd_data128[10] = { 0, 37, 35, 47, 35, 77, 7, 23, 22, 0xff } ;	/* Yuri Double Uppers */
static Uint8 cmd_data129[9] = { 0, 69, 64, 1, 23, 21, 33, 22, 0xff } ;	/* Annu Mutsube */
static Uint8 cmd_data130[12] = { 0, 37, 35, 48, 35, 77, 21, 33, 22, 33, 27, 0xff } ;	/* Mamahaha Slash */
static Uint8 cmd_data131[8] = { 0, 37, 35, 48, 35, 77, 28, 0xff } ;	/* Mamahaha Release */
static Uint8 cmd_data132[12] = { 0, 37, 35, 48, 35, 77, 5, 23, 21, 33, 22, 0xff } ;	/* Shichikapu Ai */
static Uint8 cmd_data133[12] = { 0, 37, 35, 48, 35, 77, 66, 23, 21, 33, 22, 0xff } ;	/* Kamui Mutsube */
static Uint8 cmd_data134[8] = { 1, 66, 66, 23, 21, 33, 22, 0xff } ;	/* Discharge Spark */
static Uint8 cmd_data135[10] = { 0, 5, 23, 27, 33, 28, 77, 38, 29, 0xff } ;	/* Flying Kick */
static Uint8 cmd_data136[10] = { 0, 5, 23, 21, 33, 22, 77, 38, 29, 0xff } ;	/* Zanku Hadouken */
static Uint8 cmd_data137[10] = { 0, 66, 23, 27, 33, 28, 77, 38, 29, 0xff } ;	/* Oukakyaku */
static Uint8 cmd_data138[11] = { 1, 5, 68, 23, 27, 33, 28, 77, 38, 29, 0xff } ;	/* Super Phoenix Kick */
static Uint8 cmd_data139[3] = { 0, 76, 0xff } ;	/* Shinku Katategoma */

/* each list's */
static Uint8 *cmd_datas00[7] = {	/* Ryu */
	cmd_data000, cmd_data002, cmd_data003, cmd_data004, cmd_data005, cmd_data007, cmd_data010,
} ;
static Uint8 *cmd_datas01[9] = {	/* Evil Ryu */
	cmd_data000, cmd_data002, cmd_data003, cmd_data004, cmd_data045, cmd_data046, cmd_data014, cmd_data015,
	cmd_data016,
} ;
static Uint8 *cmd_datas02[8] = {	/* Ken */
	cmd_data000, cmd_data003, cmd_data004, cmd_data018, cmd_data019, cmd_data015, cmd_data012, cmd_data009,
} ;
static Uint8 *cmd_datas03[8] = {	/* Ken (extra) */
	cmd_data000, cmd_data003, cmd_data004, cmd_data020, cmd_data021, cmd_data022, cmd_data023, cmd_data015,
} ;
static Uint8 *cmd_datas04[7] = {	/* Chun Li */
	cmd_data002, cmd_data024, cmd_data025, cmd_data026, cmd_data005, cmd_data029, cmd_data030,
} ;
static Uint8 *cmd_datas05[4] = {	/* Chun Li (extra) */
	cmd_data024, cmd_data028, cmd_data029, cmd_data030,
} ;
static Uint8 *cmd_datas06[4] = {	/* Guile */
	cmd_data031, cmd_data025, cmd_data030, cmd_data032,
} ;
static Uint8 *cmd_datas07[3] = {	/* Guile (extra) */
	cmd_data031, cmd_data025, cmd_data030,
} ;
static Uint8 *cmd_datas08[8] = {	/* Zangief */
	cmd_data034, cmd_data035, cmd_data003, cmd_data038, cmd_data039, cmd_data040, cmd_data041, cmd_data011,
} ;
static Uint8 *cmd_datas09[4] = {	/* Zangief (extra) */
	cmd_data034, cmd_data035, cmd_data038, cmd_data041,
} ;
static Uint8 *cmd_datas10[7] = {	/* Dhalsim */
	cmd_data000, cmd_data043, cmd_data044, cmd_data045, cmd_data046, cmd_data048, cmd_data005,
} ;
static Uint8 *cmd_datas11[6] = {	/* Dhalsim (extra) */
	cmd_data000, cmd_data002, cmd_data022, cmd_data045, cmd_data046, cmd_data050,
} ;
static Uint8 *cmd_datas12[6] = {	/* Honda */
	cmd_data051, cmd_data031, cmd_data025, cmd_data038, cmd_data032, cmd_data042,
} ;
static Uint8 *cmd_datas13[4] = {	/* Honda (extra) */
	cmd_data051, cmd_data031, cmd_data025, cmd_data032,
} ;
static Uint8 *cmd_datas14[8] = {	/* Blanka */
	cmd_data051, cmd_data031, cmd_data026, cmd_data025, cmd_data036, cmd_data037, cmd_data032, cmd_data052,
} ;
static Uint8 *cmd_datas15[5] = {	/* Blanka (extra) */
	cmd_data051, cmd_data031, cmd_data036, cmd_data037, cmd_data033,
} ;
static Uint8 *cmd_datas16[8] = {	/* Balrog */
	cmd_data031, cmd_data026, cmd_data053, cmd_data054, cmd_data055, cmd_data058, cmd_data056, cmd_data057,
} ;
static Uint8 *cmd_datas17[4] = {	/* Balrog (extra) */
	cmd_data031, cmd_data026, cmd_data055, cmd_data056,
} ;
static Uint8 *cmd_datas18[11] = {	/* Vega */
	cmd_data031, cmd_data059, cmd_data060, cmd_data061, cmd_data062, cmd_data034, cmd_data035, cmd_data063,
	cmd_data064, cmd_data029, cmd_data065,
} ;
static Uint8 *cmd_datas19[8] = {	/* Vega (extra) */
	cmd_data031, cmd_data059, cmd_data060, cmd_data061, cmd_data062, cmd_data034, cmd_data035, cmd_data064,
} ;
static Uint8 *cmd_datas20[6] = {	/* Sagat */
	cmd_data000, cmd_data021, cmd_data019, cmd_data003, cmd_data005, cmd_data007,
} ;
static Uint8 *cmd_datas21[6] = {	/* Sagat (extra) */
	cmd_data000, cmd_data021, cmd_data066, cmd_data003, cmd_data005, cmd_data048,
} ;
static Uint8 *cmd_datas22[8] = {	/* Bison */
	cmd_data003, cmd_data031, cmd_data026, cmd_data025, cmd_data067, cmd_data069, cmd_data029, cmd_data032,
} ;
static Uint8 *cmd_datas23[6] = {	/* Bison (extra) */
	cmd_data031, cmd_data026, cmd_data025, cmd_data067, cmd_data069, cmd_data029,
} ;
static Uint8 *cmd_datas24[6] = {	/* Sakura */
	cmd_data000, cmd_data003, cmd_data137, cmd_data070, cmd_data005, cmd_data007,
} ;
static Uint8 *cmd_datas25[6] = {	/* Sakura (extra) */
	cmd_data001, cmd_data003, cmd_data004, cmd_data048, cmd_data005, cmd_data007,
} ;
static Uint8 *cmd_datas26[8] = {	/* Cammy */
	cmd_data021, cmd_data019, cmd_data071, cmd_data072, cmd_data073, cmd_data074, cmd_data043, cmd_data011,
} ;
static Uint8 *cmd_datas27[9] = {	/* Cammy (extra) */
	cmd_data019, cmd_data071, cmd_data072, cmd_data073, cmd_data074, cmd_data075, cmd_data137, cmd_data011,
	cmd_data008,
} ;
static Uint8 *cmd_datas28[6] = {	/* Morrigan */
	cmd_data077, cmd_data003, cmd_data043, cmd_data076, cmd_data015, cmd_data017,
} ;
static Uint8 *cmd_datas29[11] = {	/* Akuma */
	cmd_data000, cmd_data136, cmd_data043, cmd_data003, cmd_data004, cmd_data045, cmd_data046, cmd_data014,
	cmd_data015, cmd_data078, cmd_data016,
} ;
static Uint8 *cmd_datas30[10] = {	/* Kyo */
	cmd_data003, cmd_data044, cmd_data083, cmd_data000, cmd_data079, cmd_data080, cmd_data081, cmd_data082,
	cmd_data088, cmd_data005,
} ;
static Uint8 *cmd_datas31[6] = {	/* Kyo (extra) */
	cmd_data000, cmd_data003, cmd_data044, cmd_data083, cmd_data085, cmd_data088,
} ;
static Uint8 *cmd_datas32[7] = {	/* Iori */
	cmd_data000, cmd_data003, cmd_data089, cmd_data044, cmd_data090, cmd_data087, cmd_data091,
} ;
static Uint8 *cmd_datas33[6] = {	/* Orochi Iori */
	cmd_data000, cmd_data003, cmd_data089, cmd_data044, cmd_data015, cmd_data091,
} ;
static Uint8 *cmd_datas34[6] = {	/* Terry */
	cmd_data000, cmd_data018, cmd_data013, cmd_data058, cmd_data092, cmd_data048,
} ;
static Uint8 *cmd_datas35[6] = {	/* Terry (extra) */
	cmd_data000, cmd_data018, cmd_data013, cmd_data019, cmd_data092, cmd_data048,
} ;
static Uint8 *cmd_datas36[6] = {	/* Ryo */
	cmd_data077, cmd_data003, cmd_data062, cmd_data093, cmd_data094, cmd_data091,
} ;
static Uint8 *cmd_datas37[8] = {	/* Ryo (extra) */
	cmd_data000, cmd_data003, cmd_data043, cmd_data062, cmd_data084, cmd_data094, cmd_data091, cmd_data006,
} ;
static Uint8 *cmd_datas38[7] = {	/* Mai */
	cmd_data000, cmd_data018, cmd_data106, cmd_data058, cmd_data022, cmd_data096, cmd_data101,
} ;
static Uint8 *cmd_datas39[7] = {	/* Mai (extra) */
	cmd_data000, cmd_data018, cmd_data106, cmd_data058, cmd_data025, cmd_data096, cmd_data005,
} ;
static Uint8 *cmd_datas40[6] = {	/* Kim */
	cmd_data013, cmd_data135, cmd_data098, cmd_data099, cmd_data100, cmd_data138,
} ;
static Uint8 *cmd_datas41[6] = {	/* Kim (extra) */
	cmd_data013, cmd_data135, cmd_data058, cmd_data099, cmd_data100, cmd_data048,
} ;
static Uint8 *cmd_datas42[8] = {	/* Geese */
	cmd_data103, cmd_data104, cmd_data106, cmd_data107, cmd_data108, cmd_data109, cmd_data110, cmd_data111,
} ;
static Uint8 *cmd_datas43[7] = {	/* Geese (extra) */
	cmd_data103, cmd_data104, cmd_data107, cmd_data108, cmd_data044, cmd_data110, cmd_data111,
} ;
static Uint8 *cmd_datas44[11] = {	/* Yamazaki */
	cmd_data003, cmd_data112, cmd_data113, cmd_data114, cmd_data115, cmd_data022, cmd_data000, cmd_data119,
	cmd_data019, cmd_data116, cmd_data117,
} ;
static Uint8 *cmd_datas45[11] = {	/* Yamazaki (extra) */
	cmd_data003, cmd_data112, cmd_data113, cmd_data114, cmd_data115, cmd_data022, cmd_data000, cmd_data090,
	cmd_data019, cmd_data005, cmd_data118,
} ;
static Uint8 *cmd_datas46[9] = {	/* Raiden */
	cmd_data031, cmd_data043, cmd_data120, cmd_data040, cmd_data084, cmd_data121, cmd_data122, cmd_data123,
	cmd_data014,
} ;
static Uint8 *cmd_datas47[7] = {	/* Raiden (extra) */
	cmd_data031, cmd_data043, cmd_data120, cmd_data040, cmd_data003, cmd_data123, cmd_data005,
} ;
static Uint8 *cmd_datas48[7] = {	/* Rugal */
	cmd_data000, cmd_data124, cmd_data043, cmd_data022, cmd_data019, cmd_data091, cmd_data048,
} ;
static Uint8 *cmd_datas49[6] = {	/* Rugal (extra) */
	cmd_data077, cmd_data043, cmd_data019, cmd_data022, cmd_data091, cmd_data048,
} ;
static Uint8 *cmd_datas50[8] = {	/* Vice */
	cmd_data002, cmd_data090, cmd_data022, cmd_data013, cmd_data137, cmd_data019, cmd_data125, cmd_data005,
} ;
static Uint8 *cmd_datas51[8] = {	/* Vice (extra) */
	cmd_data002, cmd_data018, cmd_data022, cmd_data013, cmd_data137, cmd_data019, cmd_data125, cmd_data005,
} ;
static Uint8 *cmd_datas52[6] = {	/* Benimaru */
	cmd_data103, cmd_data105, cmd_data021, cmd_data139, cmd_data005, cmd_data134,
} ;
static Uint8 *cmd_datas53[8] = {	/* Benimaru (extra) */
	cmd_data000, cmd_data003, cmd_data044, cmd_data021, cmd_data090, cmd_data005, cmd_data048, cmd_data014,
} ;
static Uint8 *cmd_datas54[7] = {	/* Yuri */
	cmd_data000, cmd_data003, cmd_data128, cmd_data021, cmd_data044, cmd_data094, cmd_data015,
} ;
static Uint8 *cmd_datas55[6] = {	/* Yuri (extra) */
	cmd_data000, cmd_data018, cmd_data021, cmd_data093, cmd_data094, cmd_data095,
} ;
static Uint8 *cmd_datas56[7] = {	/* King */
	cmd_data021, cmd_data047, cmd_data019, cmd_data083, cmd_data044, cmd_data126, cmd_data007,
} ;
static Uint8 *cmd_datas57[6] = {	/* King (extra) */
	cmd_data021, cmd_data013, cmd_data019, cmd_data083, cmd_data126, cmd_data127,
} ;
static Uint8 *cmd_datas58[11] = {	/* Nakoruru */
	cmd_data129, cmd_data000, cmd_data043, cmd_data022, cmd_data013, cmd_data130, cmd_data131, cmd_data132,
	cmd_data133, cmd_data014, cmd_data049,
} ;
Uint8 **cmd_data_tbl[CMD_LIST_MAX] = {
	cmd_datas00, cmd_datas01, cmd_datas02, cmd_datas03, cmd_datas04, cmd_datas05, cmd_datas06, cmd_datas07,
	cmd_datas08, cmd_datas09, cmd_datas10, cmd_datas11, cmd_datas12, cmd_datas13, cmd_datas14, cmd_datas15,
	cmd_datas16, cmd_datas17, cmd_datas18, cmd_datas19, cmd_datas20, cmd_datas21, cmd_datas22, cmd_datas23,
	cmd_datas24, cmd_datas25, cmd_datas26, cmd_datas27, cmd_datas28, cmd_datas29, cmd_datas30, cmd_datas31,
	cmd_datas32, cmd_datas33, cmd_datas34, cmd_datas35, cmd_datas36, cmd_datas37, cmd_datas38, cmd_datas39,
	cmd_datas40, cmd_datas41, cmd_datas42, cmd_datas43, cmd_datas44, cmd_datas45, cmd_datas46, cmd_datas47,
	cmd_datas48, cmd_datas49, cmd_datas50, cmd_datas51, cmd_datas52, cmd_datas53, cmd_datas54, cmd_datas55,
	cmd_datas56, cmd_datas57, cmd_datas58,
} ;

/* the commands of each list */
Sint8 cmd_num_tbl[CMD_LIST_MAX] = {
	7, 9, 8, 8, 7, 4, 4, 3, 8, 4, 7, 6, 6, 4, 8, 5,
	8, 4, 11, 8, 6, 6, 8, 6, 6, 6, 8, 9, 6, 11, 10, 6,
	7, 6, 6, 6, 6, 8, 7, 7, 6, 6, 8, 7, 11, 11, 9, 7,
	7, 6, 8, 8, 6, 8, 7, 6, 7, 6, 11,
} ;
#endif
