<!-- cakeunbake:generated, do not edit by hand -->

[Prev](mcard.md) | [Up](../Home.md) | [Next](menu_layout.md)

# mcseq_layout

Source: `include/mcseq_layout.h`

## Data

### struct MenuItem

```c
struct MenuItem
```

A menu item handled as eight words, so that the memory card screens can copy a template and set its label.

Behavior:

- mcseq_pageTick copies mi_msg or mi_card into mi_msgs, edits the copy and passes it to stdMenuitemmake.

### struct McseqWindow

```c
struct McseqWindow
```

View of the global window used by the memory card screens to size their clip area and boxes.

Behavior:

- Overlays window and only reads it.

### struct McseqFrontDef

```c
struct McseqFrontDef
```

View of the current front end state used to push and pop the memory card page.

Behavior:

- Overlays front. Only numpages is used: it is the slot for frontPageSet and is decremented when the window closes.

Note: The names nextpage_idx and nextpage are exchanged with respect to the offsets of FrontDef.

### struct McseqPageDef

```c
struct McseqPageDef
```

Page definition of the memory card screen, laid over the front end's PageDef.

Behavior:

- The single instance mcseq_page is pushed by mcseqLoad and mcseqSave.

Note: The member draw sits where PageDef has init, so it runs before the page boxes are drawn.

### struct McZoomBox

```c
struct McZoomBox
```

View of an animated zoom box as used to lay out the memory card dialog.

Behavior:

- Entry 0 of zoomboxes, the same memory as ZoomboxState. mcseqWindowSet places it and mcseq_pageTick enlarges it for long lists or messages.

## Functions

None.

---

## Related

- Uses: none
- Used By: [mcseq](../src/front/mcseq.md)
- Related Blobs: none
