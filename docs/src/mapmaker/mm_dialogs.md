<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../lv/lvsetup.md) | [Up](../../Home.md) | [Next](mm_draw.md)

# mm_dialogs

Source: `src/mapmaker/mm_dialogs.c`

## Data

None.

## Functions

### mmDialogsSetCurLightCol

```c
void mmDialogsSetCurLightCol(int col);
```

Puts a colour, such as one picked up from a tile, into the selected palette slot.

Behavior:

- Overwrites the custompalette entry chosen by the low four bits of curlightcol.

Parameters:

- `col`: packed colour

### mmDialogsGetCurLightColRGB

```c
int mmDialogsGetCurLightColRGB(void);
```

Gets the colour that painting a light should apply.

Behavior:

- Reads the custompalette entry chosen by the low four bits of curlightcol.

Returns: packed colour of the selected slot

### drawNeattext

```c
void drawNeattext(NtBox *b);
```

Draws one text box of an editor dialog in its style.

Behavior:

- Fills the background when the style has one, then draws the outlined text. Style flag 1 centres, 2 uses the big font and 4 greys out.

Parameters:

- `b`: box with position, size, text and style; text may be null, the style MUST NOT be

Note: The previous font is restored only when the box has text.

### exitDialogs

```c
void exitDialogs(void);
```

Closes every editor dialog and returns to the map.

Behavior:

- Sets numpages to 0 and the joy flags to 3, clears editflags bit 0x80 and pops the saved cursor position.

### mmResetCursorPos

```c
void mmResetCursorPos(void);
```

Puts the editor cursor in the middle of the window with no history.

Behavior:

- Centres the mouse and fills all ten cursorstack entries with that position and the default cursor.

### mmPushCursorPos

```c
void mmPushCursorPos(void);
```

Remembers the cursor of the current screen before entering another.

Behavior:

- Stores mouse position and cursor type at the stack position, steps up and loads the entry there. Does nothing when the position is already 10.

### mmPopCursorPos

```c
void mmPopCursorPos(void);
```

Pointer hazard: After a push that reached position 10, this writes one entry past cursorstack.

Brings back the cursor of the previous screen.

Behavior:

- Stores the current cursor at the stack position, steps down and loads that entry. Does nothing at position 0.

### mmDrawCursor

```c
void mmDrawCursor(CursorBox *box);
```

Draws the editor cursor and shows which dialog box it is over.

Behavior:

- While joy flag 2 is set, frames the hovered box with a flashing border and draws the image of mmcursor at the mouse, offset by its hotspot.

Parameters:

- `box`: box under the cursor, or null

Note: Boxes with flag 1, the colour wheel and the slider get no frame. The blend mode number differs in the US 1.1 build.

### zoomtilePreload

```c
void zoomtilePreload(void);
```

Gets the assets of the zoomed tile view loaded ahead of time.

Behavior:

- Clears padinfo, queues the model and pad file of each of the 21 tiles and queues 12 icon props.

### zoomtileReset

```c
void zoomtileReset(void);
```

Creates the objects the zoomed tile view draws with.

Behavior:

- Loads the 21 tile models into new props, caches each tile's pad block, loads 12 icon models and creates the aim circle prop. MUST follow zoomtilePreload once loading is done.

### mmMakepadinfo

```c
void mmMakepadinfo(int n);
```

Prepares a marker for every pad of a tile that can hold an item.

Behavior:

- Fills padinfo with up to 64 pads whose flags have bit 0x10, creating marker props as needed, sets their icons and numpadinfo and clears the aimed pad.

Parameters:

- `n`: tile index, 0 to 20

Note: zoomtileobj MUST already be the tile object, since the icons come from its items.

### mmSetpadicon

```c
void mmSetpadicon(int **z);
```

Shows on a pad marker what kind of item the pad holds.

Behavior:

- Looks up the item of zoomtileobj on the pad and gives the marker prop the matching icon model.

Parameters:

- `z`: padinfo entry: the pad record, then the marker prop

Note: An empty pad uses icon 1.

### zoomtileWindow

```c
void zoomtileWindow(int x, int y, int w);
```

Places the tile preview window at once.

Behavior:

- Sets centre and width, derives the height from the width and cancels any running animation.

Parameters:

- `x`: centre X in screen pixels
- `y`: centre Y
- `w`: width

