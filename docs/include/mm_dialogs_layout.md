<!-- cakeunbake:generated, do not edit by hand -->

[Prev](misc_layout.md) | [Up](../Home.md) | [Next](mm_draw_layout.md)

# mm_dialogs_layout

Source: `include/mm_dialogs_layout.h`

## Data

### struct DialogFrontState

```c
struct DialogFrontState
```

The current front end record as the map maker dialogs use it: page stack, input mode flags and pointer position.

Behavior:

- The type of the global front in mm_dialogs.c, an overlay on the front end's per player record. The dialogs change the flags, pointer position and page count; the storage belongs to the front end.

### struct MmPadIcon

```c
struct MmPadIcon
```

View of a pad marker prop that reaches its model instance so that the marker model can be swapped.

Behavior:

- mmSetpadicon casts PadInfo::prop to this and stores one of iconobs through slot. The prop belongs to the prop system.

### struct ZoomProp

```c
struct ZoomProp
```

Prop fields that the tile preview writes to place, spin and show the tile model, pad markers and aim circle.

Behavior:

- An overlay on props created with propNew by zoomtileReset and mmMakepadinfo. The prop system owns them; mm_dialogs rewrites these fields every tick.

### struct ZoomPlayer

```c
struct ZoomPlayer
```

Player record seen for its two camera matrices, used to project pad markers to the screen.

Behavior:

- The type of currentplayer in mm_dialogs.c; findHighlightPad reads it. The player system owns the record and matrices.

### enum CursorType

```c
enum CursorType
```

Cursor image number of the map maker pointer.

Behavior:

- The type of mmcursor and CursorPos::type; the value is passed to guiDrawImage, and mmDrawCursor offsets the image by a hotspot chosen from it. Values other than the named one (0 to 9) also occur.

### struct CursorPos

```c
struct CursorPos
```

Pointer hazard: A push can leave the stack position at 10, and a pop from there writes entry 10, one past the array.

A saved pointer position and cursor image.

Behavior:

- Elements of the 10 entry cursorstack. mmPushCursorPos and mmPopCursorPos save and restore the dialog pointer between editing contexts.

### struct Tile

```c
struct Tile
```

Built in map maker tile as the dialogs see it: footprint, level count, cell data and next rotation.

Behavior:

- tileset1 is static data; mmLoadTiles fixes up the row pointers and allocates the rotated copies in the tile arena. The dialogs use the size to frame previews and lay out buttons.

### struct MmPalette

```c
struct MmPalette
```

The sixteen light colours of the map maker, copied as one block.

Behavior:

- lightpalette holds the defaults; mmDialogsMake and the reset button copy it over custompalette by casting to this type.

### struct NtInfo

```c
struct NtInfo
```

Style shared by dialog text boxes: layout flags and colours.

Behavior:

- Static globals such as nt_center and nt_liston; NtBox::info points at one and drawNeattext reads it. Never allocated or freed.

### struct NtBox

```c
struct NtBox
```

A front end box as the map maker dialogs fill and draw it: rectangle, draw callback, text and style.

Behavior:

- makebox initialises each one in the page's box array, which the front end owns; makedialog and makecolourdialog rebuild them every tick. The same record is MenusBox, so text and info occupy its item and text words.

### struct NtFont

```c
struct NtFont
```

Font record seen only for its line height.

Behavior:

- The type of curfont in mm_dialogs.c, owned by the text system; drawNeattext uses it to centre text vertically.

### struct NtWindow

```c
struct NtWindow
```

The global screen window as the map maker dialogs read it: bounds, centre and size in pixels.

Behavior:

- The type mm_dialogs.h gives window, which window.c defines and fills. Used to place boxes and project pad markers.

### struct CursorBox

```c
struct CursorBox
```

The focused front end box as the map maker cursor sees it, used to frame it.

Behavior:

- mmDrawCursor, installed as the front end's cursor callback, receives it or null. The box belongs to the front end.

### struct PadInfo

```c
struct PadInfo
```

An item pad of the tile shown in the zoomed preview, with its marker prop and last preview position.

Behavior:

- padinfo holds 64 entries, cleared by zoomtilePreload. mmMakepadinfo fills numpadinfo of them from the tile's pad file, creating a marker prop once per slot; aimpadinfo points at the one under the pointer. padrec points into the loaded file; the prop system owns prop.

### struct ZtPropDef

```c
struct ZtPropDef
```

View of a prop table entry that reaches the loaded model and model file of the marker props.

Behavior:

- proptable is the prop system's static table. zoomtileReset loads entries 234 to 245 when ob is null and keeps the pointer.

### struct ZtPreload

```c
struct ZtPreload
```

Pointer hazard: The lookup result is not checked for null; the file MUST have been queued by zoomtilePreload.

Preload entry of a tile pad file, seen for the loaded data pointer.

Behavior:

- zoomtileReset casts the result of preloadGetFile to this and caches data in tilepaddata. The preload system owns both.

### struct SpiItem

```c
struct SpiItem
```

Placed map item as the preview reads it: the pad it sits on and its type.

Behavior:

- objFindItem returns a pointer into the items of a map object; the map maker owns it. Read only here.

### struct GuiVtx

```c
struct GuiVtx
```

Untextured vertex of a shaded triangle strip: colour and screen position.

Behavior:

- drawColourslide builds four on the stack and passes them to dlDrawTriangleStrip.

### struct ColourPage

```c
struct ColourPage
```

An open map maker dialog page as its tick function sees it: focused id and box array.

Behavior:

- A view of the front end's page record, used by the main dialog and the colour picker ticks, which rebuild the boxes and store the count. The front end owns the record and boxes.

### struct ColourBox

```c
struct ColourBox
```

Front end box seen for its rectangle and id by the tile and palette swatch draw callbacks.

Behavior:

- Passed to drawSelectbrick and drawColourbox by the front end, which owns it.

### struct Brick

```c
struct Brick
```

Stand-in map object used to draw a tile choice with the map's tile drawing code; only the level is set.

Behavior:

- drawSelectbrick builds one on the stack and passes it to mmDrawTile, and saves and nulls mapobjects through pointers of this type while doing so.

Note: All words other than level are left uninitialised.

### struct ZtItemDef

```c
struct ZtItemDef
```

Entry of the map item definition table, seen for the item's name. The name is a pointer on US 1.1 and a string number elsewhere.

Behavior:

- itemdefs is static data; the dialog summary and the zoomed view read names from it. Other map maker units view the same table with their own types.

### struct StartLabel

```c
struct StartLabel
```

One value and caption pair of the start weapon choice table.

Behavior:

- disp_padactstart is static data; the item mode summary reads the captions of its first five entries.

### struct ZPI

```c
struct ZPI (typedef ZPage)
```

The zoomed tile view's page record as its tick function sees it.

Behavior:

- A view of the front end's 16-byte page record, passed to zoomtilePageTick and forwarded to padactPageTick.

### struct ZtObj

```c
struct ZtObj
```

A placed map tile object as the zoomed view needs it: rotation and tile shape.

Behavior:

- mmStartZoomTileView receives the highlighted map object, keeps it in zoomtileobj and derives the preview tile and starting angle. The map maker owns the object.

## Functions

None.

---

## Related

- Uses: [mm_types](mm_types.md)
- Used By: [include/mm_menus](mm_menus.md), [mm_dialogs](../src/mapmaker/mm_dialogs.md)
- Related Blobs: none
