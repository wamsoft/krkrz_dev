# JTypeset

## メンバー一覧

### メソッド

- [registerFont](#registerfont)

---

### registerFont

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `name` | `&nbsp;` | 名前。同じ名前で太さの違うものを重ねて登録できる |
| `storage` | `&nbsp;` | ファイル |
| `weight` | `0` | 太さ 100～900 (0 でフォントの情報から) |
| `italic` | `void` | 斜体か (void でフォントの情報から) |
| `faceIndex` | `0` | .ttc の中の番号 |
| `languages` | `void` | この言語の文字で先に使う ("ja" などの文字列か、その配列) |

**解説**

フォントのファイルを名前で登録する。以後その名前を family や TextRenderBase の face で使える

本体が知っているフォントは、登録しなくても名前で使える

---
