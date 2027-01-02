# Zip

ZIP 圧縮クラス

## メンバー一覧

### コンストラクタ

- [Zip](#zip)

### メソッド

- [open](#open)
- [add](#add)
- [close](#close)

### 定数

- [CompressionMethodStore](#compressionmethodstore)
- [CompressionMethodDeflate](#compressionmethoddeflate)
- [CompressionMethodBzip2](#compressionmethodbzip2)
- [CompressionMethodLzma](#compressionmethodlzma)

---

### Zip

コンストラクタ

**解説**

コンストラクタ

---

### open

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `filename` | `&nbsp;` | ファイル名 |
| `overwrite` | `0` | 0:通常作成 1:上書き 2:追記 |

**解説**

ZIPアーカイブを書き込み用にオープンします

---

### add

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `srcfile` | `&nbsp;` | 追加するファイル（吉里吉里ストレージ名） |
| `destfile` | `&nbsp;` | アーカイブ中での名前(アーカイブ内パス名） |
| `compressLevel` | `void` | 圧縮レベル 0(無圧縮) ～ 9(最大圧縮) 省略時は 6になる |
| `password` | `void` | 暗号化パスワード指定 |
| `compressionMethod` | `Zip.CompressionMethodDeflate` | 圧縮メソッド (CompressionMethodXXX)。圧縮レベルが 0 のときは無圧縮になる |
| `clearDate` | `false` | 日付指定を空にする指定。デフォルトはファイルの日付を格納 |

**戻り値**

追加に成功したら true

**解説**

アーカイブにファイルを追加します

---

### close

メソッド

**解説**

ZIPアーカイブをクローズします

---

### CompressionMethodStore

定数

値: `0`

**解説**

圧縮しない

---

### CompressionMethodDeflate

定数

値: `8`

**解説**

DEFLATE 圧縮を行う (add の既定)

---

### CompressionMethodBzip2

定数

値: `12`

**解説**

BZIP2 圧縮を行う

---

### CompressionMethodLzma

定数

値: `14`

**解説**

LZMA 圧縮を行う

---
