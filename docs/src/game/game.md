<!-- cakeunbake:generated, do not edit by hand -->

[Prev](demo.md) | [Up](../../Home.md) | [Next](signon.md)

# game

Source: `src/game/game.c`

## Data

### struct TeamName

```c
struct TeamName
```

No docblock yet.

### struct BagTagPlayer

```c
struct BagTagPlayer
```

No docblock yet.

### struct BagSpawn

```c
struct BagSpawn
```

No docblock yet.

### struct LsInfo

```c
struct LsInfo
```

No docblock yet.

### struct GlRank

```c
struct GlRank
```

No docblock yet.

### struct GPH

```c
struct GPH
```

No docblock yet.

## Functions

### gameGetTeamName

```c
char *gameGetTeamName(int team);
```

Gets the name text of a team for the current game type.

Parameters:

- `team`: Team number.

Returns: Team name text.

### gameFormatBagTagTime

```c
char *gameFormatBagTagTime(int ticks);
```

Formats a bag tag hold time as text.

Parameters:

- `ticks`: Time in frames.

Returns: Text in the shared format buffer.

Note: The frame rate is 50 per second in eu and 60 in the other versions.

### gameFormatTime

```c
char *gameFormatTime(int ticks);
```

Formats a time in frames as minutes, seconds and fractions.

Parameters:

- `ticks`: Time in frames.

Returns: Text in the shared format buffer.

Note: The frame rate is 50 per second in eu and 60 in the other versions.

### gameModeDisplayRank

```c
int gameModeDisplayRank(void);
```

Gets the rank value that the current game mode shows.

Returns: Rank value.

### unlockCombo

```c
int unlockCombo(void);
```

Stub that never unlocks a combo.

Returns: Always 0.

### unlockCombo2

```c
int unlockCombo2(void);
```

Stub that never unlocks a second combo.

Returns: Always 0.

### gameStatusUpdated

```c
int gameStatusUpdated(void);
```

Computes the match stats and medals and records any new unlock.

Returns: 1 when a record or unlock changed, else 0.

Note: Does not record when a cheat is active.

### gameEndLevelSound

```c
void gameEndLevelSound(void);
```

Plays the sound that closes the level, which depends on the game type and level.

### gameLevelRestart

```c
void gameLevelRestart(void);
```

Requests a restart of the current level.

### gameLevelQuit

```c
void gameLevelQuit(void);
```

Requests leaving the current level.

### gameLevelCompleted

```c
void gameLevelCompleted(void);
```

Marks the level as completed, records the result and starts the end sequence.

### gmStoryTick

```c
void gmStoryTick(void);
```

Per frame check of story mode, which completes the level when a character dies.

### gmDeathmatchTick

```c
void gmDeathmatchTick(void);
```

Per frame check of deathmatch, which ends the match on the kill or time limit.

### gmBagTagTick

```c
void gmBagTagTick(void);
```

Per frame update of bag tag, which scores the holder of the bag.

### gmCtfTick

```c
void gmCtfTick(void);
```

Per frame check of capture the flag, which ends the match when a team reaches the score limit.

### knockoutSetup

```c
void knockoutSetup(void);
```

Collects the bag positions of the knockout mode from the level setup.

Note: Keeps at most 20 positions.

### gmKnockOutTick

```c
void gmKnockOutTick(void);
```

Per frame update of knockout, which moves the bag and ends the match on the score limit.

### gmEscortSetup

```c
void gmEscortSetup(void);
```

Finds the destination pad of the escort mode in the level setup.

### gmEscorteeReachedDest

```c
int gmEscorteeReachedDest(void);
```

Tells whether the escorted character is at its destination.

Returns: 1 when it has arrived, else 0.

### gmEscortTick

```c
void gmEscortTick(void);
```

Per frame check of escort mode, which ends the match when a team scores.

### getLastStandInfo

```c
LastStandInfo *getLastStandInfo(int id);
```

Finds the description of a Last Stand variant by id.

Parameters:

- `id`: Variant id.

Returns: Description entry, or null when none matches.

### gmLastStandAllBasesDestroyed

```c
int gmLastStandAllBasesDestroyed(void);
```

Tells whether every enemy base has been destroyed.

Returns: 1 when all bases are down, else 0.

### gmLastStandTick

```c
void gmLastStandTick(void);
```

Per frame update of Last Stand, which tracks waves, deaths and the end of the match.

Note: The frame rate used for timers is 50 in eu and 60 in the other versions.

### gameGetRankTeam

```c
int gameGetRankTeam(int id);
```

Gets the rank of a team in the sorted team list.

Parameters:

- `id`: Team id.

Returns: Zero based rank, or 0 when the team is not ranked.

### gameGetRankChr

```c
int gameGetRankChr(int id);
```

Gets the rank of a character in the sorted character list.

Parameters:

- `id`: Character id.

Returns: Zero based rank, or 0 when the character is not ranked.

### gameLevelTick

```c
void gameLevelTick(void);
```

Per frame update of a running level that advances the frame count and ranks and runs the mode tick.

### gameDeferedReset

```c
void gameDeferedReset(GameGameParms *parms);
```

Stores new game parameters and begins leaving the level so the next reset uses them.

Parameters:

- `parms`: Parameters of the next game.

Note: Level 104 skips the music fade and ends at once.

### gameRestart

```c
void gameRestart(void);
```

Prepares the game state at the start of a level run.

### gameReset

```c
void gameReset(void);
```

Loads the game parameters for the next level from the deferred setup, or from a demo.

### gameResetAfter

```c
void gameResetAfter(void);
```

Finishes the setup after the level is loaded and starts the mode specific state.

### gameTick

```c
void gameTick(void);
```

Per frame state machine of the game, which runs the level and the end of level screens.

### gameEnd

```c
void gameEnd(void);
```

Leaves the game and ends the level.

---

## Related

- Uses: [game_layout](../../include/game_layout.md)
- Used By: none
- Related Blobs: none
