# Threepp.GPURenderer

SDL_GPU renderer (for the SDL_GPU build, prototype)

Draws VRM / glTF with SDL_GPU when the engine is the SDL_GPU build (which runs Canvas on SDL_GPU).
It is called the same way as GLRenderer: call onBeginScene / render / onEndScene inside a GLCompositor.capture
callback (onBeginScene / onEndScene do nothing).
The renderer is aimed at VRM / glTF display and supports MToon (including outlines), skinning, morphs, expression UV offsets,
and multiply colors. Materials other than MToon are drawn in a simplified way with only color, map, and emissive under a fixed light;
scene lights, shadows, and PBR are not used. It cannot be created on an engine that is not the SDL_GPU build (throws an exception).

## Members

### Constructors

- [GPURenderer](#gpurenderer)

### Properties

- [autoClear](#autoclear)
- [sampleCount](#samplecount)
- [lastError](#lasterror)
- [drawCount](#drawcount)
- [meshCount](#meshcount)
- [statsText](#statstext)

### Methods

- [isAvailable](#isavailable)
- [render](#render)
- [renderTo](#renderto)
- [setClearColor](#setclearcolor)
- [setSampleCount](#setsamplecount)
- [onBeginScene](#onbeginscene)
- [onEndScene](#onendscene)
- [setSize](#setsize)
- [dispose](#dispose)

---

### GPURenderer

Constructor

---

### autoClear

Property \ Access: `r/w`

**Description**

Whether to clear before drawing (default true; when false, draws over the target's contents)

---

### sampleCount

Property \ Access: `r/w`

**Description**

(read-only) The count specified with setSampleCount

---

### lastError

Property \ Access: `r/w`

**Description**

(read-only) The reason the last render failed

---

### drawCount

Property \ Access: `r/w`

**Description**

(read-only) The number of draw calls in the last render (including outlines)

---

### meshCount

Property \ Access: `r/w`

**Description**

(read-only) The number of meshes drawn in the last render

---

### statsText

Property \ Access: `r/w`

**Description**

(read-only) CPU time and transfer size of the last render (a string for checking, "prepare=.. upload=.. record=.. bytes=.."; times in milliseconds)

---

### isAvailable

Method

---

### render

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `scene` | `&nbsp;` |  |
| `camera` | `&nbsp;` |  |

**Return value**

true if drawn

**Description**

Draws to the render target of the Canvas currently drawing (for example, inside a GLCompositor.capture callback)

---

### renderTo

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `target` | `&nbsp;` |  |
| `scene` | `&nbsp;` |  |
| `camera` | `&nbsp;` |  |

**Return value**

true if drawn

**Description**

Draws directly to a Texture / Offscreen (anything usable as a render target)

---

### setClearColor

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `color` | `&nbsp;` | Color (0xRRGGBB). |
| `alpha` | `&nbsp;` | Alpha value. |

**Description**

Sets the clear color (when autoClear is true, the target is cleared with this color before drawing)

---

### setSampleCount

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `count` | `&nbsp;` |  |

**Description**

MSAA sample count (1 / 2 / 4 / 8; unsupported counts are lowered; default 1)

Not used when autoClear is false

---

### onBeginScene

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `width` | `&nbsp;` |  |
| `height` | `&nbsp;` |  |

**Description**

For compatibility with GLRenderer (does nothing)

---

### onEndScene

Method

**Description**

For compatibility with GLRenderer (does nothing)

---

### setSize

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `width` | `&nbsp;` |  |
| `height` | `&nbsp;` |  |

**Description**

For compatibility with GLRenderer (does nothing; the size comes from the render target)

---

### dispose

Method

**Description**

Releases GPU resources (meshes, textures, pipelines)

---
