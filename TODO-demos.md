# サンプルの再整備 — PocketJS を基本に、Elements は追加で

**状態: 段階 1〜4 を実装済み、段階 5 は埋め込みの差し替えまで済み (2026-12-31)。残りは公開 (push)。** 索引は [TODO.md](TODO.md)、デモ全体の長期計画は [data/ROADMAP.md](data/ROADMAP.md)。

## 目標

1. サンプルは全部、素の本体 (PocketJS だけ) で動き、操作もできる。
2. Elements が使えるとき (プラグイン `krkrelements` を読めた、または組み込み済み) は、メニューに Elements のサンプルが加わる。
3. Web 版は Elements を既定で組み込んだままにし、ドキュメントのページから全サンプルを実行できる。

## 着手前の状態

| 区分 | サンプル | 素の本体での様子 |
|---|---|---|
| パネル無し (5 フォルダ) | text_font (5 画面) / image_ops / input / gl_canvas / upload_bench | そのまま動く |
| Elements のパネルで操作 (12) | sysinfo / layer_basic / layer_tree / window_multi / timer_async / gl_particles / perf_stats / system_debug / webui / softkey_ime / pad_advanced / a11y | 表示はされるが、パネルが出ず操作できない |
| 横断 (2) | vector_demo / transition_demo | 同上 (パネルが出ない) |
| Elements そのもの (3) | elements_gallery / elements_flow / elements_bench | 「使えません」の案内だけが出る |
| 一覧に無い | menu_demo (単体起動だけ) / PocketDialog の部品 / 確認・入力の標準画面 | PocketJS の見本がほぼ無い |

## 設計

### 操作パネル

Elements のパネルは出したままにできるが、PocketDialog は閉じるまで戻らないモーダルだけ。そこで見せ方を変える。

- 下部バーに **「設定」ボタン**を置き、クリック / `P` キー / パッド Y で PocketDialog を開く。開いている間もデモは動き続け、値を変えるとその場で画面に反映する (`onAction` → `onPanelAction`)。
- `dim:false` で後ろを暗くしない。いまの PocketDialog は横位置が中央だけでデモに重なるので、**本体に横位置の指定 `halign` (`left` / `right`) を足す**。
- 開かなくても基本操作はできるよう、よく使う操作 (実行・切替) はこれまでどおりキーとクリックでも受ける。

代わりの案: 出したままにできる PocketJS のパネルを本体に作る。使い勝手はいまと同じになるが、入力の振り分けと焦点の扱いを新しく作るので大きい。まず上の形で進め、必要になったら別の課題にする。

### demolib

- パネルの定義は PocketDialog の Dictionary に統一し、シーンの `settingsDict()` が返す定義を `DemoShell` が開く (実装済み。開くたびに呼ばれるので、今の値から始まる)。`onPanelAction(id, 値)` の受け口は変えない。
- `showPanelDict` (Elements) は Elements のサンプル用に残す。内蔵の仮想キーボードとホストホットキーの見本は `elements_panel` にまとめた。
- pad_advanced は全ボタンを観測する画面なので、START の長押しで設定、BACK の長押しでメニューへ戻る。
- 部品の置き換え: `slider_with_range` → `slider` (`value_var`) + `label` (同じ名前の `text_var`) / `toggle_button` → `checkbox` / `segmented_picker` → `cycle_picker` / `labeled_row` → `htile` + `label`。足りない部品は無い見込み。
- Elements 用のパネル (`DemoPanel`) は Elements のサンプルだけが使う。
- メニューに見出し (基本 / 描画 / 入力 / PocketJS / Elements / プラグイン) を付け、使えない区分は出さない。

### サンプルの構成

| 区分 | 内容 |
|---|---|
| 既存 14 | パネルを PocketDialog に置き換える。softkey_ime は内蔵の仮想キーボード、pad_advanced はホストホットキーが Elements の機能なので、その部分だけ Elements のサンプルへ移す |
| 新規: PocketJS の部品 `pocket_gallery` | 全部の部品を、定義の文と並べて見せる (elements_gallery と同じ作り) |
| 新規: 標準の画面 `standard_dialogs` | `System.inform` / `confirm` / `choice` / `inputString` |
| 新規: 実用例 `pocket_settings` | 設定画面・名前の入力・セーブデータ選択 (`draw_items`) |
| 既存 menu_demo | ギャラリーの 1 画面にして一覧に入れる |
| Elements (使えるときだけ) | elements_gallery / elements_flow / elements_bench と、出したままのパネル・仮想キーボード・ホットキーの見本 `elements_panel` |

`elements_audit` と `coretest_legacy.tjs` は検査用なので一覧に入れず、いまのまま残す。

### Web とドキュメント

- krkrz_web は `KRKRZ_USE_ELEMENTS=ON` のまま、PocketDialog も入れる (設定は対応済み)。1 つのバイナリで全部の区分が出る。
- 一覧の元は `src/core/data/gallery/scenes.tjs` の 1 つ (実装済み)。コアだけのギャラリーと `data/startup.tjs` (Web とドキュメントが使う) の両方がそれを読む。
- `doc/demos.md` (日英) を、全サンプルの一覧表にする: 名前・内容・画面写真・使う区分・「実行」ボタン。ボタンは埋め込みの同じページをそのサンプルから始める (`?demo=<名前>` → 起動オプション `-demo=`。実装済み)。画面写真は `doc/_assets/samples/` (英語は `en/`)。
- クラスリファレンスとガイド (PocketDialog / ElementsDialog / Menu など) から、対応するサンプルへリンクする。
- ブラウザで制限があるもの (複数ウィンドウ、内蔵 Web サーバ、振動など) は一覧に明記し、動かない部分は画面にも案内を出す。
- 埋め込みの成果物は約 46 MB で、差し替えのたびにリポジトリが増える。差し替えは全部そろってから 1 回にまとめる。

## 段階

| 段階 | 内容 | 終わりの条件 |
|---|---|---|
| 1 (実装済み) | `halign` を本体に追加。demolib のパネルを PocketDialog にし、layer_basic と gl_particles で試す | 2 画面を SDL 版と WINVER で操作でき、見た目を確認してもらう |
| 2 (実装済み) | 残り 12 のパネルを置き換え、メニューを区分けする。一覧の元を 1 つにする | プラグイン無しで全画面が操作できる。`-demotest` が両版で完走 |
| 3 (実装済み) | PocketJS の新規 3 つと menu_demo の組み入れ、`elements_panel` | プラグインの有無で一覧が正しく変わる |
| 4 (実装済み) | `-demo=` と `?demo=`、ドキュメントの一覧ページ (日英)、リンク | 手元の `mkdocs serve` で全部を実行できる |
| 5 | Web 版を組み直して埋め込みを差し替え、公開 | 公開ページで確認 |

各段階で readme.txt と日英の文言も一緒に更新する。

### 段階 5 の注意

- 一覧ページと埋め込み (`doc/_assets/demo`) は組で公開する。古い埋め込みは `?demo=` を知らず、「実行」を押してもメニューから始まる。
- 差し替えは krkrz_web を既定の構成でビルドし、`tools/stage_docs.py <doc/_assets/demo> --clean` で置く。
- 置いた後、`krkrz.wasm` にビルドした人のホームフォルダーのパスが入っていないことを確かめる (krkrz_web の `CMakeLists.txt` が `/home` へ置き換える)。
- 確認は、専用のヘッダーを返さない素の HTTP サーバーで行う (公開先と同じく Service Worker を通る)。
