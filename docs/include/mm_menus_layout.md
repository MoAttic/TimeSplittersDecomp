<!-- cakeunbake:generated, do not edit by hand -->

[Prev](mm_main_layout.md) | [Up](../Home.md) | [Next](mm_objs_layout.md)

# mm_menus_layout

Source: `include/mm_menus_layout.h`

## Data

### struct ZoomBox

```c
struct ZoomBox
```

View of one animated zoom box of the front end, giving the current frame rectangle and the frames left in its opening animation.

Behavior:

- Overlays the static zoomboxes array owned by zoombox.c (same records as ZoomboxState). mmStartMessage starts box 0 with zoomboxInit; mm_menus.c only reads it, to place the message text and to limit the mouse to the box while the message page is open.

### struct EditorMenuEntry

```c
struct EditorMenuEntry
```

One item of a static map editor menu: its label and position, focus id, behaviour flags, linked data and the focus targets for the four directions.

Behavior:

- Defined in the module's static data and laid out directly after a menu or list header; never allocated or freed. The same 32 byte records are read as IIt when boxes are built and as front end menu items by menuitem. Tick functions change itemflags to enable or disable items.

### struct EditorPage

```c
struct EditorPage
```

View of one open front end page slot as the map editor menu callbacks see it: definition, focused item and the boxes built this frame.

Behavior:

- The slot belongs to the player's front end page stack (Page in front_layout.h). frontTick rebuilds boxes and boxCount before and during the tick callback; the editor's tick functions fill the boxes and set the count, and the draw functions read it.

### struct EditorFrontCtl

```c
struct EditorFrontCtl
```

View of the current player's front end state (FrontDef) used by the map editor menus: page stack, input flags and the overlay draw callback.

Behavior:

- Reached through the global front pointer; the front end core owns and resets it. The editor reads input pulses, closes pages by decrementing numpages and switches pointer mode through flags.

### struct EditorWinGeom

```c
struct EditorWinGeom
```

View of the global screen window giving the origin and centre used to place editor menu graphics.

Behavior:

- Overlays the window global of the front end; mm_menus.c only reads it, adding the origin to box coordinates before drawing and centring message boxes and scroll arrows. One further read at byte offset 20 is made through the window_w macro, which is y_or_pad and not a width.

### struct MmTextBox

```c
struct MmTextBox
```

View of the current on-screen keyboard state giving its result flags and title.

Behavior:

- Reached through the textbox pointer that stringeditSet points at one of textbox.c's static records. The map editor sets the title after stringeditStart and polls the two result flags each tick.

### struct TextBox

```c
struct TextBox
```

View of a front end box as built for a menu item, read by the item draw functions.

Behavior:

- menuitemmake fills the box (through IBx) each frame in the page's box pool and frontGfx passes it to drawMenuItem; it lives until the pool is rebuilt.

### struct MenuChoice

```c
struct MenuChoice
```

One named value of a menu variable: the value and the text shown for it.

Behavior:

- Entries of the static display tables hung from MenuValue.choices (the same records as GVDisp). drawMenuItem scans the table to size the value field; an entry with a null label ends it.

Note: Outside US 1.1 some labels are string table indices below 1246. gvGetStringValue translates them, but drawMenuItem measures labels without translating when leftOffset is 0, so such a variable MUST use string addresses or a non zero leftOffset.

### struct MenuValue

```c
struct MenuValue
```

A menu variable as the item renderer sees it: current value, range, names and fixed layout of the value text and its arrows.

Behavior:

- Static records defined with the menus and pointed to by EditorMenuEntry.data for value items. They share the leading words with GvVal and FrontGameVar; drawMenuItem only reads them.

### struct FrontBox

```c
struct FrontBox
```

The rectangle of a front end box, as returned by frontGetBox to the editor draw functions.

Behavior:

- A read only view of a box in the player's pool, valid only for the frame that built it; used to place highlight bars, pointer icons and mode icons beside an item.

### struct MenuBox

```c
struct MenuBox
```

View of the header of a scrolling menu list as menutick uses it to keep the focused item in view.

Behavior:

- isinlist returns the static list block that holds the focused id; the item records follow the header. The same header is read as EditorMenuBlock when its boxes are built.

### struct GvVal

```c
struct GvVal
```

The leading words of an adjustable menu variable: current value, range and behaviour bits.

