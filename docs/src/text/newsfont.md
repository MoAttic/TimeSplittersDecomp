<!-- cakeunbake:generated, do not edit by hand -->

[Prev](itckabelfont.md) | [Up](../../Home.md) | [Next](squarefont.md)

# newsfont

Source: `src/text/newsfont.c`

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
