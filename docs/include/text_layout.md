<!-- cakeunbake:generated, do not edit by hand -->

[Prev](text.md) | [Up](../Home.md) | [Next](textbox.md)

# text_layout

Source: `include/text_layout.h`

## Data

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

- Uses: [em_layout](em_layout.md)
- Used By: [loading_layout](loading_layout.md), [mm_dialogs_layout](mm_dialogs_layout.md), [include/text](text.md), [textbox_layout](textbox_layout.md), [src/text/text](../src/text/text.md)
- Related Blobs: none
