# PocketDialog の画面定義

## PocketDialog について

[PocketDialog](../reference/PocketDialog.md) は、Dictionary で書いた定義から入力画面を作り、ゲームと同じウィンドウの中に重ねて表示するクラスです。閉じるまで呼び出し元へ戻らないモーダルの画面だけを扱います。

[ElementsDialog](ElementsDialog.md) とは次のように使い分けます。

| | PocketDialog | ElementsDialog |
|---|---|---|
| 向いている用途 | 設定・名前の入力・一覧からの選択など、決まった形の入力画面 | ゲームの見た目に合わせた画面、複数画面のフロー、常駐メニュー |
| 必要なビルド構成 | 標準で使える ( `KRKRZ_USE_POCKETDIALOG` ) | デスクトップはプラグイン `krkrelements.dll` を読み込む。ほかは `KRKRZ_USE_ELEMENTS` を有効にしてビルドする |
| 表示 | モーダルのみ | モーダル / 非モーダル |
| 定義 | Dictionary | JSON / JSONC / Dictionary |
| 見た目 | 固定 ( 明るい / 暗いの 2 種類 ) | 画像やスタイルで変えられる |

文を見せるだけなら [System.inform](../reference/System.md#inform) 、「はい / いいえ」を聞くだけなら [System.confirm](../reference/System.md#confirm) 、ボタンから 1 つ選ばせるなら [System.choice](../reference/System.md#choice) 、1 行の文字を入力させるなら [System.inputString](../reference/System.md#inputstring) で足ります。

`System.inform` ( Windows ネイティブ版を除く ) / `System.confirm` / `System.choice` / `System.inputString` の画面も、この PocketDialog の見た目でゲームの画面に重ねて出ます。Elements を使うゲームで見た目を揃えたいときは、起動時オプション `-stddialog=elements` で Elements の画面に替えられます。

## 基本の形

```tjs
var dlg = new PocketDialog();
dlg.onAction = function(id, value) {
	if(id == "volume") dlg.setVar("vol", "%d".sprintf(value));
};
var r = dlg.showModalDict(%[
	title: "設定",
	size: [480, 0],
	content: %[ type:"vtile", children:[
		%[ type:"htile", children:[
			%[ type:"hsize", width:80, child:%[ type:"label", text:"名前" ] ],
			%[ type:"input_box", id:"name", placeholder:"8 文字まで", max_chars:8, initial_focus:true ]
		] ],
		%[ type:"htile", children:[
			%[ type:"hsize", width:80, child:%[ type:"label", text:"音量" ] ],
			%[ type:"slider", id:"volume", min:0, max:100, step:5, initial:50 ],
			%[ type:"hsize", width:40, child:%[ type:"label", text_var:"vol" ] ]
		] ],
		%[ type:"checkbox", id:"skip", text:"既読の文章だけスキップする", value:true ],
		%[ type:"htile", children:[
			%[ type:"spacer" ],
			%[ type:"button", id:"ok", text:"OK", primary:true, close_on_click:true ],
			%[ type:"button", id:"cancel", text:"キャンセル", close_on_click:true ]
		] ]
	] ]
], %[ vol:"50" ]);

if(r !== void && r.action == "ok") {
	Debug.message(r.values.name);
	Debug.message(r.values.volume);
}
```

- 戻り値は `%[ action, values, indexes ]` です。`action` には閉じたボタンの id が入り、Esc やパッドの取り消しでは空文字列になります。
- 重ねて表示できる画面がまだ無いときは void が返ります。起動スクリプトの最初など、ウィンドウを表示する前には使えません。
- 第 2 引数は変数の初期値です。

## 全体の属性

| 属性 | 内容 |
|---|---|
| `content` | 画面の中身の部品。必須 |
| `title` | 見出し |
| `size` | `[幅, 高さ]` の上限。0 は指定なし |
| `dark` | 真で暗い配色 |
| `background` | `[赤, 緑, 青]` 。明るい配色と暗い配色のどちらにするかの判定だけに使います。`dark` があればそちらが優先です |
| `halign` | 横の位置。`"left"` / `"right"` 。省略すると中央 |
| `valign` | 縦の位置。`"top"` / `"bottom"` 。省略すると中央 |
| `dim` | 偽で、後ろのゲーム画面を暗くしません。画面を見ながら調整させるときに使います |

ウィンドウに入りきらないときは、全体がスクロールします。

## 並べる部品

中身は `children` ( 配列 ) か `child` ( 1 つ ) に書きます。`vtile` / `htile` 以外の入れ物は、中身をちょうど 1 つ取ります。

| 部品 | 内容 |
|---|---|
| `vtile` / `htile` | 縦 / 横に並べる。`gap` で間隔 ( 既定は 8 )。`htile` は `align:"top"` で上端を揃える ( 省略すると中央 ) |
| `margin` | まわりに余白を付ける。`padding` ( 既定は 12 ) |
| `align_center` | 中央に置く |
| `hsize` / `vsize` | 幅 ( `width` ) / 高さ ( `height` ) を決める |
| `group` | 枠で囲む。`title` で題 |
| `scroller` | 高さ ( `height` ) を決めて、入りきらない中身をスクロールさせる |
| `spacer` / `hspacer` / `vspacer` | 空き。大きさは `width` ( `vspacer` は `height` ) 。省略すると、`htile` の中では余った幅を埋める |

## 見せる部品

| 部品 | 属性 |
|---|---|
| `label` | `text` / `text_var` / `size_scale` / `bold` / `color` ( `[赤, 緑, 青]` ) |
| `text_box` | `label` と同じ。長い文を折り返す |
| `progress_bar` | `min` ( 既定は 0 ) / `max` ( 既定は 1 ) / `initial` / `value_var` 。値は `setVar` で変える |
| `image` | `width` / `height` / `layer` 。縦横比を保って枠に収める。[setImage](../reference/PocketDialog.md#setimage) で差し替える |

`size_scale` は自由な倍率ではなく、0.95 未満・1.1 以上・その間の 3 段階で大きさを選びます。

## 操作する部品

| 部品 | 属性 | 値 |
|---|---|---|
| `button` | `text` / `close_on_click` / `primary` | なし |
| `checkbox` | `text` / `value` | 0 / 1 |
| `radio_button` | `text` / `selected` 。同じ入れ物の中で 1 つだけ選べる | 0 / 1 |
| `input_box` | `text` ( 初期値 ) / `placeholder` / `max_chars` / `lines` / `select_all` / `show_end` / `read_only` | 文字列 |
| `slider` | `min` ( 既定は 0 ) / `max` ( 既定は 1 ) / `step` / `initial` | 数 |
| `selection_menu` | `options` / `selected` 。押すと選択肢が開く | 選んだ文字列 |
| `cycle_picker` | `options` / `initial` 。左右で切り替える | 番号 |
| `select_list` | `options` / `selected` / `height` / `row_height` / `double_click` / `multi_select` / `draw_items` | 番号。`multi_select` では番号の配列 |

- 値は [onAction](../reference/PocketDialog.md#onaction) の第 2 引数と、戻り値の `values` に入ります。選択肢を持つ部品の番号は `indexes` にも入ります。
- どの部品にも `id` / `enabled` / `enabled_var` / `initial_focus` / `value_var` ( ボタンを除く ) を付けられます。
- **無効になっている部品は、戻り値の `values` に入りません。**
- `button` の `primary` は、入力欄や一覧で Enter を押したときに押されるボタンです。
- `input_box` の `lines` は表示する行数で、2 以上にすると改行を入力できます。`select_all` は全体を選んだ状態で始めます。`show_end` は、カーソルが無いときに長い文字列の末尾を見せます ( ファイルのパスなど )。
- `check_box` / `slide_switch` は `checkbox` 、`slider_with_range` は `slider` 、`framed_cycle_picker` は `cycle_picker` と同じ部品になります。
- これ以外の部品名を書くと例外が発生します。

### 一覧 ( select_list )

- `double_click:true` にすると、行を続けて 2 回押したときに `primary` のボタンを押したことになります。`double_click:"名前"` では、代わりに `onAction("名前", 番号)` が呼ばれます。
- `multi_select:true` では複数の行を選べます。最初に選んでおく行は `selected:[0, 2]` のように配列で書きます。
    - 矢印は今いる行だけを動かし、Space / Enter / パッドの決定でその行を選ぶか外します。Shift + 矢印で範囲、Ctrl + A ですべてを選びます。
    - マウスでは、押すとその行だけを選びます。Ctrl を押しながらか、行の頭の印を押すと、選ぶか外します。Shift を押しながらでは範囲を選びます。
- `draw_items:true` にすると、行の絵を [onDrawItem](../reference/PocketDialog.md#ondrawitem) で描けます。フォントの見本を並べるときなどに使います。

## 変数で画面を変える

`text_var` ・ `value_var` ・ `enabled_var` に変数名を書いておくと、表示中に [setVar](../reference/PocketDialog.md#setvar) で変えられます。

| 属性 | 働き |
|---|---|
| `text_var` | `label` などの文字。変数に値が無いときは `text` を初期値にする |
| `value_var` | 部品の値。操作したときの値も変数に入る。選択肢を持つ部品では番号 |
| `enabled_var` | `"1"` で有効、`"0"` で無効 |

```tjs
dlg.onAction = function(id, value) {
	// チェックを入れたときだけ、名前の欄を使えるようにする
	if(id == "use_name") dlg.setVar("name_enabled", value);
};
dlg.showModalDict(%[ content:%[ type:"vtile", children:[
	%[ type:"checkbox", id:"use_name", text:"名前を付ける" ],
	%[ type:"input_box", id:"name", enabled:false, enabled_var:"name_enabled" ],
	%[ type:"button", id:"ok", text:"OK", primary:true, close_on_click:true ]
] ] ]);
```

`setVar` / `getVar` / `setOptions` などは**表示中だけ**働きます。表示する前の値は、定義か `showModalDict` の第 2 引数で渡してください。

## 文字の入力

| 環境 | 動き |
|---|---|
| 物理キーボードがある | 入力欄でそのまま打てます。IME も使えます |
| OS の画面キーボードが重なって出る ( Steam Deck・iOS ) | 入力欄でパッドの決定を押すか、触れると出ます |
| それ以外 ( Android・家庭用機など ) | 同じ操作で、本体のキーボードを画面に重ねます |

- 本体のキーボードで打てるのは、かな・カナ・英数・記号です。**漢字への変換はできません**。
- 本体のキーボードでは、`onAction` は決定して閉じたときに 1 回だけ呼ばれます。
- 文字は本体の既定のフォントで描きます。iOS では OS のフォントを読まないので、日本語のフォントを同梱するか [Font.addFont](../reference/Font.md#addfont) で登録してください。

## 読み上げ ( スクリーンリーダー )

部品の名前と値が OS のスクリーンリーダーへ伝わります ( 家庭用機とブラウザ版を除く )。名前は、部品の文字・同じ行や列で前にある `label` ・囲んでいる `group` の題から自動で決まります。合わないときだけ `a11y` を付けます。

```tjs
%[ type:"slider", id:"vol", min:0, max:100, a11y:"効果音の音量" ]
%[ type:"button", id:"help", text:"?", a11y:%[ label:"ヘルプ", description:"使い方を開く" ] ]
%[ type:"label", text_var:"message", a11y:%[ live:"polite" ] ]   // 変わったら読み上げる
%[ type:"label", text:"★", a11y:%[ hidden:true ] ]              // 飾りは読ませない
```

使えるキーは `label` ( 名前 ) / `description` ( 補足 ) / `role` ( 種類 ) / `live` ( `"polite"` / `"assertive"` ) / `value_var` ( 値として読む変数 ) / `hidden` ( 読ませない ) です。

ゲーム本体の UI や任意の文を読ませる方法は [読み上げ](Accessibility.md) を参照してください。

## 関連 API

- [PocketDialog](../reference/PocketDialog.md) — クラスリファレンス
- [System.confirm](../reference/System.md#confirm) / [System.choice](../reference/System.md#choice) / [System.inputString](../reference/System.md#inputstring) — 決まった形の問い合わせ
- [ダイアログ](ElementsDialog.md) — ElementsDialog
- 動くサンプル: [pocket_gallery](../demos.md#pocket_gallery) / [pocket_settings](../demos.md#pocket_settings)
