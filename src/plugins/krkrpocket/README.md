# krkrpocket (研究用の試作)

[PocketJS](https://github.com/pocket-nexus/pocketjs) (TSX/Solid + Tailwind 風クラスで書いた UI を
QuickJS + Rust コアで動かす組み込み向け UI 実行系) を、吉里吉里Z のレイヤに描くプラグインの試作。
Elements と同じく「画面は UI 側のデータで完結し、吉里吉里は表示とつなぎだけ」の方向性を検証する。

**状態: 研究課題。製品に使える段階ではない。** PocketJS は v0.17 で ABI がまだ固まっておらず、
文字まわりは PocketJS 本体への追加が前提で、それを入れた fork [wamsoft/pocketjs](https://github.com/wamsoft/pocketjs) の
`krkrz-text-provider` ブランチを使う。

## 何ができるか

- `.pkb` (PocketJS のバンドル) を読み、640x360 の UI をレイヤに描く
- ボタン入力 (十字・決定・取消) とマウスで操作できる
- TJS と JSON 1 行単位で双方向にやりとりできる (UI 側は `connectOverlay`)
- **日本語を表示できる**: 文字の計測・折り返し・描画を吉里吉里Z のフォント機構
  (glyphware: HarfBuzz シェイピング + フォールバック連鎖) に任せる。使う文字を事前に列挙する必要はない
  - 日本語の折り返しに対応 (漢字かなは文字単位、英単語は空白で区切る)
  - 簡易な禁則に対応 (句読点・閉じ括弧・小書き仮名を行頭に、開き括弧を行末に置かない)
  - カラー絵文字 (BGRA グリフ) も描ける
- **GPU モード (SDL_GPU) と OpenGL ES 版の本体では、DrawList を 2D メッシュとして Canvas へ直接描ける** (下の «GPU 版の描画部»)

```tjs
Plugins.link("krkrpocket.dll");
var ui = new PocketUI(layer, "nihongo.pkb", "");   // 第 3 引数: 文字に使うフォント (カンマ区切り、"" で既定)
ui.post('{"type":"state","value":{"title":"こんにちは"}}');
// 毎フレーム
ui.buttons = PocketUI.BUTTON_DOWN;   // PocketUI.BUTTON_* の論理和
ui.setPointer(x, y, down);
ui.tick();
var line;
while ((line = ui.receive()) !== void) { /* UI からのコマンド (JSON) */ }
```

## 透過 (ゲーム画面に重ねる)

`ui.transparent = true` にすると背景を塗らず、UI が塗っていないところは下が透けて見える
(最初の `tick` より前に設定する。あとから変えると例外)。半透明 (`opacity-70` など) もそのまま重なる。

```tjs
var ui = new PocketUI(uiLayer, "overlay.pkb", "");
ui.transparent = true;   // uiLayer.type は自動で ltAddAlpha (前乗算アルファ) になる
```

- CPU 版: レイヤへ写す画素は前乗算アルファ。レイヤを渡していれば、その `type` を `ltAddAlpha` にする
- GPU 版: 背景の黒を描かず、描画先 (Canvas) へそのまま重ねて描く
- 仕組み (CPU 版): PocketJS のソフトウェアラスタは書き込み先を不透明として扱うので、kzpocket が
  damage 矩形を黒と白の背景に 1 回ずつ描き、その差からアルファを求める (重ねる処理は背景について一次式なので、
  黒の背景の結果がそのまま前乗算の色になる)。PocketJS 本体の変更は要らない。ラスタの手間はおよそ 2 倍
  (overlay サンプルで 1 tick 平均 1.9 ms)
- 確認 (Windows x64、2026-12-10、`sample/overlay` = 外側は塗らず、不透明度 0.7 のパネルと不透明のボタン):
  CPU 版を下のレイヤと重ねた色が計算どおり。GPU 版 (背景色の上へ描いて読み戻し) と CPU 版 (同じ背景色と合成) の差は
  丸めの最大 2.2、差が 2 を超える画素は 23 万画素中 24〜28。透過にしないときの出力は前と画素単位で同じ
- 確認用: `testdata/startup.tjs` に `-transparent=yes -pkb=overlay.pkb`
  (下に市松模様を敷き、重ねた見た目を `<shot>_1c.bmp` に保存)、GPU 版は `-gpu=yes -transparent=yes`

## 構成

PocketJS の組み込みのうちエンジンに依らない部分 (ランタイムの組み立て、ホストフック、CPU 版のラスタと文字の
合成、入力、"pocket.overlay" サービス、GPU 版の描画部、QuickJS-NG の同梱) は、エンジン共通部
**kzpocket** (`kzpocket::PocketView`、submodule `external/kzpocket` = wamsoft/kzpocket。場所は `KRKRPOCKET_KZPOCKET_DIR` で変えられる) に切り出してある (2026-12-10)。
ほかのエンジンも同じ kzpocket を使う。このプラグインが持つのは吉里吉里Z 固有の部分だけ。

| 場所 | 中身 |
|---|---|
| `main.cpp` | `PocketUI` クラス (TJS)。`.pkb` をストレージから読む、flush された矩形をレイヤへ写す、ログ、GPU 版の関数表 (`TVPGpuGetHostApi`) |
| `PocketText.*` | 文字の口。kzpocket の `ShapedTextSource` の派生で、1 行のシェイピングと 1 グリフの画像だけを吉里吉里のフォント (glyphware) で返す。計測・折り返し・禁則・キャッシュは kzpocket 側 |
| `PocketUtf.h` | UTF-8 と `ttstr` の変換 (中身は kzpocket の `Utf.h`) |
| `host/pocket.host.json` | 吉里吉里を PocketJS の「ホスト」として宣言する契約。`host/export/` はそこから生成した C ヘッダ |
| `sample/hello`, `sample/nihongo`, `sample/overlay` | UI のサンプル (overlay は透過の確認用)。`bun <pocketjs>/tools/pocket.ts compile` で `.pkb` を作る |
| `testdata/` | 起動確認用の `startup.tjs` (`-pkb=nihongo.pkb` でサンプルを切り替える)。`-gpu=yes` で GPU 版の確認 `gpu.tjs` を読む |

### 描画の流れ

1. PocketJS の Rust コアがレイアウトし、描画命令列 (DrawList) を出す
2. 文字は計測器を入れてあるので、焼き込みアトラスの GLYPH_RUN ではなく **TEXT_RUN** (UTF-8 の文字列そのもの) として出てくる
3. kzpocket のレンダラーが damage 矩形ごとに命令列を再生する。TEXT_RUN は glyphware の配置で描き、
   それ以外 (矩形・角丸・グラデーション・画像) は SDK のソフトウェアラスタ (`pocket_raster_draw_op`) に任せる
4. 書き換わった矩形だけをレイヤへ写して `Layer.update` する

## GPU 版の描画部

本体が GPU モード (`KRKRZ_CANVAS_GPU`、SDL_GPU) か OpenGL ES 版 (`KRKRZ_USE_OPENGL`。本体 2026-12-10 以降) のとき、
同じ DrawList を本体の 2D メッシュ描画 (`src/core/doc/CanvasGPU.md` の «2D メッシュの描画» / «OpenGL ES 版の本体での
2D メッシュの描画») で Canvas へ描ける。

描画部 (kzpocket の `PocketGpu`) は SDL_GPU 共通部 kzgpu の純 C 関数表 `kzgpu_host_api` だけを相手にする。
吉里吉里では表を `TVPGpuGetHostApi()` で受け取り、文字は `PocketText` (glyphware。kzpocket の `ShapedTextSource`) で
並べる。kzgpu を使うほかのエンジンでも、表と文字の口を渡せば同じ描画部が動く。
プラグインはシェーダーもパイプラインも持たず、SDL3 もリンクしない。2D メッシュ描画を持たない本体では何もしない
(`drawGPU` は false) ので、同じ DLL がどの本体でも動く。

```tjs
var ui = new PocketUI(null, "nihongo.pkb", "");   // layer に null: CPU のラスタを動かさない (2D メッシュ描画を持つ本体のみ)
// DrawDevice (Window.GPUDrawDevice = OGLDrawDevice) の onDraw の中で
function onDraw() {
    canvas.renderTarget = void;
    canvas.clear(0xff203040);
    ui.drawGPU(x, y, 2.0);    // 論理 640x360 の UI を (x, y) に 2 倍で描く。Canvas の行列・クリップが効く
}
PocketUI.isGpuAvailable();    // 2D メッシュ描画を持つ本体か (GPU モード / OpenGL ES 版)
```

- 仕組み: レンダラーの `Render` で DrawList の命令を複製して持ち、使われている画像をテクスチャに載せる
  (DrawList と画像は `Render` の間しか借りられない)。`drawGPU` で命令を頂点にして 1 回の `TVPGpuDrawMesh2D` で描く。
  命令列と倍率が前回と同じなら組み立て済みの頂点を使い回す (描く呼び出しは表の `drawMesh2D` 1 回)
- 命令の対応: RECT / GRAD_RECT / TRI は頂点色の三角形、TEX_QUAD / TEX_TRI は画像のテクスチャ (PSM の
  5650 / 4444 / 8888 / T8 は載せるときに RGBA へ展開)、SCISSOR は各命令の clip を描画項目の矩形クリップに
  する。同じテクスチャ・同じクリップの命令は 1 つの描画項目にまとめる (hello で 14 項目・368 頂点、日本語で 17 項目・996 頂点)
- 文字: TEXT_RUN は glyphware で **描く倍率の大きさでラスタライズし直し**、2048x2048 のアトラス (棚詰め) に
  載せて描く。2 倍で描いても文字はぼけない。TEXT_RUN_XF の変換 (回転・拡縮) も頂点に掛けて描く (CPU 版は無視している)
- 描かないもの: GLYPH_RUN (core 内蔵のビットマップフォント。計測器を入れた構成では出てこない)。
  `gpuSkipped` で数が分かる
- 角丸は core が焼いた円のテクスチャ (TEX_QUAD) で来るので、拡大すると角だけ少しぼける
  (論理解像度で焼いているため。core の `rasterDensity` を描く倍率に合わせれば直る見込み)

確認 (Windows x64、GPU モードの本体、2026-12-10):

| 項目 | 結果 |
|---|---|
| 等倍の画を CPU 版と比べる (`GLCompositor.capture` でレイヤへ読み戻し、3 場面 x 2 サンプル) | **画素単位で完全一致** (Vulkan・D3D12 とも) |
| 2 倍の画を Vulkan と D3D12 で比べる | 完全一致 |
| 画面への毎フレーム描画 (DrawDevice の onDraw、2 倍、400 フレーム) | 失敗 0 |
| 1 tick の平均 (CPU のラスタを動かさない構成) | hello 0.16 ms / 日本語 0.18 ms (CPU 版は 0.65 / 0.86 ms) |
| `drawGPU` の平均 (頂点の組み立て込み) | hello 0.08 ms / 日本語 0.21 ms |

関数表経由に替えたあと、kzpocket へ切り出したあと (どちらも 2026-12-10) も、等倍の CPU 版との画素比較 (hello / 日本語 x 3 場面) と 2 倍の Vulkan・D3D12 比較は
完全一致、毎フレーム描画は失敗 0。日本語サンプルの `received` は 1 件で FAIL と出るが、替える前のコードでも同じ (描画とは別の、
試験のボタン押下位置の問題)。

OpenGL ES 版の本体 (Windows x64 の SDL 版、2026-12-10): 同じ DLL・同じ `gpu.tjs` で、等倍の画が CPU 版と
**画素単位で完全一致** (日本語 x 3 場面)、毎フレーム描画 (2 倍、312 フレーム) は失敗 0。

GPU 版は、layer に null を渡したときか `ui.gpuRecord = true` にしたときだけ動く (既定は CPU 版だけ)。

GPU 版の残り: 家庭用ゲーム機の GPU モード・wasm / Android / iOS の OpenGL ES 版での確認、アトラスが溢れたときの扱い
(今は空にして組み立て直すだけ)、core の `rasterDensity` を描く倍率に合わせて角丸・画像も高解像度にすること。

## ビルド

通常のプラグインと同じく `krkrz_plugin()` で作る。単体でも、本体と一緒でもビルドできる。kzpocket は
`add_subdirectory` で取り込み、QuickJS-NG・PocketJS ゲスト・Rust アーカイブもそちらで作る。

PocketJS の C SDK は kzpocket が用意する (bun と cargo があればソースから作り、無ければ作成済みを取る。
`KZPOCKET_SDK_SOURCE`)。PocketJS は文字計測の口 (`pocket_runtime_set_text_provider`) を足した fork
([wamsoft/pocketjs](https://github.com/wamsoft/pocketjs) の `krkrz-text-provider`) を使い、その版は kzpocket が決める。

- `KRKRPOCKET_SDK_DIR`: 手元にある SDK を使うときだけ、その場所を渡す
- `KRKRPOCKET_KZPOCKET_DIR`: kzpocket の場所 (既定は submodule `external/kzpocket`)
- **本体と一緒にビルドするとき**: 本体の入力画面 (`-userconf` / `-about` / `PocketDialog`) も kzpocket を使う。
  プラグインが先に取り込まれるので、このプラグインの kzpocket が両方に使われる。本体の `external/kzpocket` と
  同じ版にそろえること (`kzpocket_dialog` の無い古い版だと、警告が出て本体の入力画面が無効になる)

umbrella の `TVP_PLUGINS` にはまだ入れていない。

## 確認結果 (Windows x64 / SDL3 ビルド)

| 項目 | 結果 |
|---|---|
| hello サンプルの表示・フォーカス移動・決定・マウス押下・TJS との往復 | OK |
| 日本語サンプル: 表示、折り返し、禁則、TJS から送った日本語の表示 | OK |
| 1 tick の平均時間 (640x360, damage 矩形のみ再描画) | hello 0.71 ms / 日本語 0.86 ms |

全画面を毎回描き直すと 6〜21 ms かかった。damage 矩形だけを描き直し、シェイピング結果とグリフ画像を
キャッシュして上の値になった。

## 家庭用ゲーム機向けビルドの見通し

- PocketJS の Rust アーカイブは no_std / panic=abort で、外部に要求するのはホストフック 6 個だけ。OS への依存は無い
- アーカイブは C ライブラリの名前 (`memcpy` / `strlen` / `wcslen` / `sin` など) を弱シンボルで持っている。
  本体へ静的に組み込むと本体全体がこちらを使ってしまい、特に `wcslen` は wchar_t = 4 byte 前提なので、
  wchar_t が 2 byte の機種では本体の文字列の長さがすべて狂う (該当する家庭用機でログが途中で切れ、起動時に例外になった)。
  MSVC 以外では kzpocket の `CMakeLists.txt` が objcopy の `--localize-symbols` でこれらの名前をアーカイブの中に閉じ込める
- aarch64 (PIC) と x86_64 (ハードフロート、PIC) のカスタムターゲット JSON を用意し、nightly の
  `-Zbuild-std=core,alloc` でアーカイブを作れた。**文字拡張を入れたアーカイブもこの 2 種でビルドできた**
- QuickJS-NG と C ゲストを含めた最小起動プログラム (60 tick 回す) が、各機種の SDK でリンクまで通った
- プラグイン本体も家庭用ゲーム機の本体へ静的プラグインとして組み込めるようにしてある
  (メモリ確保は `aligned_alloc`、C++ 規格は親の指定に従う、QuickJS-NG の `cutils.h` に家庭用機向けの分岐を 1 か所追加)
- **家庭用ゲーム機 A の実機で動作を確認** (2026-12-10): 日本語の表示・折り返し・禁則、パッド操作、TJS との往復。
  1 tick 平均 3.7 ms
- **家庭用ゲーム機 B の実機で動作を確認** (2026-12-10、上の名前の閉じ込めを入れてから): 日本語サンプルを自動操作で動かし、
  TJS との往復を確認。1 tick 平均 1.1 ms
- さらにもう 1 機種は未確認 (本体の OpenGL の初期化がこのプラグインと関係なく失敗したため。Vulkan 版の本体で確認する予定)
- GPU 版は、本体が 2D メッシュ描画 (`TVP_HAS_GPU_MESH2D_API`) を持たないときは使わない (描画部自体は kzpocket に入っている)
- 気になる点:
  - 既製の `aarch64-unknown-none` の core は非 PIC なので使えない (build-std が要る = nightly 固定)
  - ポインタ認証 (PAC) を有効にする機種では C 側だけ有効で Rust 側は無効のまま (リンクは通る)
  - QuickJS はスタックを多めに使うので、UI を回すスレッドのスタックサイズに注意

## 残っている課題

- TEXT_RUN_XF (回転・拡縮された文字) は CPU 版では変換を無視して描いている (GPU 版は変換して描く)
- フォントスロット → サイズ対応は PocketJS 既定の 12/14/16/18/20/24/36px 固定。アプリ定義スロットは 16px 扱い
- 行の高さ・ベースライン位置は焼き込みアトラスに合わせた近似 (`px × 1.25`)
- サロゲートペアの文字 (例: 𠮷) は既定フォントに無いと代替表示になる。フォールバック連鎖の指定で対応する想定
- PocketJS 側への追加 (`pocket_runtime_set_text_provider`) は upstream に無いので、当面は fork
  ([wamsoft/pocketjs](https://github.com/wamsoft/pocketjs) の `krkrz-text-provider`) で持つ。upstream の更新を
  取り込むときはこのブランチを rebase する。ABI が固まったら upstream への提案を検討する
- 入力: 文字入力 (IME)、スクロール、ゲームパッドのアナログ軸は未対応
- 解像度: rasterDensity 1 固定。CPU 版は高 DPI では倍率を上げて描き直す必要がある (GPU 版は文字だけ描く倍率で描く)
