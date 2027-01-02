---
source_hash: ac77cc65d514
---

# Samples (Run in Your Browser)

You can run the Kirikiri Z samples **directly in your browser**. Press "▶ Run" in the list below and
the sample starts right here. Once it is running, **ESC returns to the menu**, where you can pick another one.

<div id="krkrz-demo-holder" markdown="0">
  <button class="krkrz-demo-run" data-demo="">▶ Start from the menu (loads about 45 MB)</button>
</div>

If it does not display correctly, [open it in a separate tab](_assets/demo/index.html?language=en){ target="_blank" }.

!!! note "Requirements"
    - Works on **the latest desktop Chrome / Edge / Firefox** (it uses `SharedArrayBuffer` and wasm threads).
    - Pressing "▶" loads **about 45 MB** (engine, data, and fonts). After the first time, the browser reuses what it has kept.
    - On your first visit, the page reloads once automatically to register a Service Worker.
    - The controls are shown at the bottom of each screen. Samples with a "Settings" button (P key) let you change values.

## List

### Basics {#cat-basic}

| Screen | Sample | What it shows | |
|---|---|---|---|
| ![System information](_assets/samples/en/sysinfo.webp){ width="200" loading=lazy } | <span id="sysinfo"></span>**System information**<br>`sysinfo` | Values available from `System` and `Storages`.<br>[System](reference/System.md) / [Storages](reference/Storages.md) | <button class="krkrz-demo-run" data-demo="sysinfo">▶ Run</button> |
| ![Timers and async](_assets/samples/en/timer_async.webp){ width="200" loading=lazy } | <span id="timer_async"></span>**Timers and async**<br>`timer_async` | Shows when `Timer`, `AsyncTrigger` and continuous handlers fire.<br>[Timer](reference/Timer.md) / [AsyncTrigger](reference/AsyncTrigger.md) | <button class="krkrz-demo-run" data-demo="timer_async">▶ Run</button> |
| ![Multiple windows / modal / screen info](_assets/samples/en/window_multi.webp){ width="200" loading=lazy } | <span id="window_multi"></span>**Multiple windows / modal / screen info**<br>`window_multi` | A second window, `showModal`, border, stay-on-top, zoom, and screen information.<br>*A browser cannot open more windows, so only the information is shown.*<br>[Window](reference/Window.md) | <button class="krkrz-demo-run" data-demo="window_multi">▶ Run</button> |
| ![Upload cost and memory](_assets/samples/en/perf_stats.webp){ width="200" loading=lazy } | <span id="perf_stats"></span>**Upload cost and memory**<br>`perf_stats` | Measures screen uploads and memory while you apply load.<br>[System](reference/System.md) | <button class="krkrz-demo-run" data-demo="perf_stats">▶ Run</button> |
| ![Debug support](_assets/samples/en/system_debug.webp){ width="200" loading=lazy } | <span id="system_debug"></span>**Debug support**<br>`system_debug` | Evaluating expressions, catching exceptions, and reading the log.<br>[Scripts](reference/Scripts.md) / [Debug](reference/Debug.md) | <button class="krkrz-demo-run" data-demo="system_debug">▶ Run</button> |
| ![Browser UI (WebServer)](_assets/samples/en/webui.webp){ width="200" loading=lazy } | <span id="webui"></span>**Browser UI (WebServer)**<br>`webui` | Hosts a control page on the built-in HTTP server and operates the game from another browser.<br>*The built-in server is not available in a browser; only a notice is shown.*<br>[WebServer](reference/WebServer.md) | <button class="krkrz-demo-run" data-demo="webui">▶ Run</button> |

### Drawing {#cat-draw}

