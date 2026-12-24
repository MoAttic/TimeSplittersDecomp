<!-- cakeunbake:generated, do not edit by hand -->

[Prev](menus.md) | [Up](../../Home.md) | [Next](zoombox.md)

# textbox

Source: `src/front/textbox.c`

## Data

None.

## Functions

### stringeditDraw

```c
void stringeditDraw(int idx, void *page, int active);
```

Renders the on screen keyboard together with the name or text being typed.

Behavior:

- Selects box `idx` and draws the key grid with the current key highlighted by `flashalpha`, the typed text with a blinking cursor, and a help line. A single row box shows the text inside the frame. A multi row box adds a second frame with its title below. An unfocused box is dimmed. The previous font is restored.

Invariants:

- `guiFlashAlpha` SHOULD run each frame so the key highlight pulses.

Parameters:

- `idx`: Text box slot, 0 to 3, set up by `stringeditStart`.
- `page`: Not read.
- `active`: Non zero when the box has the focus.

### stringeditTick

```c
void stringeditTick(int idx);
```

Turns a frame of controller input into edits of the typed text.

Behavior:

- Selects box `idx`. Direction bits in `front` move around the key grid with wrapping. Cross presses the key: it types a character, deletes, adds a space, toggles capitals or confirms. Square deletes and Triangle cancels. Confirm trims trailing spaces and sets `gridx`, or `gridy` when nothing is left. Cancel sets `gridy`. Sounds 140 to 143 give feedback.

Invariants:

- `front` MUST point at the input state of the same player.

Parameters:

- `idx`: Text box slot and player whose buttons are read, 0 to 3.

Note: Text wider than `pixelWidth` wraps at the last space, or mid word when the line has none. A character that needs more than `rows` lines, or more than `maxlen`, is removed again.

### stringeditStart

```c
void stringeditStart(int idx, unsigned char *buf, int maxlen, int mode, int pixelWidth, int x, int y);
```

Opens a text box on an existing string so the player can edit it.

Behavior:

- Fills box `idx`: it binds the buffer, measures its length, clears the confirm and cancel flags, puts the cursor on the first capital letter and removes any title. The frame is 280 by 92 pixels, or 79 tall from 3 rows up.

Parameters:

- `idx`: Text box slot, 0 to 3.
- `buf`: NUL terminated text to edit in place. It MUST stay valid while the box is used and hold `maxlen` + 1 bytes.
- `maxlen`: Most characters the text may hold, without the terminator.
- `mode`: Most lines the text may wrap to.
- `pixelWidth`: Widest a line may be, in pixels.
- `x`: Left edge relative to the window, or 0 to center the box.
- `y`: Top edge relative to the window, or 0 to center the box.

### stringeditSet

```c
void stringeditSet(int idx);
```

Chooses which player's text box the editing code works on.

Behavior:

- Points `textbox` at `tbinfo[idx]`.

Parameters:

- `idx`: Text box slot, 0 to 3. It is not range checked.

---

## Related

- Uses: [include/textbox](../../include/textbox.md), [textbox_layout](../../include/textbox_layout.md)
- Used By: none
- Related Blobs: none
