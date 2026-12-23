<!-- cakeunbake:generated, do not edit by hand -->

[Prev](menus.md) | [Up](../../Home.md) | [Next](zoombox.md)

# textbox

Source: `src/front/textbox.c`

## Data

### struct StringEdit

```c
struct StringEdit
```

No docblock yet.

### struct Window

```c
struct Window
```

No docblock yet.

## Functions

### stringeditDraw

```c
void stringeditDraw(int idx, void *page, int active);
```

Draws the on screen keyboard and the text being edited.

Parameters:

- `idx`: Text box index.
- `page`: Page the keyboard is on.
- `active`: Non zero when the box has the focus.

### stringeditTick

```c
void stringeditTick(int idx);
```

Processes controller input for the on screen keyboard.

Parameters:

- `idx`: Text box index.

### stringeditStart

```c
void stringeditStart(int idx, unsigned char *buf, int maxlen, int mode, int unk20, int x, int y);
```

Starts editing a text buffer.

Parameters:

- `idx`: Text box index.
- `buf`: Buffer to edit.
- `maxlen`: Maximum length of the text.
- `mode`: Edit mode.
- `unk20`: Extra mode value.
- `x`: Left edge of the box.
- `y`: Top edge of the box.

### stringeditSet

```c
void stringeditSet(int idx);
```

Selects the text box that later calls act on.

Parameters:

- `idx`: Text box index.

---

## Related

- Uses: [textbox_layout](../../include/textbox_layout.md)
- Used By: none
- Related Blobs: none