| Screen | Sample | What it shows | |
|---|---|---|---|
| ![Fonts and text drawing](_assets/samples/en/text_font.webp){ width="200" loading=lazy } | <span id="text_font"></span>**Fonts and text drawing**<br>`text_font` | Size, decoration, shadow, outline, text width, and the font list.<br>[Font](reference/Font.md) / [Layer](reference/Layer.md) | <button class="krkrz-demo-run" data-demo="text_font">▶ Run</button> |
| ![Emoji (FreeType)](_assets/samples/en/text_emoji.webp){ width="200" loading=lazy } | <span id="text_emoji"></span>**Emoji (FreeType)**<br>`text_emoji` | Switching between monochrome and color with `Font.emojiMode`.<br>[Font](reference/Font.md) | <button class="krkrz-demo-run" data-demo="text_emoji">▶ Run</button> |
| ![Multilingual shaping (glyphware)](_assets/samples/en/text_glyphware.webp){ width="200" loading=lazy } | <span id="text_glyphware"></span>**Multilingual shaping (glyphware)**<br>`text_glyphware` | Text mixed with Arabic and Hebrew, and wrapping inside a box.<br>[Layer](reference/Layer.md) | <button class="krkrz-demo-run" data-demo="text_glyphware">▶ Run</button> |
| ![Vertical text (drawVerticalTextArea)](_assets/samples/en/text_vertical.webp){ width="200" loading=lazy } | <span id="text_vertical"></span>**Vertical text (drawVerticalTextArea)**<br>`text_vertical` | Wrapping, line-breaking rules, and the direction of Latin text and digits.<br>[Layer](reference/Layer.md) | <button class="krkrz-demo-run" data-demo="text_vertical">▶ Run</button> |
| ![Rasterizer comparison](_assets/samples/en/text_rasterizer.webp){ width="200" loading=lazy } | <span id="text_rasterizer"></span>**Rasterizer comparison**<br>`text_rasterizer` | Draws the same text with each available rasterizer.<br>[Font](reference/Font.md) | <button class="krkrz-demo-run" data-demo="text_rasterizer">▶ Run</button> |
| ![Image processing](_assets/samples/en/image_ops.webp){ width="200" loading=lazy } | <span id="image_ops"></span>**Image processing**<br>`image_ops` | Grayscale, gamma, blur, flip, affine copy, and tint side by side.<br>[Layer](reference/Layer.md) / [ImageFunction](reference/ImageFunction.md) | <button class="krkrz-demo-run" data-demo="image_ops">▶ Run</button> |
| ![Blend modes and opacity](_assets/samples/en/layer_basic.webp){ width="200" loading=lazy } | <span id="layer_basic"></span>**Blend modes and opacity**<br>`layer_basic` | Compares nine blend modes on the same picture; the opacity can be changed live.<br>[Layer](reference/Layer.md) | <button class="krkrz-demo-run" data-demo="layer_basic">▶ Run</button> |
| ![Layer tree / hit test / focus](_assets/samples/en/layer_tree.webp){ width="200" loading=lazy } | <span id="layer_tree"></span>**Layer tree / hit test / focus**<br>`layer_tree` | Parents and children, stacking order, hit testing, and focus movement.<br>[Layer](reference/Layer.md) | <button class="krkrz-demo-run" data-demo="layer_tree">▶ Run</button> |
| ![OpenGL / Canvas basics](_assets/samples/en/gl_canvas.webp){ width="200" loading=lazy } | <span id="gl_canvas"></span>**OpenGL / Canvas basics**<br>`gl_canvas` | Textures, matrices, shaders, post effects, and masks. 7 pages.<br>[Canvas](reference/Canvas.md) / [Texture](reference/Texture.md) / [ShaderProgram](reference/ShaderProgram.md) / [Offscreen](reference/Offscreen.md) | <button class="krkrz-demo-run" data-demo="gl_canvas">▶ Run</button> |
| ![GPU particles](_assets/samples/en/gl_particles.webp){ width="200" loading=lazy } | <span id="gl_particles"></span>**GPU particles**<br>`gl_particles` | Tens of thousands of particles positioned entirely by a shader.<br>[Canvas](reference/Canvas.md) / [VertexBuffer](reference/VertexBuffer.md) / [ShaderProgram](reference/ShaderProgram.md) | <button class="krkrz-demo-run" data-demo="gl_particles">▶ Run</button> |

### Input {#cat-input}

