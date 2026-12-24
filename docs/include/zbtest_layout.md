<!-- cakeunbake:generated, do not edit by hand -->

[Prev](wsetup_layout.md) | [Up](../Home.md) | [Next](zoombox_layout.md)

# zbtest_layout

Source: `include/zbtest_layout.h`

## Data

### struct TorchProp

```c
struct TorchProp
```

Pointer hazard: Nothing in the sources or listed assembly assigns torchprop, so torchGfx would dereference null; no caller of zbtestDrawTorch was found to queue a torch.

View of the shared torch prop whose instance is repositioned and drawn once per queued torch.

Behavior:

- torchprop is only read by torchGfx on US 1.1.

### struct ZBPoint

```c
struct ZBPoint
```

One depth test sample of a glow: the screen depth buffer position to read, the expected depth and its weight.

Behavior:

- zbval holds three rotating buffers of groups of nine samples, allocated at level reset. They are added one frame, filled from the copied depth buffer later and read when visibility is queried.

Invariants:

- player is -1 in unused samples.

### struct Glow

```c
struct Glow
```

One queued screen space glow sprite for the current frame.

Behavior:

- Appended by zbtestDrawGlow to the static glows array (at most 60), drawn by zbtestGfx for the matching player and dropped when the draw pointer advances.

### struct FlareFx

```c
struct FlareFx
```

One queued lens flare for the current frame.

Behavior:

- Appended by zbtestDrawFlareFx to the static flares array (at most 12) and drawn by zbtestGfx through flareGfx.

### struct Torch

```c
struct Torch
```

One queued torch given by two world points.

Behavior:

- Appended by zbtestDrawTorch to torches and drawn by zbtestGfx. The capacity is 40 on US 1.1 and 0 elsewhere; on the other builds the array storage holds the depth copy packets instead.

### struct ImagePacket

```c
struct ImagePacket
```

Pointer hazard: The buffer is read by DMA after FlushCache, so it MUST NOT be reused before the transfer ends.

DMA packet that makes the GS send a frame or depth buffer rectangle back to memory.

Behavior:

- Built by sjeStoreImage in one of two 112 byte buffers that zbtestCopyZB alternates, then sent over the VIF1 channel.

### struct FlareData

```c
struct FlareData
```

Static description of one lens flare type as a chain of up to ten textured sprites.

Behavior:

- The flaredata table has three types; flareGfx reads it.

Invariants:

- count MUST NOT exceed 10.

### struct GlowTexInfo

```c
struct GlowTexInfo
```

View of a texture table entry giving the size of the glow texture.

Behavior:

- Entry of the current texture buffer, selected by the glow texture number; read only.

### struct GlowTexBuffer

```c
struct GlowTexBuffer
```

View of the current texture buffer exposing its table of texture entries.

Behavior:

- Reached through thistexbuf, owned by the texture system.

## Functions

None.

---

## Related

- Uses: none
- Used By: [zbtest](../src/fx/zbtest.md)
- Related Blobs: none
