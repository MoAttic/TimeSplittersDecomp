<!-- cakeunbake:generated, do not edit by hand -->

[Prev](lv.md) | [Up](../../Home.md) | [Next](../mapmaker/mm_dialogs.md)

# lvsetup

Source: `src/lv/lvsetup.c`

## Data

### struct LvChunk

```c
struct LvChunk
```

No docblock yet.

### struct LvItemDef

```c
struct LvItemDef
```

No docblock yet.

### struct TileRef

```c
struct TileRef
```

No docblock yet.

### struct TileProp

```c
struct TileProp
```

No docblock yet.

### struct LvGunCombo

```c
struct LvGunCombo
```

No docblock yet.

### struct LvPad

```c
struct LvPad
```

No docblock yet.

## Functions

### lvTileSetLevelPreload

```c
void lvTileSetLevelPreload(void);
```

Walks the loaded tile set level file and queues the textures its tiles use.

### lvAllocTileSetSetup

```c
void lvAllocTileSetSetup(LvTileSetSetup *s);
```

Counts the chunks of the loaded tile set file and sizes the setup buffers for it.

Parameters:

- `s`: Setup structure to fill.

### lvCreateTileSetSetup

```c
void lvCreateTileSetSetup(LvTileSetSetup *s);
```

Builds the setup of a tile set level from the chunks of the loaded file.

Parameters:

- `s`: Setup structure to fill.

### lvGetLevelChrTypeNums

```c
int *lvGetLevelChrTypeNums(int level);
```

Gets the list of character types allowed in a level.

Parameters:

- `level`: Level id.

Returns: Pointer to the character preset list.

Note: A special challenge setting overrides the level list.

### lvGetChrTypeNumFromSetup

```c
void lvGetChrTypeNumFromSetup(int slot, int *selected, int *levelDefault);
```

Looks up the character type chosen in the current game setup, and the default of the level.

Parameters:

- `slot`: Slot in the setup.
- `selected`: Receives the chosen type, or -1 when the setup picks none.
- `levelDefault`: Receives the default type of the level.

### lvGetGunComboNums

```c
int lvGetGunComboNums(int param0);
```

Gets the list of five gun combos for the current game mode.

Parameters:

- `param0`: Unused.

Returns: Pointer to the combo number list.

Note: The cheat mode may change the list.

### lvIsValidGunCombo

```c
int lvIsValidGunCombo(int combo, int param1);
```

Tells whether a gun combo is in the list of the current mode.

Parameters:

- `combo`: Combo number to test.
- `param1`: Unused.

Returns: 1 when listed, else 0.

### lvGetARCADESetup

```c
void *lvGetARCADESetup(int level);
```

Gets the arcade mode setup table of a level.

Parameters:

- `level`: Level id.

Returns: Setup table, or null when the level has none.

### lvGetSTORYSetup

```c
void *lvGetSTORYSetup(int level);
```

Gets the story mode setup table of a level.

Parameters:

- `level`: Level id.

Returns: Setup table, or null when the level has none.

### lvGetLevelSetup

```c
void *lvGetLevelSetup(int level);
```

Gets the setup table of a level for the current game mode.

Parameters:

- `level`: Level id.

Returns: Setup table, or null when the level has none.

### lvGetPropNum

```c
int lvGetPropNum(int propid);
```

Resolves a setup prop id, which may be an indirect id, to a real prop number.

Parameters:

- `propid`: Prop id from the setup, negative for an indirect lookup.

Returns: Prop number.

Note: Level 100 reads indirect ids from the loaded map file.

### lvGetRandomLastStandNPC

```c
LastStandSpawn *lvGetRandomLastStandNPC(int group);
```

Picks a random spawn for a Last Stand wave from a group.

Parameters:

- `group`: Spawn group.

Returns: Chosen spawn entry, or null when the group has none.

### lvGetRandomPad

```c
int lvGetRandomPad(int chr, int input);
```

Picks a random spawn pad that fits the flags and is not already used by another character.

Parameters:

- `chr`: Address of the character info of the spawning character, passed as an int.
- `input`: Required spawn flag bits.

Returns: Pad number.

Note: Falls back to any pad when the level has no spawn list or none fits.

### lvGetRandomPlayerSpawn

```c
int lvGetRandomPlayerSpawn(int param0);
```

Picks a random spawn pad for a player.

Parameters:

- `param0`: Address of the character info of the player, passed as an int.

Returns: Pad number.

### lvGetRandomAiSpawn

```c
int lvGetRandomAiSpawn(int param0);
```

Picks a random spawn pad for an AI character.

Parameters:

- `param0`: Address of the character info of the character, passed as an int.

Returns: Pad number.

### lvGetRandomPadExtref

```c
int lvGetRandomPadExtref(int flags, float *pos);
```

Picks a random pad within distance limits of a position.

Parameters:

- `flags`: Flags carrying the minimum distance in the low byte and maximum in the next byte.
- `pos`: Reference position.

Returns: Pad external reference number.

### lvGetPseudoRandomPadExtref

```c
int lvGetPseudoRandomPadExtref(int flags);
```

Picks a pad by distance limits and the position and facing of the players, so a spawn avoids their view.

Parameters:

- `flags`: Flags carrying the distance limits and player reference.

Returns: Pad external reference number.

### lvGetPadExtrefFromData

```c
int lvGetPadExtrefFromData(int data);
```

Resolves a setup data value to a pad reference.

Parameters:

- `data`: Pad reference, or a negative value for a random pick.

Returns: Pad external reference number.

### lvLevelSetPadNumbers

```c
void lvLevelSetPadNumbers(void);
```

Fills the pad number of each setup prop from its external reference.

### setupProp

```c
void setupProp(LvsetupLvSetupProp *p);
```

Creates a prop from a setup entry, with special handling for special and water props.

Parameters:

- `p`: Setup entry to create.

### lvCheckCreateFlags

```c
int lvCheckCreateFlags(unsigned int flags);
```

Tells whether a setup entry is active for the current game mode.

Parameters:

- `flags`: Create flag bits of the entry.

Returns: 1 when the entry applies, else 0.

### lvCheckCreateFlagsChallenge

```c
int lvCheckCreateFlagsChallenge(unsigned int flags);
```

Tells whether a setup entry is active in a challenge.

Parameters:

- `flags`: Create flag bits of the entry.

Returns: 1 when bit 0x200 is set, else 0.

### lvLevelSetupPreload

```c
void lvLevelSetupPreload(void);
```

Queues the assets that the level setup of the current level needs.

Note: Does nothing for the menu, demo and special levels.

### lvLevelSetup

```c
void lvLevelSetup(void);
```

Creates the props, enemies and pads of the current level from its setup table.

Note: Does nothing for the menu, demo and special levels.

### lvGetOverseerState

```c
int lvGetOverseerState(void);
```

Tells whether the current level has an overseer.

Returns: 1 for levels 2 and 23, else 0.

### lvGetOverseerBackSleepTime

```c
float lvGetOverseerBackSleepTime(void);
```

Gets the overseer sleep time of the current level.

Returns: Seconds, 6 for level 23, 1.5 for level 2 and 0 otherwise.

### lvInitStoryState

```c
void lvInitStoryState(void);
```

Sets the starting doors, links and story flags of the current story level.

---

## Related

- Uses: [lvsetup_layout](../../include/lvsetup_layout.md), [include/pad](../../include/pad.md)
- Used By: none
- Related Blobs: none
