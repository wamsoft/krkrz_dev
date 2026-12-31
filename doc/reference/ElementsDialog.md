# ElementsDialog

!!! warning "実験中 ( 安定保証の対象外 )"
    この API はまだ形が固まっていません。**予告なく変更・削除される
    ことがあります** ( 非互換変更でもメジャー番号は上がりません )。
    版の上げ方は [バージョン運用](https://github.com/wamsoft/krkrz/blob/master/doc/Versioning.md)
    を参照してください。

    Elements ベースの UI 機構はまだ形が固まっていません。2026-09-04 にはクラス名自体を `Dialog` から改名しました ( 互換エイリアス無し )。

ElementsDialog クラスは、Elements ベースの汎用ダイアログを TJS から駆動するためのクラスです。

SDL3 / WINVER の両ビルドで使えます。

JSON / JSONC ( コメントと末尾カンマを許容 ) 形式のレイアウト定義を渡して、
ボタン・チェックボックス・トグル・テキスト入力等を含むダイアログを表示
できます。動作モードは 3 種類あります。

レイアウト定義は JSON / JSONC 文字列のほか、TJS の Dictionary / Array を
そのまま渡せる Dict 系メソッド ( [showDict](#showdict) /
[showModalDict](#showmodaldict) ) も利用できます。

- **非モーダル (オーバーレイ表示)**
[showJson](#showjson) / [showFile](#showfile) で表示します。表示中もメイン
ループは止まらず、ボタン押下や値変更があるたびに [onAction](#onaction)
が逐次発火します。明示的に [close](#close) を呼ぶか、ダイアログ側で
閉じるイベントが起きるまで残ります。
- **ブロッキングモーダル (独立ウィンドウ)**
[showModalJson](#showmodaljson) / [showModalFile](#showmodalfile) に
タイトル ( および幅・高さ ) を渡して呼ぶと、新しいネイティブウィンドウ
が開き、閉じるまで TJS の実行を止めて結果を Dictionary で返します。
- **ブロッキングモーダル (ゲーム画面へのオーバーレイ)**
[showModalJson](#showmodaljson) / [showModalFile](#showmodalfile) を
JSON 1 引数だけで呼ぶと、独立ウィンドウを開かずに既存のゲーム画面に
重ねて表示し、閉じるまでブロッキングします。

複数画面を遷移する「フロー」の駆動にも対応しています。ブロッキング
実行は [showFlow](#showflow) / [showFlowScreens](#showflowscreens)、
非モーダル ( 常駐 ) 実行は [startFlow](#startflow) /
[startFlowScreens](#startflowscreens) を使用します。画面遷移の
タイミングで [onScreen](#onscreen) / [onScreenLeave](#onscreenleave)
が発火し、widget 操作は引き続き [onAction](#onaction) に通知されます。

非モーダルダイアログは複数同時に表示できます ( z-order 付きで重ね
描画され、マウスはヒットテスト、キーボードは最前面の handler 優先で
フォーカスが移ります )。`grabFocus` 引数を偽にすると、フォーカスを
取らない常駐 HUD として表示できます。`showJson(json, true, false)`
( フォーカスあり非モーダル ) にするとキー / パッドでパネルを操作しつつ
未処理キーをホストへ素通しでき、ホストが必ず受けたいキーは
[registerHotKey](#registerhotkey) で確保できます。

JSON 仕様の要素タイプ ( label / button / input_box / checkbox / toggle /
text_box / text_area / vtile / htile / vspacer / hspacer 等 ) や属性、
レイアウト密度指定 ( `"gap"` / top-level `"style"` ブロック ) の詳細は
[elements_modal の README](https://github.com/wamsoft/elements/blob/develop/external/elements_modal/README.md)、
`"input"` ノードによるキーボード / ゲームパッド操作の設定詳細は
[キーボードナビゲーション仕様](https://github.com/wamsoft/elements/blob/develop/docs/keyboard-navigation.md)
を参照してください。

矩形へ本文を流し込むなら `text_area` を使います。折り返し・行頭行末禁則・
文字送りが [Layer.drawShapedTextArea](Layer.md#drawshapedtextarea) と同じ
ロジックなので、**同じ本文・同じ幅なら改行位置が一致します**。
`"count_var"` に変数名を与えると [setVar](#setvar) で文字送りが進み、
折り返しは全文で確定済みなので送ってもリフローしません
( 字幕やセリフ窓向け。従来からある `text_box` は互換のためそのまま )。

表示中の画面は OS のスクリーンリーダー ( ナレーター / VoiceOver / Orca ) から
読めます。画面 JSON の `"a11y"` キーで名前や役割を補えます。ゲーム本体の
Layer に描いた UI も [setGameA11y](#setgamea11y) / [a11yLayers](#a11ylayers)
で載せられ、[announce](#announce) で任意の文を読ませられます。仕様の全体は
[アクセシビリティ (スクリーンリーダー) 対応](../specification/accessibility.md)
を参照してください。

デスクトップの本体では、プラグイン `krkrelements.dll` を `Plugins.link` すると使えるようになります。
ほかの機種では `KRKRZ_USE_ELEMENTS` を有効にしてビルドした本体で使えます。
WINVER (Windows ネイティブ / D3D11) ビルドでも ElementsDialog は利用できます
(非モーダル / overlay モーダル / 独立ウィンドウモーダル / フロー /
テキスト入力すべてに対応)。

動くサンプル: [elements_gallery](../demos.md#elements_gallery) / [elements_panel](../demos.md#elements_panel) / [elements_flow](../demos.md#elements_flow)

## メンバー一覧

### コンストラクタ

- [ElementsDialog](#elementsdialog)

### プロパティ

- [defaultFontFamily](#defaultfontfamily)
- [active](#active)
- [modalActive](#modalactive)
- [atlasCacheStats](#atlascachestats)
- [atlasCacheBudget](#atlascachebudget)
- [language](#language)
- [watchVars](#watchvars)
- [fontLanguages](#fontlanguages)
- [virtualKeyboard](#virtualkeyboard)
- [hasPhysicalKeyboard](#hasphysicalkeyboard)
- [focusRing](#focusring)
- [baseSize](#basesize)
- [renderScale](#renderscale)
- [renderCache](#rendercache)
- [partialRedraw](#partialredraw)
- [renderCount](#rendercount)
- [renderStats](#renderstats)
- [a11yActive](#a11yactive)
- [a11yMode](#a11ymode)
- [a11yLabel](#a11ylabel)
- [a11yLayers](#a11ylayers)

### メソッド

- [showJson](#showjson)
- [showFile](#showfile)
- [showDict](#showdict)
- [showModalJson](#showmodaljson)
- [showModalFile](#showmodalfile)
- [showModalDict](#showmodaldict)
- [dictToJson](#dicttojson)
- [showFlow](#showflow)
- [showFlowScreens](#showflowscreens)
- [startFlow](#startflow)
- [startFlowScreens](#startflowscreens)
- [close](#close)
- [registerFont](#registerfont)
- [registerFontDir](#registerfontdir)
- [registerHotKey](#registerhotkey)
- [unregisterHotKey](#unregisterhotkey)
- [clearHotKeys](#clearhotkeys)
- [beginKeyCapture](#beginkeycapture)
- [endKeyCapture](#endkeycapture)
- [registerImage](#registerimage)
- [registerLayerImage](#registerlayerimage)
- [unregisterImage](#unregisterimage)
- [clearImages](#clearimages)
- [setSharedVar](#setsharedvar)
- [getSharedVars](#getsharedvars)
- [clearSharedVars](#clearsharedvars)
- [setAtlasImage](#setatlasimage)
- [swappableAtlases](#swappableatlases)
- [setVar](#setvar)
- [getVar](#getvar)
- [listVars](#listvars)
- [focus](#focus)
- [activate](#activate)
- [trimAtlasCache](#trimatlascache)
- [setPadIconBase](#setpadiconbase)
- [setPadTheme](#setpadtheme)
- [setPadIconAlias](#setpadiconalias)
- [renderStatsReset](#renderstatsreset)
- [announce](#announce)
- [setGameA11y](#setgamea11y)
- [clearGameA11y](#cleargamea11y)

### イベント

- [onScreen](#onscreen)
- [onScreenLeave](#onscreenleave)
- [onAction](#onaction)
- [onDrag](#ondrag)
- [onVar](#onvar)
- [onClose](#onclose)
- [onKeyCapture](#onkeycapture)
- [onA11yActiveChanged](#ona11yactivechanged)
- [onGameA11yAction](#ongamea11yaction)

---

### ElementsDialog

コンストラクタ

**解説**

ElementsDialog オブジェクトの構築

ElementsDialog クラスのオブジェクトを構築します。

---

### defaultFontFamily

プロパティ \ アクセス: `r/w`

**型**: `string`

**解説**

デフォルトフォントファミリ

Elements の theme に適用される label / button 等の既定フォントファミリ
名 ( カンマ区切り ) を取得 / 設定します。値の getter / setter とも
Elements ランタイムが初期化されたあと ( 最初のダイアログ表示後 ) に
意味を持ちます。

---

### active

プロパティ \ アクセス: `r`

**型**: `bool`

**解説**

この ElementsDialog インスタンスがアクティブかどうか ( 読み取り専用 )

この ElementsDialog で開いた非モーダルダイアログ / フローが現在アクティブな
ときに真になります。[close](#close) を呼んだ直後はまだ teardown が
終わっていないため真のままで、teardown 完了後に偽に切り替わります。

非モーダル UI を閉じてから次のモーダルダイアログを起動したい、
といったタイミング制御に使います。

---

### modalActive

プロパティ \ アクセス: `r`

**型**: `bool`

**解説**

モーダルなダイアログが表示中かどうか ( 読み取り専用 )

[showModalJson](#showmodaljson) 系やモーダルフローで開いたインスタンスが
1 つでもアクティブなら真になります ( どのインスタンスから読んでもプロセス
全体の状態を返します )。フォーカスを取らない常駐オーバレイ ( 字幕・HUD 等 )
は含みません。

最上位ホットキー ( [System.registerHotKey](System.md#registerhotkey) ) の
コールバックで「モーダル表示中は何もせず素通しする」判定に使います。

**関連:** [ElementsDialog.active](ElementsDialog.md#active)

---

### atlasCacheStats

プロパティ \ アクセス: `r/w`

**型**: `Dictionary`

**解説**

アトラスのデコードキャッシュの常駐量 ( 読み取り専用 )

アトラス画像は「パス + 倍率」をキーにデコード済みの絵をキャッシュして
使い回します。**画面を切り替えても手放しません** — 長時間プレイでヒープが
断片化したあと大きな連続領域が取れずデコードに失敗し、絵の無い画面が
組まれてしまうのを避けるためです。どれだけ抱えているかを場面の切れ目で
確認するためのプロパティです ( クラス全体に効く static 相当 )。

辞書で `bytes` ( RGBA 展開後の合計バイト数 ) / `count` ( エントリ数 ) /
`budget` ( 現在の予算 ) を返します。

```tjs
var st = global.ElementsDialog.atlasCacheStats;
Debug.message("アトラス常駐 %.1f MB (%d 件)".sprintf(st.bytes / 1048576.0, st.count));
```

**関連:** [ElementsDialog.trimAtlasCache](ElementsDialog.md#trimatlascache)

---

### atlasCacheBudget

プロパティ \ アクセス: `r/w`

**型**: `Integer`

**解説**

アトラスのデコードキャッシュの予算 ( バイト )

代入すると**恒久的に**変わり、下げた場合はその場で切り詰めます。
0 にするとキャッシュ無効 ( 毎回デコード ) になります。
既定は 192MB で、1 画面ぶんのアトラスを載せたままにできる大きさです
( クラス全体に効く static 相当 )。

**関連:** [ElementsDialog.trimAtlasCache](ElementsDialog.md#trimatlascache)

---

### language

プロパティ \ アクセス: `r/w`

**型**: `String`

**解説**

i18n の表示言語

画面 JSON の top-level `strings` ( textID → 言語別文字列 ) を引くときのキーです
( クラス全体に効く static 相当 )。`"ja"` / `"en"` / `"tc"` / `"sc"` など、
`strings` 側で使っているキーをそのまま指定します。

```tjs
global.ElementsDialog.language = "en";     // 表示中の画面もその場で切り替わる
```

代入すると**表示中の全ダイアログへ即時適用**されます ( `text_id` / `text_list_id` /
`options_id` を持つ widget が再解決され、画面を開き直さずに表示が変わります )。
以後に開く画面の既定にもなります。picker 系は選択 index を維持したまま
表示文字列だけ差し替わります。

読み出すと設定済みの言語を返します。未設定なら空文字 ( = 各画面 JSON の
`lang` 指定に従う ) です。`strings` を持たない画面では何も起きません。

---

### watchVars

プロパティ \ アクセス: `r/w`

**解説**

変数変化通知の対象

[onVar](#onvar) で受け取る変数を絞る / 明示指定するプロパティです。

- 変数名の配列 ... その変数だけ通知する
- `"*"` ... すべての変数を通知する
- 空配列 ... 通知しない ( 明示的に止める )
- void ... 既定へ戻す

既定 ( 未設定 ) は「[onVar](#onvar) を実装していればすべての変数」です。
`"vars_on_hover"` の変数やドラッグ位置は毎フレーム書き換わるため、
特定の変数だけ必要なら名前を並べたほうが軽くなります。表示中に設定しても
即座に反映されます。

---

### fontLanguages

プロパティ \ アクセス: `r/w`

**型**: `Object`

**解説**

言語連動フォント置換表

文字体系ごとの別フォント ( Noto Sans JP / TC / SC など ) を持つ多言語 UI で、
表示言語に応じてフォント解決時にファミリを差し替えるための表です
( クラス全体に効く static 相当 )。日中で共有しているコードポイントの漢字を、
表示言語に合った地域字形で描画できます。

言語コードをキーに、`map` ( ファミリ名または [registerFont](#registerfont) の
別名 → 置換先ファミリ ) と `fallback` ( 任意。その言語のときの theme 既定
ファミリチェーンの並び ) を持つ辞書 ( または同形の JSON 文字列 ) を代入します。

```tjs
global.ElementsDialog.fontLanguages = %[
"tc" => %[ "map" => %[ "Noto Sans JP" => "Noto Sans TC" ] ],
"sc" => %[ "map" => %[ "Noto Sans JP" => "Noto Sans SC" ] ] ];
global.ElementsDialog.language = "sc";   // 以後 "Noto Sans JP" 指定は SC フォントで描画
```

`map` は widget の `"font"` 指定と theme 既定チェーンの各ファミリトークンに
適用され、`"#tag=val"` の可変軸サフィックスは温存されます ( JP/TC/SC が同じ
軸を持つ可変フォントならウェイト指定がそのまま引き継がれます )。適用される
言語は widget の明示 `"locale"` があればそれ、無ければ [language](#language)
です。表にエントリの無い言語では置換されません。

画面 JSON / app.jsonc の top-level `"font_languages"` と同じ表で、言語単位に
マージ登録されます ( 後から設定した方が言語ごとに上書き )。読み出すと最後に
代入した表を JSON 文字列で返します ( 未設定なら空文字。画面 JSON 側の宣言は
含みません )。

`text_area` はビルド時にフォントが確定するため、表示中の言語切替には追従
しません ( 画面を開き直すと反映されます )。

---

### virtualKeyboard

プロパティ \ アクセス: `r/w`

**型**: `String`

**解説**

内蔵仮想キーボードの動作モード

テキスト欄 ( `input_box` 等 ) に focus が入ったとき、OS のソフトウェア
キーボードの代わりに Elements 内蔵の英数キーボードを出すかどうかを
指定します。設定できる値は次の通りです。

| 値 | 意味 |
|---|---|
| `"auto"` | 既定。物理キーボードが接続されていないときだけ出す |
| `"always"` | 物理キーボードがあっても常に出す ( テスト用。デスクトップでも出る ) |
| `"never"` | 出さない ( OS 側に任せる )。表示中なら閉じる |

初期値は環境変数 `KRKRZ_FORCE_VIRTUAL_KEYBOARD=1` があれば `"always"`、
無ければ `"auto"` です。

出るのは **Elements のテキスト欄に focus が入ったとき**で、ゲーム側が
自前で描いている入力欄では出ません。押鍵は貯めずにその場で入力先へ
流し込まれるため、入力欄がリアルタイムに更新されます。
現バージョンでは大文字英数字のみ対応です。

動くサンプルは [elements_panel](../demos.md#elements_panel) です。

**関連:** [ElementsDialog.hasPhysicalKeyboard](ElementsDialog.md#hasphysicalkeyboard)

---

### hasPhysicalKeyboard

プロパティ \ アクセス: `r`

**型**: `Boolean`

**解説**

物理キーボードの有無

物理 ( ハードウェア ) キーボードが接続されているかを返します。読み出し専用。
デスクトップでは常に真、コンソール機等では USB キーボードの接続状態に
なります。ゲーム側が独自のソフトウェアキーボードを出すかどうかの判断に
使用します。

**関連:** [ElementsDialog.virtualKeyboard](ElementsDialog.md#virtualkeyboard)

---

### focusRing

プロパティ \ アクセス: `r/w`

**型**: `Boolean`

**解説**

フォーカス枠の表示

フォーカス中の要素に Elements が描く汎用の枠 ( 青い角丸 ) の表示です
( クラス全体に効く static 相当 )。既定は false ( 画面側が自前でフォーカスを描く前提 )。

```tjs
global.ElementsDialog.focusRing = true;     // アプリ全体で出す
```

button / slider / dial / thumbwheel の枠がまとめて付きます。部品をそのまま並べた
画面で、どこにフォーカスがあるかを見せたいときに使います。状態別の絵
( 通常 / オーバー / 押し下げ / 無効 ) を素材として持つ画像 UI では、汎用の枠が
絵に重なって邪魔になるので既定の false のままにします。**フォーカス自体は生きている**ので、
キー/パッドのナビゲーションと hilite フレームへの切替は従来どおり動きます。

画面単位ではなくアプリ全体の設定です ( グローバルテーマのフラグ )。一時的に変える
画面は、入るときに読んで出るときに書き戻します ( 読み出しは最初の画面を出す前でも
実際に効く値を返します )。

クラス内から触るときは `global.ElementsDialog.focusRing` と書きます。ElementsDialog を継承した
クラスのメソッド内で素の `ElementsDialog` と書くと親クラス参照になり、static プロパティへの
代入が「メンバが見つかりません」になります。

---

### baseSize

プロパティ \ アクセス: `r/w`

**型**: `Array`

**解説**

UI の author 基準面サイズ

オーバレイ表示の拡縮率 ( fit ) の分母になる基準面のサイズを `[w, h]` の
配列で指定します。void ( または要素の無い配列 ) を設定すると既定 =
ゲームの基準面 ( primaryLayer のサイズ ) に戻ります。設定していないときの
getter は void です。

ゲーム画面と別解像度で UI を author しているタイトル ( ゲーム画面
640x400 / UI 1920x1080 等 ) で設定すると、部分パネルの拡縮が author 基準
どおりになり、ゲーム側の primaryLayer サイズ変更 ( 低解像度機種の
エミュレーション等 ) にも巻き込まれません。表示中の画面にも次のフレーム
から反映されます。

**関連:** [ElementsDialog.renderScale](ElementsDialog.md#renderscale)

---

### renderScale

プロパティ \ アクセス: `r/w`

**解説**

オーバーレイの描画密度モード

overlay の描画密度モードです ( クラス全体に効く static 相当 )。

- 0 ( 既定 ) = auto: 最終 present サイズで直接ラスタライズ。
- >0 = authored 論理サイズ × この倍率で描き、present 時に拡縮 ( 1.0 = 原寸レンダ→拡縮表示、
2.0 = supersampling 相当 )。

表示中の画面にも次フレームから反映されます ( 描画品質/負荷の比較用 )。

---

### renderCache

プロパティ \ アクセス: `r/w`

**解説**

オーバーレイの再ラスタライズ抑止

true ( 既定 ) の間、変化の無いフレームはダイアログの再ラスタライズ ( CPU ) と
テクスチャ再アップロードを省略し、前回の描画結果をそのまま提示します
( クラス全体に効く static 相当 )。アイドル中の CPU 負荷が大きく下がります。

入力イベント・フォーカス/ホバー変化・パーツ演出再生中・setVar の実変化・
テキスト欄キャレットの点滅・画面遷移エフェクト中などは自動的に再描画されます。
false にすると従来どおり毎フレーム再描画します ( 負荷比較・問題切り分け用 )。

---

### partialRedraw

プロパティ \ アクセス: `r/w`

**解説**

オーバーレイの部分再描画

true ( 既定 ) の間、変化した範囲が矩形で特定できる場合は**その矩形だけ**を
再ラスタライズしてテクスチャへ部分転送します ( クラス全体に効く static 相当 )。
矩形が特定できるのはテキスト欄のキャレット点滅などに限られ、入力・フォーカス
変化・パーツ演出・setVar などは従来どおり全面再描画になります。

[ElementsDialog.renderCache](ElementsDialog.md#rendercache) が有効なときのみ機能します
( 前回の描画結果が残っていることが前提 )。false にすると変化フレームは
常に全面再描画します ( 負荷比較・問題切り分け用 )。実際に部分再描画できた
回数は [ElementsDialog.renderStats](ElementsDialog.md#renderstats) の "partials" で確認できます。

---

### renderCount

プロパティ \ アクセス: `r/w`

**解説**

ラスタライズ累計回数 ( 読み取り専用 )

実際にラスタライズ ( 再描画 ) を行った累計回数です ( クラス全体で共通 )。
アイドル時に増えていなければ renderCache が効いています ( 検証・負荷比較用 )。

---

### renderStats

プロパティ \ アクセス: `r/w`

**解説**

描画パイプラインの区間計測 ( 読み取り専用 )

オーバーレイ描画の負荷内訳を Dictionary で返します ( クラス全体で共通の累積値 )。
時間はすべてマイクロ秒です:
%[ "frames" => 提示フレーム数, "updates" => 状態更新回数,
"rasters" => ラスタライズ回数, "partials" => うち部分再描画だった回数,
"cachedPresents" => ラスタ省略提示回数,
"presents" => 提示回数, "totalUs" => 描画処理全体, "updateUs" => 状態更新,
"rasterUs" => CPU ラスタライズ, "acquireUs" => バッファ確保,
"uploadUs" => テクスチャ転送, "presentUs" => 提示 ]

累積値なので 2 回読んで差分を取り、経過実時間との比で
「Elements が消費した時間・割合」を計算します
( [ElementsDialog.renderStatsReset](ElementsDialog.md#renderstatsreset) で 0 クリア )。
計測用のベンチ画面がコアデモ `elements_bench` にあります
( シナリオ切替 + renderCache A/B + 500ms ごとの内訳表示 )。

---

### a11yActive

プロパティ \ アクセス: `r`

**型**: `bool`

**解説**

スクリーンリーダーが接続中かどうか ( 読み取り専用 )

OS のスクリーンリーダー等が読み上げツリーを問い合わせ済みなら真です
( クラス全体で共通 )。最初の問い合わせで真になります。Windows では
ウィンドウが前面になったときに問い合わせが来るため、起動直後はまだ偽です。

「繋がっていたら本文を読ませる」判定に使う場合は、値をキャッシュせず
読む直前にこのプロパティを見るか、
[onA11yActiveChanged](#ona11yactivechanged) で受けてください。
`KRKRZ_USE_A11Y=OFF` のビルドと [a11yMode](#a11ymode) が `"off"` のときは
常に偽です。

**関連:** [ElementsDialog.onA11yActiveChanged](ElementsDialog.md#ona11yactivechanged)

---

### a11yMode

プロパティ \ アクセス: `r/w`

**型**: `String`

**解説**

読み上げツリーを OS へ出すかどうか

`"auto"` ( 既定 ) はスクリーンリーダーが繋がったときだけ働きます。`"off"` は
OS へ出しません ( クラス全体に効く static 相当 )。`"off"` でも
[Agent.a11yTree](Agent.md#a11ytree) などの検証用の口は使えます。
それ以外の文字列を代入すると無視してログに警告を出します。

---

### a11yLabel

プロパティ \ アクセス: `r/w`

**型**: `String`

**解説**

読み上げツリーの根 ( ウィンドウ ) の名前

ゲーム名や場面名を入れます ( クラス全体に効く static 相当 )。空文字 ( 既定 ) なら
最前面の画面の名前 ( 画面 JSON の `"a11y"` の `title` ) を使います。

---

### a11yLayers

プロパティ \ アクセス: `r/w`

**型**: `bool`

**解説**

Layer を読み上げツリーに自動で載せる

真にすると、メインウィンドウの primary layer 以下を辿ってゲーム本体の
ノードに足します ( 既定 false。クラス全体に効く static 相当 )。

載るのは次の Layer です。

- フォーカス連鎖に入っている Layer ( `focusable` かつ `joinFocusChain` )。
名前は `hint`、ロールは button ( `CheckBoxLayer` は check_box、
`EditLayer` は text_input )
- `a11yName` か `a11yRole` を持つ Layer ( フォーカスできなくてもよい )
- [ElementsPanel](ElementsPanel.md) を描いている Layer ( パネルの部品が
その下に並び、操作もパネルへ届く )

`visible` が偽の Layer と、`a11yHidden` が真の Layer は、子も含めて載りません。
Layer に生やせるメンバ ( `a11yName` / `a11yRole` / `a11yValue` /
`a11yDescription` / `a11yStates` / `a11yHidden` / `onA11yAction` ) は
[Layer](Layer.md) のクラス説明を参照してください。

[setGameA11y](#setgamea11y) と併用できます。並び順は setGameA11y のノードが先で、
フォーカスも setGameA11y に渡したものが優先です。読み直しは 150ms に 1 回まで
( フォーカス中の Layer が変わったら即時 ) で、スクリーンリーダーが繋がっている間か
REPL の読み上げログを取っている間だけ行います。WINVER ではその間、アイドル時も
continuous イベントが回り続けます。

**関連:** [ElementsDialog.setGameA11y](ElementsDialog.md#setgamea11y)

---

### showJson

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `json` | `&nbsp;` | JSON / JSONC 形式のレイアウト定義文字列を指定します。 |
| `grabFocus` | `true` | キーボードフォーカスを取得するかどうか ( 既定 true )。<br>true のときはパネルがキーボードフォーカスを取得し、input_box 等への文字<br>入力やウィジェットのキー / パッド操作ができます。<br>false のときはフォーカスを取らず、キー入力はホスト ( Window ) へ通ります。<br>表示専用の常駐 HUD 的なパネルに指定します。この場合パネル内の input_box 等<br>への文字入力はできません。マウス操作は grabFocus に関わらず有効です。 |
| `modal` | `grabFocus` | モーダル ( 入力独占 ) にするかどうか。省略時は後方互換で<br>grabFocus と同じ値になります。<br>`showJson(json, true, false)` = 「非モーダル + フォーカスあり」の中間状態で、<br>キー / パッドはパネルへ届いてウィジェットを操作でき ( パッドの十字 = フォーカス<br>ナビ / A = 決定 )、パネルが処理しなかったキーだけがホスト<br>( [Window.onKeyDown](Window.md#onkeydown) ) へ素通しされます。操作パネル用途は<br>この指定を推奨します。ホストが必ず受けたいキーは<br>[registerHotKey](#registerhotkey) で確保してください。<br>用途 3 態: モーダルダイアログ `showJson(json)` / 操作パネル<br>`showJson(json, true, false)` / 表示専用 HUD `showJson(json, false)`。 |

**戻り値**

表示開始に成功したら真を返します。

**解説**

JSON 文字列で非モーダルダイアログを表示する

指定された JSON / JSONC 形式のレイアウト定義からダイアログを構築し、
既存のゲーム画面にオーバーレイ表示します。表示中もメインループは
止まらず、ユーザ操作のたびに [onAction](#onaction) が発火します。
表示を終わらせるには [close](#close) を呼んでください。

**関連:** [ElementsDialog.showFile](ElementsDialog.md#showfile) / [ElementsDialog.registerHotKey](ElementsDialog.md#registerhotkey) / [ElementsDialog.onAction](ElementsDialog.md#onaction) / [ElementsDialog.close](ElementsDialog.md#close)

---

### showFile

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `path` | `&nbsp;` | JSON / JSONC ファイルのパスを指定します。 |
| `grabFocus` | `true` | キーボードフォーカスを取得するかどうか ( 既定 true )。詳細は [showJson](#showjson) を参照。 |
| `modal` | `grabFocus` | モーダルにするかどうか ( 省略時は grabFocus に追従 )。詳細は [showJson](#showjson) を参照。 |

**戻り値**

表示開始に成功したら真を返します。

**解説**

ファイルから非モーダルダイアログを表示する

指定パスから JSON / JSONC レイアウト定義を読み込み、[showJson](#showjson)
と同じ動作で表示します。パスは Storages 経由のパス指定が使えます。

**関連:** [ElementsDialog.showJson](ElementsDialog.md#showjson)

---

### showDict

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `dict` | `&nbsp;` | レイアウト定義の Dictionary を指定します。 |
| `grabFocus` | `true` | キーボードフォーカスを取得するかどうか ( 既定 true )。詳細は [showJson](#showjson) を参照。 |
| `modal` | `grabFocus` | モーダルにするかどうか ( 省略時は grabFocus に追従 )。詳細は [showJson](#showjson) を参照。 |

**戻り値**

表示開始に成功したら真を返します。

**解説**

Dictionary で非モーダルダイアログを表示する

[showJson](#showjson) のレイアウトを JSON 文字列ではなく TJS の
Dictionary / Array で直接指定する版です。内部で JSON へ変換して
同じ経路で表示します ( 変換仕様は [dictToJson](#dicttojson) と同じ )。

**関連:** [ElementsDialog.showJson](ElementsDialog.md#showjson) / [ElementsDialog.dictToJson](ElementsDialog.md#dicttojson)

---

### showModalJson

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `json` | `&nbsp;` | JSON / JSONC 形式のレイアウト定義文字列を指定します。 |
| `title` | `""` | 独立ウィンドウのタイトルを指定します ( 省略するとオーバーレイモードに切替わります )。 |
| `width` | `800` | 独立ウィンドウの幅をピクセル単位で指定します ( 既定値 800 )。 |
| `height` | `600` | 独立ウィンドウの高さをピクセル単位で指定します ( 既定値 600 )。 |

**戻り値**

action と values を保持する Dictionary が返ります。

**解説**

JSON 文字列でモーダルダイアログを表示する

指定された JSON / JSONC 定義からダイアログを構築し、閉じるまで
TJS の実行を止めてブロッキング表示します。

- 引数を JSON 1 個だけで呼ぶと、既存のゲーム画面にオーバーレイ表示
( in-game modal ) します。
- title 以降を渡すと独立した新しいネイティブウィンドウを開いて表示
します。

戻り値は次の構造の Dictionary です。

%[
action: <閉じた button の id ( Esc / × は "" )>,
values: %[ <id>: <値>, ... ]   // state widget の最終値マップ
]

モーダル表示中も [onAction](#onaction) は発火しますが、ダイアログを
閉じるのは `"close_on_click": true` 指定の button が押されたとき
( および Esc / × による中断 ) だけです。

**関連:** [ElementsDialog.showModalFile](ElementsDialog.md#showmodalfile) / [ElementsDialog.onAction](ElementsDialog.md#onaction)

---

### showModalFile

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `path` | `&nbsp;` | JSON / JSONC ファイルのパスを指定します。 |
| `title` | `""` | 独立ウィンドウのタイトルを指定します ( 省略するとオーバーレイモードに切替わります )。 |
| `width` | `800` | 独立ウィンドウの幅をピクセル単位で指定します ( 既定値 800 )。 |
| `height` | `600` | 独立ウィンドウの高さをピクセル単位で指定します ( 既定値 600 )。 |

**戻り値**

action と values を保持する Dictionary が返ります。

**解説**

ファイルからモーダルダイアログを表示する

指定パスから JSON / JSONC レイアウト定義を読み込んで [showModalJson](#showmodaljson)
と同じ動作で表示します。パスは Storages 経由のパス指定が使えます。

**関連:** [ElementsDialog.showModalJson](ElementsDialog.md#showmodaljson)

---

### showModalDict

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `dict` | `&nbsp;` | レイアウト定義の Dictionary を指定します。 |
| `title` | `""` | 独立ウィンドウのタイトルを指定します ( 省略するとオーバーレイモードに切替わります )。 |
| `width` | `800` | 独立ウィンドウの幅をピクセル単位で指定します ( 既定値 800 )。 |
| `height` | `600` | 独立ウィンドウの高さをピクセル単位で指定します ( 既定値 600 )。 |

**戻り値**

action と values を保持する Dictionary が返ります。

**解説**

Dictionary でモーダルダイアログを表示する

[showModalJson](#showmodaljson) のレイアウトを TJS の Dictionary /
Array で直接指定する版です。引数 1 個で呼ぶとオーバーレイ、title
以降を渡すと独立ウィンドウで表示する点、および戻り値の形式は
[showModalJson](#showmodaljson) と同じです。

**関連:** [ElementsDialog.showModalJson](ElementsDialog.md#showmodaljson) / [ElementsDialog.showDict](ElementsDialog.md#showdict)

---

### dictToJson

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `value` | `&nbsp;` | 変換する値 ( Dictionary / Array / 基本型 ) を指定します。 |

**戻り値**

JSON 文字列が返ります。

**解説**

Dictionary / Array を JSON 文字列へ変換する

[showDict](#showdict) / [showModalDict](#showmodaldict) が内部で行う
変換をそのまま呼び出すユーティリティです。Dictionary で組み立てた
レイアウトを JSON 資材として保存する、変換結果を確認する、といった
用途に使えます。インスタンスを作らず `ElementsDialog.dictToJson(...)` として
呼べます。

対応する値の型は void / Integer / Real / String / Dictionary / Array
です。それ以外 ( Octet や一般のオブジェクト、循環参照、非有限の実数 )
は例外になります。

**関連:** [ElementsDialog.showDict](ElementsDialog.md#showdict)

---

### showFlow

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `manifestPath` | `&nbsp;` | app.jsonc マニフェストの Storages パスを指定します。 |

**戻り値**

action と values を保持する Dictionary が返ります。

**解説**

マニフェストから複数画面フローをブロッキング表示する

`app.jsonc` 形式のマニフェスト ( Storages 経由のパス指定 ) を読み込んで、
複数画面の遷移を含むフローを既存のゲーム画面にオーバーレイで実行します。
フロー終了まで TJS の実行を止め、最後に閉じた画面の Dictionary
`%[ action, values ]` を返します。

画面が切り替わるたびに [onScreen](#onscreen) / [onScreenLeave](#onscreenleave)、
各 widget の操作で [onAction](#onaction) が発火します。

画面 JSON の `transitions` エントリを object 形式にすると、画面切替時の
遷移エフェクトを宣言できます ( `effect: "fade"` = クロスフェード /
`effect: "universal"` = rule 画像によるユニバーサルトランジション。
`duration` = 所要 ms ( 省略時 200 )、universal では追加で `rule` =
rule 画像パス ( 宣言した画面からの相対 / Storages パス / autopath 検索 )、
`vague` = 境界ぼかし幅 0〜255 ( 省略時 64 ) を指定します )。

```json
"transitions": {
"next": { "target": "s2", "effect": "fade", "duration": 300 },
"back": { "target": "<back>", "effect": "universal",
"rule": "rule.png", "vague": 64, "duration": 500 }
}
```

**関連:** [ElementsDialog.showFlowScreens](ElementsDialog.md#showflowscreens) / [ElementsDialog.startFlow](ElementsDialog.md#startflow)

---

### showFlowScreens

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `screensDict` | `&nbsp;` | 画面名 ( 文字列 ) をレイアウト定義 ( JSON 文字列、または Dictionary / Array ) にマップする Dictionary。両形式の混在も可能です。 |
| `entry` | `&nbsp;` | 起点画面名 ( screensDict のキー ) を指定します。 |

**戻り値**

action と values を保持する Dictionary が返ります。

**解説**

インライン定義から複数画面フローをブロッキング表示する

ファイル I/O を介さず、Dictionary で画面名 → レイアウト定義を渡して
フローを実行する [showFlow](#showflow) のインライン版です。
動作と戻り値は [showFlow](#showflow) と同じです。

**関連:** [ElementsDialog.showFlow](ElementsDialog.md#showflow) / [ElementsDialog.startFlowScreens](ElementsDialog.md#startflowscreens)

---

### startFlow

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `manifestPath` | `&nbsp;` | app.jsonc マニフェストの Storages パスを指定します。 |
| `grabFocus` | `true` | 真でキーボード / ゲームパッドフォーカスを取ります ( 既定値 真 )。偽を指定するとフォーカスを取らない常駐 HUD として表示されます。 |

**戻り値**

開始に成功したら真を返します。

**解説**

非モーダル ( 常駐 ) 複数画面フローを開始する

[showFlow](#showflow) と同じマニフェストを非モーダル ( 非ブロッキング ) で
開始し、即座に戻ります。ゲーム画面に出しっぱなしで進行させられるため、
メインメニューや HUD のような常駐 UI に適しています。

画面遷移は JSON 側 `transitions` 定義で行います。ボタン押下等を起点に
TJS 側で処理する場合は、`"close_on_click"` を指定しない button の
[onAction](#onaction) で振り分けてください。明示的に終了させるには
[close](#close) を呼び、teardown が完了したかどうかは
[active](#active) で判別できます。

**関連:** [ElementsDialog.startFlowScreens](ElementsDialog.md#startflowscreens) / [ElementsDialog.showFlow](ElementsDialog.md#showflow) / [ElementsDialog.active](ElementsDialog.md#active)

---

### startFlowScreens

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `screensDict` | `&nbsp;` | 画面名 ( 文字列 ) を JSON 文字列にマップする Dictionary。 |
| `entry` | `&nbsp;` | 起点画面名 ( screensDict のキー ) を指定します。 |
| `grabFocus` | `true` | 真でキーボード / ゲームパッドフォーカスを取ります ( 既定値 真 )。偽を指定するとフォーカスを取らない常駐 HUD として表示されます。 |

**戻り値**

開始に成功したら真を返します。

**解説**

インライン定義から非モーダル ( 常駐 ) 複数画面フローを開始する

[showFlowScreens](#showflowscreens) と同じ Dictionary 形式の画面定義を
非モーダル ( 非ブロッキング ) で開始する [startFlow](#startflow) の
インライン版です。

**関連:** [ElementsDialog.startFlow](ElementsDialog.md#startflow) / [ElementsDialog.showFlowScreens](ElementsDialog.md#showflowscreens)

---

### close

メソッド

**解説**

ダイアログを閉じる

このインスタンスで開いた非モーダル / モーダルダイアログ ( フロー含む )
を閉じます。他のインスタンスが開いたダイアログは閉じません。

内部の teardown は次フレームで行われるため、close を呼んだ直後でも
しばらく [active](#active) は真のままです。次のモーダルを安全に
起動したい場合は [active](#active) が偽になるのを待ってください。

画面内の要素に `"animate"` の `"on": "exit"` 指定 ( 退場演出 ) がある
場合、close でも退場演出を再生し、完了してから閉じます ( その間も
[active](#active) は真のままです )。フロー実行中の close は画面遷移
( transitions ) を解決せず、フローごと終了します。

**関連:** [ElementsDialog.active](ElementsDialog.md#active)

---

### registerFont

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `family` | `&nbsp;` | 登録時に使うファミリ名を指定します。 |
| `path` | `&nbsp;` | フォントファイル ( .ttf / .otf ) の Storages パスを指定します。 |
| `weight` | `40` | weight 値を指定します ( 既定値 40 = normal )。 |
| `slant` | `0` | slant 値を指定します ( 既定値 0 = normal )。 |
| `stretch` | `50` | stretch 値を指定します ( 既定値 50 = normal )。 |

**戻り値**

実際に登録された family 名 ( embedded 優先 )。

**解説**

Elements 用フォントの登録

Elements ダイアログで使用するフォントを krkrz Storages 経由で登録
します。glyphware がファイルから読み取った embedded family 名 ( 取れな
かった場合は空文字 ) を戻り値として返します。スクリプトはこの戻り値
を見て theme への組込みやログ表示に利用できます。

weight / slant / stretch は font_constants の整数値です ( 詳細は
`StoragesResourceLoader.h` を参照 )。

**関連:** [ElementsDialog.registerFontDir](ElementsDialog.md#registerfontdir)

---

### registerFontDir

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `dir` | `&nbsp;` | 登録対象ディレクトリの Storages パスを指定します。 |

**戻り値**

登録できたフォントの本数が返ります。0 = 1 本も登録できていない
( ディレクトリが無い / フォントが無い )。例外にはならず、
代わりに警告ログを出します。

**解説**

Elements 用フォントの一括登録

指定ディレクトリ配下の .ttf / .otf を全て列挙して登録します ( ファイル
名から family / weight / slant / stretch を推定 )。dir は Storages 経由の
パス指定で、相対パス ( "font/" ) も `System.exePath + "data/font/"` の
ような正規化済みパスも使えます。XP3 内のディレクトリを指すときは
`"data.xp3>font/"` のようにアーカイブを明示してください
( addAutoPath でマウントしただけではディレクトリ列挙はできません )。
OS のパス ( "D:/foo/font/" ) をそのまま渡すと 0 本になります。

**関連:** [ElementsDialog.registerFont](ElementsDialog.md#registerfont)

---

### registerHotKey

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `key` | `&nbsp;` | 仮想キーコード ( VK_ESCAPE 等 )。キーのほか、パッドボタン<br>( VK_PAD1 〜 VK_PAD12 等 ) とマウスボタン ( VK_LBUTTON / VK_RBUTTON /<br>VK_MBUTTON / VK_XBUTTON1 / VK_XBUTTON2 ) も同じ空間で指定できます。<br>印字キーの登録は非推奨です ( onKeyPress の文字イベントまでは抑止<br>されません )。 |
| `shift` | `0` | 修飾キーの組合せ ( ssShift \| ssAlt \| ssCtrl、既定 0 )。<br>キー down は完全一致で判定し、up はキーのみの一致で対にバイパスします。 |
| `duringTextInput` | `false` | 真にすると、ダイアログ内のテキスト入力ウィジェット<br>( input_box 等 ) にキャレットがある間も有効になります。既定の偽では<br>テキスト入力中は抑止され、ESC / BackSpace 等を入力欄から奪いません。 |

**戻り値**

戻り値はありません。同じ ( key, shift ) の再登録は
duringTextInput の上書きになります。

**解説**

ホストホットキーの登録

「ダイアログにフォーカスを渡しつつ、特定のキーだけは必ずホスト側で
受けたい」ためのバイパス機構です。登録したキーはダイアログへ渡らず、
そのまま通常のゲーム入力経路
( [Window.onKeyDown](Window.md#onkeydown) /
[Window.onMouseDown](Window.md#onmousedown) 等 ) へ届きます
( 専用イベントはありません )。

入力の配送優先順位は次の一列です。

1. モーダルダイアログ ( 全入力を独占。ホットキーより優先 )
2. ホストホットキー ( ダイアログをバイパスしてホストへ )
3. フォーカスを持つ非モーダルパネル ( 未処理キーのみ素通し )
4. ゲーム / レイヤ

ESC でのシーン復帰や PageUp/Down での画面切替を、slider 等を含む
操作パネル ( `showJson(json, true, false)` ) の表示中でも確実に効かせる
用途を想定しています。

**関連:** [ElementsDialog.unregisterHotKey](ElementsDialog.md#unregisterhotkey) / [ElementsDialog.clearHotKeys](ElementsDialog.md#clearhotkeys) / [ElementsDialog.showJson](ElementsDialog.md#showjson)

---

### unregisterHotKey

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `key` | `&nbsp;` | 仮想キーコードを指定します。 |
| `shift` | `0` | 修飾キーの組合せ ( 既定 0 )。 |

**解説**

ホストホットキーの解除

[registerHotKey](#registerhotkey) で登録したホットキーを解除します
( key と shift の両方が一致するエントリを削除 )。

**関連:** [ElementsDialog.registerHotKey](ElementsDialog.md#registerhotkey)

---

### clearHotKeys

メソッド

**解説**

ホストホットキーの全解除

[registerHotKey](#registerhotkey) で登録したホットキーを全て解除します。

**関連:** [ElementsDialog.registerHotKey](ElementsDialog.md#registerhotkey)

---

### beginKeyCapture

メソッド

**戻り値**

捕捉を始められたら真。ダイアログが表示されていない ( アクティブでない ) ときは偽。

**解説**

キー捕捉を始める

「次に押されたキーをそのまま受け取る」ためのメソッドです。キー割り当ての設定画面で
「割り当てるキーを押してください」と出すときのように、キーをウィジェットの操作
( フォーカス移動・決定・Esc で閉じる等 ) に使わせず、TJS で判定したい場面で使います。

捕捉中のダイアログがキーボードフォーカスを持っている間は、キーの押下がすべて
[onKeyCapture](#onkeycapture) へ届き、ウィジェットには渡りません。

- モーダルの上でも、[registerHotKey](#registerhotkey) で登録したキーよりも優先します。
ただし [System.registerHotKey](System.md#registerhotkey) の最上位ホットキーは
先に効きます。
- Shift / Ctrl / Alt の単独押し、ゲームパッドのボタン ( `VK_PAD*` )、
オートリピート ( `ssRepeat` 付き ) も届きます。リピートを無視するかは受け手が決めます。
- 左以外のマウスボタン ( 右 / 中 / X ) の押下も `VK_RBUTTON` などで届きます
( 右クリックで取り消す、など )。左クリックは通常どおりウィジェットへ届きます。
- キーを離したときのイベントと文字入力は、捕捉中は捨てます。
- 捕捉したキーを押したまま捕捉を終えても ( ダイアログを閉じても )、背面の画面へ
リピートが漏れることはありません。

[endKeyCapture](#endkeycapture) を呼ぶか、ダイアログを閉じると捕捉は終わります。

説明文だけのダイアログを設定画面の上にモーダルで重ね、そのダイアログで
捕捉するのが典型的な使い方です。[onKeyCapture](#onkeycapture) の中から
[close](#close) を呼んでもかまいません。

```tjs
var dlg = new ElementsDialog();
dlg.onKeyCapture = function(key, shift) {
if (shift & ssRepeat) return;          // リピートは無視
if (key == VK_RBUTTON) { close(); return; }   // 右クリックで取り消し
assignKey(key);
close();
} incontextof dlg;
dlg.showJson(promptJson);
dlg.beginKeyCapture();
```

**関連:** [ElementsDialog.endKeyCapture](ElementsDialog.md#endkeycapture) / [ElementsDialog.onKeyCapture](ElementsDialog.md#onkeycapture)

---

### endKeyCapture

メソッド

**戻り値**

終えられたら真。ダイアログが表示されていない ( アクティブでない ) ときは偽。

**解説**

キー捕捉を終える

[beginKeyCapture](#beginkeycapture) で始めた捕捉を終えます。ダイアログを閉じた場合は
自動で終わるので、呼ぶ必要はありません。

**関連:** [ElementsDialog.beginKeyCapture](ElementsDialog.md#beginkeycapture)

---

### registerImage

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `name` | `&nbsp;` | ストア上の名前 ( `mem://<name>` で参照 )。 |
| `path` | `&nbsp;` | 登録する画像の統一ストレージパス。 |

**戻り値**

読込・登録に成功したかどうか。

**解説**

実行時画像を登録する

統一ストレージパス path のファイルを name で実行時画像ストアへ登録します。jsonc の
image ウィジェット等からは `"mem://<name>"` で参照します。セーブサムネイル等、実行時に
変わる画像を Elements へ渡すための仕組みです。表示中の画面に `mem://<name>` の
image ウィジェットがあれば、再登録した時点で再デコードされ即時反映されます
( 画面の開き直しは不要。パネルにも反映されます )。登録前に build した
ウィジェットは空表示のままなので、初回は画面を開く前に登録してください。

---

### registerLayerImage

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `name` | `&nbsp;` | ストア上の名前 ( `mem://<name>` で参照 )。 |
| `layer` | `&nbsp;` | 画素を取り出す Layer。Layer 以外を渡すと例外になります。 |
| `left` | `0` | 取り出す範囲の左端 ( 省略時 0 )。 |
| `top` | `0` | 取り出す範囲の上端 ( 省略時 0 )。 |
| `width` | `&nbsp;` | 取り出す範囲の幅 ( 省略時は画像の右端まで )。範囲は画像の内側に丸めます。 |
| `height` | `&nbsp;` | 取り出す範囲の高さ ( 省略時は画像の下端まで )。 |

**戻り値**

登録できたかどうか。画像が無い / 範囲が空のときは偽。

**解説**

Layer の画素を実行時画像として登録する

layer の画像 ( メイン画像 ) の画素を、エンコードもファイルも介さずに name で実行時画像
ストアへ登録します。TJS で描いた絵 ( TextRender でメッセージ窓と同じ書体で描いた文字など )
を、一覧の送りのたびに渡すような用途向けです。参照のしかた ( `"mem://<name>"` )、
再登録で表示中の image がその場で差し替わること、[unregisterImage](#unregisterimage)
で消せることは [registerImage](#registerimage) と同じです。1 つの name に入るのは
ファイルの画像か Layer の画素のどちらか一方で、登録し直すと種類ごと置き換わります。

アルファの扱いはレイヤの種類で決まります。`ltAddAlpha` は乗算済みとしてそのまま、
`ltOpaque` はアルファを無視して不透明、それ以外は乗算していないアルファとして登録時に
乗算します。

**関連:** [ElementsDialog.registerImage](ElementsDialog.md#registerimage)

---

### unregisterImage

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `name` | `&nbsp;` | 削除する画像の名前。 |

**解説**

実行時画像を削除する

[registerImage](#registerimage) で登録した name を実行時画像ストアから削除します。

---

### clearImages

メソッド

**解説**

実行時画像をすべて消去する

実行時画像ストアを全消去します。

---

### setSharedVar

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `name` | `&nbsp;` | 変数名。 |
| `value` | `&nbsp;` | 設定する値 ( 文字列 )。 |

**解説**

セッション共有変数を書き換える

画面 JSON の `"shared_vars"` が宣言した「画面をまたいで保つ変数」を書き換えます。
変数 store は画面ごとに作り直されますが、`"shared_vars"` のパターン
( 完全一致、または末尾 `*` の前方一致 ) に一致する変数はセッション共有ストアと
双方向になり、次に開く画面へ引き継がれます。画面が未構築でも書けます。

どの値を持ち回るかは画面側が決めるのでホスト実装は不要ですが、ゲームの
セーブデータへ落とす / ロード後に流し込むときにこのメソッドを使います。

---

### getSharedVars

メソッド

**戻り値**

変数名 => 値 の辞書配列。

**解説**

セッション共有変数をすべて取得する

セッション共有変数の現在値を辞書配列 ( 変数名 => 値 ) で返します。セーブデータへ
書き出す用途を想定しています。値は文字列です。

共有側へ出るのは「変化として書かれた」値だけで、ウィジェットの初期値
( `"initial"` / `"value"` ) は出ません。「誰も触っていない項目」が最初に開いた
画面の既定で固定されるのを避けるためです。

---

### clearSharedVars

メソッド

**解説**

セッション共有変数をすべて捨てる

セッション共有ストアを空にします。タイトルへ戻るとき、セーブデータをロードする
直前などに呼びます。

---

### setAtlasImage

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `name` | `&nbsp;` | 画面 JSON で宣言したアトラス名。 |
| `path` | `&nbsp;` | 差し替える画像のパス ( 画面の `resource_base` 起点 )。 |

**戻り値**

差し替えられたかどうか ( 未宣言 / 読込失敗なら false。表示は変わりません )。

**解説**

差し替え可能アトラスの絵を差し替える

画面 JSON の `"atlases"` で `"swappable": true` と宣言したアトラスの画像を、
実行時に別の 1 枚へ差し替えます。ウィジェットは作り直さないので、レイアウトも
フォーカスもそのまま保たれます。CG 鑑賞のグループタブのように「同じ画面・
違う絵の束」を切り替える用途向けです。

差し替え先は**同じ矩形割り**である必要があります。ウィジェットが持つ
frames / rect は変わらないので、絵の位置がずれると別の絵が出ます。

---

### swappableAtlases

メソッド

**戻り値**

アトラス名の配列。

**解説**

差し替え可能なアトラス名の一覧を取得する

いま [setAtlasImage](#setatlasimage) で差し替えられるアトラス名を配列で返します。
検証パネルや REPL からの確認用です。

---

### setVar

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `name` | `&nbsp;` | 変数名。 |
| `value` | `&nbsp;` | 設定する値 ( 文字列 )。 |

**戻り値**

書き込めたかどうか。

**解説**

表示中ダイアログの変数を書き換える

表示中ダイアログの変数 store へ値を書き込みます。JSON で `"text_var": name` を指定した
label 等が次フレームで更新されます。自分のインスタンスが非アクティブなら false を返します。

---

### getVar

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `name` | `&nbsp;` | 変数名。 |

**戻り値**

変数の値 ( 文字列 )。未知の変数なら void。

**解説**

表示中ダイアログの変数を読み出す

表示中ダイアログの変数 store から値を読み出します。[setVar](#setvar) で
書いた値だけでなく、画面側が書いた値 ( `"vars_on_hover"` /
`"vars_on_focus"` / slider の `"value_var"` / `"drag_at_var"` /
一覧の `"index_offset_var"` 等 ) も同じ store から読めます。

未知の変数名、または自分のインスタンスが非アクティブなら void を返します
( 空文字列と区別できます )。変化した時点で知りたい場合は
[onVar](#onvar) を実装します。

---

### listVars

メソッド

**戻り値**

変数記述 Dictionary の配列。非アクティブなら空配列。

**解説**

表示中ダイアログの変数一覧を取得する

表示中ダイアログが使っている変数を名前順の配列で返します。要素は
`name` / `value` / `usedBy` を持つ Dictionary で、`usedBy` は
`id` ( いちばん近い祖先の widget id ) と `kind` ( 参照している JSON の
キー。`"text_var"` / `"visible_var"` / `"value_var"` 等 ) を持つ
Dictionary の配列です。

参照だけあって一度も書かれていない変数、逆に参照は無いが
[setVar](#setvar) で作った変数も載ります。デバッグパネルや画面 JSON の
検証に使います。

---

### focus

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `id` | `&nbsp;` | フォーカスを移す widget の id。 |

**戻り値**

依頼できたかどうか。非アクティブなら false。

**解説**

指定 id の widget へフォーカスを移す

表示中ダイアログの widget ( JSON の `"id"` で指定 ) へフォーカスを
移します。input_box は編集フォーカス ( キャレット表示 + テキスト受理 )
になります。`at_var` の park / unpark などで画面を組み替えた後に、
入力先を明示的に移す用途を想定しています。

戻り値は「インスタンスへフォーカス移動を依頼できたか」で、id の存在
確認はしません。自分のインスタンスが非アクティブなら false を返します。

---

### activate

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `id` | `&nbsp;` | 実行する widget の id。 |

**戻り値**

実行できたかどうか。id 不明 / 非アクティブなら false。

**解説**

指定 id の widget を実行する

表示中ダイアログの widget ( JSON の `"id"` で指定 ) へフォーカスを移して
実行 ( Enter 相当 ) します。[Agent.dialogClick](Agent.md#dialogclick) の
インスタンス版で、[ElementsPanel.activate](ElementsPanel.md#activate) と
同形です。

**関連:** [ElementsDialog.focus](ElementsDialog.md#focus)

---

### trimAtlasCache

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `budget` | `&nbsp;` | 切り詰める上限 ( バイト )。0 / 省略で使われていない分を全解放。 |

**戻り値**

解放できたバイト数。

**解説**

アトラスのデコードキャッシュを切り詰める

アトラスのデコードキャッシュを `budget` バイトまで切り詰めます。
0 ( 既定 ) を渡すと「使われていないものを全部」手放します。
戻り値は解放できたバイト数です。

⚠ **表示中の画面が使っているアトラスは参照が残っているので捨てられません。**
場面の切れ目 ( 画面を閉じた後 ) に呼んでください。

```tjs
dlg.close();
var freed = global.ElementsDialog.trimAtlasCache();   // 使っていない分を全部
```

予算そのものは変わりません ( 一時的な切り詰め )。恒久的に下げたい場合は
[atlasCacheBudget](#atlascachebudget) へ代入します。

**関連:** [ElementsDialog.atlasCacheStats](ElementsDialog.md#atlascachestats)

---

### setPadIconBase

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `dir` | `&nbsp;` | pad_icon 素材のベースディレクトリ ( 統一ストレージパス )。 |

**解説**

pad_icon のベースディレクトリを設定する

pad_icon ( Kenney input prompts ) のベースディレクトリを設定します。dir は統一ストレージ
パス ( XP3 内でも可 )。配下に xbox/ps/switch/keyboard の各ディレクトリ + vector/*.svg がある
構成を想定します。未設定のままだと pad_icon は灰色プレースホルダになります。

本体は SVG を描く部品を持ちません。SVG のアイコンは、SVG を描けるプラグイン
( layerExVector など ) が読み込まれているときだけ描かれます。プラグインが無いときは、
画面 JSON の pad_icon は `use_font` を省略するとフォント版 ( 各ディレクトリの Kenney の
フォント ) で出ます。SVG 版を明示 ( `"use_font": false` ) した pad_icon はプレース
ホルダになります。

---

### setPadTheme

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `name` | `&nbsp;` | テーマ名。 |

**戻り値**

名前を解釈できたかどうか。

**解説**

pad_icon の全体テーマを設定する

pad_icon の全体テーマ ( `"xbox"` / `"ps"` / `"switch"` / `"keyboard"` / `"none"` ) を
設定します。`"auto"` を指定すると、接続しているパッドの系統
( [System.padStyle](System.md#padstyle) ) からテーマを自動選択します。系統が
判定できないプラットフォーム ( Windows など ) では、パッドが 1 つでも
つながっていれば `"xbox"`、1 つも無ければ `"keyboard"` になります
( パッドが無い状態で pad の絵を出しても、押せるキーが判らないためです )。

`"auto"` の判定はパッドの接続数と系統を見張っていて、**変化したその場で
決め直します**。コントローラを抜き差ししても画面を開き直す必要はなく、
表示中の画面の pad_icon も次の描画で新しいテーマの絵に差し替わります。
画面 JSON の top-level `"pad_theme"` が指定されていればそちらが優先されます。

**関連:** [ElementsDialog.setPadIconAlias](ElementsDialog.md#setpadiconalias)

---

### setPadIconAlias

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `theme` | `&nbsp;` | 対象のテーマ名 ( `"xbox"` / `"ps"` / `"switch"` / `"keyboard"` )。 |
| `name` | `&nbsp;` | 上書きする論理名。空文字ならそのテーマの上書きを全解除。 |
| `basename` | `&nbsp;` | 割り当てる素材の basename。空文字 / 省略でその名前の上書きを解除。 |

**戻り値**

テーマ名を解釈できたかどうか。

**解説**

pad_icon の名前解決をテーマ単位で上書きする

pad_icon の論理名 ( `"a"` / `"b"` / `"dpad"` など ) から実際の素材ファイル名
( Kenney pack の basename ) への対応表を、テーマ単位で上書きします。既定表
( `"a"` = Enter / `"b"` = Esc / `"dpad"` = 矢印 … ) がタイトルの実際のキー
割り当てと違うときに使います。

```tjs
// キャンセルが Esc ではなく BackSpace のタイトル
global.ElementsDialog.setPadIconAlias("keyboard", "b", "keyboard_backspace");
```

上書きは既定表より優先されます。basename に空文字を渡すとその名前の上書き
だけを解除、name に空文字を渡すとそのテーマの上書きを全解除します。いずれも
表示中の画面へ次の描画から反映されます。

**関連:** [ElementsDialog.setPadTheme](ElementsDialog.md#setpadtheme)

---

### renderStatsReset

メソッド

**解説**

描画計測カウンタのリセット

[ElementsDialog.renderStats](ElementsDialog.md#renderstats) の累積カウンタを 0 クリアします。
計測区間の開始時に呼びます。

---

### announce

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `text` | `&nbsp;` | 読ませる文字列。 |
| `assertive` | `false` | 真なら割り込みを指定します ( 既定 false )。実際にどう扱うかは<br>スクリーンリーダー次第です。 |

**解説**

スクリーンリーダーに読ませる

text をスクリーンリーダーに読み上げさせます ( クラス全体に効く static 相当 )。
最前面のダイアログの live region に入り、ダイアログが 1 つも無ければゲーム本体の
live region に入ります。同じ文を続けて渡しても毎回読みます。

スクリーンリーダーが繋がっていなくても受け付けます ( 繋がった時点で最新の状態が
渡ります )。REPL の動作中は読み上げログ ( [Agent.a11yLog](Agent.md#a11ylog) ) にも
残ります。

```tjs
global.ElementsDialog.announce("セーブしました");
global.ElementsDialog.announce("体力が残りわずかです", true);   // 割り込み
```

仕様の全体は [アクセシビリティ (スクリーンリーダー) 対応](../specification/accessibility.md)
を参照してください。

**関連:** [ElementsDialog.a11yActive](ElementsDialog.md#a11yactive)

---

### setGameA11y

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `nodes` | `&nbsp;` | ノードの辞書の配列。 |
| `focus` | `&nbsp;` | フォーカスを置くノードの `id` ( 省略で無し )。 |

**解説**

ゲーム本体の UI を読み上げツリーに載せる

Layer に描いた選択肢・メニュー・設定画面などは Elements の外にあるので、
スクリプトからノードの表を渡して読み上げツリーに載せます ( クラス全体に効く
static 相当 )。呼ぶたびに表全体を差し替えます ( 差分は本体が取ります )。

```tjs
global.ElementsDialog.setGameA11y([
%[ id:"choices", role:"list", name:"選択肢" ],
%[ id:"c1", role:"list_item", name:"北へ行く", parent:"choices", rect:[100,400,600,48] ],
%[ id:"c2", role:"list_item", name:"南へ行く", parent:"choices", rect:[100,460,600,48] ],
%[ id:"vol", role:"slider", name:"音量", value:"50%", num_value:50, num_min:0, num_max:100 ],
], "c1");
```

ノードの辞書のキー:

- `id` ... 必須。一意な文字列。空か重複しているノードはログを出して飛ばします
- `role` ... `button` / `toggle_button` / `check_box` / `radio_button` / `tab` /
`menu_item` / `list` / `list_item` / `slider` / `spin_button` / `text_input` /
`label` / `heading` / `image` / `status` / `group` ( 省略と未知の値は group )
- `name` / `value` / `description` ... 名前 / 値 / 補足説明
- `states` ... 配列か `"focusable,checked"` の形。`focusable` / `disabled` /
`checked` / `selected` / `expanded` / `read_only`
- `rect` ... primary layer の座標 `[x, y, w, h]`。省略すると子を囲む矩形。
ウィンドウの拡縮とレターボックスは本体が換算します
- `parent` ... 親の `id`。省略で最上位
- `num_value` / `num_min` / `num_max` / `num_step` ... slider / spin_button の数値

ゲーム本体のノードはダイアログより下に並び、モーダルなダイアログの表示中は
隠れます。スクリーンリーダーからの操作は
[onGameA11yAction](#ongamea11yaction) に届きます。本体はフォーカスや値を
自分では動かさないので、スクリプトがゲームの状態を変えてから
`setGameA11y` を呼び直してください。メインウィンドウのみが対象です。

**関連:** [ElementsDialog.clearGameA11y](ElementsDialog.md#cleargamea11y) / [ElementsDialog.a11yLayers](ElementsDialog.md#a11ylayers)

---

### clearGameA11y

メソッド

**解説**

ゲーム本体のノードを全て外す

[setGameA11y](#setgamea11y) で載せたノードを全て外します。ゲーム本体の
枠と、[announce](#announce) が使う live region は残ります。

---

### onScreen

イベント

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `name` | `&nbsp;` | 入った画面の名前 ( マニフェストの画面キー ) 。 |

**解説**

フロー画面遷移通知 ( 画面に入った )

[showFlow](#showflow) / [startFlow](#startflow) 系で実行している
フローの画面に入ったタイミングで発火します。TJS 側で override して
ください。

**関連:** [ElementsDialog.onScreenLeave](ElementsDialog.md#onscreenleave)

---

### onScreenLeave

イベント

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `name` | `&nbsp;` | 出た画面の名前 ( マニフェストの画面キー ) 。 |
| `action` | `&nbsp;` | 画面を離れる契機となった button の id ( Esc / × は空文字列 ) 。 |

**解説**

フロー画面遷移通知 ( 画面から出た )

[showFlow](#showflow) / [startFlow](#startflow) 系で実行している
フローの画面から離れるタイミングで発火します。TJS 側で override
してください。

**関連:** [ElementsDialog.onScreen](ElementsDialog.md#onscreen)

---

### onAction

イベント

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `id` | `&nbsp;` | 発生元 widget の id 文字列。 |
| `payload` | `&nbsp;` | widget が伴って渡す値 ( 上記参照 )。 |

**解説**

ダイアログ上の操作通知

ダイアログ上で発生したアクション ( button click や state widget の値
変化 ) を受け取るイベントです。TJS 側で override してください。

非モーダル ( [showJson](#showjson) / [showFile](#showfile) ) では
表示中ずっと発火します。モーダル ( [showModalJson](#showmodaljson) /
[showModalFile](#showmodalfile) ) でも、`"close_on_click": true` で
閉じる前に発生したアクションは順次このイベントに通知されます。

payload の内容は widget の種類によって変わります。

- button click ... void
- checkbox / toggle ... bool ( 変更後の値 )
- input_box ... string ( 編集後のテキスト )
- slider 等 ... 各 widget が渡す値

---

### onDrag

イベント

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `payload` | `&nbsp;` | ドラッグ状態を表す Dictionary ( 上記参照 )。 |

**解説**

ドラッグ通知

画面 JSON で `"drag_events": true` を指定した widget の 押下 → 移動 →
離す が届くイベントです。TJS 側で override してください。

payload は Dictionary で、`id` ( 発生元 widget の id )、`phase`
( `"begin"` / `"move"` / `"end"` )、`x` / `y` ( 現在位置 )、`dx` / `dy`
( 前回からの差分 )、`startX` / `startY` ( 押下位置 )、`modifiers`
( シフト状態 ) を持ちます。座標は画面 JSON に書いた座標系です。

溜まった `"move"` は最新の 1 件へ畳まれます ( `"begin"` / `"end"` は
畳まれません )。

**絵をドラッグに追従させるだけならこのイベントは不要です**。widget に
`"drag_at_var"` を書いてドラッグ位置を変数へ出し、canvas 子の `"at_var"`
へ同じ変数を挿すとエンジン内で完結します ( `"drag_bounds"` で可動域も
制限できます )。このイベントは「どこで離したか」のような判断を TJS 側で
行う用途に使います。

---

### onVar

イベント

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `name` | `&nbsp;` | 変化した変数名。 |
| `value` | `&nbsp;` | 変化後の値 ( 文字列 )。 |

**解説**

変数変化通知

表示中ダイアログの変数 store の値が変わったときに届くイベントです。
TJS 側で override してください。[setVar](#setvar) による自分の書き込み
だけでなく、画面側が書いた値 ( `"vars_on_hover"` / `"vars_on_focus"` /
slider の `"value_var"` / `"drag_at_var"` / 一覧の `"index_offset_var"`
等 ) でも発火します。

「絵はホスト側のレイヤ、当たり判定だけダイアログ」という構成で、hover や
選択の変化をホスト処理へ繋ぐのに使います ( 大きすぎて atlas に積めない
一枚絵を並べる一覧など )。

通知は 1 フレーム遅延し、同じ変数の連続変化 ( hover 移動やドラッグ中の
座標書き込み ) は最新の 1 件へ畳まれます。「いまの値」が必要なときは
通知を待たず [getVar](#getvar) で読んでください。

**このイベントを実装したダイアログだけが観測対象になります**。
実装していないダイアログには一切コストがかかりません。受け取る変数を
絞りたい場合は [watchVars](#watchvars) を使います。

---

### onClose

イベント

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `action` | `&nbsp;` | 閉じる契機となった button の id ( `close_on_click` / Esc で閉じた場合。<br>[close](#close) 等で明示的に閉じた場合は空文字列 )。 |

**解説**

ダイアログ teardown 完了通知

このインスタンスのダイアログが閉じ切った ( teardown 完了 ) タイミングで発火する
非ブロッキング経路のイベントです。TJS 側で override してください。

---

### onKeyCapture

イベント

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `key` | `&nbsp;` | VK コード。左以外のマウスボタンは `VK_RBUTTON` / `VK_MBUTTON` /<br>`VK_XBUTTON1` / `VK_XBUTTON2`、ゲームパッドのボタンは `VK_PAD*`。 |
| `shift` | `&nbsp;` | `ss*` の組み合わせ。オートリピートは `ssRepeat` 付き。 |

**解説**

捕捉したキー

[beginKeyCapture](#beginkeycapture) で捕捉中に押されたキーを受け取るイベントです。
TJS 側で override してください。既定は何もしません。

**関連:** [ElementsDialog.beginKeyCapture](ElementsDialog.md#beginkeycapture)

---

### onA11yActiveChanged

イベント

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `active` | `&nbsp;` | 接続中なら真。 |

**解説**

スクリーンリーダーの接続状態が変わった

[a11yActive](#a11yactive) が変わったときに呼ばれます。`ElementsDialog` クラスへ
関数を代入して受けます ( 描画の外で呼ばれ、WINVER の静止画面でも即時 )。

```tjs
global.ElementsDialog.onA11yActiveChanged = function(active) {
Debug.message("スクリーンリーダー: " + (active ? "接続" : "切断"));
};
```

---

### onGameA11yAction

イベント

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `id` | `&nbsp;` | 操作されたノードの `id`。 |
| `action` | `&nbsp;` | `"click"` / `"focus"` / `"increment"` / `"decrement"` / `"set_value"`。 |
| `arg` | `&nbsp;` | `"set_value"` のときの値 ( 文字列 )。 |

**解説**

ゲーム本体のノードへの操作

スクリーンリーダーが [setGameA11y](#setgamea11y) のノードを操作したときに
呼ばれます。`ElementsDialog` クラスへ関数を代入して受けます。どのスレッドから
来た操作でも、描画の外のメインスレッドで呼ばれます。

action はノードのロールから決まります。押せるもの ( button / check_box /
list_item など ) は `"click"`、slider / spin_button は `"increment"` /
`"decrement"` / `"set_value"`、text_input は `"set_value"` です。どのロールも
`"focus"` を受け、`disabled` のノードは `"focus"` だけを受けます。

```tjs
global.ElementsDialog.onGameA11yAction = function(id, action, arg) {
if (action == "focus") { selectChoice(id); updateA11y(); }
else if (action == "click") { decideChoice(id); }
};
```

---
