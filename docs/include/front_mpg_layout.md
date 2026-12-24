<!-- cakeunbake:generated, do not edit by hand -->

[Prev](front_layout.md) | [Up](../Home.md) | [Next](frontfx_layout.md)

# front_mpg_layout

Source: `include/front_mpg_layout.h`

## Data

### struct PageDef40

```c
struct PageDef40
```

40-byte record used by the multiplayer front end both as a page definition and as the state of a message zoom box.

Behavior:

- Page definitions are static globals of which frontTick and frontGfx use only the first 16 bytes. The zoomboxes array, owned by zoombox.c as ZoomboxState, is read through this type to place message text.

Note: The member names describe neither use exactly. For a zoom box, tick, draw, firstbox with reservedA, and reservedC are its target rectangle x0, y0, x1, y1, and reserved10 is its fill colour.

### struct PageInfo

```c
struct PageInfo
```

One entry of a player's open page stack, the multiplayer view of a front end Page.

Behavior:

- Filled by frontTick from the definition requested with frontPageSet; lives in static page storage while the page is open. Page tick and draw functions receive it.

### struct FrontState

```c
struct FrontState
```

Per-player front end state, the multiplayer view of FrontDef.

Behavior:

- The front global points at one of four static records; frontSet switches players. frontControlsTick refreshes the input fields each tick.

### struct MsgBox

```c
struct MsgBox
```

Message box of one player: its text, wait function and result.

Behavior:

- Static, one per player. frontStartMessage fills it and opens message_page; messagePageTick polls func until it returns nonzero and then closes the page.

### struct MpgState

```c
struct MpgState
```

Global state of the multiplayer front end: mode selection, progress of memory card work and match choices.

Behavior:

- The single mpg object, zeroed by frontmpgMake at boot. It survives matches so that the menu returns to the last mode.

### struct CharData

```c
struct CharData
```

Front end view of a preview character's data block, holding its number and facing.

Behavior:

- Reached through CharProp.chr; the block is owned by the character prop created by chrNew.

### struct FrontAnimState

```c
struct FrontAnimState
```

View of the record at offset 0x58 of an object instance, of which the front end reads one mode word.

Behavior:

- Reached through FrontAnimOb.state on a preview character; read only.

### struct FrontAnimOb

```c
struct FrontAnimOb
```

Front end view of the object instance of a preview character, weapon or stage prop.

Behavior:

- Created with the prop by obInstNew. animTick reads the animation position and adjusts speed and part visibility.

### struct CharProp

```c
struct CharProp
```

Front end overlay of a Prop used for the preview character, its weapons and its stage prop.

Behavior:

- Created by chrNew or propNew, deleted with propDelete when the choice changes. The front end poses these props in front of the camera.

### struct WindowInfo

```c
struct WindowInfo
```

View of the current drawing window: its edges, centre and narrow screen flags.

Behavior:

- The global window, updated by windowSet for each split screen viewport and read for layout and clipping.

### struct FontInfo

```c
struct FontInfo
```

View of the current text font giving its line height.

Behavior:

- curfont points into the static font table of text.c and is changed by textSelect.

### struct ChallengeSetup

```c
struct ChallengeSetup
```

Front end view of one challenge definition.

Behavior:

- A static table entry returned by challengeGetSetupNum; read only, used to show the challenge and build its match parameters.

### struct FrontMpgChrDef

```c
struct FrontMpgChrDef
```

Front end view of one 48-byte character definition.

Behavior:

- Entry of the static chrs table, indexed by character number; read only.

### struct GameVarUnits

```c
struct GameVarUnits
```

Editable menu option with an optional unit label, a view of the front end MenuVariable.

Behavior:

- Static option variables, shown and stepped by menu items that have itemflags bit 2; gameoptions are copied to and from GmOptions per game mode.

### struct GameParams

```c
struct GameParams
```

Front end view of the 112-byte match parameters handed to gameDeferedReset.

Behavior:

- The gameparms global is zeroed by frontmpgReset and filled by frontmpgStartGame; the arcade page builds a local one for the map editor. It aliases GameGameParms.

### struct MpgSignon

```c
struct MpgSignon
```

One 2936-byte player profile: name followed by preferences, settings and statistics.

Behavior:

- Records of the signonarray list of 144 profiles and of the 16 slots in a memory card profile file, copied whole between them.

### struct FrontStageCamera

```c
struct FrontStageCamera
```

Front end view of the current player record, giving the camera pose and matrices.

Behavior:

- currentplayer is read to place preview props ahead of the camera and to rebuild the two player split projection.

### struct SignonFile

```c
struct SignonFile
```

Layout of the profile file image in the memory card buffer.

Behavior:

- Overlays signon_buf, allocated at each front end visit. The image is validated with memcardFileCheck, edited in place, restamped with memcardFileMakeCRC and saved.

### struct FrontStage

```c
struct FrontStage
```

Front end overlay of the backdrop prop (id 497) behind a player's preview character.

Behavior:

- Created on demand by fxCreateStage and kept in the stage array; positioned in front of the camera.

### struct LifeStats

```c
struct LifeStats
```

One 396-byte lifetime statistics record of a profile.

Behavior:

- A profile keeps three, for story, arcade and challenge play; statsAddToLife adds each finished match. The statistics page builds a temporary overall sum on the stack.

