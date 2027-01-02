# JTypeset.Style

Character style. Its contents are copied when text is added to a paragraph, so later changes do not affect text already added

## Members

### Properties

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

### Methods

- [setVariation](#setvariation)
- [addFill](#addfill)
- [addStroke](#addstroke)
- [clearLayers](#clearlayers)
- [setUnderline](#setunderline)
- [setStrikethrough](#setstrikethrough)
- [clone](#clone)

---

### family

Property \ Access: `r/w`

**Description**

Array of font names (a single string is also accepted). Missing characters fall back to the engine's default font

---

### size

Property \ Access: `r/w`

**Description**

Font size. Default 10

---

### weight

Property \ Access: `r/w`

**Description**

Weight. Default 400

---

### italic

Property \ Access: `r/w`

**Description**

Italic

---

### fakeBold

Property \ Access: `r/w`

**Description**

Emboldens the glyphs

---

### fakeItalic

Property \ Access: `r/w`

**Description**

Slants the glyphs

---

### color

Property \ Access: `r/w`

**Description**

Color. Default 0xff000000. When addFill / addStroke is used, only the underline uses it

---

### letterSpacing

Property \ Access: `r/w`

**Description**

Letter spacing (em)

---

### scaleX

Property \ Access: `r/w`

**Description**

Horizontal scale (condensed text)

---

### scaleY

Property \ Access: `r/w`

**Description**

Vertical scale (flattened text)

---

### baselineShift

Property \ Access: `r/w`

**Description**

Upward shift (em)

---

### language

Property \ Access: `r/w`

**Description**

Language used to choose glyphs and phrase breaks. Default "ja"

---

### orientation

Property \ Access: `r/w`

**Description**

Orientation in vertical text: "mixed", "upright" or "sideways". void follows the paragraph

---

### features

Property \ Access: `r/w`

**Description**

Array of OpenType features (such as ["palt"])

---

### emoji

Property \ Access: `r/w`

**Description**

Emoji presentation: "auto", "text" or "emoji"

---

### setVariation

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `axis` | `&nbsp;` |  |
| `value` | `&nbsp;` |  |

**Description**

Variable font axis value, e.g. setVariation("wdth", 75). void removes it

---

### addFill

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `color` | `&nbsp;` |  |
| `x` | `0` |  |
| `y` | `0` |  |
| `blur` | `0` |  |

**Description**

Adds one fill layer. Layers added first are at the back. x and y are the offset, and blur is the blur amount (for shadows)

---

### addStroke

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `color` | `&nbsp;` |  |
| `width` | `&nbsp;` |  |
| `x` | `0` |  |
| `y` | `0` |  |
| `blur` | `0` |  |
| `join` | `"round"` |  |

**Description**

Adds one stroke layer. width is the line width, of which only half shows outside the glyph. join is "round", "miter" or "bevel"

---

### clearLayers

Method

**Description**

Removes everything added with addFill / addStroke

---

### setUnderline

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `on` | `&nbsp;` |  |
| `color` | `void` |  |
| `thickness` | `0` |  |
| `offset` | `0` |  |

**Description**

Underline / strikethrough. A false on removes it. A void color uses the text color, and a thickness of 0 uses the value from the font

---

### setStrikethrough

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `on` | `&nbsp;` |  |
| `color` | `void` |  |
| `thickness` | `0` |  |
| `offset` | `0` |  |

---

### clone

Method

**Description**

Creates a Style with the same contents

---
