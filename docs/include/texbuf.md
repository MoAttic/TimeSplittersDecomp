<!-- cakeunbake:generated, do not edit by hand -->

[Prev](stats_layout.md) | [Up](../Home.md) | [Next](text.md)

# texbuf

Source: `include/texbuf.h`

## Data

### struct TexBufEntry

```c
struct TexBufEntry
```

One loaded texture record of a texture buffer: the EmImage record with its draw packet named for drawing code.

Behavior:

- Elements of TexBuf::entries, the 40-byte records that emLoadTexture fills. Drawing code chains kick into the display list to bind the texture and reads no other member through this type.

### struct TexBuf

```c
struct TexBuf
```

The first two words of a TexCache, which reach its packet memory and texture records.

Behavior:

- thistexbuf points at it in the display list and prop code; the texture system creates and owns the buffer and records.

## Functions

None.

---

## Related

- Uses: none
- Used By: [credits_layout](credits_layout.md), [dl_layout](dl_layout.md), [particle_layout](particle_layout.md), [prop_layout](prop_layout.md), [specialfx_layout](specialfx_layout.md)
- Related Blobs: none
