# LivLivPlayer

Animates and draws a 2.5D character in the LivLiv format.

Unless noted otherwise, coordinates are pixel coordinates of the drawing target ( Canvas ), with the origin at the top left.
Calling a method that needs a model before one is loaded throws an exception.

## Members

### Constructors

- [LivLivPlayer](#livlivplayer)

### Properties

- [loaded](#loaded)
- [storage](#storage)
- [language](#language)
- [name](#name)
- [author](#author)
- [license](#license)
- [licenseText](#licensetext)
- [width](#width)
- [height](#height)
- [fullBody](#fullbody)
- [warnings](#warnings)
- [parameters](#parameters)
- [expressions](#expressions)
- [expression](#expression)
- [actions](#actions)
- [acting](#acting)
- [toggles](#toggles)
- [layers](#layers)
- [idle](#idle)
- [away](#away)
- [attend](#attend)
- [bodyMotion](#bodymotion)
- [talkMotion](#talkmotion)
- [talkBounce](#talkbounce)
- [physicsScale](#physicsscale)

### Methods

- [available](#available)
- [load](#load)
- [clear](#clear)
- [clone](#clone)
- [getFrame](#getframe)
- [setMatrix](#setmatrix)
- [fit](#fit)
- [setMove](#setmove)
- [progress](#progress)
- [prepare](#prepare)
- [restoreTextures](#restoretextures)
- [render](#render)
- [resetPhysics](#resetphysics)
- [setParameter](#setparameter)
- [getParameter](#getparameter)
- [getShownParameter](#getshownparameter)
- [setTuning](#settuning)
- [getTuning](#gettuning)
- [setExpression](#setexpression)
- [act](#act)
- [blink](#blink)
- [setToggle](#settoggle)
- [setLayerVisible](#setlayervisible)
- [setMouth](#setmouth)
- [lookAt](#lookat)
- [pointer](#pointer)
- [lookAway](#lookaway)
- [poke](#poke)
- [touch](#touch)
- [hitTest](#hittest)
- [getAnchor](#getanchor)

---

### LivLivPlayer

Constructor

**Description**

Constructor

---

### loaded

Property \ Access: `r`

**Description**

Whether a model is loaded

---

### storage

Property \ Access: `r`

**Description**

Storage name that was loaded

---

### language

Property \ Access: `r/w`

**Description**

Language used for display names ( "ja", "en", etc. ). Set it before load. The default is "ja"

---

### name

Property \ Access: `r`

**Description**

Name of the model

---

### author

Property \ Access: `r`

**Description**

Author of the model

---

### license

Property \ Access: `r`

**Description**

License name of the model

---

### licenseText

Property \ Access: `r`

**Description**

License text of the model

---

### width

Property \ Access: `r`

**Description**

Width of the model's original picture

---

### height

Property \ Access: `r`

**Description**

Height of the model's original picture

---

### fullBody

Property \ Access: `r`

**Description**

Whether this is a full-body model

---

### warnings

Property \ Access: `r`

**Description**

Warnings raised while loading ( array of strings )

---

### parameters

Property \ Access: `r`

**Description**

List of parameters ( array of %[name, min, max, value]; value is the default )

---

### expressions

Property \ Access: `r`

**Description**

List of expressions ( array of %[id, label] )

---

### expression

Property \ Access: `r`

**Description**

Id of the current expression

---

### actions

Property \ Access: `r`

**Description**

Array of action names

---

### acting

Property \ Access: `r`

**Description**

Whether an action is in progress

---

### toggles

Property \ Access: `r`

**Description**

List of switches such as outfit changes ( array of %[id, group, label, on, initial] )

---

### layers

Property \ Access: `r`

**Description**

List of parts ( array of %[id, name, visible] )

---

### idle

Property \ Access: `r/w`

**Description**

Whether to perform idle motion ( blinking, breathing, gaze, etc. )

---

### away

Property \ Access: `r/w`

**Description**

Whether the character is resting with closed eyes

---

### attend

Property \ Access: `r/w`

**Description**

How the gaze follows. If true ( default ), the eyes move first and the head moves modestly; if false, the whole head turns

---

### bodyMotion

Property \ Access: `r/w`

**Description**

Amount of body motion, 0 to 1

---

### talkMotion

Property \ Access: `r/w`

**Description**

Amount of head motion while speaking. With 0, only the mouth moves

---

### talkBounce

Property \ Access: `r/w`

**Description**

Whether the body bounces while speaking

---

### physicsScale

Property \ Access: `r/w`

**Description**

Multiplier for the amount of swaying

---

### available

Method

**Description**

Whether this engine can draw characters ( true on the OpenGL ES and SDL_GPU builds of the engine )

---

### load

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `storage` | `&nbsp;` | Storage name of a model.json or a .livliv ( ZIP ) file |

**Description**

Loads a model. On failure it throws an exception and the previous model is kept

---

### clear

Method

**Description**

Discards the model

---

### clone

Method

**Return value**

A new LivLivPlayer

**Description**

Creates another LivLivPlayer with the same model. The images are shared; the pose and expression start from the initial state

---

### getFrame

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `mode` | `"frame"` | "frame" ( default ) / "whole" ( full body ) / "knee" ( above the knees ) |

**Return value**

%[left, top, width, height]

**Description**

Gets a frame in model coordinates

---

### setMatrix

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `m11` | `&nbsp;` |  |
| `m12` | `&nbsp;` |  |
| `m13` | `&nbsp;` |  |
| `m21` | `&nbsp;` |  |
| `m22` | `&nbsp;` |  |
| `m23` | `&nbsp;` |  |

**Description**

Sets the transform from model coordinates to the drawing target

x' = m11*x + m12*y + m13, y' = m21*x + m22*y + m23

---

### fit

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `left` | `&nbsp;` |  |
| `top` | `&nbsp;` |  |
| `width` | `&nbsp;` |  |
| `height` | `&nbsp;` |  |
| `mode` | `"frame"` | Same as getFrame |

**Description**

Sets a transform that fits the model into a frame. The aspect ratio is kept; the model is centered horizontally and aligned to the bottom edge

---

### setMove

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `x` | `&nbsp;` |  |
| `y` | `&nbsp;` |  |
| `scale` | `1` |  |

**Description**

Sets the offset of the standing position and the scale ( in model coordinates )

---

### progress

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `tick` | `&nbsp;` | Milliseconds. One call advances at most 1000 |

**Description**

Advances time

---

### prepare

Method

**Description**

Uploads the images to the GPU. If not called, they are uploaded on the first render

---

### restoreTextures

Method

**Description**

Uploads the images to the GPU again. Call it when their contents were lost because the draw device was switched

---

### render

Method

**Return value**

True if drawn, false if no Canvas is being drawn

**Description**

Draws to the Canvas that is currently being drawn.

Call it inside onDraw of the draw device or inside the callback of GLCompositor.capture

---

### resetPhysics

Method

**Description**

Stops the swaying of hair and other parts and returns them to the initial state

---

### setParameter

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `name` | `&nbsp;` | angleX / eyeBallX / mouthOpen, etc. ( see parameters ) |
| `value` | `&nbsp;` |  |

**Description**

Sets the base value of a parameter. Idle motion and actions are added to this value. An unknown name throws an exception

---

### getParameter

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `name` | `&nbsp;` |  |

**Description**

Gets the value set with setParameter

---

### getShownParameter

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `name` | `&nbsp;` |  |

**Description**

Gets the value actually shown, after motion has been added

---

### setTuning

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `name` | `&nbsp;` | turn nod hair hairFront hairBack hairSway hairRest blink expr mouth breath gaze fringe<br>parts partsEar partsCheek partsMass lashBounce shading bangsShadow relief fullBodyWave hairWave<br>talkCoupling eyeJelly eyeShine |
| `value` | `&nbsp;` |  |

**Return value**

True if the name is valid

**Description**

Sets how strongly motion and shading take effect. Omitting value returns to the model's default

---

### getTuning

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `name` | `&nbsp;` |  |

**Description**

Gets the strength of an effect, or void if it is not set

---

### setExpression

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `id` | `&nbsp;` | Id of the expression. void returns to the original face |
| `weight` | `1` | Strength 0 to 1 |
| `speed` | `1` | Multiplier for the speed of the change |
| `blink` | `false` | If true, changes in time with a blink |

**Return value**

True if the expression exists

**Description**

Changes the expression

---

### act

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `name` | `&nbsp;` |  |
| `strength` | `1` |  |

**Return value**

True if the action exists

**Description**

Performs an action

---

### blink

Method

**Description**

Makes the character blink

---

### setToggle

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `id` | `&nbsp;` |  |
| `on` | `&nbsp;` |  |
| `instant` | `false` | If true, changes at once instead of gradually |

**Return value**

True if the id exists

**Description**

Changes a switch. Only one switch in the same group is on at a time

---

### setLayerVisible

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `id` | `&nbsp;` |  |
| `visible` | `&nbsp;` |  |

**Description**

Shows or hides a part

---

### setMouth

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `open` | `&nbsp;` | Opening 0 to 1 |
| `form` | `0` | Shape, -1 ( puckered ) to 1 ( stretched wide ) |

**Description**

Passes the mouth opening. Call it every frame while the character is speaking

---

### lookAt

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `x` | `&nbsp;` | Horizontal, -1 to 1 |
| `y` | `&nbsp;` | Vertical, -1 to 1 ( up is positive ) |

**Description**

Keeps looking in the given direction

---

### pointer

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `x` | `&nbsp;` |  |
| `y` | `&nbsp;` |  |
| `on` | `true` |  |

**Description**

Looks at the given point ( such as the mouse position )

---

### lookAway

Method

**Description**

Ends lookAt / pointer

---

### poke

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `x` | `&nbsp;` |  |
| `y` | `&nbsp;` |  |
| `strength` | `1` |  |

**Return value**

Number of parts that swayed

**Description**

Pokes locks of hair and other parts to make them sway ( only for models with swaying locks )

---

### touch

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `phase` | `&nbsp;` | "down" / "move" / "up" / "cancel" |
| `x` | `&nbsp;` |  |
| `y` | `&nbsp;` |  |

**Return value**

True while the cheek is held

**Description**

Pushes or pulls the cheek ( only for models that support it )

---

### hitTest

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `x` | `&nbsp;` |  |
| `y` | `&nbsp;` |  |

**Description**

Gets an array of the ids of the parts at the point, from front to back

---

### getAnchor

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `name` | `&nbsp;` | "head" / "eyes" / "crown" / "body" |

**Return value**

%[x, y, angle ( degrees ), scale ( reference width )], or void if there is none

**Description**

Gets the position for attaching accessories and the like

---
