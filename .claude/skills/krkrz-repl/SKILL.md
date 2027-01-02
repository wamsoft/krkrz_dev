---
name: krkrz-repl
description: 吉里吉里Z (krkrz) の SDL3 / WINVER ビルドを REPL 経由でエージェントから駆動するためのリファレンス。krkrz を起動して TJS スクリプトを評価・検証・デバッグする、startup.tjs を介さず明示的に処理を開始する、入力イベント (キー/マウス) を注入する、画面をキャプチャして目視確認する、Elements ダイアログを観測・操作する、例外やダイアログ表示をコンソールで観測する、コアデモ全シーンを自動巡回してキャプチャで表示確認する (-demotest / -demotestcap)、といった場面で使う。**外部エージェントは console(CONIN$) に打てないので -replfile ファイルチャネルが本命**。起動フラグ (-repl / -replfile / -nostartup / -loglevel / -display / -ignoremouse)、ファイルチャネルのプロトコル、Agent API (入力注入 / captureScreen / dialogs / dialogClick)、ドットコマンド (.cap/.dlg/.click/.mem 等)、REPL 駆動時の挙動変更 (例外で即終了しない / inform と例外ダイアログがコンソールに出る) を網羅。TJS2 言語仕様そのものは skill `tjs2`、本体クラス API は skill `krkrz` を参照。
---

> **パスの基点**: 本文の相対パスは **engine ルート基準** (krkrz_dev では `src/core/` を前置。下記参照)。作業ディレクトリが krkrz_dev 以外 (krkrz_android / krkrz_ios などの外枠や案件フォルダ) のときは **`${KRKRZ_BASE}/krkrz_dev/` を前置して**読む (`echo $KRKRZ_BASE` で実パスを確認。マシンごとに値が違うので絶対パスは書き込まない)。

# krkrz REPL 駆動リファレンス

krkrz SDL3 ビルドには対話型 TJS シェル (REPL) が組み込まれている
(engine の `common/utils/REPL.cpp`)。エージェントが krkrz を立ち上げて
スクリプトを評価・検証するための仕組み。

## リポジトリ構成による読み替え (最初に確認)

このスキルは engine repo (krkrz.git / krkrz_develop.git) を対象にするが、
チェックアウト形態が 2 通りあり、**engine ソースのパス表記だけが異なる**。
REPL / Agent のプロトコルや TJS 側の使い方は同一。

| 形態 | engine ルート | 例: REPL 実装 | data 既定 | ビルド |
|---|---|---|---|---|
| engine 単独 (`krkrz` 等) | リポ直下 | `common/utils/REPL.cpp` | `data/` | `cmake --preset x64-windows` |
| umbrella (`krkrz_dev`) | `src/core/` | `src/core/common/utils/REPL.cpp` | `src/core/data/` | `make`(プリセットは `src/core/CMakePresets.json`) |

以降の本文は engine ルート相対 (`common/...`, `sdl3/...`, `doc/...`) で書く。
**umbrella で作業しているなら `src/core/` を前置して読む**。

**REPL 本体 + `-replfile` チャネルは全デスクトップ変種で有効** (`KRKRZ_REPL`
は `KRKRZ_DESKTOP` 既定。WIN32 = ON なので **WINVER (`x64-windows-win`) でも
TJS eval / 状態確認が `-replfile` でできる**)。REPL/実行キュー/ファイルチャネルは
`common/` にあり SDL 非依存。**Agent API・captureScreen も WINVER 対応済**
(2026-07-31):
- **Agent API** は `common/environ/AgentControlIntf.cpp` に共通化済。入力注入だけ
  `AgentInput` seam (`generic/environ/AgentInput.cpp` = SendMouseMessage/SendMessage、
  `win32/environ/AgentInput.cpp` = OnMouse*/OnKey*) でプラットフォーム分離。SDL3 /
  WINVER 両方で `Agent.click` / `keyPress` / `dialogs` / `dialogClick` / `text` が動く。
- **screencapture** も `BasicDrawDevice::FulfillScreenCapture[FromBackBuffer]` 実装済で
  WINVER で `System.captureScreen` / `Agent.captureScreen` が overlay 込み PNG を保存できる。

したがって **WINVER でも SDL3 と同様に GUI 検証 (入力注入 + captureScreen 目視) が可能**。
起動時の設定画面 (`-userconf`) とバージョン情報 (`-about`) も、どちらの変種でも本体の窓に出る。

