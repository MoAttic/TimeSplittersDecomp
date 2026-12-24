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

Closes the top menu page and remembers its cursor. When the last page closes it clears the menu flag and restores the map cursor.

Parameters:

- `page`: Page being closed.

### drawmenuitemtext

```c
void drawmenuitemtext(TextBox *box);
```

Draws the label of a menu item with colours for disabled, highlighted and normal states. The back item also gets an arrow.

Parameters:

- `box`: Text box that holds the item and its label.

### drawMenuItem

```c
void drawMenuItem(void *ptr);
```

Draws a menu item. After its label it draws a slider, or a value text with left and right arrows for items that hold a value.

Parameters:

- `ptr`: Text box that holds the item.

Note: The code pins many values to fixed registers to match the original.

### menuitemmake

```c
void menuitemmake(IBx *b, IPt *p, IIt *it);
```

Fills a draw box for one menu item from its text size. Value items get a fixed width. The label is a language table index below 1246 or a literal string.

Parameters:

- `b`: Box to fill.
- `p`: Position of the item.
- `it`: Item definition.

### menulistmake

```c
int menulistmake(IBx *boxes, EditorMenuBlock *m);
```

Builds boxes for the visible mmMenusWindow of a scrolling list, ten pixels apart.

Parameters:

- `boxes`: Output box array.
- `m`: List definition.

Returns: Number of boxes made.

### menumake

```c
int menumake(void *boxes, void *m);
```

Builds the boxes of a whole menu, expanding list entries and placing each item from its offsets.

Parameters:

- `boxes`: Output box array.
- `m`: Menu layout.

Returns: Number of boxes made.

### menutick

```c
static void menutick(EditorPage *page, void *m);
```

Handles menu input. It moves the cursor, scrolls lists, changes values with left and right, and runs confirm and back actions.

Parameters:

- `page`: Page that owns the cursor.
- `m`: Menu layout.

### pagebackgroundGfx

```c
static void pagebackgroundGfx(EditorPage *page);
```

Draws the framed background and the highlight bar of a menu page. Only the top page gets the highlight and the pointer.

Parameters:

- `page`: Page to draw.

### mmGetTuneNum

```c
int mmGetTuneNum(void);
```

Gets the music tune number selected in the settings.

Returns: Tune number.

### mmSetTuneNum

```c
void mmSetTuneNum(int tune);
```

Selects the settings entry that holds a given tune number.

Parameters:

- `tune`: Tune number to select.

### messageGetState

```c
static int messageGetState(void);
```

Gets the result of the last message box.

Returns: 0 while open, 1 for accept, 2 for cancel.

### messagePageDraw

```c
static void messagePageDraw(void);
```

Draws the message box frame and its text once the box has finished opening.

### defaultmessagetick

```c
static int defaultmessagetick(void);
```

Default message box input. Any of the confirm or cancel buttons accepts.

Returns: 1 when a button was pressed, otherwise 0.

### messagePageTick

```c
static void messagePageTick(void);
```

Keeps the mouse inside the message box and runs its check function. When it returns a result the page closes, a sound plays and the saved flags are restored.

### mmStartMessage

```c
void mmStartMessage(unsigned char *msg, int colour, int (*func)(void));
```

Opens a message box centred in the mmMenusWindow with a copy of the text, a colour and an optional check function.

Parameters:

- `msg`: Text, at most 1023 bytes are copied.
- `colour`: Box colour.
- `func`: Check function that returns 0, 1 or 2, or null for the default.

### settingsPageTick

```c
void settingsPageTick(EditorPage *page);
```

Ticks the settings page. A cancel button closes it.

Parameters:

- `page`: Settings page.

### mmenterdescPageDraw

```c
void mmenterdescPageDraw(EditorPage *page);
```

Draws the description entry page and its text editor.

Parameters:

- `page`: Page to draw.

### mmenterdescPageTick

```c
void mmenterdescPageTick(EditorPage *page);
```

Runs the description text entry. It starts the editor on the first tick, then copies the text to the map description on accept and fills in a default map name if it is empty.

Parameters:

- `page`: Page being ticked.

### mapsettingsPageTick

```c
void mapsettingsPageTick(EditorPage *page);
```

