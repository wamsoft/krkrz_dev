# 課題一覧

krkrz_dev 全体で**残っている課題**の一覧。終わったものはここに置かず、[doc/history/](doc/history/README.md) へ移す。

- 詳しい内容が別の文書にあるものは、1 行とリンクだけにする
- 1 項目には «残っていること» を書く。長い経緯は別の文書か doc/history に置く
- 終わったら、行に ✅ と日付・コミットを付けて [doc/history/done.md](doc/history/done.md) へ移す (消さない。再発防止の記録)
- 計画用の `TODO-*.md` は作業中だけ直下に置き、終わったら `doc/history/` へ移す。残った宿題はここの 1 行にする

## 作業中・計画中の文書

| 領域 | 文書 | 残り |
|---|---|---|
| 標準ツール | [TODO-tools.md](TODO-tools.md) | macOS の配布の形、追加候補 |
| 本体の設定画面 (`-userconf`) | [TODO-userconf-native.md](TODO-userconf-native.md) | 家庭用機 (段階 6) |
| Windows 版の配布パッケージ | [TODO-windows-package.md](TODO-windows-package.md) | arm64、未確認の組み合わせ |
| FreeType 側のフォント名指定 | [TODO-fontname.md](TODO-fontname.md) | 未着手 |
| デモ | [data/ROADMAP.md](data/ROADMAP.md) | 未着手のデモ |

仕様と設計の文書は [src/core/doc/](src/core/doc/) にある (バージョン番号 = [Versioning.md](src/core/doc/Versioning.md)、
フォント = [FontEngine.md](src/core/doc/FontEngine.md)、GPU = [CanvasGPU.md](src/core/doc/CanvasGPU.md)、
WINVER の近代化 = [ModernizationRoadmap.md](src/core/doc/ModernizationRoadmap.md) など)。

## 次のリリースで移行メモに書くこと

[Versioning.md](src/core/doc/Versioning.md) の「移行メモ」= サマリとタグの説明の冒頭に置く一覧。リリース枝へ反映するときに拾う。

(今は無し。2.8.0 までの分は反映済み → [doc/history/done.md](doc/history/done.md))

## Elements / 画面 UI