## 重要: 作業に入る前に

1. **外部エージェント (Claude) が GUI の krkrz を駆動するなら `-replfile=<dir>`
   ファイルチャネルを使う**。`-repl` の console REPL は Windows で `CONIN$`
   (実コンソール) を読むため、ツールからは打ち込めない。ファイルチャネルなら
   `cmd`/`resp` ファイルの Write/Read だけで逐次駆動でき、`captureScreen` の
   PNG を Read で目視確認できる。→ 下の「ファイルチャネル駆動」。
2. REPL 駆動時は **例外で即終了しない / inform・例外ダイアログがネイティブ
   message box でなくコンソールに出る**。この差分を前提にログを読む。
3. `-replfile` と `-repl` は独立に起動できる (両方同時も可)。メイン実行は
   共有キュー `ReplMainQueue` で直列化される。

## 起動フラグ

| フラグ | 意味 |
|---|---|
| `-repl` | console REPL (CONIN$ 直読み) を起動。人間の対話向け。`-repl=no/off/false/0` で抑止。`-repl=new` は新しいコンソール窓で開く。 |
| `-repltui=auto\|no` | console REPL の画面の形 (既定 `auto`)。行編集と VT が使える端末では、入力部の上に区切り線 (警告・エラーの件数) を出し、ログは必ずその上へ流す。**F2** でログ表示 (遡り・検索・絞り込み)。`no` で区切り線なし。`-replfile` / `-replweb` の出力は変わらない。 |
| `-replfile=<dir>` | **ファイルチャネルを起動 (外部エージェント向け、本命)**。`<dir>` の `cmd`/`resp` ファイルで駆動。`-repl` と独立。 |
| `-replweb[=port]` | HTTP+SSE サーバ (既定 127.0.0.1:8899)。`GET /`=ブラウザ REPL ページ / `GET /events`=ログ SSE / `POST /cmd`=TJS 評価 / `GET /sub/<ch>`=汎用 SSE / `GET|POST /watch` + `GET /sub/watch`=監視式。`GET /` は Console / Watch / Pad のタブ UI (上のバーにイベント停止 / 終了)。`POST /pad/exec` は複数行スクリプトをまるごと実行できる。**`-replwebidle` は既定 5 秒で有効** = ブラウザを閉じたらアプリも終了 (`=no` で無効。ただし **一度でも SSE 購読が来てから武装**するので、curl だけ / 未接続の駆動は落ちない)。`-replwebopen=app|tab|no` で端末起動時もブラウザを開ける。**curl でも駆動できる** (`curl -X POST -d 'expr' http://127.0.0.1:8899/cmd`)。 |
| `-nostartup` | startup.tjs の自動実行を抑止。window 無し起動でも即終了しない。明示的にスクリプトを呼んで初めて処理が始まる。`-nostartup=no/off/false/0` で無効。 |
| `-consolelog=<off\|error\|warn\|info\|debug\|all>` | 端末 (標準出力 / 標準エラー) に出すログの重さ。**指定しなければ `-repl` のときだけ `info`、`-replfile` / `-replweb` だけの起動では何も出ない**。出力をファイルに受けてログを読むなら `-consolelog=info` を付ける。付けなくても `.log` (`-replfile` から送れる) では読める。 |
| `-loglevel=info` | ログを出す元の重さ (全出力先に効く)。`Debug.message` は info。`MASTER` ビルドでは無視。詳細まで端末で見るには `-loglevel=debug -consolelog=debug`。 |
| `-display=<番号\|名前>` | 起動するディスプレイ (モニタ) の指定。**マルチディスプレイ環境でメインディスプレイを占有せずに検証したいときに使う**。番号は 1 origin (Windows の `\\.\DISPLAYn` の n)、名前はモニタ名の部分一致、`primary` も可。`-display=list` で一覧をログ出力。WINVER / SDL3 両対応。 |

> ⚠ **`-replweb` の既定ポート 8899 は PC 全体で 1 つ**。 別のセッション
> (あるいは user 本人) の krkrz が先に握っていると、 後から起動した自分の
> アプリはポートを取れないのに **自分のログには `listening on http://127.0.0.1:8899/` が出る**ので気付けず、 `curl` は
> **相手のアプリを駆動する**。 検証で起動するときは **`-replweb=<固有ポート>` を明示**すること
> (ブラウザを開かせたくなければ `-replwebopen=no` も)。 `-replfile` の
> チャネルは自分のディレクトリなので必ず自分のアプリに届く — **HTTP とファイルチャネルで
> 結果が食い違ったらこれを疑う**。 確定は `Get-CimInstance Win32_Process -Filter "Name='krkrz64.exe'"` で
> ExecutablePath / CommandLine を見る。

