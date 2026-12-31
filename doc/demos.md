# サンプル (ブラウザ実行)

吉里吉里Z のサンプルは、**ブラウザの上でそのまま動かせます**。下の一覧の「▶ 実行」を押すと、
そのサンプルがここで始まります。始まった後は **ESC でメニューへ戻り**、ほかのサンプルへ移れます。

<div id="krkrz-demo-holder" markdown="0">
  <button class="krkrz-demo-run" data-demo="">▶ メニューから始める（約 45 MB を読み込みます）</button>
</div>

うまく表示されないときは、[別のタブで開いて](_assets/demo/index.html){ target="_blank" }ください。

!!! note "動作環境"
    - **PC の Chrome / Edge / Firefox 最新版**で動きます（`SharedArrayBuffer` と wasm スレッドを使います）。
    - 「▶」を押したときに **約 45 MB**（本体・データ・フォント）を読み込みます。2 回目からはブラウザに残っているものを使います。
    - 初めて開いたときは、Service Worker を登録するために一度だけ自動で読み込み直します。
    - 操作は画面の下の説明のとおりです。「設定」ボタン (P キー) のあるサンプルでは、値を変えて試せます。

## 一覧

### 基本 {#cat-basic}

| 画面 | サンプル | 内容 | |
|---|---|---|---|
| ![システム情報](_assets/samples/sysinfo.webp){ width="200" loading=lazy } | <span id="sysinfo"></span>**システム情報**<br>`sysinfo` | `System` と `Storages` から取れる情報の一覧。<br>[System](reference/System.md) / [Storages](reference/Storages.md) | <button class="krkrz-demo-run" data-demo="sysinfo">▶ 実行</button> |
| ![タイマーと非同期](_assets/samples/timer_async.webp){ width="200" loading=lazy } | <span id="timer_async"></span>**タイマーと非同期**<br>`timer_async` | `Timer` / `AsyncTrigger` / 連続ハンドラが届く間隔を目で見る。<br>[Timer](reference/Timer.md) / [AsyncTrigger](reference/AsyncTrigger.md) | <button class="krkrz-demo-run" data-demo="timer_async">▶ 実行</button> |
| ![複数ウィンドウ / モーダル / 画面情報](_assets/samples/window_multi.webp){ width="200" loading=lazy } | <span id="window_multi"></span>**複数ウィンドウ / モーダル / 画面情報**<br>`window_multi` | 2 枚目のウィンドウ、`showModal`、枠・最前面・拡大率、画面の情報。<br>*ブラウザではウィンドウを増やせないので、情報の表示だけです。*<br>[Window](reference/Window.md) | <button class="krkrz-demo-run" data-demo="window_multi">▶ 実行</button> |
| ![転送コストとメモリ計測](_assets/samples/perf_stats.webp){ width="200" loading=lazy } | <span id="perf_stats"></span>**転送コストとメモリ計測**<br>`perf_stats` | 画面を GPU へ送る量とメモリの状態を、負荷をかけながら測る。<br>[System](reference/System.md) | <button class="krkrz-demo-run" data-demo="perf_stats">▶ 実行</button> |
| ![デバッグ支援](_assets/samples/system_debug.webp){ width="200" loading=lazy } | <span id="system_debug"></span>**デバッグ支援**<br>`system_debug` | 式の評価、例外の受け取り、ログの読み取り。<br>[Scripts](reference/Scripts.md) / [Debug](reference/Debug.md) | <button class="krkrz-demo-run" data-demo="system_debug">▶ 実行</button> |
| ![ブラウザ UI (WebServer)](_assets/samples/webui.webp){ width="200" loading=lazy } | <span id="webui"></span>**ブラウザ UI (WebServer)**<br>`webui` | 内蔵の HTTP サーバに操作画面を置き、別のブラウザから動かす。<br>*ブラウザでは内蔵サーバを使えないので、案内だけが出ます。*<br>[WebServer](reference/WebServer.md) | <button class="krkrz-demo-run" data-demo="webui">▶ 実行</button> |

### 描画 {#cat-draw}