| 優先 | 課題 | 残っていること |
|---|---|---|
| 中 | Elements の独自描画 (ThorVG 無し) の残り | Android での GPU 版の計測 / Windows ARM64 での CPU 版の表示確認 / layerExVector の文字を ThorVG 無しの本体で試す / (低) OpenGL ES の家庭用機で小さい部分の描き直しが CPU 版より 0.3ms ほど遅い。[ElementsVectorRendering.md](src/core/doc/ElementsVectorRendering.md) §8 |
| 低 | Elements を外した構成の後始末 | 使わない Elements 用のアイコン書体 (`elements_basic.ttf`) も `resource/` に入るので、外せるようにするか決める / 読み上げで `label` の `value` が伝わらない (AccessKit 接続部) / 読み上げデモの «右下パネル» の文言が残る |
| 中 | Elements: `text_metrics` LRU 化の効果を実機で計測する | §4 の LRU 化はデスクトップの合成シナリオでは差が出せなかった (フレーム間のばらつきに埋もれる)。**効果の確認は実案件の画面と、コンソール機 (CS) で行う。** 安定ラベルが大量にあり churn がゆっくりな画面 (メニュー / ステータス / 一覧など) を長時間出しっぱなしにして、上限を跨ぐ瞬間のフレーム落ちが消えるかを見る。`measure_text` のコストが高いコンソール機のほうが差は大きく出るはず。上限到達は「起動からの累計で 4096 種類」なので短いテストでは踏まない — 上限を実行時に下げられる口を先に足すと短時間で再現できる。詳細 = [ElementsAudit.md](src/core/doc/ElementsAudit.md) §4 |
| 低 | Elements の画面遷移を TJS へ公開 | navigator の `push` / `pop` / `replace` / `stack` と `languages`。検証ツールから「この画面へ飛ぶ」ため。変数系と `focus` / `activate` は公開済み |
| 低 | Elements の入力欄の中身をプログラムから差し替える | 初期値はビルド時の `"text"` だけ。`text_var` が `input_box` にも効くか確かめ、効かなければ足す ([元の要望](doc/history/elements.md) §5-8) |
| 低 | Elements の IME: 未確定文字列のインライン表示 | 変換中の文字列はアプリ側で描かず IME の窓に任せている。入力欄の中に直接出したい場合は `WM_IME_COMPOSITION` (GCS_COMPSTR) / SDL の `SDL_EVENT_TEXT_EDITING` を拾って elements のテキスト要素へ「未確定領域」として流す仕組みが要る。位置は追従済みなので実用上は困らない |
| 低 | 読み上げ: Phase C (`showModalJson` の専用ウィンドウ / 複数 Window) | Phase A / B (ダイアログ・`setGameA11y`・`a11yLayers`・`announce`・REPL の `.a11y` 系) と入力欄の文字単位の読み上げは 2026-10-04 に実装済み。残りは、`showModalJson` が開く専用ウィンドウにスクリーンリーダーの口を付けることと、メインウィンドウ以外の `Window` への対応。SSOT = [accessibility.md](doc/specification/accessibility.md) §7 |
| 低 | 読み上げ: 読み上げ中にゲーム画面へタッチを直接届ける (直接操作の領域) | VoiceOver / TalkBack 中は、読み上げツリーに載せていない部分へのタップがゲームに届かない。iOS の `UIAccessibilityTraitAllowsDirectInteraction` 相当の「直接操作」指定を `setGameA11y` 等に足す案。検討のみ。SSOT = [a11y-mobile.md](doc/history/a11y-mobile.md) §8 |
| 低 | 読み上げの小物 | ページ切り替えのタブ列と `slide_switch` が名前の無い部品として出る / コアデモのメニューの項目が読み上げに載っていない / 読み上げデモの音量が数値として伝わらない (Windows) / krkrz_android のサイドメニューに TalkBack 用の入口が無い ([記録](doc/history/a11y-mobile.md) §7) |
| 検討中 | Elements のキーリピートの統合 | 作る場所が 3 系統 (OS / elements / エンジン) のまま。推奨は案 C (早すぎる分を捨てるだけ、30 行程度)。完全に統合するならエンジンが刻む形だけが成り立つ。[ElementsAudit.md](src/core/doc/ElementsAudit.md) §6、[経緯](doc/history/done.md) |

## エンジン