### WebServer クラス (`-replweb` の拡張登録口)

`KRKRZ_REPL_WEB` ビルドではスクリプト/プラグインが web サーバへ機能を追加公開できる
(常時登録可、サーバ稼働時のみ配信)。**ハンドラは常にメインスレッド実行**。

- `WebServer.register(prefix, handler)` — 動的ハンドラ (最長一致)。
  `handler(%[method,path,query,body,bytes])` → 文字列=200 JSON / octet /
  整数=status / void=204 / `%[status,mime,body]`
- `WebServer.serveStatic(prefix, storageDir)` — Storages 経由の静的配信 (".." 拒否)
- `WebServer.broadcast(channel, text)` — `/sub/<channel>` 購読者へ SSE 配信
- `WebServer.active` / `WebServer.url` (= `System.replWebURL`)

詳細は engine `doc/REPL.md` の「ブラウザ REPL / Web サーバ」節。threepp の
ブラウザ編集 UI (threepp/docs/webui.md, `/ui/` + `/app/` + `/api/three/`) が実利用例。
検証は curl で足りる: ハンドラ登録は `-replfile` チャネルか `/cmd` から eval →
`curl http://127.0.0.1:8899/<path>` で応答確認。

代表的なエージェント起動 (ファイルチャネル + ゲーム画面あり):

```
krkrz64.exe <ABS_DATA_DIR> -replfile=<ABS_CHANNEL_DIR>
```

`-nostartup` を付けると startup.tjs を実行しない静止起動 (window も無い)。
描画やダイアログ検証には window が要るので、その場合はチャネルから明示的に
Window を作るか、startup.tjs を実行させる。

exe は krkrz_dev のビルド出力を使う (リポジトリルート相対):

- SDL3 版:   `build/x64-windows/core/Release/krkrz64.exe`
- WINVER 版: `build/x64-windows-win/core/Release/krkrz64.exe`

プロセスの起動・停止は skill `dev-toolkit:appctl` の規約に従うこと (PID を記録し、停止は
その PID のみ・exe パス照合付き。`taskkill /IM krkrz64.exe` のようなイメージ名
一括 kill は並行セッションを巻き添えにするため禁止)。`dev-toolkit:appctl` は
プラグイン `dev-toolkit` 収録なので、同梱ヘルパ `scripts/appctl.sh` の位置は
そちらの SKILL.md を見る (`$APPCTL` に入れてある想定で以下は書く)。

シェル操作そのものは skill `dev-toolkit:msys2` の起動定型に従う
(`MSYSTEM=MSYS /c/msys64/usr/bin/bash.exe -lc '...'`)。素の `bash` 呼びは
Git Bash を引いてしまう。

```bash
export APPCTL_DIR="$SCRATCHPAD/appctl"
S="$APPCTL"                    # dev-toolkit:appctl の scripts/appctl.sh
CH="$SCRATCHPAD/replchan"

bash "$S" start krkr \
  "$REPO/build/x64-windows-win/core/Release/krkrz64.exe" \
  "$REPO/src/core/data" -readencoding=UTF-8 -replfile="$CH" -consolelog=info
# ... チャネル経由で評価・検証 ...
bash "$S" stop krkr
```

### パスの落とし穴

プロジェクトディレクトリ引数は **exe からの相対**で解決される。リポジトリの
data ディレクトリを使うなら **絶対パス**で渡す。相対 `data/` だと
`build/.../Release/data/` を探して "startup.tjs が見つかりません" になる。

リポジトリルート相対では `src/core/data/` ( umbrella の場合 )。engine 単独チェックアウト
なら `data/`。いずれも **絶対パスに展開して**渡すこと。

## REPL 駆動時の挙動変更 (このビルドで実装済み)

`TVPReplActive` (REPL 起動中 true、`SysInitIntf.h`) を見て、`Application->MessageDlg`
を呼ぶ各ラッパ側で分岐している (override 実装の `SDL3Application::MessageDlg`
本体は無改造)。

