# 本体の設定画面 (-userconf) を PocketJS にする (計画)

本体の `-userconf` (エンジン設定) と SDL 版の `-about` の画面を、ブラウザ (appserve) から
[kzpocket](https://github.com/wamsoft/kzpocket) + PocketJS へ入れ替える計画。
今の作りは [src/core/doc/UserConfig.md](src/core/doc/UserConfig.md)、標準ツール側の同じ作業は
[TODO-tools-native.md](TODO-tools-native.md)、索引は [TODO.md](TODO.md)。

**状態 (2026-12-22): 計画のみ。未着手。** 最初に kzpocket 側で «作成済みライブラリの配布» (段階 0) を行い、本体側はその後。

## 1. 目標

- **ブラウザも Elements も使わない**。`KRKRZ_USE_ELEMENTS=OFF` でも動く
- 画面は全機種で 1 つ。WINVER / SDL、Windows の x64 / x86、家庭用機で同じもの
- **本体をビルドする人に bun と Rust を求めない**
- 変えないもの: 起動オプション `-userconf`、`.cfu` の書式と «変えた項目だけ書く» 規則、項目の説明の仕組み (optiondesc)
- 対象外: `-replweb` / `-webui` (appserve とは別の仕組み)

## 2. 調べて分かったこと (2026-12-22)

| 項目 | 結果 |
|---|---|
| Windows x86 | **動く**。PocketJS の C SDK を `i686-pc-windows-msvc` で作り、kzpocket の `PocketView` でサンプル 3 画面を 180 tick 動かした。描画は x64 と画素単位で一致し、ボタン操作と JSON の受け渡しも同じ (文字は仮の計測で、描画なし)。今 x86 で使えないのは `kzpocket/cmake/PocketSdk.cmake` が 64bit だけを通すため |
| Windows arm64 | 未確認 |
| 家庭用機 | krkrpocket の試作が 2 機種の実機で動作済み。1 機種はビルドまで |
| ライブラリの大きさ | Rust のアーカイブは 1 環境 3.7〜9 MB (no_std) |
| exe の増加 | 約 2 MB + `.pkb` の見込み。上の確認用 exe (QuickJS-NG・kzpocket 込み、CRT は DLL) が x64 1.95 MB / x86 1.55 MB。本体は SDL と glyphware をもう持っている |
| 設定項目 | 本体の `user: true` は 47 項目で、**すべて選択式**。文字の入力欄が要るのは、プラグインが文字列の項目を足した場合だけ |

x86 の確認は nightly の `-Zbuild-std` で作ったライブラリによる。配布用は固定した版の Rust で作り直して確かめる。

## 3. 作成済みライブラリの配り方 (kzpocket 側)

配るのは **PocketJS の C SDK (Rust のアーカイブ + ヘッダー + C ゲスト) だけ**にする。
kzpocket 本体と QuickJS-NG は C / C++ なので、これまでどおり利用側でソースからビルドする。

- C++ のライブラリまで作成済みにすると、コンパイラの版、MSVC ランタイム (本体は DLL、ツールは静的)、Debug / Release の
  組み合わせごとに要る。bun と Rust が要るのはアーカイブだけなので、そこだけ配れば目的を満たす
- 置き場所は kzpocket の GitHub Releases。環境ごとに 1 つの圧縮ファイル
- kzpocket に «環境 → URL と SHA-256» の一覧を置き、configure のときに取って照合する。kzpocket の版を決めれば SDK の版も決まる
- 探す順: `KZPOCKET_SDK_DIR` → 取得済み → Releases から取得 → (明示したときだけ) 手元で作る。
  取れないときは、手で取る URL と `KZPOCKET_SDK_DIR` の案内を出して止める
- リポジトリに直接コミットする形は、版を上げるたびに履歴が数十 MB ずつ増えるので採らない

| 環境 | 配布 |
|---|---|
| Windows x64 / **x86** / arm64 | Releases |
| Linux x64 / arm64 | Releases |
| macOS arm64 / x64 | Releases (最低対応版を本体と合わせる) |
| Android arm64 / x86_64 | Releases (Android で設定画面を出すかは §6) |
| 家庭用機 | **公開の配布物に入れない**。各機種の移植側が作って持ち、`KZPOCKET_SDK_DIR` で渡す |

`.pkb` と `pocket_profile.h` は使う側のリポジトリへコミットする。画面を直す人だけが bun を使う。

### kzpocket 側へ頼むこと

1. `PocketSdk.cmake` の判定に Windows x86 と arm64 を足す
2. Releases への SDK の作成と公開 (手順のスクリプトか GitHub Actions)、環境ごとの使用許諾の一覧 (`rust_licenses.py` の出力) の同梱
3. SHA-256 付きの一覧と、configure での取得・照合
4. SDL を使わない組み込みでも使える 1 行の文字の欄 (`LineEdit` は窓に依らないので、IME の口だけ)。急がない

標準ツールも同じ仕組みを使える。ツールの x86 版を画面付きにでき、bun と Rust も要らなくなる。

## 4. 本体側の作り

```
common/base/UserConfigModel     項目の一覧・今の値・検査・.cfu の読み書き (今の UserConfigWeb.cpp から切り出す。画面を知らない)
common/base/userconf_ui/        画面 (TSX) と、コミットする .pkb・pocket_profile.h。設定と «バージョン情報» で 1 つ
common/base/PocketScreen        PocketView の持ち主。状態の JSON を送り、操作を受け取る。文字は本体の glyphware
窓の口 (小さな抽象)               窓を開く・入力を渡す・RGBA の画面 1 枚を出す・閉じる
  sdl3/                         SDL の窓 (SDL 版と家庭用機)
  win32/                        Win32 の窓 + GDI で転送 (WINVER。D3D11 も SDL も使わない)
```

- 描画は **CPU 版だけ**を使う。設定画面には十分で、`-userconf` はゲームの描画デバイスを作る前に動くため
- 操作はマウス・タッチ・キーボード・パッド。**パッドだけで最後まで操作できること**
- kzpocket は `external/` の submodule。krkrpocket プラグインや静的リンクの構成と、CMake のターゲットが二重にならないようにする
- 文字: 設定画面は `TVPSystemInit()` より前に動く。**この時点で glyphware とフォントが使えるかを最初に確かめる**。
  特に WINVER は OS のフォントの登録が無い (`TVPRegisterSystemFontsLazily` が空) ので、日本語のフォントを探す処理が要る
- `KRKRZ_USERCONF_WEB` を `KRKRZ_USERCONF` に替える。`-userconfbrowser` は無くなるので、移行メモに書く
- 確認用に、窓を出さずに画像を書き出す `-userconfsnapshot=<path>` を用意する (今の `-userconfbrowser=none` + API の代わり)

## 5. 進め方

| 段階 | 内容 | 終わりの条件 |
|---|---|---|
| 0. ライブラリの配布 (kzpocket) | §3 の 1〜3 | bun と Rust の無い環境で、Windows x64 / x86 と Linux の kzpocket がビルドできる |
| 1. 切り出し | `UserConfigModel` を分ける。画面はブラウザのまま | 同じ操作で `.cfu` がバイト単位で一致 |
| 2. SDL 版 | 画面 (TSX)、`PocketScreen`、SDL の窓。Windows・Linux・macOS | マウスだけ・キーだけ・パッドだけで変更して保存できる。`.cfu` が段階 1 と一致。4 言語と表示倍率 100 / 150 / 200% で崩れない |
| 3. WINVER | Win32 の窓。x64 と x86 | 段階 2 と同じ画面・同じ `.cfu` |
| 4. `-about` | SDL 版のバージョン情報を同じ画面へ | 版・ライセンス・環境情報が今と同じ。コピーできる |
| 5. 片付け | appserve の submodule、`userconf_web/`、使われていない `IDD_CONFIG_DIALOG` を外す。文書 (日英) とライセンスの一覧を直す | 本体に appserve への参照が無い |
| 6. 家庭用機 | §6 の «開き方» を決めてから | 実機でパッドだけで変更・保存し、次の起動で効く |

段階 5 までで一度区切れる。各段階で前の画面が残っているので、途中で release を出しても困らない。

## 6. 決めること

- [ ] **release との順番**。段階 0 が別リポジトリの作業なので、待たずに release を出し、この作業は次の版に入れるのが安全
- [ ] 家庭用機・モバイルでの開き方。起動オプションを付けられない製品版では、スクリプトから開く口 (例: `System` のメソッド) が要る
- [ ] 家庭用機で見せる項目。描画方式などデスクトップ向けの項目は隠す必要がある
- [ ] 読み上げ。ブラウザでは読めるが、PocketJS には今その口が無い。無くしてよいか
- [ ] WINVER の `-about` (今は Win32 のダイアログ) もそろえるか

## 7. 心配な点

- PocketJS は ABI が固まっておらず、文字計測の口を足した fork を使っている。版は hash で固定し、上げるときは画面を確認し直す
- configure でネットワークが要るようになる (本体はすでに SDL3 などで `FetchContent` を使っている)。
  つながらない環境は `KZPOCKET_SDK_DIR` で渡す
- MSVC 以外では、アーカイブが持つ C ライブラリ名を閉じ込める処理が要る (kzpocket に実装済み)。本体へ直接リンクするので、
  機種ごとに効いているかを確かめる
