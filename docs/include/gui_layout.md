<!-- cakeunbake:generated, do not edit by hand -->

[Prev](graphdev.md) | [Up](../Home.md) | [Next](gun_layout.md)

# gui_layout

Source: `include/gui_layout.h`

## Data

### struct Font

```c
struct Font
```

GUI-side view of the current text font, used only to reach the line height at byte offset 12.

Behavior:

- The curfont global is declared with this type by gui_globals.h, while text.c defines the object it points to as an entry of its fonts table (textFont) and switches it with textSelect. Nothing allocates or frees a record through this type.

Note: The first three member names do not match the textFont record actually pointed to, which holds pointers to the glyph entries, extra data and grid there.

### struct GuiTexBuf

```c
struct GuiTexBuf
```

View of the current texture buffer that reaches the table of texture sizes.

Behavior:

- gui.c casts thistexbuf to this type to look up image width and height. The buffer and its table are owned by the texture system; this view only reads them.

### struct GuiWindow

```c
struct GuiWindow
```

GUI-side view of the current view rectangle that menus and HUD code lay themselves out in.

Behavior:

- gui_globals.h declares the window global with this type; gui.c reads only the horizontal centre through it. Other modules view the same object through their own window structs with the same word layout.

Note: The horizontal centre is named cx here; the other views of the same window call it xc.

## Functions

None.

---

## Related

- Uses: none
- Used By: [front_mpg_layout](front_mpg_layout.md), [hud_layout](hud_layout.md), [ingame_layout](ingame_layout.md)
- Related Blobs: none
