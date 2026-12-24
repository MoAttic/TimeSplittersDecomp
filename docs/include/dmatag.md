<!-- cakeunbake:generated, do not edit by hand -->

[Prev](dl_layout.md) | [Up](../Home.md) | [Next](dp_bit_layout.md)

# dmatag

Source: `include/dmatag.h`

## Data

### struct DmaTag

```c
struct DmaTag
```

Pointer hazard: Nothing checks the cursor against the end of the list. dlPushDmaTag keeps only one saved cursor, so redirections MUST NOT be nested.

One 16 byte source chain DMA tag of the graphics display list, with the address held as an integer.

Behavior:

- Tags are written in place at the global gfxtag cursor, which is advanced by one tag per packet. The list memory is not owned by the tag. Packet data named by next is typically memdbAlloc scratch or a prebuilt static packet and MUST stay valid until the DMA has consumed it.

### struct DmaTagPtr

```c
struct DmaTagPtr
```

The 16 byte DMA tag with its address field typed as a pointer, for code that stores packet pointers directly.

Behavior:

- Same layout as DmaTag and written at the same gfxtag cursor, mainly by the particle code. The tag only borrows the packet it points to, which MUST stay valid until the DMA has consumed it.

## Functions

None.

---

## Related

- Uses: none
- Used By: [bg_layout](bg_layout.md), [blastring_layout](blastring_layout.md), [boss_layout](boss_layout.md), [credits_layout](credits_layout.md), [decal_layout](decal_layout.md), [dl_layout](dl_layout.md), [enemy_layout](enemy_layout.md), [front_mpg_layout](front_mpg_layout.md), [frontfx_layout](frontfx_layout.md), [lv_layout](lv_layout.md), [move_layout](move_layout.md), [ob_layout](ob_layout.md), [particle_layout](particle_layout.md), [prop_layout](prop_layout.md), [specialfx_layout](specialfx_layout.md), [starfield_layout](starfield_layout.md)
- Related Blobs: none
