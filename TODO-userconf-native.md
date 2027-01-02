# 本体の設定画面 (-userconf) を PocketJS にする (計画)

本体の `-userconf` (エンジン設定) と SDL 版の `-about` の画面を、ブラウザ (appserve) から
[kzpocket](https://github.com/wamsoft/kzpocket) + PocketJS へ入れ替える計画。
今の作りは [src/core/doc/UserConfig.md](src/core/doc/UserConfig.md)、標準ツール側の同じ作業は
[tools-native.md](doc/history/tools-native.md)、索引は [TODO.md](TODO.md)。

**状態 (2026-12-22): 段階 5 まで済み。残りは段階 6 (家庭用機)。**

## 1. 目標

- **ブラウザも Elements も使わない**。`KRKRZ_USE_ELEMENTS=OFF` でも動く
- 画面は全機種で 1 つ。WINVER / SDL、Windows の x64 / x86、家庭用機で同じもの
- **bun と Rust が無くても本体をビルドできる** (作成済みライブラリを使う)。家庭用機も扱う開発環境では、同じ設定のまま自前でビルドできる
- 変えないもの: 起動オプション `-userconf`、`.cfu` の書式と «変えた項目だけ書く» 規則、項目の説明の仕組み (optiondesc)
- 対象外: `-replweb` / `-webui` (appserve とは別の仕組み)

## 2. 調べて分かったこと (2026-12-22)

| 項目 | 結果 |
|---|---|
| Windows x86 | **動く**。PocketJS の C SDK を `i686-pc-windows-msvc` で作り、kzpocket の `PocketView` でサンプル 3 画面を 180 tick 動かした。描画は x64 と画素単位で一致し、ボタン操作と JSON の受け渡しも同じ (文字は仮の計測で、描画なし)。|
| Windows arm64 | 未確認 |
| 家庭用機 | krkrpocket の試作が 2 機種の実機で動作済み。1 機種はビルドまで |
| ライブラリの大きさ | Rust のアーカイブは 1 環境 3.7〜9 MB (no_std) |
| exe の増加 | 約 2 MB + `.pkb` の見込み。上の確認用 exe (QuickJS-NG・kzpocket 込み、CRT は DLL) が x64 1.95 MB / x86 1.55 MB。本体は SDL と glyphware をもう持っている |
| 設定項目 | 本体の `user: true` は 47 項目で、**すべて選択式**。文字の入力欄が要るのは、プラグインが文字列の項目を足した場合だけ |

x86 のこの確認は nightly の `-Zbuild-std` で作ったライブラリによる。その後の結果は §3。

## 3. ライブラリの用意のしかた (kzpocket 側)

bun と Rust が要るのは **PocketJS の C SDK (Rust のアーカイブ + ヘッダー + C ゲスト) だけ**。
これを «自前ビルド» と «作成済み» のどちらでも用意できるようにする。
kzpocket 本体と QuickJS-NG は C / C++ なので、どちらの場合も利用側でソースからビルドする
(作成済みにすると、コンパイラの版・MSVC ランタイム・Debug / Release の組み合わせごとに要るため)。

| 使う場面 | 用意のしかた |
|---|---|
| 作成済みの無い環境 (Android・iOS・Web・家庭用機)、PocketJS を直しているとき | **自前ビルド**。全機種を同じ PocketJS の版から作る |
| デスクトップのビルド全般 (公式リリース、bun / Rust の無い環境を含む) | **作成済み**。kzpocket の GitHub Releases から取り、SHA-256 で照合する |

- **作り方は 1 つ**。Releases に置くものも自前のものも、同じスクリプトで作る。出来上がりのフォルダ構成も同じで、使う側は区別しない
- 切り替えは CMake の変数 `KZPOCKET_SDK_SOURCE`

| 値 | 動き |
|---|---|
| `AUTO` (既定) | 作成済みがあればそれを取り、無い環境や取れないときは自前ビルド。作り方の変数を渡したときと、手元の PocketJS が求める版と違うときも自前ビルド |
| `BUILD` | 必ず自前ビルド。作れなければ止める |
| `PREBUILT` | 必ず作成済み。取れない・照合が合わなければ止める。公式リリースはこれに固定し、ビルドした PC によって中身が変わらないようにする |

- `KZPOCKET_SDK_DIR` を渡したときは、どの値でもそれを優先する (ネットワークの無い環境、移植側が作ったもの)
- SDK の `sdk-manifest.json` にある PocketJS の版と環境を、kzpocket が求めるものと照合する。違えば作り直すか止める。
  自前と作成済みで版がずれるのを防ぐ
- 自前で作った SDK は、版・環境・Rust の版・引数ごとに共通の置き場 (`~/.cache/kzpocket/sdk`、`KZPOCKET_SDK_CACHE_DIR` で変更) へ残して使い回す。プリセットごとに作り直さない
- 作成済みの一覧 (環境 → URL と SHA-256) は kzpocket に置く。kzpocket の版を決めれば SDK の版も決まる。SDK そのものはコミットしない

| 環境 | 自前ビルド | 作成済み (Releases) |
|---|---|---|
| Windows x64 / **x86** / arm64 | ○ | ○ |
| Linux x64 / arm64 | ○ | ○ |
| macOS arm64 / x64 | ○ | ○ (最低対応版を本体と合わせる) |
| Android arm64 / x86_64 | ○ | ○ (Android で設定画面を出すかは §6) |
| 家庭用機 | ○ 環境の定義とツールチェーンは移植側が持ち、同じスクリプトへ外から渡す | **公開しない** |

`.pkb` と `pocket_profile.h` は使う側のリポジトリへコミットする。画面を直さない限り、作り直す必要は無い。

### kzpocket 側の進み具合

- [x] SDK を作る処理を独立したスクリプトに (`tools/build_sdk.cmake`)。CMake からも手作業からも同じ作り方。
  環境の定義 (`KZPOCKET_SDK_TRIPLE` に triple か `.json`)・`_TOOLCHAIN`・`_CARGO_ARGS`・`_RUSTFLAGS`・`_ENV` を外から渡せる
- [x] Windows x86 と arm64 の判定
- [x] `AUTO` / `BUILD` / `PREBUILT` の切り替え、版の照合、共通の置き場
- [x] Releases への SDK の公開、SHA-256 の一覧、使用許諾の同梱
- [ ] SDL を使わない組み込みでも使える 1 行の文字の欄 (`LineEdit` に IME の口)。急がない

使う版は kzpocket `46faa5d` (2.7.0 はこの版で固定)。x86 の QuickJS が起動に失敗する不具合の修正が入った `e222a28` より前は使わない。

確かめたこと:

| 環境 | 結果 |
|---|---|
| Windows x64 / x86、Linux x64 | 動かして画面が一致 (kzpocket 側の確認) |
| Windows x86 | 固定した版の Rust で SDK を作れる (nightly は要らない) |
| Windows arm64 | コンパイルまで (kzpocket 側の確認) |
| 家庭用機向けの 2 つの定義 (`.json` + nightly + `-Zbuild-std`) | 新しいスクリプトで SDK を作れた (各 約 30 秒、3.8 MB)。この SDK でのリンクと実機は未確認 |
| macOS、Linux 上での SDK のビルド、x86 の GPU 版描画 | 未確認 |

使う側に残ること:

- 標準ツール: `cmake/KrtGui.cmake` が bun / cargo と SDK の場所を独自に確かめている。kzpocket の版を上げるときに外さないと、
  `PREBUILT` と共通の置き場が使えない。それまでは `cmake/KrkrzTools.cmake` が、PocketJS の版が同じときだけ本体の SDK を
  `KZPOCKET_SDK_DIR` で渡す
- 移植側: nightly は日付つきの版で固定する

## 4. 本体側の作り

```
common/base/UserConfigModel     項目の一覧・今の値・検査・.cfu の読み書き (今の UserConfigWeb.cpp から切り出す。画面を知らない)
external/kzpocket/dialog_ui/    画面 (TSX) と、コミットする .pkb・pocket_profile.h。設定と «バージョン情報» と PocketDialog で 1 つ
common/base/PocketScreen        PocketView の持ち主。状態の JSON を送り、操作を受け取る。文字は本体の glyphware
窓の口 (小さな抽象)               窓を開く・入力を渡す・RGBA の画面 1 枚を出す・閉じる
  sdl3/                         SDL の窓 (SDL 版と家庭用機)
  win32/                        Win32 の窓 + GDI で転送 (WINVER。D3D11 も SDL も使わない)
```

- 描画は **CPU 版だけ**を使う。設定画面には十分で、`-userconf` はゲームの描画デバイスを作る前に動くため
- 操作はマウス・タッチ・キーボード・パッド。**パッドだけで最後まで操作できること**
- kzpocket は `external/` の submodule。krkrpocket プラグインや静的リンクの構成と、CMake のターゲットが二重にならないようにする
- 文字: 設定画面は `TVPSystemInit()` より前に動くが、**この時点でも本体のフォント機構を使える** (SDL / WINVER の x64 で確認)。
  `TVPInializeFontRasterizers()` を呼んでから `TVPFontAcquireFace("Yu Gothic UI")` のように名前で字体を取れる。
  WINVER も GDI 経由で取れるので、フォントを探す処理を足す必要は無い。用意にかかる時間は SDL 約 0.3 秒、WINVER はほぼ 0
- SDL 版 (Windows) は `.ttc` の何番目の書体かを持たないので、`Yu Gothic UI` で `Yu Gothic`、`Meiryo UI` で `Meiryo` が開く
  (`generic/environ/SystemFontList.cpp`)。設定画面の表示には困らないが、本体の不具合として別に直す
- `KRKRZ_USERCONF_WEB` を `KRKRZ_USERCONF` に替える。`-userconfbrowser` は無くなるので、移行メモに書く
- 確認用に、窓を出さずに画像を書き出す `-userconfsnapshot=<path>` を用意する (今の `-userconfbrowser=none` + API の代わり)

## 5. 進め方

| 段階 | 内容 | 終わりの条件 |
|---|---|---|
| 0. ライブラリの両対応 (kzpocket) | §3 の «進み具合» (文字の欄を除く) | 同じ版の SDK を `BUILD` と `PREBUILT` の両方で用意でき、Windows x64 / x86 と Linux でビルドが通る。`PREBUILT` は bun と Rust の無い環境で通る。家庭用機は外から定義を渡して作れる |
| ✅ 1. 切り出し (core `02952dbb`) | `UserConfigModel` を分ける。画面はブラウザのまま | 同じ操作で `.cfu` がバイト単位で一致 |
| ✅ 2. SDL 版 (Windows x64 / x86 は完了。Linux は sniper でビルドし、Steam Deck で窓の表示、コンテナで保存まで確認。macOS は x64 で確認) | 画面 (TSX)、`PocketScreen`、SDL の窓。Windows・Linux・macOS | マウスだけ・キーだけ・パッドだけで変更して保存できる。`.cfu` が段階 1 と一致。4 言語と表示倍率 100 / 150 / 200% で崩れない |
| ✅ 3. WINVER (x64 / x86) | Win32 の窓。x64 と x86 | 段階 2 と同じ画面・同じ `.cfu` |
| ✅ 4. `-about` (Windows x64 / x86 は両変種とも完了。Linux は Steam Deck で表示を確認。macOS は x64 で確認) | バージョン情報を同じ見た目の画面へ (`AboutScreen`)。WINVER もそろえる | 版・ライセンス・環境情報が今と同じ。コピーできる |
| ✅ 5. 片付け | appserve の submodule、`userconf_web/`、使われていない `IDD_CONFIG_DIALOG` を外す。文書 (日英) とライセンスの一覧を直す | 本体に appserve への参照が無い |
| 6. 家庭用機 | §6 の «開き方» を決めてから | 実機でパッドだけで変更・保存し、次の起動で効く |

段階 2・3 の作りと確認した範囲は core の `doc/UserConfig.md`。確認の状況:

- [x] PocketJS の SDK と accesskit (読み上げ) を同じ exe にリンクできる (kzpocket `00a05a5`)
- [x] Windows x86、Linux のビルド
- [x] bun / cargo が無い環境で、作成済みの SDK を取ってビルドできる (kzpocket `594062d`、Linux のコンテナで確認)
- [x] macOS (x64 は動作まで、arm64 はビルドまで)
- [x] ブラウザ版は代わりとしても残さない (2026-12-22 決定)
- [x] Steam Deck のゲームモードで、本体のパッドだけで変更して保存できる
- [x] kzpocket を入れないビルド: `-userconf` は無し、`-about` は簡易版 (WINVER = Win32 のダイアログ、SDL = 標準エラー出力)
- [ ] WINVER の実際のパッド、タッチ、文字の入力欄

段階 5 までで一度区切れる。

## 6. 決めること

- [x] release との順番: **この入れ替えが終わってから release を出す** (標準ツールとそろえるため。2026-12-22 決定)
- [x] Android / iOS / Web: **`-userconf` の画面は入れない。`-about` 相当は外枠のメニューか、ゲーム側のシステム画面で出す** (2026-12-22 の方針)。
      中身は `System.getAboutString()` / `System.getLicenseList()` / `System.getLicenseText()` で取れる。
      Android は krkrz_android のサイドメニューに設定とライセンス表示がすでにある。iOS / Web の外枠にはメニューが無い
- [ ] 家庭用機での開き方。起動オプションを付けられない製品版では、スクリプトから開く口 (例: `System` のメソッド) が要る
- [ ] 家庭用機で見せる項目。描画方式などデスクトップ向けの項目は隠す必要がある
- [ ] 読み上げ。ブラウザでは読めるが、PocketJS には今その口が無い。無くしてよいか
- [x] WINVER の `-about` も**そろえる** (2026-12-22 決定)

## 7. 心配な点

- PocketJS は ABI が固まっておらず、文字計測の口を足した fork を使っている。版は hash で固定し、上げるときは画面を確認し直す
- 自前ビルドも作成済みも、最初の configure でネットワークが要る (本体はすでに SDL3 などで `FetchContent` を使っている)。
  つながらない環境は `KZPOCKET_SDK_DIR` で渡す
- `AUTO` は環境によって用意のしかたが変わる。版の照合で中身の違いを防ぎ、どちらを使ったかを configure のログに出す
- MSVC 以外では、アーカイブが持つ C ライブラリ名を閉じ込める処理が要る (kzpocket に実装済み)。本体へ直接リンクするので、
  機種ごとに効いているかを確かめる