Note: The height is 256/640 of the width in the EU build and 224/640 otherwise.

### zoomtileWindowDest

```c
void zoomtileWindowDest(int x, int y, int w, int frames);
```

Starts gliding the tile preview window to a new place.

Behavior:

- Records the target and frame count for zoomtileWindowTick.

Parameters:

- `x`: target centre X
- `y`: target centre Y
- `w`: target width
- `frames`: frames to take

### zoomtileWindowTick

```c
void zoomtileWindowTick(void);
```

Advances the preview window animation.

Behavior:

- While frames remain, moves centre and width by their share of the remaining distance, updates the height and counts one frame down.

### zoomtileZoomed

```c
int zoomtileZoomed(void);
```

Tells whether the preview window has arrived.

Behavior:

- Reads zoomdestframes with no side effects.

Returns: nonzero when no animation frames remain

### zoomtileSizeToDist

```c
float zoomtileSizeToDist(int type);
```

Picks a camera distance that keeps a tile of a given size in the preview.

Behavior:

- Reads the tile footprint with no side effects.

Parameters:

- `type`: tile index, 0 to 20

Returns: 10, 15, 19 or 50 as both sides stay under 2, 3 or 4 cells, or not

### zoomtileTick

```c
void zoomtileTick(void);
```

Poses the tile preview for the next draw.

Behavior:

- Positions the tile prop and, in placement view (zoomtileflags 1 or 2), the pad markers and aim circle, spinning the aimed marker, then sets flexcam from tilt and distance. Does nothing for a tile number outside 0 to 20.

Note: The volatile stores into the camera vector keep the original code.

### findHighlightPad

```c
void findHighlightPad(void);
```

Picks the pad the cursor is aiming at in the tile preview.

Behavior:

- Projects each marker to the screen and stores the nearest visible one in aimpadinfo, or null. Only acts in placement view.

Note: Vertical distance counts double; a later nearer marker wins only by over 125 squared pixels or with a greater depth.

### zoomtileGfx

```c
void zoomtileGfx(void);
```

Renders the 3D preview of a tile in its own window.

Behavior:

- Draws every level, highlighting the edited one when zoomtileflags bit 8 is set, then the pad markers and aim circle in placement view. Restores the screen window after.

Note: Blend mode numbers differ in the US 1.1 build.

### rotateMiniTile

```c
void rotateMiniTile(void);
```

Lets the player turn, tilt and zoom the tile preview.

Behavior:

- Applies the second stick to yaw and tilt and buttons 2 and 8 to distance. Tilt stays within 45 degrees, yaw within 0 to 360 and distance within 1 to 50.

Note: With zoomtileflags bit 4 set the tile keeps spinning on its own after the stick is released.

### drawColourwheel

```c
void drawColourwheel(NtBox *b);
```

Draws the hue and saturation wheel with the current choice marked.

Behavior:

- Draws 24 hue wedges as one triangle strip and a marker at lighthue and lightsaturation.

Parameters:

- `b`: box giving the wheel area

### drawColourslide

```c
void drawColourslide(NtBox *b);
```

Draws the brightness slider in the chosen colour.

Behavior:

- Draws a strip shading from the current hue and saturation to black and a marker at lightvolume.

Parameters:

- `b`: box giving the slider area

### makecolourdialog

```c
int makecolourdialog(NtBox *b);
```

Lays out the colour picker page.

Behavior:

- Writes boxes for the hint label, the wheel (id 1) and the slider (id 2).

Parameters:

- `b`: output array with room for 3 boxes

Returns: number of boxes written

### mapmakercolourPageDraw

```c
void mapmakercolourPageDraw(void);
```

Draws the frame of the colour picker.

Behavior:

- Queues one framed box, placed lower in the EU build.

### mapmakercolourPageTick

```c
void mapmakercolourPageTick(ColourPage *page);
```

Lets the player mix a light colour.

Behavior:

- Button 0x10 saves the colour to the selected palette slot and closes the page. Holding 0x40 after pressing it on the wheel or slider drags hue and saturation or volume. Rebuilds the boxes.

Parameters:

- `page`: colour page, whose id is the box under the cursor

Note: The mouse is pulled back onto the wheel rim when a drag leaves the circle.

### drawSelectbrick

```c
void drawSelectbrick(ColourBox *b);
```

Draws one tile choice as a small plan on a grid.

Behavior:

- Temporarily replaces the map scale and empties mapobjects, draws the background, grid and tile, then restores them. The hovered choice is drawn in the placement colour.

Parameters:

- `b`: box whose id is 200 plus the tile index

Note: A tile side of one or two cells is drawn as three cells. The right edge of the grid is still pinned to its register, which plain C does not reproduce.

### drawColourbox

```c
void drawColourbox(ColourBox *b);
```

Draws one palette swatch.

Behavior:

- Fills the box with its palette colour, with a bright surround for the selected slot.

Parameters:

- `b`: box whose id is 64 plus the palette slot

### makedialog

```c
int makedialog(ColourPage *page, NtBox *b);
```

Lays out the main editor dialog for the current edit mode.

Behavior:

- Writes the three mode tabs and two button hints, then up to 16 tile choices and a next page button (mode 0), or the palette, reset button and light types (mode 2).

Parameters:

- `page`: dialog page, whose id is the box under the cursor
- `b`: output box array

Returns: number of boxes written

Note: The assembler macros above keep the original instruction schedule.

### mapmakermainPageDraw

```c
void mapmakermainPageDraw(void *page);
```

Draws the dialog frame and, in item mode, a summary of the items on the map.

Behavior:

- Draws the frame, dimmed when not on top, and in mode 1 the counts of starts, drops, weapons, health, armour and special items.

Parameters:

- `page`: page being drawn

Note: Layout offsets differ in the EU build.

### mapmakermainPageDrawAfter

```c
void mapmakermainPageDrawAfter(void *page);
```

Finishes drawing the main dialog over its boxes.

Behavior:

- Draws the two arrows, the tile preview in mode 0 and a shade over the frame when the page is not on top.

Parameters:

- `page`: page being drawn

### cycleTilePage

```c
void cycleTilePage(void);
```

Flips between the two pages of tile choices.

Behavior:

- Toggles firsttile between 0 and 16.

### mapmakermainPageTick

```c
void mapmakermainPageTick(ColourPage *page);
```

Runs the main editor dialog.

Behavior:

- 0x10 closes it, 0x2000 and 0x8000 change mode and 0x20 the tile page. Confirm picks a tab, a tile to hold, a palette slot or a light type, or resets the palette, then the boxes are rebuilt.

Parameters:

- `page`: dialog page, whose id is the box under the cursor

Note: Confirming the already selected palette slot opens the colour picker.

### mmStartMainDialog

```c
void mmStartMainDialog(void);
```

Opens the main editor dialog.

Behavior:

- Sets editflags bit 0x80, shows the page, saves the map cursor and resets the preview spin and angles.

### zoomtilePageDraw

```c
void zoomtilePageDraw(void *page);
```

Draws the zoomed tile view where items are put on pads.

Behavior:

- Draws the frame and preview, the button help while no sub page is open, the name of the aimed item and the pad item wheel.

Parameters:

- `page`: page being drawn

### zoomtilePageTick

```c
void zoomtilePageTick(ZPage *page);
```

Runs the zoomed tile view.

Behavior:

- 0x10 remembers the wheel item and leaves. Otherwise animates the preview and, once it has arrived and the page is on top, handles rotation, pad aiming and the item wheel.

Parameters:

- `page`: page of the view

### mmStartZoomTileView

```c
void mmStartZoomTileView(ZtObj *o);
```

Zooms in on a placed tile so items can be put on its pads.

Behavior:

- Opens the view, saves the cursor, prepares the pad markers, starts the window animation from the tile's map orientation and clears editflags bit 0x2000.

Parameters:

- `o`: tile object to show, MUST NOT be null

Note: The window positions and frame count differ in the EU build.

### mmDialogsMake

```c
void mmDialogsMake(void);
```

Gives the player the default light palette.

Behavior:

- Copies lightpalette over custompalette.

### mmDialogsReset

```c
void mmDialogsReset(void);
```

Puts the dialogs in their starting state for a new editor session.

Behavior:

- Selects palette slot 4, the first tile page and light type and phase 0, loads that colour into the picker and empties the cursor stack.

---

## Related

- Uses: [include/game](../../include/game.md), [mm_dialogs_layout](../../include/mm_dialogs_layout.md), [mm_objs_layout](../../include/mm_objs_layout.md), [player_layout](../../include/player_layout.md)
- Used By: none
- Related Blobs: none