| 優先 | 課題 | 残っていること |
|---|---|---|
| 中 | 固定長パスバッファ (`MAX_PATH`) の全体点検 | `common/utils/DebugIntf.cpp:533` に `tjs_char filename[MAX_PATH]` へ `Application->ExePath()` を長さ検査なしで `TJS_strcpy` している箇所がある (`TVPTJS2StartDump`)。Windows のパスは `MAX_PATH` を超えうるので、**同種の固定長バッファ + 無検査コピーが他にどれだけあるかを全体で洗い出し**、`tjs_string` / `ttstr` 化するか長さチェックを入れる。2026-08-19 の設定ファイル調査中に発見 (この件自体は今回の変更とは無関係の既存コード) |
| 中 | Layer / Bitmap / ImageFunction の統合 | ImageFunction の API 二重化と、プラグインが Bitmap を扱えない問題 (Layer 参照 26 ファイル) の再整理。**方針決定済 = P1 (tp_stub 共通アクセス口) → P2 (Bitmap へメソッド追加・ImageFunction は shim 化) → P3 (プラグイン対応) → P4 で共通基底 `ImageBuffer` の要否を判断**。B案はプロトタイプ実測済み (パッチ同梱)。着手は後日。SSOT = [ImageBufferUnification.md](src/core/doc/ImageBufferUnification.md) |
| 中 | DrawDevice overlay 描画口の汎用開放 | `PostRenderCallback` の tp_stub 公開 + WINVER 対応 (小) / dialog renderer の painter リスト化 (大) |
| 中 | FreeType 側のフォント名指定を GDI と揃える | `Font.addFont` で足したフォントが、GDI では通る名前 (日本語名・Regular 以外の書体のファミリ名・フルネーム) で引けず、ゲーム側が GDI 用と FreeType 用の名前を持ち分けている。name テーブルの名前を別名として登録する案を軸に、同名ファミリの選び方と戻り値の互換を検討する。「フォントラスタライザを glyphware へ一本化」の前提。SSOT = [TODO-fontname.md](TODO-fontname.md) |
| 中 | OS フォントの残り | (B-1) どのフォントにも無い文字を OS に問い合わせて補う (既定で入れるかを先に決める) / (B-2) iOS と Android で OS のフォントを名前で引けるようにする。[FontEngine.md](src/core/doc/FontEngine.md) 「OS のフォント」 |
| 中 | フォントラスタライザを glyphware へ一本化 | 現状の既定は WINVER=GDI / 非 WINVER=旧 FreeType で、glyphware (`rasterizer=2`) はどちらでも既定ではない。可変軸・シェイピング・BiDi・カラー絵文字・フォールバックが既定で効くようにするには一本化が本筋だが、**全案件の文字描画の見た目が変わりうる**ためパリティ検証が前提。→ [FontEngine.md](src/core/doc/FontEngine.md) |
| 中 | SDL ビルドの SEH 捕捉 | ゼロ除算・アクセス違反でログを残さず即死する。WINVER は translator + minidump あり |
| 低 | フォントエンジンの未対応 (計画) 4 件 | ①収録範囲を使った**言語別フォールバックの自動選択** (Elements は宣言式の `font_languages` で対応済みだが `Layer.drawText` / `Font.face` 側は未対応) ②圧縮 cmap/bitset による包含判定の最適化 ③`TVPGetAllFontList` へメタデータ名を合流 (設定 UI のフォント一覧反映) ④システムフォント全列挙 (`allowSystem`) の検索統合。SSOT = [FontEngine.md](src/core/doc/FontEngine.md) 「未対応 (計画)」 |
| 低 | Elements の ThorVG 文字ブリッジを glyphware 共通のヘッダーへ乗せ替える | glyphware master `21dc2af` で、ThorVG の `TvgGwBridge` を glyphware で埋める処理がヘッダーのみの `include/glyphware/TvgGwBridge.h` になった (glyphware 本体は ThorVG に依存しない。中身は本体の `common/visual/elements/GlyphwareTvgBridge.cpp` と同じ作りで、pixel size = upem に固定し呼び出しごとに張り直す)。乗せ替えるには `external/glyphware` を更新し、`glyphware::TvgBridgeHost{ resolve, user }` の resolve を `TVPGlyphwareFaceForToken` の包みにして `installTvgBridge` / `makeTvgBridge` を使う。吉里吉里固有の部分 (`TVPSetFontTvgBridgePointer` でプラグインへ表を渡す口・インストーラ) は残す。ほかのエンジンでは乗せ替え済みで、乗せ替えの前と後で画面が一致することを確認済み。「本体から ThorVG を外す」を進めるならブリッジごと要らなくなる |
| 低 | 縦組みの組版拡張 (ルビ / 縦中横 / 圏点 / 割注 / 字取り・段組・傍線) | `Layer.drawVerticalTextArea` の対応範囲は本文の組版のみ。ルビ等は行の中へ**入れ子の組版ボックス**を埋める話で、`LineItem` の拡張と入力マークアップ (本文文字列 1 本では表現できない) の設計がセットになる。段組は「入りきらない列を次へ渡す継続位置」、傍線は縦組み固有の位置決めが要る。必要になった時点で層から決める。SSOT = [FontEngine.md](src/core/doc/FontEngine.md) 「縦組み (drawVerticalTextArea) の未対応」 |
| 低 | 実行中にウィンドウのアイコンを差し替える口 (`Window.setIcon` 相当) | 本体には相当する口が無い (WINVER は windowEx プラグインの `setWindowIcon` / `resetWindowIcon` で可能)。WINVER には `DpiIcon` クラス (DPI に合わせた大きさで設定) があるが WINVER 専用なので、**SDL3 版と CS 機には実行中にアイコンを替える手段が無い**。入れるなら本体の Window にメソッドを足す (WINVER は `WM_SETICON`、SDL3 は `SDL_SetWindowIcon`)。引数は画像ストレージかレイヤ。常にフルスクリーンの機種では何もしない。windowEx から外した残りの機能 (Win32 固有の見た目 / IME / 小物) は移さない方針。経緯 = [WindowState.md](src/core/doc/WindowState.md) 8 章 |
| 低 | MSVC arm64 で `TJS_64BIT_OS` が定義されない | MSVC 分岐は `_M_X64` だけを見ているため、`arm64-windows(-win)` の 64bit 版でも未定義。win32/ の 64bit 分岐 (`Application.cpp` / `SysInitImpl.cpp` / `DetectCPU.cpp` 等) とプラグインフォルダ名に影響しうる。x86 専用の分岐 (`DetectCPU.cpp` 等) が混ざっているので、`_M_ARM64` を足すなら各使用箇所を見てから。Windows arm64 実機での確認が前提 |
| 低 | WINVER に繁体字のメッセージ文字列が無い | `messages.csv` の `cht` 列は SDL3/LIB へ `resource/messages-cht.json` として届くが、WINVER の PE 文字列テーブル (`win32/vcproj/string_table_*.rc`) は jp / en / chs の 3 種のみ。zh-Hant UI では PE リソースの言語解決でフォールバックする。`gen_messages.py` に `string_table_cht.rc` の出力を足し、`tvpwin32.rc` の Chinese (Traditional) ブロックへ `#include` すれば埋まる (設定ダイアログの文字列は既に繁体字あり)。→ `src/core/common/msg/text/README.md` |
| 低 | generic フラグの 3 種区別 | `kirikiriz_generic` が導入当時「CS (コンシューマ) 版」の意味だったため、案件スクリプトは generic = プラグイン静的リンク前提で分岐している。PC の SDL ビルドは CS でも WINVER でもない第 3 の形態なのに区別する手段が無い。案件側スクリプトにも影響するため改定は慎重に |
| 低 | プラグイン横断のリソース消費収集 IF | 命名規約 `getResourceUsage()` の策定から。ライセンス収集 IF と同じ枠組み |
| 低 | WINVER モダン化の残 | F-3 (入力)、HW mixer の直描画 |

