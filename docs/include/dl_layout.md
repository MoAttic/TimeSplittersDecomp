<!-- cakeunbake:generated, do not edit by hand -->

[Prev](decal_layout.md) | [Up](../Home.md) | [Next](dmatag.md)

# dl_layout

Source: `include/dl_layout.h`

## Data

### struct ClipTagVif

```c
struct ClipTagVif
```

One prebuilt 48-byte clip-state packet of the display list.

Behavior:

- The two entries of cliptagvifpackets are linked into the list by dlSetClipTag, which takes the entry index; the data is referenced in place, so it MUST stay valid until the list is sent.

### struct BlendVif

```c
struct BlendVif
```

One prebuilt 80-byte packet that sets a GS blend mode.

Behavior:

- The dlSetBlendVif table holds three. Outside US 1.1, dlSetBlend links the entry for modes 0 to 2 into the display list by reference instead of building a packet.

### struct DlGsFrame

```c
struct DlGsFrame
```

The 64-bit GS FRAME register value split so that the frame buffer write mask can be replaced.

Behavior:

- dlSetFBMSK copies the current draw buffer's value from the display setup, changes FBMSK and sends the copy in a new packet; the source is not modified.

## Functions

None.

---

## Related

- Uses: [dmatag](dmatag.md), [texbuf](texbuf.md)
- Used By: [dl](../src/em/dl.md)
- Related Blobs: none
