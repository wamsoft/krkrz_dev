# メニュー

## メニューについて

[MenuItem](../reference/MenuItem.md) クラスと `Window.menu` を使うと、ウィンドウの上端に並ぶメニューバーと、右クリックなどで出すポップアップメニューを作れます。

使う前に `menu.dll` をリンクします。

```tjs
Plugins.link("menu.dll");
```

メニューを出すしくみは本体の種類で違いますが、スクリプトは同じものが動きます。

| 本体 | メニュー |
|---|---|
| Windows ネイティブ版 ( WINVER ) | `menu.dll` プラグイン。Windows の標準のメニューです |
| SDL 版 | 本体に組み込まれています。Windows の標準のメニューと同じ見た目と操作で、ゲームのウィンドウの中に描きます。macOS では、メニューバーは画面上端の OS のメニューに出ます |

SDL 版では、`KRKRZ_USE_POCKETDIALOG` を有効にしてビルドした本体で使えます ( 既定で有効 )。DLL のファイルは要りません。Windows・Linux・macOS での動作を確認しています。スマートフォンや家庭用機での表示と操作は未確認です。

リンクするまで `MenuItem` クラスはありません。また、リンクより前に作ったウィンドウには `menu` プロパティが付かないので、起動スクリプトの始めのほうでリンクしてください。メニューの無い本体でも動かすスクリプトでは、`typeof global.MenuItem != "undefined"` で確かめられます。

## 基本の形

```tjs
Plugins.link("menu.dll");

class MyItem extends MenuItem {
	var handler;
	function MyItem(win, caption, handler = void) {
		super.MenuItem(win, caption);
		this.handler = handler;
	}
	function finalize() { super.finalize(...); }
	function onClick() {
		super.onClick(...);
		if(handler !== void) handler(this);
	}
}

class MainWindow extends Window {
	var system, history, auto, exit;
	function MainWindow() {
		super.Window();
		add(new Layer(this, null));
		primaryLayer.setImageSize(960, 540);
		primaryLayer.setSizeToImageSize();

		add(system = new MyItem(this, "システム(&S)"));
		menu.add(system);
		add(history = new MyItem(this, "メッセージ履歴(&H)", showHistory));
		history.shortcut = "Ctrl+H";
		system.add(history);
		add(auto = new MyItem(this, "自動的に読み進む(&A)", toggleAuto));
		system.add(auto);
		add(exit = new MyItem(this, "終了(&X)", quit));
		system.add(exit);

		// 大きさはメニューを作った後に決める
		setInnerSize(960, 540);
		visible = true;
	}
	function finalize() { super.finalize(...); }
	function showHistory(item) { Debug.message("履歴"); }
	function toggleAuto(item) { item.checked = !item.checked; }
	function quit(item) { close(); }
}
var win = new MainWindow();
```

- 作った項目は `Window.add` でウィンドウに持たせておくと、ウィンドウと一緒に片付きます。
- `&` の次の文字に下線が付き、その文字のキーで選べます。`&` そのものを出すときは `&&` と書きます。
- キャプションを `-` だけにすると区切り線になります。
- チェックは `checked`、いくつかのうち 1 つだけ選べる項目は `radio` と `group` で作ります。印は自動では変わらないので、`onClick` で切り替えます。

## ウィンドウの大きさ

Windows と Linux では、メニューバーはウィンドウの内側の上端に場所を取り、ゲームの画面はその下に出ます。

- 項目を足してバーが出たり、`menu.visible` で隠したりしても、**ウィンドウの外側の大きさは変わりません**。`innerHeight` が増減し、`onResize` が呼ばれます。
- `setInnerSize` や `setZoom` 、最小・最大の大きさは、バーを除いた大きさで指定します。メニューを作った後に `setInnerSize` を呼べば、ゲームの画面が指定した大きさになります。
- ウィンドウの幅が狭くて項目が並びきらないときは、バーが 2 段以上になります。
- 全画面でもバーは出たままです。隠すには `menu.visible = false` にします。

macOS では、バーは画面上端の OS のメニューに出るので、ウィンドウの中に場所を取りません。

画面いっぱいに表示する機種では、バーはゲームの画面の上に重なって出ます。ゲームの画面の大きさは変わりません。

## 操作

| 操作 | 動き |
|---|---|
| クリック | 項目を選ぶ。開いているときに外側を押すと閉じる ( その操作はゲームには伝わらない ) |
| Alt / F10 | メニューバーへ移る / 抜ける |
| Alt + 文字 | `&` を付けた項目を開く |
| 矢印 / Home / End | 項目を移る |
| Enter / Esc | 決定 / 1 つ戻る |
| ゲームパッド ( SDL 版 ) | 十字で移り、決定ボタンと取り消しボタンで操作する |

- `shortcut` に決めたキーは、バーを隠しているときも働きます。そのキーの `onKeyDown` は呼ばれません。
- バーを隠しているときは、Alt や F10 ではメニューは出ません。

macOS のメニューバーは OS の操作に従います。Alt や F10 では移れません。ショートカットは `Ctrl` と書いたら Control キーのままで、⌘ には置き換わりません。メニューバーの一覧を開いている間は、ゲームの描画とタイマーが止まります。バーに並ぶ項目の `enabled` を偽にしても文字は灰色になりませんが、開いた一覧の中では選べません。

NVDA やナレーターなどの読み上げソフトには、OS の標準のメニューと同じように項目の名前・チェックの有無・ショートカットが伝わり、読み上げソフトからも選べます。スクリプトでの準備は要りません。SDL 版のメニューは Windows で確認しています。

## 隠したバーを呼び出す

SDL 版には `openBar` メソッドがあります。隠してあるバーを一時的に出して項目を選べる状態にし、選び終わるかやめると元どおり隠します。Windows ネイティブ版の `menu.dll` には無いので、有無を確かめて使います。

```tjs
win.menu.visible = false;   // ふだんは隠しておく
// …パッドのボタンや画面のボタンが押されたとき
if(typeof win.menu.openBar != "undefined") win.menu.openBar();
```

バーはゲームの画面の上に重なって出て、画面の大きさは変わりません。出ている間の操作はメニューが受け取ります。

呼び出す操作を決めておくこともできます。どちらも最初は無効です。

```tjs
win.menu.barKey = VK_PAD10;   // パッドの START ( キーボードのキーも指定できる )
win.menu.barSwipe = true;     // 画面の上端から下へ指を滑らせる ( マウスでも同じ )
```

- `barKey` に決めたボタンの `onKeyDown` は呼ばれません。もう一度押すとバーが閉じます。
- `barSwipe` を使うと、画面の上端を押したときの `onMouseDown` は、滑らせたのかどうかが分かるまで少し遅れて届きます。

## ポップアップメニュー

`Window.menu` の子の項目は、[popup](../reference/MenuItem.md#popup) でウィンドウの中の好きな場所に出せます。閉じるまで戻りません。

```tjs
function onMouseDown(x, y, button, shift) {
	super.onMouseDown(...);
	if(button == mbRight) system.popup(tpmLeftAlign, x, y);
}
```

SDL 版では、一覧はウィンドウの中に収まるように出ます。入りきらないときは上下に送れます。

## 関連

- [MenuItem](../reference/MenuItem.md) — クラスリファレンス
- [Window](../reference/Window.md) — `innerHeight` / `setInnerSize` / `onResize`
- [プラグイン](Plugins.md)
- 動くサンプル: [menu_demo](../demos.md#menu_demo)
