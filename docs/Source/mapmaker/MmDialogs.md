<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Lvsetup) | [Up](Home) | [Next](MmDraw)

# MmDialogs

Source: `src/mapmaker/mm_dialogs.c`

## Data

### struct DialogFrontState

```c
struct DialogFrontState
```

No docblock yet.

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

### struct ZoomProp

```c
struct ZoomProp
```

No docblock yet.

### struct ZoomPlayer

```c
struct ZoomPlayer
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

No docblock yet.

### mmDialogsGetCurLightColRGB

```c
int mmDialogsGetCurLightColRGB(void);
```

No docblock yet.

### draw_neattext

```c
void draw_neattext(NtBox *b);
```

No docblock yet.

### exitDialogs

```c
void exitDialogs(void);
```

No docblock yet.

### mmResetCursorPos

```c
void mmResetCursorPos(void);
```

No docblock yet.

### mmPushCursorPos

```c
void mmPushCursorPos(void);
```

No docblock yet.

### mmPopCursorPos

```c
void mmPopCursorPos(void);
```

No docblock yet.

### mmDrawCursor

```c
void mmDrawCursor(CursorBox *box);
```

No docblock yet.

### zoomtilePreload

```c
void zoomtilePreload(void);
```

No docblock yet.

### zoomtileReset

```c
void zoomtileReset(void);
```

No docblock yet.

### mm_makepadinfo

```c
void mm_makepadinfo(int n);
```

No docblock yet.

### mm_setpadicon

```c
void mm_setpadicon(int **z);
```

No docblock yet.

### zoomtileWindow

```c
void zoomtileWindow(int x, int y, int w);
```

No docblock yet.

### zoomtileWindowDest

```c
void zoomtileWindowDest(int x, int y, int w, int frames);
```

No docblock yet.

### zoomtileWindowTick

```c
void zoomtileWindowTick(void);
```

No docblock yet.

### zoomtileZoomed

```c
int zoomtileZoomed(void);
```

No docblock yet.

### zoomtileSizeToDist

```c
float zoomtileSizeToDist(int type);
```

No docblock yet.

### zoomtileTick

```c
void zoomtileTick(void);
```

No docblock yet.

### findHighlightPad

```c
void findHighlightPad(void);
```

No docblock yet.

### zoomtileGfx

```c
void zoomtileGfx(void);
```

No docblock yet.

### rotateMiniTile

```c
void rotateMiniTile(void);
```

No docblock yet.

### draw_colourwheel

```c
void draw_colourwheel(NtBox *b);
```

No docblock yet.

### draw_colourslide

```c
void draw_colourslide(NtBox *b);
```

No docblock yet.

### makecolourdialog

```c
int makecolourdialog(NtBox *b);
```

No docblock yet.

### mapmakercolour_pageDraw

```c
void mapmakercolour_pageDraw(void);
```

No docblock yet.

### mapmakercolour_pageTick

```c
void mapmakercolour_pageTick(ColourPage *page);
```

No docblock yet.

### draw_selectbrick

```c
void draw_selectbrick(ColourBox *b);
```

No docblock yet.

### draw_colourbox

```c
void draw_colourbox(ColourBox *b);
```

No docblock yet.

### makedialog

```c
int makedialog(ColourPage *page, NtBox *b);
```

No docblock yet.

### mapmakermain_pageDraw

```c
void mapmakermain_pageDraw(void *page);
```

No docblock yet.

### mapmakermain_pageDrawAfter

```c
void mapmakermain_pageDrawAfter(void *page);
```

No docblock yet.

### cycleTilePage

```c
void cycleTilePage(void);
```

No docblock yet.

### mapmakermain_pageTick

```c
void mapmakermain_pageTick(ColourPage *page);
```

No docblock yet.

### mmStartMainDialog

```c
void mmStartMainDialog(void);
```

No docblock yet.

### zoomtile_pageDraw

```c
void zoomtile_pageDraw(void *page);
```

No docblock yet.

### zoomtile_pageTick

```c
void zoomtile_pageTick(ZPage *page);
```

No docblock yet.

### mmStartZoomTileView

```c
void mmStartZoomTileView(ZtObj *o);
```

No docblock yet.

### mmDialogsMake

```c
void mmDialogsMake(void);
```

No docblock yet.

### mmDialogsReset

```c
void mmDialogsReset(void);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