Behavior:

- Static records such as gv_tune and the pad action variables (FrontGameVar in full). menutick changes them with gvSetValue on left and right; the pad action page and the tune functions read the value.

### struct IBx

```c
struct IBx
```

A front end box as the editor writes it: rectangle, focus id, draw callback and the item and label it shows.

Behavior:

- Filled by makebox and menuitemmake into the player's box pool while a page tick runs, and rebuilt every frame. Same 24 byte layout as Box in front_layout.h.

### struct IIt

```c
struct IIt
```

A menu item definition as the box builder reads it: label, position offsets, id, flags and linked data.

Behavior:

- The same static 32 byte records as EditorMenuEntry, following a menu or list header. The test map page rewrites text with the game mode names each tick.

### struct IPt

```c
struct IPt
```

A pen position in pixels used while stacking menu item boxes.

Behavior:

- A stack local of menumake, menulistmake and rollmenumake, set from the menu origin and item offsets and passed to menuitemmake.

### struct EditorMenuBlock

```c
struct EditorMenuBlock
```

Header of a scrolling list inside a menu, followed by its item definitions.

Behavior:

- Static data referenced by the data pointer of a list item. menulistmake builds boxes for the visible rows starting at the player's scroll index; menutick updates that index through the MenuBox view.

### struct MenuLayout

```c
struct MenuLayout
```

Header of a static map editor menu: item count and origin, followed by the item definitions.

Behavior:

- menumake expands the items into boxes each frame, and rollmenumake walks them to enable only the focused one (used for the pad action menu).

### struct MmStr12

```c
struct MmStr12
```

A 12 byte block used to copy the default map name by structure assignment.

Behavior:

- Used once: mmenterdescPageTick copies mmUnnamedMap over mapname when the map has no name.

### struct MapFileMenu

```c
struct MapFileMenu
```

Header of the load and save file list menu, giving its item count and screen origin.

Behavior:

- The static mapfile_menu block, followed by room for FileItem entries. mapfilePageTick rebuilds the entries and count when the list changes; the draw code places its frame and arrows from x and y.

### struct FileBox

```c
struct FileBox
```

View of a front end box used to place file list highlights and time stamps.

Behavior:

- mapfilePageDraw gets the box with id 1 and steps through consecutive boxes, one per shown file, relying on the 24 byte stride of the box pool.

### struct PadObject

```c
struct PadObject
```

View of a placed map object that exposes only its item list and list link.

Behavior:

- Overlays the 60 byte MMObj records of the object pool, reached through mapobjects and zoomtileobj. The pad action page walks all objects to count items per group and adds or removes items on the zoomed tile; mm_objs.c owns the records.

### struct PadItem

```c
struct PadItem
```

View of one item placed on a tile pad: which pad it is on and its item type.

Behavior:

- Returned by objFindItem and mmNewItem (MMItem records from the fixed item pool); mm_objs.c allocates and frees them. The pad action page reads the type to preselect the menu.

### struct EditorPadSlot

```c
struct EditorPadSlot
```

Pointer hazard: aimpadinfo is null when nothing is aimed at; padactPageTick checks it on the load path but dereferences it on the set and remove paths without a check.

View of the tile pad the player is aiming at, giving access to its pad record.

Behavior:

- aimpadinfo points at an entry of the static padinfo table of the zoomed tile view, or is null; mm_dialogs.c sets it each frame and owns the table and the record.

### struct ItemDef

```c
struct ItemDef
```

Original bug: padactPageTick starts the previous type at -1 and subtracts it from the group counts when it is non zero, so placing on an empty pad reads itemdefs[-1] and decrements counts outside its 10 entries, while replacing item type 0 is not subtracted.

Static description of one placeable pad item type: name, limit group, map colour and prop.

Behavior:

- Entries of the constant itemdefs table, indexed by item type. mm_menus.c reads only group, to enforce itemgrouplimits; other modules read the same records as ObjItemRec, ZtItemDef and LvItemDef.

### struct MapResetParms

```c
struct MapResetParms
```

Game parameter block used to leave the map editor through a deferred game reset.

Behavior:

- A zeroed stack local of exitmapmaker with only the level set, passed to gameDeferedReset.

## Functions

None.

---

## Related

- Uses: none
- Used By: [mm_menus](../src/mapmaker/mm_menus.md)
- Related Blobs: none
