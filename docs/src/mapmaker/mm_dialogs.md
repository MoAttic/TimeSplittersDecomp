<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../lv/lvsetup.md) | [Up](../../Home.md) | [Next](mm_draw.md)

# mm_dialogs

Source: `src/mapmaker/mm_dialogs.c`

## Data

### enum CursorType

```c
enum CursorType
```

No docblock yet.

### struct CursorPos

```c
struct CursorPos
```

No docblock yet.

### struct Tile

```c
struct Tile
```

No docblock yet.

### struct MmPalette

```c
struct MmPalette
```

No docblock yet.

### struct NtInfo

```c
struct NtInfo
```

No docblock yet.

### struct NtBox

```c
struct NtBox
```

No docblock yet.

### struct NtFont

```c
struct NtFont
```

No docblock yet.

### struct NtWindow

```c
struct NtWindow
```

No docblock yet.

### struct CursorBox

```c
struct CursorBox
```

No docblock yet.

### struct PadInfo

```c
struct PadInfo
```

No docblock yet.

### struct ZtPropDef

```c
struct ZtPropDef
```

No docblock yet.

### struct ZtPreload

```c
struct ZtPreload
```

No docblock yet.

### struct SpiItem

```c
struct SpiItem
```

No docblock yet.

### struct GuiVtx

```c
struct GuiVtx
```

No docblock yet.

### struct ColourPage

```c
struct ColourPage
```

No docblock yet.

### struct ColourBox

```c
struct ColourBox
```

No docblock yet.

### struct Brick

```c
struct Brick
```

No docblock yet.

### struct LightType

```c
struct LightType
```

No docblock yet.

### struct ZtItemDef

```c
struct ZtItemDef
```

No docblock yet.

### struct StartLabel

```c
struct StartLabel
```

No docblock yet.

### struct ZPI

```c
struct ZPI (typedef ZPage)
```

No docblock yet.

### struct ZtObj

```c
struct ZtObj
```

No docblock yet.

## Functions

### mmDialogsSetCurLightCol

```c
void mmDialogsSetCurLightCol(int col);
```

Stores a colour in the custom palette slot of the selected light colour.

Parameters:

- `col`: Packed RGBA colour to store.

### mmDialogsGetCurLightColRGB

```c
int mmDialogsGetCurLightColRGB(void);
```

Reads the colour in the custom palette slot of the selected light colour.

Returns: Packed RGBA colour of the selected slot.

### draw_neattext

```c
void draw_neattext(NtBox *b);
```

Draws one text box of a mapmaker dialog. Fills the background if the style has one, then draws the outlined text, centred when the style asks for it.

Parameters:

- `b`: Text box with position, size, text and style.

Note: Quirk: the style flags are 1 centre, 2 big font and 4 greyed out. The previous font is restored after drawing.

### exitDialogs

```c
void exitDialogs(void);
```

Closes the mapmaker dialog stack. Clears the pages, drops the dialog edit flag and restores the saved cursor position.

### mmResetCursorPos

```c
void mmResetCursorPos(void);
```

Centres the dialog mouse in the window and fills the whole cursor stack with that position and the default cursor.

### mmPushCursorPos

```c
void mmPushCursorPos(void);
```

Saves the current mouse position and cursor type on the cursor stack and loads the entry above it. Does nothing when the stack is full.

### mmPopCursorPos

```c
void mmPopCursorPos(void);
```

Saves the current mouse position into the top slot, steps down the stack and restores the position and cursor type found there. Does nothing on an empty stack.

### mmDrawCursor

```c
void mmDrawCursor(CursorBox *box);
```

Draws the dialog cursor and a flashing frame around the hovered box. The cursor image is offset by a hotspot that depends on the cursor type.

Parameters:

- `box`: Box under the cursor, or null for none.

Note: Quirk: the frame is skipped for the colour wheel and slider boxes. The blend mode number differs in the early US build.

### zoomtilePreload

```c
void zoomtilePreload(void);
```