| 画面 | サンプル | 内容 | |
|---|---|---|---|
| ![フォントと文字描画](_assets/samples/text_font.webp){ width="200" loading=lazy } | <span id="text_font"></span>**フォントと文字描画**<br>`text_font` | 大きさ・飾り・影・縁取り・文字幅と、フォントの一覧。<br>[Font](reference/Font.md) / [Layer](reference/Layer.md) | <button class="krkrz-demo-run" data-demo="text_font">▶ 実行</button> |
| ![絵文字 (FreeType)](_assets/samples/text_emoji.webp){ width="200" loading=lazy } | <span id="text_emoji"></span>**絵文字 (FreeType)**<br>`text_emoji` | `Font.emojiMode` による白黒・カラーの切り替え。<br>[Font](reference/Font.md) | <button class="krkrz-demo-run" data-demo="text_emoji">▶ 実行</button> |
| ![多言語シェイピング (glyphware)](_assets/samples/text_glyphware.webp){ width="200" loading=lazy } | <span id="text_glyphware"></span>**多言語シェイピング (glyphware)**<br>`text_glyphware` | アラビア文字やヘブライ文字の混ざった文と、枠に合わせた折り返し。<br>[Layer](reference/Layer.md) | <button class="krkrz-demo-run" data-demo="text_glyphware">▶ 実行</button> |
| ![縦組み (drawVerticalTextArea)](_assets/samples/text_vertical.webp){ width="200" loading=lazy } | <span id="text_vertical"></span>**縦組み (drawVerticalTextArea)**<br>`text_vertical` | 縦書きの折り返し、禁則、欧文と数字の向き。<br>[Layer](reference/Layer.md) | <button class="krkrz-demo-run" data-demo="text_vertical">▶ 実行</button> |
| ![ラスタライザ比較](_assets/samples/text_rasterizer.webp){ width="200" loading=lazy } | <span id="text_rasterizer"></span>**ラスタライザ比較**<br>`text_rasterizer` | 同じ文を、使えるラスタライザごとに描き比べる。<br>[Font](reference/Font.md) | <button class="krkrz-demo-run" data-demo="text_rasterizer">▶ 実行</button> |
| ![画像処理](_assets/samples/image_ops.webp){ width="200" loading=lazy } | <span id="image_ops"></span>**画像処理**<br>`image_ops` | 白黒化・ガンマ・ぼかし・反転・変形・色付けを並べて比べる。<br>[Layer](reference/Layer.md) / [ImageFunction](reference/ImageFunction.md) | <button class="krkrz-demo-run" data-demo="image_ops">▶ 実行</button> |
| ![合成モードと不透明度](_assets/samples/layer_basic.webp){ width="200" loading=lazy } | <span id="layer_basic"></span>**合成モードと不透明度**<br>`layer_basic` | 9 種類の合成モードを同じ絵で比べる。不透明度はその場で変えられる。<br>[Layer](reference/Layer.md) | <button class="krkrz-demo-run" data-demo="layer_basic">▶ 実行</button> |
| ![レイヤツリー / ヒットテスト / フォーカス](_assets/samples/layer_tree.webp){ width="200" loading=lazy } | <span id="layer_tree"></span>**レイヤツリー / ヒットテスト / フォーカス**<br>`layer_tree` | 親子・重ね順・当たり判定・フォーカスの移り方。<br>[Layer](reference/Layer.md) | <button class="krkrz-demo-run" data-demo="layer_tree">▶ 実行</button> |
| ![OpenGL / Canvas 基礎](_assets/samples/gl_canvas.webp){ width="200" loading=lazy } | <span id="gl_canvas"></span>**OpenGL / Canvas 基礎**<br>`gl_canvas` | テクスチャ、行列、シェーダ、後処理、マスク。7 ページ。<br>[Canvas](reference/Canvas.md) / [Texture](reference/Texture.md) / [ShaderProgram](reference/ShaderProgram.md) / [Offscreen](reference/Offscreen.md) | <button class="krkrz-demo-run" data-demo="gl_canvas">▶ 実行</button> |
| ![GPU パーティクル](_assets/samples/gl_particles.webp){ width="200" loading=lazy } | <span id="gl_particles"></span>**GPU パーティクル**<br>`gl_particles` | 位置をシェーダだけで計算する、数万個の粒。<br>[Canvas](reference/Canvas.md) / [VertexBuffer](reference/VertexBuffer.md) / [ShaderProgram](reference/ShaderProgram.md) | <button class="krkrz-demo-run" data-demo="gl_particles">▶ 実行</button> |

### 入力 {#cat-input}

