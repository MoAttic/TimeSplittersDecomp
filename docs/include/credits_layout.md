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
struct TunnelData
```

One slice of the scrolling credits tunnel: vertices, texture coordinates and colours for 3 layers of 12 quads.

Behavior:

- creditsReset allocates and zeroes an array of 40 slices. creditsRestartTunnel links them and builds their geometry; creditsBgTick recycles the slice behind the camera to the head of the list. The draw code references xyzw, st and col directly from the DMA list, so the array MUST stay valid until that list is consumed. creditsEnd only drops currenttunneldata.

Invariants:

- The list starting at tunnelDataHead is ordered from the farthest section to the nearest.

### struct CreditsTextEntry

```c
struct CreditsTextEntry
```

One entry of the US 1.1 credits script: a text line, a vertical gap, a page break or the end marker.

Behavior:

- The creditsText table is static data declared with this type in the US 1.1 build, whose id is a string pointer. The text tick and draw functions only read it. Entries up to a page break form one page.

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

### struct CreditsPreloadTex

```c
struct CreditsPreloadTex
```

View of a preload queue entry that exposes the texture number assigned to a queued credits texture.

Behavior:

- creditsBgReset obtains the entry with preloadGetTexName and reads texnum. The preload module owns the entry. The offset matches the loaded word of Preload, which the texture loader writes.

Invariants:

- The three tunnel textures MUST have been queued by creditsPreload first, since the lookup result is not checked.

### struct LocalizedCreditsTextEntry

```c
struct LocalizedCreditsTextEntry
```

One entry of the localised credits script, naming its line by language string index.

Behavior:

- The creditsText table of the US 2.0 and EU builds is static data of this type, read by the text tick and draw functions. Entries up to a page break form one page.

### struct CreditTag

```c
struct CreditTag
```

DMA source-chain tag written by the credits tunnel renderer to reference a block of data.

Behavior:

- creditRef fills the tag at gfxtag and advances the pointer. The referenced data is not copied and MUST stay unchanged until the DMA list has been sent.

### struct CreditTexture

```c
struct CreditTexture
```

One 40-byte slot of the texture buffer, of which the credits use only the kick packet pointer.

Behavior:

- Indexed by texture number from the current frame's buffer. The buffer is owned by the display system.

### struct CreditBuffer

```c
struct CreditBuffer
```

View of the current texture buffer that exposes its table of texture slots.

Behavior:

- Reached through thistexbuf while the tunnel is drawn. The credits neither allocate nor free it.

## Functions

None.

---

## Related

- Uses: none
- Used By: [cam_layout](cam_layout.md), [front_mpg_layout](front_mpg_layout.md), [ingame_layout](ingame_layout.md), [loading_layout](loading_layout.md), [lv_layout](lv_layout.md), [menu_layout](menu_layout.md), [mm_menus_layout](mm_menus_layout.md), [credits](../src/fx/credits.md)
- Related Blobs: none