- **例外で即終了しない**: `TVPShowScriptException` は REPL 中、ネイティブ
  ダイアログ表示も `TVPTerminateSync` も行わず、例外メッセージ + trace を
  ERROR の重さのログとしてコンソールに出すだけ。修正して再 eval できる。
- **System.inform → コンソール**: `TVPShowSimpleMessageBox` が REPL 中は
  `[dialog] caption: text` をログに出すだけで、ブロッキングな message box を
  出さない (既定応答で進む。応答取得は将来拡張)。
- **致命エラー (ShowException)**: `TVPLOG_CRITICAL` で出力済みなので REPL 中は
  message box を抑止。
- **System.confirm / Storages.selectFile / Storages.selectDirectory → エージェント応答**:
  REPL 中はネイティブモーダルを出さず、下記「モーダル応答チャネル」でエージェントが
  実際に応答を返せる (応答口が無ければ confirm は既定 Yes、選択はネイティブへ)。
  `System.inputString` も本体実装済みでこのチャネルに乗る (2026-09-25 実測)。

## モーダル応答チャネル (confirm / 文字列入力 / 選択肢 / ファイル選択)

`-replfile=<dir>` 駆動中、本体が `System.confirm` / `System.inputString` / `System.choice` /
`Storages.selectFile` / `Storages.selectDirectory` を実行すると、**cmd/resp とは別の専用ファイル対**で
応答を求めてくる。メイン実行はブロックするが、応答は別プロセス (エージェント) が
直接書くのでデッドロックしない。

プロトコル (`<dir>` 配下、cmd を投げた後):
1. 本体が要求 JSON を `<dir>/modal` に書く。例:
   - `{"type":"confirm","caption":"確認","text":"続行?"}`
   - `{"type":"inputString","caption":"題名","prompt":"入力してください","default":"きてい"}`
   - `{"type":"choice","caption":"確認","text":"保存しますか?","choices":["yes","no","cancel"],"default":2}`
   - `{"type":"selectFile","name":"","title":"開く","save":false}`
   - `{"type":"selectDirectory","name":"","title":"フォルダ","save":false}`
2. エージェントは `modal` の出現を検知し、応答を **`<dir>/modalresp`** に書く
   (プレーン文字列):
   - confirm         : `yes` `y` `1` `true` `ok` が真、**それ以外は偽**
   - inputString     : `ok<改行><入力値>` / `cancel` 単独でキャンセル (void が返る)
   - choice          : 選んだ要素の文字列 (大小文字は区別しない) か index。空 / 該当しない値 = `default`
   - selectFile/Dir  : 返すパス (直接入力でよい) / 空文字列 = キャンセル

   ⚠ **種別ごとにキャンセルの書き方が違う**。汎用の 1 文字列では済まないので
   `modal` の `"type"` を見て振り分けること (`cancel` を selectFile に返すと
   「cancel という名前のパスを選んだ」ことになる)。
3. 本体が `modalresp` を読み、`modal`/`modalresp` を削除して処理続行 → 通常どおり
   `resp` に最終結果が出る。

つまり **selectFile/selectDirectory はダイアログを出さず、エージェントが返したい
パスを `modalresp` に直接書けばそれが選択結果になる** (`name` に正規化されて書き戻る)。

