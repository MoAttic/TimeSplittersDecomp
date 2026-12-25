<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../sound/streamrpc.md) | [Up](../../Home.md) | [Next](grids.md)

# fonts

Source: `src/text/fonts.c`

## Data

### struct FontGlyph

```c
struct FontGlyph
```

One glyph of a font table, in the layout textReset, textPrint and textSize read.

Behavior:

- The table starts at the space character. textReset turns the right and bottom texel into width and height in place the first time it runs.

Invariants:

- The record is 10 bytes.

## Functions

None.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