## GPU・描画系プラグイン

| 優先 | 課題 | 残っていること |
|---|---|---|
| 中 | 2D メッシュ版 (Live2D / モーション系) と GL 版の機能差を詰める (モザイク・オフスクリーン合成ほか) | 2026-12-10 に本体の 2D メッシュ描画口を OpenGL ES 版にも実装し、Live2D・モーション系の 2D メッシュ版の DLL が GPU モードと OpenGL ES 版の両方の本体で動くようになった。ただし **OpenGL ES 版の本体では今の GL 版を既定のまま維持する** (2026-12-10 決定)。2D メッシュ版に無いもの: Live2D のモザイク (独自拡張)・Cubism 5.3 以降のオフスクリーン合成 (今は近似)・マスクの縁 (2 値)、モーション系のバッファ合成・ソースキャッシュ・圧縮テクスチャ、両方の GL コンテキストの復帰。**特にモザイクとオフスクリーン合成は描画口の形 (描画項目の種類) を広げる話で、GPU モード・OpenGL ES 版・kzgpu の関数表すべてにかかるので、着手前にすり合わせる**。SSOT = [CanvasGPU.md](src/core/doc/CanvasGPU.md) «2D メッシュ版と GL 版の機能差» |
| 中 | GPU モードの残り | Effekseer のカスタムマテリアル・GPU パーティクル・機種専用形式のシェーダー / macOS の Apple シリコン・MToon のモデル・Live2D の確認。[CanvasGPU.md](src/core/doc/CanvasGPU.md) «今後の方向»、[経緯](doc/history/done.md) |
| 中 | Emote/Motion リソースマネージャの共有 (再読込の削減) | `data/system/AffineSourceMotion.tjs` の `SimpleEmotePlayer` はプレイヤー生成のたびに `MotionResourceManager` を new しており、リソースキャッシュ (`Motion.ResourceManager`、既定 20MB、`motionCacheSize` で可変) が効かず、立ち絵 psb (数十 MB) を表示/アクションのたびにフル再読込している。**アクション毎のカクつきと、メモリ枯渇 (特に 32-bit) を招く**。ウィンドウ単位で 1 つの ResourceManager を共有すれば解消するが、単純な共有化 (window に持たせて addRef/共有) を試すと **emoteplayer プラグイン内部 (`V2Unlink`) が AV で即死**した — 複数 `EmotePlayer` が同一 ResourceManager を参照する構成をプラグインが想定していない疑い。**要調査**: (1) `Motion.ResourceManager` / `EmotePlayer` の参照所有モデル (unload が他プレイヤーの参照中リソースを解放していないか)、(2) 共有可能にするためのプラグイン側 IF、(3) 併せて `SwitchEmotePlayer` の base 別プレイヤーも同一 psb を二重ロードしていないか。回避として `motionCacheSize` 拡大 + 32-bit の pool 縮小 + LAA で当座の枯渇は解消済み (別項)。実機再現は E-mote 立ち絵のアクションが連続する場面 |
| 低 | Effekseer 本家へ SDL_GPU 描画部を戻す | krkreffekseer の GPU 版が使う描画部 (`EffekseerRendererSDLGPU`、SDL3 と Effekseer だけに依存) は fork (wtnbgo/Effekseer の `sdlgpu` ブランチ) にあり、krkreffekseer はそこから取得している。**GPU 関連の作業がすべて終わった時点で着手する** (2026-12-05 決定)。残り: 本家の CMake (`BUILD_SDLGPU=ON`、warnerror 等込み) での単体ビルド確認、PR 本文。未対応で PR に書くもの: カスタムマテリアル・GPU パーティクル・機種専用形式のシェーダーを外から差し替える口。取り込まれたら krkreffekseer の取得元を本家へ戻す。SSOT = [CanvasGPU.md](src/core/doc/CanvasGPU.md) «Effekseer の GPU 版» |
| 低 | krkrpocket (自由に画面を作れる `PocketUI` プラグイン) | 大きさが 640x360 固定 / 文字入力・スクロール・アナログ軸 / 透過 UI / 家庭用機の GPU 版と残り 1 機種の実機。本体には取り込まない (2027-01-01 決定)。[README](src/plugins/krkrpocket/README.md) |

