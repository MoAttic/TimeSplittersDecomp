<!-- cakeunbake:generated, do not edit by hand -->

[Prev](cartridge_layout.md) | [Up](../Home.md) | [Next](cheats_layout.md)

# challenge_layout

Source: `include/challenge_layout.h`

## Data

### struct GameParms

```c
struct GameParms
```

Challenge code's view of the current game setup block: challenge number, game type, result flags and warning state.

Behavior:

- Declared for the curgameparms global in challenge_globals.h. The block is set up by the menus and game code; challenge.c reads the selection and writes the result and warning bits.

Note: Other modules view the same block through their own structs. The word at challengeflags is the one game.c calls timeWarned and clears on restart.

### struct ChallengeRecord

```c
struct ChallengeRecord
```

Saved result of one challenge in a player's stats: completion count and best score.

Behavior:

- Part of the player stats block returned by statsGetPlayer; game.c updates it when a challenge is passed and challengeIsBestScore reads it.

### struct ChallengePlayerScores

```c
struct ChallengePlayerScores
```

View of a player's stats block that reaches the table of saved challenge records.

Behavior:

- statsGetPlayer returns a pointer to stats storage owned by the sign on system; this type is only read through it.

### struct ChallengeProp

```c
struct ChallengeProp
```

View of a character prop as challenge failure checks use it: its character data and health.

Behavior:

- Borrowed from the escort array and from the second character's entry in chrinfo. The challenge code does not create or free it.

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

Note: Several field names do not match use. Other modules read this record through their own views: difficulty is the game mode, unk0c the game flags, bronze to unk2c the weapon setup, unlockFlag the start pad, unlockMask the start weapon and unk3c a description text.

## Functions

None.

---

## Related

- Uses: none
- Used By: [player_layout](player_layout.md), [challenge](../src/game/challenge.md)
- Related Blobs: none
