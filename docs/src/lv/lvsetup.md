<!-- cakeunbake:generated, do not edit by hand -->

[Prev](lv.md) | [Up](../../Home.md) | [Next](../mapmaker/mm_dialogs.md)

# lvsetup

Source: `src/lv/lvsetup.c`

## Data

### struct LvChunk

```c
struct LvChunk
```

Header of one chunk of a map maker level file in `mmtempbuffer`.

Behavior:

- Names the data that follows and gives its length.

### struct TileRef

```c
struct TileRef
```

Setup record that places a pad reference built from a tile item.

Behavior:

- Written by `lvCreateTileSetSetup` for item types 0 to 4.

### struct TileProp

```c
struct TileProp
```

Setup record that places a prop or pickup built from a tile item.

Behavior:

- Written by `lvCreateTileSetSetup` for item types 5 to 19.

## Functions

### lvTileSetLevelPreload

```c
void lvTileSetLevelPreload(void);
```

Queues the prop models that the items of a map maker level need.

Behavior:

- Walks the tile chunks in `mmtempbuffer` and preloads the model of each item of type 5 to 19, plus a team prop for types 5 to 8 when the team is on and `curgameparms[18]` is 2.

### lvAllocTileSetSetup

```c
void lvAllocTileSetSetup(LvTileSetSetup *s);
```

Sizes the setup tables of a map maker level.

Behavior:

- Zeroes the structure, counts items in `mmtempbuffer` (types 0 to 4 as pad references, 5 to 19 as props) and allocates both arrays when nonempty.

Parameters:

- `s`: setup to fill.

### lvCreateTileSetSetup

```c
void lvCreateTileSetSetup(LvTileSetSetup *s);
```

Pointer hazard: An item whose pad is missing from the tile's pad data calls `exit(-1)`.

Turns the items placed in map maker tiles into a level setup.

Behavior:

- Allocates the tables, then writes a pad reference or prop entry for each item. Pad references number from 1001 across the tiles in order.

Parameters:

- `s`: setup to fill.

### lvGetLevelChrTypeNums

```c
int *lvGetLevelChrTypeNums(int level);
```

Gives the set of character types that populate a level.

Behavior:

- Picks a preset list by level, or the challenge 26 set when that challenge runs.

Parameters:

- `level`: level id.

Returns: character type list. Unlisted levels get `default_chrset`.

### lvGetChrTypeNumFromSetup

```c
void lvGetChrTypeNumFromSetup(int slot, int *selected, int *levelDefault);
```

Resolves the character type of one enemy slot.

Behavior:

- Starts from the level list. In game mode 7, active character cheats replace the choice with type 20 to 24.

Parameters:

- `slot`: enemy slot number. 11 and above use entry 0 of the level list.
- `selected`: type to use.
- `levelDefault`: type the level itself assigns to the slot.

Note: With several cheats on, the one with the highest bit wins.

### lvGetGunComboNums

```c
int lvGetGunComboNums(int param0);
```

Pointer hazard: The result MAY be the shared `tmpguns` buffer, which the next call overwrites.

Gives the five weapon combos available in the current game.

Behavior:

- Chooses by cheats, game mode, level setup, challenge or the front end weapon choices.

Parameters:

- `param0`: unused.

Returns: address of five combo numbers, as an int.

### lvIsValidGunCombo

```c
int lvIsValidGunCombo(int combo, int param1);
```

Tells whether a weapon combo is allowed in the current game.

Behavior:

- Searches the list from `lvGetGunComboNums`.

Parameters:

- `combo`: combo number.
- `param1`: unused.

Returns: 1 when listed, otherwise 0.

### lvGetARCADESetup

```c
void *lvGetARCADESetup(int level);
```

Gives the arcade setup table of a level.

Behavior:

- Maps the level id to its table. Level 100 gives the tile set table.

Parameters:

- `level`: level id.

Returns: the table, or null when the level has none.

### lvGetSTORYSetup

```c
void *lvGetSTORYSetup(int level);
```

Gives the story setup table of a level.

Behavior:

- Maps the level id to its table.

Parameters:

- `level`: level id.

Returns: the table, or null when the level has none.

### lvGetLevelSetup

```c
void *lvGetLevelSetup(int level);
```

Gives the setup table that the current game mode uses for a level.

Behavior:

- Level 1 always uses the prison table and levels 3, 4 and 7 have none. Otherwise game mode 7 takes the story table and other modes the arcade table.

Parameters:

- `level`: level id.

Returns: the table, or null.

### lvGetPropNum

```c
int lvGetPropNum(int propid);
```

Resolves a setup prop id, which may be symbolic, to a prop model number.

Behavior:

- Negative ids stand for the current weapons, team items or themed scenery chosen by level or map file.

Parameters:

- `propid`: prop id from a setup.

Returns: model number, -25 to -21 unchanged, or 0x80000000 when it resolves to nothing.

Note: Challenge 7 turns prop 324 into 334. Level 100 takes its theme from the loaded map file.

### lvGetRandomLastStandNPC

```c
LastStandSpawn *lvGetRandomLastStandNPC(int group);
```

Pointer hazard: Candidates are collected in `tmparray` without a capacity check.

Picks the next spawn of a Last Stand group, avoiding occupied pads.

Behavior:

- Starts at a random member of the group and steps on past any whose pad an active character stands on.

Parameters:

- `group`: spawn group.

Returns: the spawn entry, or null when there is none or all pads are taken.

### lvGetRandomPad

```c
int lvGetRandomPad(int chr, int input);
```

Picks a spawn pad suited to a character and free of other characters.

