# TextRenderBase

テキストのレンダリング処理を行うためのクラス

矩形内にテキストを敷き詰めてそのデータを返す機能を提供する
注意事項
・ルビは指定領域から上にはみ出た位置に配置されます。最大サイズの本文テキスト上端が0位置です

入力用特殊テキスト書式
\n      改行
\t      タブ文字
\i      インデント開始(次行から)
\r      インデント解除(次行から)
\w      空白相当分表示位置を進める
\k      キー入力待ち情報を生成
\x      nul文字相当
\文字   エスケープ指定。特殊機能が無効
[xxxx]  ルビ指定。次の文字にかかる
[xxxx,数]  ルビ指定。次の (数+1) 文字にかかる (元の TextRender の動きのまま)

フォント指定
%f名前; フォントフェイス指定
%bX     ボールド指定    0:off 1:on その他:デフォルト
%iX     イタリック指定  0:off 1:on その他:デフォルト
%sX     影指定          0:off 1:on その他:デフォルト
%eX     エッジ指定      0:off 1:on その他:デフォルト
%数値;  フォントサイズ指定(デフォルトに対するパーセント)
%B      大サイズフォント
%S      小サイズフォント
#xxxxxx; 色指定(xxxは色を16進指定)
%r      フォントリセット

スタイル指定
%C      センタリング (align=0)
%R      右よせ (align=1)
%L      左寄せ (align=-1)
%p数値; ピッチ
%n数値; スタイルとしての改行挿入(指定個数分入れる) ignore_xr で無視されます
%k0     ワードブレーク解除
%k1     ワードブレーク有効

特殊指定
%d数値;  文字あたり表示時間指定(1文字表示の時間に対するパーセント指定 100で標準速度)
%a数値;  文字あたり表示時間指定 単位:ms
%w数値;  時間待ち(1文字表示の時間に対するパーセント指定100で1文字分)
%t数値;  時間待ち 単位:ms
%D数値;  時間同期指定 指定した時間で表示同期指定 単位:ms
%D$xxx;  時間同期指定 同期指定・ラベル指定(xxxはラベル名)

$xxx;   埋め込み指定(xxxは変数名) ※onEval で処理されます
&xxx;   グラフィック文字指定 (xxxは画像名)

リンク指定
%lリンク; リンク指定開始
%l;       リンク指定解除
※指定したリンク部分の領域に対するテキスト一覧が記録されて参照可能になる

## メンバー一覧

### コンストラクタ

