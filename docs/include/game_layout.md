<!-- cakeunbake:generated, do not edit by hand -->

[Prev](game.md) | [Up](../Home.md) | [Next](game_libc.md)

# game_layout

Source: `include/game_layout.h`

## Data

### struct GameGameParms

```c
struct GameGameParms
```

Original bug: New best story times are flagged with 0x40000000 shifted by the player index, so players 2 and 3 (counted from 0) set no bit.

The 112-byte parameters and running counters of a match.

Behavior:

- Front ends build one and pass it to gameDeferedReset, which copies it to deferedgameparms; gameReset copies that, or a demo header, to curgameparms.

Note: gameRestart clears flag bits 20 and above at each run; they record events of the run.

### struct RankEntry

```c
struct RankEntry
```

Pointer hazard: The ranktable arrays are filled with 8-byte score and id pairs, not with this 16-byte type; code MUST NOT index them through it.

Sorted ranking entry read for its team or character id.

Behavior:

- gameranksteam and gamerankschr point to entries that bubbleSort orders each tick; gameGetRankTeam and gameGetRankChr search them.

### struct LastStandInfo

```c
struct LastStandInfo
```

Description of the area of one Last Stand level.

Behavior:

- Five static lsdesc records found by getLastStandInfo; gmLastStandTick views the rest as floats.

### struct ChrInfo

```c
struct ChrInfo
```

Game mode view of one 4624-byte character record.

Behavior:

- chrinfo holds the humans and then the bots of the match; the records belong to the chr module.

### struct EscortData

```c
struct EscortData
```

Data block of the escorted character as the escort mode reads it.

Behavior:

- Reached through EscortObject.data; owned by the chr system.

### struct EscortObject

```c
struct EscortObject
```

Escort mode view of the escorted character's prop.

Behavior:

- escort[0] points to the prop; read only by the game module.

### struct LvSetupProp

```c
struct LvSetupProp
```

One prop record of a level setup, with the fields that mode setup reads.

Behavior:

- Level data returned by lvGetLevelSetup; knockoutSetup and gmEscortSetup scan it and use records passing lvCheckCreateFlags.

### struct LvSetup

```c
struct LvSetup
```

Level setup header giving the prop record list.

Behavior:

- Level data owned by the lv module; read only here.

### struct RankChallengeChr

```c
struct RankChallengeChr
```

One 16-byte character entry of a challenge definition.

Behavior:

- Static data reached through RankChallenge.characters.

### struct RankChallenge

```c
struct RankChallenge
```

View of a challenge definition giving its character list.

Behavior:

- Static entry returned by challengeGetSetup; gameModeDisplayRank checks whether a second entry exists.

### struct LevelStats

```c
struct LevelStats
```

Saved statistics of one level for a profile.

Behavior:

- Part of StatusStats; updated by gameStatusUpdated when a match ends without cheats.

### struct ChallengeStats

```c
struct ChallengeStats
```

Saved result of one challenge for a profile.

Behavior:

- Part of StatusStats; updated for player 0 after a successful challenge.

### struct StatusStats

```c
struct StatusStats
```

Statistics block of a player profile as updated at match end.

Behavior:

- Returned by statsGetPlayer for each local player; stored in the profile and saved with it.

### struct StatusChar

```c
struct StatusChar
```

Character data view giving the character number.

Behavior:

- Reached from a player's prop; read when counting character use.

### struct StatusProp

```c
struct StatusProp
```

Prop view giving the character data pointer.

Behavior:

- A player's prop, owned by the prop system.

### struct StatusPlayer

```c
struct StatusPlayer
```

Player record view used when recording results.

Behavior:

- Overlays the players array; one 1820-byte element per player.

### struct BagPad

```c
struct BagPad
```

Level pad record view giving its reference and position.

Behavior:

- Entries of levelpads, indexed by pad number; owned by the pad module.

### struct BagData

```c
struct BagData
```

Data block of a bag prop.

Behavior:

- Reached through BagProp.data; owned by the prop system and read by the knockout tick to avoid occupied pads.

### struct BagProp

```c
struct BagProp
```

Game mode view of a bag pickup prop.

Behavior:

- Created by propNewPickupOnPadExtref, or reused from bagspawn once collected.

### struct LsData

```c
struct LsData
```

Character data view holding the Last Stand out of area deadline.

Behavior:

- Reached through a player's prop; written by gmLastStandTick.

### struct LsProp

```c
struct LsProp
```

Prop view used to test a player against the Last Stand area.

Behavior:

- A player's prop; passed to propKill when the deadline passes.

### struct LsPlayer

```c
struct LsPlayer
```

Player record view used by Last Stand.

Behavior:

- Element type of the players array in the game module, 1820 bytes each.

### struct GameTickFront

```c
struct GameTickFront
```

Front end state view used to close the menus when a level ends.

Behavior:

- gameTick selects each player with frontSet and clears two fields through the front pointer.

### struct BagTagPlayer

```c
struct BagTagPlayer
```

Opaque player record used to pass a player to playerMessage.

Behavior:

- The players array is cast to it for its 1820-byte stride; the game module reads nothing inside.

## Functions

None.

---

## Related

- Uses: none
- Used By: [bg_layout](bg_layout.md), [include/game](game.md), [lvsetup_layout](lvsetup_layout.md), [src/game/game](../src/game/game.md)
- Related Blobs: none
