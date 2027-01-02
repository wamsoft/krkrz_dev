# JTypeset.Layout

A laid-out result. The origin (0, 0) is the top left (also for vertical text)

## Members

### Properties

- [width](#width)
- [height](#height)
- [scale](#scale)
- [complete](#complete)
- [lines](#lines)
- [characters](#characters)
- [placeholders](#placeholders)
- [links](#links)

### Methods

- [draw](#draw)
- [getRects](#getrects)
- [getCaret](#getcaret)
- [hitTest](#hittest)

---

### width

Property \ Access: `r`

**Description**

Width. Includes the line spacing in vertical writing

---

### height

Property \ Access: `r`

**Description**

Height. Includes the line spacing in horizontal writing

---

### scale

Property \ Access: `r`

**Description**

The factor by which the text was reduced

---

### complete

Property \ Access: `r`

**Description**

Whether all of the text fit

---

### lines

Property \ Access: `r`

**Description**

[%[x, y, width, height, start, end, hyphenated, paragraphEnd]]

---

### characters

Property \ Access: `r`

**Description**

[%[x, y, width, height, index, line, text, size, placeholder]]

---

### placeholders

Property \ Access: `r`

**Description**

[%[x, y, width, height, id, index]]

---

### links

Property \ Access: `r`

**Description**

[%[name, start, end, rects]]

---

### draw

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `layer` | `&nbsp;` |  |
| `x` | `&nbsp;` |  |
| `y` | `&nbsp;` |  |
| `maxChars` | `-1` | Draws the characters before this position (-1: all). Break positions stay as they are for the full text |

**Return value**

The redrawn area %[x, y, width, height] (slightly larger than the glyphs), or void if nothing was drawn

**Description**

Draws the result. Respects the clip rectangle and also calls update()

---

### getRects

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `start` | `&nbsp;` |  |
| `end` | `&nbsp;` |  |

**Description**

Array of rectangles covering the range (one per line)

---

### getCaret

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `index` | `&nbsp;` |  |

**Description**

Caret rectangle at that position, or void if there is none

---

### hitTest

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `x` | `&nbsp;` |  |
| `y` | `&nbsp;` |  |

**Description**

Character at that position, %[index, line, inside, after, link], or void if it is outside the lines. If inside is false, the result was snapped to the end of the line. after means the second half of the character. link is present only over a link

---
