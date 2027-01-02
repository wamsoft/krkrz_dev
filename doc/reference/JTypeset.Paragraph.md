# JTypeset.Paragraph

段落

## メンバー一覧

### プロパティ

- [writingMode](#writingmode)
- [align](#align)
- [direction](#direction)
- [orientation](#orientation)
- [firstLineIndent](#firstlineindent)
- [hangingIndent](#hangingindent)
- [lineHeight](#lineheight)
- [linePitch](#linepitch)
- [ellipsis](#ellipsis)
- [strategy](#strategy)
- [wrap](#wrap)
- [phrase](#phrase)
- [squeeze](#squeeze)
- [kinsoku](#kinsoku)
- [lineStartProhibited](#linestartprohibited)
- [lineStartAllowed](#linestartallowed)
- [lineEndProhibited](#lineendprohibited)
- [lineEndAllowed](#lineendallowed)
- [punctuationSpacing](#punctuationspacing)
- [hangingPunctuation](#hangingpunctuation)
- [latinGap](#latingap)
- [latinGapEm](#latingapem)
- [kanjiSkipStretch](#kanjiskipstretch)
- [kanjiSkipShrink](#kanjiskipshrink)
- [preserveSpaces](#preservespaces)
- [tabWidth](#tabwidth)
- [text](#text)
- [length](#length)

### メソッド

- [clear](#clear)
- [add](#add)
- [addPlaceholder](#addplaceholder)
- [addTagged](#addtagged)
- [addLink](#addlink)
- [addRuby](#addruby)
- [addEmphasis](#addemphasis)
- [addTateChuYoko](#addtatechuyoko)
- [addWarichu](#addwarichu)
- [addJidori](#addjidori)
- [addIndent](#addindent)
- [addMoveTo](#addmoveto)
- [layout](#layout)

---

### writingMode

プロパティ \ アクセス: `r/w`

**解説**

"horizontal-tb"(既定) "vertical-rl" "vertical-lr"

---

### align

プロパティ \ アクセス: `r/w`

**解説**

"justify"(既定) "start" "end" "center"

---

### direction

プロパティ \ アクセス: `r/w`

**解説**

"auto"(既定) "ltr" "rtl"

---

### orientation

プロパティ \ アクセス: `r/w`

**解説**

縦書きでの向き "mixed"(既定) "upright" "sideways"

---

### firstLineIndent

プロパティ \ アクセス: `r/w`

**解説**

最初の行の字下げ (em)

---

### hangingIndent

プロパティ \ アクセス: `r/w`

**解説**

2 行目からの字下げ (em)

---

### lineHeight

プロパティ \ アクセス: `r/w`

**解説**

行送り (文字サイズの倍率) 既定 1.7

---

### linePitch

プロパティ \ アクセス: `r/w`

**解説**

行送り (px)。0 なら lineHeight を使う

---

### ellipsis

プロパティ \ アクセス: `r/w`

**解説**

行数の上限で切れたとき末尾に置く文字

---

### strategy

プロパティ \ アクセス: `r/w`

**解説**

折る場所の決め方 "greedy"(既定) "knuth-plass"(段落全体で整える)

---

### wrap

プロパティ \ アクセス: `r/w`

**解説**

"mixed"(既定) "char"(欧文の語の途中でも折る) "word"(語でだけ折る) "none"

---

### phrase

プロパティ \ アクセス: `r/w`

**解説**

文節で折る "auto"(既定。タイ語だけ) "on"(日本語・中国語も) "off"

---

### squeeze

プロパティ \ アクセス: `r/w`

**解説**

両端揃え以外でも、約物の空きを詰めて行に収める

---

### kinsoku

プロパティ \ アクセス: `r/w`

**解説**

禁則の強さ "strict"(既定) "normal" "loose"

---

### lineStartProhibited

プロパティ \ アクセス: `r/w`

**解説**

行頭に置かない文字に足すもの (文字を並べた文字列)

---

### lineStartAllowed

プロパティ \ アクセス: `r/w`

**解説**

行頭に置かない文字から外すもの (文字を並べた文字列)

---

### lineEndProhibited

プロパティ \ アクセス: `r/w`

**解説**

行末に置かない文字に足すもの (文字を並べた文字列)

---

### lineEndAllowed

プロパティ \ アクセス: `r/w`

**解説**

行末に置かない文字から外すもの (文字を並べた文字列)

---

### punctuationSpacing

プロパティ \ アクセス: `r/w`

**解説**

約物の空きを詰める 既定 true

---

### hangingPunctuation

プロパティ \ アクセス: `r/w`

**解説**

行末の句読点をぶら下げる 既定 false

---

### latinGap

プロパティ \ アクセス: `r/w`

**解説**

和文と欧文の間を空ける 既定 true

---

### latinGapEm

プロパティ \ アクセス: `r/w`

**解説**

その量 (em) 既定 0.25

---

### kanjiSkipStretch

プロパティ \ アクセス: `r/w`

**解説**

揃えるときに和字の間を伸ばせる量 (em)

---

### kanjiSkipShrink

プロパティ \ アクセス: `r/w`

**解説**

揃えるときに和字の間を縮められる量 (em)

---

### preserveSpaces

プロパティ \ アクセス: `r/w`

**解説**

空白をそのまま残す

---

### tabWidth

プロパティ \ アクセス: `r/w`

**解説**

そのときのタブの桁数

---

### text

プロパティ \ アクセス: `r`

**解説**

足した文字 (読み取りのみ)。プレースホルダは U+FFFC 1 文字

---

### length

プロパティ \ アクセス: `r`

**解説**

その長さ (読み取りのみ)

---

### clear

メソッド

**解説**

文字と注記を消す。組み方の設定は残る

---

### add

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `text` | `&nbsp;` |  |
| `style` | `&nbsp;` |  |
| `ruby` | `void` |  |

**解説**

文字を足す。ruby を渡すと全体に掛かるルビになる。改行は "\n"。足した文字の先頭の位置を返す

---

### addPlaceholder

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `width` | `&nbsp;` |  |
| `height` | `&nbsp;` |  |
| `style` | `&nbsp;` |  |
| `id` | `""` |  |

**解説**

文字の並びに、width x height の空きを置く (画像などを後から重ねる)。その位置を返す

---

### addTagged

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `text` | `&nbsp;` |  |
| `style` | `&nbsp;` |  |
| `styles` | `void` | <style name="..."> で使う %[名前 => Style] |

**戻り値**

%[start, end, markers:[%[kind, value, index]], errors:[読めなかったタグの説明]]

**解説**

タグ付きの文字列を足す。タグは jtypeset の docs/tags.md のもの

<b> <i> <u> <s> <font size= face=> <color value="#rrggbb"> <outline> <shadow> <style name=>
<ruby text=> <emphasis> <tcy> <br> <link name=> <graph> <keywait> <wait> など

---

### addLink

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `start` | `&nbsp;` |  |
| `end` | `&nbsp;` |  |
| `name` | `&nbsp;` |  |

---

### addRuby

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `start` | `&nbsp;` |  |
| `end` | `&nbsp;` |  |
| `text` | `&nbsp;` |  |
| `mode` | `"group"` |  |
| `scale` | `0.5` |  |
| `offset` | `0` |  |

**解説**

mode: "group" "mono" "jukugo"。後の 2 つは text を | で区切る

---

### addEmphasis

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `start` | `&nbsp;` |  |
| `end` | `&nbsp;` |  |
| `mark` | `"sesame"` |  |
| `scale` | `0.5` |  |
| `opposite` | `false` |  |

**解説**

圏点。mark: "sesame" "open-sesame" "dot" "circle" "open-circle" "triangle" "open-triangle" "double-circle" "bullseye" "cross"

---

### addTateChuYoko

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `start` | `&nbsp;` |  |
| `end` | `&nbsp;` |  |

**解説**

縦中横

---

### addWarichu

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `start` | `&nbsp;` |  |
| `end` | `&nbsp;` |  |
| `text` | `&nbsp;` |  |
| `scale` | `0.5` |  |

**解説**

割注

---

### addJidori

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `start` | `&nbsp;` |  |
| `end` | `&nbsp;` |  |
| `em` | `&nbsp;` |  |

**解説**

字取り (em の長さに割り付ける)

---

### addIndent

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `start` | `&nbsp;` |  |
| `end` | `&nbsp;` |  |
| `em` | `&nbsp;` |  |

**解説**

途中からの字下げ

---

### addMoveTo

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `index` | `&nbsp;` |  |
| `position` | `&nbsp;` |  |

**解説**

その文字を行頭から position (px) に置く

---

### layout

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `length` | `0` | 行の長さ。0 以下なら改行以外で折らない |
| `maxLines` | `-1` | 行数の上限 (-1 で無し) |
| `minScale` | `1` | 1 未満なら、maxLines に収まるまで文字をこの倍率まで縮める |

**戻り値**

JTypeset.Layout。後で段落を変えても影響しない

**解説**

組む

---
