# TextRenderBase

Class that renders text

Lays text out inside a rectangle and returns the resulting data
Note
- Ruby is placed above the given area. Position 0 is the top of the largest body text

Special input codes
\n      line break
\t      tab
\i      starts an indent (from the next line)
\r      ends the indent (from the next line)
\w      advances by the width of a space
\k      generates key-wait information
\x      same as a nul character
\char   escape. Turns off any special meaning of the character
[xxxx]  ruby. Applies to the next character
[xxxx,n]  ruby. Applies to the next (n+1) characters (same behavior as the original TextRender)

Font codes
%fname; font face
%bX     bold      0: off, 1: on, other: default
%iX     italic    0: off, 1: on, other: default
%sX     shadow    0: off, 1: on, other: default
%eX     outline   0: off, 1: on, other: default
%number; font size (percent of the default)
%B      large font
%S      small font
#xxxxxx; color (xxx is the color in hexadecimal)
%r      resets the font

Style codes
%C      center (align=0)
%R      right (align=1)
%L      left (align=-1)
%pnumber; letter spacing
%nnumber; inserts that many line breaks as a style. Ignored with ignore_xr
%k0     word wrapping off
%k1     word wrapping on

Other codes
%dnumber;  display time per character (percent of the time for one character; 100 is the normal speed)
%anumber;  display time per character, in ms
%wnumber;  wait (percent of the time for one character; 100 is one character)
%tnumber;  wait, in ms
%Dnumber;  time sync. Syncs the display to the given time, in ms
%D$xxx;  time sync by label (xxx is the label name)

$xxx;   embedded value (xxx is a variable name), resolved by onEval
&xxx;   graphic character (xxx is an image name)

Link codes
%lname; starts a link
%l;     ends the link
The text inside each link is recorded and can be looked up later

## Members

### Constructors

