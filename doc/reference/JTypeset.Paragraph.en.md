# JTypeset.Paragraph

Paragraph

## Members

### Properties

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

### Methods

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

Property \ Access: `r/w`

**Description**

"horizontal-tb" (default), "vertical-rl" or "vertical-lr"

---

### align

Property \ Access: `r/w`

**Description**

"justify" (default), "start", "end" or "center"

---

### direction

Property \ Access: `r/w`

**Description**

"auto" (default), "ltr" or "rtl"

---

### orientation

Property \ Access: `r/w`

**Description**

Orientation in vertical text: "mixed" (default), "upright" or "sideways"

---

### firstLineIndent

Property \ Access: `r/w`

**Description**

Indent of the first line (em)

---

### hangingIndent

Property \ Access: `r/w`

**Description**

Indent of the second and later lines (em)

---

### lineHeight

Property \ Access: `r/w`

**Description**

Line pitch as a multiple of the font size. Default 1.7

---

### linePitch

Property \ Access: `r/w`

**Description**

Line pitch (px). 0 uses lineHeight

---

### ellipsis

Property \ Access: `r/w`

**Description**

Text placed at the end when the line limit cuts the text off

---

### strategy

Property \ Access: `r/w`

**Description**

How break positions are chosen: "greedy" (default) or "knuth-plass" (optimizes the whole paragraph)

---

### wrap

Property \ Access: `r/w`

**Description**

"mixed" (default), "char" (also breaks inside Western words), "word" (breaks only between words) or "none"

---

### phrase

Property \ Access: `r/w`

**Description**

Breaks at phrase boundaries: "auto" (default; Thai only), "on" (also Japanese and Chinese) or "off"

---

### squeeze

Property \ Access: `r/w`

**Description**

Also tightens the space around punctuation to fit a line when the text is not justified

---

### kinsoku

Property \ Access: `r/w`

**Description**

Strictness of the line-breaking rules (kinsoku): "strict" (default), "normal" or "loose"

---

### lineStartProhibited

Property \ Access: `r/w`

**Description**

Characters to add to those that may not start a line (a string listing the characters)

---

### lineStartAllowed

Property \ Access: `r/w`

**Description**

Characters to remove from those that may not start a line (a string listing the characters)

---

### lineEndProhibited

Property \ Access: `r/w`

**Description**

Characters to add to those that may not end a line (a string listing the characters)

---

### lineEndAllowed

Property \ Access: `r/w`

**Description**

Characters to remove from those that may not end a line (a string listing the characters)

---

### punctuationSpacing

Property \ Access: `r/w`

**Description**

Tightens the space around punctuation. Default: true

---

### hangingPunctuation

Property \ Access: `r/w`

**Description**

Hangs punctuation at the end of a line. Default false

---

### latinGap

Property \ Access: `r/w`

**Description**

Adds space between Japanese and Western text. Default true

---

### latinGapEm

Property \ Access: `r/w`

**Description**

Its amount (em). Default 0.25

---

### kanjiSkipStretch

Property \ Access: `r/w`

**Description**

How much the gaps between Japanese characters may stretch when justifying (em)

---

### kanjiSkipShrink

Property \ Access: `r/w`

**Description**

How much the gaps between Japanese characters may shrink when justifying (em)

---

### preserveSpaces

Property \ Access: `r/w`

**Description**

Keeps spaces as they are

---

### tabWidth

Property \ Access: `r/w`

**Description**

Number of columns of a tab in that case

---

### text

Property \ Access: `r`

**Description**

The added text (read-only). A placeholder is one U+FFFC character

---

### length

Property \ Access: `r`

**Description**

Its length (read-only)

---

### clear

Method

**Description**

Clears the text and annotations. The layout settings are kept

---

### add

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `text` | `&nbsp;` |  |
| `style` | `&nbsp;` |  |
| `ruby` | `void` |  |

**Description**

Adds text. If ruby is given, it applies to the whole text. Use "\n" for a line break. Returns the position of the first added character

---

### addPlaceholder

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `width` | `&nbsp;` |  |
| `height` | `&nbsp;` |  |
| `style` | `&nbsp;` |  |
| `id` | `""` |  |

**Description**

Places a width x height gap in the text (to draw an image or similar over it later). Returns its position

---

### addTagged

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `text` | `&nbsp;` |  |
| `style` | `&nbsp;` |  |
| `styles` | `void` | %[name => Style] used by <style name="..."> |

**Return value**

%[start, end, markers:[%[kind, value, index]], errors:[descriptions of tags that could not be read]]

**Description**

Adds tagged text. The tags are those in docs/tags.md of jtypeset

<b> <i> <u> <s> <font size= face=> <color value="#rrggbb"> <outline> <shadow> <style name=>
<ruby text=> <emphasis> <tcy> <br> <link name=> <graph> <keywait> <wait> and others

---

### addLink

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `start` | `&nbsp;` |  |
| `end` | `&nbsp;` |  |
| `name` | `&nbsp;` |  |

---

### addRuby

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `start` | `&nbsp;` |  |
| `end` | `&nbsp;` |  |
| `text` | `&nbsp;` |  |
| `mode` | `"group"` |  |
| `scale` | `0.5` |  |
| `offset` | `0` |  |

**Description**

mode: "group", "mono" or "jukugo". For the last two, separate the parts of text with |

---

### addEmphasis

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `start` | `&nbsp;` |  |
| `end` | `&nbsp;` |  |
| `mark` | `"sesame"` |  |
| `scale` | `0.5` |  |
| `opposite` | `false` |  |

**Description**

Emphasis marks. mark: "sesame", "open-sesame", "dot", "circle", "open-circle", "triangle", "open-triangle", "double-circle", "bullseye" or "cross"

---

### addTateChuYoko

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `start` | `&nbsp;` |  |
| `end` | `&nbsp;` |  |

**Description**

Horizontal text within a vertical line (tate-chu-yoko)

---

### addWarichu

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `start` | `&nbsp;` |  |
| `end` | `&nbsp;` |  |
| `text` | `&nbsp;` |  |
| `scale` | `0.5` |  |

**Description**

Inline note set in two small lines (warichu)

---

### addJidori

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `start` | `&nbsp;` |  |
| `end` | `&nbsp;` |  |
| `em` | `&nbsp;` |  |

**Description**

Fits the text evenly into the given length in em (jidori)

---

### addIndent

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `start` | `&nbsp;` |  |
| `end` | `&nbsp;` |  |
| `em` | `&nbsp;` |  |

**Description**

Indent starting partway through

---

### addMoveTo

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `index` | `&nbsp;` |  |
| `position` | `&nbsp;` |  |

**Description**

Places that character at position (px) from the start of the line

---

### layout

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `length` | `0` | Line length. 0 or less breaks only at line breaks in the text |
| `maxLines` | `-1` | Maximum number of lines (-1: no limit) |
| `minScale` | `1` | If less than 1, the text is shrunk down to this scale until it fits in maxLines |

**Return value**

A JTypeset.Layout. Later changes to the paragraph do not affect it

**Description**

Lays out the text

---