Clears the pad info table and queues the tile models, tile pad files and icon props for loading.

### zoomtileReset

```c
void zoomtileReset(void);
```

Builds the props for the 21 tile models, caches each tile pad block and loads the 12 icon models. Also creates the aim circle prop.

### mm_makepadinfo

```c
void mm_makepadinfo(int n);
```

Collects the item pads of one tile into the pad info table, up to 64 entries. Creates a marker prop per entry and picks its icon. Clears the aim pad.

Parameters:

- `n`: Tile index.

### mm_setpadicon

```c
void mm_setpadicon(int **z);
```

Chooses the marker icon for a pad from the type of the item placed on it and assigns that model to the pad prop slot.

Parameters:

- `z`: Pair of pointers, the pad data and the icon slot record.

Note: Quirk: an empty pad uses icon 1.

### zoomtileWindow

```c
void zoomtileWindow(int x, int y, int w);
```

Sets the zoom tile window directly. The height keeps a fixed aspect ratio and any pending animation is cancelled.

Parameters:

- `x`: Centre x.
- `y`: Centre y.
- `w`: Width.

Note: Quirk: the aspect ratio differs in the EU build, 256 over 640 against 224 over 640.

### zoomtileWindowDest

```c
void zoomtileWindowDest(int x, int y, int w, int frames);
```

Starts an animation of the zoom tile window towards a target centre and width.

Parameters:

- `x`: Target centre x.
- `y`: Target centre y.
- `w`: Target width.
- `frames`: Number of frames to take.

### zoomtileWindowTick

```c
void zoomtileWindowTick(void);
```

Advances the window animation one frame by moving a fraction of the remaining distance and updating the height.

### zoomtileZoomed

```c
int zoomtileZoomed(void);
```

Tells whether the window animation has finished.

Returns: Nonzero when no animation frames remain.

### zoomtileSizeToDist

```c
float zoomtileSizeToDist(int type);
```

Picks a camera distance that frames a tile of the given footprint.

Parameters:

- `type`: Tile index.

Returns: Camera distance, larger for bigger tiles.

### zoomtileTick

```c
void zoomtileTick(void);
```

Updates the rotating tile preview. Positions the tile prop and pad markers, spins the aimed marker, places the aim circle and computes the preview camera from tilt and distance.

Note: Quirk: the volatile stores into the camera vector are needed to match the original code.

### findHighlightPad

```c
void findHighlightPad(void);
```

Finds the pad marker nearest the mouse in screen space and stores it as the aimed pad. Projects every marker with the current player matrices.

Note: Quirk: the vertical distance is doubled and a deeper marker only wins on a clear margin.

### zoomtileGfx

```c
void zoomtileGfx(void);
```

Draws the tile preview in its window. Draws each level of the tile, highlights the level being edited, then draws the pad markers and aim circle in the placement view.

Note: Quirk: the blend mode numbers differ in the early US build. Register pins fix the compiler argument order.

### rotateMiniTile

```c
void rotateMiniTile(void);
```

Reads the sticks and buttons to rotate, tilt and zoom the preview tile. Clamps tilt to 45 degrees each way, wraps the yaw and keeps the distance between 1 and 50.

Note: Quirk: in spin mode a slow stick leaves a decaying automatic spin.

### draw_colourwheel

```c
void draw_colourwheel(NtBox *b);
```

Draws the hue and saturation wheel as a triangle strip of 24 hue wedges and then the marker for the current colour.

Parameters:

- `b`: Box giving the wheel area.

Note: Quirk: register pins fix the float register use and the strip is closed by copying the first vertices.

### draw_colourslide

```c
void draw_colourslide(NtBox *b);
```

Draws the brightness slider as a shaded strip in the current hue and a marker at the current volume.

Parameters:

- `b`: Box giving the slider area.

### makecolourdialog

```c
int makecolourdialog(NtBox *b);
```

Builds the boxes of the colour picker page, a label, the wheel and the slider.

Parameters:

- `b`: Output array of boxes.

Returns: Number of boxes written.

