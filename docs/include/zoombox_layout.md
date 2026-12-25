<!-- cakeunbake:generated, do not edit by hand -->

[Prev](zbtest_layout.md) | [Up](../Home.md) | [Next](../src/anim/anim.md)

# zoombox_layout

Source: `include/zoombox_layout.h`

## Data

### struct Rect

```c
struct Rect
```

A screen rectangle given by its two corners.

Behavior:

- Passed to zoomboxInit and zoomboxSet, which copy it into the box state.

### struct ZoomboxState

```c
struct ZoomboxState
```

One animated menu frame that grows from its centre to a target rectangle.

Behavior:

- Four instances in zoomboxes. zoomboxInit starts the growth, zoomboxTick advances it, zoomboxSet places it at once and zoomboxGfx draws it.

## Functions

None.

---

## Related

- Uses: [preload_layout](preload_layout.md)
- Used By: [front_mpg_layout](front_mpg_layout.md), [mm_menus_layout](mm_menus_layout.md), [soundtool_layout](soundtool_layout.md), [zoombox](../src/front/zoombox.md)
- Related Blobs: none
