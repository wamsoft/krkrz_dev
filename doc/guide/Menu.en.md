---
source_hash: 1249c14284b1
---

# Menus

## About menus

With the [MenuItem](../reference/MenuItem.md) class and `Window.menu` you can build a menu bar along the top of a window, and pop-up menus shown on a right click and the like.

Link `menu.dll` before using them.

```tjs
Plugins.link("menu.dll");
```

How the menu is displayed depends on the engine build, but the same script works with both.

| Engine | Menu |
|---|---|
| Native Windows build (WINVER) | The `menu.dll` plugin. This is the standard Windows menu |
| SDL build | Built into the engine. It is drawn inside the game window, with the same look and operation as the standard Windows menu. On macOS, the menu bar appears in the OS menu at the top of the screen |

In the SDL build, menus are available when the engine is built with `KRKRZ_USE_POCKETDIALOG` enabled (the default). No DLL file is needed. Operation has been confirmed on Windows, Linux and macOS; display and operation on smartphones and consoles have not been confirmed.

The `MenuItem` class does not exist until you link the plugin. Windows created before linking do not get the `menu` property either, so link near the beginning of the startup script. In a script that must also run on an engine without menus, check with `typeof global.MenuItem != "undefined"`.

## Basic form

```tjs
Plugins.link("menu.dll");

class MyItem extends MenuItem {
	var handler;
	function MyItem(win, caption, handler = void) {
		super.MenuItem(win, caption);
		this.handler = handler;
	}
	function finalize() { super.finalize(...); }
	function onClick() {
		super.onClick(...);
		if(handler !== void) handler(this);
	}
}

class MainWindow extends Window {
	var system, history, auto, exit;
	function MainWindow() {
		super.Window();
		add(new Layer(this, null));
		primaryLayer.setImageSize(960, 540);
		primaryLayer.setSizeToImageSize();

		add(system = new MyItem(this, "&System"));
		menu.add(system);
		add(history = new MyItem(this, "Message &history", showHistory));
		history.shortcut = "Ctrl+H";
		system.add(history);
		add(auto = new MyItem(this, "&Auto mode", toggleAuto));
		system.add(auto);
		add(exit = new MyItem(this, "E&xit", quit));
		system.add(exit);

		// Set the size after creating the menu
		setInnerSize(960, 540);
		visible = true;
	}
	function finalize() { super.finalize(...); }
	function showHistory(item) { Debug.message("history"); }
	function toggleAuto(item) { item.checked = !item.checked; }
	function quit(item) { close(); }
}
var win = new MainWindow();
```

- If you hand the items to the window with `Window.add`, they are cleaned up together with the window.
- The character after `&` is underlined, and its key selects the item. Write `&&` to show `&` itself.
- A caption of just `-` makes a separator line.
- Use `checked` for check marks, and `radio` with `group` for items of which only one can be selected. The marks do not change by themselves; switch them in `onClick`.

## Window size

On Windows and Linux, the menu bar takes space at the top of the inside of the window, and the game screen appears below it.

- When the bar appears because items were added, or is hidden with `menu.visible`, **the outer size of the window does not change**. `innerHeight` grows or shrinks, and `onResize` is called.
- `setInnerSize`, `setZoom`, and the minimum and maximum sizes are given without the bar. Call `setInnerSize` after creating the menu, and the game screen gets the size you specified.
- When the window is too narrow for the items to fit on one line, the bar becomes two or more lines high.
- The bar stays visible in full screen. Set `menu.visible = false` to hide it.

On macOS, the bar appears in the OS menu at the top of the screen, so it takes no space inside the window.

On devices that always use the whole screen, the bar is drawn over the game screen. The size of the game screen does not change.

## Operation

| Operation | Result |
|---|---|
| Click | Selects an item. Pressing outside an open menu closes it (the game does not receive that press) |
| Alt / F10 | Moves to or leaves the menu bar |
| Alt + character | Opens the item whose character is marked with `&` |
| Arrow keys / Home / End | Move between items |
| Enter / Esc | Confirm / go back one level |
| Gamepad (SDL build) | Move with the D-pad; use the confirm and cancel buttons |

- A key set in `shortcut` works even while the bar is hidden. `onKeyDown` is not called for that key.
- While the bar is hidden, Alt and F10 do not bring up the menu.

On macOS, the menu bar is operated the way the OS defines. Alt and F10 do not move to it. A shortcut written with `Ctrl` stays on the Control key and is not replaced with ⌘. While a menu of the menu bar is open, the game's drawing and timers stop. An item on the bar whose `enabled` is false is not shown in gray, but it cannot be chosen in the menu that opens.

Screen readers such as NVDA and Narrator receive item names, check marks and shortcuts just as they do for standard OS menus, and items can be chosen from the screen reader as well. No script work is needed. For the SDL build this has been confirmed on Windows.

## Calling up a hidden bar

The SDL build has an `openBar` method. It temporarily shows a hidden bar so that an item can be selected, and hides it again when the selection is made or canceled. `menu.dll` of the native Windows build does not have this method, so check that it exists before using it.

```tjs
win.menu.visible = false;   // Normally hidden
// ... when a pad button or an on-screen button is pressed
if(typeof win.menu.openBar != "undefined") win.menu.openBar();
```

The bar is drawn over the game screen, whose size does not change. While the bar is shown, the menu receives all input.

You can also choose how the player calls it up. Both are off by default.

```tjs
win.menu.barKey = VK_PAD10;   // START on the gamepad (a keyboard key also works)
win.menu.barSwipe = true;     // Swipe down from the top edge of the screen (also with the mouse)
```

- `onKeyDown` is not called for the button set in `barKey`. Pressing it again closes the bar.
- With `barSwipe`, `onMouseDown` for a press at the top edge arrives slightly late, once it is clear whether the press is a swipe.

## Pop-up menus

A child item of `Window.menu` can be shown anywhere in the window with [popup](../reference/MenuItem.md#popup). The call does not return until the menu is closed.

```tjs
function onMouseDown(x, y, button, shift) {
	super.onMouseDown(...);
	if(button == mbRight) system.popup(tpmLeftAlign, x, y);
}
```

In the SDL build, the list is placed so that it fits inside the window. If it is too long to fit, it can be scrolled up and down.

## Related

- [MenuItem](../reference/MenuItem.md) — class reference
- [Window](../reference/Window.md) — `innerHeight` / `setInnerSize` / `onResize`
- [Plugins](Plugins.md)
- Samples you can run: [menu_demo](../demos.md#menu_demo)
