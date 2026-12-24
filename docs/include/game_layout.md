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

One 8 byte row of a ranking table: a score and whom it belongs to.

Behavior:

- gameLevelTick writes the rows of ranktableteam and ranktablechr, then bubbleSort orders the pointers in gameranksteam and gamerankschr from the highest score down; gameGetRankTeam and gameGetRankChr search them.

### struct LastStandInfo

```c
struct LastStandInfo
```

The play area of one Last Stand level.

Behavior:

- Five static lsdesc records found by getLastStandInfo. A player whose horizontal distance from the centre exceeds radius starts a countdown in gmLastStandTick and is killed when it ends.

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

### struct GameLifeStats

```c
struct GameLifeStats
```

Lifetime statistics of one play category as the game module counts into them.

Behavior:

- The 396 byte record that stats.c declares as StatsLifeStats. gameStatusUpdated counts the match and the completed story levels, then passes it to statsAddToLife.

### struct StatusStats

```c
struct StatusStats
```

Statistics block of a player profile as updated at match end.

Behavior:

- Returned by statsGetPlayer for each local player; stored in the profile and saved with it.

### struct BagPad

```c
struct BagPad
```

Level pad record giving its reference and position.

Behavior:

- Entries of levelpads, indexed by pad number; owned by the pad module, which declares them as Pad.

### struct LsData

```c
struct LsData
```

The start of a character record as Last Stand reads it, up to the out of area deadline.

Behavior:

- Reached through a player's prop; gmLastStandTick writes only deadline. The leading members are those of GunChr.

## Functions

None.

---

## Related

- Uses: [front_layout](front_layout.md), [gun_layout](gun_layout.md), [lvsetup_layout](lvsetup_layout.md)
- Used By: [bg_layout](bg_layout.md), [challenge_layout](challenge_layout.md), [include/game](game.md), [lvsetup_layout](lvsetup_layout.md), [mm_menus_layout](mm_menus_layout.md), [src/game/game](../src/game/game.md)
- Related Blobs: none