- [TextRenderBase](#textrenderbase)

### Properties

- [defaultFace](#defaultface)
- [defaultFontSize](#defaultfontsize)
- [defaultBigFontSize](#defaultbigfontsize)
- [defaultSmallFontSize](#defaultsmallfontsize)
- [defaultLineSize](#defaultlinesize)
- [defaultLineSpacing](#defaultlinespacing)
- [defaultPitch](#defaultpitch)
- [defaultAlign](#defaultalign)
- [defaultValign](#defaultvalign)
- [defaultRubySize](#defaultrubysize)
- [defaultRubyOffset](#defaultrubyoffset)
- [defaultChColor](#defaultchcolor)
- [defaultShadow](#defaultshadow)
- [defaultShadowColor](#defaultshadowcolor)
- [defaultShadowDiff](#defaultshadowdiff)
- [defaultEdge](#defaultedge)
- [defaultEdgeColor](#defaultedgecolor)
- [defaultBold](#defaultbold)
- [defaultItalic](#defaultitalic)
- [vertical](#vertical)
- [timeScale](#timescale)
- [fontScale](#fontscale)
- [renderOver](#renderover)
- [renderLines](#renderlines)
- [renderCount](#rendercount)
- [renderDelay](#renderdelay)
- [renderLeft](#renderleft)
- [renderTop](#rendertop)
- [renderRight](#renderright)
- [renderBottom](#renderbottom)
- [renderText](#rendertext)
- [maxScrollOffset](#maxscrolloffset)
- [maxScrollLine](#maxscrollline)

### Methods

- [setOption](#setoption)
- [setDefault](#setdefault)
- [setRenderSize](#setrendersize)
- [clear](#clear)
- [setFont](#setfont)
- [resetFont](#resetfont)
- [setStyle](#setstyle)
- [resetStyle](#resetstyle)
- [render](#render)
- [newline](#newline)
- [done](#done)
- [onEval](#oneval)
- [onLabel](#onlabel)
- [onFontChange](#onfontchange)
- [onGetTextWidth](#ongettextwidth)
- [onGetGraphSize](#ongetgraphsize)
- [contains](#contains)
- [getKeyWait](#getkeywait)
- [calcShowCount](#calcshowcount)
- [calcLineOffset](#calclineoffset)
- [getCharacters](#getcharacters)
- [drawToLayer](#drawtolayer)
- [getLinkNames](#getlinknames)
- [getLinkRects](#getlinkrects)
- [getLinkCharacters](#getlinkcharacters)
- [isLinkContains](#islinkcontains)
- [getLinkOfPosition](#getlinkofposition)

---

### TextRenderBase

Constructor

**Description**

Constructor

---

### defaultFace

Property \ Access: `r/w`

**Description**

Default font face name

---

### defaultFontSize

Property \ Access: `r/w`

**Description**

Default text size

---

### defaultBigFontSize

Property \ Access: `r/w`

**Description**

Default size for large text

---

### defaultSmallFontSize

Property \ Access: `r/w`

**Description**

Default size for small text

---

### defaultLineSize

Property \ Access: `r/w`

**Description**

Default line size

---

### defaultLineSpacing

Property \ Access: `r/w`

**Description**

Default line spacing

---

### defaultPitch

Property \ Access: `r/w`

**Description**

Default character spacing

---

### defaultAlign

Property \ Access: `r/w`

**Description**

Default horizontal alignment. -1: left, 0: center, 1: right

---

### defaultValign

Property \ Access: `r/w`

**Description**

Default vertical alignment. -1: top, 0: center, 1: bottom

---

### defaultRubySize

Property \ Access: `r/w`

**Description**

Default ruby size

---

### defaultRubyOffset

Property \ Access: `r/w`

**Description**

Default ruby offset

---

### defaultChColor

Property \ Access: `r/w`

**Description**

Default text color

---

### defaultShadow

Property \ Access: `r/w`

**Description**

Default for whether to add a shadow

---

### defaultShadowColor

Property \ Access: `r/w`

**Description**

Default shadow color

---

### defaultShadowDiff

Property \ Access: `r/w`

**Description**

Default shadow offset

---

### defaultEdge

Property \ Access: `r/w`

**Description**

Default for whether to add an outline

---

### defaultEdgeColor

Property \ Access: `r/w`

**Description**

Default outline color

---

### defaultBold

Property \ Access: `r/w`

**Description**

Default for bold

---

### defaultItalic

Property \ Access: `r/w`

**Description**

Default for italic

---

### vertical

Property \ Access: `r/w`

**Description**

Whether to use vertical text

---

### timeScale

Property \ Access: `r/w`

**Description**

Rendering time scale

---

### fontScale

Property \ Access: `r/w`

**Description**

Font size correction

Scales the size of the font actually rendered by the given factor

---

### renderOver

Property \ Access: `r`

**Description**

Whether the rendering result overflows the area

---

### renderLines

Property \ Access: `r`

**Description**

Number of lines in the rendering result

---

### renderCount

Property \ Access: `r`

**Description**

Number of characters in the rendering result

---

### renderDelay

Property \ Access: `r`

**Description**

Total display time of the rendering result

---

### renderLeft

Property \ Access: `r`

**Description**

Area of the rendering result

---

### renderTop

Property \ Access: `r`

---

### renderRight

Property \ Access: `r`

---

### renderBottom

Property \ Access: `r`

---

### renderText

Property \ Access: `r`

**Description**

Text of the rendering result (with only alignment and line breaks applied)

---

### maxScrollOffset

Property \ Access: `r`

**Description**

Offset when scrolled to the maximum

---

### maxScrollLine

Property \ Access: `r`

**Description**

Number of lines when scrolled to the maximum

---

### setOption

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `elm` | `&nbsp;` |  |

**Description**

Sets rendering options

following: characters that may not start a line
leading: characters that may not end a line
begin: opening brackets that start an automatic indent
end: closing brackets that end the automatic indent (in the same order as begin)

vertical: vertical text. Drawn from the right edge of the area toward the left

kinsoku_max: maximum number of characters moved by the line-breaking rules. Default: 1
word_break: word wrapping. 0: off, 1: on. Deprecated; this is now part of the style
keep_alnum: when wrapping by character (word_break=1), does not split a run of letters and digits. Default: 0
A run that does not fit moves to the next line as a whole (a long run that starts a line is still wrapped by character)
Letters and digits are half-width or full-width letters and digits and Latin characters. ' - . _ ’ inside a run belong to the run
keep_inseparable: does not split where the same inseparable character (… ‥ ― U+2014) is repeated. Default: 0
If … and ‥ are also added to following, "……" moves as a whole
ignore_color: ignores color codes
ignore_size: ignores size codes
ignore_type: ignores font type codes (bold, italic, edge, shadow)
ignore_face: ignores font face codes
ignore_style: ignores style codes (align, pitch)
ignore_ruby: ignores ruby
ignore_delay: ignores timing codes
ignore_over: ignores overflow in the line direction
ignore_overx: ignores overflow in X
ignore_overy: ignores overflow in Y
ignore_xr: ignores style line breaks
width_time_scale: adjusts the time by the character width. 0: no, 1: yes

The following were added in krkr_jtypeset
measure: how text is measured. Default: "script"
"script": calls onGetTextWidth / onGetTextHeight (same as the original TextRender)
"native": the plugin measures with the font of face. onGetTextWidth / onGetTextHeight are not called
The result is the sum of the advances of the characters, and can be fractional. onGetGraphSize is still called
language: language used to choose glyphs ("ja", "zh-Hans", "zh-Hant", "ko" and so on). Used by "native" measuring and drawToLayer. Default: "ja"

---

### setDefault

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `elm` | `&nbsp;` |  |

**Description**

Sets default values

bigfontsize: size of large text
smallfontsize: size of small text

Font
face: font face
bold: bold
fontsize: font size
rubysize: ruby size
rubyoffset: ruby offset
color: text color
shadow: shadow on/off
shadowcolor: shadow color
edge: outline on/off
edgecolor: outline color
edgesize: outline width (px), used by drawToLayer. Only half shows outside the glyph. Default: 4 (added in krkr_jtypeset)

Style
linespacing: line spacing
pitch: letter spacing
linesize: line size
align: horizontal alignment. -1: left, 0: center, 1: right
valign: vertical alignment. -1: top, 0: middle, 1: bottom
wordbreak: word wrapping. 0: off, 1: on

---

### setRenderSize

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `width` | `&nbsp;` | Width of the rendering area |
| `height` | `&nbsp;` | Height of the rendering area<br>If 0, the end is not checked |

**Description**

Sets the size of the rendering area

---

### clear

Method

**Description**

Clears the rendering result

---

### setFont

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `elm` | `&nbsp;` |  |

**Description**

Sets the font

face: font face
bold: bold
fontsize: font size
rubysize: ruby size
rubyoffset: ruby offset
color: text color
shadow: shadow on/off
shadowcolor: shadow color
edge: outline on/off
edgecolor: outline color
edgesize: outline width (px), used by drawToLayer. Only half shows outside the glyph. Default: 4 (added in krkr_jtypeset)

---

### resetFont

Method

**Description**

Resets the font state to the defaults

---

### setStyle

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `elm` | `&nbsp;` |  |

**Description**

Sets the style

linespacing: line spacing
pitch: letter spacing
linesize: line size
align: horizontal alignment. -1: left, 0: center, 1: right
valign: vertical alignment. -1: top, 0: middle, 1: bottom
wordbreak: word wrapping. 0: off, 1: on

---

### resetStyle

Method

**Description**

Resets the style to the defaults

---

### render

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `str` | `&nbsp;` | Text to render |
| `autoIndent` | `&nbsp;` | Automatic indent by brackets. 0: off, 1: on, -1: hanging indent when at the start of a line |
| `diff` | `&nbsp;` | Display time per character, in ms |
| `all` | `&nbsp;` | Total time, in ms (0: automatic) |
| `noResetDelay` | `&nbsp;` | If true, keeps the display time of the previous rendering (both appear at the same time) |

**Return value**

true if everything was rendered without overflowing

**Description**

Renders text

---

### newline

Method

**Description**

Starts a new line

---

### done

Method

**Description**

Finishes rendering

---

### onEval

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `name` | `&nbsp;` | Variable name |

**Return value**

Value of the variable
By default the same as Scripts.eval(name,,this). Can be overridden in a subclass

**Description**

Handles variable references during rendering

---

### onLabel

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `name` | `&nbsp;` | Label name |

**Return value**

tick value

**Description**

Resolves a label during rendering. Must be implemented

---

### onFontChange

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `elm` | `&nbsp;` | Dictionary of font information<br>face: font face<br>bold: bold<br>italic: italic |

**Description**

Notifies that the font changed during rendering. Must be implemented

---

### onGetTextWidth

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `str` | `&nbsp;` | Text |
| `size` | `&nbsp;` | Font size |

**Description**

Returns information about a string during rendering. Must be implemented

---

### onGetGraphSize

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `name` | `&nbsp;` | Name |

**Return value**

%[width: width, height: height];

**Description**

Returns the size of a graphic character during rendering. Must be implemented

---

### contains

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `x` | `&nbsp;` | x coordinate |
| `y` | `&nbsp;` | y coordinate |

**Return value**

true if it is inside

**Description**

Whether the given position is inside the area of the rendering result

---

### getKeyWait

Method

**Return value**

Returns an array of key-wait information
[%[pos: character position, time: time], ...]

---

### calcShowCount

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `time` | `&nbsp;` | Time |

**Return value**

Number of characters shown at the given time

---

### calcLineOffset

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `lineno` | `&nbsp;` | Line number. |

**Return value**

Offset of the given line

---

### getCharacters

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `start` | `&nbsp;` |  |
| `num` | `&nbsp;` |  |

**Return value**

Array of drawing information

graph   name, for a graphic character
text    text to show
x       X position
y       Y position
cw      width
size    font size
face    font face
color   color
bold    bold
italic  italic
shadow  shadow on/off
edge    outline on/off
shadowColor shadow color
shadowDiff  shadow offset
edgeColor   outline color
ruby        ruby
vertical    whether the text is vertical
delay       when to show it (time since the display started)
link        link number (-1 if none)
linkName    link name (void if none)

**Description**

Gets character information of the rendering result

---

### drawToLayer

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `layer` | `&nbsp;` | Destination layer. Its type is expected to be ltOpaque or ltAlpha |
| `x` | `&nbsp;` | X of the origin |
| `y` | `&nbsp;` | Y of the origin |
| `maxChars` | `-1` | Number of characters to draw from the start (omitted or negative: all). The value of calcShowCount() can be passed |

**Return value**

The drawn area %[x, y, width, height], or void if nothing was drawn

**Description**

Draws the rendering result on a layer (added in krkr_jtypeset). Call it after done()

Also draws shadows, outlines and ruby. Graphic characters (&xxx;) are not drawn
All shadows, then all outlines, then all fills are drawn, so the outline of a character never covers the fill of its neighbor
Colors whose opacity (upper 8 bits) is 0 are treated as opaque
Respects the clip rectangle of the layer, and also calls update() for the drawn area

---

### getLinkNames

Method

**Return value**

List of the link names contained (duplicate names are listed as they are)

---

### getLinkRects

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `link` | `&nbsp;` | Link number |

**Description**

Returns the areas of a link

---

### getLinkCharacters

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `link` | `&nbsp;` | Link number |

**Return value**

Array of drawing information. void: none

**Description**

Returns the character information of the rendering result that belongs to a link

---

### isLinkContains

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `link` | `&nbsp;` | Link number |
| `x` | `&nbsp;` | X position. |
| `y` | `&nbsp;` | Y position. |

**Return value**

true if the position is inside the link

**Description**

Checks whether a position is inside a link

---

### getLinkOfPosition

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `x` | `&nbsp;` | X position. |
| `y` | `&nbsp;` | Y position. |

**Return value**

Returns the link number at the given position. -1: none

---
