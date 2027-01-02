# JTypeset.Style

文字のスタイル。段落へ足すときに中身が写されるので、後で変えても足した文字は変わらない

## メンバー一覧

### プロパティ

- [family](#family)
- [size](#size)
- [weight](#weight)
- [italic](#italic)
- [fakeBold](#fakebold)
- [fakeItalic](#fakeitalic)
- [color](#color)
- [letterSpacing](#letterspacing)
- [scaleX](#scalex)
- [scaleY](#scaley)
- [baselineShift](#baselineshift)
- [language](#language)
- [orientation](#orientation)
- [features](#features)
- [emoji](#emoji)

### メソッド

- [setVariation](#setvariation)
- [addFill](#addfill)
- [addStroke](#addstroke)
- [clearLayers](#clearlayers)
- [setUnderline](#setunderline)
- [setStrikethrough](#setstrikethrough)
- [clone](#clone)

---

### family

プロパティ \ アクセス: `r/w`

**解説**

フォント名の配列 (文字列 1 つも可)。足りない字は本体の標準フォントで補う

---

### size

プロパティ \ アクセス: `r/w`

**解説**

文字サイズ 既定 10

---

### weight

プロパティ \ アクセス: `r/w`

**解説**

太さ 既定 400

---

### italic

プロパティ \ アクセス: `r/w`

**解説**

斜体

---

### fakeBold

プロパティ \ アクセス: `r/w`

**解説**

字形を太らせる

---

### fakeItalic

プロパティ \ アクセス: `r/w`

**解説**

字形を傾ける

---

### color

プロパティ \ アクセス: `r/w`

**解説**

色 既定 0xff000000。addFill / addStroke を使ったときは下線の色にだけ使う

---

### letterSpacing

プロパティ \ アクセス: `r/w`

**解説**

字間 (em)

---

### scaleX

プロパティ \ アクセス: `r/w`

**解説**

横の倍率 (長体)

---

### scaleY

プロパティ \ アクセス: `r/w`

**解説**

縦の倍率 (平体)

---

### baselineShift

プロパティ \ アクセス: `r/w`

**解説**

上へのずらし (em)

---

### language

プロパティ \ アクセス: `r/w`

**解説**

字形と文節を選ぶ言語 既定 "ja"

---

### orientation

プロパティ \ アクセス: `r/w`

**解説**

縦書きでの向き "mixed" "upright" "sideways"。void で段落の指定に従う

---

### features

プロパティ \ アクセス: `r/w`

**解説**

OpenType の機能の配列 (["palt"] など)

---

### emoji

プロパティ \ アクセス: `r/w`

**解説**

絵文字の形 "auto" "text" "emoji"

---

### setVariation

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `axis` | `&nbsp;` |  |
| `value` | `&nbsp;` |  |

**解説**

可変フォントの軸の値 setVariation("wdth", 75)。void で消す

---

### addFill

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `color` | `&nbsp;` |  |
| `x` | `0` |  |
| `y` | `0` |  |
| `blur` | `0` |  |

**解説**

塗りを 1 枚重ねる。先に足したものが奥。x, y はずらし、blur はぼかし (影に使う)

---

### addStroke

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `color` | `&nbsp;` |  |
| `width` | `&nbsp;` |  |
| `x` | `0` |  |
| `y` | `0` |  |
| `blur` | `0` |  |
| `join` | `"round"` |  |

**解説**

縁を 1 枚重ねる。width は線の太さで、外側に見えるのは半分。join は "round" "miter" "bevel"

---

### clearLayers

メソッド

**解説**

addFill / addStroke を全部消す

---

### setUnderline

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `on` | `&nbsp;` |  |
| `color` | `void` |  |
| `thickness` | `0` |  |
| `offset` | `0` |  |

**解説**

下線・打消し線。on が偽なら消す。color が void なら文字の色、thickness が 0 ならフォントの情報から

---

### setStrikethrough

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `on` | `&nbsp;` |  |
| `color` | `void` |  |
| `thickness` | `0` |  |
| `offset` | `0` |  |

---

### clone

メソッド

**解説**

同じ内容の Style を作る

---
