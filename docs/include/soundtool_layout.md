<!-- cakeunbake:generated, do not edit by hand -->

[Prev](soundtool.md) | [Up](../Home.md) | [Next](special_layout.md)

# soundtool_layout

Source: `include/soundtool_layout.h`

## Data

### struct SoundtoolFrontState

```c
struct SoundtoolFrontState
```

The sound tool's view of the current front end state: navigation bits, repeat amount and page depth.

Behavior:

- Overlays the FrontDef that the front pointer selects; owned by the front end. soundtoolStart and the page ticks reset and change it.

### struct SoundtoolMenu

```c
struct SoundtoolMenu
```

Header of a sound tool menu: item count and layout origin, followed in memory by the items.

Behavior:

- Static data (main_menu, soundselect_menu) read by menutick and by the shared stdMenumake; the items follow at byte 16.

### struct SoundtoolMenuItem

```c
struct SoundtoolMenuItem
```

One sound tool menu item: label, position, focus id, behaviour flags, linked data and navigation neighbours.

Behavior:

- Static arrays following a SoundtoolMenu. The page ticks rewrite the text pointers that show sound names and numbers.

Invariants:

- id 0x8000 marks a back item.

### struct SoundtoolFrontBox

```c
struct SoundtoolFrontBox
```

A laid out clickable box of a sound tool page: screen rectangle, id and draw callback.

Behavior:

- Rebuilt each frame by stdMenumake and makebox inside the front end box storage; only valid until the page's next tick.

### struct SoundtoolPageInfo

```c
struct SoundtoolPageInfo
```

One open sound tool page: its definition, focused box and the boxes built this frame.

Behavior:

- Overlays an entry of the front end page stack, which owns it; page tick and draw callbacks receive it.

### struct SoundtoolPageDef

```c
struct SoundtoolPageDef
```

Static definition of a sound tool page: callbacks and the item focused when it opens.

Behavior:

- Passed to frontPageSet and read by the front end as its PageDef; static data.

Note: The front end calls the member at offset 4 before drawing boxes and the one at offset 12 after them.

### struct DispVal

```c
struct DispVal
```

Value label list of a sound tool variable, laid out as two value and string index pairs.

Behavior:

- Static data referenced by SoundtoolGvVal disp and read by the shared menu drawing code as an array of choices ending with a zero label.

Note: The field names do not describe a range; see the field lines.

### struct SoundtoolGvVal

```c
struct SoundtoolGvVal
```

An editable value of the sound tool menu, such as the volume.

Behavior:

- Static instance gv_volume. mainPageTick loads it from the current sound, the menu code adjusts it and the result is written back to the sound.

### struct SoundtoolZoomBox

```c
struct SoundtoolZoomBox
```

The sound tool's view of an animated zoom box used by its message popup.

Behavior:

- Overlays the zoomboxes array of the front end (ZoomboxState); startMessage sets entry 0 through zoomboxInit and messagePageDraw reads it.

Note: The first five names do not match the underlying fields.

### struct StWindow

```c
struct StWindow
```

View of the active screen window used to place sound tool drawing.

Behavior:

- Overlays the static window record maintained by the window module; read only.

### struct SndToolState

```c
struct SndToolState
```

The sound tool's current selection: sound number and its envelope values.

Behavior:

- Static instance snd, set by setcursound and soundtoolStart.

## Functions

None.

---

## Related

- Uses: none
- Used By: [include/soundtool](soundtool.md), [src/sound/soundtool](../src/sound/soundtool.md)
- Related Blobs: none
