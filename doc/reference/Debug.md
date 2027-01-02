# Debug

Debug クラスは 吉里吉里のデバッグに関する機能を提供するクラスです。このクラスからオブジェクトを作成することはできません。

吉里吉里のコンソールのログの名前は krkr.console.log になります。また、本体が異常終了したときに作成されるファイルは krkr.crash.log となります。

これらのログファイルは、デフォルトではデータ保存場所 (コマンドラインオプションの -datapath) に作られます。書き込みができないディレクトリの場合は出力されません。krkr.crash.log が作られるのは Windows / Linux / macOS だけです。

krkr.console.log の出力先は logLocation プロパティで変更することができます。

## メンバー一覧

### プロパティ

- [logLocation](#loglocation)
- [logToFileOnError](#logtofileonerror)
- [clearLogFileOnError](#clearlogfileonerror)

### メソッド

- [message](#message)
- [notice](#notice)
- [log](#log)
- [startLogToFile](#startlogtofile)
- [logAsError](#logaserror)
- [addLoggingHandler](#addlogginghandler)
- [removeLoggingHandler](#removelogginghandler)
- [getLastLog](#getlastlog)
- [prettyPrint](#prettyprint)

---

### logLocation

プロパティ \ アクセス: `r/w`

**解説**

ログファイルの出力先

ログファイルの出力先ディレクトリを表します。値を書き込むこともできます。

デフォルトではデータ保存場所 (コマンドラインオプションの -datapath) に設定されています。

この値を変更すると、以降のログはそのディレクトリ下の krkr.console.log として出力されるようになります。

---

### logToFileOnError

プロパティ \ アクセス: `r/w`

**解説**

エラー発生時にコンソールのログをファイルに出力するか

真の場合、エラーが発生したときにコンソールのログのファイルへの出力を開始するように
なります。

偽の場合はエラーが発生してもログのファイルへの出力は開始されません。

**関連:** [Debug.startLogToFile](Debug.md#startlogtofile) / [Debug.clearLogFileOnError](Debug.md#clearlogfileonerror)

---

### clearLogFileOnError

プロパティ \ アクセス: `r/w`

**解説**

エラー発生時にコンソールのログファイルをクリアするかどうか

真の場合、エラーが発生したときにコンソールのログを自動的にクリアするようになります。

偽の場合はクリアはされず、既存のログファイルに追加されます。

**関連:** [Debug.startLogToFile](Debug.md#startlogtofile) / [Debug.logToFileOnError](Debug.md#logtofileonerror)

---

### message

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `message` | `&nbsp;` | 出力するメッセージを指定します。 |

**解説**

コンソールへメッセージを出力

**コンソール**へメッセージを出力します。

---

### notice

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `message` | `&nbsp;` | 出力するメッセージを指定します。 |

**解説**

コンソールへ重要なメッセージを出力

**コンソール**へメッセージを出力します。

[Debug.message](Debug.md#message) と違い、ここで出力したメッセージは ログファイルへの書き出しを途中から開始したとしても、
必ずログファイルに書き出されます ( Debug.message で出力したメッセージは、ある程度さかのぼってまでしか
書き込まれません )。ログファイルを回収したときに有用になるような重要な情報を出力するために使います。

---

### log

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `text` | `&nbsp;` | 出力する本文を指定します。 |
| `level` | `"info"` | ログの重さを "verbose"、"debug"、"info"、"warn"、"error"、"critical" のどれか、または順に 0 ～ 5 の数値で指定します。大文字と小文字は区別しません。これ以外の値を渡すと例外が発生します。 |
| `source` | `""` | 出どころ ( 例: "game" ) を指定します。 |
| `category` | `""` | 分類 ( 例: "image" ) を指定します。 |
| `location` | `""` | 場所 ( 例: "main.tjs:12" ) を指定します。 |

**解説**

重さと出どころを付けてログを出力

ログの重さと、出どころ・分類・場所の札を付けて 1 行出力します。

source を渡すと、出力される行は `[出どころ:分類] 場所: 本文` の形になります。コンソール・ログファイル・[Debug.addLoggingHandler](Debug.md#addlogginghandler) のハンドラのどれにもこの形で届きます。ブラウザの REPL ( -replweb ) では、札の値ごとに絞り込めます。

source・category・location に何を入れるかはスクリプトが自由に決められます。コマンドラインオプションの -loglevel を指定すると、ほかのログと同じように絞り込まれます。指定しなければ、重さに関わらず記録されます。

古い吉里吉里Z には無いメソッドです。両方で動かすスクリプトでは `typeof Debug.log != "undefined"` で確かめてから呼んでください。

---

### startLogToFile

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `clear` | `false` | 真を指定するとログファイルはクリアされます。<br>偽を指定すると既存のファイルに追加されます。 |

**解説**

コンソールのログの出力開始

コンソールのログのファイルへの出力を開始します。

**関連:** [Debug.logToFileOnError](Debug.md#logtofileonerror) / [Debug.clearLogFileOnError](Debug.md#clearlogfileonerror)

---

### logAsError

メソッド

**解説**

エラー時と同じようにログをファイルに出力開始する

エラーログファイルに関し、吉里吉里がエラーが発生したときと同じ動作をさせます。
つまり、
[Debug.logToFileOnError](Debug.md#logtofileonerror) が真ならばファイルにコンソールのログの出力を
開始します。その際、[Debug.clearLogFileOnError](Debug.md#clearlogfileonerror) が真ならばファイルを
クリアします。

これに対し、[Debug.startLogToFile](Debug.md#startlogtofile) は無条件でコンソールのログの
ファイルへの出力を開始します。

**関連:** [Debug.startLogToFile](Debug.md#startlogtofile) / [Debug.logToFileOnError](Debug.md#logtofileonerror) / [Debug.clearLogFileOnError](Debug.md#clearlogfileonerror)

---

### addLoggingHandler

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `handler` | `&nbsp;` | ログハンドラを指定します。 |

**解説**

ログハンドラを追加します

エラーログが出力されるごとに呼び出されるハンドラを登録します。

ハンドラはログメッセージを引数に与えられて呼び出されます。

登録メソッド内でログを出力しても、再帰的な呼び出しは行われず無視されます。

---

### removeLoggingHandler

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `handler` | `&nbsp;` | ログハンドラを指定します。 |

**解説**

ログハンドラを削除します

登録したログハンドラを削除します。

---

### getLastLog

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `lines` | `void` | 取得する行数を指定します。省略すると、保持しているログの<br>最大行数分が取得されます。 |

**解説**

未出力のログを取得します

出力していないログを取得します。

---

### prettyPrint

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `value` | `&nbsp;` | 整形対象の値を指定します。 |
| `depth` | `2` | 再帰的に展開する深さを指定します。既定値は 2 。 |
| `compact` | `false` | 真を指定するとコンパクトな 1 行表記になります。既定値は偽。 |

**戻り値**

整形結果の文字列が返ります。

**解説**

値の整形表示

任意の TJS 値を、辞書配列やオブジェクトの内容を含めて読みやすい文字列に
整形して返します。REPL やログ出力でのデバッグ用途に使用します。

---
