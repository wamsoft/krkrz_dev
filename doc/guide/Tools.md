# 標準ツール

## 標準ツールについて

吉里吉里Z には、ゲームの素材作りや配布の準備に使う標準ツールが付属しています。
吉里吉里2 の付属ツール (Releaser・画像フォーマットコンバータ・ループチューナなど) の後継で、
Windows / Linux / macOS で動きます (リリーサだけは Windows 専用です)。

| ツール | 実行ファイル | 用途 |
|---|---|---|
| [xp3 アーカイブツール](Xp3Tool.md) | `krkrxp3` | フォルダを xp3 アーカイブにまとめる・中身の一覧・展開・検証 |
| [キー・署名ツール](SignTool.md) | `krkrsign` | 署名用の鍵の作成、配布ファイルへの電子署名、署名の検証 |
| [ファイル破損チェックツール](FileChkTool.md) | `krkrcheck` | エンドユーザの環境で、配布ファイルの破損を署名から調べる |
| [画像フォーマットコンバータ](TPC.md) | `krkrimg` | BMP / PNG / JPEG / TLG / PSD / CLIP を TLG5・TLG6 などへ変換、PSD・CLIP のレイヤ書き出し |
| [音声フォーマットコンバータ](AudioConverter.md) | `krkraudio` | WAV / Ogg Vorbis / Ogg Opus の相互変換、音量の調整と測定 |
| [ループチューナ](LoopTuner.md) | `krkrloop` | 波形を見ながら、ループ情報 (.sli) のリンクとラベルを編集・試聴する |
| [リリーサ](Releaser.md) | `krkrrelease` | 配布用の実行可能ファイルを作る (起動オプション・アイコン・バージョン情報の埋め込み、xp3 の結合、署名)。**Windows 専用** |

レンダリング済みフォント (.tft) は、ツールではなく tftSave プラグインで作ります
([レンダリング済みフォントデータの作成](FontMaker.md))。

## 入手方法

ツールのソースは [krkrz_tools](https://github.com/wamsoft/krkrz_tools) リポジトリにあり、
吉里吉里Z の開発用リポジトリ (krkrz_dev) には `src/tools/krkrz_tools` として含まれています。

krkrz_dev で本体をビルドすると、ツールも一緒にビルドされ、`make install` で
インストール先の `tools/` フォルダに置かれます。

```
make prebuild
make
make install          # bin/<プリセット>/Release/tools/ にツールが入る
```

- ツールは、それぞれ実行ファイル 1 本で動きます (DLL などを一緒に置く必要はありません)
- ツールをビルドしない場合は `CMAKEOPT='-DKRKRZ_BUILD_TOOLS=OFF'` を付けて `make prebuild` します
- ツールの画面には PocketJS の SDK を使います。本体と一緒にビルドするときは、公開済みの SDK を自動で取ります。取れない環境では
  [bun](https://bun.sh/) と Rust (`cargo`) で作り、それも無いときは警告を出して、コマンドラインだけのツールを作ります (`CMAKEOPT='-DKRKRZ_TOOLS_GUI=ON'` を付けると、作れないときにビルドを止めます)。x86 / arm64 の Windows では、
  画面の無いツールになります
- krkrz_tools を単体でビルドすることもできます (手順は krkrz_tools の README を参照)

> **Note:**
> ツールはデスクトップ (Windows / Linux / macOS) 用です。Android / iOS / ブラウザ版ではビルドしません。

## 画面での使い方

ツールの実行ファイルを (引数なしで、またはファイルやフォルダを引数にして) 起動すると、
ツールのウィンドウが開きます。ウィンドウを閉じるとツールも終了します。

- ファイルやフォルダは、画面の «参照…» で選ぶか、ウィンドウへドラッグ＆ドロップします
- 画面の配色 (明るい / 暗い) は、OS の設定に合わせて変わります
- 文字には OS の日本語フォントを使います。Linux で日本語のフォントが入っていないと文字が欠けるので、
  Noto Sans CJK などを入れてください
- macOS では、ファイルを選ぶダイアログとメニューは英語で表示されます

## コマンドラインでの使い方

どのツールも、`--cli` を付けると画面を開かずにコマンドラインで処理して終了します。
一括処理やビルドの自動化に使えます。

```
krkrxp3 --cli pack data --out=release/data.xp3
krkrimg --cli convert images/*.png --out=converted --opaque=tlg5 --alpha=tlg6
krkrloop --cli check bgm/*.ogg
```

- 値を取るオプションは `--名前=値` の形で書きます (`--out=dir`。`--out dir` は不可)
- `--help` でオプションの一覧を表示します
- 結果を機械で処理したいときは、多くのコマンドで `--json` が使えます
- 進捗は標準エラーに表示されます (端末のときだけ。パイプやリダイレクトでは表示しません)。`--quiet` で止められます
- `--licenses` で、ツールに使っているソフトウェアの使用許諾を表示します。`make install` で置かれる
  `krkrz_tools_licenses.txt` も同じ内容です。ツールを配布するときは、このファイルを一緒に配ってください
- 終了コードは、ツールごとに «0 = 成功、それ以外 = 問題あり・失敗» です。詳しくは各ツールのページを参照してください

## 開発者向けの起動オプション

画面の確認に使うオプションです。通常は使いません。

- `--snapshot=ファイル`: ウィンドウを出さずに、画面を BMP ファイルに書いて終了します
- `--step=操作`: `--snapshot` の前に行う操作を指定します (複数指定できます)
- `--view=幅x高さ`: 画面の大きさを指定します

操作の書き方は、krkrz_tools の [docs/gui.md](https://github.com/wamsoft/krkrz_tools/blob/main/docs/gui.md) にあります。
