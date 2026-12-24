<!-- cakeunbake:generated, do not edit by hand -->

[Prev](textbox.md) | [Up](../Home.md) | [Next](thread.md)

# textbox_layout

Source: `include/textbox_layout.h`

## Data

### struct TextboxFrontState

```c
struct TextboxFrontState
```

View of the current front end state exposing its input flags to the on-screen keyboard.

Behavior:

- The front pointer is declared with this type for textbox.c; stringeditTick only reads it.

### struct EditFont

```c
struct EditFont
```

View of the current font giving its height for text layout.

Behavior:

- Reached through curfont and only read.

### struct textboxWindow2

```c
struct textboxWindow2
```

View of the global window used to position the on-screen keyboard.

Behavior:

- Overlays window and only reads it.

## Functions

None.

---

## Related

- Uses: none
- Used By: [include/textbox](textbox.md), [src/front/textbox](../src/front/textbox.md)
- Related Blobs: none
