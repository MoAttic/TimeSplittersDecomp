<!-- cakeunbake:generated, do not edit by hand -->

[Prev](chr_layout.md) | [Up](../Home.md) | [Next](decal_layout.md)

# credits_layout

Source: `include/credits_layout.h`

## Data

### struct CreditST

```c
struct CreditST
```

Texture coordinate quadword of one tunnel vertex.

Behavior:

- Stored in TunnelData and sent to the vector unit by reference. creditsSetQuad sets q and w; creditsSetST rewrites s and t every tick to scroll the layers.

### struct TunnelData

```c
struct TunnelData (typedef __attribute__)
```

One slice of the scrolling credits tunnel: vertices, texture coordinates and colours for 3 layers of 12 quads.

Behavior:

- creditsReset allocates and zeroes an array of 40 slices. creditsRestartTunnel links them and builds their geometry; creditsBgTick recycles the slice behind the camera to the head of the list. The draw code references xyzw, st and col directly from the DMA list, so the array MUST stay valid until that list is consumed. creditsEnd only drops currenttunneldata. The slice is quadword aligned for DMA, which rounds it to 5200 bytes.

Invariants:

- The list starting at tunnelDataHead is ordered from the farthest section to the nearest.

### struct CreditsTextEntry

```c
struct CreditsTextEntry
```

One entry of the US 1.1 credits script: a text line, a vertical gap, a page break or the end marker.

Behavior:

- The creditsText table of the US 1.1 build is static data of this type. The text tick and draw functions only read it. Entries up to a page break form one page.

### struct TunnelPoint

```c
struct TunnelPoint
```

Control point of the credits tunnel path: centre offset, ring radius and one colour per layer.

Behavior:

- The static table tunnel holds 54 points whose colours creditsBgReset randomises. getCreditTunnelSection writes an interpolated point, with halved colours, into a caller-owned instance.

### struct Window

```c
struct Window
```

Screen window record used by the credits to set its clip rectangle and centre its pages.

Behavior:

- The window module owns and updates the single global instance; the credits code only reads it. The layout MUST match the window module's definition.

### struct LocalizedCreditsTextEntry

```c
struct LocalizedCreditsTextEntry
```

One entry of the localised credits script, naming its line by language string index.

Behavior:

- The creditsText table of the US 2.0 and EU builds is static data of this type, read by the text tick and draw functions. Entries up to a page break form one page.

## Functions

None.

---

## Related

- Uses: [dmatag](dmatag.md), [texbuf](texbuf.md)
- Used By: [cam_layout](cam_layout.md), [front_mpg_layout](front_mpg_layout.md), [ingame_layout](ingame_layout.md), [loading_layout](loading_layout.md), [lv_layout](lv_layout.md), [menu_layout](menu_layout.md), [mm_menus_layout](mm_menus_layout.md), [pad_layout](pad_layout.md), [credits](../src/fx/credits.md)
- Related Blobs: none