| Screen | Sample | What it shows | |
|---|---|---|---|
| ![Input visualizer](_assets/samples/en/input.webp){ width="200" loading=lazy } | <span id="input"></span>**Input visualizer**<br>`input` | Shows keyboard, mouse, touch, and pad events as they arrive.<br>[Window](reference/Window.md) | <button class="krkrz-demo-run" data-demo="input">▶ Run</button> |
| ![Text input / IME / clipboard](_assets/samples/en/softkey_ime.webp){ width="200" loading=lazy } | <span id="softkey_ime"></span>**Text input / IME / clipboard**<br>`softkey_ime` | A hand-drawn input field fed by `onTextInput`, `System.inputString`, and `Clipboard`.<br>*Browsers restrict reading the clipboard.*<br>[Window](reference/Window.md) / [Clipboard](reference/Clipboard.md) | <button class="krkrz-demo-run" data-demo="softkey_ime">▶ Run</button> |
| ![Gamepad](_assets/samples/en/pad_advanced.webp){ width="200" loading=lazy } | <span id="pad_advanced"></span>**Gamepad**<br>`pad_advanced` | Multiple pads, analog axes, buttons, and rumble.<br>*A browser finds a pad only after you press one of its buttons.*<br>[System](reference/System.md) / [Window](reference/Window.md) | <button class="krkrz-demo-run" data-demo="pad_advanced">▶ Run</button> |
| ![Screen reader](_assets/samples/en/a11y.webp){ width="200" loading=lazy } | <span id="a11y"></span>**Screen reader**<br>`a11y` | Two ways to expose a layer-drawn screen, and announcing any text.<br>[PocketDialog](reference/PocketDialog.md) / [Layer](reference/Layer.md) | <button class="krkrz-demo-run" data-demo="a11y">▶ Run</button> |

### Dialogs and menus (PocketJS) {#cat-pocket}

Built with parts that are available in the standard build on every platform.

| Screen | Sample | What it shows | |
|---|---|---|---|
| ![Standard dialogs](_assets/samples/en/standard_dialogs.webp){ width="200" loading=lazy } | <span id="standard_dialogs"></span>**Standard dialogs**<br>`standard_dialogs` | Calls `System.inform`, `confirm`, `choice`, and `inputString` and shows what they return.<br>[System](reference/System.md) | <button class="krkrz-demo-run" data-demo="standard_dialogs">▶ Run</button> |
| ![PocketDialog widgets](_assets/samples/en/pocket_gallery.webp){ width="200" loading=lazy } | <span id="pocket_gallery"></span>**PocketDialog widgets**<br>`pocket_gallery` | Every widget next to its definition and the events it sends. 7 pages.<br>[PocketDialog](reference/PocketDialog.md) | <button class="krkrz-demo-run" data-demo="pocket_gallery">▶ Run</button> |
| ![Settings, name entry and save screens](_assets/samples/en/pocket_settings.webp){ width="200" loading=lazy } | <span id="pocket_settings"></span>**Settings, name entry and save screens**<br>`pocket_settings` | Screens a game needs: settings that apply at once, a name that cannot be empty, and a save list with thumbnails.<br>[PocketDialog](reference/PocketDialog.md) | <button class="krkrz-demo-run" data-demo="pocket_settings">▶ Run</button> |
| ![Menu bar and popup menu](_assets/samples/en/menu_demo.webp){ width="200" loading=lazy } | <span id="menu_demo"></span>**Menu bar and popup menu**<br>`menu_demo` | The menu bar, the right-click menu, and how to call a hidden bar.<br>[MenuItem](reference/MenuItem.md) | <button class="krkrz-demo-run" data-demo="menu_demo">▶ Run</button> |

### Elements {#cat-elements}

These appear in the menu only when Elements is available.

| Screen | Sample | What it shows | |
|---|---|---|---|
| ![Elements gallery](_assets/samples/en/elements_gallery.webp){ width="200" loading=lazy } | <span id="elements_gallery"></span>**Elements gallery**<br>`elements_gallery` | Elements widgets next to their definitions and events.<br>[ElementsDialog](reference/ElementsDialog.md) | <button class="krkrz-demo-run" data-demo="elements_gallery">▶ Run</button> |
| ![Persistent panel / hotkeys](_assets/samples/en/elements_panel.webp){ width="200" loading=lazy } | <span id="elements_panel"></span>**Persistent panel / hotkeys**<br>`elements_panel` | A panel that stays open while the game runs, hotkeys, and the built-in virtual keyboard.<br>[ElementsDialog](reference/ElementsDialog.md) | <button class="krkrz-demo-run" data-demo="elements_panel">▶ Run</button> |
| ![Elements screen transitions](_assets/samples/en/elements_flow.webp){ width="200" loading=lazy } | <span id="elements_flow"></span>**Elements screen transitions**<br>`elements_flow` | Transitions between screens written only in the definition.<br>[ElementsDialog](reference/ElementsDialog.md) | <button class="krkrz-demo-run" data-demo="elements_flow">▶ Run</button> |
| ![Elements overlay load](_assets/samples/en/elements_bench.webp){ width="200" loading=lazy } | <span id="elements_bench"></span>**Elements overlay load**<br>`elements_bench` | Measures redraw and upload cost for several scenarios.<br>[ElementsDialog](reference/ElementsDialog.md) | <button class="krkrz-demo-run" data-demo="elements_bench">▶ Run</button> |

