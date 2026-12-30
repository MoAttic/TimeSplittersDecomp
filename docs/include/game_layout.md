<!-- cakeunbake:generated, do not edit by hand -->

[Prev](game.md) | [Up](../Home.md) | [Next](game_libc.md)

# game_layout

Source: `include/game_layout.h`

## Data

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

- Reached through a player's prop; gmLastStandTick writes only deadline. The leading members are those of CnChr.

### struct TeamName

```c
struct TeamName
```

Name and colour of one team.

Behavior:

- Entries of the static teamdata table, indexed by team number minus 1; read only. gameGetTeamName and the last kill warning read the name, and the map maker summary and the HUD read the colour.

## Functions

None.

---

## Related

- Uses: [challenge_layout](challenge_layout.md), [chr_layout](chr_layout.md), [front_layout](front_layout.md)
- Used By: [bg_layout](bg_layout.md), [include/game](game.md), [ingame_layout](ingame_layout.md), [lvsetup_layout](lvsetup_layout.md), [mm_menus_layout](mm_menus_layout.md), [specialfx_layout](specialfx_layout.md), [src/enemy/enemy](../src/enemy/enemy.md), [src/game/game](../src/game/game.md), [debugmenu](../src/menu/debugmenu.md)
- Related Blobs: none
