<!-- cakeunbake:generated, do not edit by hand -->

[Prev](cartridge_layout.md) | [Up](../Home.md) | [Next](cheats_layout.md)

# challenge_layout

Source: `include/challenge_layout.h`

## Data

### struct ChallengeChr

```c
struct ChallengeChr
```

One 16 byte entry of the character list of a challenge.

Behavior:

- chrset lists them up to a negative character number. challenge.c and game.c only read chr; prop code reads the two damage factors.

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

- Uses: [game_layout](game_layout.md)
- Used By: [player_layout](player_layout.md), [src/game/game](../src/game/game.md)
- Related Blobs: none
