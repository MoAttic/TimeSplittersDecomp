<!-- cakeunbake:generated, do not edit by hand -->

[Prev](text_layout.md) | [Up](../Home.md) | [Next](textbox_layout.md)

# textbox

Source: `include/textbox.h`

## Data

### struct StringEdit

```c
struct StringEdit
```

State of one on-screen keyboard: placement, key cursor, the buffer being edited and the result.

Behavior:

- Four instances in tbinfo, one per player, selected by stringeditSet. stringeditStart initialises one, stringeditTick edits it and stringeditDraw shows it. The caller owns buf.

Invariants:

- buf MUST have room for maxlen characters and a terminator.

## Functions

None.

---

## Related

- Uses: [textbox_layout](textbox_layout.md)
- Used By: [src/front/textbox](../src/front/textbox.md)
- Related Blobs: none
