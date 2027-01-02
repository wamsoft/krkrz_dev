# ダイアログ

## ダイアログについて

吉里吉里Z は、JSON / Dictionary で記述したレイアウトからボタン・チェックボックス・テキスト入力などを含むダイアログを表示する機構を内蔵しています。TJS からは [ElementsDialog](../reference/ElementsDialog.md) クラスで利用します ( 旧名 `Dialog`。ゲーム側スクリプトのクラス名と衝突しやすい汎用名だったため改名されました )。

このダイアログは、[Elements](https://github.com/wamsoft/elements) ( C++ GUI ライブラリ ) を組み込んで実現されています。プラットフォーム依存のネイティブダイアログ ( Win32 の WIN32Dialog など ) とは異なり、SDL3 ビルドと Windows ネイティブ ( D3D11 ) ビルドの両方で同じ JSON 定義から同じ見た目のダイアログを表示できるのが特徴です。JSON / JSONC ( コメント付き JSON ) で記述したレイアウトを渡すだけで、レイアウト計算・描画・入力処理はエンジン側が行います。

Windows 標準の GUI に依存しないクロスプラットフォーム UI を目的とした機構のため、SDL3 ビルドでの利用を主眼に設計されていますが、WINVER ( Windows ネイティブ ) ビルドでも同じように動作します。

## 表示モード

ダイアログには、1 画面だけを表示する「単発ダイアログ」と、複数画面の遷移を含む「フロー」があります。それぞれにモーダル ( 閉じるまで TJS の処理をブロックする ) と非モーダル ( ゲーム画面に重ねて表示しメインループを止めない ) の別があります。

### 単発ダイアログ

| 表示モード | TJS API | 挙動 |
|---|---|---|
| 非モーダル ( オーバーレイ ) | [ElementsDialog.showJson](../reference/ElementsDialog.md#showjson) / [showFile](../reference/ElementsDialog.md#showfile) | 既存ゲーム画面の上にダイアログを描き、メインループを止めません。値の変化・ボタンのクリックは [onAction](../reference/ElementsDialog.md#onaction) で逐次通知されます。[close](../reference/ElementsDialog.md#close) で終了します。 |
| ブロッキングモーダル ( 独立ウィンドウ ) | [ElementsDialog.showModalJson](../reference/ElementsDialog.md#showmodaljson) / [showModalFile](../reference/ElementsDialog.md#showmodalfile) ( title / w / h を渡す ) | 新しいネイティブウィンドウを開き、閉じるまでブロッキングします。閉じると `%[ action, values ]` 形式の Dictionary を返します。 |
| ブロッキングモーダル ( オーバーレイ ) | [ElementsDialog.showModalJson](../reference/ElementsDialog.md#showmodaljson) / [showModalFile](../reference/ElementsDialog.md#showmodalfile) ( JSON 1 引数のみ ) | 独立ウィンドウを作らずに既存ゲーム画面に重ねて表示し、閉じるまでブロッキングします。戻り値は独立ウィンドウ版と同じです。 |
| ホストレイヤ描画 ( パネル ) | [ElementsPanel](../reference/ElementsPanel.md) ( `new ElementsPanel(layer)` + [showFile](../reference/ElementsPanel.md#showfile) 等 ) | オーバーレイではなく**指定した Layer のビットマップへ描画**します。z 順・トランジション・スクリーンショットへの写り込み・入力の帰属がレイヤの仕組みに従うので、HUD やゲーム画面の一部としての UI に使います。イベント / 変数 API は ElementsDialog と同形です。 |

`showModalJson` / `showModalFile` の戻り値は次の形式です。

```tjs
%[
    action: <閉じた button の id (Esc / × は "")>,
    values: %[ <id>: <値>, ... ]   // state widget の最終値マップ
]
```

モーダル中も [onAction](../reference/ElementsDialog.md#onaction) は発火しますが、ダイアログを閉じるのは JSON 側で `"close_on_click": true` を指定したボタン ( および Esc / × による中断 ) だけです。

### 複数画面フロー

複数の画面を順に切り替えていく「フロー」も定義できます。マニフェスト ( または Dictionary ) で複数画面と画面間の遷移を宣言します。

| 表示モード | TJS API | 挙動 |
|---|---|---|
| ブロッキング ( オーバーレイ ) | [ElementsDialog.showFlow](../reference/ElementsDialog.md#showflow) / [showFlowScreens](../reference/ElementsDialog.md#showflowscreens) | 複数画面の遷移をオーバーレイで実行します。フロー終了まで TJS をブロックし、最後に閉じた画面の `%[ action, values ]` を返します。 |
| 非モーダル ( 常駐 ) | [ElementsDialog.startFlow](../reference/ElementsDialog.md#startflow) / [startFlowScreens](../reference/ElementsDialog.md#startflowscreens) | 同じフロー定義を非ブロッキングで開始します ( ゲーム画面に常駐 )。`close` で閉じ、teardown ( 後始末 ) の完了は [active](../reference/ElementsDialog.md#active) で判別します。 |

画面が切り替わるタイミングで [onScreen](../reference/ElementsDialog.md#onscreen) / [onScreenLeave](../reference/ElementsDialog.md#onscreenleave)、widget の操作で [onAction](../reference/ElementsDialog.md#onaction) が発火します。

#### 画面切替エフェクト ( fade / universal )

画面 JSON の `transitions` エントリを object 形式にすると、画面切替時の遷移エフェクトを宣言できます。CPU 合成のため、SDL / WINVER / GL のすべての DrawDevice で同一に動作します。

```jsonc
"transitions": {
    "next": { "target": "s2", "effect": "fade", "duration": 300 },
    "back": { "target": "<back>", "effect": "universal",
              "rule": "rule.png", "vague": 64, "duration": 500 }
}
```

| キー | 意味 |
|---|---|
| `effect` | `"fade"` = クロスフェード / `"universal"` = rule 画像によるユニバーサルトランジション。未対応名は警告ログ + 即切替 |
| `duration` | 所要時間 ms。省略 / 0 で 200ms |
| `rule` | universal の rule 画像 ( グレースケール。値が小さい画素ほど早く次画面へ切り替わる )。解決順 = 遷移を宣言した画面からの相対 → Storages パス → autopath 検索 |
| `vague` | 境界ぼかし幅 ( rule 値スケール 0〜255、既定 64 ) |

#### 退場 ( exit ) 演出との協調

要素の `"animate"` に `"on": "exit"` を付けると、画面が閉じる / 遷移するときに退場演出を再生してから遷移します。close_on_click / Esc などの画面内トリガに加えて、TJS からの [close](../reference/ElementsDialog.md#close) でも発火します ( 演出完了後に閉じ、フロー実行中は transitions を解決せずフローごと終了します )。

`"actions"` ( 文字列か配列 ) を書き足すと、その action で閉じたときだけ再生します ( Esc や `close()` は空文字 )。メニューを切り替えるボタンでだけボタン群を流して消し、ゲーム開始ではすぐ閉じる、といった出し分けに使います。

```
"animate": [ { "on": "exit", "actions": ["go_config", "go_extra"], ... } ]
```

#### 行き先を変数で変える ( target_var )

`transitions` の object 形式に `"target_var"` を書くと、遷移のたびにその変数の値を行き先に使います。値の書き方は `target` と同じで、空か未設定なら `target` に従います。

```
"go_title": { "target": "title", "target_var": "title_target" }
```

GPU ( OpenGL 描画 ) 側で同等のトランジションを行いたい場合は、[3D グラフィックシステム](Graphic3DSystem.md) の Canvas トランジション描画を参照してください。

## レイアウト密度の指定 ( gap / style )

既定は fit-to-content ( 内容に合わせたサイズ ) + 密着積みのため、明示指定を省略すると詰まった見た目になります。spacer を並べる代わりに、以下で密度をまとめて指定できます。

```jsonc
{
    "style": { "font_scale": 1.25, "row_height": 44, "tile_gap": 8, "padding": 24 },
    "content": { "type": "vtile", "gap": 12, "children": [ ... ] }
}
```

- `vtile` / `htile` の `"gap"` — 子要素間の隙間 px ( spacer 自動挿入と等価 )
- top-level `"style"` — `font_scale` ( 既定フォント倍率 ) / `tile_gap` ( gap 未指定タイルの既定 ) / `row_height` ( button 系 / input_box の既定最小高 ) / `padding` ( content 全体の外側余白 ) を、未指定値の既定として適用します

いずれも省略すれば従来と完全に一致します。

## 矩形テキスト ( text_area )

字幕やセリフ窓のように「決まった矩形に本文を流し込み、文字送りする」用途には `text_area` を使います。

```jsonc
{ "type": "text_area",
  "text": "…本文…",
  "size": 36,                    // px
  "font": "Noto Sans JP",        // 省略時はテーマ既定
  "align": "left",               // left / center / right
  "line_spacing": 12,            // 行間追加 px
  "count_var": "sub_count" }     // 文字送り ( -1 = 全部 )
```

- 折り返し・行頭行末禁則・文字送りの単位が [Layer.drawShapedTextArea](../reference/Layer.md#drawshapedtextarea) と**同じロジック**です。同じ本文・同じ幅・同じフォント / サイズなら**改行位置が一致**します ( レイヤ描画と Elements で字幕を出し分けても行組みがずれません )。
- `"count_var"` に変数名を与えると、ホストが [setVar](../reference/ElementsDialog.md#setvar) で数値を書くだけで文字送りが進みます。**折り返しは全文で確定してから count を適用する**ので、送っている途中でリフローしません。数える単位は [Layer.shapedTextCount](../reference/Layer.md#shapedtextcount) と同じクラスタ ( 合字・結合文字・絵文字 ZWJ シーケンスで 1 ) です。
- 本文の差し替えは `"text_var"` / `"text_id"`、リストからの指定番号表示は `"text_list_id"` + `"index_var"` で、いずれも `label` と同じ規約です。
- 行ごとに固定の `"index"` と、行で共有する `"index_offset_var"` ( 先頭位置 ) を組み合わせると「N 行の窓」になります。ホストは [setVar](../reference/ElementsDialog.md#setvar) で**先頭位置の変数 1 個を動かすだけで一覧が送れる**ので、行ごとに変数を用意する必要がありません ( 一覧データ自体の差し替えは `"text_list_var"` )。
- 従来からある `text_box` は互換のためそのまま残っています ( 素朴なワード折り返し・禁則なし )。既存画面の改行位置は変わりません。

⚠ 絶対座標で置く ( `floating` の `"at"` を使う ) 場合は、top-level に `"size": [w, h]` を明示してください。省略するとダイアログが内容の最小サイズまで縮み、絶対座標がその外に出て何も表示されません。

## 縁取り・影などの付いた文字 ( text_style )

`text_anchor` を付けた `label` とボタンの文字には、`text_style` で縁取り・影・長体などを付けられます。描くにはプラグイン **krkr_jtypeset** が要ります。

```tjs
Plugins.link("krkr_jtypeset.dll");
```

```json
{ "type": "label", "at": [20, 80, 360, 60], "text": "ゲームを始める",
  "size": 40, "color": [255, 255, 255, 255], "text_anchor": [0, 40],
  "text_style": { "paints": [
    { "type": "fill",   "offset": [4, 4], "color": [0, 0, 0, 140] },
    { "type": "stroke", "width": 6, "color": [20, 40, 120, 255] },
    { "type": "fill" }
  ] } }
```

- `paints` は奥から順に重ねます。`color` を省くと文字自身の色です。`width` は線の太さの全体なので、外側に見えるのは半分です。
- `"width": 80` で長体、`"bold"` / `"italic"` / `"underline"` で字の形、`"auto_space": 0.25` で和文と欧文の間の空きを指定します。
- `"wrap": true` の文字に `"phrase_break": "on"` を付けると、文節の切れ目で折り返します。
- プラグインが無いときは、縁取りなどの無い塗りだけの文字になります。読み込むのは画面を出した後でも構いません。
- 一度描くと、krkrelements を外すか終了するまで krkr_jtypeset は外せません ( [Plugins.unlink](../reference/Plugins.md#unlink) が偽を返します )。

## 文字を枠に収める ( fit )

訳文などで文字が長くなっても枠からはみ出さないように、大きさを自動で縮められます。

```json
{ "type": "label", "at": [20, 80, 360, 60], "text_id": "title",
  "size": 40, "text_anchor": [0, 40], "fit": true, "fit_min_scale": 0.6 }
```

- `"fit": true` は、枠の幅を超えるときだけ、収まる大きさまで縮めます。`"fit_min_scale"` は縮める下限の倍率で、既定は 0.5 です。下限でも入らないときは、下限の大きさで描いてはみ出します。
- `text_anchor` を付けた `label` では `"wrap": true` と併用できます。折り返した行が枠の**高さ**に収まるまで縮めます。行頭・行末禁則を守り、英単語の途中ではできるだけ折りません。
- ボタンの文字には `"text_fit": true` と `"text_fit_min_scale"` を指定します。
- 言語の切り替えや [setVar](../reference/ElementsDialog.md#setvar) で文字が変わっても、そのつど測り直します。

## ドラッグ操作 ( drag_at_var / onDrag )

widget に `"drag_at_var"` を書くと、ドラッグ中の位置が `"x,y"` 形式でその変数へ書き込まれます。canvas の子の `"at_var"` に同じ変数を挿せば、TJS を介さずに**絵がドラッグへ追従**します ( エンジン内で完結するのでイベント配送の遅延を受けません )。可動域は `"drag_bounds": [x, y, w, h]` で制限できます。

「どこで離したか」のような判断を TJS 側で行いたい場合は、その widget に `"drag_events": true` を指定して [onDrag](../reference/ElementsDialog.md#ondrag) を実装します。

```tjs
class DragDialog extends ElementsDialog {
    // 明示コンストラクタで super を呼ぶこと ( 省略するとイベントが届かない )
    function DragDialog() { super.ElementsDialog(); }
    function onDrag(e) {
        // e.id / e.phase ( "begin" | "move" | "end" ) / e.x / e.y
        // e.dx / e.dy ( 前回からの差分 ) / e.startX / e.startY / e.modifiers
        if (e.phase == "end") {
            // 離した位置で当たり判定を取る、といった判断はここで
        }
    }
}
```

座標は画面 JSON に書いた座標系です。溜まった `"move"` は最新の 1 件へ畳まれます ( `"begin"` / `"end"` は畳まれません )。**見た目を追従させるだけなら onDrag は不要**で、`drag_at_var` + `at_var` の組み合わせで済みます。

## 一覧とスクロールバー ( list / atlas_scrollbar )

行が並ぶ画面は `"type": "list"` で組みます。**1 行分のテンプレートを行数ぶん複製**する仕組みで、行の位置・当たり判定・hover・選択・「データが足りない行の後始末」までウィジェット側が持ちます。TJS 側はデータを流し込むだけです。

```tjs
var layout = %[
  "content" => %[
    "type" => "list", "id" => "files",
    "rows" => 6, "row_size" => [676, 36], "pitch" => [0, 40],
    "index_offset_var" => "top", "count_var" => "n",
    "select_var" => "sel", "row_hover_var" => "rhov#index",
    "row" => %[ "type" => "label", "id" => "row#index",
                "text_list_var" => "items" ]
  ]
];
dlg.showDict(layout);
dlg.setVar("items", "file 0\nfile 1\nfile 2");   // 一覧データ
dlg.setVar("n", "3");                             // 総件数
```

- 文字列の中の `#index` が行番号へ置換されます ( `"id": "row#index"` → `row0` / `row1` … )。`text_list_var` を持つ要素には行番号と先頭位置が自動で挿さるので、テンプレートに 1 行書くだけで一覧になります
- 行をクリックすると [onAction](../reference/ElementsDialog.md#onaction) が **`payload` = データ index** で発火します ( 行の中にボタンがあればそちらが優先 )
- `count_var` を渡すと、データが無い行は描画も当たり判定も消えます
- hover / 選択の色は、行ごとのフラグ変数 ( `row_hover_var` / `row_select_var` を `"visible_var"` で受ける ) か、[onVar](../reference/ElementsDialog.md#onvar) で `hover_var` / `select_var` を拾ってホスト側のレイヤを差し替える形のどちらでも組めます

スクロールバーは `"type": "atlas_scrollbar"` に**同じ `index_offset_var`** を挿すだけです。つまみの長さは「見えている行数 ÷ 総件数」に比例し、つまみのドラッグ・溝クリックでのページ送り・ホイールまで内蔵しています ( 本文が `scroller` に載っている画面なら `scroller` の `pos_var` で足ります )。

## スムーズスクロール一覧 ( virtual_scroller )

`list` や «窓» は 1 行単位で送ります。スマートフォンの一覧のように **1px 単位で滑らかに送りたい**場合は `"type": "virtual_scroller"` を使います。ホイールやキーの送りはアニメーションし、`"drag_scroll": true` にすると中身のドラッグに指が付いてきて、離した速度で慣性移動します。

窓に収まる行数 + 1 行ぶんのセルだけを子 `canvas` に並べておくと、位置に合わせてセル全体をずらし、行の境目をまたいだところで **先頭行** を知らせてきます。件数が何千行あってもセルの数は変わりません。

```tjs
var cells = [];
for (var i = 0; i < 5; i++)   // 表示 4 行 + 予備 1 行
    cells.add(%[ "type" => "label", "at" => [0, i * 100, 676, 96],
                 "index" => i, "index_offset_var" => "top", "text_list_var" => "items" ]);
var layout = %[
  "content" => %[ "type" => "canvas", "children" => [
    %[ "type" => "virtual_scroller", "id" => "list", "at" => [148, 192, 676, 400],
       "row_height" => 100, "rows_visible" => 4,
       "row_count_var" => "rows", "top_row_var" => "top", "pos_var" => "pos",
       "child" => %[ "type" => "canvas", "children" => cells ] ]
  ] ]
];
dlg.showDict(layout);
dlg.setVar("items", itemsText);   // 一覧データ ( 改行区切り )
dlg.setVar("rows", "%d".sprintf(itemCount));
```

- セルが «窓» ( `index` + `index_offset_var` ) で一覧を引いていれば、`top_row_var` と同じ変数を挿すだけで中身が先頭行に付いてきます。TJS 側はデータと行数を渡すだけです
- 絵やサムネイルなどをホスト側で差し替える場合は、先頭行の変化が [onAction](../reference/ElementsDialog.md#onaction) に **`payload` = 先頭行** で届きます。差し替えたあとで `"row_ready_var"` に指定した変数へ同じ行番号を書くと、差し替えが届くまで一覧が中身と位置をずらさずに待ちます
- スクロールバーは `atlas_scrollbar` を **value モード** ( `"value_var"` に一覧の `pos_var` と同じ変数 ) にし、`"row_steps": true` ( 送りを行単位に ) と `"active_var"` ( 掴んでいる間 `"1"` ) を付け、その変数を一覧の `"bar_active_var"` へ渡します。つまみは一覧に 1px 単位で付いていき、離すと一覧が行へ揃います
- PageUp / PageDown / Home / End と、窓の端の行での ↑ ↓ ( キー / パッド ) にも対応しています。キーはセルの中のボタン等にフォーカスがあるときに届きます

キーの一覧と細かい調整 ( アニメーション時間・慣性の係数・止まったときに行へ揃えるか等 ) は elements_modal の README「スムーズスクロール一覧」を参照してください。

## 変数の読み書きと変化通知 ( setVar / getVar / onVar )

画面 JSON の変数は 1 本の store にぶら下がっていて、[setVar](../reference/ElementsDialog.md#setvar) で書けるだけでなく [getVar](../reference/ElementsDialog.md#getvar) で読み出せます。読めるのは自分が書いた値だけではありません — `"vars_on_hover"` / `"vars_on_focus"`、slider の `"value_var"`、`"drag_at_var"`、一覧の `"index_offset_var"` のように**画面側が書いた値も同じ store**なので、そのまま読めます。

変化した時点で知りたい場合は [onVar](../reference/ElementsDialog.md#onvar) を実装します。

```tjs
class ListDialog extends ElementsDialog {
    // 明示コンストラクタで super を呼ぶこと ( 省略するとイベントが届かない )
    function ListDialog() { super.ElementsDialog(); }
    function onVar(name, value) {
        if (name == "row_hover") {
            // カーソルが乗っている行が変わった → ホスト側のレイヤを差し替える
            highlightRow(+value);
        }
    }
}
```

これで「**絵はホスト側のレイヤ、当たり判定だけダイアログ**」という構成が組めます。1 枚絵が大きすぎて atlas に積めない一覧画面などで、ダイアログには透明なボタンだけを並べて hover を受け取り、表示はゲーム側のレイヤで行う、という分担です。

- 通知は 1 フレーム遅延し、同じ変数の連続変化は最新の 1 件へ畳まれます。「いまの値」が要るときは [getVar](../reference/ElementsDialog.md#getvar) を読みます
- **onVar を実装したダイアログだけが観測対象**になります ( 実装していなければコストはかかりません )。受け取る変数を絞りたいときは [watchVars](../reference/ElementsDialog.md#watchvars) に名前を並べます — hover 連動変数やドラッグ位置は毎フレーム書き換わるためです
- 画面にどんな変数があるかは [listVars](../reference/ElementsDialog.md#listvars) で一覧できます ( 変数名・現在値・参照している widget の id と種類 )。デバッグパネルや画面 JSON の検証に使えます

## 画面をまたいで値を保つ ( shared_vars )

変数 store は**画面ごとに作り直される**ので、設定をタブで渡り歩くと「さっき動かしたスライダー」が既定値へ戻ります。引き継ぎたい値は画面 JSON の top-level に宣言します。

```jsonc
"shared_vars": ["cfg_*", "ui_lang"]
```

一致した変数はセッション共有ストアと**双方向**になり、画面を組むときは共有側の値で初期化され ( 画面の `"vars"` 既定より共有側が優先 )、以後変わるたび共有側へ書き戻されます。パターンは完全一致か末尾 `*` の前方一致です。**どの値を持ち回るかは画面側が決めるので、ホスト側の実装は要りません**。

ゲームのセーブデータへ落とす / ロード後に流し込むのはホストの仕事なので、その口だけ用意してあります。

```tjs
// セーブ
var cfg = ElementsDialog.getSharedVars();   // %[ "cfg_bgm" => "70", ... ]
// ロード ( Scripts.foreach は scriptsEx プラグイン )
ElementsDialog.clearSharedVars();
Scripts.foreach(cfg, function(k, v) { ElementsDialog.setSharedVar(k, v); });
```

値は文字列で出入りします。共有側へ行くのは「変化として書かれた」値だけで、ウィジェットの初期値 ( `"initial"` / `"value"` ) は出ません — 誰も触っていない項目が最初に開いた画面の既定で固定されるのを避けるためです。

## 値と絵を変数で差し替える ( value_var / image_var / 差し替え可能アトラス )

- **2 値トグル** ( `checkbox` / `toggle_button` / `slide_switch` ) は `"value_var"` で変数 store と双方向になります ( `""` / `"0"` / `"false"` = off )。クリックで書き戻り、[setVar](../reference/ElementsDialog.md#setvar) で状態が追従します ( 追従では `onAction` は発火しません )。設定画面の ON/OFF をホストのコールバック無しで扱えます。
- **スライダー** ( `slider` / `slider_with_range` / `atlas_slider` ) は `"snap": true` で値を **1 目盛単位**に制約できます。つまみはドラッグ中も目盛から目盛へ飛び、キー・ホイール・パッド・読み上げの増減も 1 目盛ずつになります。1 目盛は `"step"` ( 0..1 ) か、`"display"` の `step / (max - min)` で決まります ( 例: `"display": { "min": 0, "max": 100, "step": 10 }` なら 10 段階 )。
- **スライダーの値の表示** ( `"display"` ) の前後に付ける文字は `"prefix"` / `"suffix"` です。「4.00秒」の「秒」のように言語で変わるものは、`"prefix_id"` / `"suffix_id"` に画面の `"strings"` の id を書くと、表示中の言語の文字になります。
- **ラベルの縁取り**は `"outline_width"` / `"outline_color"`、atlas 系の部品に重ねる文字は `"text_outline_width"` / `"text_outline_color"` です。
- **`image` ウィジェット**は `"image_var"` で絵そのものを差し替えられます。変数の値がそのまま画像パス ( `"resources/x.png"` / `"mem://thumb_3"` / 空 = 無描画 ) になるので、セーブ一覧のページ送りでサムネイルが変わる、CG ビュワーの絵を送る、といった画面が**再構築なしで**書けます。
- **アトラスごと**入れ替えたい場合は、画面 JSON で `"atlases": { "cg": { "path": ..., "swappable": true } }` と宣言し、[setAtlasImage](../reference/ElementsDialog.md#setatlasimage) で差し替えます。ウィジェットは作り直さないのでレイアウトもフォーカスも保たれます。**差し替え先は同じ矩形割りであること** ( frames / rect は変わらないので、絵の位置がずれると別の絵が出ます )。差し替えられるアトラス名は [swappableAtlases](../reference/ElementsDialog.md#swappableatlases) で確認できます。
- **アトラスは画面を閉じても解放されません。** デコード済みの絵は「パス + 倍率」をキーにキャッシュされ、画面を切り替えても抱えたままになります ( 長時間プレイでヒープが断片化したあと大きな連続領域が取れずデコードに失敗し、絵の無い画面が組まれるのを避けるため )。抱え込み量は [atlasCacheStats](../reference/ElementsDialog.md#atlascachestats) で読め、場面の切れ目 ( タイトル → 本編など ) で [trimAtlasCache](../reference/ElementsDialog.md#trimatlascache) を呼べば落とせます。⚠ **表示中の画面が使っているアトラスは参照が残るので落ちません** — 画面を閉じた後に呼んでください。予算そのものを変えるなら [atlasCacheBudget](../reference/ElementsDialog.md#atlascachebudget) です。

## 非モーダルの複数同時表示とフォーカス

非モーダル ( オーバーレイ ) パネルの配置は画面 JSON の top-level `"align"` / `"margin"` で指定し、配置と拡縮の基準領域は top-level `"base"` で選べます — `"window"` ( 既定、ウィンドウ全面基準 ) / `"content"` ( ゲーム画像の表示領域基準。字幕窓のようにゲーム画像へ追従させたい場合 )。`"window"` のパネルが端末の切り欠き等で隠れる端に掛かるときは、大きさを変えずに位置だけ内側へ寄せます。拡縮はゲームの基準面に対するウィンドウ ( または表示領域 ) の比率に追従するため、フルスクリーン等ではゲームと同率で拡大されます。ゲーム画面と別解像度で UI を author しているタイトル ( ゲーム画面 640x400 / UI 1920x1080 等 ) では、[ElementsDialog.baseSize](../reference/ElementsDialog.md#basesize) に author 基準面のサイズを設定すると拡縮の分母がそちらになり、ゲーム側の基準面サイズの変更にも巻き込まれません。

非モーダルダイアログ ( [showJson](../reference/ElementsDialog.md#showjson) / [startFlow](../reference/ElementsDialog.md#startflow) 系 ) は z-order 付きのインスタンスリストとして管理され、複数同時に表示できます。マウスは最前面からヒットテストし、キーボード / ゲームパッドはフォーカスを保持しているインスタンス ( z-order 末尾優先 ) に届きます。モーダルダイアログを重ねた場合、下のインスタンスは描画は維持されたまま入力だけがブロックされます。

非モーダル開始系 ( [startFlow](../reference/ElementsDialog.md#startflow) / [startFlowScreens](../reference/ElementsDialog.md#startflowscreens) ) には `grabFocus` 引数があり、偽を指定すると「フォーカスを取らない常駐 HUD」として動きます。常駐 UI がゲームのホットキーまで食ってしまうのを防ぎたい場合に利用します。

非モーダルでは、Elements 側で実際に処理されたキーだけを消費し、未処理キーはゲームへ通過させる ( handled pass-through ) ため、メニューを開いたままゲーム本体のホットキーで別のダイアログを開く、といった共存も可能です。

### 入力の配送優先順位とホストホットキー

入力は次の優先順位で配送されます。

1. **最上位ホットキー** ( [System.registerHotKey](../reference/System.md#registerhotkey) ) — イベントポンプの入口。**モーダル表示中でも効く**唯一の層です ( WINVER / SDL3 系ビルドの双方で動作します )
2. **モーダルダイアログ** — 全入力を独占 ( 下にもゲームにも通しません )
3. **ホストホットキー** ( [registerHotKey](../reference/ElementsDialog.md#registerhotkey) ) — 登録キーはダイアログへ渡らず [Window.onKeyDown](../reference/Window.md#onkeydown) 等へ直行
4. **フォーカスを持つ非モーダルパネル** — キー / パッドを受け、未処理分のみ素通し
5. **ゲーム / レイヤ** — 未消費の落ち先

単発表示系 ( [showJson](../reference/ElementsDialog.md#showjson) / showFile / showDict ) は第 3 引数 `modal` で「非モーダル + フォーカスあり」( `showJson(json, true, false)` ) を指定できます。slider や picker を含む操作パネルはこの形で出すと、パッドの十字 / A ボタンやキーボードでウィジェットを操作しつつ、パネルが使わないキーはゲームへ流れます。その上で ESC ( シーン復帰 ) や PageUp/Down ( 画面切替 ) のような「必ずホストが受けたいキー」を registerHotKey で確保するのが定石です ( 実例: `data/demolib/demo_common.tjs` の DemoShell )。

パッドの十字でフォーカスを動かすには、画面 JSON に `"input": { "arrow_focus_nav": true }` が必要です ( 方向キー / 十字でのフォーカス移動は既定で無効です )。十字は「フォーカスを動かせる」か「フォーカス中の要素に届く」ときだけパネルが使い、それ以外はゲームへ流れます。パネルを出したまま十字をゲームで使う画面では、そのパネルの `arrow_focus_nav` を外します。物理キーボードの無い機種では、十字で入力欄を通過しても画面のキーボードは開かず、決定 ( A / Enter ) で開きます ( マウス / タッチで押したときはすぐ開きます )。

- ホットキーはテキスト入力ウィジェットにキャレットがある間は既定で抑止されます ( `duringTextInput = true` で入力中も有効化 )
- モーダル表示中はホットキーも無効です ( 確認ダイアログの ESC = cancel を奪いません )
- マウスボタン ( VK_RBUTTON 等 ) も登録でき、全画面透過 HUD が右クリックを拾って閉じてしまう問題の回避にも使えます
- 最上位ホットキー側のコールバックで「モーダルが出ている間は何もしない」と分岐したい場合は [ElementsDialog.modalActive](../reference/ElementsDialog.md#modalactive) を見ます ( モーダルインスタンスの有無。フォーカスを取らない常駐オーバレイは含みません )

### 入力バインドと named action

`"input"` ブロックの `"bindings"` で、キー / パッド / マウス / ホイールに**名前付きアクション** ( named action ) を割り当てられます。`"accept"` / `"cancel"` / `"nav_up"` … のような**組込名はダイアログ内で処理される**ため TJS へは届きません。組込以外の任意の名前を書いた場合だけ、その入力がホストへ通知されます。

```jsonc
"input": { "bindings": [
    { "wheel": "up",   "action": "prev_page" },   // 任意名 = ホストへ通知
    { "key": "escape", "action": "cancel" } ] }   // 組込名 = ダイアログ内で処理
```

`"key"` にはファンクションキー `"f1"`〜`"f12"` も書けます。

通知は [onAction](../reference/ElementsDialog.md#onaction) で受けますが、**`id` は `"<action>"` 固定で、付けた名前は `payload` に入ります**。

```tjs
function onAction(id, payload) {
    if (id == "<action>") {
        switch (payload) {
        case "prev_page": /* ホイール上で前ページ */ break;
        }
    }
}
```

`id` に自分で付けた名前が来るものと思って書くと、**その入力だけが黙って無反応**になり原因に気づきにくいので注意してください。

## ミニマルな利用例

[ElementsDialog](../reference/ElementsDialog.md) を継承したクラスで [onAction](../reference/ElementsDialog.md#onaction) を実装し、JSON レイアウトを渡して表示します。

```tjs
class TestDialog extends ElementsDialog {
    // 明示コンストラクタで super を呼ぶこと ( 省略するとイベントが届かない )
    function TestDialog() { super.ElementsDialog(); }
    function onAction(id, payload) {
        switch (id) {
        case "ok":     System.inform("OK!");  close(); break;
        case "cancel": close(); break;
        }
    }
}

var json = @"
{
    // hspacer で 560 幅を確保 (JSONC コメント可)
    'size': [ 560, 200 ],
    'content': {
        'type': 'vtile',
        'children': [
            { 'type': 'hspacer', 'size': 560 },
            { 'type': 'label', 'text': 'Hello, Elements!' },
            { 'type': 'htile', 'children': [
                { 'type': 'button', 'id': 'ok',     'text': 'OK',     'close_on_click': true },
                { 'type': 'button', 'id': 'cancel', 'text': 'Cancel', 'close_on_click': true }
            ]}
        ]
    }
}";

var dlg = new TestDialog();
dlg.showJson(json);             // 非モーダル
// var r = dlg.showModalJson(json, "Title", 560, 200);   // 独立ウィンドウ
// var r = dlg.showModalJson(json);                       // ゲーム画面オーバーレイ
```

ボタン・入力欄などの widget を JSON でどう記述するかの一覧は、[ElementsDialog](../reference/ElementsDialog.md) クラスリファレンスを参照してください。

## フォントの登録

ダイアログ描画に使うフォントは krkrz の Storages ( XP3 含む ) を経由して読み込まれます。スクリプトから明示的に登録するには [ElementsDialog.registerFont](../reference/ElementsDialog.md#registerfont) / [ElementsDialog.registerFontDir](../reference/ElementsDialog.md#registerfontdir) を、既定フォントファミリの確認・上書きには [ElementsDialog.defaultFontFamily](../reference/ElementsDialog.md#defaultfontfamily) プロパティを使います。

エンジン側でも、起動時にリソースパス下の `.ttf` / `.otf` を自動スキャンして登録しています ( ファイル名から family / weight / slant / stretch を推定 )。

チェックボックスの ✓ や selection_menu の ▼ などのアイコングリフは、本文フォントではなくアイコンフォント `elements_basic.ttf` ( `resource/` に同梱 ) で描画されます。エンジンが自動登録するため通常は意識不要ですが、リソースを差し替える構成でこのフォントを外すと「枠は出るが ✓ が出ない」状態になります。

### 可変フォント ( ウェイト指定つき登録 )

`registerFont` のパスに `"#tag=val"` サフィックスを付けると、可変フォントの軸インスタンスを別名として登録できます。画面 JSON 側は `"font": "MyFont-Medium"` のような名前だけで、実体は 1 つの可変フォントに集約できます。widget の `"font"` に直接 `"MyFont#wght=700"` と書く指定も同じ表記です。

```tjs
ElementsDialog.registerFont("MyFont", "fonts/MyFont-VF.ttf");                   // 素の VF ( 無指定 = wght=400 )
ElementsDialog.registerFont("MyFont-Medium", "fonts/MyFont-VF.ttf#wght=500");   // 別名 = 軸インスタンス
```

### 言語連動フォント置換 ( 多言語 UI )

日本語 / 繁体字 / 簡体字のように文字体系ごとの別フォントを持つ UI では、[ElementsDialog.fontLanguages](../reference/ElementsDialog.md#fontlanguages) に言語→ファミリの置換表を設定しておくと、[ElementsDialog.language](../reference/ElementsDialog.md#language) の切替に連動してフォント解決時にファミリが差し替わります ( 共有コードポイントの漢字を表示言語に合った地域字形で描画できます )。表は画面 JSON の top-level `"font_languages"` でも宣言でき、特定 widget だけ言語を固定したい場合は widget の `"locale"` を指定します。

## 読み上げ ( スクリーンリーダー )

表示中の画面は、OS のスクリーンリーダーからそのまま読めます。名前が自動で決まらない部品 ( 絵だけのボタンなど ) は、画面 JSON の `"a11y"` キーで補います。詳しくは [読み上げ ( スクリーンリーダー )](Accessibility.md) を参照してください。

## ビルド構成

吉里吉里Z の標準の入力画面は [PocketDialog](PocketDialog.md) です。ゲームの見た目に合わせて画面を作り込みたいときに、Elements を足して使います。

デスクトップ ( Windows / Linux / macOS ) の本体には Elements は組み込まれていませんが、プラグイン `krkrelements.dll` ( Linux は `libkrkrelements.so`、macOS は `libkrkrelements.dylib` ) を同梱して読み込めば、[ElementsDialog](../reference/ElementsDialog.md) / [ElementsPanel](../reference/ElementsPanel.md) クラスが使えるようになります。SDL3 ビルドと WINVER ( Windows ネイティブ / D3D11 ) ビルドの両方に対応します。

置くだけでは読み込まれません。起動スクリプトの始めのほうでリンクします。スクリプトに書く名前はどの OS でも同じです。

```tjs
Plugins.link("krkrelements.dll");
```

読み込んだあとの使い方と見た目は、組み込んだ場合と同じです。DLL は同じビルドの本体専用なので、本体を更新するときは DLL も一緒に差し替えてください。組み合わせが違うと読み込みに失敗します。

## 全体像と設計方針

層構造 ( elements / elements_modal / krkrz 本体 / ゲーム側 ) と、
「**UI の処理は画面データ側で完結させ、ホストは繋ぐだけ**」という方針の
説明は [Elements UI 機構の全体像](../topics/core/elements.md) にあります。
どの層を直せばよいか迷ったときはそちらを先に読んでください。

## 関連 API

- [PocketDialog の画面定義](PocketDialog.md) — Elements を使わない、モーダルの入力画面
- [ElementsDialog](../reference/ElementsDialog.md) — TJS バインディングクラス
- [ElementsPanel](../reference/ElementsPanel.md) — ホストのレイヤへ描くパネル ( イベント / 変数 API は同形 )
- [ElementsDialog.showJson](../reference/ElementsDialog.md#showjson) / [showFile](../reference/ElementsDialog.md#showfile) — 非モーダル
- [ElementsDialog.showModalJson](../reference/ElementsDialog.md#showmodaljson) / [showModalFile](../reference/ElementsDialog.md#showmodalfile) — モーダル
- [ElementsDialog.showFlow](../reference/ElementsDialog.md#showflow) / [showFlowScreens](../reference/ElementsDialog.md#showflowscreens) — ブロッキングフロー
- [ElementsDialog.startFlow](../reference/ElementsDialog.md#startflow) / [startFlowScreens](../reference/ElementsDialog.md#startflowscreens) — 非モーダル ( 常駐 ) フロー
- [ElementsDialog.onAction](../reference/ElementsDialog.md#onaction) / [onScreen](../reference/ElementsDialog.md#onscreen) / [onScreenLeave](../reference/ElementsDialog.md#onscreenleave) / [onDrag](../reference/ElementsDialog.md#ondrag) — イベント
- [ElementsDialog.active](../reference/ElementsDialog.md#active) — 非モーダルの teardown 完了判定 / [modalActive](../reference/ElementsDialog.md#modalactive) — モーダル表示中かどうか
- [ElementsDialog.registerHotKey](../reference/ElementsDialog.md#registerhotkey) — ホストホットキー ( ダイアログをバイパス ) / [System.registerHotKey](../reference/System.md#registerhotkey) — 最上位ホットキー ( モーダル中でも効く )
- [ElementsDialog.baseSize](../reference/ElementsDialog.md#basesize) — UI の author 基準面サイズ / [renderScale](../reference/ElementsDialog.md#renderscale) — 描画密度
- [ElementsDialog.registerFont](../reference/ElementsDialog.md#registerfont) / [registerFontDir](../reference/ElementsDialog.md#registerfontdir) / [defaultFontFamily](../reference/ElementsDialog.md#defaultfontfamily) — フォント登録
- [ElementsDialog.setVar](../reference/ElementsDialog.md#setvar) / [getVar](../reference/ElementsDialog.md#getvar) / [listVars](../reference/ElementsDialog.md#listvars) / [onVar](../reference/ElementsDialog.md#onvar) / [watchVars](../reference/ElementsDialog.md#watchvars) — 画面ごとの変数ストア
- [ElementsDialog.getSharedVars](../reference/ElementsDialog.md#getsharedvars) / [setSharedVar](../reference/ElementsDialog.md#setsharedvar) / [clearSharedVars](../reference/ElementsDialog.md#clearsharedvars) — 画面をまたぐセッション共有変数 ( セーブ / ロード用 )
- [ElementsDialog.registerImage](../reference/ElementsDialog.md#registerimage) / [registerLayerImage](../reference/ElementsDialog.md#registerlayerimage) / [unregisterImage](../reference/ElementsDialog.md#unregisterimage) / [clearImages](../reference/ElementsDialog.md#clearimages) — 実行時画像 ( `mem://`。registerLayerImage は Layer の画素をそのまま登録 )
- [ElementsDialog.setAtlasImage](../reference/ElementsDialog.md#setatlasimage) / [swappableAtlases](../reference/ElementsDialog.md#swappableatlases) — 差し替え可能アトラス
- [ElementsDialog.language](../reference/ElementsDialog.md#language) / [fontLanguages](../reference/ElementsDialog.md#fontlanguages) — i18n ( 表示言語と言語連動フォント置換 )
- 動くサンプル: [elements_gallery](../demos.md#elements_gallery) / [elements_panel](../demos.md#elements_panel) / [elements_flow](../demos.md#elements_flow)