## ビルド・配布

| 優先 | 課題 | 残っていること |
|---|---|---|
| 中 | 配布パッケージの外枠の残り | macOS (.app。Mac の実機が要る) / Linux の AppImage と Flatpak (需要次第)。Windows・Linux・Xbox は公開済み |
| 中 | リリースバイナリへの署名 (Authenticode) | 本体・プラグイン・標準ツールのリリースバイナリを定期的に作るようになったら、配布前に署名する手順が要る (2026-12-22 決定: 着手はそのとき)。今の署名は [krkrz_windows](https://github.com/wamsoft/krkrz_windows) の `sign` (Azure Artifact Signing 対応) だけで、対象はタイトルの配布パッケージの exe / dll とインストーラ。`make install` の出力 (`bin/<preset>/<config>`、`tools/`) は未署名。想定: 署名は install の後・zip にする前、対象の選び方 (Microsoft の署名は残す・自分が署名済みなら飛ばす) は krkrz_windows の `tools/krkrz_windows.py` のものを共用、CI で作るならサービスプリンシパルでログイン。決めること: 対象にする構成 (x86 / x64、WINVER / SDL)、月の署名回数 (Basic は 5,000 回、1 ファイル 1 回) に収まる頻度。アプリの配布者は、リリーサで exe を作り直した後に自分の署名へ置き換えられる。アカウント名などの組織固有の値はリポジトリに書かない |
| 低 | krkrz_web の小物 | 既定のリソースフォルダ名の見直し |

## 実機・他機種での確認待ち

作りは終わっていて、機械があるときにまとめて確かめるもの。

| 機種 | 確かめること |
|---|---|
| 家庭用機 | 内蔵メニューのパッドと指の操作 / Elements を外した構成の動作 / PocketDialog の実物のパッド / Elements のパネルのパッド操作 / スクリーンカバー |
| iOS / Android | 内蔵メニューの操作 / Elements を外した構成の動作 / `.efkzip` の読み込み (minizip の軽量化後。[記録](doc/history/minizip.md)) |
| Android | GLES3 経路の表示 / TalkBack を切ったときに `a11yActive` が 0 に戻るか |
| Steam Deck / Linux | GLES3 経路の表示 / Elements を外した構成 / DLL 版の Elements / 読み上げで内蔵メニューと PocketDialog を操作 / `-consolelog` の標準エラー側 / スクリーンカバー |
| macOS | 読み上げで内蔵メニューと PocketDialog を操作 / 全画面で OS のメニューが出るか / `-repl` の画面 ([記録](doc/history/console-tui.md)) / DLL 版の Elements / スクリーンカバー / Apple シリコンでの動作全般 / krkreffekseer (GLES3) |
| Web | GLES3 経路 (WebGL2) の表示 / PocketDialog の日本語変換とタッチ |
| Windows | 読み上げソフトでの DLL 版の Elements / SDL_GPU 版のスクリーンカバー / ゲームパッドの最終確認 |

GLES3 経路 = SDL 版で 2026-10-06 に初めて有効になった経路 (src/core `33a92114`)。Linux と Windows は確認済み。

## 検討中

| 優先 | 課題 | 残っていること |
|---|---|---|
| 検討中 | ブラウザ表示 (リモート画面・音声) | デスクトップ版をネイティブで動かしたまま本体を Web サーバにし、ブラウザに画面を出して音を鳴らし、操作を本体へ返す形態。2026-10-27 に実現性を検討: 画面は present 直前の最終画面を読み戻してタイル差分で送る方式を本線 (GL / GPU 描画も映る)、音は miniaudio の全ミックスを 1 本のストリームで送る、入力は Agent の注入口を流用、通信は既存 `ReplWebServer` に WebSocket を足す。段階案はミラー → タイル差分 + 音声 → ヘッドレス → 映像コーデック。AudioWorklet / WebCodecs が secure context 必須なので LAN 公開には TLS 等の手当てが要る。SSOT = [RemoteDisplay.md](src/core/doc/RemoteDisplay.md) |

## 未修正の既知バグ (回避策で運用中)

レイヤ合成の 2 件は**エンジン側のバグの可能性が高く未調査**。直したら回避規約を外せる。

| 課題 | 症状と回避 |
|---|---|
| primary レイヤ直描き / primary 直下の非全画面レイヤ | primary へ直接 `drawText` するとグリフが崩れ、primary 直下の半透明 `ltAlpha` レイヤが白帯化する。`Layer.type` を明示設定した後の `drawText` も崩れる。CPU フラグ (`-cpuavx2=no` / `-cpusimd=no`) で症状が変わるが SIMD パリティテストは全合格なので、レイヤ種別ごとの関数選択・dispatch 経路が疑わしい。DrawDevice 非依存。**回避**: 描画は必ず「primary の全画面 opaque 子レイヤ (demolib の `base`/`stage`)」以下で行う。デモ全体に適用済み (`data/demolib/readme.txt` / `data/README.md` に注意書き) |
| 非全画面の入れ子レイヤの `Layer.type` ブレンド | primary→stage→bg→sp のような**非全画面の孫レイヤ**に `Layer.type` でブレンドを設定すると、多くの型 (`ltOpaque` / `ltAlpha` / `ltMultiplicative` / `ltDodge` / `ltDarken` / `ltLighten`) でそのセルが真っ黒になる (`ltAdditive` / `ltSubtractive` / `ltScreen` は正常)。上と同じ合成器系統の別 facet の可能性。**回避**: ブレンド比較はレイヤツリー合成ではなく `Layer.operateRect` (CPU 合成) を使う。`layer_basic` デモはこの方式 |
| WINVER: `windowEx.dll` を読み込むと例外 | 「メンバ "console" が見つかりません」。2.7.0 でも同じ (2026-12-23 のビルドで確認)。原因は未調査 |
| WINVER: `layerExDraw.dll` と `layerExVector.dll` を両方読み込むと例外 | 「FAILED: get property value」。後から読んだほうが失敗する (順番を逆にしても同じ)。2.7.0 でも同じ。**回避**: どちらか片方だけを使う。原因は未調査 |
| `Window.drawDevice` の代入が失敗すると窓が壊れる | `tTJSNI_BaseWindow::SetDrawDeviceObject` は古い DrawDevice を先に破棄してから新しい方の `SetWindowInterface` を呼ぶので、そこで例外になると (SDL3 ビルドを `-drawdevice=sdl` で起動して OpenGL 系へ切り替えた等) 戻す先が無く、そのまま続けるとクラッシュする。2026-11-09 に窓を OpenGL 無しで作る構成が Windows にも広がって表に出た (macOS は以前から)。**回避**: 切り替えられない起動のしかたでは代入しない (コアデモの `enableGLMode` は `-drawdevice=sdl` を見て GL シーンを飛ばす)。直すなら、新しい方の初期化が通ってから古い方を破棄する順にする |

## 低優先・保留

- MF SourceReader の WINVER YUV 対応
- Elements WINVER 展開のクリーンアップ / web REPL の重複プラグインの削除
- glyphware: ThorVG 系のバイト共有最適化 / `fonts.json` スキーマ拡張
- tjsDataPack のライセンス収集 IF 対応 (保留)
- リップシンクの母音判定精度向上とデモ
- Elements 遷移エフェクト Phase C (GPU present 拡張・optional)
- krkrlive2d の zip まわりの軽量化 (見送り中。次にドライバの zip を触るときに検討。[記録](doc/history/minizip.md) 段階 3)
- `-replweb` 稼働中に本体がモーダル (`System.inform` 等) を出すと HTTP API が全部止まる。 動的ハンドラはメインスレッド実行なので、 モーダルを閉じるまで`/cmd` も `/pad/exec` も返らず、 静的配信だけ生きているので「一部だけ応答する」紛らわしい状態になる (REPL も drain されないので中から復帰できない)。 **利用側は「実行できない条件をハンドラで先に弾いて 4xx を返す」で回避できる**ので優先度は低い。 本体側の案は (a) `/state` に「モーダル待ち」を出して UI が「死んだのか待っているだけか」を切り分けられるようにする (安い) (b) `-replweb` 稼働中はモーダルを出さずログと SSE へ流すオプション。 → 上の «web REPL の modal 転送» と同じ系統
- `-demotestcap` (ギャラリー全シーンの自動キャプチャ) は各シーンの最初のページしか撮らない。複数ページあるシーン (GL Canvas 5 ページ等) の残りは REPL から送って撮っている (手順 = `src/core/data/demolib/readme.txt`)。シーン側に「ページ数とページ送り」の口 (`onDemoTest` と同様のフック) を足せば巡回時に全ページ撮れる

## デモ

未着手は `sound` / `sound_3d` / `video` / `storage` / `ui_flow` / `data_parse` / `net_demo` / `movie_alpha` /
`archive_demo` / `richtext_demo` の 10 本 (多くは資材待ち = [data/DEMO-ASSETS.md](data/DEMO-ASSETS.md))。ほかに複合デモ
`gl_plugin_mix`、elements_gallery への 4 点の追加、プラグインの sample/ の整理、WIN 専用プラグインのデモ、
krkrz_web のランチャの起動トークン (スラッシュ入り)。詳細 = [data/ROADMAP.md](data/ROADMAP.md)。
