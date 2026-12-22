# 標準ツールの画面をネイティブにする (計画)

標準ツール (`src/tools/krkrz_tools`) の画面を、ブラウザ ([appserve](https://github.com/wamsoft/appserve)) から
SDL3 + PocketJS ([kzpocket](https://github.com/wamsoft/kzpocket) の `kzpocket_sdl`) へ入れ替える計画。
ツール自体の仕様と進捗は [TODO-tools.md](TODO-tools.md)、索引は [TODO.md](TODO.md)。

**状態 (2026-12-22): 段階 0〜3 と 5 は完了。段階 4 は、Windows・macOS (Intel)・Linux の実機確認、配布の設定、krkrz_dev の
submodule の版上げまで。残りは macOS の配布の形 (`.app` 化と署名) だけ。**
krkrz_tools のコミット: 段階 2 まで `0714ccc`、段階 3 は `d1b37c9`、段階 4 は `2788690`、段階 5 は `4986d9e`。

## 1. 変えるもの・変えないもの

| 変える | 変えない |
|---|---|
| 画面 (`tools/*/web`・`web/common`) | 処理ライブラリ (`libs/` の sig / xp3 / loop / audio / tlg / image / release) |
| 画面とのやりとり (`/api/*` の HTTP → 状態と操作の JSON) | コマンドライン (`--cli`、オプション、出力、終了コード) |
| 共通の枠 `libs/app` の GUI 側 | exe の名前と «1 ツール = exe 1 本» |

対象外: 本体の `-userconf` ([TODO-userconf-native.md](TODO-userconf-native.md) で別に入れ替え済み) と `-replweb` / `-webui`。ツールではなく本体の機能なので、この計画では触らない。

## 2. 現状 (2026-12-22、krkrz_tools `703b0c8`)

| ツール | 画面の内容 | 画面 (app.js の行数) | 移植で要るもの |
|---|---|---|---|
| `krkrcheck` | フォルダを選んで検証、結果の表 | 87 | 表、進捗、結果のコピー。**エンドユーザに配る** |
| `krkrsign` | 3 タブ (鍵の生成 / 署名 / 確認) | 121 | 文字の欄、選択、ファイルの一覧、鍵の表示とコピー |
| `krkrxp3` | 2 タブ (作成 / 中身を見る) | 167 | 拡張子ごとに扱いを選ぶ表、**長い一覧** (アーカイブ内のファイル数だけ行がある) |
| `krkraudio` | ファイルの一覧 + 3 タブ | 126 | 表、選択、チェック、文字の欄 |
| `krkrimg` | ファイルの一覧 + 変換の設定 | 102 | 同上 |
| `krkrrelease` | 1 枚の長い設定画面 (Windows 専用) | 163 | 縦のスクロール、文字の欄が多い、**複数行の入力が 1 か所** (埋め込みオプション) |
| `krkrloop` | 波形、リンク / ラベルの編集、再生 | 951 (+ 再生 340) | 波形の描画、ドラッグ、**音の再生**、元に戻す |

- 6 本は «欄を埋めて実行し、進捗と結果を見る» 同じ形。`krkrloop` だけが別物。
- `libs/` で appserve に依存しているのは `libs/app` と、JSON だけを使う `libs/release`。`tools/filecheck` の
  結果出力も appserve の JSON を使う。それ以外の処理ライブラリは画面を知らない。
- 各ツールの API の処理は `main.cpp` に直接書かれている。画面から切り離す必要がある。
- ループ再生の計算は JavaScript 側 (`tools/loop/web/loop-core.js`) にだけある。WAV 書き出しも同じコードを使う。
- exe は 0.9〜3.4 MB (Windows x64)。

## 3. 作り方

### 3.1 全体の形

```
libs/*            処理 (今のまま)
tools/<名前>/     main.cpp (CLI と起動) + <名前>Screen (画面の状態と操作。SDL も PocketJS も知らない)
libs/app          CLI の枠、Progress、JobRunner、JSON、オプション解析 (appserve に依存しない)
libs/gui          窓・入力・メインループ・ダイアログ・配置・UI の層 (SDL3 と kzpocket_sdl を知るのはここだけ)
libs/gui/ui/      UI (TSX)。全ツールで 1 つ
```

- **UI は全ツールで 1 つにする**。C++ が «見出し・欄・選択・チェック・表・ボタン・進捗» の並びとして画面を
  記述し、UI はそれを描いて操作を返すだけにする。6 本が同じ形なので TSX を 7 本書かずに済み、`.pkb` のビルドも 1 回で
  済む。ツールを足すときも C++ だけで書ける。`krkrloop` は同じ部品で帯と右の一覧を作り、波形はアプリが直接描く。
  位置と大きさ、スクロール、文字の欄の編集もすべて C++ (`Gui.cpp`) が決め、TSX は届いた箱を描いて押された
  ボタンの id を返すだけにした。部品の種類を足すとき以外、TSX は触らない。
- 表は**見えている行だけ**を UI へ送る。PocketJS へは状態を毎回丸ごと送るため、xp3 の中身を全行送ると重い。
- 複数行の入力 (埋め込みオプション) は、**1 行ずつの欄の一覧**にした。Enter で次の行を足し、複数行の貼り付けもできる。コメント行も 1 行として残す。
  複数行の編集部品を待たずに済む。鍵と口パクの出力は表示とコピーだけなので編集部品は要らない。
- ファイル・フォルダは OS のダイアログ (`NativeDialogs`) と、窓への D&D で選ぶ。
- JSON は appserve の `Json` (外部依存なし) を `krt::Json` として `libs/app` に移して使い続ける。
  別のライブラリに替えると CLI の `--json` の出力 (キーの順・数値の書き方) が変わりうるため。

### 3.2 exe 1 本を保つ

`krkrcheck` は exe を改名し、同名の `.ini` を添えて配る (krkrz_windows が使っている)。画面のデータを隣に
置く形にすると、配布物の形が変わる。

- `.pkb` は exe に埋め込む。今の `SdlUiLayer` はファイルのパスしか受けないので、`libs/gui` の `UiLayer` が
  `PocketView` を直接組み立ててメモリから渡している。kzpocket に口ができたら `SdlUiLayer` に戻せる (§5)。
- フォントは同梱せず OS のものを使う。1 つも開けないと起動に失敗するので、OS ごとの候補を順に試し、
  すべて駄目なら CLI を案内して終わる。
- 大きさの見込み: 先行アプリの実測で、画面をネイティブにした exe は約 6 MB 増えた (2.1 → 8.3 MB)。
  7 本の合計で 40 MB 前後の増加を許容する。移した 6 本の実測は 7.1〜9.4 MB。大きすぎる場合の代案は «GUI を 1 本にまとめ、CLI は別の小さい exe» だが、
  exe の使い方が変わる。

### 3.3 CLI を壊さない

- exe は**コンソールサブシステムのまま**にする。GUI サブシステムにすると、cmd / PowerShell が終了を待たず、
  終了コードも普通には受け取れない。今と同じく、GUI で起動したときだけ自分のコンソールを隠す。
- `--cli` の経路では SDL を初期化しない。画面の無い CI やコンテナで今までどおり動くこと。
- appserve の起動オプション (`--port` / `--browser` / `--web-root` など) は無くなる。確認用に `--snapshot` と `--step` を足す。

### 3.4 ビルドの前提が増える

PocketJS の C SDK を作るのに **bun と Rust (cargo)** が要る。ツールは krkrz_dev の既定のビルドに入っているので、
何もしないと本体をビルドするだけの人にも必要になる。SDK が対応するのは **Windows は x64 だけ**で、
x86 / arm64 の Windows では作れない。x86 のプリセットは現在もツール込みでビルドされている。

`KRT_GUI` で切り替える:

| 値 | 動作 |
|---|---|
| `AUTO` (既定) | SDK があるか作れるなら画面付き。無理なら警告を出し、**CLI だけの exe** を作る |
| `ON` | 画面を作れなければ configure を失敗させる。**krkrz_windows と配布物のビルドはこれにする** (画面の無い `krkrcheck` を黙って配らないため) |
| `OFF` | CLI だけ |

- `AUTO` の判定 (SDK の有無、対応する環境か、bun と cargo があるか) は、kzpocket を `add_subdirectory` する**前に**
  こちらで行う。kzpocket (`83fe600` 以降) は SDK が無ければ configure 中に作り、作れないと `FATAL_ERROR` で止まる。
- UI のコンパイルは kzpocket の `tools/build_ui.sh`、使用許諾の収集は `tools/rust_licenses.py` を使う。
- `.pkb` と `pocket_profile.h` はコミットし、画面を直さない人は UI のコンパイルをしなくてよいようにする。
- 作成済みの SDK を配れば bun と Rust も不要になる (§5)。
- kzpocket・glyphware は `external/` の submodule、PocketJS は hash で固定する。kzpocket の ABI はまだ固まっていないので、
  版を上げるときは画面の確認とセットにする。

### 3.5 `krkrloop` の再生

- `loop-core.js` を C++ (`libs/loop`) へ移し、SDL の音声出力で鳴らす。元は本体の `WaveLoopManager::Decode` なので、
  本体と突き合わせて書く。
- **JS 版と C++ 版で同じ曲・同じ `.sli` を書き出し、サンプル単位で比べてから** JS 版を消す。
- C++ に移ると、WAV 書き出しを CLI からも使えるようになる。
- 波形・ラベル・リンクの線は `SDL_Renderer` で直接描く。

## 4. 進め方

| 状態 | 段階 | 内容 | 終わりの条件 |
|---|---|---|---|
| ✅ | 0. 基準の記録 | 全ツールの CLI の出力と終了コード、各 API の応答を記録するスクリプト (`tests/baseline.py`) | 同じ exe で 2 回取って一致する |
| ✅ Windows | 1. 枠と 1 本目 | appserve に依存しない `libs/app`、`libs/gui`、共通の `ui/`、**`krkrcheck`** | exe 1 本で動く。改名 + `.ini` で動く。CLI が基準と一致。x86 で CLI だけの exe ができる |
| ✅ Windows | 2. 欄の多いツール | `krkrsign` → `krkrxp3` → `krkraudio` → `krkrimg` → `krkrrelease` | 旧画面と同じ設定で同じファイルができる |
| ✅ Windows | 3. `krkrloop` | 再生の C++ 化 → 波形 → 編集 | §3.5 の一致、実際の曲での聴感確認 |
| 途中 | 4. 3 OS と配布 | Linux (sniper コンテナに bun と Rust を足す)、macOS、krkrz_windows で破損チェックツールを配るときの `KRT_GUI=ON`、使用許諾の同梱 | 各 OS で起動・IME・ダイアログ・倍率を人が確認 |
| ✅ | 5. 片付け | appserve の submodule と `web/` を外す、ガイド (日英)・README・CLAUDE.md を更新 | `krkrz_tools` に appserve への参照が無い |

- ツールは exe が別なので、**1 本ずつ切り替えられる**。途中は旧画面のツールと混在してよい。
- 段階 1 で `krkrcheck` を選ぶ理由: 画面が最小で、しかも配布の条件 (exe 1 本・改名・エンドユーザの環境) が一番厳しい。
  ここが通らなければ §3.2 を見直す。
- krkrz_dev の submodule は `2788690` 以降 (krkrz_tools の `main` に取り込み済み) に上げ、公開マニュアル (`doc/guide/` の標準ツール 8 ページ、日英) も新しい画面に合わせた。
- kzpocket は `83fe600` のまま。`fa800e6` に入った 1 行の文字の欄は使わない。欄の型 (`TextField.h`) は画面の無い
  ビルドでも使うので、置き換えると CLI だけの exe にも kzpocket が要るようになる。`.pkb` をメモリから渡す口も、今の
  `UiLayer` で足りている。元に戻す・単語単位の移動が欲しくなったら考え直す。
- kzpocket の `e222a28` 以降は、PocketJS SDK を自前で作るか作成済みを取るかを選べ (`KZPOCKET_SDK_SOURCE`)、Windows x86 の
  SDK も作れる (詳細は [TODO-userconf-native.md](TODO-userconf-native.md) §3)。上げるときは、`cmake/KrtGui.cmake` が独自に
  している bun / cargo と SDK の場所の判定を kzpocket 側に任せる形へ直す。作成済みの SDK は公開済み。版を上げるかは次のリリースの後に決める。

### 確かめ方

- CLI: 段階 0 の記録と比べる (進捗表示と時刻を除いて一致)。
- 画面: `--snapshot` + `--step` で操作を再生し、できたファイルを旧画面で作ったものと比べる。
- 人の手で確かめるもの: IME での入力、OS のダイアログ、D&D、表示倍率が 100% でない画面、音。

### 段階 0〜1 の確認結果 (2026-12-22、Windows)

- 基準: 旧版の同じ exe で 2 回取って 102 項目が一致。新版との比較は CLI など 99 項目が一致 (残り 3 項目は
  無くなった `krkrcheck` の API)。
- `krkrcheck`: 改名した exe 1 本 + 同名の `.ini` (Shift_JIS) で動く。実際の窓は表示倍率 200%・暗い配色で確認。
  起動から窓が出るまで約 0.1 秒、待機中の CPU はほぼ 0、メモリは約 160 MB。
- 「結果をコピー」の内容は `--tsv` の出力と一致。中断、フォルダのダイアログが開くこと、フォントが無いときのエラーも確認。
- ビルド: 作成済みの SDK を使う経路と、GitHub から取って SDK を作る経路の両方が通る。
  x86 は CLI だけの exe ができ (`krkrcheck` 477 KB)、同じ 99 項目が一致。
- 人の手で未確認: IME での入力、ダイアログで選んだ結果の反映、D&D、コンソールを隠す動作、倍率 100%〜150%。

### 段階 3 の確認結果 (2026-12-22、Windows x64)

- 再生 (`libs/loop` の `Player`): 本体の `WaveLoopManager.cpp` をそのままビルドしたものと、乱数で作ったリンク・ラベルの
  組み合わせ (400〜2000 件を、別の乱数で 6 回) で比べ、**出力・フラグ・位置がすべてビット単位で一致**
  (下の不具合 2 件に当たる所は、条件から除くか、本体側のメモリを 0 で埋めて比べた)。
- JS 版 (`loop-core.js`) との比較: 1500 件に 3〜7 件だけ、長さや位置まで違うものがあった。どれも本体と合うのは C++ 版。ほかは、
  Smooth の区間の計算の精度 (JS 版は double、本体は float) による最大 0.00007 の差だけ。
- 比較で見つけた**本体側の不具合 2 件** (2026-12-22 に本体の `WaveLoopManager.cpp` も修正。core `c7f2059f`):
  - 末尾へ飛ぶリンク + looping で、音が進まないまま `Decode` が無限に回る。→ 音もフラグも前回から変わらずに先頭へ
    戻るとき打ち切る。末尾のラベルの式がフラグを変えて先へ進める組み合わせは、従来どおり再生が続く。
    ツールの `Player` も同じ規則にし、修正後の本体と 4000 件 (末尾へのリンクも含む) でビット単位の一致を確認。
  - Smooth の区間が音声の末尾を越えて読むとき、初期化していないメモリが音に混ざる (リンクが近接して重なるときだけ)。
    → 読めなかった分を無音 (8bit PCM は 0x80、ほかは 0) で埋める。
  - 確認: 修正前後を単体ビルドし、乱数で作った組み合わせで比べた。固まる例はすべて戻るようになり、
    ほかは出力・位置・フラグ・区間・ラベルがビット単位で一致 (雑音の例は、修正前のメモリを無音で埋めたものと比べた)。
- 画面: リンク端・ラベルのドラッグ (ゼロクロス吸着)、追加・編集・削除、元に戻す、誤入力、未保存の確認 (開く・閉じる)、
  WAV 書き出し、リンク試聴、フラグ、狭い窓、暗い配色を `--step` で確認。実際の窓 (200%) で、無音の曲が実時間どおりに進み、
  再生中に閉じても正常に終わる。待機中の CPU はほぼ 0。10 分のステレオの曲で、再生中の CPU は 1 フレーム約 2.5 ms。
- CLI: `info` / `check` の出力は旧版と一致 (使い方の行だけ `render` が増えた)。`--cli render` を足し、画面の «ループを展開»
  と同じバイト列、x86 版とも同じ。ほかの 6 本の CLI・画面の試験も前回と同じ結果。
- 実際の曲での聴感は問題なし (2026-12-22、ユーザー確認)。

### 段階 4 の結果 (2026-12-22、途中)

- **Linux**: sniper SDK に bun と Rust を足したイメージ (`krkrz_tools/docker/linux`) で 6 本とも画面つきでビルドできる。
  要求は GLIBC 2.29 以下、直接のリンクは glibc だけ。仮想ディスプレイ (X11) で 6 本の窓を開き、日本語の表示・待機中の
  CPU 0・正常終了を確認。CLI は Windows と同じ結果 (違うのはパス・時差・列挙順・試験データの改行と、音声の符号化の丸め)。
  フォントは決まった場所に無ければ `fc-match` で探し、日本語が出せないときは端末に警告する。
- **使用許諾**: 全部品の本文を 1 つに集め、exe に埋め込む (`--licenses`)。`krkrz_tools_licenses.txt` として exe の隣にも置く。
  krkrz_windows は、破損チェックツールを同梱するとき `licenses/` に入れる。
- **ビルドの設定**: 本体側は `KRKRZ_TOOLS_GUI` (`AUTO` 既定)。krkrz_windows は `checkTool.enabled` のときだけ `ON`
  (同梱しないタイトルにまで bun と Rust を求めない)。本体経由で作った 7 本も確認。あわせて、単一構成のジェネレータで
  ツールが最適化なしになっていたのを直した。
- **macOS** (Intel、15.8): 6 本とも画面つきでビルドでき、CLI、窓の開閉 (閉じるボタン・Cmd+Q)、日本語入力、
  ファイル選択、ドラッグ＆ドロップ、`krkrloop` の音を実機で確認。待機中の CPU はほぼ 0。依存は OS のものだけ。
- 確認で見つけて直したもの: Release の exe に Debug 版の libtomcrypt / libtommath / libopusenc / libebur128 が入っていた
  (全 OS。`krt_find_library` で構成ごとに選ぶ)。macOS の最低の版を指定しておらず、ビルドした Mac より古い版で起動しなかった
  (11.0 に指定)。直したあと、CLI の結果は Windows 78 項目・macOS 69 項目とも修正前と一致。
- macOS の残り: `.app` でないため、ダイアログとメニューが英語になり、Finder から開くと Terminal も開く。未署名。
  libtomcrypt だけは最低の版の指定が効かない (libc しか使わないので害は無い見込み。古い macOS での起動は未確認)。
- **Linux 実機**: Steam Deck (ゲームモード) と OneXPlayer (Ubuntu 26.04 の GNOME、倍率 150%、Wayland と X11) で、6 本とも
  表示・大きさ・待機中の CPU・終了が正常。
- 実機で見つけて直したもの: Linux で `krkrloop` の音が出ず、暗い配色への追従・IBus・標準のファイル選択・GNOME (Wayland) の
  窓枠も無かった。vcpkg の標準の SDL3 がこれらを切っているため。`ports/sdl3` に替えて組み込んだ (exe の依存は glibc だけの
  まま)。直した版で、暗い配色・窓枠・PipeWire の音の出口が動き、CLI は 69 項目が一致。
  日本語入力 (Wayland / X11)、ファイル選択、ドラッグ＆ドロップ、音、倍率の変更は、人が操作して問題なし。
- **krkrz_windows の通し** (`checkTool.enabled: true`、submodule の版): ビルドから zip まで完走。破損チェックツールは画面つきで、
  改名した exe と `.ini` の組で正常・破損を正しく判定する。`licenses/krkrz_tools_licenses.txt` も入る。
  本体経由で作った 7 本の CLI は、基準の 78 項目とすべて一致。
- **未確認**: macOS の窓の見た目の目視、Apple Silicon。

### 段階 5 の結果 (2026-12-22)

- `external/appserve`・`libs/web`・`web/common`・`krt_add_tool` の `WEB_DIR`・使用許諾の appserve の項を外した。
  `tests/baseline.py` からも HTTP の API の記録を外した。
- `krt::Json` (appserve から持ってきた実装) は、`--json` の書式を保つため残す。
- Windows x64 (画面つき)・x86 (CLI だけ)・Linux (sniper) でビルドし、CLI は Windows の 2 つとも基準の 78 項目と一致。
  画面は 7 本とも表示を確認。macOS は未確認。

### 段階 2 の確認結果 (2026-12-22、Windows x64)

- CLI は 81 項目が基準と一致、違いは 0 (x64・x86 とも)。残り 21 項目は無くなった API。
- 画面を `--step` で操作して作ったファイルを、同じ設定の旧版 CLI のものと比べた。`krkrxp3` (既定 / 全オプション変更 /
  展開)、`krkrimg` (4 通り)、WAV・`.sli`・口パクの CSV、`krkrrelease` (exe と xp3、読んでそのまま保存した JSON) は
  バイト単位で一致。Ogg / Opus はファイルごとに乱数の番号が入るため、波形に戻して一致を確認。署名は CLI で検証できる。
- 誤った入力、既にある出力先、壊れた xp3、途中での中断、狭い窓 (520×360〜420)、暗い配色を確認。
  5 本とも実際の窓 (表示倍率 200%) で開き、閉じられる。
- 3000 行の一覧のスクロールは 1 フレーム約 7 ms (CPU 時間)。
- `krkrimg` のレイヤの書き出しは画面に無い (旧画面にも無く、API だけだった)。`--cli layers` で使う。
- 人の手で未確認の項目は段階 1 と同じ。

### 失うもの

- ブラウザの文字選択・検索・拡大と、読み上げ対応。結果は «コピー» ボタンと `--json` / `--tsv` で補う。
- 別の PC のブラウザから使うこと (元々 127.0.0.1 だけなので実害は無い見込み)。

## 5. kzpocket 側との分担

kzpocket とほかのデスクトップアプリは別のセッションで並行して作っている。部品の方針と候補の SSOT は kzpocket の
[docs/共通部品.md](https://github.com/wamsoft/kzpocket/blob/main/docs/共通部品.md)、作り方は
[docs/アプリの作り方.md](https://github.com/wamsoft/kzpocket/blob/main/docs/アプリの作り方.md)。

分担は 2026-12-22 に kzpocket の担当と合意済み。kzpocket 側の 3 件は未着手で、着手の時期は未定。

| 要るもの | 要る段階 | 今の状態 | 分担 |
|---|---|---|---|
| `SdlUiLayer` に `.pkb` をメモリから渡す口 | (急がない) | 無い。`libs/gui` 側で `PocketView` を直接組み立てて済ませている | kzpocket (小さな変更。最初に入れる予定) |
| 1 行の文字の欄 (カーソル・選択・貼り付け・IME) | 1〜2 | 候補の上位。先行アプリに実装がある | kzpocket (C++ の状態と TSX の `Field` の対)。こちらは利用者 |
| UI (TSX) の共通部品の読み込み方 | 1 | 未決定 | kzpocket (文字の欄と一緒に決める)。それまではこちらの `ui/` に置く |
| 列のある表 (見えている行だけ・列の揃え) | 1〜2 | 候補に «長い一覧» がある。列は無い | こちらで作り、使えたら kzpocket へ。スクロール量は C++ が持ち、見えている行と端数だけを送る形が下地の候補 |
| JobRunner・メインループ | 1 | 候補。アプリごとに自前 | こちらの `libs/gui` に作り、使えたら kzpocket へ。JobRunner は、1 スレッドで 1 つずつ・終了後の処理はメインスレッドの `poll()`・同期で回す切り替え (snapshot 用) の形に揃える |
| 作成済み SDK の配布 (Windows x64 / Linux / macOS) | 4 | 公開済み (kzpocket の Releases) | 標準ツールの固定している版にはまだ取り込んでいない |

- kzpocket はこの作業のためにここから直接書き換えない。要るものは担当セッションへ頼み、取り込みは版の固定を上げて行う。
- 公開リポジトリなので、並行して作っている非公開のアプリの名前は書かない。

## 6. 決めること

- [x] exe が 1 本あたり約 6 MB 増えることを許す (§3.2)
- [x] x86 / arm64 の Windows では CLI だけにする (§3.4)
- [x] 共通の UI 1 つを C++ から記述する形にする (§3.1。`krkrcheck` で成り立つことを確認)