- [TextRenderBase](#textrenderbase)

### プロパティ

- [defaultFace](#defaultface)
- [defaultFontSize](#defaultfontsize)
- [defaultBigFontSize](#defaultbigfontsize)
- [defaultSmallFontSize](#defaultsmallfontsize)
- [defaultLineSize](#defaultlinesize)
- [defaultLineSpacing](#defaultlinespacing)
- [defaultPitch](#defaultpitch)
- [defaultAlign](#defaultalign)
- [defaultValign](#defaultvalign)
- [defaultRubySize](#defaultrubysize)
- [defaultRubyOffset](#defaultrubyoffset)
- [defaultChColor](#defaultchcolor)
- [defaultShadow](#defaultshadow)
- [defaultShadowColor](#defaultshadowcolor)
- [defaultShadowDiff](#defaultshadowdiff)
- [defaultEdge](#defaultedge)
- [defaultEdgeColor](#defaultedgecolor)
- [defaultBold](#defaultbold)
- [defaultItalic](#defaultitalic)
- [vertical](#vertical)
- [timeScale](#timescale)
- [fontScale](#fontscale)
- [renderOver](#renderover)
- [renderLines](#renderlines)
- [renderCount](#rendercount)
- [renderDelay](#renderdelay)
- [renderLeft](#renderleft)
- [renderTop](#rendertop)
- [renderRight](#renderright)
- [renderBottom](#renderbottom)
- [renderText](#rendertext)
- [maxScrollOffset](#maxscrolloffset)
- [maxScrollLine](#maxscrollline)

### メソッド

- [setOption](#setoption)
- [setDefault](#setdefault)
- [setRenderSize](#setrendersize)
- [clear](#clear)
- [setFont](#setfont)
- [resetFont](#resetfont)
- [setStyle](#setstyle)
- [resetStyle](#resetstyle)
- [render](#render)
- [newline](#newline)
- [done](#done)
- [onEval](#oneval)
- [onLabel](#onlabel)
- [onFontChange](#onfontchange)
- [onGetTextWidth](#ongettextwidth)
- [onGetGraphSize](#ongetgraphsize)
- [contains](#contains)
- [getKeyWait](#getkeywait)
- [calcShowCount](#calcshowcount)
- [calcLineOffset](#calclineoffset)
- [getCharacters](#getcharacters)
- [drawToLayer](#drawtolayer)
- [getLinkNames](#getlinknames)
- [getLinkRects](#getlinkrects)
- [getLinkCharacters](#getlinkcharacters)
- [isLinkContains](#islinkcontains)
- [getLinkOfPosition](#getlinkofposition)

---

### TextRenderBase

コンストラクタ

**解説**

コンストラクタ

---

### defaultFace

プロパティ \ アクセス: `r/w`

**解説**

フォントのフェイス名の既定値

---

### defaultFontSize

プロパティ \ アクセス: `r/w`

**解説**

文字サイズの既定値

---

### defaultBigFontSize

プロパティ \ アクセス: `r/w`

**解説**

大サイズの文字サイズの既定値

---

### defaultSmallFontSize

プロパティ \ アクセス: `r/w`

**解説**

小サイズの文字サイズの既定値

---

### defaultLineSize

プロパティ \ アクセス: `r/w`

**解説**

行サイズの既定値

---

### defaultLineSpacing

プロパティ \ アクセス: `r/w`

**解説**

行間の既定値

---

### defaultPitch

プロパティ \ アクセス: `r/w`

**解説**

文字間の既定値

---

### defaultAlign

プロパティ \ アクセス: `r/w`

**解説**

水平アラインの既定値 -1:左 0:中央 1:右

---

### defaultValign

プロパティ \ アクセス: `r/w`

**解説**

垂直アラインの既定値 -1:上 0:中央 1:下

---

### defaultRubySize

プロパティ \ アクセス: `r/w`

**解説**

ルビサイズの既定値

---

### defaultRubyOffset

プロパティ \ アクセス: `r/w`

**解説**

ルビオフセットの既定値

---

### defaultChColor

プロパティ \ アクセス: `r/w`

**解説**

文字色の既定値

---

### defaultShadow

プロパティ \ アクセス: `r/w`

**解説**

影を付けるかの既定値

---

### defaultShadowColor

プロパティ \ アクセス: `r/w`

**解説**

影の色の既定値

---

### defaultShadowDiff

プロパティ \ アクセス: `r/w`

**解説**

影のずらし量の既定値

---

### defaultEdge

プロパティ \ アクセス: `r/w`

**解説**

縁を付けるかの既定値

---

### defaultEdgeColor

プロパティ \ アクセス: `r/w`

**解説**

縁の色の既定値

---

### defaultBold

プロパティ \ アクセス: `r/w`

**解説**

太字にするかの既定値

---

### defaultItalic

プロパティ \ アクセス: `r/w`

**解説**

斜体にするかの既定値

---

### vertical

プロパティ \ アクセス: `r/w`

**解説**

縦書きモードかどうか

---

### timeScale

プロパティ \ アクセス: `r/w`

**解説**

レンダリング時間補正

---

### fontScale

プロパティ \ アクセス: `r/w`

**解説**

フォントサイズ補正

実際にレンダリングするフォントのサイズを指定の倍率に補正する

---

### renderOver

プロパティ \ アクセス: `r`

**解説**

レンダリング結果が領域をはみ出ているかどうか

---

### renderLines

プロパティ \ アクセス: `r`

**解説**

レンダリング結果の行数

---

### renderCount

プロパティ \ アクセス: `r`

**解説**

レンダリング結果の文字数

---

### renderDelay

プロパティ \ アクセス: `r`

**解説**

レンダリング結果の総表示時間

---

### renderLeft

プロパティ \ アクセス: `r`

**解説**

レンダリング結果領域情報

---

### renderTop

プロパティ \ アクセス: `r`

---

### renderRight

プロパティ \ アクセス: `r`

---

### renderBottom

プロパティ \ アクセス: `r`

---

### renderText

プロパティ \ アクセス: `r`

**解説**

レンダリング結果テキスト(アラインと改行のみ処理された状態)

---

### maxScrollOffset

プロパティ \ アクセス: `r`

**解説**

最大までスクロールさせる場合のオフセット値

---

### maxScrollLine

プロパティ \ アクセス: `r`

**解説**

最大までスクロールさせる場合の行数

---

### setOption

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `elm` | `&nbsp;` |  |

**解説**

レンダリングオプションの設定

following 行頭禁則文字
leading 行末禁則文字
begin 自動インデント開始括弧一覧
end 自動インデント解除括弧一覧(beginと対応させる)

vertical 縦書きモード指定。矩形領域の右端から左側にむけて描画する

kinsoku_max 禁則文字数 デフォルト:1
word_break 単語折り返しモード 0:折り返さない 1:折り返す ※deprecated style扱いになりました
keep_alnum 文字単位で折り返す時(word_break=1)に英数字の連なりを途中で分割しない デフォルト:0
はみ出したら連なりごと次行に送る（行頭から続く長い連なりは文字単位で折り返す）
英数字=半角/全角の英字・数字とラテン文字、連なりの途中の ' - . _ ’ は連なりに含める
keep_inseparable 分離禁止文字（… ‥ ― U+2014）が同じ文字で並んだところでは分割しない デフォルト:0
※… ‥ を行頭禁則(following)に加えると「……」をまとめて送れる
ignore_color 色指定を無視
ignore_size サイズ指定を無視
ignore_type フォント種別指定を無視 (bold,italic,edge,shadow)
ignore_face フォントフェイス指定を無視
ignore_style スタイル指定を無視 (align,pitch)
ignore_ruby ルビ指定を無視
ignore_delay 時間指定を無視
ignore_over  行方向はみ出し無視
ignore_overx Xはみ出し無視
ignore_overy Yはみ出し無視
ignore_xr スタイル改行無視
width_time_scale 文字幅による時間補正 0:しない 1:する

以下は krkr_jtypeset で足したもの
measure 文字サイズの測り方 デフォルト:"script"
"script" onGetTextWidth / onGetTextHeight を呼ぶ (元の TextRender と同じ)
"native" プラグインが face のフォントで測る。onGetTextWidth / onGetTextHeight は呼ばない
1字ずつの送り幅の和で、小数になる。onGetGraphSize は呼ぶ
language 字形を選ぶ言語 ("ja" "zh-Hans" "zh-Hant" "ko" など)。"native" の計測と drawToLayer で使う デフォルト:"ja"

---

### setDefault

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `elm` | `&nbsp;` |  |

**解説**

デフォルト値の設定

bigfontsize 大サイズ文字サイズ
smallfontsize 小サイズ文字サイズ

フォント
face フェイス
bold 太字
fontsize フォントサイズ
rubysize ルビサイズ
rubyoffset ルビオフセット
color 文字色
shadow 影指定
shadowcolor 影色
edge 縁指定
edgecolor 縁色
edgesize 縁の太さ(px)。drawToLayer で使う。外側に見えるのは半分 デフォルト:4 (krkr_jtypeset で追加)

スタイル
linespacing 行間
pitch 文字間
linesize 行サイズ
align 水平アライン -1:左 0:中央 1:右
valign 垂直アライン -1:上 0:中央 1:下
wordbreak 単語折り返しモード 0:折り返さない 1:折り返す

---

### setRenderSize

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `width` | `&nbsp;` | レンダリング領域横幅 |
| `height` | `&nbsp;` | レンダリング領域縦幅<br>0の場合は終端をチェックしません |

**解説**

レンダリング領域のサイズ指定

---

### clear

メソッド

**解説**

レンダリング結果の消去

---

### setFont

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `elm` | `&nbsp;` |  |

**解説**

フォント指定

face フェイス
bold 太字
fontsize フォントサイズ
rubysize ルビサイズ
rubyoffset ルビオフセット
color 文字色
shadow 影指定
shadowcolor 影色
edge 縁指定
edgecolor 縁色
edgesize 縁の太さ(px)。drawToLayer で使う。外側に見えるのは半分 デフォルト:4 (krkr_jtypeset で追加)

---

### resetFont

メソッド

**解説**

フォント状態をデフォルトに戻す

---

### setStyle

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `elm` | `&nbsp;` |  |

**解説**

スタイル指定

linespacing 行間
pitch 文字間
linesize 行サイズ
align 水平アライン -1:左 0:中央 1:右
valign 垂直アライン -1:上 0:中央 1:下
wordbreak 単語折り返しモード 0:折り返さない 1:折り返す

---

### resetStyle

メソッド

**解説**

スタイル指定をデフォルトに戻す

---

### render

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `str` | `&nbsp;` | レンダリングする文字列 |
| `autoIndent` | `&nbsp;` | 括弧により自動インデント指定 0:無効 1:有効 -1:行頭なら逆字下げ |
| `diff` | `&nbsp;` | 一文字当たり表示時間を指定 単位:ms |
| `all` | `&nbsp;` | 総時間指定(0は自動) 単位:ms |
| `noResetDelay` | `&nbsp;` | true だと以前のレンダリングの表示時間を維持する（同時表示になる） |

**戻り値**

はみ出ることなくレンダリングに成功したらtrue

**解説**

テキストのレンダリング

---

### newline

メソッド

**解説**

新規行にする

---

### done

メソッド

**解説**

レンダリング完了

---

### onEval

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `name` | `&nbsp;` | 変数名 |

**戻り値**

変数値
標準は Scripts.eval(name,,this) 相当。継承して上書き可能

**解説**

レンダリング中の変数参照処理

---

### onLabel

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `name` | `&nbsp;` | ラベル名 |

**戻り値**

tick値

**解説**

レンダリング中のラベル参照処理 ※要実装

---

### onFontChange

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `elm` | `&nbsp;` | フォント情報辞書<br>face フェイス指定<br>bold : bold 指定<br>italic : italic 指定 |

**解説**

レンダリング中のフォント情報切り替わりの通知　※要実装

---

### onGetTextWidth

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `str` | `&nbsp;` | 文字列 |
| `size` | `&nbsp;` | フォントサイズ |

**解説**

レンダリング中の文字列情報の参照 ※要実装

---

### onGetGraphSize

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `name` | `&nbsp;` | 名前 |

**戻り値**

%[width:横幅, height:縦幅];

**解説**

レンダリング中のグラフィック文字のサイズ情報取得 ※要実装

---

### contains

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `x` | `&nbsp;` | x 座標 |
| `y` | `&nbsp;` | y 座標 |

**戻り値**

含まれるなら true

**解説**

指定した位置が、レンダリング結果の領域に含まれるかどうか

---

### getKeyWait

メソッド

**戻り値**

キー待ち情報の配列を返す
[%[pos:文字位置, time:時間], ...]

---

### calcShowCount

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `time` | `&nbsp;` | 時間指定 |

**戻り値**

指定時間での表示文字数

---

### calcLineOffset

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `lineno` | `&nbsp;` | 行番号 |

**戻り値**

指定行のオフセット値

---

### getCharacters

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `start` | `&nbsp;` |  |
| `num` | `&nbsp;` |  |

**戻り値**

描画情報の配列

graph   グラフィック表示時の名前
text    表示するテキスト
x       表示座標X
y       表示座標Y
cw      表示幅
size    フォントサイズ
face    フォントフェイス
color   表示色
bold    BOLD指定
italic  ITALIC 指定
shadow  影指定
edge    縁指定
shadowColor 影の色
shadowDiff  影のずれ幅
edgeColor   縁の色
ruby        ルビ
vertical    縦書きかどうか
delay       表示タイミング(表示開始時からの経過時間)
link        リンク番号(無い場合は-1)
linkName    リンク名(無い場合はvoid)

**解説**

レンダリング結果文字情報の取得

---

### drawToLayer

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `layer` | `&nbsp;` | 描画先。type は ltOpaque か ltAlpha を想定 |
| `x` | `&nbsp;` | 原点X位置 |
| `y` | `&nbsp;` | 原点Y位置 |
| `maxChars` | `-1` | 先頭から描く文字数 (省略か負の数で全部)。calcShowCount() の値を渡せる |

**戻り値**

描いた範囲 %[x, y, width, height]。何も描かなければ void

**解説**

レンダリング結果をレイヤに描画する (krkr_jtypeset で追加)。done() の後に呼ぶ

影・縁・ルビも描く。画像文字 (&xxx;) は描かない
影・縁・塗りの順に全部の文字をまとめて重ねるので、隣の文字の縁が塗りに掛からない
色の不透明度 (上位8bit) が 0 のものは不透明として扱う
レイヤのクリップ矩形を守り、描いた範囲の update() も呼ぶ

---

### getLinkNames

メソッド

**戻り値**

含まれるリンク名の一覧(重複する名前もそのまま列挙)

---

### getLinkRects

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `link` | `&nbsp;` | リンク番号 |

**解説**

リンクの領域情報の取得

---

### getLinkCharacters

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `link` | `&nbsp;` | リンク番号 |

**戻り値**

描画情報の配列 void:なし

**解説**

リンクに属するレンダリング結果文字情報の取得

---

### isLinkContains

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `link` | `&nbsp;` | リンク番号 |
| `x` | `&nbsp;` | X位置 |
| `y` | `&nbsp;` | Y位置 |

**戻り値**

リンク中に含まれているなら true

**解説**

リンク中に含まれるかどうかの判定

---

### getLinkOfPosition

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `x` | `&nbsp;` | X位置 |
| `y` | `&nbsp;` | Y位置 |

**戻り値**

指定位置のリンク番号を返す -1:なし

---