Ticks the map settings page. Choosing item 3 restarts the description entry state.

Parameters:

- `page`: Page being ticked.

### testmapPageDraw

```c
void testmapPageDraw(EditorPage *page);
```

Draws the test map page with an icon showing which game modes can run, and a help note for a disabled mode.

Parameters:

- `page`: Page to draw.

### testmapPageTick

```c
void testmapPageTick(EditorPage *page);
```

Updates the game mode names and which modes can run. Choosing a mode saves the map and starts a game reset with it, with four players for modes 2 and 5.

Parameters:

- `page`: Page being ticked.

### mapnameeditPageDraw

```c
void mapnameeditPageDraw(EditorPage *page);
```

Draws the map name entry page.

Parameters:

- `page`: Page to draw.

### mapnameeditPageTick

```c
void mapnameeditPageTick(EditorPage *page);
```

Runs the map name editor and closes the page when it is accepted or cancelled.

Parameters:

- `page`: Page being ticked.

### confirmyesno

```c
int confirmyesno(void);
```

Message box check function that accepts on the confirm button and cancels on the back button.

Returns: 1 for accept, 2 for cancel, 0 for neither.

### circleYesTriangleNo

```c
int circleYesTriangleNo(void);
```

Message box check function that accepts on the circle button and cancels on the triangle button.

Returns: 1 for accept, 2 for cancel, 0 for neither.

### updateDir

```c
void updateDir(int a);
```

Bumps the directory revision, refreshes its checksum and starts a memory card save of the directory.

Parameters:

- `a`: Non zero when the save follows a delete, which picks the deleting text and sets a flag.

### mapfilePageDraw

```c
void mapfilePageDraw(EditorPage *page);
```

Draws the load and save file list with its frame, scroll arrows and the time stamp of each file.

Parameters:

- `page`: Page to draw.

Note: The frame is taller in the EU build.

### mapfilePageTick

```c
void mapfilePageTick(EditorPage *page);
```

Runs the file page state machine. It reads the directory from the card, then handles the list, new file, load, save and delete steps.

Parameters:

- `page`: Page being ticked.

### mmStartMainMenu

```c
void mmStartMainMenu(void);
```

Opens the main menu page and plays the open sound.

### exitmapmaker

```c
void exitmapmaker(void);
```

Backs up the map and starts a game reset back to the mmMenusFront end level.

### quitconfirmfunc

```c
int quitconfirmfunc(void);
```

Message box check function for quit. Accepting sets the quit flag.

Returns: 1 for accept, 2 for cancel, 0 for neither.

### clearmapconfirmfunc

```c
int clearmapconfirmfunc(void);
```

Message box check function for clear map. Accepting backs up the map, clears it and resets the view.

Returns: 1 for accept, 2 for cancel, 0 for neither.

### menuPageDrawAfter

```c
void menuPageDrawAfter(EditorPage *page);
```

Dims a menu page that is not on top.

Parameters:

- `page`: Page to draw.

### mmmainPageTick

```c
void mmmainPageTick(EditorPage *page);
```

Ticks the main menu. It enables items by map state and runs undo, centre, clear, info, load, save and quit.

Parameters:

- `page`: Main menu page.

### rollmenumake

```c
int rollmenumake(IBx *b, MenuLayout *menu, u16 id, int single);
```

Builds boxes for a rolling menu that shows the current item with its neighbours and animates the scroll. All other items are disabled.

Parameters:

- `b`: Output box array.
- `menu`: Menu layout.
- `id`: Id of the current item.
- `single`: Non zero to show only the current item.

Returns: Number of boxes made, or 0 when the id is not found.

### padactPageDraw

```c
void padactPageDraw(EditorPage *page);
```

Draws the highlight bar, the item highlight and the pointer for the pad action page, shifted by the roll offset.

Parameters:

- `page`: Page to draw.

### padactPageTick

```c
void padactPageTick(EditorPage *page);
```

Ticks the pad action page. It can load the current pad item into the menu, remove it, or set it, and it refuses an item whose group limit would be passed.

Parameters:

- `page`: Page being ticked.

---

## Related

- Uses: [mm_files](../../include/mm_files.md), [mm_menus_layout](../../include/mm_menus_layout.md)
- Used By: none
- Related Blobs: none
