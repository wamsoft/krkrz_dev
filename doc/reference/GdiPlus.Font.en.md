# GdiPlus.Font

This class is extended by several plugins.

## Plugin extension: layerExDraw

Font information

### Members

#### Constructors

- [Font](#font)

#### Properties

- [familyName](#familyname)
- [emSize](#emsize)
- [style](#style)
- [forceSelfPathDraw](#forceselfpathdraw)
- [ascent](#ascent)
- [descent](#descent)
- [lineSpacing](#linespacing)
- [ascentLeading](#ascentleading)
- [descentLeading](#descentleading)

---

### Font

Constructor

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `familyName` | `&nbsp;` | Font family |
| `emSize` | `&nbsp;` | Font size |
| `style` | `&nbsp;` | Font style |

**Description**

Constructor

---

### familyName

Property \ Access: `r/w`

**Description**

Font family

---

### emSize

Property \ Access: `r/w`

**Description**

Font size

---

### style

Property \ Access: `r/w`

**Description**

Font style

---

### forceSelfPathDraw

Property \ Access: `r/w`

**Description**

Sets whether to draw text by obtaining glyph paths itself instead of using GDI+'s text rendering.

---

### ascent

Property \ Access: `r`

**Description**

Ascent (read-only)

---

### descent

Property \ Access: `r`

**Description**

Descent (read-only)

---

### lineSpacing

Property \ Access: `r`

**Description**

Line spacing (read-only).

---

### ascentLeading

Property \ Access: `r`

**Description**

Internal leading on the ascent side (read-only)

---

### descentLeading

Property \ Access: `r`

**Description**

Internal leading on the descent side (read-only)

---

## Plugin extension: layerExVector

Font information

Holds the font and the size used to draw text. The font name is looked up in this order.

1. Names registered with loadFont() (the font's own family name also works)
2. The engine's fonts: names declared in fonts.json, names registered with Font.addFont / Font.registerFontFile, OS font names, and font file paths
3. The engine's default font (when `""` is given, or when nothing else is found)

Variable font axes can be given, as in `"name#wght=700"`. With several names separated by commas, characters missing from one font
are drawn with the next. Characters still missing are looked up in the fonts registered with loadFont(), then in the engine's default font.

```tjs
var font = new GdiPlus.Font("Noto Sans JP#wght=700", 26);
```

2 and 3 are available when the engine includes the unified font engine (glyphware), which it does by default.

### Members

#### Constructors

- [Font](#font)

#### Properties

- [fontFamily](#fontfamily)
- [fontSize](#fontsize)
- [italic](#italic)
- [letterSpacing](#letterspacing)
- [lineSpacing](#linespacing)

---

### Font

Constructor

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `fontFamily` | `&nbsp;` | Font name. Several names can be given, separated by commas |
| `fontSize` | `&nbsp;` | Font size |

**Description**

Constructor

---

### fontFamily

Property \ Access: `r/w`

**Description**

Font name

---

### fontSize

Property \ Access: `r/w`

**Description**

Font size

---

### italic

Property \ Access: `r/w`

**Description**

Italic slant (0 = none, 0.18 = standard)

---

### letterSpacing

Property \ Access: `r/w`

**Description**

Letter spacing scale (1.0 = standard; larger values are wider)

---

### lineSpacing

Property \ Access: `r/w`

**Description**

Line spacing scale (1.0 = standard; larger values are wider)

---
