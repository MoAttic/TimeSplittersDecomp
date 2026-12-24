<!-- cakeunbake:generated, do not edit by hand -->

[Prev](image_layout.md) | [Up](../Home.md) | [Next](impure_layout.md)

# imageproc_layout

Source: `include/imageproc_layout.h`

## Data

### struct ImageRect

```c
struct ImageRect
```

Original bug: ipFishEye centres its vertical warp on cy (half the height) and ignores y1, so the effect is misplaced in a window whose top edge is not 0.

The active screen window as the full screen effects read it: pixel bounds, width and half sizes.

Behavior:

- The type imageproc.h gives the global window, which window.c defines and fills (windowRestart, windowSet). Screen effects only read it. Several member names do not match what window.c stores in them.

## Functions

None.

---

## Related

- Uses: [dmatag](dmatag.md)
- Used By: [imageproc](../src/fx/imageproc.md)
- Related Blobs: none
