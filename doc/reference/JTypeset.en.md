# JTypeset

## Members

### Methods

- [registerFont](#registerfont)

---

### registerFont

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `name` | `&nbsp;` | Name. Files of different weights can be registered under the same name |
| `storage` | `&nbsp;` | File |
| `weight` | `0` | Weight, 100 to 900 (0: taken from the font) |
| `italic` | `void` | Whether it is italic (void: taken from the font) |
| `faceIndex` | `0` | Index inside a .ttc |
| `languages` | `void` | Languages whose text should use this font first (a string such as "ja", or an array of them) |

**Description**

Registers a font file under a name. The name can then be used in family and as the face of TextRenderBase

Fonts the engine already knows can be used by name without registering them

---