Behavior:

- Chooses at random among setup spawn pads whose create flags apply and whose mask holds the required bits, adding the team bit in team games, then steps past occupied pads.

Parameters:

- `chr`: address of the spawning character's info record.
- `input`: required spawn mask bits.

Returns: pad number.

Note: Without a spawn list or a match it returns any level pad. When every match is occupied it returns a random match.

### lvGetRandomPlayerSpawn

```c
int lvGetRandomPlayerSpawn(int param0);
```

Picks a spawn pad for a player.

Behavior:

- `lvGetRandomPad` with mask bit 2.

Parameters:

- `param0`: address of the player's character info record.

Returns: pad number.

### lvGetRandomAiSpawn

```c
int lvGetRandomAiSpawn(int param0);
```

Picks a spawn pad for a computer character.

Behavior:

- `lvGetRandomPad` with mask bit 1.

Parameters:

- `param0`: address of the character's info record.

Returns: pad number.

### lvGetRandomPadExtref

```c
int lvGetRandomPadExtref(int flags, float *pos);
```

Picks a random pad within a distance band of a position.

Behavior:

- Tries up to half as many random pads as the level has. Level 100 accepts only pads with flag 0x10.

Parameters:

- `flags`: bit 30 enables the minimum distance in bits 0 to 7, bit 29 the maximum in bits 8 to 15.
- `pos`: reference position, three floats.

Returns: the pad's external reference, or 0 when no try fits.

Note: Without bit 29 the maximum is 0, so only a pad exactly at `pos` passes.

### lvGetPseudoRandomPadExtref

```c
int lvGetPseudoRandomPadExtref(int flags);
```

Picks a pad near a player, filtered by distance and by where that player is looking.

Behavior:

- Uses player 0, or with even odds player 1 in multiplayer. It searches pads fanning out from that character's pad, testing the distance band and the view direction.

Parameters:

- `flags`: bits 30 and 29 enable the distances in bits 0 to 7 and 8 to 15. Bits 28, 27 and 26 require the pad in view (cosine at least 0.96, 0.71 or 0). Bit 25 requires it behind.

Returns: the pad's external reference, or 0 when none fits.

Note: Without bit 29 the maximum distance is 0.

### lvGetPadExtrefFromData

```c
int lvGetPadExtrefFromData(int data);
```

Resolves a setup pad value that may ask for a random pad.

Behavior:

- Negative values are passed as flags to `lvGetPseudoRandomPadExtref`.

Parameters:

- `data`: pad external reference, or negative flags.

Returns: pad external reference.

### lvLevelSetPadNumbers

```c
void lvLevelSetPadNumbers(void);
```

Translates the pad references of the level setup into pad numbers.

Behavior:

- Writes `padnum` of every pad reference entry and of each prop whose id resolves to a model.

### setupProp

```c
void setupProp(LvsetupLvSetupProp *p);
```

Spawns one scenery entry of a level setup.

Behavior:

- Creates a special or water prop according to its type, otherwise a plain prop that is added to the enemy prop list.

Parameters:

- `p`: setup entry.

### lvCheckCreateFlags

```c
int lvCheckCreateFlags(unsigned int flags);
```

Tells whether a setup entry belongs to the current game mode and difficulty.

Behavior:

- Tests the bit for game modes 1 to 6, or for mode 7 the bit of the difficulty (0x40, 0x80, 0x100).

Parameters:

- `flags`: create flags of the entry.

Returns: 1 when the entry applies, otherwise 0.

### lvCheckCreateFlagsChallenge

```c
int lvCheckCreateFlagsChallenge(unsigned int flags);
```

Tells whether a setup entry belongs to a challenge.

Behavior:

- Tests bit 0x200.

Parameters:

- `flags`: create flags of the entry.

Returns: 1 when set, otherwise 0.

### lvLevelSetupPreload

```c
void lvLevelSetupPreload(void);
```

Queues the models that the level setup will spawn.

Behavior:

- Preloads the props, pickups, doors, cars, remote props and effects of the setup, or the map maker items on level 100, plus the barrel of challenge 15.

Note: Levels 6 and 101 to 105 are skipped.

### lvLevelSetup

```c
void lvLevelSetup(void);
```

Populates the level from its setup table.

Behavior:

- Spawns scenery, pickups, doors, cars, remote props and special effects that match the game, sets the weather, places the players and runs `enemySetup`. Level 100 first builds its table from the map tiles.

Note: Levels 6 and 101 to 105 are skipped. Level 27 has cars only in game mode 7. Game mode 5 spawns no type 1 pickups from the pickup list.

### lvGetOverseerState

```c
int lvGetOverseerState(void);
```

Tells whether the current level has an overseer.

Behavior:

- Depends only on the level number.

Returns: 1 for levels 2 and 23, otherwise 0.

### lvGetOverseerBackSleepTime

```c
float lvGetOverseerBackSleepTime(void);
```

Gives the overseer back sleep time of the current level.

Behavior:

- Depends only on the level number.

Returns: 6.0 on level 23, 1.5 on level 2, otherwise 0.

### lvInitStoryState

```c
void lvInitStoryState(void);
```

Locks the level into its opening story state.

Behavior:

- Clears `story_state1`, then closes, opens and locks doors and disables path links and portals for the current level, some only at certain difficulties.

---

## Related

- Uses: [include/enemy](../../include/enemy.md), [gun_layout](../../include/gun_layout.md), [lvsetup_layout](../../include/lvsetup_layout.md), [include/pad](../../include/pad.md)
- Used By: none
- Related Blobs: none
