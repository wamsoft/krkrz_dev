# PocketDialog

A modal input screen shown on top of the game screen

Builds a screen with buttons, input fields, lists, and so on from a definition written as a Dictionary,
and shows it on top of the game, inside the same window. Control does not return to the caller until the screen is closed.
It is also available in builds without Elements.

```tjs
var dlg = new PocketDialog();
dlg.onAction = function(id, value) {
    if(id == "volume") dlg.setVar("vol", "%d".sprintf(value));
};
var r = dlg.showModalDict(%[ title:"Settings", content:%[ type:"vtile", children:[
    %[ type:"input_box", id:"name", text:"Name", initial_focus:true ],
    %[ type:"slider", id:"volume", min:0, max:100, step:5, initial:50 ],
    %[ type:"label", text:"50", text_var:"vol" ],
    %[ type:"button", id:"ok", text:"OK", primary:true, close_on_click:true ]
] ] ]);
if(r !== void && r.action == "ok") Debug.message(r.values.name);
```

For the available parts and attributes, see [PocketDialog screen definitions](../guide/PocketDialog.md).

The screen reader members such as [announce](#announce) / [setGameA11y](#setgamea11y) / [a11yLayers](#a11ylayers)
apply to the whole class and can be used even when no screen is displayed. They are the same as the members of the
same names on [ElementsDialog](ElementsDialog.md) and share one set of settings. When Elements is not in use, use these.

This class is registered in builds with `KRKRZ_USE_POCKETDIALOG` enabled (the default). You can check whether it is available with
`typeof global.PocketDialog != "undefined"`.

[setVar](#setvar) and the other methods that operate the screen work **only while it is displayed**.
Call them from [onAction](#onaction), a timer, and so on.

To create another PocketDialog inside a derived class, write `new global.PocketDialog()`
(inside a derived class, `PocketDialog` refers to the constructor of the parent class).

Samples you can run: [pocket_gallery](../demos.md#pocket_gallery) / [pocket_settings](../demos.md#pocket_settings)

## Members

### Constructors

- [PocketDialog](#pocketdialog)

### Properties

- [active](#active)
- [a11yActive](#a11yactive)
- [a11yMode](#a11ymode)
- [a11yLabel](#a11ylabel)
- [a11yLayers](#a11ylayers)

### Methods

- [showModalDict](#showmodaldict)
- [close](#close)
- [setVar](#setvar)
- [getVar](#getvar)
- [setOptions](#setoptions)
- [setSelected](#setselected)
- [getSelected](#getselected)
- [setImage](#setimage)
- [setFocus](#setfocus)
- [announce](#announce)
- [setGameA11y](#setgamea11y)
- [clearGameA11y](#cleargamea11y)

### Events

- [onAction](#onaction)
- [onDrawItem](#ondrawitem)
- [onA11yActiveChanged](#ona11yactivechanged)
- [onGameA11yAction](#ongamea11yaction)

---

### PocketDialog

Constructor

**Description**

Constructs a PocketDialog object

Constructing the object does not show anything. Use [showModalDict](#showmodaldict) to show a screen.

---

### active

Property \ Access: `r`

**Description**

Whether the screen is displayed

True while a screen is displayed by [showModalDict](#showmodaldict).

---

### a11yActive

Property \ Access: `r`

**Type**: `bool`

**Description**

Whether a screen reader is connected (read-only)

Same as [ElementsDialog.a11yActive](ElementsDialog.md#a11yactive).

---

### a11yMode

Property \ Access: `r/w`

**Type**: `String`

**Description**

Whether to expose the accessibility tree to the OS

`"auto"` (default) or `"off"`. Same as [ElementsDialog.a11yMode](ElementsDialog.md#a11ymode).

---

### a11yLabel

Property \ Access: `r/w`

**Type**: `String`

**Description**

Name of the root (window) of the accessibility tree

Same as [ElementsDialog.a11yLabel](ElementsDialog.md#a11ylabel).

---

### a11yLayers

Property \ Access: `r/w`

**Type**: `bool`

**Description**

Puts Layers on the accessibility tree automatically

Same as [ElementsDialog.a11yLayers](ElementsDialog.md#a11ylayers) (default: false).

---

### showModalDict

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `definition` | `&nbsp;` | A dictionary that defines the screen. For the format, see [PocketDialog screen definitions](../guide/PocketDialog.md). |
| `vars` | `void` | A dictionary of initial variable values (variable name → value), referenced by `text_var`, `value_var`, and so on. |

**Return value**

The result dictionary, or void if the screen could not be shown, for example because the game screen is not displayed yet.

**Description**

Shows a screen and waits until it is closed

Shows the screen on top of the game and waits until it is closed by [close](#close), a button with `close_on_click`,
or a cancel operation. Events are processed while waiting.

The returned dictionary contains the following.

| Key | Content |
|---|---|
| `action` | The id of the button that closed the screen. When closed by [close](#close), its argument. An empty string when canceled with Esc or the gamepad |
| `values` | A dictionary of part id → value. Disabled parts are not included |
| `indexes` | A dictionary of part id → selected index, for parts that have options |

An exception is thrown if the definition has no `content`, if it contains an unknown part name, or if this object is already displaying a screen.

---

### close

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `action` | `""` | The string to use as `action` in the result. If omitted, it is an empty string, the same as canceling. |

**Description**

Closes the screen

Closes the displayed screen. The argument becomes `action` in the return value of [showModalDict](#showmodaldict).
Does nothing if the screen is not displayed.

---

### setVar

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `name` | `&nbsp;` | The variable name. |
| `value` | `&nbsp;` | The value. It is stored as a string. |

**Description**

Sets the value of a variable

The change is reflected immediately in the parts that refer to the variable with `text_var` / `value_var` / `enabled_var`.
[onAction](#onaction) is not called. Does nothing if the screen is not displayed (pass values needed before display
as the second argument of [showModalDict](#showmodaldict)).

---

### getVar

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `name` | `&nbsp;` | The variable name. |

**Return value**

The value as a string. An empty string if the variable does not exist or the screen is not displayed.

**Description**

Gets the value of a variable

When the user operates a part, its value is also stored in its `value_var` variable.

---

### setOptions

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `id` | `&nbsp;` | The id of the part. |
| `options` | `&nbsp;` | An array of option strings. |
| `selected` | `void` | The index to select, or an array of indexes for a multiple-selection list. If omitted, the current index is kept (or becomes the last one if it is now out of range). |

**Return value**

True if the options were replaced. False if there is no matching part or the screen is not displayed.

**Description**

Replaces the options

Replaces the options of a `select_list` / `selection_menu` / `cycle_picker`.
Only `select_list` can be made empty; for the other parts an exception is thrown.
In a multiple-selection list, all selections are cleared. [onAction](#onaction) is not called.

---

### setSelected

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `id` | `&nbsp;` | The id of the part. |
| `index` | `&nbsp;` | The index, or an array of indexes for a multiple-selection list. For `select_list`, -1 clears the selection. |

**Return value**

True if the selection was changed. False if there is no matching part or the screen is not displayed.

**Description**

Changes the selected index

Changes the selection of a `select_list` / `selection_menu` / `cycle_picker`. [onAction](#onaction) is not called.

---

### getSelected

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `id` | `&nbsp;` | The id of the part. |

**Return value**

The index (-1 if nothing is selected in a `select_list`), or an array of indexes for a multiple-selection list. Void if there is no matching part or the screen is not displayed.

**Description**

Gets the selected index

---

### setImage

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `id` | `&nbsp;` | The id of the part. |
| `layer` | `&nbsp;` | The [Layer](Layer.md) that has the picture. Passing void removes the picture. |

**Return value**

True if the image was replaced. False if there is no matching part or the screen is not displayed.

**Description**

Replaces an image

Replaces the picture of an `image` part. The content of the layer is copied, so you can redraw or invalidate the layer
after the call.

---

### setFocus

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `id` | `&nbsp;` | The id of the part to move the focus to. |

**Return value**

True if the focus was moved. False if there is no matching part, the part is disabled, or the screen is not displayed.

**Description**

Moves the focus

---

### announce

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `text` | `&nbsp;` | Text to be read. |
| `assertive` | `false` | If true, requests an interruption. |

**Description**

Has the screen reader read text

Same as [ElementsDialog.announce](ElementsDialog.md#announce). While a PocketDialog screen is displayed, the text is read
from that screen; otherwise it is read from the frontmost dialog or from the game itself.

```tjs
global.PocketDialog.announce("Saved");
```

In builds that have neither the screen reader interface (`KRKRZ_USE_A11Y`) nor Elements, this method and the
screen reader members below do not exist.

---

### setGameA11y

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `nodes` | `&nbsp;` | Array of node dictionaries. |
| `focus` | `&nbsp;` | Id of the focused node. void if there is none. |

**Description**

Puts the game's own UI on the accessibility tree

Makes choices and menus drawn on Layers readable and operable with a screen reader.
For how to write the nodes, see [ElementsDialog.setGameA11y](ElementsDialog.md#setgamea11y).

---

### clearGameA11y

Method

**Description**

Removes all nodes of the game

Removes all nodes added with [setGameA11y](#setgamea11y).

---

### onAction

Event

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `id` | `&nbsp;` | The id of the operated part. For a list whose `double_click` is a name, that name. |
| `value` | `&nbsp;` | The new value. |

**Description**

Called when a part is operated

Called when the user operates a part. You can operate the screen or show another PocketDialog from here.

The type of the value depends on the part. See the table in [PocketDialog screen definitions](../guide/PocketDialog.md).
For buttons it is void. It is not called for parts without an `id`.

---

### onDrawItem

Event

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `id` | `&nbsp;` | The id of the list. |
| `index` | `&nbsp;` | The row index. |
| `width` | `&nbsp;` | The width of the row (in pixels of the drawing surface). |
| `height` | `&nbsp;` | The height of the row (in pixels of the drawing surface). |

**Return value**

The [Layer](Layer.md) on which the row is drawn. If void is returned, the text in `options` is shown.

**Description**

Called to draw a row of a list

Called when a row of a `select_list` with `draw_items:true` becomes visible. If you return a layer on which the row is drawn,
**only its opacity** is used for display. The colors are applied by the screen.

The content of the layer is copied, so a single layer can be reused. The picture of a row, once drawn, is kept until the screen
is closed or the row size changes. If an exception occurs for a row, it is written to the log and the row is shown as text.

```tjs
dlg.onDrawItem = function(id, index, width, height) {
    with(layer) {
        .setImageSize(width, height);
        .fillRect(0, 0, width, height, 0);
        .font.face = faces[index];
        .font.height = height - 8;
        .drawText(4, 4, faces[index], 0xFFFFFF);
    }
    return layer;
};
```

---

### onA11yActiveChanged

Event

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `active` | `&nbsp;` | True if connected. |

**Description**

The screen reader connection state changed

Assign a function to the `PocketDialog` class to receive this event.
If a function is also assigned to [ElementsDialog.onA11yActiveChanged](ElementsDialog.md#ona11yactivechanged),
only that one is called.

---

### onGameA11yAction

Event

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `id` | `&nbsp;` | The `id` of the operated node. |
| `action` | `&nbsp;` | `"click"` / `"focus"` / `"increment"` / `"decrement"` / `"set_value"`. |
| `arg` | `&nbsp;` | The value (string) for `"set_value"`. |

**Description**

An action on a node of the game

Called when the screen reader operates a node added with [setGameA11y](#setgamea11y). Assign a function to the
`PocketDialog` class to receive it. If a function is also assigned to
[ElementsDialog.onGameA11yAction](ElementsDialog.md#ongamea11yaction), only that one is called.

---
