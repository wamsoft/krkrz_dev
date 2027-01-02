# PocketDialog

ゲームの画面に重ねて出すモーダルの入力画面

Dictionary で書いた定義から、ボタン・入力欄・一覧などを並べた画面を作り、ゲームと同じ
ウィンドウの中に重ねて表示します。閉じるまで呼び出し元へは戻りません。
Elements を組み込んでいないビルドでも使えます。

```tjs
var dlg = new PocketDialog();
dlg.onAction = function(id, value) {
if(id == "volume") dlg.setVar("vol", "%d".sprintf(value));
};
var r = dlg.showModalDict(%[ title:"設定", content:%[ type:"vtile", children:[
%[ type:"input_box", id:"name", text:"名前", initial_focus:true ],
%[ type:"slider", id:"volume", min:0, max:100, step:5, initial:50 ],
%[ type:"label", text:"50", text_var:"vol" ],
%[ type:"button", id:"ok", text:"OK", primary:true, close_on_click:true ]
] ] ]);
if(r !== void && r.action == "ok") Debug.message(r.values.name);
```

使える部品と属性は [PocketDialog の画面定義](../guide/PocketDialog.md) を参照してください。

スクリーンリーダー向けの [announce](#announce) / [setGameA11y](#setgamea11y) / [a11yLayers](#a11ylayers) などは
クラス全体に効くメンバで、画面を出していなくても使えます。[ElementsDialog](ElementsDialog.md) にある同名の
メンバと同じもので、設定は 1 つを共有します。Elements を使っていないときはこちらを使います。

このクラスは `KRKRZ_USE_POCKETDIALOG` を有効にしたビルドで登録されます ( 既定で有効 )。
使えるかどうかは `typeof global.PocketDialog != "undefined"` で
調べられます。

[setVar](#setvar) などの画面を操作するメソッドは、**表示中だけ**働きます。
[onAction](#onaction) やタイマなどから呼んでください。

派生クラスの中で別の PocketDialog を作るときは `new global.PocketDialog()` と書いてください
( 派生クラスの中の `PocketDialog` は、親クラスのコンストラクタを指します )。

動くサンプル: [pocket_gallery](../demos.md#pocket_gallery) / [pocket_settings](../demos.md#pocket_settings)

## メンバー一覧

### コンストラクタ

- [PocketDialog](#pocketdialog)

### プロパティ

- [active](#active)
- [a11yActive](#a11yactive)
- [a11yMode](#a11ymode)
- [a11yLabel](#a11ylabel)
- [a11yLayers](#a11ylayers)

### メソッド

- [showModalDict](#showmodaldict)
- [close](#close)
- [setVar](#setvar)
- [getVar](#getvar)
- [setOptions](#setoptions)
- [setSelected](#setselected)
- [getSelected](#getselected)
- [setImage](#setimage)
- [setFocus](#setfocus)
- [announce](#announce)
- [setGameA11y](#setgamea11y)
- [clearGameA11y](#cleargamea11y)

### イベント

- [onAction](#onaction)
- [onDrawItem](#ondrawitem)
- [onA11yActiveChanged](#ona11yactivechanged)
- [onGameA11yAction](#ongamea11yaction)

---

### PocketDialog

コンストラクタ

**解説**

PocketDialog オブジェクトの構築

構築しただけでは何も表示されません。[showModalDict](#showmodaldict) で表示します。

---

### active

プロパティ \ アクセス: `r`

**解説**

表示中かどうか

[showModalDict](#showmodaldict) で表示している間、真になります。

---

### a11yActive

プロパティ \ アクセス: `r`

**型**: `bool`

**解説**

スクリーンリーダーが接続中かどうか ( 読み取り専用 )

[ElementsDialog.a11yActive](ElementsDialog.md#a11yactive) と同じです。

---

### a11yMode

プロパティ \ アクセス: `r/w`

**型**: `String`

**解説**

読み上げツリーを OS へ出すかどうか

`"auto"` ( 既定 ) か `"off"` です。[ElementsDialog.a11yMode](ElementsDialog.md#a11ymode) と同じです。

---

### a11yLabel

プロパティ \ アクセス: `r/w`

**型**: `String`

**解説**

読み上げツリーの根 ( ウィンドウ ) の名前

[ElementsDialog.a11yLabel](ElementsDialog.md#a11ylabel) と同じです。

---

### a11yLayers

プロパティ \ アクセス: `r/w`

**型**: `bool`

**解説**

Layer を読み上げツリーに自動で載せる

[ElementsDialog.a11yLayers](ElementsDialog.md#a11ylayers) と同じです ( 既定は偽 )。

---

### showModalDict

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `definition` | `&nbsp;` | 画面の定義を表す辞書。形は [PocketDialog の画面定義](../guide/PocketDialog.md) を参照してください。 |
| `vars` | `void` | 変数の初期値を表す辞書 ( 変数名 → 値 )。`text_var` や `value_var` で参照します。 |

**戻り値**

結果の辞書。ゲームの画面がまだ出ていないなど、重ねて表示できなかったときは void。

**解説**

画面を表示して閉じるまで待つ

画面を重ねて表示し、[close](#close)・`close_on_click` のボタン・取り消しの操作のいずれかで
閉じるまで待ちます。待っている間もイベントは処理されます。

戻り値の辞書の内容は次のとおりです。

| キー | 内容 |
|---|---|
| `action` | 閉じたボタンの id。[close](#close) で閉じたときはその引数。Esc やパッドの取り消しでは空文字列 |
| `values` | 部品の id → 値の辞書。無効になっている部品は含まれません |
| `indexes` | 選択肢を持つ部品の id → 選んでいる番号の辞書 |

定義に `content` が無いときや、知らない部品名があるとき、すでに表示中のときは例外が発生します。

---

### close

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `action` | `""` | 結果の `action` にする文字列。省略すると取り消しと同じ空文字列です。 |

**解説**

画面を閉じる

表示中の画面を閉じます。[showModalDict](#showmodaldict) の戻り値の `action` には、引数の文字列が入ります。
表示中でなければ何もしません。

---

### setVar

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `name` | `&nbsp;` | 変数名。 |
| `value` | `&nbsp;` | 値。文字列にして保持します。 |

**解説**

変数の値を設定する

`text_var` / `value_var` / `enabled_var` でその変数を参照している部品に、すぐ反映されます。
[onAction](#onaction) は呼ばれません。表示中でなければ何もしません ( 表示前の値は
[showModalDict](#showmodaldict) の第 2 引数で渡します )。

---

### getVar

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `name` | `&nbsp;` | 変数名。 |

**戻り値**

値の文字列。変数が無いときや、表示中でないときは空文字列。

**解説**

変数の値を得る

部品を操作したときの値は、`value_var` の変数にも入ります。

---

### setOptions

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `id` | `&nbsp;` | 部品の id。 |
| `options` | `&nbsp;` | 選択肢の文字列の配列。 |
| `selected` | `void` | 選ぶ番号。複数選べる一覧では番号の配列。省略すると今の番号のままです ( 選択肢が減って範囲を外れたときは最後の番号 )。 |

**戻り値**

差し替えられたら真。該当する部品が無いときや、表示中でないときは偽。

**解説**

選択肢を差し替える

`select_list` / `selection_menu` / `cycle_picker` の選択肢を差し替えます。
選択肢を空にできるのは `select_list` だけで、ほかの部品では例外が発生します。
複数選べる一覧では、選択はすべて外れます。[onAction](#onaction) は呼ばれません。

---

### setSelected

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `id` | `&nbsp;` | 部品の id。 |
| `index` | `&nbsp;` | 番号。複数選べる一覧では番号の配列。`select_list` では -1 で選択なしにできます。 |

**戻り値**

変えられたら真。該当する部品が無いときや、表示中でないときは偽。

**解説**

選んでいる番号を変える

`select_list` / `selection_menu` / `cycle_picker` の選択を変えます。[onAction](#onaction) は呼ばれません。

---

### getSelected

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `id` | `&nbsp;` | 部品の id。 |

**戻り値**

番号 ( `select_list` で何も選んでいないときは -1 )。複数選べる一覧では番号の配列。該当する部品が無いときや、表示中でないときは void。

**解説**

選んでいる番号を得る

---

### setImage

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `id` | `&nbsp;` | 部品の id。 |
| `layer` | `&nbsp;` | 絵を持つ [Layer](Layer.md) 。void を渡すと絵を消します。 |

**戻り値**

差し替えられたら真。該当する部品が無いときや、表示中でないときは偽。

**解説**

画像を差し替える

`image` の部品の絵を差し替えます。レイヤの内容は写し取るので、呼んだあとでレイヤを描き換えたり
無効化したりしてもかまいません。

---

### setFocus

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `id` | `&nbsp;` | フォーカスを移す部品の id。 |

**戻り値**

移せたら真。該当する部品が無い、無効になっている、表示中でないときは偽。

**解説**

フォーカスを移す

---

### announce

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `text` | `&nbsp;` | 読ませる文字列。 |
| `assertive` | `false` | 真なら割り込みを指定します。 |

**解説**

スクリーンリーダーに読ませる

[ElementsDialog.announce](ElementsDialog.md#announce) と同じです。PocketDialog の画面が出ている間は
その画面から、出ていなければ最前面のダイアログかゲーム本体から読ませます。

```tjs
global.PocketDialog.announce("セーブしました");
```

読み上げの口 ( `KRKRZ_USE_A11Y` ) を外したビルドで Elements も無いときは、このメソッドと、以下の
読み上げ用のメンバはありません。

---

### setGameA11y

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `nodes` | `&nbsp;` | ノードの辞書の配列。 |
| `focus` | `&nbsp;` | フォーカスしているノードの id。無ければ void。 |

**解説**

ゲーム本体の UI を読み上げツリーに載せる

Layer に描いた選択肢やメニューを、スクリーンリーダーで読み、操作できるようにします。
ノードの書き方は [ElementsDialog.setGameA11y](ElementsDialog.md#setgamea11y) を参照してください。

---

### clearGameA11y

メソッド

**解説**

ゲーム本体のノードを全て外す

[setGameA11y](#setgamea11y) で載せたノードを全て外します。

---

### onAction

イベント

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `id` | `&nbsp;` | 操作された部品の id。`double_click` に名前を付けた一覧では、その名前。 |
| `value` | `&nbsp;` | 新しい値。 |

**解説**

部品が操作されたとき

ユーザが部品を操作すると呼ばれます。この中で画面を操作したり、別の PocketDialog を表示したりできます。

値の型は部品によって違います。[PocketDialog の画面定義](../guide/PocketDialog.md) の表を参照してください。
ボタンでは void です。`id` を付けていない部品では呼ばれません。

---

### onDrawItem

イベント

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `id` | `&nbsp;` | 一覧の id。 |
| `index` | `&nbsp;` | 行の番号。 |
| `width` | `&nbsp;` | 行の幅 ( 描画面のピクセル数 )。 |
| `height` | `&nbsp;` | 行の高さ ( 描画面のピクセル数 )。 |

**戻り値**

行を描いた [Layer](Layer.md) 。void を返すと `options` の文字を表示します。

**解説**

一覧の行を描くとき

`draw_items:true` を付けた `select_list` の行が見えたときに呼ばれます。行の絵を描いたレイヤを返すと、
その**不透明度だけ**を使って表示します。色は画面側で付けます。

レイヤの内容は写し取るので、1 枚のレイヤを使い回せます。一度描いた行の絵は、画面を閉じるか
行の大きさが変わるまで取っておきます。例外が発生した行は、ログに記録して文字のまま表示します。

```tjs
dlg.onDrawItem = function(id, index, width, height) {
with(layer) {
.setImageSize(width, height);
.fillRect(0, 0, width, height, 0);
.font.face = faces[index];
.font.height = height - 8;
.drawText(4, 4, faces[index], 0xFFFFFF);
}
return layer;
};
```

---

### onA11yActiveChanged

イベント

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `active` | `&nbsp;` | 接続中なら真。 |

**解説**

スクリーンリーダーの接続状態が変わった

`PocketDialog` クラスへ関数を代入して受けます。
[ElementsDialog.onA11yActiveChanged](ElementsDialog.md#ona11yactivechanged) にも代入してあるときは、
そちらだけが呼ばれます。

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

スクリーンリーダーが [setGameA11y](#setgamea11y) のノードを操作したときに呼ばれます。`PocketDialog` クラスへ
関数を代入して受けます。[ElementsDialog.onGameA11yAction](ElementsDialog.md#ongamea11yaction) にも代入してあるときは、
そちらだけが呼ばれます。

---