手順のキモ: `cmd` を投げたら `resp` を待つ前に **`modal` の出現をポーリング**し、
出たら `modalresp` を書く。その後 `resp` が出る。PowerShell 例:
```powershell
# cmd 送信後
while (-not (Test-Path "$chan/modal")) { Start-Sleep -Milliseconds 30 }
[IO.File]::WriteAllText("$chan/modalresp", "yes")   # or "ok`n<値>" / "cancel" / パス / "no" / ""
# この後 $chan/resp が出るので通常どおり読む
```

⚠ **答えないと `resp` は返らない**。本体は既定 30 秒 (`-replmodaltimeout=<秒>`、0 で無限)
待ってから TJS 例外を投げる。モーダルを出しうる式を投げるハーネスは、`resp` 待ちループの中で
`modal` も見て、出たら種別に応じて答えること。

スクリプト側から「いま REPL で駆動されているか」は `System.replActive` (読み取り専用) で分かる。
`startup.tjs` の実行中から真 (SDL3 / WINVER とも)。⚠ 2.8.0 までの WINVER は REPL が起動スクリプトの後に
有効になり、実行中は偽で、その間の例外はネイティブダイアログで止まった。古い exe を駆動するときは
`System.getArgument("-replfile")` を併用する。

## ファイルチャネル駆動 (エージェント推奨)

`-replfile=<dir>` で起動すると、`<dir>` 配下のファイルで REPL を駆動できる。
console を介さないので Claude のツール (Write/Read) でそのまま操作できる。

プロトコル (lockstep):

1. コマンド (UTF-8 TJS) を `<dir>/cmd.tmp` に書き、`<dir>/cmd` に rename。
2. チャネルが実行し、結果 JSON を `<dir>/resp` に書く
   (`{"ok":bool,"result":"<pretty>","error":"<msg>"}`)。
3. `resp` の出現を待って読み、**削除してから**次の `cmd` を出す。
   (未読 `resp` が残る間は次コマンドを処理しない)

PowerShell ヘルパ例 (Move-Item で atomic rename → resp 待ち):

```powershell
function Send-Cmd($script, $timeoutMs = 5000) {
    $cmdTmp = "$chan/cmd.tmp"; $cmd = "$chan/cmd"; $resp = "$chan/resp"
    [IO.File]::WriteAllText($cmdTmp, $script, [Text.UTF8Encoding]::new($false))
    Move-Item -Force $cmdTmp $cmd
    $sw = [Diagnostics.Stopwatch]::StartNew()
    while ($sw.ElapsedMilliseconds -lt $timeoutMs) {
        if (Test-Path $resp) { Start-Sleep -Milliseconds 30
            $c = [IO.File]::ReadAllText($resp); Remove-Item -Force $resp; return $c }
        Start-Sleep -Milliseconds 30
    }
    "<TIMEOUT>"
}
```

起動 → 数秒待って window/DrawDevice 初期化 → `Send-Cmd` でコマンドを送る。
`win` 等 startup.tjs のグローバルもそのまま参照できる。

- 1 コマンド = 1 式/1 文。**複数文を `;` で繋ぐと syntax error** になることが
  あるので、分割送信するか `(function(){ ...; return x; })()` で包む。

## Agent API (入力注入 / キャプチャ / ダイアログ制御)

`Agent` は `System` 同様インスタンス不要でクラスメソッドを呼ぶ (SDL3 / WINVER +
`KRKRZ_USE_REPL` で登録。`KRKRZ_REPL=OFF` で消える)。入力は
実入力と同じ経路を通るのでゲームにも Elements ダイアログにも届く。
**Elements なしのビルド (`KRKRZ_USE_ELEMENTS=OFF`) でも登録される**が、使えるのは
入力注入 (`mouse*` / `click` / `wheel` / `key*` / `text`)・`ignoreRealMouse`・`imeStatus`・
`captureScreen`・`lastCapture` だけ。ダイアログ / 読み上げ系 (`dialogs` / `dialogTree` /
`dialogClick` / `dialogFocus` / `closeDialog` / `closeAllDialogs` / `a11y*`) はメンバーごと無く、
REPL の `.dlg` / `.dlgclose` / `.a11y*` / `.say` は «not available» を返す。

| メソッド | 用途 |
|---|---|
| `Agent.mouseMove/mouseDown/mouseUp(x,y[,btn[,shift]])` | マウス (論理座標、btn: 0=左1=右2=中) |
| `Agent.click(x,y[,btn[,shift]])` / `Agent.wheel(delta,x,y)` | クリック (move+down+up) / ホイール(120単位) |
| `Agent.keyDown/keyUp/keyPress(vk[,shift])` | キー (vk は `VK_*` 数値、例 `VK_RETURN`) |
| `Agent.text(str)` | アクティブダイアログへテキスト入力 (input_box 等) |
| `Agent.ignoreRealMouse` | 真にすると**実マウス入力を捨てる**(Agent の注入だけ通す)。起動オプション `-ignoremouse=yes` でも設定可。人がポインタを動かしても測定が汚れない。⚠有効中は人の手でマウス操作できない |
| `Agent.dialogs()` | アクティブダイアログ配列 `%[index,modal,active,screen,focused,x,y,w,h]` |
| `Agent.closeDialog()` / `Agent.closeAllDialogs()` | 最前面 / 全ダイアログを閉じる |
| `Agent.dialogClick(i,id)` / `Agent.dialogFocus(i,id)` | id 指定で起動 / フォーカス (座標不要) |
| `Agent.captureScreen(path[,x,y,w,h])` | overlay 込み実画面を**次フレーム**で PNG 保存 (戻り値=path) |
| `Agent.lastCapture()` | 直近キャプチャ結果 `%[path,width,height,ok]` |
| `Agent.a11yTree()` | 読み上げツリー (スクリーンリーダーに見えるもの) を JSON 文字列で。`{"dialogs":[…],"game":…}`。スクリーンリーダー無しでも取れる |
| `Agent.a11yLog([since])` | 読み上げログ `%[lines, next]` (「おおよそ何と読むか」の行: `[focus]` / `[value]` / `[state]` / `[caret]` / `[polite]` …)。REPL 稼働中だけ溜まる |
| `Agent.a11yAction(node, action[, arg])` | スクリーンリーダーと同じ経路で操作 (キー合成ではない)。action = click / focus / increment / decrement / set_value |

検証フロー例 (ファイルチャネル)。`$CAP_DIR` はセッションの scratchpad など
書き込み可能な作業ディレクトリの絶対パス:

```
Send-Cmd "win.openMenu()"
Send-Cmd "Agent.dialogs()"                       # 状態確認 (screen/rect)
Send-Cmd "Agent.click(255,80)"                   # 座標クリックで遷移
Send-Cmd "Agent.dialogClick(0,'sound')"          # or id 指定で操作
Send-Cmd "Agent.captureScreen('$CAP_DIR/cap.png')" # 即 return、~1 フレーム後に保存
# (少し待って) Read tool で cap.png を開いて目視確認
```

`captureScreen` は内部で `RequestUpdate` を呼ぶのでアイドルでも保存される。
既定 DrawDevice は `SDLOGLDrawDevice` (GL) で、`glReadPixels` 経由で読み戻す。
**PrintWindow/BitBlt では GL クライアント領域が黒くなる問題を回避**できるのが
利点 (走らせて数百 ms 待って captureScreen→Read で目視、が定番)。

## stdin への TJS 送り込み (console REPL / 人間向け)

REPL worker は `ic_readline` (icline) または fgets shim で 1 行ずつ読む。
worker からのリクエストは main スレッドの `TVPDrainREPL()` が毎フレーム
1 件 drain して `TVPExecuteExpression` で実行する。

### バッチ実行 (推奨: 検証・スモーク用)

複数行を流して結果を拾う (data パスは絶対パスで、自分の構成に読み替え):

```bash
printf '%s\n' \
  'var w = new Window(); w.setSize(320,240); w.visible = true;' \
  'Debug.message("hello from repl");' \
  '1 + 2 * 3' \
  'exit' \
  | krkrz64.exe <ABS_DATA_DIR> -repl -nostartup -loglevel=info
