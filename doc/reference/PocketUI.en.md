# PocketUI

!!! warning "Experimental (not covered by stability guarantees)"
    The shape of this API is not settled yet. **It may change or be removed
    without notice** (the major version is not bumped even for incompatible changes).
    See [versioning](https://github.com/wamsoft/krkrz/blob/master/doc/Versioning.md)
    for how versions are bumped.

    PocketJS 側の仕様が固まっていないため、メンバの変更や `.pkb` の作り直しが必要になることがあります。

Runs a screen made with PocketJS

Loads a screen file (`.pkb`) made with [PocketJS](https://github.com/pocket-nexus/pocketjs) and draws it on
a [layer](Layer.md) or a [Canvas](Canvas.md). Screens are written in TSX with Tailwind-style classes, so both the
look and the motion are up to you.

For screens with a common shape, such as settings or name entry, [PocketDialog](PocketDialog.md) is a better fit: you only write a definition.

This class only draws the screen. Advancing time and passing input are the caller's job.

```tjs
var ui = new PocketUI(layer, "title.pkb");
ui.post('{"type":"state","value":{"title":"Hello"}}');
System.addContinuousHandler(function(tick) {
    ui.tick();
    var line;
    while((line = ui.receive()) !== void) Debug.message("from the screen: " + line);
});
```

The screen size is 640x360. Text is drawn with the engine's fonts.

This class is registered in builds with `KRKRZ_USE_POCKETUI` enabled (the default). You can check whether it is available with
`typeof global.PocketUI != "undefined"`.

## Members

### Constructors

- [PocketUI](#pocketui)

### Properties

- [buttons](#buttons)
- [transparent](#transparent)
- [width](#width)
- [height](#height)
- [canvasAvailable](#canvasavailable)
- [canvasItems](#canvasitems)
- [canvasVertices](#canvasvertices)
- [canvasSkipped](#canvasskipped)

### Methods

- [tick](#tick)
- [setPointer](#setpointer)
- [post](#post)
- [receive](#receive)
- [drawCanvas](#drawcanvas)

### Constants

- [BUTTON_SELECT](#button_select)
- [BUTTON_START](#button_start)
- [BUTTON_UP](#button_up)
- [BUTTON_RIGHT](#button_right)
- [BUTTON_DOWN](#button_down)
- [BUTTON_LEFT](#button_left)
- [BUTTON_CIRCLE](#button_circle)
- [BUTTON_CROSS](#button_cross)

---

### PocketUI

Constructor

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `layer` | `&nbsp;` | The layer to draw on. If null, nothing is drawn on a layer and only [drawCanvas](#drawcanvas) draws the screen. |
| `storage` | `&nbsp;` | The screen file (`.pkb`) |
| `fonts` | `void` | The font name to use for text. With several names separated by commas, characters missing from one font are drawn with the next. If omitted, the default font is used. |
| `canvas` | `false` | If true, [drawCanvas](#drawcanvas) can be used in addition to the layer. |

**Description**

Constructs a PocketUI object

Loads the screen. An exception is thrown if it cannot be loaded.

Drawing on a Canvas requires a build where [canvasAvailable](#canvasavailable) is true.

---

### buttons

Property \ Access: `r/w`

**Description**

Buttons being pressed

A bitwise OR of `PocketUI.BUTTON_UP` and so on. Set it to 0 to release them.

---

### transparent

Property \ Access: `r/w`

**Description**

Whether to leave the background unpainted

If true, the layers below show through wherever the screen draws nothing. The [type](Layer.md#type) of the target layer
changes to `ltAddAlpha`.

Set this before the first [tick](#tick). Changing it later throws an exception.

---

### width

Property \ Access: `r`

**Description**

Width of the screen

---

### height

Property \ Access: `r`

**Description**

Height of the screen

---

### canvasAvailable

Property \ Access: `r`

**Description**

Whether drawing on a Canvas is possible

This property is static. It is true in builds where [drawCanvas](#drawcanvas) can be used.

---

### canvasItems

Property \ Access: `r`

**Description**

Number of items drawn by the last drawCanvas (for checking)

---

### canvasVertices

Property \ Access: `r`

**Description**

Number of vertices used by the last drawCanvas (for checking)

---

### canvasSkipped

Property \ Access: `r`

**Description**

Number of commands the last drawCanvas could not draw (for checking)

---

### tick

Method

**Return value**

True if the screen advanced. False if, for example, the screen's script raised an error; the details are written to the log.

**Description**

Advances one frame

Advances the screen by 1/60 second and redraws what changed. Call this every frame.

---

### setPointer

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `x` | `&nbsp;` | X coordinate (the origin is the top left of the screen) |
| `y` | `&nbsp;` | Y coordinate |
| `down` | `&nbsp;` | Whether the button is pressed |

**Description**

Passes the mouse state

---

### post

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `line` | `&nbsp;` | The string to send: one line of JSON. |

**Description**

Sends a message to the screen

The screen receives it with `connectOverlay`. It is delivered at the next [tick](#tick).

---

### receive

Method

**Return value**

The message string (one line of JSON), or void if there is none.

**Description**

Receives a message from the screen

---

### drawCanvas

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `x` | `&nbsp;` | X coordinate of the top left |
| `y` | `&nbsp;` | Y coordinate of the top left |
| `scale` | `1` | Scale factor |

**Return value**

True if the screen was drawn. False if the object was not constructed to draw on a Canvas.

**Description**

Draws on the Canvas

Call this while the [Canvas](Canvas.md) is being drawn, for example in `onDraw` of the DrawDevice. The matrix and clipping of the Canvas apply.
Text is drawn at its enlarged size, so it stays sharp when scaled up.

---

### BUTTON_SELECT

Constant

Value: `1`

**Description**

SELECT button

---

### BUTTON_START

Constant

Value: `8`

**Description**

START button

---

### BUTTON_UP

Constant

Value: `16`

**Description**

D-pad up

---

### BUTTON_RIGHT

Constant

Value: `32`

**Description**

D-pad right

---

### BUTTON_DOWN

Constant

Value: `64`

**Description**

D-pad down

---

### BUTTON_LEFT

Constant

Value: `128`

**Description**

D-pad left

---

### BUTTON_CIRCLE

Constant

Value: `8192`

**Description**

Confirm button

---

### BUTTON_CROSS

Constant

Value: `16384`

**Description**

Cancel button

---
