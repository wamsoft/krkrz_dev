# LottiePlayer

Player for Lottie animations (Bodymovin JSON, or dotLottie bundled in a zip)

It has no clock of its own. Pass the elapsed time to progress() every frame, and draw with render() when it returns true.

## Members

### Constructors

- [LottiePlayer](#lottieplayer)

### Properties

- [width](#width)
- [height](#height)
- [origWidth](#origwidth)
- [origHeight](#origheight)
- [current](#current)
- [frame](#frame)
- [loop](#loop)
- [subframe](#subframe)
- [playing](#playing)
- [fps](#fps)
- [totalFrame](#totalframe)
- [duration](#duration)
- [markers](#markers)
- [animations](#animations)
- [animation](#animation)
- [segmentBegin](#segmentbegin)
- [segmentEnd](#segmentend)

### Methods

- [open](#open)
- [close](#close)
- [setSize](#setsize)
- [play](#play)
- [stop](#stop)
- [progress](#progress)
- [setSegment](#setsegment)
- [clearSegment](#clearsegment)
- [setMarker](#setmarker)
- [render](#render)

---

### LottiePlayer

Constructor

**Description**

Constructor

---

### width

Property \ Access: `r/w`

**Description**

Width to draw at

---

### height

Property \ Access: `r/w`

**Description**

Height to draw at

---

### origWidth

Property \ Access: `r`

**Description**

Width of the source animation

---

### origHeight

Property \ Access: `r`

**Description**

Height of the source animation

---

### current

Property \ Access: `r/w`

**Description**

Current position (milliseconds)

---

### frame

Property \ Access: `r/w`

**Description**

Current position (frames)

---

### loop

Property \ Access: `r/w`

**Description**

Whether to loop

---

### subframe

Property \ Access: `r/w`

**Description**

If true, positions between frames are interpolated. The default is false (whole frames at the fps of the source).

---

### playing

Property \ Access: `r`

**Description**

Whether it is playing. Becomes false when the end is reached without looping.

---

### fps

Property \ Access: `r`

**Description**

fps of the source animation

---

### totalFrame

Property \ Access: `r`

**Description**

Total number of frames

---

### duration

Property \ Access: `r`

**Description**

Length (milliseconds)

---

### markers

Property \ Access: `r`

**Description**

List of markers [ %[ name, begin, end ], ... ]

---

### animations

Property \ Access: `r`

**Description**

Array of the ids of the animations in the dotLottie file. Empty for plain JSON.

---

### animation

Property \ Access: `r`

**Description**

Id of the loaded animation. An empty string for plain JSON.

---

### segmentBegin

Property \ Access: `r`

**Description**

First frame of the segment

---

### segmentEnd

Property \ Access: `r`

**Description**

Last frame of the segment

---

### open

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `filename` | `&nbsp;` | File name (Kirikiri storage name).<br>A dotLottie file is read together with the images and fonts inside it. External images and fonts referenced by a plain JSON file<br>are looked up by the path relative to the JSON file, and then by file name alone in the search paths.<br>PNG, JPEG and SVG images can be used. Images that cannot be read are not shown, and are reported in the log.<br>Fonts are kept until the plugin is unloaded (the same font is reused). |
| `animation` | `void` | Id of the animation in the dotLottie file. If omitted, the default one is used (or the first one if there is no default). |

**Return value**

true on success. false if the format cannot be read or the specified id does not exist.

**Description**

Loads an animation. Anything already loaded is closed.

---

### close

Method

**Description**

Closes the animation

---

### setSize

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `width` | `&nbsp;` |  |
| `height` | `&nbsp;` |  |

**Description**

Sets the size to draw at. The animation is stretched to this size without keeping the aspect ratio.

Right after loading, it is the original size (origWidth, origHeight).

---

### play

Method

**Description**

Starts playback. If the position is at the end, it goes back to the start of the segment.

---

### stop

Method

**Description**

Stops playback. The position is kept.

---

### progress

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `ms` | `&nbsp;` | Elapsed time in milliseconds. |

**Return value**

true if the picture has changed (render() is needed).

**Description**

Advances the time

---

### setSegment

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `begin` | `&nbsp;` |  |
| `end` | `&nbsp;` |  |

**Description**

Sets the segment to play (in frames)

---

### clearSegment

Method

**Description**

Resets the segment to the whole animation

---

### setMarker

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `name` | `&nbsp;` |  |

**Return value**

false if the marker does not exist.

**Description**

Sets the segment to play by marker name. A marker of length 0 means from that point to the end.

---

### render

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `layer` | `&nbsp;` | Layer to draw to. |
| `left` | `0` | Position to draw at. |
| `top` | `0` | Position to draw at. |

**Description**

Draws to a layer. The drawn area is overwritten, including its transparent parts.

The size of the layer is not changed, so call setImageSize beforehand.

---