```

`=>` 行が評価結果。`exit` / `quit` で REPL を閉じてプロセス終了。

### cmd / PowerShell から人が使うとき (Windows)

本体は窓アプリなので、シェルから `krkrz64.exe` を直接起動すると入力をシェルと取り合う。
exe の隣の **`krkrz64.com`** (コンソール用の起動役。REPL のあるビルドで一緒に作られる) が
本体を同じ引数で起動して終わるまで待つので、**拡張子を付けずに `krkrz64 data -repl`** と打つ
(シェルは `.com` を `.exe` より先に選ぶ)。エージェントの駆動 (`-replfile`) には関係しない。

### icline と TTY の注意

既定ビルドは icline (行編集・履歴・色) を使い、raw TTY を期待する。
パイプ stdin だと挙動が乱れる場合があるため、**エージェント/ヘッドレスで
パイプ駆動するなら `KRKRZ_REPL_LINE_EDIT=OFF` でビルド**すると fgets ベースの
shim (`KRKRZ_REPL_NO_ICLINE`) になり、パイプ stdin をそのまま素直に処理できる。

- engine 単独: `cmake --preset x64-windows -DKRKRZ_REPL_LINE_EDIT=OFF`
- umbrella: `PRESET=x64-windows CMAKEOPT='-DKRKRZ_REPL_LINE_EDIT=OFF' make prebuild build`

### 長いスクリプトは Storages 経由

複数行スクリプトは stdin で送るより、ファイルに置いて REPL から呼ぶ方が確実:

```tjs
Scripts.execStorage("mytest.tjs");      // data/ 配下 (autopath)
```

`-nostartup` で立ち上げてから上記でテストを開始する、が基本フロー。

## ドットコマンド

`.help` で一覧。**console / `-replfile` / `-replweb` の 3 フロントすべてで使える**
(ファイルチャネルでは先頭が `.` の行がドットコマンドとして扱われ、出力行が
応答 JSON の `result` に改行区切りで入る)。主なもの:

| コマンド | 用途 |
|---|---|
| `.help` | コマンド一覧 |
| `.clear` | multiline 入力を破棄 |
| `.depth [N]` / `.compact [on/off]` | 結果の pretty-print 設定 |
| `.mem` | メモリ要約 1 行 (File/Bitmap/Sound/Global/Process/SysAlloc) |
| `.memdump` | 全メモリ統計をログへ (`TVPHeapDump`) |
| `.memsites [N] [関数名の一部]` | 生存確保を呼び出し元別に上位 N 件 (診断ビルド + `-memstatsite` 起動時のみ) |
| `.sysalloc` | システムアロケータ情報 |
| `.filecache` / `.imagecache` | ファイル/画像キャッシュ一覧をログへ |
| `.memoverlay [on/off]` / `.padoverlay [on/off]` | 画面オーバレイ表示トグル |
| `.mempeakclear` | peak_used リセット |
| `.cap [path]` | 画面キャプチャ (`Agent.captureScreen`、省略時 agent_cap.png) |
| `.dlg` / `.dlgclose` | ダイアログ一覧 / 全クローズ (`Agent.dialogs`/`closeAllDialogs`) |
| `.click X Y` | (X,Y) にクリック注入 (`Agent.click`) |
| `.a11y` | 読み上げツリーを表示 (`Agent.a11yTree`) |
| `.a11ylog [N]` | 読み上げログの N 行目以降 (`Agent.a11yLog`) |
| `.a11ydo <node> <action> [arg]` | 読み上げツリーのノードを AT の経路で操作 (`Agent.a11yAction`)。node は `.a11y` の id (画面 JSON の `"id"` / setGameA11y の id / `layer:<Layer.name>` / `#<hex>`) |
| `.say <text>` | `ElementsDialog.announce` |
| `.watch` | 監視式の一覧を `id: 式 = 値` で表示 (表示前に全件評価) |
| `.watch add EXPR` | 監視式を追加して即評価 (式は空白を含んでよい) |
| `.watch rm ID` / `.watch rm all` | 監視式の削除 / 全消し |
| `.watch edit ID EXPR` | 監視式の差し替え |
| `.watch auto [ms/on/off]` | 自動更新の間隔 (`on`=500ms / `0`=毎フレーム / 下限 100ms) |
| `.event [on/off/toggle]` | `System.eventDisabled` の表示 / 切替 |
| `.log [N] [語…]` | 本体が控えているログ (`Debug.getLastLog` と同じ) から、語をすべて含む行の末尾 N 行 (既定 200) を返す。例: `.log kag image` で `[kag:image]` の行だけ。**`-replfile` からも使えるので、札付きの行 (`Debug.log` の `source`) だけを拾うのに向く** |
| `.log save FILE [語…]` | 控えているログ (語で絞れる) を FILE へ保存 (UTF-8)。FILE はフルパスで |