### Plugins {#cat-plugin}

| Screen | Sample | What it shows | |
|---|---|---|---|
| ![Vector drawing + image effects](_assets/samples/en/vector_demo.webp){ width="200" loading=lazy } | <span id="vector_demo"></span>**Vector drawing + image effects**<br>`vector_demo` | Shapes, gradients, and paths, then blur and color effects.<br>Plugins: layerExVector / layerExImage<br>[Layer](reference/Layer.md) | <button class="krkrz-demo-run" data-demo="vector_demo">▶ Run</button> |
| ![Transitions](_assets/samples/en/transition_demo.webp){ width="200" loading=lazy } | <span id="transition_demo"></span>**Transitions**<br>`transition_demo` | Choose and run the standard and additional transitions.<br>Plugins: extrans / extNagano<br>[Layer](reference/Layer.md) | <button class="krkrz-demo-run" data-demo="transition_demo">▶ Run</button> |

## Running Locally

Start the engine with `data` from the [repository](https://github.com/wamsoft/krkrz_dev) to get the same menu.
Add `-demo=<name>` to start from a given sample.

```
krkrz64.exe data
krkrz64.exe data -demo=pocket_settings
```

- The name is shown under each title in the list.
- The samples are in `src/core/data/<name>` (`data/<name>` for the plugin ones). The `readme.txt` in each folder
  (in Japanese) describes the controls and what to look at. The five `text_` samples share the folder `text_font`.
- Pass a sample's folder to run only that sample (`krkrz64.exe src/core/data/pocket_settings`).

## How It Works

- The engine is a single wasm binary, and the sample data is packed in `krkrz.data`.
- GitHub Pages cannot set the COOP / COEP headers, so `coi-serviceworker` adds them on the browser side.
- The embedded build is made with the wrapper repository [krkrz_web](https://github.com/wamsoft/krkrz_web)
  and placed in `doc/_assets/demo/`.
- Add `?demo=<name>` to the URL to start from a given sample.

<script>
(function () {
  var holder = document.getElementById("krkrz-demo-holder");
  if (!holder) return;
  var BASE = "../../_assets/demo/index.html?language=en";
  function run(name) {
    var f = document.createElement("iframe");
    f.src = BASE + (name ? (BASE.indexOf("?") < 0 ? "?" : "&") + "demo=" + name : "");
    f.setAttribute("allow", "autoplay; fullscreen; gamepad; clipboard-read; clipboard-write");
    f.setAttribute("allowfullscreen", "");
    f.style.cssText = "width:100%;aspect-ratio:16/9;border:0;border-radius:10px;background:#000;";
    f.onload = function () { f.focus(); };
    holder.innerHTML = "";
    holder.appendChild(f);
    if (name) holder.scrollIntoView({ block: "center" });
  }
  var buttons = document.querySelectorAll(".krkrz-demo-run");
  for (var i = 0; i < buttons.length; i++)
    buttons[i].addEventListener("click", function () { run(this.getAttribute("data-demo")); });
})();
</script>

<style>
#krkrz-demo-holder { margin: 1.5em 0; }
#krkrz-demo-holder button { width: 100%; aspect-ratio: 16/9; border: 0; border-radius: 10px;
  background: #14161c; color: #e6ebf5; font-size: 1.2rem; cursor: pointer; }
table .krkrz-demo-run { padding: .4em .9em; border: 0; border-radius: 6px; white-space: nowrap; cursor: pointer;
  background: var(--md-primary-fg-color); color: var(--md-primary-bg-color); }
.md-typeset table:not([class]) td { vertical-align: middle; }
.md-typeset table:not([class]) td code { white-space: nowrap; }
.md-typeset table:not([class]) td:first-child { min-width: 200px; }
</style>
