# JTypeset.Layout

組んだ結果。座標は左上が (0, 0) (縦書きも左上)

## メンバー一覧

### プロパティ

- [scale](#scale)
- [complete](#complete)
- [lines](#lines)
- [characters](#characters)
- [placeholders](#placeholders)
- [links](#links)

### メソッド

- [draw](#draw)
- [getRects](#getrects)
- [getCaret](#getcaret)
- [hitTest](#hittest)

---

### scale

プロパティ \ アクセス: `r/w`

**解説**

大きさ。行送りの方向は行間も含む

---

### complete

プロパティ \ アクセス: `r/w`

**解説**

最後まで入ったか

---

### lines

プロパティ \ アクセス: `r/w`

**解説**

[%[x, y, width, height, start, end, hyphenated, paragraphEnd]]

---

### characters

プロパティ \ アクセス: `r/w`

**解説**

[%[x, y, width, height, index, line, text, size, placeholder]]

---

### placeholders

プロパティ \ アクセス: `r/w`

**解説**

[%[x, y, width, height, id, index]]

---

### links

プロパティ \ アクセス: `r/w`

**解説**

[%[name, start, end, rects]]

---

### draw

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `layer` | `&nbsp;` |  |
| `x` | `&nbsp;` |  |
| `y` | `&nbsp;` |  |
| `maxChars` | `-1` | この位置の手前の文字まで描く (-1 で全部)。折る場所は全文のときのまま |

**戻り値**

描き直した範囲 %[x, y, width, height] (字より少し広い)。何も描かなければ void

**解説**

描く。クリップ矩形を守り、update() も呼ぶ

---

### getRects

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `start` | `&nbsp;` |  |
| `end` | `&nbsp;` |  |

**解説**

範囲を覆う矩形の配列 (行ごとに 1 つ)

---

### getCaret

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `index` | `&nbsp;` |  |

**解説**

その位置のキャレットの矩形。無ければ void

---

### hitTest

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `x` | `&nbsp;` |  |
| `y` | `&nbsp;` |  |

**解説**

その位置の文字 %[index, line, inside, after, link]。行の外なら void。 inside が偽なら行の端に寄せた結果、after は文字の後ろ半分、link はリンクの上のときだけ付く

---
