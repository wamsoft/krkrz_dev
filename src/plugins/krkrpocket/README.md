# krkrpocket (研究用の試作)

[PocketJS](https://github.com/pocket-nexus/pocketjs) (TSX/Solid + Tailwind 風クラスで書いた UI を
QuickJS + Rust コアで動かす組み込み向け UI 実行系) を、吉里吉里Z のレイヤに描くプラグインの試作。
Elements と同じく「画面は UI 側のデータで完結し、吉里吉里は表示とつなぎだけ」の方向性を検証する。

**状態: 研究課題。製品に使える段階ではない。** PocketJS は v0.17 で ABI がまだ固まっておらず、
文字まわりは PocketJS 本体への追加 (下記パッチ) が前提になっている。

## 何ができるか

- `.pkb` (PocketJS のバンドル) を読み、640x360 の UI をレイヤに描く
- ボタン入力 (十字・決定・取消) とマウスで操作できる
- TJS と JSON 1 行単位で双方向にやりとりできる (UI 側は `connectOverlay`)
- **日本語を表示できる**: 文字の計測・折り返し・描画を吉里吉里Z のフォント機構
  (glyphware: HarfBuzz シェイピング + フォールバック連鎖) に任せる。使う文字を事前に列挙する必要はない
  - 日本語の折り返しに対応 (漢字かなは文字単位、英単語は空白で区切る)
  - 簡易な禁則に対応 (句読点・閉じ括弧・小書き仮名を行頭に、開き括弧を行末に置かない)
  - カラー絵文字 (BGRA グリフ) も描ける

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

## 構成

| 場所 | 中身 |
|---|---|
| `main.cpp` | `PocketUI` クラス。ホストフック、表示出力、入力、TJS とのチャネル (service op 30/31/32)、自前レンダラー |
| `PocketText.*` | 文字の計測・折り返し・描画 (glyphware 経由)。シェイピング結果とグリフ画像をキャッシュする |
| `pocket_text_provider.h` | PocketJS アーカイブに足した C 関数 `pocket_runtime_set_text_provider` の宣言 |
| `pocketjs-patch/` | PocketJS 側への追加 (`engine/runtime` と `programs/sdk/archive`、計 116 行)。基点は upstream `bbe698f` |
| `host/pocket.host.json` | 吉里吉里を PocketJS の「ホスト」として宣言する契約。`host/export/` はそこから生成した C ヘッダ |
| `sample/hello`, `sample/nihongo` | UI のサンプル。`bun <pocketjs>/tools/pocket.ts compile` で `.pkb` を作る |
| `external/quickjs-ng/` | QuickJS-NG 0.16.2 (MIT) |
| `testdata/` | 起動確認用の `startup.tjs` (`-pkb=nihongo.pkb` でサンプルを切り替える) |

### 描画の流れ

1. PocketJS の Rust コアがレイアウトし、描画命令列 (DrawList) を出す
2. 文字は計測器を入れてあるので、焼き込みアトラスの GLYPH_RUN ではなく **TEXT_RUN** (UTF-8 の文字列そのもの) として出てくる
3. 自前レンダラーが damage 矩形ごとに命令列を再生する。TEXT_RUN は glyphware で描き、
   それ以外 (矩形・角丸・グラデーション・画像) は SDK のソフトウェアラスタ (`pocket_raster_draw_op`) に任せる
4. 書き換わった矩形だけをレイヤへ写して `Layer.update` する

## ビルド

PocketJS の C SDK が別途要る (PocketJS を `krkrz_dev` と同じ階層に置く前提)。

```bash
cd ../pocketjs
git apply ../krkrz_dev/src/plugins/krkrpocket/pocketjs-patch/0001-text-provider.patch
bun install
bun tools/pocket.ts sdk build --triple x86_64-pc-windows-msvc --toolchain 1.98.1 \
    --out .pocket-build/validation/sdk/win64-text
```

プラグイン本体は通常のプラグインと同じく `krkrz_plugin()` で作る (`KRKRPOCKET_SDK_DIR` で SDK の場所を変えられる)。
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

- PocketJS の Rust アーカイブは no_std / panic=abort で、外部に要求するのはホストフック 6 個だけ
  (memcpy 等は弱シンボル)。OS への依存は無い
- aarch64 (PIC) と x86_64 (ハードフロート、PIC) のカスタムターゲット JSON を用意し、nightly の
  `-Zbuild-std=core,alloc` でアーカイブを作れた。**文字拡張を入れたアーカイブもこの 2 種でビルドできた**
- QuickJS-NG と C ゲストを含めた最小起動プログラム (60 tick 回す) が、各機種の SDK でリンクまで通った
- プラグイン本体も家庭用ゲーム機の本体へ静的プラグインとして組み込めるようにしてある
  (メモリ確保は `aligned_alloc`、C++ 規格は親の指定に従う、QuickJS-NG の `cutils.h` に PS5 用の分岐を 1 か所追加)
- **Switch の実機で動作を確認** (2026-12-10): 日本語の表示・折り返し・禁則、パッド操作、TJS との往復。
  1 tick 平均 3.7 ms。PS5 / Switch 2 は本体ごとのビルド・リンクまで (実機実行は未確認)
- 気になる点:
  - 既製の `aarch64-unknown-none` の core は非 PIC なので使えない (build-std が要る = nightly 固定)
  - ポインタ認証 (PAC) を有効にする機種では C 側だけ有効で Rust 側は無効のまま (リンクは通る)
  - QuickJS はスタックを多めに使うので、UI を回すスレッドのスタックサイズに注意

## 残っている課題

- 透過 UI (ゲーム画面に重ねる): 今は消去色が不透明の黒。前乗算アルファの扱いを決める
- TEXT_RUN_XF (回転・拡縮された文字) は変換を無視して描いている
- フォントスロット → サイズ対応は PocketJS 既定の 12/14/16/18/20/24/36px 固定。アプリ定義スロットは 16px 扱い
- 行の高さ・ベースライン位置は焼き込みアトラスに合わせた近似 (`px × 1.25`)
- サロゲートペアの文字 (例: 𠮷) は既定フォントに無いと代替表示になる。フォールバック連鎖の指定で対応する想定
- PocketJS 側への追加 (`pocket_runtime_set_text_provider`) は upstream に無い。取り込みを提案するか、
  PocketJS を fork して持つかを決める
- 入力: 文字入力 (IME)、スクロール、ゲームパッドのアナログ軸は未対応
- 解像度: rasterDensity 1 固定。高 DPI では倍率を上げて描き直す必要がある
