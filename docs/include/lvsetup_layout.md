<!-- cakeunbake:generated, do not edit by hand -->

[Prev](lv_layout.md) | [Up](../Home.md) | [Next](makebuf_layout.md)

# lvsetup_layout

Source: `include/lvsetup_layout.h`

## Data

### struct LvTsParms

```c
struct LvTsParms
```

View of the game settings with the active team flags, used when preloading a tile set level.

Behavior:

- lvTileSetLevelPreload casts curgameparms to this type to preload a team base prop only for teams taking part.

### struct LvTileSetSetup

```c
struct LvTileSetSetup
```

The level setup block as it is built at run time for a map maker level.

Behavior:

- The block is setup_tileset. lvAllocTileSetSetup clears all 112 bytes, counts the items of the loaded tiles and allocates the two arrays from the level heap; lvCreateTileSetSetup fills them. The same block is then read as LvPreSetup, player StartLevel and SpawnLevel.

### struct TilePads

```c
struct TilePads
```

Pointer hazard: lvCreateTileSetSetup ends the program with exit(-1) when an item names a pad that the file does not have.

Header of a map maker tile's pad file, with its pad records following.

Behavior:

- tilepaddata keeps the preloaded pad file of each tile type. lvCreateTileSetSetup finds an item's pad in it, and padAddTilePads reads the same data to add the pads and links.

### struct LvGun

```c
struct LvGun
```

View of a 400-byte gun definition with the pickup props and ammunition of the gun.

Behavior:

- guns is a static table; level setup code reads it to turn a chosen weapon set slot into pickups. Nothing is written through this view.

### struct LastStandSpawn

```c
struct LastStandSpawn
```

One 24-byte character entry of a level setup, used as a Last Stand wave spawn.

Behavior:

- lvGetRandomLastStandNPC collects the entries of one group and returns one whose pad no active character is on; the enemy code reads it as StandNPC and PatrolInfo. The entry lives in the static level setup.

### struct LastStandLevel

```c
struct LastStandLevel
```

View of a level setup with its character entry list.

Behavior:

- Returned by lvGetLevelSetup; only lvGetRandomLastStandNPC uses this view. The list is the same one story setups use for characters.

### struct LastStandCharacter

```c
struct LastStandCharacter
```

View of a 4624-byte character record with the pad it occupies.

Behavior:

- The spawn pickers scan chrinfo through this type so that they do not place a character on an occupied pad.

### struct SpawnPad

```c
struct SpawnPad
```

One spawn point of a level setup: when it exists and who may use it.

Behavior:

- The entries live in the level setup table, or are generated for map maker levels. lvLevelSetPadNumbers fills padnum before lvGetRandomPad reads them.

### struct SpawnLevel

```c
struct SpawnLevel
```

View of a level setup with its spawn point list.

Behavior:

- lvGetRandomPad gets it from lvGetLevelSetup; with no setup or an empty list any pad is chosen at random.

### struct LvsetupPlayer

```c
struct LvsetupPlayer
```

View of an 1820-byte player record with the position and view direction used to hide spawns.

Behavior:

- lvGetPseudoRandomPadExtref reads the first or second player through it; nothing is written.

### struct LvsetupLvSetupProp

```c
struct LvsetupLvSetupProp
```

A placed object of a level setup as pad resolution and prop creation see it.

Behavior:

- lvLevelSetPadNumbers walks the 48-byte pickup records with it to store pad numbers, and setupProp casts the 28-byte simple object records (LvPreA) to it. Records are in the static or generated setup.

Note: For a simple object record only the first 28 bytes exist, so pad1c and padnum MUST NOT be used on it.

### struct LvSetupExtref

```c
struct LvSetupExtref
```

A 16-byte setup entry that refers to a pad, used for spawn points.

Behavior:

- lvCreateTileSetSetup generates them for spawn items of map maker tiles and lvLevelSetPadNumbers resolves padnum. The same records are read as SpawnPad and as the player start list.

### struct LvsetupLvSetup

```c
struct LvsetupLvSetup
```

View of a level setup with the two arrays whose pad numbers need resolving.

Behavior:

- lvLevelSetPadNumbers gets it from lvGetLevelSetup and writes padnum into the records of both arrays.

### struct LvEffect

```c
struct LvEffect
```

One special effect placed by a level setup.

Behavior:

- lvLevelSetup passes each entry of the setup's effect array to specialfxNew; the entry itself stays in the setup table.

### struct LvPreA

```c
struct LvPreA
```

One simple object of a level setup, gated by create flags.

Behavior:

- Listed by the a and f arrays of LvPreSetup. lvLevelSetupPreload queues its model and lvLevelSetup creates it through setupProp, which reads it as LvsetupLvSetupProp.

### struct LvPreB

```c
struct LvPreB
```

One pickup of a level setup: what it is, where it goes and how it lies.

Behavior:

- 48-byte records from the static setup or generated for map maker levels. lvLevelSetup creates a pickup prop on the pad and registers it with the enemy code's list for its type.

Note: For slot ammunition placeholders lvLevelSetup overwrites options in the setup table itself.

### struct LvPreC

```c
struct LvPreC
```

One door of a level setup, placed inside a background volume.

Behavior:

- Entries of the c array; lvLevelSetup calls doorNewInVolume for those whose create flags match.

### struct LvPreD

```c
struct LvPreD
```

One vehicle of a level setup with the arguments of its constructor.

Behavior:

- Entries of the d array, passed to carPropNew. The array is skipped on level 27 outside story mode.

### struct LvPreE

```c
struct LvPreE
```

One remote controlled prop of a level setup, such as a turret, with its aiming limits.

Behavior:

- Entries of the e array; lvLevelSetup passes the fields to remotePropNew.

### struct LvPreSetup

```c
struct LvPreSetup
```

The 112-byte level setup table: the object arrays of a level and its effects.

Behavior:

- lvGetLevelSetup returns a static table per level and mode, or setup_tileset for map maker levels. lvLevelSetupPreload queues the models it names and lvLevelSetup creates everything from it.

Note: lvLevelSetup passes weather and intensity to weatherSet, which takes no arguments and ignores them.

### struct LvPreParms

```c
struct LvPreParms
```

View of the game settings with the active team flags, used for team base placeholders.

Behavior:

- lvLevelSetupPreload casts curgameparms to this type to preload a base model only for teams taking part.

### struct LvItemDef

```c
struct LvItemDef
```

Definition of one placeable map maker item, as level setup sees it.

Behavior:

- itemdefs is a static table indexed by item type; only the prop number is read through this view.

### struct LvGunCombo

```c
struct LvGunCombo
```

One weapon set choice: the gun it gives and the gun paired with it.

Behavior:

- guncombos is a static table indexed by the combo numbers of the current weapon set. The fields are ints on the US 1.1 version and halfwords elsewhere.

### struct LvPad

```c
struct LvPad
```

A level pad as spawn selection sees it: its reference, flags and position.

Behavior:

- levelpads holds the pads, loaded from the level or assembled from map maker tiles by padAddTilePads. These functions only read them.

## Functions

None.

---

## Related

- Uses: none
- Used By: [player_layout](player_layout.md), [lvsetup](../src/lv/lvsetup.md)
- Related Blobs: none
