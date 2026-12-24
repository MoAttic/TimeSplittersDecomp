<!-- cakeunbake:generated, do not edit by hand -->

[Prev](text.md) | [Up](../Home.md) | [Next](textbox.md)

# text_layout

Source: `include/text_layout.h`

## Data

### struct TexInfo

```c
struct TexInfo
```

View of a preload entry exposing a texture number.

Behavior:

- Not used by any code in src; the text code reads the loaded word of Preload directly.

### struct TextTexBufEntry

```c
struct TextTexBufEntry
```

One 40-byte texture buffer slot, of which the text code reads the dimensions.

Behavior:

- Used for inline button icons selected by the ^ control code; owned by the display system.

### struct TextTexBuf

```c
struct TextTexBuf
```

View of the current texture buffer that exposes its slot table.

Behavior:

- Cast from thistexbuf while text is measured or printed; read only.

### struct textFont

```c
struct textFont
```

One font of the text system: glyph table, kerning data, line metrics and texture.

Behavior:

- The static fonts table holds five. textRestart fills in texnum from the preloaded textures, textSelect points curfont at one, and textReset converts glyph rectangles in place once.

## Functions

None.

---

## Related

- Uses: none
- Used By: [loading_layout](loading_layout.md), [include/text](text.md), [src/text/text](../src/text/text.md)
- Related Blobs: none
