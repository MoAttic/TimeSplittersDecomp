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

Swaps between the game menu state and the debug menu state.

Behavior:

- Exchanges both 10 entry menu stacks, their depths and the current menu, and flips debugmode.

### focusnext

```c
void focusnext(void);
```

Moves the focus to the next focusable item of the current menu.

Behavior:

- Picks the next item with flag bit 1, wrapping to the first. Sets no focus when there is none. curmenu MUST be set.

### focusprev

```c
void focusprev(void);
```

Moves the focus to the previous focusable item of the current menu.

Behavior:

- Picks the previous item with flag bit 1, wrapping to the last. Sets no focus when there is none. curmenu MUST be set.

### istext

```c
int istext(unsigned int ptr);
```

Tells whether a menu label value is text rather than a label function.

Behavior:

- Compares the address with textDataSplit. No side effects.

Parameters:

- `ptr`: Label value of a menu item.

Returns: 1 when it lies above the split between code and data, else 0.

### gettextfromfunction

```c
void *gettextfromfunction(void *(*fn)(MenuMenuItem *), MenuMenuItem *it);
```

Gets the label of a menu item from its label function.

Behavior:

- Calls fn with the item.

Parameters:

- `fn`: Label function.
- `it`: Item passed to it.

Returns: Whatever the function returns.

### menuitemCalcSize

```c
void menuitemCalcSize(MenuMenuItem *it, int *sz);
```

Measures the label of a menu item.

Behavior:

- Resolves a label function and, except in us-1.1, a language string number below 1246, then calls textSize.

Parameters:

- `it`: Item to measure.
- `sz`: Receives the width in sz[0] and the height in sz[1], in pixels.

### menuitemCalcPos

```c
int menuitemCalcPos(int align, int x, int sz, int r1, int r2);
```

Computes one coordinate of an item from its alignment mode.

Behavior:

- Modes 0 to 3 offset from nothing, r1, the middle or r2. Modes 4 to 6 also back off half the size, and 7 to 9 the whole size, from r1, the middle or r2. No side effects.

Parameters:

- `align`: Alignment mode, 0 through 9.
- `x`: Offset from the anchor.
- `sz`: Size of the item along this axis.
- `r1`: Start of the reference range.
- `r2`: End of the reference range.

Returns: The position, or 0 for any other mode.

### menuitemInit

```c
void menuitemInit(MenuMenuItem *it);
```

Pointer hazard: With no reference item on an axis, modes other than 0 use stale or unset reference values.

Resolves the aligned position of a menu item into coordinates.

Behavior:

- Places x and y relative to the reference items and then sets both alignment modes to 0.

Parameters:

- `it`: Item to place. Its reference items MUST already be placed.

### menuStart

```c
void menuStart(Menu *m);
```

Pointer hazard: The stack holds 10 menus and the depth is not checked.

Opens a menu on top of the menu stack.

Behavior:

- Switches to the debug stack when the joy mode is 1, pushes m, places its items, focuses the first focusable one and clears the pad.

Parameters:

- `m`: Menu followed in memory by its items.

### menuEnd

```c
void menuEnd(void);
```

Pointer hazard: A menu MUST be open, since the depth is not checked.

Closes the top menu.

Behavior:

- Pops the stack and clears the pad. Emptying the debug stack switches back and calls debugmenuEnd.

### menuTick

```c
void menuTick(void);
```

Handles the controller for the current menu.

Behavior:

- Buttons 0x1000 and 0x4000 move the focus, 0x40 runs the focused item (an action, a submenu or a close) and 0x800 closes the menu.

### menuitemGfx

```c
void menuitemGfx(MenuMenuItem *it);
```

Draws one menu item.

Behavior:

- Prints its label at the window offset, highlighted when it or the item it labels has the focus.

Parameters:

- `it`: Item to draw. curmenu MUST be set.

### menuGfx

```c
void menuGfx(void);
```

Draws the crosshair and the current menu.

Behavior:

- While the player is aiming, draws the crosshair offset from the window middle by up to 0.8 of the half size per unit of lookDelta[2] and lookDelta[3]. With a menu open, draws a bordered panel around its items with the title above them, then every item.

### menuDefMsgWaitFunc

```c
void menuDefMsgWaitFunc(void);
```

Closes the message box on a button press.

Behavior:

- When a button in 0x8f0 is newly pressed, clears the pad and calls menuEndMessage.

### menuStartMessage

```c
void menuStartMessage(char *msg, void (*tick)(void));
```

Shows a message box.

Behavior:

- Stores the text and ticker and clears the pad. Does nothing while a message is already shown.

Parameters:

- `msg`: Message text. The pointer is kept, so it MUST stay valid while shown.
- `tick`: Function debugmenuTick runs every frame, or null.

### menuEndMessage

```c
void menuEndMessage(void);
```

Closes the message box.

Behavior:

- Clears the message and its ticker.

### menuTextBoxGfx

```c
void menuTextBoxGfx(void);
```

Draws the message box.

Behavior:

- Draws a box sized to the message in the middle of the window and prints the message in it. Does nothing with no message.

---

## Related

- Uses: [menu_layout](../../include/menu_layout.md), [include/text](../../include/text.md)
- Used By: none
- Related Blobs: none