### struct StatsOption

```c
struct StatsOption
```

Selector option of the statistics page, a view of a MenuVariable with a choice table.

Behavior:

- Static variables gv_statsplayer, gv_statstype and gv_statscat, stepped by the statistics menu and read while drawing.

### struct GunCombo

```c
struct GunCombo
```

Gun combination record, of which the front end reads the name.

Behavior:

- Entries of the static guncombos table, indexed by combo number; other modules view the same records with the gun fields.

### struct FrontMpgMenuItem

```c
struct FrontMpgMenuItem
```

One item of a multiplayer menu, a view of MenusMenuItem.

Behavior:

- Static data following a MenuDef header or a list header. Page ticks patch text, position and flags at run time; stdMenumake turns items into boxes.

### struct MenuDef

```c
struct MenuDef
```

Header of a multiplayer menu: item count and screen origin.

Behavior:

- Static data immediately followed by its items. Page ticks pass it to menutick and stdMenumake; some change count or y first.

### struct FrontMpgGvVal

```c
struct FrontMpgGvVal
```

Value and range part of a menu option variable, as edited by menu items.

Behavior:

- The head of each front end option variable; gvSetValue applies the range and calls the change callback that follows it.

### struct MTreeEntry

```c
struct MTreeEntry
```

One level of the menu breadcrumb stack: its title and page definition.

Behavior:

- Entries of the mtree array up to mtreepos. pageIn pushes, pageOut pops and reopens the definition below; makemtreeTitle joins the titles.

### struct GsDisplay

```c
struct GsDisplay
```

Bit field layout of the GS DISPLAY register.

Behavior:

- Part of GsDispEnv; the screen position option rewrites DX.

### struct GsDispEnv

```c
struct GsDispEnv
```

GS display environment: the privileged register values of one displayed frame.

Behavior:

- Read through DispDB over the global db buffers; only the DISPLAY value is modified here.

### struct DispDB

```c
struct DispDB
```

View of the global display double buffer exposing its two display environments.

Behavior:

- displayOffsetXOnChange casts db to it so both buffers move together.

### struct SplitMsg

```c
struct SplitMsg
```

Prompt shown to one player over the split screen sign on or stats pages.

Behavior:

- Static, one per player. splitMessageStart fills it, splitMessageTick waits for an answer and splitMessageClear frees it.

### struct StoryEntry

```c
struct StoryEntry
```

One story level: its title, level number and the two playable characters.

Behavior:

- Entries of the static storydata table, indexed 0 to 8; read only. unlock.c views the same records as UnlockStoryEntry.

### struct ChrSelSlot

```c
struct ChrSelSlot
```

One of the 10 bot slots of the arcade character set.

Behavior:

- The static chrsel array, initialised by frontmpgMake, edited on the character set page and read when a match starts.

### struct GmOptions

```c
struct GmOptions
```

Saved option values of one arcade game mode.

Behavior:

- Eight static records indexed by game mode; gameoptionsMake sets defaults, getGameModeOptions and storeGameModeOptions copy them to and from the option variables.

### struct MpgSignonInfo

```c
struct MpgSignonInfo
```

Storage location of one profile in the main list.

Behavior:

- The signoninfo array runs parallel to signonarray and is maintained by signon.c.

### struct WeaponSetUnlock

```c
struct WeaponSetUnlock
```

Stack copy of an unlock definition passed to unlockedEx.

Behavior:

- Copied from constant templates by weaponsetAvail and storyDifficultyAvail; the latter fills in the level and difficulty.

### struct FrontGfxTag

```c
struct FrontGfxTag
```

16-byte DMA tag appended to the display list to upload data.

Behavior:

- setWindow fills the tag at gfxtag and advances it, to send a new projection matrix for two player split screen.

### struct WeaponColours

```c
struct WeaponColours
```

Background colours of the five rows of the weapon set list.

Behavior:

- weaponsPageDraw copies the constant weaponColours to the stack.

### struct GameModeData

```c
struct GameModeData
```

Name and map requirements of one arcade game mode.

Behavior:

- Static table indexed by game mode; read only.

### struct CheatList

```c
struct CheatList
```

Header of a scrolling menu list, a view of MenuList.

Behavior:

- Static data immediately followed by its items. Ticks update the row counts; draw code reads the position and scroll to place arrows and rows.

### struct CheatDef

```c
struct CheatDef
```

One of the 15 cheats: its name, the modes it applies to and its unlock condition.

Behavior:

- The static cheatdefs table; bit n of the cheat masks refers to entry n.

### struct MapEntry

```c
struct MapEntry
```

Directory entry of one saved map.

Behavior:

- Stored inside MapDirectory; the chosen one is copied to entryinfo for loading.

### struct MapDirectory

```c
struct MapDirectory
```

Directory at the start of the memory card map file.

Behavior:

- Buffer mapdir1, allocated by mmfile.c (which views it as FileDirTable); loaded once and then kept while state is nonzero.

### struct StatsDisplay

```c
struct StatsDisplay
```

One choice of a menu selector: a value and its label.

Behavior:

- Entries of static choice tables filled by the statistics page and at front end setup; a null label ends a table.

## Functions

None.

---

## Related

- Uses: none
- Used By: [front_mpg](../src/front/front_mpg.md)
- Related Blobs: none
