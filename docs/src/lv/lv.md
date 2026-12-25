<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../joy/joy.md) | [Up](../../Home.md) | [Next](lvsetup.md)

# lv

Source: `src/lv/lv.c`

## Data

### struct LvInfo

```c
struct LvInfo
```

One entry of the level table `lvinfo`.

Behavior:

- Pairs a level number with its name and presentation settings.

Invariants:

- The table ends at an entry without a name.

## Functions

### lvGetNumFromName

```c
int lvGetNumFromName(const char *name);
```

Turns a level name from the command line or menus into its level id.

Behavior:

- Compares the name, ignoring case, with the level table names, localised outside US 1.1.

Parameters:

- `name`: level name or decimal number.

Returns: the level id, or `atoi(name)` when no name matches.

### lvGetNameFromNum

```c
const char *lvGetNameFromNum(int level);
```

Gives the display name of a level.

Behavior:

- Searches the level table. Outside US 1.1 the name is taken in the current language.

Parameters:

- `level`: level id.

Returns: the name, or null when the id is not listed.

### lvGetTuneNum

```c
int lvGetTuneNum(void);
```

Chooses the music track of the current level.

Behavior:

- Reads the level table, or the loaded map file on level 100.

Returns: track number, or 0 for no music.

Note: The `-snd` switch returns 0. A map file's explicit track (MapHeader tune) wins over the default of its tileset 0 to 4.

### lvGetSkyPropNum

```c
int lvGetSkyPropNum(void);
```

Gives the sky prop of the current level.

Behavior:

- Reads the level table.

Returns: sky prop id, or -1 when the level has none or is not listed.

### lvGetGlowTexNum

```c
int lvGetGlowTexNum(void);
```

Gives the glow texture of the current level.

Behavior:

- Reads the level table.

Returns: the table's `glowtex` value, or -1 when the level is not listed.

### lvGetBgCol

```c
u32 lvGetBgCol(void);
```

Gives the background clear colour of the current level.

Behavior:

- Reads the level table.

Returns: packed colour of the level, or 0xff000080 when it is not listed.

### lvRestartBefore

```c
void lvRestartBefore(void);
```

First half of a level restart: rewinds the engine systems that everything else builds on.

Behavior:

- Restarts packfile, animation, memory pool 0, textures, z test, timer, object, prop, character, camera, window, front end, enemy, sound and background light modules.

### lvResetBefore

```c
void lvResetBefore(void);
```

First half of loading a level: resets the engine systems before assets are preloaded.

Behavior:

- Sets `lvgamenum` to 1 on level 101 and 2 elsewhere, then resets the core modules. The memory card module is reset only on levels 102 and 103.

### lvPreload

```c
void lvPreload(void);
```

Queues every asset the level needs before it is set up.

Behavior:

- Preloads text, then the assets of the menu, map maker, loading, credits or game modules by level number, then the level setup assets.

Note: US 1.1 queues its three loading screen textures itself on level 104.

### lvRestartAfter

```c
void lvRestartAfter(void);
```

Second half of a level restart: rewinds the gameplay modules.

Behavior:

- Restarts statistics, text, effects, background, lighting, pads, HUD, weapons, players, music, decals and level sounds, and memory pool 2.

### lvResetAfter

```c
void lvResetAfter(void);
```

Second half of loading a level: brings up the modules that the level type uses.

Behavior:

- Resets text and sound, picks the memory pool and resets either the modules of a front end level (101 to 105) or the full set of gameplay modules.

### lvEnd

```c
void lvEnd(void);
```

Tears the level down.

Behavior:

- Ends music, players and the modules of the level type, then the shared engine modules and memory. The memory card is ended on levels 102 and 103.

### lvTickBefore

```c
void lvTickBefore(void);
```

Runs the frame work that comes before the player updates.

Behavior:

- On gameplay levels ticks pickups, weather, room lists, AI, props, bullets, decals, casings, effects and auto aim. Front end levels tick props only, level 104 nothing.

### lvTickAfter

```c
void lvTickAfter(void);
```

Pointer hazard: Front end levels read `currentplayer`, which MUST be set.

Runs the frame work that comes after the player updates.

Behavior:

- Ticks by level type: front end levels tick the window and, except level 104, animation, props, sound and music. Gameplay levels tick the background, lighting, characters, AI, sound, timer and statistics.

### lvTickPlayer

```c
void lvTickPlayer(void);
```

Updates one local player for this frame.

Behavior:

- Sets up the player's window and front end, then ticks the camera on front end levels, or on gameplay levels the menus, player, HUD, camera, weapons, portal visibility and props.

Note: Button 0x800 or a disconnected pad pauses, and button 0x100 calls `ingamemenuStart`. `currentplayer` MUST be set.

### lvGfx

```c
void lvGfx(void);
```

Pointer hazard: The player's prop and its character record are followed without a null check.

Draws the frame of the current player.

Behavior:

- Updates prop rooms, then draws the screen of a front end level, or on gameplay levels the background, first person guns, effects, debug views that are switched on, HUD and menus. It hides the player's own props while the background draws.

Note: `currentplayer` MUST be set. US 1.1 draws the level 104 loading screen here and a DMA failure banner.
Note: It restores the flags10 words it saved for both held props, but afterwards sets bit 0 of the carried bag or flag prop whatever its earlier value was.

### lvSoundsReset

```c
void lvSoundsReset(void);
```

Starts the ambient loops of a newly loaded level.

Behavior:

- Calls `lvSoundsRestart`.

### lvSoundsRestart

```c
void lvSoundsRestart(void);
```

Places the looping ambient sounds of the levels that have them.

Behavior:

- Starts positioned loops on levels 11, 17 and 21. Other levels get none.

### lvSoundsTick

```c
void lvSoundsTick(void);
```

Per frame hook for level sounds.

Behavior:

- Does nothing.

### lvGetDitherForXLU

```c
int lvGetDitherForXLU(void);
```

Picks the dither mode for translucent geometry.

Behavior:

- Depends only on the level number.

Returns: 1 on level 23, otherwise 2.

---

## Related

- Uses: [chr_layout](../../include/chr_layout.md), [enemy_layout](../../include/enemy_layout.md), [lv_layout](../../include/lv_layout.md), [mm_files](../../include/mm_files.md), [mm_main_layout](../../include/mm_main_layout.md), [player_layout](../../include/player_layout.md), [preload_layout](../../include/preload_layout.md), [prop_layout](../../include/prop_layout.md)
- Used By: none
- Related Blobs: none