TJS の評価は dot で始まらない行をそのまま入力する (式・文どちらも可、
括弧/クォートが閉じるまで複数行継続)。

### 監視式 (`.watch`) — 状態を張り込んで観測する

吉里吉里2 のデバッグ窓「監視式」相当。**毎回同じ式を打ち直さずに状態を見張る**
ための道具で、値の変化を追う検証に向く。

```
.watch add win.layer.left
.watch add ElementsDialog.modalActive
.watch auto 500      # 自動更新 (0 = 毎フレーム / off で停止)
.watch               # 一覧 (表示前に全件評価する)
```

- 評価コンテキストは **global 固定**。式が例外を投げても
  `(error) <メッセージ>` を**値として**並べるだけで、REPL もアプリも死なない。
- **一覧表示は評価を伴う**ので、「自動更新だけで評価されたか」を確かめたいときは
  副作用のある式 (カウンタを増やす等) を仕込んで別コマンドで読む。
- 式リストと間隔は**カレントディレクトリの `.krkrz_watch` に保存**され、次回起動で
  読み戻る (`-replwatchfile=<path>` で変更、`=no` で無効)。**検証で消したいときは
  このファイルを消すか `=no` を付ける**。
- **HTTP からも同じコアを触れる** (`-replweb` 併用時):
  `curl -s -X POST -d 'op=add&expr=…' localhost:8899/watch` /
  `curl -s localhost:8899/watch` (評価しない。`?eval=1` で評価) /
  `curl -N localhost:8899/sub/watch` (自動更新の push)。
  ドットコマンドと同じリストを見るので、**片方で足して片方で観測**できる。

