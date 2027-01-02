---
source_hash: bd054054348b
---

# PocketDialog screen definitions

## About PocketDialog

[PocketDialog](../reference/PocketDialog.md) is a class that builds an input screen from a definition written as a Dictionary and shows it on top of the game, inside the same window. It handles only modal screens, which do not return control to the caller until they are closed.

Choose between it and [ElementsDialog](ElementsDialog.md) as follows.

| | PocketDialog | ElementsDialog |
|---|---|---|
| Suited to | Input screens of a fixed form, such as settings, entering a name, or choosing from a list | Screens that match the look of the game, multi-screen flows, resident menus |
| Required build option | Available as standard (`KRKRZ_USE_POCKETDIALOG`) | On desktop, load the plugin `krkrelements.dll`. Elsewhere, build with `KRKRZ_USE_ELEMENTS` enabled |
| Display | Modal only | Modal / non-modal |
| Definition | Dictionary | JSON / JSONC / Dictionary |
| Appearance | Fixed (two kinds: light and dark) | Can be changed with images and styles |

If you only need to show a message, [System.inform](../reference/System.md#inform) is enough. If you only need to ask "Yes / No", [System.confirm](../reference/System.md#confirm) is enough; to have the user pick one of several buttons, use [System.choice](../reference/System.md#choice); to have the user enter one line of text, use [System.inputString](../reference/System.md#inputstring).

The screens of `System.inform` (except in the native Windows build), `System.confirm`, `System.choice`, and `System.inputString` are also shown on top of the game screen in the PocketDialog style. If your game uses Elements and you want these screens to match, the startup option `-stddialog=elements` switches them to Elements.

## Basic form

```tjs
var dlg = new PocketDialog();
dlg.onAction = function(id, value) {
	if(id == "volume") dlg.setVar("vol", "%d".sprintf(value));
};
var r = dlg.showModalDict(%[
	title: "Settings",
	size: [480, 0],
	content: %[ type:"vtile", children:[
		%[ type:"htile", children:[
			%[ type:"hsize", width:80, child:%[ type:"label", text:"Name" ] ],
			%[ type:"input_box", id:"name", placeholder:"Up to 8 characters", max_chars:8, initial_focus:true ]
		] ],
		%[ type:"htile", children:[
			%[ type:"hsize", width:80, child:%[ type:"label", text:"Volume" ] ],
			%[ type:"slider", id:"volume", min:0, max:100, step:5, initial:50 ],
			%[ type:"hsize", width:40, child:%[ type:"label", text_var:"vol" ] ]
		] ],
		%[ type:"checkbox", id:"skip", text:"Skip only text already read", value:true ],
		%[ type:"htile", children:[
			%[ type:"spacer" ],
			%[ type:"button", id:"ok", text:"OK", primary:true, close_on_click:true ],
			%[ type:"button", id:"cancel", text:"Cancel", close_on_click:true ]
		] ]
	] ]
], %[ vol:"50" ]);

if(r !== void && r.action == "ok") {
	Debug.message(r.values.name);
	Debug.message(r.values.volume);
}
```

- The return value is `%[ action, values, indexes ]`. `action` is the id of the button that closed the screen, or an empty string when canceled with Esc or the gamepad.
- Void is returned when there is no screen to draw on yet. The class cannot be used before a window is displayed, such as at the beginning of the startup script.
- The second argument gives the initial values of variables.

## Attributes of the whole screen

| Attribute | Content |
|---|---|
| `content` | The part that makes up the content of the screen. Required |
| `title` | The heading |
| `size` | The upper limit as `[width, height]`. 0 means unspecified |
| `dark` | True for dark colors |
| `background` | `[red, green, blue]`. Used only to decide between light and dark colors. `dark` takes precedence if present |
| `halign` | The horizontal position: `"left"` / `"right"`. Centered if omitted |
| `valign` | The vertical position: `"top"` / `"bottom"`. Centered if omitted |
| `dim` | False to keep the game screen behind from being darkened. Use it when the user adjusts something while watching the screen |

If the screen does not fit in the window, the whole of it scrolls.

## Layout parts

Write the content in `children` (an array) or `child` (a single part). Containers other than `vtile` / `htile` take exactly one part.

| Part | Content |
|---|---|
| `vtile` / `htile` | Arranges parts vertically / horizontally. `gap` is the spacing (default 8). `htile` aligns the top edges with `align:"top"` (centered if omitted) |
| `margin` | Adds space around the content. `padding` (default 12) |
| `align_center` | Centers the content |
| `hsize` / `vsize` | Fixes the width (`width`) / height (`height`) |
| `group` | Draws a frame around the content. `title` is its heading |
| `scroller` | Fixes the height (`height`) and scrolls content that does not fit |
| `spacer` / `hspacer` / `vspacer` | Empty space. The size is `width` (`height` for `vspacer`). If omitted, it fills the remaining width inside an `htile` |

## Display parts

| Part | Attributes |
|---|---|
| `label` | `text` / `text_var` / `size_scale` / `bold` / `color` (`[red, green, blue]`) |
| `text_box` | Same as `label`. Wraps long text |
| `progress_bar` | `min` (default 0) / `max` (default 1) / `initial` / `value_var`. Change the value with `setVar` |
| `image` | `width` / `height` / `layer`. Fits the picture into the frame, keeping its aspect ratio. Replace it with [setImage](../reference/PocketDialog.md#setimage) |

`size_scale` is not a free scale factor; it selects one of three sizes: below 0.95, 1.1 or above, and in between.

## Input parts

| Part | Attributes | Value |
|---|---|---|
| `button` | `text` / `close_on_click` / `primary` | None |
| `checkbox` | `text` / `value` | 0 / 1 |
| `radio_button` | `text` / `selected`. Only one can be selected within the same container | 0 / 1 |
| `input_box` | `text` (initial value) / `placeholder` / `max_chars` / `lines` / `select_all` / `show_end` / `read_only` | String |
| `slider` | `min` (default 0) / `max` (default 1) / `step` / `initial` | Number |
| `selection_menu` | `options` / `selected`. Opens the options when pressed | The selected string |
| `cycle_picker` | `options` / `initial`. Switches with left and right | Index |
| `select_list` | `options` / `selected` / `height` / `row_height` / `double_click` / `multi_select` / `draw_items` | Index. An array of indexes with `multi_select` |

- The value is passed as the second argument of [onAction](../reference/PocketDialog.md#onaction) and is included in `values` of the return value. For parts that have options, the index is also included in `indexes`.
- Every part can have `id` / `enabled` / `enabled_var` / `initial_focus` / `value_var` (except buttons, for the last one).
- **Disabled parts are not included in `values` of the return value.**
- A button with `primary` is the one pressed when Enter is pressed in an input field or a list.
- `lines` of `input_box` is the number of visible lines; with 2 or more, line breaks can be entered. `select_all` starts with the whole text selected. `show_end` shows the end of a long string while the field has no cursor (file paths, for example).
- `check_box` / `slide_switch` are the same part as `checkbox`, `slider_with_range` the same as `slider`, and `framed_cycle_picker` the same as `cycle_picker`.
- Any other part name throws an exception.

### Lists (select_list)

- With `double_click:true`, pressing a row twice in succession counts as pressing the `primary` button. With `double_click:"name"`, `onAction("name", index)` is called instead.
- With `multi_select:true`, multiple rows can be selected. Write the initially selected rows as an array, such as `selected:[0, 2]`.
    - The arrow keys move only the current row; Space / Enter / the gamepad confirm button selects or deselects it. Shift + arrow keys selects a range, and Ctrl + A selects all.
    - With the mouse, pressing a row selects only that row. Pressing with Ctrl held, or pressing the mark at the start of the row, selects or deselects it. Pressing with Shift held selects a range.
- With `draw_items:true`, you can draw the rows yourself in [onDrawItem](../reference/PocketDialog.md#ondrawitem). Use it, for example, to list font samples.

## Changing the screen with variables

If you write a variable name in `text_var`, `value_var`, or `enabled_var`, you can change it with [setVar](../reference/PocketDialog.md#setvar) while the screen is displayed.

| Attribute | Effect |
|---|---|
| `text_var` | The text of a `label` and so on. If the variable has no value, `text` is used as the initial value |
| `value_var` | The value of the part. Values changed by the user are also stored in the variable. For parts that have options, it is the index |
| `enabled_var` | `"1"` enables the part, `"0"` disables it |

```tjs
dlg.onAction = function(id, value) {
	// Make the name field available only while the box is checked
	if(id == "use_name") dlg.setVar("name_enabled", value);
};
dlg.showModalDict(%[ content:%[ type:"vtile", children:[
	%[ type:"checkbox", id:"use_name", text:"Give a name" ],
	%[ type:"input_box", id:"name", enabled:false, enabled_var:"name_enabled" ],
	%[ type:"button", id:"ok", text:"OK", primary:true, close_on_click:true ]
] ] ]);
```

`setVar` / `getVar` / `setOptions` and so on work **only while the screen is displayed**. Give values needed before that in the definition or as the second argument of `showModalDict`.

## Text input

| Environment | Behavior |
|---|---|
| With a physical keyboard | You can type directly in the input field. The IME also works |
| Where the on-screen keyboard of the OS appears as an overlay (Steam Deck, iOS) | It appears when you press the gamepad confirm button on the field or touch it |
| Others (Android, consoles, and so on) | The same operation overlays the engine's own keyboard on the screen |

- The engine's keyboard can enter hiragana, katakana, alphanumeric characters, and symbols. **It cannot convert to kanji.**
- With the engine's keyboard, `onAction` is called only once, when the keyboard is closed by confirming.
- Text is drawn with the default font of the engine. On iOS the fonts of the OS are not read, so bundle a Japanese font or register one with [Font.addFont](../reference/Font.md#addfont).

## Screen readers

The names and values of the parts are passed to the screen reader of the OS (except on consoles and in the browser build). The name is determined automatically from the text of the part, a preceding `label` in the same row or column, or the heading of the enclosing `group`. Add `a11y` only when that does not fit.

```tjs
%[ type:"slider", id:"vol", min:0, max:100, a11y:"Sound effect volume" ]
%[ type:"button", id:"help", text:"?", a11y:%[ label:"Help", description:"Opens the instructions" ] ]
%[ type:"label", text_var:"message", a11y:%[ live:"polite" ] ]   // Read when it changes
%[ type:"label", text:"★", a11y:%[ hidden:true ] ]              // Do not read decorations
```

The available keys are `label` (name) / `description` (supplement) / `role` (kind) / `live` (`"polite"` / `"assertive"`) / `value_var` (the variable to read as the value) / `hidden` (do not read).

## Related APIs

- [PocketDialog](../reference/PocketDialog.md) — class reference
- [System.confirm](../reference/System.md#confirm) / [System.choice](../reference/System.md#choice) / [System.inputString](../reference/System.md#inputstring) — prompts of a fixed form
- [Dialogs](ElementsDialog.md) — ElementsDialog
- Samples you can run: [pocket_gallery](../demos.md#pocket_gallery) / [pocket_settings](../demos.md#pocket_settings)
