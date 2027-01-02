# ログ出力

吉里吉里Z は実行中の動作ログを記録し、指定に応じてコンソール / ファイルに出力します。
コンソールには、`-consolelog` か `-repl` を付けて起動したときだけ出ます。
出力レベルとフォーマットは複数の経路から制御できます。

詳細な仕様と設計は src/core 側のガイドを参照:

- [doc/Logging.md](https://github.com/wamsoft/krkrz/blob/master/doc/Logging.md)

---

## ログレベル

吉里吉里Z は次の 6 段階のログレベルを持ちます ( 上ほど重要度が高い )。

- `critical` — 続行できない問題
- `error` — エラー
- `warning` — 警告 ( `Debug.notice` / `TVPAddImportantLog` )
- `info` — 通常ログ ( `Debug.message` / `TVPAddLog` )
- `debug` — デバッグ情報
- `verbose` — さらに細かい情報 ( 既定のビルドには含まれない )

ビルド時の既定値は次のとおり:

| ビルド | デフォルトレベル |
|---|---|
| `MASTER` ( デスクトップ ) | `info` ( 本体の詳しいログは含まれない ) |
| `MASTER` ( モバイル ) | `warning` |
| Release ( 非 MASTER ) | `info` |
| Debug | `debug` |

実行時に上書きしたい場合は起動オプション
[`-loglevel=<level>`](../../guide/CommandLine.md) を使います。
`MASTER` 以外の配布バイナリで一時的に詳細ログを採取したいときに便利です。

```
krkrz64 -loglevel=debug -consolelog=debug data/
```

`-loglevel` はログを出す元の重さで、すべての出力先に効きます。指定より軽いログは、ファイルにも残りません。コンソールで見るには、
上の例のように `-consolelog` も指定します。

本体とプラグインの途中経過は `debug` の重さです。調べたいことが既定のログに出ていないときは、上の例のように
`-loglevel=debug` を付けて起動してください。逆に行が多すぎて困るときは、`-consolelog=warn` を付けるとコンソールに
出す行だけが警告とエラーになり、ファイルのログは減りません。

---

## 行の見方

```
12:33:25 [layerExImage] plugin linked
12:33:25 ! [win32ole] bad CLSID No.Such.Object
```

- 時刻の後に `!` が付く行は、`warning` 以上の重さです。
- `[名前]` は、ログを出したプラグインなどの名前です。付かない行もあります。
- 多くのプラグインは、読み込まれたときに `[プラグイン名] plugin linked` を 1 行出します。
- 本体のデバッグ情報など、出した場所のソースファイル名と行番号が付く行もあります。

プラグインのログも同じ重さに分かれていて、`-loglevel` と `-consolelog` が効きます。古いプラグインは
`info` と `warning` の 2 種類だけで出します。プラグインを作るときの書き方は、上記の
[doc/Logging.md](https://github.com/wamsoft/krkrz/blob/master/doc/Logging.md) にあります。

---

## 関連オプション

| オプション | 機能 |
|---|---|
| `-loglevel=<level>` | ログレベルの動的指定 |
| `-consolelog=<off\|error\|warn\|info\|debug\|all>` | コンソールへ出すログの重さ ( 既定は出さない。`-repl` のときは info ) |
| `-debug=yes` | デバッグモード ( デバッグ支援機能を有効 ) |
| `-forcelog=yes` | コンソールログを常時ファイルへ |
| `-logerror=yes` | エラー時のログをファイルへ |
| `-memstatinterval=N` | 周期メモリ統計ログ出力 |
| `-memstatonexit=1` | 終了時の統計ログ出力 |
| `-cachelistonexit=<mode>` | 終了時の cache 一覧ログ出力 |