## 典型ワークフロー (エージェント)

1. `-repl -nostartup` で起動 (window も startup も無い静止状態)。
2. REPL から最小 Window を作って `visible=true` → SDL イベントループに入る
   (window が無いと描画ループに入らない種類の検証はこれが要る)。
3. 検証スクリプトを `Scripts.execStorage` か stdin で評価。
4. 例外が出てもプロセスは生きているので、コンソールの例外/trace を読んで
   スクリプトを直し、再度評価。
5. `.mem` 等で状態を観測。`exit` で終了。

## コアデモ全シーンの表示確認 (`-demotest` / `-demotestcap`)

エンジン変更後の「全部ちゃんと映るか」の回帰確認は、REPL で 1 シーンずつ
送るより **ギャラリーの自動巡回 + 自動キャプチャ**が速い (demolib 機能。
SSOT は `data/demolib/readme.txt` の「ヘッドレス自動テスト」)。

```bash
krkrz <ABS>/src/core/data -demotest -demotestcap=<ABS_CAP_DIR> -consolelog=info
# 例 (Linux、エージェントのシェルから): WAYLAND_DISPLAY=wayland-0 を前置
```

- 全シーンを 40 フレームずつ巡回し、各シーンを `<dir>/sceneNN.png` に保存して
  `@demotest:ok` で自動終了 (01 = メニュー)。ログ (標準出力で受けるには `-consolelog=info` が要る) の
  `@demotest:cap <path> <シーン名>` が番号 → シーン名の対応、
  `@demotest:<シーン名> ...` が各シーンの自己検証結果
- `<dir>` は絶対パス、無ければ作られる。`-demotestcap` 単独でも巡回する
- 保存は `System.captureScreen` なので REPL 有効ビルドのみ (MASTER では
  `@demotest:cap unavailable` が出て撮影なし)。実ウィンドウが要る
- 完走しない (ハング / abort) こと自体が不具合のシグナル。最後に出た
  `@demotest:scene N/M` の次のシーン (またはその離脱処理) を疑う
- 目視は PNG を 1 枚ずつ Read するより、PIL 等で縮小して数枚ずつ
  並べた一覧画像を作って Read すると速い
- 乱数・アニメのあるシーン (画像処理 / パーティクル / FPS 表示等) は毎回
  画素が変わるので、前回キャプチャとの差分比較ではノイズとして扱う

**撮れるのは各シーンの最初のページだけ**。複数ページあるシーン (GL Canvas 等)
の残りは `-replfile` で起動して送る:

```
demoShell.switchTo(13)              # シーン番号 (0 = メニュー、sceneNN の NN-1)
Agent.keyPress(VK_RIGHT)            # シーン内のページ送り
System.captureScreen("<ABS>/p2.png")  # 次フレームで保存されるので少し待つ
```

`demoShell` は `runDemoHub` が global に置いている DemoShell インスタンス。

## 関連 (パスは engine ルート相対 / umbrella では `src/core/` 前置)

- 言語仕様: skill `tjs2` / 本体 API: skill `krkrz`
- ビルド: engine 単独は `cmake --preset x64-windows`、umbrella は `make`
  (プリセット `src/core/CMakePresets.json`)。詳細は各 `CLAUDE.md`
- REPL 実装: `common/utils/REPL.cpp` / 共有実行キュー:
  `common/utils/ReplMainQueue.cpp` / ファイルチャネル:
  `common/utils/ReplFileChannel.cpp` / 有効化: CMake `KRKRZ_REPL`
  (= `KRKRZ_USE_REPL`)
- Agent API: `common/environ/AgentControlIntf.cpp` (共通) + 入力 seam
  `generic/environ/AgentInput.cpp` (SDL3/LIB) / `win32/environ/AgentInput.cpp` (WINVER) /
  キャプチャ: `common/visual/ScreenCapture.cpp`
- 詳細ドキュメント: `doc/REPL.md` の「エージェント駆動」節
- 複数ダイアログ同時表示の仕様: `doc/ElementsDialog.md`