### mapmakercolour_pageDraw

```c
void mapmakercolour_pageDraw(void);
```

Draws the frame of the colour picker page. The frame position differs in the EU build.

### mapmakercolour_pageTick

```c
void mapmakercolour_pageTick(ColourPage *page);
```

Runs the colour picker. A confirm press stores the colour and closes the page. Dragging picks hue and saturation on the wheel or volume on the slider, then the boxes are rebuilt.

Parameters:

- `page`: Page record holding the box array.

Note: Quirk: the mouse is pulled back onto the wheel rim when it leaves the circle.

### draw_selectbrick

```c
void draw_selectbrick(ColourBox *b);
```

Draws a tile choice in the tile list with its grid and preview. Temporarily swaps the map scale and object list so the tile draws small and restores them after.

Parameters:

- `b`: Box carrying the tile choice id, 200 plus the tile index.

Note: Quirk: register pins fix the compiler allocation.

### draw_colourbox

```c
void draw_colourbox(ColourBox *b);
```

Draws one palette swatch and a bright frame if it is the selected slot.

Parameters:

- `b`: Box whose id is 64 plus the palette slot.

### makedialog

```c
int makedialog(ColourPage *page, NtBox *b);
```

Builds the boxes of the main mapmaker dialog for the current edit mode. Adds the mode tabs and the buttons, then the tile choices, the palette and light type list.

Parameters:

- `page`: Page record for the dialog.
- `b`: Output array of boxes.

Returns: Number of boxes written.

Note: Quirk: the asm macros above pin registers so the compiler matches the original schedule.

### mapmakermain_pageDraw

```c
void mapmakermain_pageDraw(void *page);
```

Draws the main dialog frame and in the item mode the table of start and drop counts, item counts and group states.

Parameters:

- `page`: Page being drawn.

Note: Quirk: layout offsets differ in the EU build and register pins keep the early US schedule.

### mapmakermain_pageDrawAfter

```c
void mapmakermain_pageDrawAfter(void *page);
```

Draws the page arrows after the page body. In tile mode it also draws the tile preview, and dims the frame area for pages that are not on top.

Parameters:

- `page`: Page being drawn.

### cycleTilePage

```c
void cycleTilePage(void);
```

Switches between the first and second page of tile choices.

### mapmakermain_pageTick

```c
void mapmakermain_pageTick(ColourPage *page);
```

Handles input for the main dialog. Switches edit modes, drives the tile preview, and acts on a confirm press on a tab, tile, palette slot or light type.

Parameters:

- `page`: Page record holding the box array.

Note: Quirk: confirming the selected palette slot opens the colour picker.

### mmStartMainDialog

```c
void mmStartMainDialog(void);
```

Opens the main mapmaker dialog and resets the cursor stack and preview state.

### zoomtile_pageDraw

```c
void zoomtile_pageDraw(void *page);
```

Draws the zoomed tile view with the button help and a popup naming the aimed item.

Parameters:

- `page`: Page being drawn.

### zoomtile_pageTick

```c
void zoomtile_pageTick(ZPage *page);
```

Updates the zoomed tile view. Exit stores the chosen item, otherwise it rotates the tile, ticks the animation, finds the aimed pad and lets the pad action page run.

Parameters:

- `page`: Page record of the view.

### mmStartZoomTileView

```c
void mmStartZoomTileView(ZtObj *o);
```

Opens the zoomed tile view for a placed tile. Sets the starting angle from the tile rotation and starts the zoom in animation.

Parameters:

- `o`: Tile object to show.

Note: Quirk: animation numbers differ in the EU build.

### mmDialogsMake

```c
void mmDialogsMake(void);
```

Seeds the custom palette from the default light palette.

### mmDialogsReset

```c
void mmDialogsReset(void);
```

Resets the dialog state, selecting palette slot 4 and the first tile page, and clears the cursor stack.

---

## Related

- Uses: [mm_dialogs_layout](../../include/mm_dialogs_layout.md)
- Used By: none
- Related Blobs: none
