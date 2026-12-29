<!-- cakeunbake:generated, do not edit by hand -->

[Prev](cartridge_layout.md) | [Up](../Home.md) | [Next](chr.md)

# challenge_layout

Source: `include/challenge_layout.h`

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

### struct ChallengeChr

```c
struct ChallengeChr
```

One 16 byte entry of the character list of a challenge.

Behavior:

- chrset lists them up to a negative character number. challenge.c and game.c only read chr; prop code reads the two damage factors.

### struct ChallengeOperand

```c
struct ChallengeOperand
```

Pointer hazard: Only the quantity type says which member holds; calling function on a number jumps to that address.

The argument of a challenge rule, read as a number or as a function according to the rule's quantity type.

Behavior:

- ChallengeCondition::operand. challengeTick calls function for type 8 and reads value for types 1 to 7; type 0 reads neither.

### struct ChallengeCondition

```c
struct ChallengeCondition
```

One rule of a challenge: a game quantity, a comparison with a constant and what the outcome means.

Behavior:

- ChallengeDef.conditions points to a static array of these. challengeTick evaluates every entry each frame; a quantity type outside 0 to 8 or a comparison outside 0 to 4 makes the entry ignored.

### struct ChallengeDef

```c
struct ChallengeDef
```

Static description of one of the 27 challenges: its texts, level, mode, win conditions, weapons, characters and start point.

Behavior:

- The challengedefs table holds the entries, returned by challengeGetSetup and challengeGetSetupNum. It is read by the challenge, menu, level setup, player and HUD code and never freed.

## Functions

None.

---

## Related

- Uses: [prop_layout](prop_layout.md)
- Used By: [game_layout](game_layout.md), [loading_layout](loading_layout.md), [pad_layout](pad_layout.md), [player_layout](player_layout.md), [stats_layout](stats_layout.md), [unlock_layout](unlock_layout.md), [demo](../src/game/demo.md), [src/game/game](../src/game/game.md), [.unpin_us_2_0_0_q547091904_prop](../src/prop/.unpin_us_2_0_0_q547091904_prop.md), [.unpin_us_2_0_0_q581263105_prop](../src/prop/.unpin_us_2_0_0_q581263105_prop.md), [.unpin_us_2_0_0_q709438002_prop](../src/prop/.unpin_us_2_0_0_q709438002_prop.md), [.unpin_us_2_0_0_q907171455_prop](../src/prop/.unpin_us_2_0_0_q907171455_prop.md), [car](../src/prop/car.md), [src/prop/prop](../src/prop/prop.md), [special](../src/prop/special.md)
- Related Blobs: none
