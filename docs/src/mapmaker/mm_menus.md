<!-- cakeunbake:generated, do not edit by hand -->

[Prev](mm_main.md) | [Up](../../Home.md) | [Next](mm_objs.md)

# mm_menus

Source: `src/mapmaker/mm_menus.c`

## Data

None.

## Functions

### mmExitMenu

```c
void mmExitMenu(EditorPage *page);
```

Closes the top menu page and hands control back to whatever lies under it.

Behavior:

- Stores the cursor item in the page definition and lowers numpages. When no page remains it clears editflags bit 8 and restores the map cursor; while bit 8 stays set it clears front flags 1 and 2.

Parameters:

- `page`: top page, the one being closed

### drawmenuitemtext

```c
void drawmenuitemtext(TextBox *box);
```

Draws the label of a menu item so its state shows in its colour.

Behavior:

- Picks flagged, disabled, highlighted or normal colours from the item flags, uses the big font for flag 0x100 and draws an arrow left of the back item (id 0x8000).

Parameters:

- `box`: text box holding the item and a non null label

### drawMenuItem

```c
void drawMenuItem(void *ptr);
```

Draws a menu item together with the control for its value.

Behavior:

- Draws the label if any. Items with flag 4 then get a slider (flag 8) or the value text, with left and right arrows unless disabled.

Parameters:

- `ptr`: TextBox of the item

Note: The code pins many values to fixed registers to match the original.

### menuitemmake

```c
void menuitemmake(IBx *b, IPt *p, IIt *it);
```

Sizes and fills the draw box of one menu item.

Behavior:

- Measures the text, gives value items a fixed width of 252 or 332, and creates a box drawn by drawMenuItem.

Parameters:

- `b`: box to fill
- `p`: position of the item
- `it`: item definition

Note: Outside the US 1.1 build a text value below 1246 is a language table index rather than a string.

### menulistmake

```c
int menulistmake(IBx *boxes, EditorMenuBlock *m);
```

Builds boxes for the visible rows of a scrolling list.

Behavior:

- Makes one box per row from the scroll position of the current page depth, 10 pixels apart, up to the visible row count or the end of the list.

Parameters:

- `boxes`: output box array with room for the visible rows
- `m`: list header followed by its items

Returns: number of boxes made

### menumake

```c
int menumake(void *boxes, void *m);
```

Lays out a whole menu into draw boxes.

Behavior:

- Expands list entries (flag 2) with menulistmake and places every other item from its offsets; flag 0x20 spaces an item from the previous one by the font height.

Parameters:

- `boxes`: output IBx array, large enough for every visible item
- `m`: menu layout header followed by its items

Returns: number of boxes made

### menutick

```c
static void menutick(EditorPage *page, void *m);
```

Turns one frame of pad input into cursor moves, value changes and menu actions.

Behavior:

- Follows the item links on directions, scrolls lists, changes values left and right, opens a sub page or leaves on confirm (0x40) and leaves on back (0x10) when the menu has a back item. Plays the matching sounds.

Parameters:

- `page`: page that owns the cursor; nothing happens while its cursor is 0
- `m`: menu layout that holds the items

### pagebackgroundGfx

```c
static void pagebackgroundGfx(EditorPage *page);
```

Frames a menu page and marks the selected row on the top page.

Behavior:

- Writes the page extent to menusize, and to pagemargins while front flag 2 is set, draws the frame, and on the top page draws the highlight bar and pointer.

Parameters:

- `page`: page to draw

### mmGetTuneNum

```c
int mmGetTuneNum(void);
```

Gets the music tune chosen in the settings menu, for storing with the map.

Behavior:

- Reads disptunenums at the index held by gv_tune.

Returns: tune number

### mmSetTuneNum

```c
void mmSetTuneNum(int tune);
```

Makes the settings menu show a given tune, as when a map is loaded.

Behavior:

- Sets gv_tune to the entry among the 24 in disptunenums that holds the number; leaves it unchanged when none does.

Parameters:

- `tune`: tune number to select

### messageGetState

```c
static int messageGetState(void);
```

Lets a waiting page learn how the last message box was answered.

Behavior:

- Reads msgbox_state with no side effects.

Returns: 0 while open, 1 when accepted, 2 when cancelled