| 画面 | サンプル | 内容 | |
|---|---|---|---|
| ![入力の可視化](_assets/samples/input.webp){ width="200" loading=lazy } | <span id="input"></span>**入力の可視化**<br>`input` | キーボード・マウス・タッチ・パッドのイベントをそのまま表示する。<br>[Window](reference/Window.md) | <button class="krkrz-demo-run" data-demo="input">▶ 実行</button> |
| ![文字入力 / IME / クリップボード](_assets/samples/softkey_ime.webp){ width="200" loading=lazy } | <span id="softkey_ime"></span>**文字入力 / IME / クリップボード**<br>`softkey_ime` | `onTextInput` で受ける自前の入力欄、`System.inputString`、`Clipboard`。<br>*ブラウザではクリップボードの読み取りに制限があります。*<br>[Window](reference/Window.md) / [Clipboard](reference/Clipboard.md) | <button class="krkrz-demo-run" data-demo="softkey_ime">▶ 実行</button> |
| ![ゲームパッド](_assets/samples/pad_advanced.webp){ width="200" loading=lazy } | <span id="pad_advanced"></span>**ゲームパッド**<br>`pad_advanced` | 複数のパッド、アナログ軸、ボタン、振動。<br>*ブラウザではボタンを一度押すまで、パッドが見つかりません。*<br>[System](reference/System.md) / [Window](reference/Window.md) | <button class="krkrz-demo-run" data-demo="pad_advanced">▶ 実行</button> |
| ![読み上げ (スクリーンリーダー)](_assets/samples/a11y.webp){ width="200" loading=lazy } | <span id="a11y"></span>**読み上げ (スクリーンリーダー)**<br>`a11y` | レイヤーに描いた画面を読ませる 2 つの方法と、任意の文の読み上げ。<br>[PocketDialog](reference/PocketDialog.md) / [Layer](reference/Layer.md) | <button class="krkrz-demo-run" data-demo="a11y">▶ 実行</button> |

### ダイアログ・メニュー (PocketJS) {#cat-pocket}

どの環境の標準ビルドでも使える部品で作っています。

| 画面 | サンプル | 内容 | |
|---|---|---|---|
| ![確認・選択・入力の標準画面](_assets/samples/standard_dialogs.webp){ width="200" loading=lazy } | <span id="standard_dialogs"></span>**確認・選択・入力の標準画面**<br>`standard_dialogs` | `System.inform` / `confirm` / `choice` / `inputString` を呼び出して、戻り値を見る。<br>[System](reference/System.md) | <button class="krkrz-demo-run" data-demo="standard_dialogs">▶ 実行</button> |
| ![PocketDialog の部品](_assets/samples/pocket_gallery.webp){ width="200" loading=lazy } | <span id="pocket_gallery"></span>**PocketDialog の部品**<br>`pocket_gallery` | 全部の部品を、定義の文・届くイベントと並べて見せる。7 ページ。<br>[PocketDialog](reference/PocketDialog.md) | <button class="krkrz-demo-run" data-demo="pocket_gallery">▶ 実行</button> |
| ![設定・名前入力・セーブ画面の例](_assets/samples/pocket_settings.webp){ width="200" loading=lazy } | <span id="pocket_settings"></span>**設定・名前入力・セーブ画面の例**<br>`pocket_settings` | ゲームで使う画面の実例。動かすとその場で効く設定、空では決定できない名前、縮小画像つきのセーブ一覧。<br>[PocketDialog](reference/PocketDialog.md) | <button class="krkrz-demo-run" data-demo="pocket_settings">▶ 実行</button> |
| ![メニューバーとポップアップ](_assets/samples/menu_demo.webp){ width="200" loading=lazy } | <span id="menu_demo"></span>**メニューバーとポップアップ**<br>`menu_demo` | 上端のメニューバーと右クリックのメニュー。隠したバーの呼び出し方も。<br>[MenuItem](reference/MenuItem.md) | <button class="krkrz-demo-run" data-demo="menu_demo">▶ 実行</button> |

### Elements {#cat-elements}

Elements を使えるときだけ、メニューに出ます。

| 画面 | サンプル | 内容 | |
|---|---|---|---|
| ![Elements ギャラリー](_assets/samples/elements_gallery.webp){ width="200" loading=lazy } | <span id="elements_gallery"></span>**Elements ギャラリー**<br>`elements_gallery` | Elements の部品を、定義の文・届くイベントと並べて見せる。<br>[ElementsDialog](reference/ElementsDialog.md) | <button class="krkrz-demo-run" data-demo="elements_gallery">▶ 実行</button> |
| ![出したままのパネル / ホットキー](_assets/samples/elements_panel.webp){ width="200" loading=lazy } | <span id="elements_panel"></span>**出したままのパネル / ホットキー**<br>`elements_panel` | ゲームを動かしたまま出しておくパネル、ホットキー、内蔵の仮想キーボード。<br>[ElementsDialog](reference/ElementsDialog.md) | <button class="krkrz-demo-run" data-demo="elements_panel">▶ 実行</button> |
| ![Elements 画面遷移](_assets/samples/elements_flow.webp){ width="200" loading=lazy } | <span id="elements_flow"></span>**Elements 画面遷移**<br>`elements_flow` | 画面から画面への移り変わりを定義だけで書く。<br>[ElementsDialog](reference/ElementsDialog.md) | <button class="krkrz-demo-run" data-demo="elements_flow">▶ 実行</button> |
| ![Elements 負荷計測](_assets/samples/elements_bench.webp){ width="200" loading=lazy } | <span id="elements_bench"></span>**Elements 負荷計測**<br>`elements_bench` | 画面の描き直しと転送の重さを場面ごとに測る。<br>[ElementsDialog](reference/ElementsDialog.md) | <button class="krkrz-demo-run" data-demo="elements_bench">▶ 実行</button> |

