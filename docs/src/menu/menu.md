<!-- cakeunbake:generated, do not edit by hand -->

[Prev](ingame.md) | [Up](../../Home.md) | [Next](../move/move.md)

# menu

Source: `src/menu/menu.c`

## Data

None.

## Functions

### toggledebug

```c
void toggledebug(void);
```

Swaps the active menu stack with the saved debug stack.

### focusnext

```c
void focusnext(void);
```

Moves the focus to the next focusable item, wrapping around.

### focusprev

```c
void focusprev(void);
```

Moves the focus to the previous focusable item, wrapping around.

### istext

```c
int istext(unsigned int ptr);
```

Tells whether a pointer value points at text data rather than at a function.

Parameters:

- `ptr`: Pointer value to test.

Returns: 1 when the value lies above the text and data split marker, else 0.

Note: Menu item labels can be either a string or a function that returns one, and this test tells them apart by address.

### gettextfromfunction

```c
void *gettextfromfunction(void *(*fn)(MenuMenuItem *), MenuMenuItem *it);
```

Calls a label function of a menu item.

Parameters:

- `fn`: Label function.
- `it`: Item to pass to it.

Returns: The text the function returns.

### menuitemCalcSize

```c
void menuitemCalcSize(MenuMenuItem *it, int *sz);
```

Measures the size of a menu item from its text.

Parameters:

- `it`: Item to measure.
- `sz`: Receives the width and height in pixels.

### menuitemCalcPos

```c
int menuitemCalcPos(int align, int x, int sz, int r1, int r2);
```

Computes one coordinate of an item from its alignment.

Parameters:

- `align`: Alignment mode.
- `x`: Anchor coordinate.
- `sz`: Item size along this axis.
- `r1`: Start of the reference range.
- `r2`: End of the reference range.

Returns: Position along this axis.

### menuitemInit

```c
void menuitemInit(MenuMenuItem *it);
```

Measures an item and places it relative to its reference item.

Parameters:

- `it`: Item to place.

### menuStart

```c
void menuStart(Menu *m);
```

Pushes a menu on the stack, lays out its items and focuses the first one.

Parameters:

- `m`: Menu to open.

### menuEnd

```c
void menuEnd(void);
```

Pops the top menu, and closes the debug menu when the stack is empty.

### menuTick

```c
void menuTick(void);
```

Reads the controller each frame and moves the focus or runs the focused item.

### menuitemGfx

```c
void menuitemGfx(MenuMenuItem *it);
```

Draws one menu item, highlighted when focused.

Parameters:

- `it`: Item to draw.

### menuGfx

```c
void menuGfx(void);
```

Draws the active menu and its crosshair.

### menuDefMsgWaitFunc

```c
void menuDefMsgWaitFunc(void);
```

Default message ticker that ends the message on a button press.

### menuStartMessage

```c
void menuStartMessage(char *msg, void (*tick)(void));
```

Shows a message box and clears the pressed buttons.

Parameters:

- `msg`: Message text.
- `tick`: Ticker run every frame while the message is shown, or null.

Note: Ignored when a message is already shown.

### menuEndMessage

```c
void menuEndMessage(void);
```

Closes the current message box.

### menuTextBoxGfx

```c
void menuTextBoxGfx(void);
```

Draws the message box text on a centered panel.

---

## Related

- Uses: [menu_layout](../../include/menu_layout.md), [include/text](../../include/text.md)
- Used By: none
- Related Blobs: none