### messagePageDraw

```c
static void messagePageDraw(void);
```

Draws the message box and its text.

Behavior:

- Draws zoom box 0 and, once it has finished opening, the copied message.

### defaultmessagetick

```c
static int defaultmessagetick(void);
```

Dismisses a plain message box from the pad.

Behavior:

- Reads new button presses; 0x40 or 0x10 accepts.

Returns: 1 when one of them was pressed, otherwise 0

### messagePageTick

```c
static void messagePageTick(void);
```

Runs an open message box until it is answered.

Behavior:

- Keeps the mouse in the box and polls the check function or the default. A nonzero result plays a sound, closes the page, clears editflags bit 0x4000 and restores the saved front flags.

### mmStartMessage

```c
void mmStartMessage(unsigned char *msg, int colour, int (*func)(void));
```

Pointer hazard: Only one message can be tracked, so a second call replaces the pending check function.

Opens a modal message box in the middle of the window.

Behavior:

- Copies the text, sizes a box around it, pushes the message page, saves the front flags and sets editflags bit 0x4000.

Parameters:

- `msg`: terminated text; at most 1023 bytes are shown
- `colour`: text colour
- `func`: check function polled each frame, returning 0 to stay open, 1 to accept or 2 to cancel; null uses the default

### settingsPageTick

```c
void settingsPageTick(EditorPage *page);
```

Runs the settings page.

Behavior:

- Buttons 0x900 close it; otherwise handles menu input and rebuilds its boxes.

Parameters:

- `page`: settings page

### mmenterdescPageDraw

```c
void mmenterdescPageDraw(EditorPage *page);
```

Draws the map description entry page.

Behavior:

- Draws the page frame and, once the editor has started, the string editor.

Parameters:

- `page`: page to draw

### mmenterdescPageTick

```c
void mmenterdescPageTick(EditorPage *page);
```

Lets the player type the map description.

Behavior:

- Starts the string editor on the first tick. Accept copies the text to mapdesc and gives an unnamed map the default name; accept or cancel closes the page.

Parameters:

- `page`: page being ticked

### mapsettingsPageTick

```c
void mapsettingsPageTick(EditorPage *page);
```

Runs the map settings page.

Behavior:

- Buttons 0x900 close it. Confirming item 3 resets mfstate so the description editor starts afresh; then handles menu input and rebuilds the boxes.

Parameters:

- `page`: map settings page

### testmapPageDraw

```c
void testmapPageDraw(EditorPage *page);
```

Shows which game modes the map can be tried in.

Behavior:

- Draws the frame, an available or unavailable icon by each of four modes and a help note while an unavailable one is selected.

Parameters:

- `page`: page to draw

### testmapPageTick

```c
void testmapPageTick(EditorPage *page);
```

Lets the player try the map in a game mode it supports.

Behavior:

- Refreshes the mode names and availability. Confirming an available mode saves the map to mmtempbuffer and starts a game reset, with four players for modes 2 and 5; an unavailable one shows why. Buttons 0x900 close the page.

Parameters:

- `page`: page being ticked

### mapnameeditPageDraw

```c
void mapnameeditPageDraw(EditorPage *page);
```

Draws the map name entry page.

Behavior:

- Draws the page frame and the string editor.

Parameters:

- `page`: page to draw

### mapnameeditPageTick

```c
void mapnameeditPageTick(EditorPage *page);
```

Runs the map name entry page.

Behavior:

- Ticks the string editor and closes the page once it is accepted or cancelled.

Parameters:

- `page`: page being ticked

### confirmyesno

```c
int confirmyesno(void);
```

Message check for a yes or no question.

Behavior:

- Reads new button presses on pad 0.

Returns: 1 for 0x40, 2 for 0x10, otherwise 0

### circleYesTriangleNo

```c
int circleYesTriangleNo(void);
```

Message check for questions that need the circle button, so an overwrite is not confirmed by habit.

Behavior:

- Reads new button presses on pad 0.

Returns: 1 for circle (0x20), 2 for triangle (0x10), otherwise 0

### updateDir

```c
void updateDir(int a);
```

Writes the changed map directory back to the memory card.

Behavior:

- Raises the revision, refreshes the checksum, starts the save, moves the file page to state 14 and records in editflags bit 0x20000 whether this follows a delete.

Parameters:

- `a`: nonzero after a delete, which shows the deleting text

### mapfilePageDraw

```c
void mapfilePageDraw(EditorPage *page);
```

Draws the load and save list of the map files.

Behavior:

- Draws the frame and, while the list is usable, the highlight, scroll arrows and, for card files, the date and time of each entry.

Parameters:

- `page`: page to draw

Note: The frame is taller in the EU build.

### mapfilePageTick

```c
void mapfilePageTick(EditorPage *page);
```

Drives loading, saving and deleting maps on the memory card, one asynchronous step per frame.

Behavior:

- Runs the mfstate machine: reads the directory (or offers built in maps), handles the list, naming and confirmations, then saves, deletes or loads and verifies the map, replacing the current one on load.

Parameters:

- `page`: file page being ticked

Note: editflags bit 0x800 selects load rather than save, and bit 0x10000 the built in map list.

### mmStartMainMenu

```c
void mmStartMainMenu(void);
```

Opens the editor's main menu.

Behavior:

- Sets the first menu page, sets editflags bit 8, clears front flags 1 and 2 and plays the open sound.

### exitmapmaker

```c
void exitmapmaker(void);
```

Leaves the editor while keeping the map for the next visit.

Behavior:

- Saves the map into the undo buffer and starts a game reset to level 102.

### quitconfirmfunc

```c
int quitconfirmfunc(void);
```

Message check for the quit question.

Behavior:

- Accepting sets editflags bit 0x8000, which the main menu acts on.

Returns: 1 for 0x40, 2 for 0x10, otherwise 0

### clearmapconfirmfunc

```c
int clearmapconfirmfunc(void);
```

Message check for the clear map question.

Behavior:

- Accepting saves an undo copy, clears the map, resets the view and sets curmapentry to 0.

Returns: 1 for 0x40, 2 for 0x10, otherwise 0

### menuPageDrawAfter

```c
void menuPageDrawAfter(EditorPage *page);
```

Dims a menu page that another page covers.

Behavior:

- Fills the menusize rectangle with a shade when the page is not on top.

Parameters:

- `page`: page just drawn

### mmmainPageTick

```c
void mmmainPageTick(EditorPage *page);
```

Runs the main menu and carries out its commands.

Behavior:

- Enables items to suit the map, then on confirm runs undo, centre, clear, information, load, save or quit. Buttons 0x910 close the menu, and once quit is set it leaves the editor.

Parameters:

- `page`: main menu page

### rollmenumake

```c
int rollmenumake(IBx *b, MenuLayout *menu, u16 id, int single);
```

Pointer hazard: While scrolling, the neighbour links of the current item MUST be valid.

Builds a wheel style menu that shows the current item between its neighbours.

Behavior:

- Steps rolloffset toward 0, makes boxes for the visible items, adding the one scrolling out, and disables every entry but the current one.

Parameters:

- `b`: output box array
- `menu`: menu layout header followed by its items
- `id`: id of the current item
- `single`: nonzero to show only the current item

Returns: number of boxes made, 0 when id is not in the menu

### padactPageDraw

```c
void padactPageDraw(EditorPage *page);
```

Draws the selection marks of the pad item wheel.

Behavior:

- Draws the highlight bar, item highlight and pointer, shifted by the scroll offset.

Parameters:

- `page`: page to draw

### padactPageTick

```c
void padactPageTick(EditorPage *page);
```

Original bug: The old item is discounted from its group when its type is not 0: an empty pad reads itemdefs[-1], and a type 0 item stays counted.

Pointer hazard: Confirm requires aimpadinfo to be non null.

Lets the player choose what a pad of the zoomed tile holds.

Behavior:

- 0x80 turns the wheel to the pad's current item. Confirm removes it or places the chosen one, refusing past a group limit or the map budget. The first change saves an undo copy.

Parameters:

- `page`: page being ticked

---

## Related

- Uses: [mm_files](../../include/mm_files.md), [include/mm_menus](../../include/mm_menus.md), [mm_menus_layout](../../include/mm_menus_layout.md), [mm_objs_layout](../../include/mm_objs_layout.md)
- Used By: none
- Related Blobs: none