### プラグイン {#cat-plugin}

| 画面 | サンプル | 内容 | |
|---|---|---|---|
| ![ベクタ描画 + 画像効果](_assets/samples/vector_demo.webp){ width="200" loading=lazy } | <span id="vector_demo"></span>**ベクタ描画 + 画像効果**<br>`vector_demo` | 図形・グラデーション・パスを描き、ぼかしや色の加工を重ねる。<br>プラグイン: layerExVector / layerExImage<br>[Layer](reference/Layer.md) | <button class="krkrz-demo-run" data-demo="vector_demo">▶ 実行</button> |
| ![トランジション](_assets/samples/transition_demo.webp){ width="200" loading=lazy } | <span id="transition_demo"></span>**トランジション**<br>`transition_demo` | 標準と追加のトランジションを選んで実行する。<br>プラグイン: extrans / extNagano<br>[Layer](reference/Layer.md) | <button class="krkrz-demo-run" data-demo="transition_demo">▶ 実行</button> |

## 手元で動かす

[リポジトリ](https://github.com/wamsoft/krkrz_dev)の `data` を渡して起動すると、同じメニューが出ます。
`-demo=<名前>` を付けると、そのサンプルから始まります。

```
krkrz64.exe data
krkrz64.exe data -demo=pocket_settings
```

- 名前は一覧の題名の下に書いてあるものです。
- サンプルの中身は `src/core/data/<名前>` (プラグインのものは `data/<名前>`) にあり、フォルダごとの
  `readme.txt` に操作と見どころがあります。`text_` で始まる 5 つは `text_font` にまとまっています。
- フォルダを直接渡すと、そのサンプルだけが動きます (`krkrz64.exe src/core/data/pocket_settings`)。

## 仕組み

- 本体は 1 つの wasm で、サンプルのデータは `krkrz.data` にまとめて入れてあります。
- GitHub Pages では COOP / COEP のヘッダーを付けられないので、`coi-serviceworker` がブラウザの側で補います。
- 埋め込みは外枠リポジトリ [krkrz_web](https://github.com/wamsoft/krkrz_web) でビルドしたもので、
  `doc/_assets/demo/` に置いてあります。
- URL に `?demo=<名前>` を付けると、そのサンプルから始まります。

<script>
(function () {
  var holder = document.getElementById("krkrz-demo-holder");
  if (!holder) return;
  var BASE = "../_assets/demo/index.html";
  function run(name) {
    var f = document.createElement("iframe");
    f.src = BASE + (name ? (BASE.indexOf("?") < 0 ? "?" : "&") + "demo=" + name : "");
    f.setAttribute("allow", "autoplay; fullscreen; gamepad; clipboard-read; clipboard-write");
    f.setAttribute("allowfullscreen", "");
    f.style.cssText = "width:100%;aspect-ratio:16/9;border:0;border-radius:10px;background:#000;";
    f.onload = function () { f.focus(); };
    holder.innerHTML = "";
    holder.appendChild(f);
    if (name) holder.scrollIntoView({ block: "center" });
  }
  var buttons = document.querySelectorAll(".krkrz-demo-run");
  for (var i = 0; i < buttons.length; i++)
    buttons[i].addEventListener("click", function () { run(this.getAttribute("data-demo")); });
})();
</script>

<style>
#krkrz-demo-holder { margin: 1.5em 0; }
#krkrz-demo-holder button { width: 100%; aspect-ratio: 16/9; border: 0; border-radius: 10px;
  background: #14161c; color: #e6ebf5; font-size: 1.2rem; cursor: pointer; }
table .krkrz-demo-run { padding: .4em .9em; border: 0; border-radius: 6px; white-space: nowrap; cursor: pointer;
  background: var(--md-primary-fg-color); color: var(--md-primary-bg-color); }
.md-typeset table:not([class]) td { vertical-align: middle; }
.md-typeset table:not([class]) td code { white-space: nowrap; }
.md-typeset table:not([class]) td:first-child { min-width: 200px; }
</style>
