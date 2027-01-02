# 課題一覧 (索引)

krkrz_dev 全体の未対応課題をここに集約する。**詳細な SSOT が別にあるものはリンクのみ**に
留め、内容を二重管理しない。

| 領域 | 詳細 SSOT |
|---|---|
| バージョン番号の扱い | [src/core/doc/Versioning.md](src/core/doc/Versioning.md) |
| 画面転送コスト (計測・読み方) | [src/core/doc/ScreenTransfer.md](src/core/doc/ScreenTransfer.md) |
| ブラウザ表示 (デスクトップ版の画面・音声・入力をブラウザへ) | [src/core/doc/RemoteDisplay.md](src/core/doc/RemoteDisplay.md) (検討段階・未着手) |
| Elements (レイアウト/ダイアログ) の要修正 | [TODO-elements.md](TODO-elements.md) |
| Elements の入力リピート / キャッシュ / 描画の精査 | [src/core/doc/ElementsAudit.md](src/core/doc/ElementsAudit.md) |
| 仮想カーソル位置 (提案) | [src/core/doc/VirtualCursor.md](src/core/doc/VirtualCursor.md) |
| デモ整備 | [data/ROADMAP.md](data/ROADMAP.md) |
| サンプルの再整備 (PocketJS を基本に、Elements は追加で) | [TODO-demos.md](TODO-demos.md) (✅ 2026-12-31 公開まで完了、`6388eb4`) |
| 多言語化 (デモの i18n / 公開ドキュメントの英語版) | [TODO-i18n.md](TODO-i18n.md) |
| 標準ツールの改定 (リリーサ / 署名 / 破損チェック / ループチューナ / 画像・音声コンバータ) | [TODO-tools.md](TODO-tools.md) |
| 標準ツールの画面をブラウザからネイティブ (SDL3 + PocketJS) へ入れ替え | [TODO-tools-native.md](TODO-tools-native.md) (2026-12-22 旧画面の部品の片付けまで完了、Windows / macOS (Intel) / Linux の実機で確認済み。残りは macOS の配布の形。見つかった本体の再生の不具合 2 件 (looping の無限ループ・Smooth の未初期化メモリ) は修正済み (core `c7f2059f`)) |
| 本体の設定画面 (`-userconf`) をブラウザから PocketJS へ入れ替え | [TODO-userconf-native.md](TODO-userconf-native.md) (段階 5 まで済み。残りは家庭用機 = 段階 6) |
| SDL 版の内蔵メニュー (`MenuItem` / `Window.menu`) | [src/core/doc/Menu.md](src/core/doc/Menu.md) (Windows / Linux / macOS で動作確認済み。Android / iOS / 家庭用機はビルドだけ。メニューの部品は kzpocket の共通のもの (`kzpocket/dialog/Menu.h`) を使う = ✅ 2027-01-01。残り = 実機での指とパッドの操作 / Windows 以外での読み上げの確認 / macOS の全画面で上端に寄せて OS のメニューが出るかの確認) |
| 本体のコンソール (`-repl`) をログ部と入力部に分ける | [TODO-console-tui.md](TODO-console-tui.md) (計画のみ・未着手) |
| minizip-ng を使うプラグインのサイズ削減 | [TODO-minizip.md](TODO-minizip.md) (段階 1・2 とも済み。残り = Linux / Android での確認) |
| Windows 版の配布パッケージ外枠 (krkrz_windows) | [TODO-windows-package.md](TODO-windows-package.md) (P1〜P5 済み。公開済み = https://github.com/wamsoft/krkrz_windows) |
| ✅ README の整理と英語版 (krkrz_dev / 外枠リポジトリ / 標準ツール / エンジン) | [TODO-readme.md](TODO-readme.md) (**2026-10-20 に全 8 本完了**。共通構成 + ですます + `README_en.md`、鮮度は `tools/docgen/check_readme_en.py`。README の外の小さな残りは同ファイル «状況» に記載) |
| 読み上げ (スクリーンリーダー対応) | [doc/specification/accessibility.md](doc/specification/accessibility.md) (Elements 側は `src/core/external/elements/docs/accessibility.md`) |
| Window のサイズ/位置/ズーム/ビューポート仕様 | [src/core/doc/WindowGeometry.md](src/core/doc/WindowGeometry.md) |
| Layer / Bitmap / ImageFunction の統合 | [src/core/doc/ImageBufferUnification.md](src/core/doc/ImageBufferUnification.md) |
| Canvas の SDL_GPU 版・GPU モードの確立・描画系プラグイン (Live2D / Effekseer / モーション系) の GPU 版 | [src/core/doc/CanvasGPU.md](src/core/doc/CanvasGPU.md) (基本部分は 2026-10-09 統合済み・家庭用機の実機で確認済み。Live2D / Effekseer / モーション系 / VRM の GPU 版も実装済み。残りは下の「GPU モードの確立と…」の行) |
| フォントエンジン (可変軸・glyphware 統合) | [src/core/doc/FontEngine.md](src/core/doc/FontEngine.md) |
| FreeType 側のフォント名指定を Windows (GDI) と揃える | [TODO-fontname.md](TODO-fontname.md) (課題の記録のみ・未着手) |
| WINVER モダン化 | [src/core/doc/ModernizationRoadmap.md](src/core/doc/ModernizationRoadmap.md) |
| 動画 (Media Foundation 移行) | [src/core/doc/MovieMFMigration.md](src/core/doc/MovieMFMigration.md) |
| ✅ 吉里吉里2 デバッグ窓 (監視式/コントローラ/編集パッド) の REPL・Web 復活 | [src/core/doc/DebugToolsRevival.md](src/core/doc/DebugToolsRevival.md) (**2026-09-06 に P1〜P5 完了**。`.watch` / `.event` + Web API + Console/Watch/Pad タブ UI + コントローラ + 永続化。以後は運用しながらの手入れ) |
| リファレンスとコードの差分 | [doc/_missing.md](doc/_missing.md) (生成物。現在 0 件) |
| ✅ Claude Code スキルの配布形 (install.sh) | [tools/skills/TODO-skills.md](tools/skills/TODO-skills.md) (切れリンク 0 件に解消済み) |
| ✅ スキルの配布リポジトリ [wamsoft/krkrz-skills](https://github.com/wamsoft/krkrz-skills) と Codex / ChatGPT 用パック | [tools/skills/README.md](tools/skills/README.md) (3d1f86a / c64a67c。**更新は手動**: スキルや同梱ドキュメントを直したら `install.sh --dist` で書き出して push) |

対応したら項目に ✅ と対応コミットを書き、**消さずに残す** (再発防止の記録)。
完了したものは末尾の「完了 (記録として残す)」へ移す。

## 現況 (2026-12-25 時点)

| 区分 | 件数 | 中身 |
|---|---|---|
| 予定・未着手 | 25 | Elements/UI 9 / エンジン基盤 15 / ビルド・運用 1 (内訳: 中 13 / 低 10 / 検討中 2)。2026-12-31: 「layerExVector が本体のフォントを使えるようにする」を追加。2026-12-25: 「FreeType 側のフォント名指定を GDI と揃える」を追加。2026-12-24: 「elements 更新時の検証」を ✅、「プラグイン向けログレベル個別 IF」を将来課題の「ログレベルの大改訂」へ統合。2026-12-22: 「iOS: 位置を指定して出す Elements のパネル」を ✅。2026-12-22: 「文字入力のパネルの右端が切れる」を ✅。2026-12-22: 「Web: Elements の CPU 版で赤と青が入れ替わる」を ✅ (Android のエミュレータの GPU 版も同じ原因)。2026-12-21: 他機種での GPU 版の確認で見つけた既存の不具合 2 件 (Web の CPU 版で赤と青が入れ替わる / 文字入力のパネルの右端が切れる) を追加。2026-12-21: 「iOS: 位置を指定して出す Elements のパネルが黒帯の外から描かれる」を追加。2026-12-21: 「本体から ThorVG を外す」を追加し、同日 既定を ThorVG 無しへ切り替え (他機種の確認が残り)。2026-12-10: 「2D メッシュ版 (Live2D / モーション系) と GL 版の機能差を詰める」を追加。2026-12-10: 「Elements の ThorVG 文字ブリッジを glyphware 共通のヘッダーへ乗せ替える」を追加。2026-12-08: 「Direct2D 描画デバイス (全画面ストレッチ) の標準化」を追加し、同日 見送りで ✅。2026-10-27: krkrz_windows の P2〜P5 を記録 (x86 は対象外に)。2026-10-27: 「SDL 版が -printdatapath に対応していない」を ✅。2026-10-27: krkrz_windows の P1 を記録、「SDL 版が -printdatapath に対応していない」を追加。2026-10-27: 「krkrlive2d のドライバソース」を ✅ (除外を戻した)。2026-10-27: 「リリースのバージョン運用」を ✅ (再パッケージ時のタグ規則を決定)。2026-10-27: 「Linux: krkr_richtext が読めない」を ✅。2026-10-27: 「Linux: プラグインを越える例外で abort」を ✅。2026-10-27: 「共有プラグインのサードパーティシンボル公開」を ✅、その調査で見つけた Linux の既存の問題 2 件 (krkr_richtext が読めない / プラグインを越える例外で abort) を追加。2026-10-27: 「全生成器の Perl 撤去」を ✅。2026-10-27: 「日本語版 MSVC でヘッダの依存関係が記録されない」を ✅。2026-10-27: 項目と照合して数え直し、「多言語化」2 件 (デモ i18n / 公開ドキュメントの英語版) を ✅。2026-10-15: 「パネルのパッド操作」を ✅。2026-10-15: 「GPU 版 Canvas の endEffect に opacity 引数が無い」を追加し、同日 ✅。2026-10-12: 「VideoOverlay の再生矩形」を ✅。2026-10-09: 「共通の xp3 作成 CLI」を標準ツール `krkrxp3` で ✅。2026-10-11〜12: 「SDL 版 VideoOverlay の再生矩形」「パネルのパッド操作」を追加 |
| 将来課題 | 11 | 着手時期未定 (中 5 / 低 4 / 検討中 1 / 研究中 1)。2026-12-24 に「ログレベルの大改訂」を追加。2026-12-22 に「リリースバイナリへの署名」を追加。2026-12-05 に「Effekseer 本家へ SDL_GPU 描画部を戻す」を追加。2026-10-27 に「SDL 版に -about のダイアログが無い」を ✅。2026-10-27 に「ブラウザ表示 (リモート画面・音声)」を追加。2026-10-09 に「GPU モードの確立と描画系プラグインの SDL_GPU 版」を追加 |
| 未修正の既知バグ | 3 | レイヤ合成系 2 + `Window.drawDevice` の代入失敗で窓が壊れる 1 (2026-11-09 追加)。回避規約で運用中 (原因確定済みだった 2 件は 2026-09-06 に修正) |
| 低優先・保留 | 11 | 単発の小さいもの。着手順は問わない。2026-10-15: `-timerprec` の残骸を削除して ✅ |
| デモ整備 | 10 + 1 | 未着手デモは多くが資材待ち |

### 次のリリースで移行メモに書くこと

[Versioning.md](src/core/doc/Versioning.md) の「移行メモ」= サマリとタグメッセージの冒頭に置く一覧。 リリース枝へ反映するときに拾う。

2.8.0 の分 (2027-01-02 に整理。サマリとタグへはこのまま載せる):

- Elements (ElementsDialog / ElementsPanel、実験中の API): 標準では本体に入らなくなった。デスクトップで使うときは、
  プラグイン krkrelements.dll を同梱して Plugins.link("krkrelements.dll") する。この DLL は同じビルドの本体専用なので、
  本体を差し替えるときは一緒に差し替えること。Android / iOS などプラグインを読み込めない機種では、
  CMake の KRKRZ_USE_ELEMENTS=ON で本体に組み込む (デスクトップでも同じ指定で組み込める)
- System.inform / confirm / choice / inputString の画面: ゲームの窓に重ねる PocketDialog の画面になり、見た目が変わる
  (WINVER 版の System.inform は今までどおり OS の画面)。confirm / choice / inputString で OS のダイアログを使うときは -osdialog=yes、Elements の画面を使うときは -stddialog=elements
- 端末へのログ: 既定では出なくなった。標準出力でログを受けているツールは -consolelog=info を付けること
  (-repl のときは今までどおり出る。ログファイルは変わらない)
- ログの重さ: -loglevel が Debug.message やプラグインの行も含む全てのログに効く。行ごとの重さを見直したので、途中経過の
  多くは既定では出ない (見るには -loglevel=debug)。プラグインの行は「[プラグイン名] 本文」の形になる。
  ログを文字列で照合しているツールは見直すこと
- -replweb: Windows では、使用中のポートを指定すると失敗するようになった (以前は起動でき、要求が先に起動した側へ届いていた)
- WINVER 版の Window.setZoom: 最大化中は窓の大きさを変えず、表示の倍率だけを変える
- OGLDrawDevice: 透けた部分に窓の後ろの色が出ていたのを、不透明にした
- String.endsWith(""): 真を返す (startsWith("") と同じ)
- Zip / Unzip (minizip プラグイン): zstd で圧縮した zip を扱えなくなった。Effekseer の .efkzip も同じ
- macOS: 11.0 以降が必要 (以前はビルドした Mac の版に左右されていた)
- Elements の拡大縮小・回転した画像: 2.7.0 で約 1 画素ずれて細い枠線が欠けていたのを直した。等倍の画像は変わらない
- (2.7.0 の書き漏れ) SDL 版 (Windows) の既定の書体: フォントを宣言していないプロジェクトの既定が Yu Gothic から
  Yu Gothic UI に変わり、仮名の字幅が狭くなっている。前の見た目に戻すには -deffont= かフォントの宣言で書体を指定する
- ビルドする人向け: マクロ KRKRZ_HAS_ELEMENTS を廃止。プラグインを静的に組み込むときは、本体側の tp_stub を使うこと

2.7.0 (2026-12-23) までの分は krkrz.git のサマリ `d54e9bb1` と タグ `v2.7.0` の「■ 移行メモ」へ載せた
(Elements のスクロール量・GPU 描画・SVG の扱い / `-userconf`・`-about` の画面 / macOS の OS フォント / SDL 版の `-drawdevice=sdl` /
Android の「戻る」/ 読み上げの既定 / Opus の `position` / プラグイン DLL の出力先)。

2.6.5 (2026-10-19) までの分は krkrz.git のサマリ `9ee5c6a8` と タグ `v2.6.5` の「■ 移行メモ」へ載せた
(SDL 版 / CS 版の文字の縦位置を GDI と揃えた / Texture を渡した drawTextureAtlas・draw9Patch の上下逆)。

2.6.4 (2026-10-19) までの分は krkrz.git のサマリ `5670dd10` と タグ `v2.6.4` の「■ 移行メモ」へ載せた
(macOS / Wayland のサイズと座標の実ピクセル基準化 / macOS の外形にタイトルバー / Windows 以外のプラグインのシンボル非公開)。

2.6.3 (2026-10-13) までの分は krkrz.git のサマリ `247a7592` と タグ `v2.6.3` の「■ 移行メモ」へ載せた
(非 Windows の物理メモリ量 / macOS の Retina と縦横比 / aspectLock の幅基準 / user:// の 0 バイト)。

2.6.2 (2026-10-13) は移行メモなし (サマリ `62b7f602`)。

2.6.1 (2026-10-13) までの分は krkrz.git のサマリ `975c48c9` と タグ `v2.6.1` の「■ 移行メモ」へ載せた
(SDL 版の System.exit でも機種側の後始末・音声とストレージの停止を済ませてから終わる)。

2.6.0 (2026-10-13) までの分は krkrz.git のサマリ `2c4460b9` と タグ `v2.6.0` の「■ 移行メモ」へ載せた
(-userconf の画面のブラウザ化 / VideoOverlay の再生矩形 / macOS のデータ保存場所 / 相対パスの -datapath /
WINVER の eventDisabled 中は描画しない)。

2.5.0 (2026-10-06) までの分は krkrz.git のサマリ `b6485e20` と タグ `v2.5.0` の「■ 移行メモ」へ載せた
(日本語フォントの既定埋め込み廃止 / OS フォント / U+FFFD 代替表示 / 動画の終わり方とフレーム番号 /
プラグインフォルダの規則 / TJS_64BIT_OS / Linux の既定データ保存場所 / personalPath・appDataPath の各 OS 対応 /
一時フォルダの逃がし先 / キャプチャ画像の不透明化)。

2.4.0 (2026-09-30) までの分は krkrz.git のサマリ `3af0ed63` と タグ `v2.4.0` の「■ 移行メモ」へ載せた
(IME 候補窓の追従 / KAGEX の IME 無効化への対処 / Elements のテキスト欄で IME を開く / ogg の float 出力 /
24・32bit WAV / opus 先頭欠け / doGrayScale の重み / RegExp.index / imDisable の仕様どおり化 /
タッチの中心座標 / %e・%g / ムービー音声の音量カーブ / 仮想カーソル / fstat・systemEx の登録方式 /
registerHotKey の WINVER 配線)。

**優先度「高」の項目は現在ゼロ**。2026-09-11 の Elements 仕様精査
([ElementsAudit.md](src/core/doc/ElementsAudit.md)) の 7 項目と、その作業中に
判明した [仮想カーソル位置の導入](src/core/doc/VirtualCursor.md) は
いずれも 2026-09-12 に対応済み。
それ以前から残っていた「画面データ側で UI を完結させる (不足 4 点)」は
2026-09-05 に elements 側で実装が揃い、2026-09-06 に engine 側
(submodule ref + TJS API 公開) も済んでいる。

> 「**overlay の出力先をホストのレイヤへ**」は 2026-09-01 に対応
> (`ElementsPanel`)。overlay が常に最前面でレイヤツリーの外にいるという制約を
> 外したので、テキストを出す画面 (メッセージ窓 / バックログ) も elements で
> 組める土台ができた。z 順・`[trans]`・`piledCopy`・入力の帰属はレイヤの
> 仕組みに従う。

> 「**ホストの描画中に文字だけ出ない**」は 2026-09-01 に解決 (`src/core`
> 3310a2d0)。条件は「ホストの描画中」ではなく **実行中にテーマの書体の並びを
> 入れ直すこと**で、theme が families を string_view で所有せずに持つのに
> engine 側が実体を static な 1 本で使い回していたのが原因だった。

> 同じホスト案件から出ていた `input_box` の 2 件 (フォーカス / 最大長) は
> 2026-09-02 に解決 (elements `de989d18`)。
>
> **2026-09-04: TJS クラス `Dialog` を `ElementsDialog` へ改名** (ゲーム側 TJS の
> クラス名と実際に衝突したため。互換エイリアスなし)。あわせて `ElementsPanel` と
> API 語彙を統一 (パネルの `open*`→`show*` / `focusById`→`focus` /
> `activateById`→`activate`、ElementsDialog に `activate(id)` 追加)。
> 利用側は次回更新時に追従する。

---

## 予定・未着手

### Elements / UI (ホスト案件に直結)

| 優先 | 課題 | 内容 |
|---|---|---|
| 中 | Elements の描画を ThorVG から独自実装 (CPU / GPU) へ移す | SSOT [src/core/doc/ElementsVectorRendering.md](src/core/doc/ElementsVectorRendering.md) (確認状況 §7・残り §8)、経緯 [ElementsRenderingHistory.md](src/core/doc/ElementsRenderingHistory.md)。**2026-12-21 に既定を独自実装へ切り替えた**: 本体は ThorVG を持たず (CMake `KRKRZ_ELEMENTS_THORVG` 既定 OFF)、図形と画像は自前の CPU 描画、文字は glyphware。GPU モードと OpenGL ES の描画デバイスでは既定で描画命令のまま GPU で描く (`-elementsgpu=no` で CPU 版。CPU 版との差は縁だけで、3〜5 割速い)。D3D11 (WINVER の既定) の GPU 版は保留。GPU 版の確認 (2026-12-21): macOS (ANGLE の Metal、GLES 3.0) と Web (WebGL2) で表示を確認し、CPU 版との差は図形の縁だけ。Linux は sniper でビルドし Steam Deck (ネイティブ GL ES 3.2) で GPU 版・CPU 版とも表示を確認 (差は縁だけ、最大 18/255)。残り: GPU 版の Android での計測、OpenGL ES の家庭用機で小さい部分の描き直しが CPU 版より 0.3ms ほど遅い (描画先の切り替えの費用。詰めるなら小さい範囲だけ CPU で描く形。60fps は保つので優先度は低い。家庭用機の確認と計測は 2026-12-22 に完了。GPU モードは CPU 版よりおおむね 2〜8 割短い)、CPU 版の Windows ARM64 での表示確認、layerExVector の文字を ThorVG 無しの本体で試す |
| ✅ | elements 更新時の検証: 2.7.0 で出た見た目の差 | **2026-12-24 に確認** (elements `37663323` → `4e6a94ad`)。10 画面 (ギャラリー 7 ページ + 文字 / 無効表示 / 画像の変形) を、SDL の OpenGL ES 版と GPU モードのそれぞれ GPU 描画・CPU 描画で更新の前後に撮って比べた。更新で変わったのは拡大縮小・回転した画像だけで、欠けていた枠線が直った。2.6 系 (10 月のビルド) との差は残るが、どれも意図した変更: 文字の縦位置と図形の縁の 1 画素ほどの差 (描き手が ThorVG から自前に変わった)、無効ボタンの薄さ (0.64 → 0.8。disabled_opacity の二重掛けの修正)、選択中の印の色 (青緑 → 青。1 を超えた色成分の回り込みの修正 = elements `9b65e8fa`)、SDL 版の既定の書体 (上の移行メモ)。WINVER と Windows 以外は比べていない |
| ✅ | iOS: 位置を指定して出す Elements のパネルが黒帯の外 (画面の左端) から描かれる | 2026-12-21 に iOS シミュレータ (iPhone 16 Pro) で確認。ゲーム画面の左右に黒帯が出る縦横比で、位置を指定して出すパネル (ギャラリーの左パネル) が画面の左端 (x≈0) から描かれ、左端の Dynamic Island に一部が隠れる。大きさはゲーム画面の縮尺と合っていて、位置だけが黒帯の幅ぶん左にずれる。全画面の画面は正しく中央に出る。macOS は黒帯が無いので出ない。**2026-12-22 に解消** (src/core `0a2bc03d`): 位置の基準の既定 (`"base": "window"`) はウィンドウ全面なので黒帯の外に置くのは仕様どおりで、切り欠きを避けていないのが原因だった。ウィンドウ基準のパネルをセーフエリアの内側へ寄せ、デモのパネルはゲーム画面基準 (`"base": "content"`) に変えた。Windows では `KRKRZ_SAFEAREA` で同じ条件を作って確認し、iOS シミュレータ (iPhone 16 Pro 横向き) でも左右の端のパネルが切り欠きを避けることと、注入したクリックが見た目の位置に当たることを確認済み (向きの反転と実際のタッチは未確認) |
| ✅ 中 | Web: Elements の CPU 版 (`-elementsgpu=no`) で赤と青が入れ替わる | **2026-12-22 に解消** (src/core b4372280): BGRA のテクスチャも swizzle も無い GL では overlay の画素を送る前に赤と青を入れ替えるようにした。同じ原因で Android のエミュレータ (BGRA 無し・swizzle 有り) の GPU 版も赤と青が入れ替わっていた (描き込み先の swizzle を外して解消)。Windows で `KRKRZ_GLTEXFMT=rgba` / `rgba-noswizzle` を付けて両方を再現・確認。実機でも確認済み: Android のエミュレータは GPU 版と CPU 版の色が一致し、実機 (BGRA 対応) は修正の前後で画素が同じ。Web は CPU 版の色が直り、GPU 版と一致。以下は見つけたときの記録: 2026-12-21 に WebGL2 で見つけた。パネルの紺が茶色、水色が橙になる (緑は変わらない)。GPU 版は正しい。以前の CPU 版の画像も同じなので GPU 化より前からある。CPU で描いた画像 (BGRA) を WebGL へ渡すところで RGBA と取り違えている見込み (未調査)。Web の既定は GPU 版なので、ふだんは出ない |
| ✅ | Elements: 文字入力 / IME のパネルで右端の «仮想キーボード» の文字とボタン列が画面の右端で切れる | 2026-12-21 に macOS で見つけた (コアデモの文字入力のパネル)。GPU 版でも CPU 版でも同じなので描き方ではなくレイアウトの問題。**2026-12-22 に解消** (src/core `0a2bc03d`): パネルの幅より長いラベル (`仮想キーボード (ElementsDialog.virtualKeyboard)`) が全部の行を押し広げていた。Windows でも同じで、ラベルを短くして収めた |
| 中 | 本体から ThorVG を外す | 検討書 [src/core/doc/ElementsRenderingHistory.md](src/core/doc/ElementsRenderingHistory.md) §8。上の行 (試作を既定にする) を片付けても Canvas の土台・画像・文字の寸法・フォント登録・SVG がまだ ThorVG。2026-12-21 に済んだもの: 文字の寸法・配置・フォント登録を glyphware へ、試作の描き残し (放射グラデーション・線のグラデーション・回転/反転した画像・大きな画像・文字の縁取り・グラデーションの文字)、PNG/JPG を自前の画素へ、SVG をプラグインの口へ (`TVPRegisterVectorImageRasterizer`、layerExVector が登録。無いとパッドのアイコンはフォント版)。ThorVG の Canvas と公開 API の型を消し、初期化・CMake・ライセンス表記から外し、既定を ThorVG 無しにした (CMake `KRKRZ_ELEMENTS_THORVG` 既定 OFF。SDL / WINVER の x64 で確認)。残り: ARM64・家庭用機で確かめ直し (GPU 版は Windows・macOS・Linux・Web・Android で確認済み)、layerExVector の文字を ThorVG 無しの本体で試す。SVG は 2026-12-21 決定: パッドのアイコンの既定はフォント、SVG は描けるプラグイン (layerExVector など) があるときだけ描く (本体に «SVG をビットマップにする» 口を作りプラグインが登録)。layerExVector は ThorVG を自前で持つので影響なし |
| 中 | 読み上げ: iOS / Android 対応 (Phase D) | **段階 0〜2 実装済み (2026-10-22)**。iOS は Simulator、Android は実機で確認 (フォーカス枠・announce も修正済み)。外枠の設定で ON (krkrz_ios `"a11y": true` / krkrz_android `cmake.plugins` に `"a11y"`)。**段階 3 (iOS / Android でも既定 ON) も実施** (サイズ増は Android の libkrkrz.so が ABI ごとに約 0.6 MB、iOS の実行ファイルが約 0.35 MB)。残り: TalkBack オフで a11yActive が 0 に戻るかの確認のみ (実機 VoiceOver・スワイプ巡回は確認 / 修正済み)。SSOT = [TODO-a11y-mobile.md](TODO-a11y-mobile.md) |
| 低 | 読み上げ: 読み上げ中にゲーム画面へタッチを直接届ける (直接操作の領域) | VoiceOver / TalkBack 中は、読み上げツリーに載せていない部分へのタップがゲームに届かない。iOS の `UIAccessibilityTraitAllowsDirectInteraction` 相当の「直接操作」指定を `setGameA11y` 等に足す案。検討のみ。SSOT = [TODO-a11y-mobile.md](TODO-a11y-mobile.md) §8 |
| 低 | 読み上げ: Phase C (`showModalJson` の専用ウィンドウ / 複数 Window) | Phase A / B (ダイアログ・`setGameA11y`・`a11yLayers`・`announce`・REPL の `.a11y` 系) と入力欄の文字単位の読み上げは 2026-10-04 に実装済み。残りは、`showModalJson` が開く専用ウィンドウにスクリーンリーダーの口を付けることと、メインウィンドウ以外の `Window` への対応。SSOT = [accessibility.md](doc/specification/accessibility.md) §7 |
| ✅ | 読み上げ: IME の変換中文字列 — **扱わない方針に決定 (2026-10-05)** | 変換中の文字や候補は OS の IME 自体がスクリーンリーダーへ伝えるので、アプリ側で重ねて出すと二重に読まれる。入力欄は確定した文字だけを持つ。SSOT = Elements 側 `docs/accessibility.md` §6.5 |
| ✅ | 読み上げ: 使い方のガイド・デモ・スキル | **2026-10-05 対応**。ガイド [doc/guide/Accessibility.md](doc/guide/Accessibility.md)、コアデモ `src/core/data/a11y` (選択肢を `setGameA11y` / ボタン類を `a11yLayers` / パネルの `"a11y"` キー。SDL3・WINVER で REPL から確認)、スキル elements / krkrz / krkrz-repl に追記。作成中に elements の `"a11y": {hidden}` が TJS 辞書 (true が 1) で効かなかったのを修正 |
| ✅ | Elements: 画面データ側で UI を完結させる | **2026-09-05 に 4 点すべて対応** (画面をまたぐ変数 = `"shared_vars"` / 動的画像の実行時差替 = `"image_var"` + 差し替え可能アトラス / 画面契約 = `contract.py` / 標準ロールの語彙 = `adv_vocabulary.md`)。 engine 側は 2026-09-06 に submodule ref を上げ、ホスト向け API を TJS へ公開 (`ElementsDialog.setSharedVar` / `getSharedVars` / `clearSharedVars` / `setAtlasImage` / `swappableAtlases`)。 詳細 = [TODO-elements.md](TODO-elements.md) §7 |
| 低 | Elements の観測・操作 API を TJS へ公開 (残り) | **変数系は 2026-08-29 に公開済み** (`ElementsDialog.getVar` / `listVars` / `onVar` / `watchVars` = elements_modal の `get_var` / `list_vars` / `set_var_watcher` に対応。src/core `fcae740b`)。 残りは **navigator の `push` / `pop` / `replace` / `stack`** と `languages`。 要素を名指しで動かす instance 版は公開済み (`ElementsDialog.focus(id)` = 2026-09-02 / `activate(id)` = 2026-09-04。検証用の `Agent.dialogFocus` / `dialogClick` は従来どおり)。 用途は検証ツールから「この画面へ飛ぶ」を実装すること。 当たり判定やフォーカスナビの確認は実入力を流す API でないと意味が無い点に注意 |
| ✅ | Elements: `input_box` にプログラム的フォーカスが効かない | **2026-09-02 に解決** (elements `de989d18`: `descend_focus_first` — composite 包みの内側へフォーカス連鎖を用意)。`initial_focus` / `focus_by_id` / `ElementsDialog.focus(id)` で編集フォーカス (キャレット + text 受理) になる。詳細 = [TODO-elements.md](TODO-elements.md) §3 |
| ✅ | Elements: `input_box` の最大長と値の差し替え口が無い | **2026-09-02 に解決** (elements `de989d18`): `"max_chars"` (別名 `"maxlength"`、codepoint 単位、0/省略=無制限) を追加。既定値 (`"text"`/`"value"`) 入りは build 時全選択なので initial_focus からそのまま打つと置き換わる (差し替え口の代替)。詳細 = [TODO-elements.md](TODO-elements.md) §5-8 |
| ✅ | Elements の IME: 変換候補窓のキャレット追従 | **対応済み**。elements に `overlay_session::focus_text_caret()` を新設し、engine が毎フレーム surface 座標→クライアント px へ直して WINVER は `ImmSetCompositionWindow`/`ImmSetCandidateWindow`、SDL3 は `SDL_SetTextInputArea` へ渡す。**SDL3 は上流の Windows バックエンドが同等の Imm 呼び出しを実装済みで fork は不要**だった (SDL2 の頃と違う)。残るは未確定文字列のインライン表示のみ (下記)。SSOT = [ElementsDialog.md](src/core/doc/ElementsDialog.md) 「変換ウィンドウの位置」 |
| ✅ | パネルをパッドだけで操作できるようにする (マウスの無い機種) | **2026-10-15 対応** (elements `8c0fa897` / src/core `a86ee740`)。主因は方向キー / 十字でのフォーカス移動 (`arrow_focus_nav`) が既定で無効で、demolib のパネルが指定していなかったこと → demolib が足す (`withPadNav`)。あわせて、十字・パッドボタンは処理したときだけ消費して非モーダルのパネルの下のゲームへ素通し / キーボードの無い機種では十字で入力欄を通過しても画面のキーボードを出さず決定 (A / Enter) で出す / Window と DrawDevice でダイアログへ 2 回配っていたのを 1 回に。SDL / WINVER で確認、コンソール実機は未確認。作り方 = [ElementsDialog.md](src/core/doc/ElementsDialog.md)「パッドだけで操作する画面」、経緯と残りの小物 = [TODO-elements.md](TODO-elements.md) §11 |
| 低 | Elements の IME: 未確定文字列のインライン表示 | 変換中の文字列はアプリ側で描かず IME の窓に任せている。入力欄の中に直接出したい場合は `WM_IME_COMPOSITION` (GCS_COMPSTR) / SDL の `SDL_EVENT_TEXT_EDITING` を拾って elements のテキスト要素へ「未確定領域」として流す仕組みが要る。位置は追従済みなので実用上は困らない |
| ✅ | SDL3 ビルドの IME が開かない — **現状問題なしと判断 (2026-09-12)** | 起票時は「SDL3 は `SDL_StartTextInput` でテキストイベントを有効にするだけで IME の開閉までは面倒を見ないので、Windows/SDL3 では Elements のテキスト欄に focus しても英数のまま」としていたが、**実運用で問題として顕在化していない**ため一旦クローズ。変換窓の位置追従は 2026-09-10 に対応済み (`focus_text_caret` → `SDL_SetTextInputArea`)。再発したら「focus 中だけ HWND から imm32 を直に叩く」か「SDL 側に口を足す」で再開する |
| ✅ | Elements: cursor-warp の echo 判定が 2 層に重複 | **2026-09-12 対応**。判定を engine 側 1 箇所に寄せ、結果を `on_mouse_move(..., bool synthetic)` で session へ渡す形にした (elements_modal の `warp_issued` / `warp_target` / ±2px 照合を削除)。レイヤ座標と view 論理座標という倍率の違う 2 つの座標系へ同じ ±2 を当てていた構造が消えた。なお「踏むと直る」ことを実測できた類ではなく、食い違いの窓 (`present_scale=1/2` なら実誤差 1〜2px の範囲) を構造ごと消す修正。詳細 = [ElementsAudit.md](src/core/doc/ElementsAudit.md) §1 |
| ✅ | Elements: warp の往復誤差で warp モードが勝手に切れる — **誤報だった (2026-09-12 取り下げ)** | 実マウスに触れていないつもりの走行で `warp guard: MISMATCH (d=3〜7)` が頻発したため新規バグとして起票したが、**実際には実マウスが動いていた**。`-navlog` に warp の通し番号と `SetCursorPos` 直後の `GetCursorPos` 読み戻しを足して切り分けたところ、マウス非接触なら倍率 1/1・1/2 とも `warp landed d=0,0` が 11/11、`warp guard` は 13/13 すべて match で、往復は厳密に一致していた。誤判断の原因は、サンプルの `mousemoves` カウンタを汚染判定に使ったこと — **パネル表示中はオーバーレイがマウス移動を消費してシーンまで届かない**ので 0 のままになる。cursor-warp まわりの測定は `warp guard: MISMATCH` の有無で汚染を判定すること。診断ログは有用なので残置。詳細 = [ElementsAudit.md](src/core/doc/ElementsAudit.md) §1-b |
| ✅ | Elements: 一覧の更新コストが行数に比例する | **2026-09-12 対応**。真因は `list_rows_element::limits()` の毎フレーム全行走査だった (`view::draw` が無条件に `set_limits()` を呼ぶ cycfi 本体の作りのため、部分再描画でも木全体の limits が走る)。list の limits の戻り値は spec から計算していて子に依存しないので、この走査は純粋に副作用目的 — しかも `text_var` も一覧の «窓» も購読で更新されていて依存実装は見つからなかった。部分再描画中はダーティ矩形に掛かる行だけ一巡する形にして、**行数への比例が消えた** (us/raster: canvas 64 行 1059→304、vtile 64 行 904→93 = 約 10 倍)。実画面も 64 行が全行正しく描けることを確認済み。`list::draw` の可視判定も併せて修正済み。詳細 = [ElementsAudit.md](src/core/doc/ElementsAudit.md) §2 |
| ✅ | Elements: アトラスキャッシュに解放の口が無い | **2026-09-12 対応**。elements_modal に `atlas_cache_stats` / `trim_atlas_cache` / `set_atlas_cache_budget` を足し、TJS へ `ElementsDialog.atlasCacheStats` (辞書) / `trimAtlasCache(budget=0)` / `atlasCacheBudget` として公開。実測: 72MB ぶんのアトラスを使う画面で、**閉じても 75,497,472 バイトが 1 バイトも減らず**、`trimAtlasCache(0)` で 0 になることを確認。⚠ 表示中の画面が使っているアトラスは参照が残るので捨てられない (場面の切れ目に呼ぶ)。残件 = 案件側で «どの場面の切れ目で呼ぶか» を決めること、予算 192MB の妥当性を実案件で見ること。詳細 = [ElementsAudit.md](src/core/doc/ElementsAudit.md) §3 |
| ✅ | Elements: `text_metrics` キャッシュの全 clear | **2026-09-12 対応**。上限 (4096 件) 到達時に `cache.clear()` していたのを、直近の使用が古い順に 1/4 だけ捨てる形へ変更 (`last_use` + `nth_element`)。⚠ **デスクトップでは効果を計測できなかった** — 安定ラベル 120 + 変動 40 で上限を跨がせても、フレーム間のばらつき (平均の 1.5〜2.4 倍) が跨いだフレームの追加コスト (≒1ms) と同じ桁で埋もれる。崖が痛いのは「安定ラベルが大量 + churn がゆっくり」な通常のゲーム画面で、それは 4096 件到達まで数分かかり短い自動テストに載らない。全 clear は構造として working set を丸ごと捨てるので崖が原理的に残る一方、変更は 30 行で定常コストは不変、`measure_text` が高価な低速機では差が大きく出るはず、という理由で残す判断。詳細 = [ElementsAudit.md](src/core/doc/ElementsAudit.md) §4 |
| 中 | Elements: `text_metrics` LRU 化の効果を実機で計測する | §4 の LRU 化はデスクトップの合成シナリオでは差が出せなかった (フレーム間のばらつきに埋もれる)。**効果の確認は実案件の画面と、コンソール機 (CS) で行う。** 安定ラベルが大量にあり churn がゆっくりな画面 (メニュー / ステータス / 一覧など) を長時間出しっぱなしにして、上限を跨ぐ瞬間のフレーム落ちが消えるかを見る。`measure_text` のコストが高いコンソール機のほうが差は大きく出るはず。上限到達は「起動からの累計で 4096 種類」なので短いテストでは踏まない — 上限を実行時に下げられる口を先に足すと短時間で再現できる。詳細 = [ElementsAudit.md](src/core/doc/ElementsAudit.md) §4 |
| ✅ | Elements: 押しっぱなしガードの棚卸し | **2026-09-12 実測**。当初「#4 (離しの全インスタンス配送) が入った今 #3 (suspend 時の `st.current` クリア) は冗長では」と見立てたが**逆だった**。十字を押しっぱなしで前面パネルを開閉する 2 ケース (覆われている間に離す / ずっと押したまま) で 4 通りを測ったところ、前者はどちらか一方で防げるが、**後者は #3 だけが防ぐ** (#4 は離しが発生しないので原理的に無力)。→ **#3 が主、#4 は狭いレース向けの二重化**として両方残し、誤解を招いていた #4 のコメントを実態に合わせて修正。★ハーネスの教訓: 最初は 4 通りすべて 0 で、グリッドが端で clamp してフォーカスが止まるため暴走が観測できていなかった (`focus_wrap: true` で陽性対照が取れた)。**壊しても壊れない検査は検査になっていない**。★ビルドの罠: `src/core/build/` と umbrella `build/` の 2 ツリーがあり、`cd src/core` からビルドすると起動側の exe が古いまま — 一度誤結論を出した。詳細 = [ElementsAudit.md](src/core/doc/ElementsAudit.md) §5 |
| ✅ | Elements: リピート周期が一本化されていない | **2026-09-12 対応**。`-paddelay` / `-padinterval` が明示指定されたときだけ Elements の軸リピート既定へ流す (`overlay_session::set_axis_repeat_default` を `start()` 前に呼ぶ。engine 側は `BuildSession` が起動オプションを読む)。優先順は **画面 JSON > 起動オプション > `input_defaults.jsonc` > 組込既定**。未指定なら従来どおりで既定の操作感は不変。実測で、画面指定なしは 234→608ms と追従し、画面指定ありは 225→217ms で不変 = 優先順を実証。キーボードの矢印は OS のリピートのまま (テキスト入力と同じリズムが期待値) とし、「キーボードとパッドで送り速度が違う」ことは仕様として受け入れる。CommandLine.md / optiondesc*.json (4 言語) / elements_modal README にも反映。詳細 = [ElementsAudit.md](src/core/doc/ElementsAudit.md) §6 |
| 【検討中】 | Elements: リピート «処理» そのものの統合 | §6 で揃えたのは設定値だけで、リピートを作る場所は 3 系統 (キーボード=OS / 十字・スティック=elements のタイマ / VK_PAD*=engine) のまま。**案 A (エンジンが全部作る) はそのままでは成立しない** — engine のリピート生成器はボタン状態からしか作らずスティックが対象外で、寄せると「十字=engine クロック / スティック=elements クロック」と今より不統一になる。**案 B (elements が全部持ってエンジンへ流す / エンジンの現行処理は消す) は成立しない** — パッドのキーリピートはダイアログが 1 枚も開いていない状態でもゲーム側 TJS へ届く必要があり、elements が権威だと UI 非表示中にリピートを作る主体が居なくなる。また elements は krkrz 非依存の汎用ライブラリなので、エンジンのコア入力がそれに依存するのは依存の向きとして逆。**案 C (推奨) = スロットル**: ブリッジが `on_key_down` に repeat フラグを渡し (elements 側には `key_action::repeat` が元からある)、view がナビキーの repeat に `axis_repeat` と同じ delay/rate を当てて早すぎる分を**捨てる**。生成せず落とすだけなので暴走経路が増えず held 状態も不要。制約は「OS より遅くはできるが速くはできない」。規模はブリッジ 1 引数 + view 30 行程度。したがって**完全統合するなら «エンジンが権威» しかない**。ただし (1) エンジンが持てるのはリピートのクロックまでで、スティックの value モード (倒し量連動 / デッドゾーン) は生の軸値が要るので elements に残る = 「送りはエンジンが刻む / 軸値は従来どおり流す」の二本立て、(2) elements 側の機構は消さず «ホストが駆動するモード» として切れるようにする (他ホストから使う汎用ライブラリなので)、の 2 条件付き。**エンジン側に足りないのは «軸値からリピートを合成する処理»** — 現行の `tTVPKeyRepeatEmulator` はボタン状態からしか作らない。デッドゾーンと倒し量連動レートの規則を elements から移設するのが実質の作業量。着手するなら §5 のガード整理の後が安全。詳細 = [ElementsAudit.md](src/core/doc/ElementsAudit.md) §6 |
| ✅ | Elements: フェイスボタン 2 系統配送を仕様として明記 | **2026-09-12 対応**。elements_modal README の `pad` 一覧 / `doc/ElementsDialog.md` / umbrella `doc/topics/core/gamepad.md` に明記。gamepad.md には「1 回の押下で両系統のキーイベントが届く」ことは元々書かれていたので、**その帰結 (同じ物理ボタンに両系統を割り当てると 1 押しで 2 回発火する)** を追記した。併せて画面 JSON の pad バインドを build 時に走査し、刻印基準 (`a`/`b`/`x`/`y`) と位置基準 (`face_*`) の併用に注意ログを出すようにした。⚠ どの刻印がどの位置かはコントローラ依存 (任天堂系は A が右・B が下) なので「`a` と `face_south` が同じ」とは限らず、静的には «両方使っている» ことまでしか言えない — 断定せず注意に留めている。詳細 = [ElementsAudit.md](src/core/doc/ElementsAudit.md) §7 |

### エンジン基盤

| 優先 | 課題 | 内容 |
|---|---|---|
| ✅ | 仮想カーソル位置の導入 (実カーソルを直接動かすのをやめる) | **2026-09-12 実装 (第一段)**。`common/visual/VirtualCursor.h` を追加し、ウィンドウ実装が 1 つずつ持つ。`OnMouseMove` (実マウス) が上書き / `SetCursorPos` は実カーソルと同時に揃える / 新設の `SetVirtualCursorPos` は仮想だけ / `GetCursorPos` は仮想を返す。読み出しは `Layer.cursorX/Y` → LayerManager → LayerTreeOwner → DrawDevice → `Window->GetCursorPos` の一本道だったので、ウィンドウ実装を直すだけで全読み手が追従した。**Elements の cursor-warp は実カーソルを触らなくなり、echo 判定 (engine の `warp_expect_*` と session の `synthetic` 引数) は両側から撤去**。`Agent` のマウス注入は元から form 経由なので自動的に仮想位置のみになった。効果: シナリオ 1 でキー 12〜14 回の注入に対しフォーカス移動が **5/6 → 13/15** (移行前は warp の合成 move が nav 種別を mouse へ倒して大半が流れていた)、`warp guard` ログは 0 件。派生で **`-ignoremouse` / `Agent.ignoreRealMouse`** (実マウス入力を捨てて Agent 注入だけ通す) も追加 — 「人がマウスに触らないこと」という測定の運用制約を外せる (§1-b の誤起票の再発防止)。**第二段も 2026-09-12 に完了**: クリック時に実座標で仮想位置を揃える / `::GetCursorPos` 直呼び 5 箇所を精査し**迂回していた 3 つ (マウスキー機能の位置読み ×2・移動 ×1) を仮想へ寄せた** (残る 2 つは「隠してから実マウスが動いたか」の判定で実カーソルが正しい) / `mcsTempHidden` は機構そのままで古い前提のコメントを訂正 / ヒントは OS ツールチップが実ポインタ追従・IME はキャレット追従・カーソル形状はナビ中は非表示、と個別に確認。詳細 = [VirtualCursor.md](src/core/doc/VirtualCursor.md) |
| ✅ | 動画のレイヤ再生 (vomLayer) の 4 件 | **2026-10-01 報告・同日修正** (movie-player `435ba0c` / src/core `f0f2a5b4`)。①webm 再生中に CPU 1 コアが張り付く = movie-player のコアスレッドが `yield` だけで回るビジーループ → 何も進まない回は次フレームの表示時刻まで待つ (Windows は高分解能待機タイマ + メッセージ到着イベント)。8fps 素材で 102% → 0〜2% ②layer モードの mp4 / mpg のループが 2 周目で止まる = 終端 (`stEnded`) からの `Rewind()` が再生へ戻していなかった ③ループで最終コマの表示時間がほぼ 0 = webm・mp4・mpg とも最終フレームの表示開始で終了していた → 1 フレーム分表示してから終了 ④コマ 0 の `onFrameUpdate` が来ない = `Play()` 直後の `ClearWndProcMessages()` が食べていた / 単発終了後にコマ 0 へ戻る = 停止・終了で古いフレームを再通知していた。ついでに webm ループの `perLoop` が 1 周 2 回出ていたのも修正。同日、残っていた mp4 のコマ番号 +2 (MF のタイムスタンプがエンコーダ遅延分から始まる → 先頭フレームを起点に) と、音声あり webm のループで 2 周目が止まる件 (音声の時計が sink の通算の再生済みサンプル数を足していた → 起点バッファからの差に。一時停止 → 再開でコマが飛ぶ件も同じ原因) も修正。SSOT = [MovieMFMigration.md](src/core/doc/MovieMFMigration.md) 「レイヤ再生 (vomLayer) の 4 件」 |
| ✅ | SDL 版 `VideoOverlay` のループ / コマ番号 / 先頭コマ通知 | **2026-10-01 対応** (src/core `3d1cd510` / movie-player `71c2b52`)。`generic/visual/VideoOvlImpl.cpp` は `SetLoop` が空 (1 周で stop)、`onFrameUpdate` のコマ番号が常に 0、新しく開いた webm の先頭コマが通知されなかった (修正前から)。ループ = `CheckUpdate` で終端を検出したら `Seek(0)` + `Play()` + `perLoop` / `iTVPMoviePlayer::FrameRate()` を足してコマ番号・fps・総コマ数を実装 / generic ラッパの `Play()` が未配送なら先頭を出し直す / pl_mpeg も巻き戻しと最終コマを WINVER と同じに。movie-player はシークで同じ絵を通知し直さない (ループ時に偽の stop が出ていた)。→ [MovieMFMigration.md](src/core/doc/MovieMFMigration.md) |
| ✅ | `VideoOverlay` の再生矩形 (`setPos` / `setSize` / `setBounds`) | **2026-10-12 に対応** (src/core `303aaaa6` / `5a92a7ec`)。調査で、SDL 版だけでなく WINVER の presenter 経路 (BasicDrawDevice が動画を描く既定の経路・HW 再生を含む) も矩形を無視して画面全体に描いていたと分かった。矩形はプライマリレイヤ座標で持ち、ゲーム画面の表示矩形へ写して描く。未指定の間は従来どおり画面全体、指定するとゲーム画面の上へ重ねる。初期値は WINVER と同じ 0,0,320,240。SDL 版 (SDLDrawDevice / SDLOGL / OGL)・WINVER (CPU / HW)・ブラウザ版 (`<video>` の位置) で確認。GPU 版 (GPUDrawDevice、Canvas の上へ重ねる場合を含む) も確認。SSOT = [MovieMFMigration.md](src/core/doc/MovieMFMigration.md) 「overlay 動画の表示位置・大きさ」 |
| ✅ | 文字の縦位置 (baseline) を GDI と揃える | **2026-10-19 対応** (src/core 8552c8e7 / 2182df8e、glyphware 5cd6a5a)。WINVER の GDI 経路は baseline に `otmAscent` (= OS/2 `sTypoAscender`) を使うが、FreeType 経路 (`tFreeTypeFace::GetAscent()`) と glyphware 経路 (`GlyphwareFontRasterizer`) は hhea の `ascender` を使っていたため、源柔ゴシック (1101/881)・源ノ角ゴシック (1160/880) のように hhea の方が大きいフォントで SDL / CS 版の文字が GDI より 0.2〜0.28em 下に描かれていた。両経路とも **sTypoAscender 優先 (OS/2 が無い / 0 なら hhea)・四捨五入** に統一 (glyphware は `LineMetrics::typoAscenderUnits` を追加)。源ノ角ゴシック B の 16/24/32/48px で FreeType / glyphware の字面上端が一致 (0/0/1/1px、GDI は 1〜2px)。⚠ 全 SDL / CS 案件の文字が上へ動く (旧値に合わせた座標補正を入れている案件は外す)。drawShapedText 系 (GlyphwareText) と Elements は独自の行送りなので対象外 |
| ✅ | `Canvas.drawTextureAtlas` が Texture を上下逆に描く | **2026-10-19 対応** (src/core 1bc98dd7)。uv が Offscreen (FBO、ボトムアップ) 前提の `(th - top) / th` だけで、Texture (トップダウン) を渡すと 切り出し位置が上下で鏡写しになり絵も上下逆になっていた (GPU モードの画像の一部表示レイヤで立ち絵が逆さまに出た)。渡されたのが Offscreen かどうかで v の向きを切り替える。同じ Offscreen 前提の式が残っていた `Canvas.draw9Patch` (OpenGL 版) も、実際に描いて上下逆を確認したうえで トップダウンの式に直した (GPU 版と同じ寄せ方。上半分赤・下半分青のテクスチャで drawTexture と同じ向きになることを確認) |
| 中 | Layer / Bitmap / ImageFunction の統合 | ImageFunction の API 二重化と、プラグインが Bitmap を扱えない問題 (Layer 参照 26 ファイル) の再整理。**方針決定済 = P1 (tp_stub 共通アクセス口) → P2 (Bitmap へメソッド追加・ImageFunction は shim 化) → P3 (プラグイン対応) → P4 で共通基底 `ImageBuffer` の要否を判断**。B案はプロトタイプ実測済み (パッチ同梱)。着手は後日。SSOT = [ImageBufferUnification.md](src/core/doc/ImageBufferUnification.md) |
| ✅ | GPU 版 Canvas の `endEffect` に opacity 引数が無い | **2026-10-15 に対応** (src/core `6a2ef2a4`)。OpenGL 版へ `endEffect(commands, opacity)` を足した (`e5e0d390`) のに続き、GPU 版 (`GpuCanvasIntf`) も合成用の組み込みシェーダ `clip_mask` に `a_opacity` を足して対応 (マスククリップの合成は 1.0 のまま)。組み込みのパック (SPIR-V / DXIL) は作り直し済み。GLCompositor で読み戻して OpenGL 版と同じ画素になることを Vulkan・D3D12 で確認。⚠ 機種専用形式 (家庭用機) のパックは機種側のビルドで作り直しが要る。2026-12-22 に家庭用機 2 機種の実機で同じテストの値が一致することを確認。2026-12-23 に残る 1 機種でも一致を確認 (残りは実際の立ち絵での確認だけ)。SSOT = [CanvasGPU.md](src/core/doc/CanvasGPU.md) «今後の方向» 1 |
| 中 | DrawDevice overlay 描画口の汎用開放 | `PostRenderCallback` の tp_stub 公開 + WINVER 対応 (小) / dialog renderer の painter リスト化 (大) |
| 中 | Emote/Motion リソースマネージャの共有 (再読込の削減) | `data/system/AffineSourceMotion.tjs` の `SimpleEmotePlayer` はプレイヤー生成のたびに `MotionResourceManager` を new しており、リソースキャッシュ (`Motion.ResourceManager`、既定 20MB、`motionCacheSize` で可変) が効かず、立ち絵 psb (数十 MB) を表示/アクションのたびにフル再読込している。**アクション毎のカクつきと、メモリ枯渇 (特に 32-bit) を招く**。ウィンドウ単位で 1 つの ResourceManager を共有すれば解消するが、単純な共有化 (window に持たせて addRef/共有) を試すと **emoteplayer プラグイン内部 (`V2Unlink`) が AV で即死**した — 複数 `EmotePlayer` が同一 ResourceManager を参照する構成をプラグインが想定していない疑い。**要調査**: (1) `Motion.ResourceManager` / `EmotePlayer` の参照所有モデル (unload が他プレイヤーの参照中リソースを解放していないか)、(2) 共有可能にするためのプラグイン側 IF、(3) 併せて `SwitchEmotePlayer` の base 別プレイヤーも同一 psb を二重ロードしていないか。回避として `motionCacheSize` 拡大 + 32-bit の pool 縮小 + LAA で当座の枯渇は解消済み (別項)。実機再現は E-mote 立ち絵のアクションが連続する場面 |
| 中 | 固定長パスバッファ (`MAX_PATH`) の全体点検 | `common/utils/DebugIntf.cpp:533` に `tjs_char filename[MAX_PATH]` へ `Application->ExePath()` を長さ検査なしで `TJS_strcpy` している箇所がある (`TVPTJS2StartDump`)。Windows のパスは `MAX_PATH` を超えうるので、**同種の固定長バッファ + 無検査コピーが他にどれだけあるかを全体で洗い出し**、`tjs_string` / `ttstr` 化するか長さチェックを入れる。2026-08-19 の設定ファイル調査中に発見 (この件自体は今回の変更とは無関係の既存コード) |
| 低 | プラグイン横断のリソース消費収集 IF | 命名規約 `getResourceUsage()` の策定から。ライセンス収集 IF と同じ枠組み |
| 低 | 縦組みの組版拡張 (ルビ / 縦中横 / 圏点 / 割注 / 字取り・段組・傍線) | `Layer.drawVerticalTextArea` の対応範囲は本文の組版のみ。ルビ等は行の中へ**入れ子の組版ボックス**を埋める話で、`LineItem` の拡張と入力マークアップ (本文文字列 1 本では表現できない) の設計がセットになる。段組は「入りきらない列を次へ渡す継続位置」、傍線は縦組み固有の位置決めが要る。必要になった時点で層から決める。SSOT = [FontEngine.md](src/core/doc/FontEngine.md) 「縦組み (drawVerticalTextArea) の未対応」 |
| 中 | 2D メッシュ版 (Live2D / モーション系) と GL 版の機能差を詰める (モザイク・オフスクリーン合成ほか) | 2026-12-10 に本体の 2D メッシュ描画口を OpenGL ES 版にも実装し、Live2D・モーション系の 2D メッシュ版の DLL が GPU モードと OpenGL ES 版の両方の本体で動くようになった。ただし **OpenGL ES 版の本体では今の GL 版を既定のまま維持する** (2026-12-10 決定)。2D メッシュ版に無いもの: Live2D のモザイク (独自拡張)・Cubism 5.3 以降のオフスクリーン合成 (今は近似)・マスクの縁 (2 値)、モーション系のバッファ合成・ソースキャッシュ・圧縮テクスチャ、両方の GL コンテキストの復帰。**特にモザイクとオフスクリーン合成は描画口の形 (描画項目の種類) を広げる話で、GPU モード・OpenGL ES 版・kzgpu の関数表すべてにかかるので、着手前にすり合わせる**。SSOT = [CanvasGPU.md](src/core/doc/CanvasGPU.md) «2D メッシュ版と GL 版の機能差» |
| 低 | Elements の ThorVG 文字ブリッジを glyphware 共通のヘッダーへ乗せ替える | glyphware master `21dc2af` で、ThorVG の `TvgGwBridge` を glyphware で埋める処理がヘッダーのみの `include/glyphware/TvgGwBridge.h` になった (glyphware 本体は ThorVG に依存しない。中身は本体の `common/visual/elements/GlyphwareTvgBridge.cpp` と同じ作りで、pixel size = upem に固定し呼び出しごとに張り直す)。乗せ替えるには `external/glyphware` を更新し、`glyphware::TvgBridgeHost{ resolve, user }` の resolve を `TVPGlyphwareFaceForToken` の包みにして `installTvgBridge` / `makeTvgBridge` を使う。吉里吉里固有の部分 (`TVPSetFontTvgBridgePointer` でプラグインへ表を渡す口・インストーラ) は残す。ほかのエンジンでは乗せ替え済みで、乗せ替えの前と後で画面が一致することを確認済み。「本体から ThorVG を外す」を進めるならブリッジごと要らなくなる |
| 中 | FreeType 側のフォント名指定を GDI と揃える | `Font.addFont` で足したフォントが、GDI では通る名前 (日本語名・Regular 以外の書体のファミリ名・フルネーム) で引けず、ゲーム側が GDI 用と FreeType 用の名前を持ち分けている。name テーブルの名前を別名として登録する案を軸に、同名ファミリの選び方と戻り値の互換を検討する。「フォントラスタライザを glyphware へ一本化」の前提。SSOT = [TODO-fontname.md](TODO-fontname.md) |
| 中 | OS フォントの文字単位フォールバック + iOS / Android の OS フォント列挙 | 2026-09-30 に「OS のフォントを名前で引ける」まで対応 (SDL 版ほか: Windows = DirectWrite / Linux = fontconfig、`generic/environ/SystemFontList.cpp`。macOS = CoreText は 2026-12-22 に対応)。残り: **(B-1) 連鎖のどのフォントにも無い文字を OS に問い合わせて補う** (DirectWrite `IDWriteFontFallback::MapCharacters` / fontconfig `FcFontSort` + charset。現状は U+FFFD で描く) / **(B-2) iOS の CoreText と Android の `ASystemFontIterator` (API 29+) で同じ名前登録**。B-1 は結果が実行環境で変わるので、既定で入れるか (`-systemfont` で切るか) を決めてから。SSOT = [FontEngine.md](src/core/doc/FontEngine.md) 「OS のフォント」 |
| ✅ | layerExVector が本体のフォントを使えるようにする | **2027-01-01 対応**。`new GdiPlus.Font(名前, …)` に、本体の登録名・OS のフォント名・パス・可変軸つきの名前・カンマ区切りの並びを指定できる。見つからなければ本体の既定のフォント。足りない字は loadFont したもの → 本体の既定の順に補う。`loadFont` は本体の共有バッファを使い、二重に載らない。あわせて、`unloadFont` のあと同じ名前で描くと落ちる不具合を修正 (ThorVG は登録した名前を外せず、解放済みのデータを読んでいた)。ThorVG の fork は変更なし。Windows x64 で、既存の描画と Lottie の文字が変更前と画素単位で同じことを確認。Linux・macOS・iOS・Android でもビルドでき、ブラウザ・Linux で表示を確認 (家庭用機の構成には入っていない)。SSOT = [FontEngine.md](src/core/doc/FontEngine.md) «ThorVG "gw" テキストローダ連携» |
| 低 | フォントエンジンの未対応 (計画) 4 件 | ①収録範囲を使った**言語別フォールバックの自動選択** (Elements は宣言式の `font_languages` で対応済みだが `Layer.drawText` / `Font.face` 側は未対応) ②圧縮 cmap/bitset による包含判定の最適化 ③`TVPGetAllFontList` へメタデータ名を合流 (設定 UI のフォント一覧反映) ④システムフォント全列挙 (`allowSystem`) の検索統合。SSOT = [FontEngine.md](src/core/doc/FontEngine.md) 「未対応 (計画)」 |
| 低 | 実行中にウィンドウのアイコンを差し替える口 (`Window.setIcon` 相当) | 本体には相当する口が無い (WINVER は windowEx プラグインの `setWindowIcon` / `resetWindowIcon` で可能)。WINVER には `DpiIcon` クラス (DPI に合わせた大きさで設定) があるが WINVER 専用なので、**SDL3 版と CS 機には実行中にアイコンを替える手段が無い**。入れるなら本体の Window にメソッドを足す (WINVER は `WM_SETICON`、SDL3 は `SDL_SetWindowIcon`)。引数は画像ストレージかレイヤ。常にフルスクリーンの機種では何もしない。windowEx から外した残りの機能 (Win32 固有の見た目 / IME / 小物) は移さない方針。経緯 = [WindowState.md](src/core/doc/WindowState.md) 8 章 |
| 中 | SDL 版で GLES3 経路が有効になった影響を各機種で確認する | 2026-10-06 まで SDL3 経路は `TVPOpenGLESVersion` が常に 200 で、`GLTexture` の GLES3 経路 (`GL_UNPACK_ROW_LENGTH` の部分転送 / 3.2 以上の `glCopyImageSubData` / ミップマップ生成) が一度も通っていなかった。`InitGLES` で実際の版を入れるよう直した (src/core `33a92114`) ので、**Windows SDL 版 (ネイティブ ES / ANGLE)・Android・wasm (WebGL2 = 3.0)・Steam Deck で初めてこの経路を通る**。確認済みは Linux (Mesa, GLES 3.2) と **Windows SDL 版 (2026-10-15)**: Linux は `-demotest -demotestcap` の全 24 シーンと GL Canvas 全 5 ページ (当時) で表示崩れ・GL エラーなし。Windows はネイティブ ES (GLES 3.2、`openGLESVersion`=320) と ANGLE (`-forceegl=yes`、3.2 / 3.1 が EGL_BAD_MATCH で 3.0 に落ちる) の両方で、全 24 シーン完走 (`@demotest:ok`) と GL Canvas 全 7 ページ (マスク / ステンシルクリップ・ポストエフェクト・GLCompositor を含む) の表示が一致し、GL エラーなし。**残りは Android・wasm (WebGL2)・Steam Deck**。WINVER は EGLContext が先に 200/300 を入れた後で実際の版に上書きされる (ANGLE D3D11 なら 3.0/3.1 なので `glCopyImageSubData` には入らない) |
| ✅ | `TJS_64BIT_OS` が gcc / clang では定義されない | **2026-10-06 対応** (src/core `051c7691` / tp_stub `8e39fd2`)。`__LP64__` / `_WIN64` で定義。SDL3 のプラグインフォルダは CMake のインストール先と同じ規則 (`plugin64/` は Windows 64bit だけ) に固定したので Linux は `plugin/` のまま。起動ログに `pluginPath:`、Linux 等で `plugin64/` があれば警告。**有効になった TLG6 の SSE2 デコードに、幅が 8 の倍数でない画像で崩れる + 行末からはみ出して書くバグがあった** (端数ブロック用の Generic まで SSE2 版に差し替えていた。MSVC x64 では以前からこの状態) → Generic は C 版に戻して修正 (src/core `f327fe65`)。ノイズ・グラデーション・実画像を TLG6 / TLG6(24bit) で保存→読み戻しし、SIMD 有効/無効とも全画素一致を確認 |
| ✅ | Windows x64 で TLG6 の修正を確認する | **2026-10-08 に WINVER x64 (MSVC) で確認**。幅が 8 の倍数でない 19 サイズ (1x1〜1023x5) と対照の 8 の倍数 3 サイズ × ノイズ (α付き) / グラデーションを TLG6・TLG6(24bit) で保存→読み戻しし、88 項目すべて全画素一致。SIMD 有効 / `-cpusimd=no` / 再実行で結果も同一。修正 (`f327fe65`) を一時的に外したビルドでは、8 の倍数でない幅が全件崩れ (72 件)、終了時に異常終了 (はみ出し書き込みによるヒープ破壊) も再現したので、確認方法が不具合を捉えることも確かめた。既存タイトルでの報告の有無は未確認 |
| 低 | MSVC arm64 で `TJS_64BIT_OS` が定義されない | MSVC 分岐は `_M_X64` だけを見ているため、`arm64-windows(-win)` の 64bit 版でも未定義。win32/ の 64bit 分岐 (`Application.cpp` / `SysInitImpl.cpp` / `DetectCPU.cpp` 等) とプラグインフォルダ名に影響しうる。x86 専用の分岐 (`DetectCPU.cpp` 等) が混ざっているので、`_M_ARM64` を足すなら各使用箇所を見てから。Windows arm64 実機での確認が前提 |
| ✅ | Direct2D 描画デバイス (全画面ストレッチ) の標準化 — **見送り (2026-12-08)** | 旧系統 (makeworld 系) の案件の一部が、案件側で `DrawDeviceD2Dv2.dll` (ソース = plugins の `drawdeviceSet/direct2d`) をリンクして、全画面時に縦横比を無視して引き伸ばす表示をしている (`destRect` / `sourceSize` を設定して `recreate()`、動画の表示矩形も合わせて差し替え)。この DLL は **32bit 版しか無い**ため 64bit 版の本体では読めず、現状は案件側で `System.exeBits != 64` のときだけ読む回避 (64bit は標準の DrawDevice で縦横比維持)。同等の機能 (全画面ストレッチ表示 + 動画矩形の追従) を本体標準の DrawDevice に取り込むか検討する。取り込めたら、使っている案件は新しい本体へ入れ替え、案件側の DLL リンクと回避を外していく想定。2026-12-08 起票。**同日 見送り**: D2D 系一式を調べたところ、新しい版 (D2Dv1x 以降) は D3D11 + DXGI スワップチェーン上で画像を拡大描画するもので、D3D11 化済みの BasicDrawDevice と同じ層の処理。描画経路として足す意味は無く、固有機能 (`destRect` / `sourceSize`、複数プライマリレイヤの合成、`present()`) の吸収も今は行わない。64bit は案件側の回避 (標準 DrawDevice で縦横比維持) のまま。再検討するなら、本体の静的プラグイン登録に `DrawDeviceD2D` 系の名前を載せれば案件の `Plugins.link` を DLL 無しで通せる |

### ビルド・運用

| 優先 | 課題 | 内容 |
|---|---|---|
| ✅ | Linux で ncbind プラグインを 2 本読むと abort | inline static な ncbAutoRegister::_top が STB_GNU_UNIQUE で公開され、プラグインをまたいで 1 つにまとまっていた (vector_demo = layerExVector + layerExImage で発覚)。2026-10-19 に krkrz_plugin() で Windows 以外の共有プラグインを hidden visibility にして解消 (tp_stub 35ef31a / src/core 4aac7ad5)。sniper で 26 本の _top が 0 件・最小再現 rc=0・ギャラリー 22 シーン ja / en ok・GLIBC 上限 2.30 のまま。macOS (x64-osx) でも同じ衝突が起きていた (2 本目の link が「Already registerd class」で失敗。dyld がプラグイン間の weak シンボルをまとめるため) のが解消、24 本の dylib で V2Link / V2Unlink の公開を確認・demotest 22/22 ok |
| ✅ | macOS: `-drawdevice=sdl` で起動すると GL シーンへ切り替えられない | 仕様上の非対応 (CommandLine の -drawdevice の項に記載済み)。原因は SDL_Renderer (metal / software) の作成時に SDL がウィンドウを作り直して SDL_WINDOW_OPENGL を外すこと (Windows の direct3d11 は作り直さないので通る)。2026-10-19 にメッセージを明確化: GL コンテキスト生成前にフラグを見て TVPWindowNotOpenGL で止める |
| ✅ | macOS: Window.width / height (外形) にタイトルバーが含まれない | SDL 3.4 の Cocoa バックエンドは SDL_GetWindowBordersSize が未実装 (Windows / X11 のみ) で、外形 = inner になっていた。2026-10-19 に `sdl3/environ/macwindow.mm` で NSWindow の frame と内容領域の差から求めるようにして解消 (src/core bf80e640。起動ディスプレイの作業領域への寄せも同じ値を使う)。Mac で -dpiscaling=no は差 56 px・yes は 28、setSize / setInnerSize の往復とフルスクリーン中の差 0 を確認。Wayland は引き続き枠 0 |
| ✅ | macOS: .app 内でプラグインが見つからない | .dylib は `krkrz.app/Contents/MacOS/` に置かれるが、検索先が `Contents/Resources/` (SDL_GetBasePath) だった。2026-10-19 に実行ファイルのパスを `_NSGetExecutablePath` で取り、そのフォルダをプラグインの検索先にして解消 (src/core bf80e640)。Mac で layerExVector / layerExImage / extrans / extNagano が読まれ、demotest 22/22 ok (transition_demo 21 種) |
| ✅ | macOS: layerExVector を読むと終了時に abort | exit() の静的破棄で tvg::Inlist<LoadModule> → GwLoader::~GwLoader → GwFontManager::retire が、先に破棄済みの mutex を lock して std::system_error (mutex lock failed)。2026-10-19 に ThorVG (wtnbgo fork) の GwFontManager と mutex を破棄しない形にして解消 (thorvg 1f709928、layerExVector / Elements の両方の ThorVG)。Mac で正常終了・クラッシュレポートなしを確認 |
| ✅ | 日本語版 MSVC でヘッダの依存関係が記録されない (ninja) | ビルドログに「メモ: インクルード ファイル:」がそのまま出る = ninja が /showIncludes の日本語表示を認識できず、ヘッダを変えても依存する cpp が再コンパイルされない。2026-10-19 に elements_modal (parse_from_string) と MsgImpl.cpp (新メッセージ) で古い obj が残りリンクエラーになった。**2026-10-27 対応**: 接頭辞は configure した環境の言語で焼かれるので、configure とビルドで環境の言語が違うと食い違っていた (2026-09-26 の文書にあった «presets に VSLANG を入れた» は実際には入っておらず、`cmake --build <dir>` には効かない形でもあった)。`src/core/cmake/MsvcEnglishOutput.cmake` で、project() 前に `VSLANG=1033` を立て (測定を英語に)、コンパイラを `cmake -E env VSLANG=1033` 経由で起動する (どの経路のビルドでも英語に)。標準ツールの ExternalProject にも渡す。日本語 (VSLANG=1041) の環境で x64-windows をフルビルドして showIncludes の漏れ 0・`WindowIntf.cpp.obj` の依存 66 件、`WindowIntf.h` を触ると 33 本が再コンパイルされることを確認。以前に日本語で configure した build ディレクトリには configure 時に警告を出す (直し方 = [WindowsBuildDeps.md](src/core/doc/WindowsBuildDeps.md)) |
| ✅ | 共有プラグインが静的リンクしたサードパーティのシンボルを公開している | krkreffekseer / minizip / sigcheck (Linux)、krkr_richtext / krkrthreepp / krkreffekseer / clipfile / psdfile 等 (macOS) が静的リンクしたライブラリのシンボルを数十〜数千個公開したまま。同じライブラリを 2 本のプラグインが別々に静的リンクすると同種の衝突が起き得る。**2026-10-27 対応**: `krkrz_plugin()` (src/core と plugins の tp_stub の両方の `krkrz.cmake`) で、Linux はバージョンスクリプト (`V2Link` / `V2Unlink` だけ global、`local: *`)、macOS は `-exported_symbol` で公開を 2 つに絞った (`--exclude-libs` より確実に、プラグイン外から来たオブジェクトも含めて絞れる)。sniper SDK でビルドし、26 本すべてで公開シンボルが `V2Link` / `V2Unlink` の 2 個になったこと、コンテナ内で 25 本を読み込めること (読めない krkr_richtext は下の既存の問題) を確認。⚠ **macOS は未確認** (Mac で `nm -gU <dylib>` が 2 個になることと、demotest を見る)。調べる途中で既存の問題を 2 つ見つけたので別項目にした (「Linux: krkr_richtext が png 未解決で読めない」「Linux: プラグインのフレームを越える例外で abort」) |
| ✅ | Linux: krkr_richtext が読めない (png 等が未解決) | sniper ビルドの `libkrkr_richtext.so` に `png_create_read_struct` ほか png 23 個と bz2 / brotli / zlib の関数が未定義のまま残っており、`Plugins.link` が `undefined symbol` で失敗する。FreeType (静的) が要求するライブラリがリンクされていないと見られる。公開範囲の制限 (2026-10-27) を外してリンクしても同じなので、それ以前からの問題。**2026-10-27 対応**: リンク順の問題だった。HarfBuzz (umbrella の `cmake/CommonExternals.cmake` で FetchContent) は `freetype` ターゲットが無いと `include(FindFreetype)` で探し、vcpkg の差し替えを通らないので libfreetype.a を依存 (png / bz2 / brotli / zlib) 抜きで載せていた。GNU ld は静的ライブラリを前から 1 回しか見ないため、harfbuzz の後ろで取り込まれた FreeType の png 等が未解決で残った。HarfBuzz を取り込む前に vcpkg の `freetype` ターゲット (依存込み) を `find_package` で用意して解消。sniper コンテナで 26 本すべて読み込めることを確認。Windows (x64-windows) のビルドも確認 |
| ✅ | Linux: プラグインの中から投げられた例外で abort する | 例: `Scripts.evalJSONStorage("無いファイル")` (json プラグインが本体の `TVPThrowExceptionMessage` を呼び、例外がプラグインのフレームを越えて本体へ戻る) を try / catch で囲んでも、catch に届かず `Aborted` で終了する (sniper SDK のビルドで再現)。プラグインを通らない例外 (`Plugins.link` の失敗など) は捕まる。公開範囲の制限 (2026-10-27) を外したリンクでも同じなので、それ以前からの問題。libstdc++ / libgcc を exe とプラグインの両方に静的リンクしている構成 (GLIBCXX 依存を持たないための方針) で、例外の型情報や巻き戻しの仕組みが 2 組あることが疑わしい。プラグインのエラー処理が全部これに当たるので影響が大きい。**2026-10-27 対応**: gdb で見ると、exe の unwinder (`_Unwind_RaiseException_Phase2`) がプラグインの `__gxx_personality_v0` を呼び、それがプラグイン側の複製の `_Unwind_SetGR` で abort していた (unwinder の複製の混在)。sniper の gcc-14 は libgcc を常に静的に使い `-shared-libgcc` も効かないので、本体と `krkrz_plugin()` で `libgcc_s.so.1` を直接リンクして unwinder を一本化 (libstdc++ は静的のまま = GLIBCXX 依存なし、要求は `GCC_4.2.0` まで)。sniper コンテナで例外が catch に届くこと、25 本のプラグインの読み込み、GLIBC ≤ 2.30 の維持、`-demotest` 全 24 シーン ok を確認。Steam Deck 実機 (SteamOS 3.8.16) でも `-demotest -demotestcap` 全 24 シーン ok と例外の捕捉を確認。SSOT = [LinuxBuild.md](src/core/doc/LinuxBuild.md) «libgcc_s.so.1 への依存» |
| ✅ | 多言語化: デモ用 i18n 基礎ライブラリ + 実効表示言語の公開 | **2026-10-19 に完了**。`demolib/demo_i18n.tjs` (Elements の `strings` と同じ形の表を共用) と `System.uiLanguage` / `uiLanguageCandidates`。coretest_legacy 以外の全デモを日英対応し、埋め込みデモへ `?language=` を渡すところまで。SSOT = [TODO-i18n.md](TODO-i18n.md) A・B |
| ✅ | 多言語化: 公開ドキュメントの英語版 | **2026-10-19 に完了** (以後は追従のみ)。mkdocs-static-i18n (接尾辞方式 `*.en.md`) + reference は JSON の翻訳カタログから生成 + 訳の鮮度チェック (`tools/docgen/check_translations.py en`)。2026-10-27 時点で手書き 106 / 106 ページ・reference 3426 / 3426 項目が訳済み。SSOT = [TODO-i18n.md](TODO-i18n.md) C |
| ✅ | krkrlive2d のドライバソースを版固定取得へ | ドライバ側 CMake がローカルパス (`LIVE2DLIB_FOLDER` / `CUBISM_SDK` 等) を直接参照する作りで、そのフォルダの版がずれると **umbrella の configure ごと失敗する** (実例: ドライバが `find_package(minizip)` を要求する版になり、本体 vcpkg マニフェストに minizip が無くて configure 不能)。 版を固定して fetch する形へ直すまで、`CMakeLists.txt` の `CUBISM_SDK` ブロックをコメントアウトしてビルド対象から外してある (2edc380)。 直したら除外を戻す。**2026-10-27 に除外を戻した**: プラグイン側がドライバ (wtnbgo/live2d) を既定で GitHub から取得し、ドライバの依存 (CubismNativeFramework / CubismNativeSamples / KTX-Software) をサブモジュールにした (minizip-ng はタグ指定で取得) ので、ローカルフォルダの版ずれは起きなくなった。外部参照は Cubism Core (環境変数 `CUBISM_SDK_CORE`) だけで、umbrella はこれが設定されているときだけビルドする (旧 `CUBISM_SDK` から変更)。ドライバ本体の取得は `GIT_TAG main` のまま (ユーザ判断)。GitHub から取る経路で x64-windows の configure と krkrlive2d.dll のビルドを確認 |
| ✅ | リリースのバージョン運用を確定する | **実験中 API の扱いは 2026-09-06 に決定** (安定保証の対象外を `@experimental` で明示し、そこの非互換変更はマイナー。[Versioning.md](src/core/doc/Versioning.md) 「実験中 API」節)。番号の供給元は一本化済み ([Versioning.md](src/core/doc/Versioning.md))。`v2.0.0` は core (krkrz.git) / umbrella (master) 双方に打鍵済み。残りは **再パッケージ時のタグ規則の確定**: core 無変更でプラグインだけ更新する場合に `v2.0.0-2` 等のサフィックスを使うか。既存タグは `1.4.0` (v 無し) と `v1.0.0` (v 有り) が混在しているので、以後は `v` 付きで統一する。**2026-10-27 に決定**: 本体に変更が無い再パッケージでもパッチ番号を上げ、krkrz.git と umbrella の両方に同じ `vMAJOR.MINOR.PATCH` を打つ (`-2` / `+2` / 4 桁は使わない、ドキュメントだけならタグなし、打ち直さない)。規則 = [Versioning.md](src/core/doc/Versioning.md) «タグの規則» |
| ✅ | 全生成器の Perl 撤去 → Python 統一 | **2026-10-27 に完了** (本体から .pl は 0 本)。syntax の後処理 4 本を Python 化 (`cr.py` / `postbison.py` / `wrap_tjs_ns.py` / `create_word_map.py`)。Perl 版との比較で、bison 3.8.2 で作った 3 文法の後処理と CRLF / CR / LF の改行処理がバイト一致、`tjsDateWordMap.cc` はコミット済みとも一致 (再生成で冒頭の生成元の注記だけ `.py` に変わった)。呼び出し元の無かった `char2wchar_t.pl` は削除。`gengl.pl` (7519 行) は、今の `tvpgl.{c,h}` を生成していなかった (C 版の関数群が `gl/blend_function.cpp` 等へ移り、tvpgl 側は手で保守されていた。実行すると約 6000 行食い違いビルドが壊れる) ので、移植せず `glgen/` ごと撤去 (使われていない `maketab.c` / `tvpps.c` / `tvpps.inc` も)。tvpgl は «手で保守するソース» として CLAUDE.md / README (日英) を更新。✅ どこからも呼ばれていなかった `src/core/generic/base/copy_if_differ.pl` は 2026-10-15 に削除 (src/core `8a5c88f9`) |
| ✅ | 2026-10-06 の Linux 修正を基準環境で確認する | 相対パス起動の abort / サーバ停止時のハング / GLES 版 / exeBits の修正 (src/core `5016acf1`〜`a86ec6de`) は、ホストの Ubuntu 26.04 (glibc 新・gcc 15・CMake 4.2) で直ビルドして確認しただけ。2026-10-06 に基準環境 (steamdev `deckbuild/` sniper SDK、src/core `051c7691`) で configure〜install が通り、[LinuxBuild.md](src/core/doc/LinuxBuild.md) の合格基準 (GLIBC ≤ 2.31 / GLIBCXX 依存なし) を満たすこと、ホスト (Wayland) で `-demotest -demotestcap` 全 24 シーン ok を確認済み。同日 Steam Deck 実機 (SteamOS 3.8.16、ネイティブ実行) でも `-demotest -demotestcap` 全 24 シーン ok。なお Steam から起動すると同梱 SDL3 (3.4.0) ではなく Steam ランタイム側の SDL3 (3.2.18) が読まれていた (動作は問題なし) (`dc5a3ed`) |
| ✅ | Steam 起動時に同梱 SDL3 が使われない | Deck で Steam から起動すると `LD_LIBRARY_PATH=.` を付けても Steam ランタイム側の SDL3 (3.2.18) が先に読まれ、ビルドした SDL3 (3.4.0) が使われない。今のところ動作に問題はないが、SDL3 側の修正に依存する不具合が出たら効いてくる。→ exe に `$ORIGIN` を DT_RPATH で埋め込み、soname リンクも install するよう修正。Deck の Steam 起動で同梱 3.4.0 が読まれ `-demotest` 全 24 シーン ok を確認 (src/core `0f54ee4b`) |
| 中 | 配布パッケージ外枠の整備 (Linux 以外も) | Linux は [krkrz_linux](https://github.com/wamsoft/krkrz_linux) でフォルダ + tar.gz まで (2026-10-06)。残り: AppImage 出力 (`.desktop` / アイコンは生成済み)、Flatpak (AppStream メタデータ) は需要次第。macOS (.app) / Windows / Xbox (GDK) も `*-config.json` の `cmake` / `assetPack` 書式を共通にした外枠で揃える方向。Xbox / Store は krkrz_gdk (msixvc) が済み。Windows は krkrz_linux と同じ形の krkrz_windows (フォルダ + zip、任意で Inno Setup のインストーラ、exe の書き換えはリリーサ `krkrrelease` を呼ぶ。既定は SDL 版・セーブはマイドキュメント・利用者ごとのインストール・Authenticode あり・破損チェックツールを同梱可、arm64 は課題) → [TODO-windows-package.md](TODO-windows-package.md)。macOS は Mac 実機での確認が要るので後回し。**krkrz_windows は 2026-10-27 に P1〜P5 済み** (フォルダ / zip / Inno Setup のインストーラ / 破損チェックツールの同梱 / Authenticode → `.sig` の作り直し / 公開ドキュメント [windows_package.md](doc/topics/core/windows_package.md)。対象は x64 だけ = x86 は扱わない)。[krkrz_windows](https://github.com/wamsoft/krkrz_windows) として公開済み。残り: AppImage / Flatpak (Linux)、macOS (.app) |
| ✅ | SDL 版が `-printdatapath` (保存場所を出力して終了) に対応していない | **2026-10-27 対応** (src/core)。WINVER と同じく実際のコマンドラインだけを見て、`TVPNativeDataPath` を標準出力へ出して終了する (`generic/base/SysInitImpl.cpp` の `TVPCheckPrintDataPath`、`SDL_AppInit` で音声初期化より前に判定)。保存先フォルダは作らず、プロジェクト未指定でもフォルダ選択ダイアログを出さない (`-license` と同じ扱い)。x64 SDL 版で 既定 (exe の隣の savedata)・`-datapath=$(personalpath)/…`・相対 `-datapath` を確認。SDL 版は起動ログも同じ標準出力に先に出るので、パスは最終行 ([CommandLine.md](doc/guide/CommandLine.md) に追記)。«出力して終了» 系の残りは `-about` だけで、これは将来課題の「SDL 版に `-about` のダイアログが無い」で管理 |
| ✅ | 共通の xp3 作成 CLI | **2026-10-09 に標準ツールの `krkrxp3` で対応** (krkrz_tools `3b020ff`、umbrella では `src/tools/krkrz_tools` から `make install` で `tools/` に入る)。暗号化なしの通常の xp3 を作る CLI (pack / list / extract / verify) + 画面。書式は旧 krkrrel と同じで、本体 (`XP3Archive`) で全ファイルを読めることを確認。Windows / Linux (sniper SDK) / macOS (Intel) でビルド・動作確認済み。外枠 (krkrz_android / krkrz_linux / krkrz_ios) や CI からも使える。残り (暗号化の口・Ogg のコードブック共有) は [TODO-tools.md](TODO-tools.md) で管理 |

## 将来課題

| 優先 | 課題 | 内容 |
|---|---|---|
| ✅ | WaveSoundBuffer 3D 定位 API (F-1) | **2026-08-01 に実装済み** (src/core `ff8c66f1`)。miniaudio の spatializer で全バリアント共通。`WaveSoundBuffer.use3D` / `posX`・`posY`・`posZ` / `minDistance` / `maxDistance` / `rolloffFactor` ほか、リスナは `SoundListener` クラス。TODO の更新漏れを 2026-10-08 の棚卸しで確認 |
| ✅ | Elements を WINVER のネイティブ経路へ | **2026-07-31 に完了** (src/core `bc0ab76a` まで)。入力の中立型化 (SDL 依存の剥がし) / テキスト入力・ウィンドウ取得の seam 化 / WndProc → manager 転送 / nested pump の overlay モーダル / 独立ウィンドウ モーダル (`WinElementsModalRunner`) / 描画は host 借用方式で Basic (D3D11) / OGL / SDL / SDLOGL の全 DrawDevice に配線。IME の候補窓追従もその後対応済み。WINVER 実機で SDL 版と同じ表示・操作を確認済み。TODO の更新漏れを 2026-10-08 の棚卸しで確認 |
| 中 | フォントラスタライザを glyphware へ一本化 | 現状の既定は WINVER=GDI / 非 WINVER=旧 FreeType で、glyphware (`rasterizer=2`) はどちらでも既定ではない。可変軸・シェイピング・BiDi・カラー絵文字・フォールバックが既定で効くようにするには一本化が本筋だが、**全案件の文字描画の見た目が変わりうる**ためパリティ検証が前提。→ [FontEngine.md](src/core/doc/FontEngine.md) |
| 中 | Elements を必要なプロジェクトだけに組み込めるようにする | 3 段階で進める。**第 1 段階 (2026-12-27 に承認、実装済み = src/core `84c6339d`)**: Elements は本体に置いたまま、Window / DrawDevice / Agent / REPL が Elements を直接呼ばない形にする。重ねる画面の登録口 (`common/visual/DialogOverlay.*`) と、Elements に依らない読み上げ (`common/visual/A11yService.*`) を用意。Elements を外した本体 (`KRKRZ_USE_ELEMENTS=OFF`) で無くなっていた機能は PocketDialog 側で補う (`System.inform` の重ね表示、`announce` / `setGameA11y` / `a11yLayers` など、`Agent` のダイアログ操作、iOS / Android での既定)。2026-12-27 に Linux (コンテナの仮想画面で動作) / macOS (Intel、画面で動作) / iOS 実機向け arm64 (ビルドのみ) を Elements 有無の両方で確認。残り: Android・iOS・Steam Deck の実機での動作確認、読み上げで `label` の `value` が伝わらない点 (以前から。Elements の AccessKit 接続部)、読み上げデモの «右下パネル» の文言が Elements を外した構成でも出る点。**第 2 段階 (2026-12-27 実装、core `c457c55d` / `4dbf61a2`)**: Elements のソースを `src/core/plugins/krkrelements/` にまとめ、本体の登録口 (クラス・重ねる画面・確認と入力の画面・GPU 描画・読み上げ) へ自分で名乗り出る形にした。本体のソースは Elements のヘッダを参照しない。切り替えは今までどおり `KRKRZ_USE_ELEMENTS` (既定 ON)。あわせて PocketDialog の有無を `KRKRZ_USE_POCKETDIALOG`、`-userconf` / `-about` の画面を `KRKRZ_USERCONF` に分けた (krkrz_ios / krkrz_android の外枠も合わせる)。2026-12-28 までに Windows / Linux / Android arm64 / macOS (Intel) / iOS 実機向け arm64 / Web / 家庭用機のビルドを Elements 有無の両方で確認し、Windows・Linux・macOS・Web は動作も確認。残り: 家庭用機の実機での動作確認、Elements を外した構成でも `resource/` に入る Elements 用のアイコン書体 (`elements_basic.ttf`) を外せるようにするか。**第 3 段階 (2026-12-28 に承認、実装済み = src/core `8b5c835d`)**: 同じソースを DLL (`krkrelements.dll`) にもできるようにした。`KRKRZ_USE_ELEMENTS=OFF` + `KRKRZ_ELEMENTS_PLUGIN=ON` (既定 OFF) で組み、要る作品だけが `Plugins.link` する。DLL は同じ版の本体専用 (`common/visual/ElementsHost.h`)。Windows (SDL 版 / SDL_GPU 版 / WINVER) で、組み込み版とコアデモ 24 場面・確認や入力の画面が一致することを確認。組み込み版と Elements なしが他機種でも組めることを 2026-12-28 に Web (起動も) / Linux (sniper でビルド、実機で動作も) / macOS (Intel、確認画面の動作も) / iOS 実機向け arm64 / Android arm64 / 家庭用機で確認。残り: 実際の読み上げソフトでの DLL 版の確認、Linux / macOS の DLL 版の確認。**既定の整理 (2026-12-31 に決定)**: 標準の画面は PocketJS (`KRKRZ_USE_POCKETDIALOG` は全機種で既定 ON)、Elements は凝った UI が要る作品が足すもの (`KRKRZ_USE_ELEMENTS` は既定 OFF)。デスクトップはプラグインを受ける口を常に開け、プラグインも既定で作る (Linux / macOS でも)。Web でも PocketJS が動くことをブラウザで確認。SSOT = 本体の [PocketDialog.md](src/core/doc/PocketDialog.md) / [ElementsDialog.md](src/core/doc/ElementsDialog.md) |
| 中 | GPU モードの確立と描画系プラグインの SDL_GPU 版 | Canvas の SDL_GPU 版は 2026-10-09 に master 統合済み・家庭用機の実機で確認済み。残りは、本体の内蔵機能 (~~マスク・ステンシルクリップ / beginEffect / TextureLayerTreeOwner / GLCompositor / 動画テクスチャ~~ 2026-10-13 済・家庭用機の実機で確認済み / ~~drawText~~ 2026-12-02 済 (OpenGL 版も未実装だったので両方を実装)) を GPU モードでそろえて家庭用機まで動作を確立すること、そのあと GLES 系の描画プラグイン (Live2D / Effekseer / M2 Motion・E-mote) に SDL_GPU 版を足すこと。2026-12-03 に本体の 2D メッシュ描画口 (`TVPGpuDrawMesh2D`) を足し、それを使う M2 Motion・E-mote と Live2D の GPU 版を実装 (Windows の Vulkan・D3D12 で GL 版と見比べ済み。Live2D は 5.3 のオフスクリーンを使わない近似描画。同日 Effekseer も、Effekseer に SDL_GPU 版の描画部を足して (SDL3 と Effekseer だけに依存。本家へ出せる形で fork に作業中) GPU 版を実装し、Windows の Vulkan・D3D12 で GL 版と見比べ済み。カスタムマテリアル・GPU パーティクル・機種専用形式のシェーダーは未対応)。krkrthreepp (VRM) も GPU モードで表示する方針 (2026-11-27 決定。threepp の中核と VRM ランタイムは共通のまま、VRM / glTF 表示に絞った描画部を SDL_GPU で別に書く。下地として MToon の定義/GL 実装の分離 (2026-11-28) と、threepp 中核 + VRM ランタイムの GL 抜きビルド確認 (2026-11-30、Windows 実行・家庭用ゲーム機 2 機種のツールチェーンでビルド) まで済み。2026-12-01 に SDL_GPU の描画部を試作 (`Threepp.GPURenderer`。MToon・輪郭線・スキニング・モーフ・表情の UV 移動。Windows の Vulkan・D3D12 で GL 版と見比べ済み。2026-12-02 に Offscreen へ直接描く経路・速度 (直接 ≈ 700 fps) を確認し、家庭用ゲーム機 2 機種のツールチェーンでコンパイルを確認。機種専用形式のシェーダーパックを機種側のビルドで作る口も用意 (機種のコンパイラで変換を確認)。同日、GL の無い本体向けにプラグインを GL 抜きでビルドできるようにし (`KRKRTHREEPP_GL`)、家庭用機の本体へ静的プラグインとして組み込み、実機で Windows と同じ画になることを確認。2026-12-03 に本体の SDL_GPU デバッグモードが Release でも有効だった問題を直して速度を見直し (直接 ≈ 2200 fps)、Linux の GPU モードの本体で Steam Deck の実機表示を確認、もう 1 機種 (Vulkan) の本体へも組み込み実機で Windows と同じ画を確認))。2026-12-03 に macOS (Metal) に対応: gpushaderc.py に MSL の出力 (`--target msl`) を足し、本体の組み込みシェーダー・試験用プラグイン・krkrthreepp・Effekseer の描画部 (fork) に MSL を同梱。Intel Mac で GL 版の本体と画素を比べて Canvas の各機能・Effekseer とも差 1 以内、VRM の表示も確認 (Apple Silicon・MToon のモデル・Live2D は未確認)。2026-12-10 に 2D メッシュの描画口を OpenGL ES 版の本体にも実装し、メッシュで描く描画部 (モーション系・Live2D・krkrpocket) の DLL が両方の本体で動くようになった (Live2D・モーション系は機能差のため OpenGL ES 版の本体では GL 版を維持。機能差は «予定・未着手» の別項)。その前提になるプラグインへ GPU を渡す口は 2026-11-27 に実装 (SDL_GPU の生ハンドルとコマンドバッファを貸す形。試験用プラグインで Windows の Vulkan・D3D12 を確認済み。家庭用ゲーム機は未確認)。別途開発中の SDL_GPU ベースのエンジンとコードを参照しあいながら少しずつ進める (すぐには着手しない)。SSOT = [CanvasGPU.md](src/core/doc/CanvasGPU.md) «今後の方向» |
| ✅ | SDL 版に `-about` のダイアログが無い | **2026-10-27 対応** (src/core)。`-userconf` と同じ appserve でブラウザ (アプリ表示) にバージョン情報の画面 (`common/base/userconf_web/about.html`、版・ライセンス・環境情報、環境情報のコピー) を出す。`-about` は表示して閉じたら終了 (`-license` と同じくプラグイン登録後に判定、プロジェクト未指定でもフォルダ選択を出さない)。`System.showVersion()` も SDL 版に追加し、こちらはゲームを止めないよう別スレッドで開いてすぐ戻る (WINVER のダイアログは従来どおり)。開き方は `-userconfbrowser` を共用。gamescope (`GAMESCOPE_WAYLAND_DISPLAY`) やブラウザ起動に失敗した場合は `-about` は標準出力へ、`System.showVersion()` はログだけ。x64 SDL 版で、`-about` の表示と「閉じる」での終了 (rc=0)、実行中の `showVersion` 2 回呼び (止まらない)・コピー・閉じてもゲーム継続・開いたままの終了 (rc=0) を確認。WINVER x64 のビルドも確認。⚠ gamescope での標準出力への代替と、実際のアプリ表示の窓 (Edge / Chrome) は未確認。SSOT = [LicenseSystem.md](src/core/doc/LicenseSystem.md) «`-about` / `System.licenseText`» |
| 低 | Effekseer 本家へ SDL_GPU 描画部を戻す | krkreffekseer の GPU 版が使う描画部 (`EffekseerRendererSDLGPU`、SDL3 と Effekseer だけに依存) は fork (wtnbgo/Effekseer の `sdlgpu` ブランチ) にあり、krkreffekseer はそこから取得している。**GPU 関連の作業がすべて終わった時点で着手する** (2026-12-05 決定)。残り: 本家の CMake (`BUILD_SDLGPU=ON`、warnerror 等込み) での単体ビルド確認、PR 本文。未対応で PR に書くもの: カスタムマテリアル・GPU パーティクル・機種専用形式のシェーダーを外から差し替える口。取り込まれたら krkreffekseer の取得元を本家へ戻す。SSOT = [CanvasGPU.md](src/core/doc/CanvasGPU.md) «Effekseer の GPU 版» |
| 中 | リリースバイナリへの署名 (Authenticode) | 本体・プラグイン・標準ツールのリリースバイナリを定期的に作るようになったら、配布前に署名する手順が要る (2026-12-22 決定: 着手はそのとき)。今の署名は [krkrz_windows](https://github.com/wamsoft/krkrz_windows) の `sign` (Azure Artifact Signing 対応) だけで、対象はタイトルの配布パッケージの exe / dll とインストーラ。`make install` の出力 (`bin/<preset>/<config>`、`tools/`) は未署名。想定: 署名は install の後・zip にする前、対象の選び方 (Microsoft の署名は残す・自分が署名済みなら飛ばす) は krkrz_windows の `tools/krkrz_windows.py` のものを共用、CI で作るならサービスプリンシパルでログイン。決めること: 対象にする構成 (x86 / x64、WINVER / SDL)、月の署名回数 (Basic は 5,000 回、1 ファイル 1 回) に収まる頻度。アプリの配布者は、リリーサで exe を作り直した後に自分の署名へ置き換えられる。アカウント名などの組織固有の値はリポジトリに書かない |
| 中 | ログレベルの改訂 (本体・プラグイン向けのログ関数・プラグイン) | **2.8.0 に入れる (2027-01-02 決定)**。段階 1 = 判定を 1 か所に集めて `-loglevel` を全ログに効かせる・環境情報を重さから切り離す・プラグイン向けの関数と `krkrz_log.h` を用意する (✅ 2027-01-02)。段階 2 = 本体の `TVPAddLog` / `TVPAddImportantLog` 約 460 箇所を、重さの基準に沿って振り分ける (✅ 2027-01-02、core `1f250dc1`。Windows の SDL 版 / WINVER で確認。Elements の共通部分 `elements_modal` が出す行は重さを渡す口が無いので、全て INFO のまま)。段階 3 = プラグインの約 110 箇所を `krkrz_log.h` へ移す (✅ 2027-01-02。共通部品の ncbind / simplebinder と 25 個。Windows の SDL 版 / WINVER で全プラグインの読み込みを確認。静的リンクでは本体側の `tp_stub` にも `krkrz_log.h` が要ることが分かり、core `21efebc6` で追加)。段階 4 = 公開文書 (日英) と全機種のビルド確認 (文書は ✅ 2027-01-02。ビルドは Windows の静的リンク / `MASTER`・Web・Android arm64・Xbox・家庭用機・Linux・macOS (Intel / Apple シリコン) を確認済み。残りは iOS)。決めたこと: `-loglevel` を指定しなければ今までと同じ行が出る / 絞った行はどこにも残さない / `Debug.message` = INFO・`Debug.notice` = WARNING・スクリプトの例外 = ERROR / 旧関数は互換のため残す。重さの基準と関数の一覧は [Logging.md](src/core/doc/Logging.md) |
| 中 | SDL ビルドの SEH 捕捉 | ゼロ除算・アクセス違反でログを残さず即死する。WINVER は translator + minidump あり |
| 低 | WINVER モダン化の残 | F-3 (入力)、HW mixer の直描画 |
| 低 | WINVER に繁体字のメッセージ文字列が無い | `messages.csv` の `cht` 列は SDL3/LIB へ `resource/messages-cht.json` として届くが、WINVER の PE 文字列テーブル (`win32/vcproj/string_table_*.rc`) は jp / en / chs の 3 種のみ。zh-Hant UI では PE リソースの言語解決でフォールバックする。`gen_messages.py` に `string_table_cht.rc` の出力を足し、`tvpwin32.rc` の Chinese (Traditional) ブロックへ `#include` すれば埋まる (設定ダイアログの文字列は既に繁体字あり)。→ `src/core/common/msg/text/README.md` |
| ✅ | macOS (Retina) の point / pixel の使い分け | **2026-10-13 に対応**: GL コンテキストの `GetSurfaceSize` を `SDL_GetWindowSizeInPixels` (実ピクセル) に、iOS / macOS のウィンドウに `SDL_WINDOW_HIGH_PIXEL_DENSITY` を付けた (サイズ API の単位は論理ポイントのまま、`displayDensity` が 192)。macOS は 4K (2 倍) で描画・マウス・Elements・フルスクリーンを確認。あわせて macOS で枠ドラッグ / フルスクリーン解除時に落ちる件 (縦横比 (0,0)) を修正 (解除が効かない既知の制限あり) → [WindowGeometry.md](src/core/doc/WindowGeometry.md) §8 |
| 低 | generic フラグの 3 種区別 | `kirikiriz_generic` が導入当時「CS (コンシューマ) 版」の意味だったため、案件スクリプトは generic = プラグイン静的リンク前提で分岐している。PC の SDL ビルドは CS でも WINVER でもない第 3 の形態なのに区別する手段が無い。案件側スクリプトにも影響するため改定は慎重に |
| 研究中 | PocketJS を UI 実行系として組み込む (krkrpocket) | 2026-12-09 に試作。TSX/Solid で書いた UI を QuickJS + Rust コアで動かす [PocketJS](https://github.com/pocket-nexus/pocketjs) を、Elements と同じ「画面は UI 側で完結」の方向で吉里吉里のレイヤに描くプラグイン (umbrella の `TVP_PLUGINS` 未登録)。Windows x64 で表示・ボタン/マウス操作・TJS との JSON 往復を確認。**日本語は PocketJS のアーカイブに文字計測の口を足し (116 行のパッチ)、計測・折り返し・描画を glyphware に任せて表示・折り返し・禁則まで確認** (1 tick 0.86 ms)。家庭用ゲーム機は aarch64 PIC / x86_64 ハードフロートのアーカイブ (文字拡張込み) で本体へ静的プラグインとして組み込める。**GPU モード (SDL_GPU) の描画部も試作** (2026-12-10、本体の 2D メッシュ描画で DrawList を Canvas へ。CPU 版と等倍で画素一致、文字は描く倍率でラスタライズ)。家庭用機 2 機種の実機で表示確認済み (うち 1 機種は Rust アーカイブが持つ libc 名を閉じ込めて解決)。残り: 別の 1 機種の実機実行 (本体の GL 初期化が別件で失敗、Vulkan 版で確認予定)、家庭用ゲーム機での GPU 版、透過 UI、PocketJS 側の文字計測の口は当面 fork ([wamsoft/pocketjs](https://github.com/wamsoft/pocketjs) の `krkrz-text-provider`) で持つ (upstream 提案は ABI が固まってから)。SSOT = [src/plugins/krkrpocket/README.md](src/plugins/krkrpocket/README.md) **本体には取り込まない** (2027-01-01 決定): PocketJS 由来で本体に入れるのは、辞書ベースで指定できる汎用のダイアログとメニューまで (部品は kzpocket で共通にする)。自由に画面を作れる `PocketUI` はプラグインで対応する。残り (仕様): 大きさが 640x360 固定 (プラグインのホスト契約で決めているため)、文字入力・スクロール・アナログ軸 |
| 検討中 | ブラウザ表示 (リモート画面・音声) | デスクトップ版をネイティブで動かしたまま本体を Web サーバにし、ブラウザに画面を出して音を鳴らし、操作を本体へ返す形態。2026-10-27 に実現性を検討: 画面は present 直前の最終画面を読み戻してタイル差分で送る方式を本線 (GL / GPU 描画も映る)、音は miniaudio の全ミックスを 1 本のストリームで送る、入力は Agent の注入口を流用、通信は既存 `ReplWebServer` に WebSocket を足す。段階案はミラー → タイル差分 + 音声 → ヘッドレス → 映像コーデック。AudioWorklet / WebCodecs が secure context 必須なので LAN 公開には TLS 等の手当てが要る。SSOT = [RemoteDisplay.md](src/core/doc/RemoteDisplay.md) |

## 未修正の既知バグ (回避策で運用中)

上の 2 件はレイヤ合成系。回避規約を敷いて運用しているので実害は出ていないが、
**エンジン側のバグの可能性が高く未調査**。直したら回避規約を外せる。

| 課題 | 症状と回避 |
|---|---|
| primary レイヤ直描き / primary 直下の非全画面レイヤ | primary へ直接 `drawText` するとグリフが崩れ、primary 直下の半透明 `ltAlpha` レイヤが白帯化する。`Layer.type` を明示設定した後の `drawText` も崩れる。CPU フラグ (`-cpuavx2=no` / `-cpusimd=no`) で症状が変わるが SIMD パリティテストは全合格なので、レイヤ種別ごとの関数選択・dispatch 経路が疑わしい。DrawDevice 非依存。**回避**: 描画は必ず「primary の全画面 opaque 子レイヤ (demolib の `base`/`stage`)」以下で行う。デモ全体に適用済み (`data/demolib/readme.txt` / `data/README.md` に注意書き) |
| 非全画面の入れ子レイヤの `Layer.type` ブレンド | primary→stage→bg→sp のような**非全画面の孫レイヤ**に `Layer.type` でブレンドを設定すると、多くの型 (`ltOpaque` / `ltAlpha` / `ltMultiplicative` / `ltDodge` / `ltDarken` / `ltLighten`) でそのセルが真っ黒になる (`ltAdditive` / `ltSubtractive` / `ltScreen` は正常)。上と同じ合成器系統の別 facet の可能性。**回避**: ブレンド比較はレイヤツリー合成ではなく `Layer.operateRect` (CPU 合成) を使う。`layer_basic` デモはこの方式 |
| `Window.drawDevice` の代入が失敗すると窓が壊れる | `tTJSNI_BaseWindow::SetDrawDeviceObject` は古い DrawDevice を先に破棄してから新しい方の `SetWindowInterface` を呼ぶので、そこで例外になると (SDL3 ビルドを `-drawdevice=sdl` で起動して OpenGL 系へ切り替えた等) 戻す先が無く、そのまま続けるとクラッシュする。2026-11-09 に窓を OpenGL 無しで作る構成が Windows にも広がって表に出た (macOS は以前から)。**回避**: 切り替えられない起動のしかたでは代入しない (コアデモの `enableGLMode` は `-drawdevice=sdl` を見て GL シーンを飛ばす)。直すなら、新しい方の初期化が通ってから古い方を破棄する順にする |

## 低優先・保留

- MF SourceReader の WINVER YUV 対応
- web REPL の modal 転送 / 重複プラグインの削除
- Elements WINVER 展開のクリーンアップ
- ゲームパッド実機での最終確認
- glyphware: ThorVG 系のバイト共有最適化 / `fonts.json` スキーマ拡張 (✅ richtext 統合は完了 — 本体 `FontServiceIntf` をバックエンド注入し、richtext から thorvg 依存も除去)
- krkreffekseer の macOS (GLES3) 実機確認 (⏸ ビルド対応済)
- tjsDataPack のライセンス収集 IF 対応 (保留)
- リップシンクの母音判定精度向上とデモ
- Elements 遷移エフェクト Phase C (GPU present 拡張・optional)
- `-replweb` 稼働中に本体がモーダル (`System.inform` 等) を出すと HTTP API が全部止まる。 動的ハンドラはメインスレッド実行なので、 モーダルを閉じるまで`/cmd` も `/pad/exec` も返らず、 静的配信だけ生きているので「一部だけ応答する」紛らわしい状態になる (REPL も drain されないので中から復帰できない)。 **利用側は「実行できない条件をハンドラで先に弾いて 4xx を返す」で回避できる**ので優先度は低い。 本体側の案は (a) `/state` に「モーダル待ち」を出して UI が「死んだのか待っているだけか」を切り分けられるようにする (安い) (b) `-replweb` 稼働中はモーダルを出さずログと SSE へ流すオプション。 → 上の «web REPL の modal 転送» と同じ系統
- ✅ 起動オプションの残骸 `-timerprec` — **2026-10-15 に削除** (src/core `8a5c88f9`)。 `-timerprec` は `generic/base/SysInitImpl.cpp` で値を読んで `prectick` に入れるだけで、 以降どこからも参照されない (WINVER 側にも実装なし)。 ガイドには載せていない (2026-09-20 のコマンドラインオプション棚卸しで判明)。 WINVER は `timeBeginPeriod` の廃止 (ModernizationRoadmap 4-2) でオプションごと撤去済みだったので、 SDL / LIB 側も消して揃えた。 ✅ 同時に見つかった `-ogg_pcm_format` (ブロックコメントの中で死んでいた) は実装して有効化済み (src/core `4fda1460`)。
- `-demotestcap` (ギャラリー全シーンの自動キャプチャ) は各シーンの最初のページしか撮らない。複数ページあるシーン (GL Canvas 5 ページ等) の残りは REPL から送って撮っている (手順 = `src/core/data/demolib/readme.txt`)。シーン側に「ページ数とページ送り」の口 (`onDemoTest` と同様のフック) を足せば巡回時に全ページ撮れる

## デモ整備

[data/ROADMAP.md](data/ROADMAP.md) 参照。未着手デモは
`sound` / `sound_3d` / `video` / `storage` / `ui_flow` /
`data_parse` / `net_demo` / `movie_alpha` / `archive_demo` / `richtext_demo` の 10 本
(多くは資材待ち。資材一覧は [data/DEMO-ASSETS.md](data/DEMO-ASSETS.md))。
ROADMAP にはほかに、複合デモ `gl_plugin_mix`、elements_gallery への
«データ側で完結» 4 点の追加、個別プラグインの sample/ 整理、WIN 専用プラグインのデモ (後回し) が残っている。
資材不要のデモは全て実装済み (残りは資材待ち)。
ほかに krkrz_web のランチャ起動トークン (スラッシュ入り) 対応が残っている。
doc のデモ一覧ページ ([doc/demos.md](doc/demos.md)) と wasm 再ビルド・再ステージングは
✅ 2026-08-16 に完了 (デモを増やしたら krkrz_web を再ビルドして
`tools/stage_docs.py` で `doc/_assets/demo` を差し替えること)。

---

## 完了 (記録として残す)

対応済みの項目は再発防止の記録として残す。新しいものが上。

| 優先 | 課題 | 内容 |
|---|---|---|
| ✅ | `RegExp.index` がマッチ開始位置よりずれる | **原因**: `tjsRegExp.cpp` の `tTJSNC_RegExp::Exec` で `Index` にだけ `/sizeof(tjs_char)` が抜けていた (Oniguruma の `region->beg/end` はバイトオフセット。同じ関数内の `LastIndex` / `LastMatch` / `LastParen` / `LeftContext` は全て割っていた)。UTF-16 なので `Start + 2×相対オフセット` になる。**検索開始位置より後ろでマッチした全ケース**が対象で、`/g` の 2 個目以降だけでなく非 `/g` でも `/b/.exec("aab")` が 4 (正 2) だった。修正 = 該当行に `/sizeof(tjs_char)` を足すだけ (src/core `ea363abc`)。実測: `\[([^\]]*)\]` を `"[a]-[bb]--[c]"` に回して 0 / 4 / 10。**★ TJS の挙動変更なのでリリース時の移行メモに載せること** (`index` を `lastIndex - matches[0].length` で逆算する回避をしているスクリプトがあれば影響する) |
| ✅ | `POST /pad/exec` が最初の文しか実行しない | **原因**: `ReplMainQueue::Drain()` の «式か文か» 判定が式優先で、`CompileScript(..., isexpression=true)` は `式; 残り...` でも**先頭の式だけ読んで成功を返す**ため式パスに入り、2 文目以降が黙って捨てられていた。修正 = `Submit` に `ExecMode` を追加し、`/pad/exec` は **`Script` (文として通るなら文)** を渡す (src/core `ea363abc`)。`ExecMode::Expression` が既定なので console / `-replfile` / `/cmd` は挙動不変。`1+2` のような «文にならない単発の式» は式パスへ落ちるので pad でも値が返る。あわせて判定プローブ中は TJS コンソールを外し、外れた側の「文法エラーです」が偽ログとして出ないようにした |
| 中 | ✅ バリアブルフォント (可変軸) の TJS 露出 (P0〜P5) | **全実装済** (P0〜P4 = src/core b48ba3bc 2026-08-23、P5 = src/core 83482f08 2026-08-24)。`Font.weight` / `Font.variations` / `Font.defaultUseVarStyle` / `Font.getVarAxes` / `getFontInfo` の axes・namedInstances / `fonts.json` の `axes`・`instance` 宣言 / `#tag=val` サフィックス表記 (Font.face トークン・Elements JSON "font"・gw ブリッジキーで一様)。glyphware 経路 (`rasterizer=2` の drawText + drawShapedText 系 + Elements) のみ。SSOT = [FontEngine.md](src/core/doc/FontEngine.md) 「バリアブルフォント (可変軸) の全体展開」 |
| ✅ | Window ジオメトリ仕様の統一 **P1** | DestRect 算出を `TVPCalcViewportDestRect` 共通計算へ + viewport の配置 API を全バリアント公開 + WINVER 入力座標の DestRect オフセット対応。等価変換で**挙動不変を実測確認済**。SSOT = [WindowGeometry.md](src/core/doc/WindowGeometry.md) |
| ✅ | 同 **P2** | WINVER `setZoom` が `SetInnerSize(layer×zoom)` を行うようになり (旧 WIN / SDL と同じ意味論)、既定 align も両バリアント中央に統一。倍率・入力座標・フルスクリーン往復・KAG3 相当の呼び方を実測確認済 |
| ✅ | 同 **P3** (基準面を inner へ統一) | SDL の `innerWidth` 実値化 (+ min/max getter が 0 固定だったのを修正) / WINVER の min/max を inner 基準へ / WINVER `borderStyle` 変更を inner 維持へ / SDL `displayDensity` を実 DPI へ / WINVER `SetClientSize` を `AdjustWindowRectExForDpi` へ / `frameWidth`・`frameHeight` 追加。**サイズ挙動マトリクスは生成直後を除き全項目で両バリアント一致**。残る差 = キャプション付きウィンドウの Windows 由来の最小幅 (内側 ~116 論理px 未満) のみ、既知の差として記載 |
| ✅ | 同 **P4** (DPI ポリシー = inner の物理ピクセルサイズ維持) | WINVER の `WM_DPICHANGED` を「client 物理サイズ維持 + 位置だけ提案矩形へ」に変更 / SDL は `TVPSDLSetWindowPositionKeepingSize()` を新設してプログラム移動を全て経由させた。200%⇔100% 往復で inner 320x240 維持・枠だけ 26x71⇔16x39 を両バリアントで実測確認 |
| ✅ | 同 **P5** (余白塗りを全バリアントへ) | `viewportBgColor` / `setViewportWallpaper` / `clearViewportWallpaper` を全バリアントで有効化。**`iTVPDrawDevice` には載せず `iTVPViewportBackgroundHost` を新設し、対応デバイスが TJS プロパティ `viewportBackgroundHost` でポインタを公開する実行時検出方式** (動画の `videoPresenterHost` と同じ規約) にしたので、**`iTVPDrawDevice` の vtable は不変 = プラグインの再ビルド不要**。`BasicDrawDevice` に D3D11 実装 (背景色クリア + 壁紙クアッド) を追加、`OGLDrawDevice` の既存実装も開放 |
| ✅ | Steam Deck でオンスクリーンキーボードが意図せず表示される | 原因確定 (2026-08-24 実機計測): Deck (gamescope/Xwayland) では `driver=x11 / screenKB=1 / hasKB=1`。①SDL の `AutoShowingScreenKeyboard()` は環境変数 `SteamDeck=1` のとき物理キーボードの有無に関係なく無条件 true で、`SDL_StartTextInput` が即 `steam://open/keyboard` deeplink で Steam OSK を出す。②Xwayland は常にコアキーボードを提供するため `SDL_HasKeyboard()` は物理キーボード検出に使えず、旧来の「hasKB=true ならベースライン有効化して SDL が抑止してくれる」前提が崩れていた。修正 = Deck を `SDL_GetHintBoolean("SteamDeck")` で検出し、(a) `TVPUpdateBaselineTextInput` はベースライン無効化 + **focus レイヤの `imeMode != imDisable` の間だけ StartTextInput** (`SetImeMode`/`ResetImeMode` を virtual 化して SDL3WindowForm へ配線。ゲーム側入力欄は `Layer.imeMode` で OSK を呼べる)、(b) Elements は `HostHasPhysicalKeyboard()`=false で focus 駆動へ載せ、`HostScreenKeyboardIsFloating()` 新設で内蔵仮想キーボードではなく **OS 側 (Steam OSK) を使う** (家庭用機のブロッキングアプレット環境のみ内蔵 VK)。実機確認済み: 起動時 OSK 無し / ベース入力欄 focus で start / Elements 欄で内蔵 VK 非表示。既知の割り切り = Deck に物理キーボードを繋いでも「無し」扱い (SDL 自身と同じ)。 |
| ✅ | System.inform / confirm / inputString の SDL overlay 化 | gamescope (Steam Deck) がセカンダリウィンドウを表示できないため、SDL 版の 3 API をゲームウィンドウ上の Elements overlay モーダルへ切替 (2026-08-24)。`DialogIntf.cpp` に `TVPInformElements` / `TVPConfirmElements` を新設、`TVPInputStringElements` は独立窓→overlay へ変更。本文は label 行の縦積み (`SplitBodyLines`。text_box / text_area は vtile との高さ折衝で末尾行が切れるため不採用)。window/DrawDevice 未初期化や overlay 起動失敗時は従来の `SDL_ShowMessageBox` へフォールバック。WINVER はネイティブ維持。**REPL 駆動中は 3 API とも従来どおり抑止/チャネル迂回される** (エージェント検証は ElementsDialog.showModalJson で同一スケルトンを確認済み。最終挙動の目視は REPL 無し起動で行う) |
| ✅ | onTextInput イベント系の新設 (onKeyPress は WINVER 互換のみ) | 文字入力を文字列単位の `Window.onTextInput(text)` へ一斉移行 (2026-08-24)。SDL は TEXT_INPUT 1 イベント = 1 コール (IME 確定文字列はまとまる)、WINVER は WM_CHAR をサロゲート合成して併発 (制御文字は SDL パリティのため除外)。SDL では `Window.onKeyPress` は発火しない (WINVER のみ互換発火)。Layer 系へは UTF-16 分解して従来 `FireKeyPress` (`Layer.onKeyPress`) で互換配送 = **iTVPDrawDevice / LayerTreeOwner / iTVPLayerManager の vtable 不変・プラグイン再ビルド不要**。`Layer.onTextInput` の新設は DrawDevice ABI 拡張時の課題として保留。`Agent.text` は実入力と同じ経路への注入に変更 (Elements 消費→ゲーム素通しまで一致、SDL/WINVER 両実装)。demolib + softkey_ime デモを onTextInput ベースへ再構築、doc/reference/Window.md に onTextInput 追記。実測: SDL/WINVER 両方で日本語・絵文字 (サロゲートペア)・BS/Enter (onKeyDown 受け) を確認 |
| ✅ | ブロッキング overlay モーダルのクラッシュ 2 種 (再入 + handler UAF) | System.inputString overlay の実機テストで発覚・修正 (2026-08-24、ElementsDialogManager.cpp)。①**PaintOverlay 再入**: OnAction コールバック (session->update() 中に発火) からネストモーダルの pump が回ると PaintOverlay が再帰し、 ネスト側の teardown (instances erase) が外側 range-for のイテレータを無効化して AV → 全フェーズを index ベース + 生存確認化し、`Instance::in_update` ガードで update 再入とスタック上インスタンスの teardown を抑止。②**handler use-after-free**: finish → teardown は次フレームへ遅延されるが pump は先に脱出するため、 スタック上の短命 handler 解放後に `OnClosed` が飛んで AV → `FlushPendingTeardowns()` 新設、 pump 脱出直後 (SDL/WINVER 両ランナー) に同期破棄。 ③付随修正: WINVER の WM_CHAR 由来制御文字 (BS=0x08 等) を `ForwardKeyPress` がテキストとして input_box に挿入し「BS で消えない」症状 → 制御文字はテキスト転送しない (キーイベント側で処理済み)。 ④**paint 中 OnAction からのブロッキングモーダルが描画不能で固まる**: PaintOverlay → session->update() 内から発火した button click (Deck の touch 経由等) のコールバックで System.inputString を呼ぶと、 nested pump が window update の再入禁止 (`TVPDeliverWindowUpdateEvents` のグローバルフラグ) に阻まれ一切描画されないまま入力だけブロック (Deck 実機で再現、pump 診断ログで確定) → **bridge の OnAction 配送を manager の `DispatchAction` に一本化し、 paint 深度 > 0 のときはキューに積んで continuous イベントフック (window update の外) から配送** (`QueueOrDispatchAction` / `DrainPendingActions`。 入力経路発火の action は従来どおり即時)。 ⑤付随: REPL 中の System.inform/confirm/inputString は「モーダル応答チャネル (-replfile) があるときだけ非ブロッキング迂回、 無い REPL (-replweb / console) は実 UI へフォールスルー」に変更 (generic + win32 の SystemImpl。 Deck の replweb 運用でダイアログが出るように)。 いずれも実機 (SDL Windows/WINVER/Deck) で修正確認済み |

### 他項目へ統合したもの

| 優先 | 課題 | 内容 |
|---|---|---|
| — | ~~レイヤ系プラグインの Bitmap 両対応~~ | 上の **Layer / Bitmap / ImageFunction の統合** に統合。同じ作業の別名で、統合ロードマップの **P3 (プラグイン対応)** がこれにあたる。事前調査の内容 (Layer 参照 26 ファイル、詰まりは `hasImage` の有無 / class dispatch 経路 / Layer 専用メンバの使用の 3 種類) は [ImageBufferUnification.md](src/core/doc/ImageBufferUnification.md) 「課題 B」に取り込み済み。プラグイン単体で先に直すより、P1 (tp_stub 共通アクセス口) を入れてからの方が 26 本の分岐がほぼ解ける |
| — | ~~WINVER の `Window.setZoom` が事実上効かない~~ | 上の **P2** に統合。調査の結果、旧来の契約は「`setZoom` は倍率を覚えるだけで `inner == layer×zoom` はスクリプトが維持する」(KAG3 `YesNoDialog.tjs:51-59` が実例) であり、この不変条件が守られていれば現 WINVER も 1:1 で正しく出る。差が出るのは `setInnerSize` を伴わず `setZoom` だけ呼んだ場合。詳細 = [WindowGeometry.md](src/core/doc/WindowGeometry.md) §3 |

## 最近クローズしたもの

- ✅ Elements の overlay より手前に画面全体を覆う「スクリーンカバー」(2026-10-20〜21、src/core `029aa19b` / `6709aff8`)
  `Window.screenCover` / `fadeScreenCover` / `snapshotScreenCover` / `onScreenCoverDone`。レイヤの覆いでは
  Elements の画面 (セーブ / ロード / 環境設定など) を覆えず、暗転・白への転換・クロスフェードをかけられなかった。
  単色と «呼んだ時点の画面の静止画» で覆え、フェードはエンジンの時計で進み、blockInput で覆う間の入力を止められる。
  WINVER (basic / ogl)・SDL3 (sdl / sdlogl / ogl) で確認。未確認 = SDL_GPU 版・macOS / Linux / 家庭用ゲーム機。
  使い方 = [screen_cover.md](doc/topics/core/screen_cover.md)、作り = [ScreenCover.md](src/core/doc/ScreenCover.md)
- ✅ 既定書体 (`Font.face = ""`) が Elements のアイコンフォントで描かれる (2026-10-15、src/core `cf10b113`)
  fonts.json の無いデータ (デモの単独起動等) で `Layer.drawText` の文字が全部矢印などの記号になっていた
  (`data/elements_audit` で発覚)。classic FreeType 経路が既定書体名 (OS のフォント) を遅延ロードせずに
  引こうとして失敗し、最後の手段の「最初に読み込んだ内蔵フォント」= ファイル名順で先頭の `elements_basic`
  (アイコン専用) に落ちていた。既定名も遅延ロードし、最後の手段でアイコンフォントを選ばないよう修正。
  あわせて Elements の TAB がフォーカス無しから最後の要素に入る件と、入力欄フォーカス中の
  `Agent.dialogs()[i].focused` が空の件も修正 (elements `8df09caf`、詳細 = [TODO-elements.md](TODO-elements.md) §11)
- ✅ Elements: スムーズスクロール一覧 `virtual_scroller` とスライダの目盛制約 `snap`、
  WINVER のホイール位置の修正 (2026-10-08、elements `54436cfe`〜`510e5089` / src/core `bb2ff20d`〜`16cff597`、
  ドキュメントは elements `6a9f61f6` / src/core `130e95c0`)
  `virtual_scroller` は窓の行数 + 1 行ぶんのセルを 1px 単位で送り、行の境目で先頭行を知らせる
  (ホイール / キーはアニメーション、ドラッグは慣性。`atlas_scrollbar` の `row_steps` / `active_var` と組む)。
  スライダは `"snap": true` で 1 目盛単位に制約。WINVER の `WM_MOUSEWHEEL` はスクリーン座標のまま
  `OnMouseWheel` へ渡していたため、ウィンドウが画面の左上に無いとカーソルの下の要素にホイールが届かなかった
  (`ScreenToClient` で修正)。ガイド = [doc/guide/ElementsDialog.md](doc/guide/ElementsDialog.md)
- ✅ 24bit / 8bit BMP の保存で行末の詰め物が不定値になる (2026-10-08、src/core `c60a5de4`)
  `TVPSaveAsBMP` が行バッファを初期化せずに使っていたため、4 バイト境界までの詰め物に不定値が入り、
  同じ画像でも保存のたびに出力が変わっていた (画素値は正しい)。TLG6 の確認中に、24bit の比較結果が
  実行ごとに揺れることから判明。確保直後に 0 で埋めるよう修正
- ✅ リファレンス生成 (tjsdoc) の改行コード処理と psdfile / krkrgles のリファレンス (2026-10-07、
  umbrella `a67ca2b` / `f77871b`、krkrgles `60b94ca`)
  `tools/docgen/tjsdoc.py` がソースをバイト列で読むようになって (`0499c76`) から改行が CRLF のまま
  処理され、空行でコメントのまとまりを区切る判定が効かずに、セクション見出しの `//` コメントが
  次のメンバの解説へ混ざっていた。改行を LF に揃えて修正 (CR CR LF の行末も 1 つの改行として扱う)。
  各リファレンスから混入していた見出し・区切り線を除去し、Matrix44 `set(array)` の manual の
  空行を詰めた。あわせて psdfile の描画系 API (getComposite / renderLayer / パス・シェイプ系 /
  setThreads 等 11 件) をリファレンスへ反映し、krkrgles の `endEffect` のコマンド一覧・
  `setClipRect` のクリッピング方式と使用例を `//` コメントから解説へ移した
  (`//` で書いた説明はリファレンスに出ない。載せたい説明は javadoc の中へ書く)
- ✅ Linux (SDL3) で見つかった起動・終了・表示値の不具合 (2026-10-06、
  src/core `5016acf1`〜`a86ec6de` / umbrella `9c2b556`)
  ホストの Linux で直ビルドしてギャラリーを回した際に判明。
  ①`./krkrz` のような相対パス起動で起動直後に abort (`ResolveExePath` が argv[0] を
  相対のまま返し、データパスの正規化で未捕捉例外) ②REPL Web / DAP サーバの停止で
  固まる (POSIX は `close()` だけでは別スレッドの `accept()` が起きない → `shutdown()`
  を先に。`-demotest` が webui シーンの離脱でハングしていた) ③SDL3 で
  `openGLESVersion` が 200 固定 (= GLES3 経路が無効。各機種の確認は上の «予定・未着手»)
  ④gcc 64bit で `exeBits` / `osBits` が 32 ⑤CMake 4.x で `make build` がビルド
  ディレクトリを取れない。あわせて全シーンの表示確認用に `-demotestcap=<dir>` を追加
  (demolib。使い方 = `src/core/data/demolib/readme.txt` / skill `krkrz-repl`)
- ✅ Elements の言語連動フォント置換 `font_languages` (elements `56d1318d`〜 /
  src/core `c6444966`)
  多言語 UI で表示言語に応じて JP/TC/SC 等のフォントを自動で差し替える
  (共有コードポイントの漢字を正しい地域字形で描画)。宣言は画面 JSON /
  app.jsonc top-level / `ElementsDialog.fontLanguages` の 3 系統、widget 明示
  `"locale"` で個別固定可、`#tag=val` 軸サフィックス温存。実装は elements
  フォント層に一元化 (krkrz は submodule bump + TJS プロパティのみ)。
  設計 SSOT = [src/core/doc/FontEngine.md](src/core/doc/FontEngine.md)
  「言語連動フォント置換」節、ガイド = [doc/guide/ElementsDialog.md](doc/guide/ElementsDialog.md)。
  既知の制限 (text_area 非追従 / グローバル表) も同節に記載
- ✅ 設定ファイル (`.cf` / `.cfu`) の行正規化と、デスクトップ SDL の探索規約を
  WINVER へ統一 (src/core `43a0a827`)
  行末の改行が値に混入していた (win32 = `fgets` で LF が残る / generic =
  `getline` で CRLF の CR が残る)。素の値の比較が静かに失敗し、値省略行は
  参照不能だった。`common/base/ConfigLine.h` で解釈直前に改行・前後の空白・BOM を
  落とすようにした。あわせて generic のデスクトップを WINVER と同じ規約にし
  (`<exe名>.cfu` > `<exe名>.cf` > `config.cf` > 埋め込み)、無効化されていた `.cfu`
  読み込みを有効化 (sdl3 の `-userconf` は書いていたのに誰も読んでいなかった)。
  sdl3 の `ExePath` が固定文字列 `"krkrz.exe"` だったのも実パス解決に修正。
  非デスクトップ (Android/iOS/wasm/組込み機) は挙動を変えていない。
  仕様 = [doc/guide/CommandLine.md](doc/guide/CommandLine.md)
- ✅ `System.screenWidth` / `screenHeight` の仕様を WINVER / SDL で揃えた
  SDL/generic は常にプライマリディスプレイを返していて、リファレンスの記述
  「メインウィンドウのあるディスプレイを対象」と食い違っていた。
  **メインウィンドウのあるディスプレイ → `-display` 指定 → プライマリ** の順で
  解決する規則に統一 (SDL = `SDL3Application::BaseDisplayID()` /
  WINVER = `TVPGetBaseMonitorInfo()`。WINVER は `desktop*` 系も同じ経路)。
  リファレンスにも `-display` 時の扱いを追記
- ✅ 起動するディスプレイの指定 `-display` (src/core `94c67f6b` / umbrella `35a9353`)
  マルチディスプレイ環境で最初に表示するモニタを番号 (1 origin) / モニタ名の
  部分一致 / `primary` で指定できる (`-display=list` で一覧をログ出力)。
  WINVER / SDL3 両対応。テスト時にメインディスプレイを占有しないための口。
  仕様 = [doc/guide/CommandLine.md](doc/guide/CommandLine.md)。
  ※落とし穴: WINVER は `TTVPWindowForm` コンストラクタ**途中**で `SetWindowPos`
  すると WM_MOVE/WM_SIZE ハンドラが未初期化の `TJSNativeInstance` を触って即死する

- ✅ 「SDL3 ビルド限定」表記の全体精査 (src/core `a9bf9de4` / umbrella 側 doc)
  memoverlay / padoverlay は「ビルド限定」ではなく**描画デバイス依存**だった
  (OGL 系 DrawDevice と SDLDrawDevice が描く / WINVER 既定の D3D11 は描かない。
  WINVER でも OGL へ切り替えれば出る)。 併せて PadOverlayGL の WINVER stub を
  撤去し、WINVER でも実パッドの名前・ボタン・軸が出るようにした。
  CommandLine.md / System リファレンス / MemoryGuide / DrawStats / PadOverlay /
  REPL ヘルプ文言 / 各 SystemImpl のコメントを修正。
  ※ `-drawdevice` `-renderer` は実装が sdl3/ のみなので「SDL3 限定」のまま、
  `-drawstatslog` は generic 実装なので「SDL3・LIB」に補正。
- ✅ WINVER 本画面転送の差分更新化 (src/core `5597496d`)
  `BasicDrawDevice` がダーティ矩形単位で `UpdateSubresource` するようになり、
  静止画面 421.9MB/秒 → 1.8MB/秒 (転送率 5.0% → 0.0%)、動きのある画面でも
  -87〜-98%。詳細 = [src/core/doc/D3D11Migration.md](src/core/doc/D3D11Migration.md) 追補節

- ✅ WINVER のモーダルウィンドウがマウス操作を受け付けない (src/core `49fdd011`)
  D3D9 → D3D11 移行の回帰。vblank 待ちをメインスレッドから VSync タイミング
  スレッドへ移動。詳細 = [src/core/doc/D3D11Migration.md](src/core/doc/D3D11Migration.md) 追補節
- ✅ SDL / generic の `Window.showModal` 実装 + generic で `onClick` が発火しない欠落
  (src/core `f6aa5900`) 詳細 = [src/core/doc/ModalWindow.md](src/core/doc/ModalWindow.md)
- ✅ モーダル表示中にタイマーが完全停止する / wake 投函失敗でタイマーが永久停止する
  / WINVER の Agent 入力がモーダルへ届かない (src/core `90698ee1`)
  詳細 = [src/core/doc/ModalWindow.md](src/core/doc/ModalWindow.md)
- ✅ Elements: overlay の出力先をホストのレイヤへ向けられるようにする
  (src/core `e2f05dbc` / `06085168` / `fbd51004` / `029c9413`)
  `ElementsPanel` を追加 (overlay とは別枠。manager のインスタンス列に入らない
  ので入力インターセプトのゲートもウィンドウクローズ抑止もダイアログ列挙にも
  影響しない)。`render_to_buffer` の書き込み先をレイヤのビットマップにするだけで
  z 順・トランジション・スクリーンショット・入力の帰属が一度に片付いた。
  入力の座標変換は不要 (surface を 0,0 にすると view local = レイヤ local)。
  **副産物として、overlay の提示が straight alpha でアルファを二重に掛けていた
  のを直した** (半透明の画素だけが薄く出ていた)。詳細 =
  [TODO-elements.md](TODO-elements.md) §8 / `src/core/doc/ElementsDialog.md`
- ✅ Elements: 同じチャンネルの `animate` が連ならない (elements `8f5f0145` /
  src/core `58cc0a81`) `delay` 中の束縛が自分の `from` を書き続けて先行の動きを
  打ち消していた。チャンネルごとに「いま支配している束縛 1 本」だけを反映する
  ようにして、`"delay"` 昇順に並べるだけで折れ線になるようにした。1 本しか無い
  チャンネルと別チャンネルの同時掛けは挙動不変。詳細 =
  [TODO-elements.md](TODO-elements.md) §9
- ✅ Elements: テーマの書体の並びを差し替えると以後のテキストが描かれなくなる
  (src/core `3310a2d0`) theme の `font_descr` は families を string_view で
  所有せずに持つ仕様なのに、engine 側が実体を static な `std::string` 1 本で
  使い回していたため、差し替えのたびに旧バッファが解放されて font_descr の
  コピーが宙を指していた。`clear()` はバッファを解放しないので「並びが長く
  なって再確保が起きた回でだけ壊れる」未定義動作で、ビルドによって出方が
  変わり不可解な症状に見えていた。**`font` を明示した widget だけ無事なら
  theme の書体の並びを疑う**。詳細 = [TODO-elements.md](TODO-elements.md) §6
- ✅ Elements 画面資材そのまま移植の拡張要望 7 件 (elements `365bc122` / `a2a36319`
  / `06c39b99` / `bd7b607d` / src/core `fcae740b` / `7352157f`)
  変数の読出と変化通知 (`ElementsDialog.getVar` / `listVars` / `onVar` / `watchVars`)、
  行テンプレート方式の一覧 `list`、スクロールバー `atlas_scrollbar`、つまみの
  9-slice と `at_var_offset`、named action の通知形をドキュメント化。OS フォントの
  family→ファイル解決 (5-7) は engine 側の課題として見送り。
  詳細 = [TODO-elements.md](TODO-elements.md)
- ✅ Elements の複数行テキストがレイアウトで壊れる (elements `c98276e1` / src/core `c5e156fa`)
  `default_label_styler` の limits / draw を改行対応に。`text_area` の高さ (1-b) は
  報告後の修正で解決済みだったことを実機確認、dialog の `size` (1-c) は仕様どおりで
  README 記載済み、DSL の lint (1-d) は不要になった。詳細 = [TODO-elements.md](TODO-elements.md)
