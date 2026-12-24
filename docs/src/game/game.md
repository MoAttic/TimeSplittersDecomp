<!-- cakeunbake:generated, do not edit by hand -->

[Prev](demo.md) | [Up](../../Home.md) | [Next](signon.md)

# game

Source: `src/game/game.c`

## Data

### struct LsInfo

```c
struct LsInfo
```

The play area of a Last Stand level.

Behavior:

- gmLastStandTick reads the entry that getLastStandInfo finds for the level. A player whose horizontal distance from the center exceeds radius starts a countdown and is killed when it ends.

Invariants:

- `id` is the level number that getLastStandInfo matches.
- `x` is the world X of the center of the area.
- `z` is the center on the depth axis. It is compared with the negated difference of the player position, which leaves the distance unchanged.
- `radius` is the allowed horizontal distance from the center, in world units.
- `time` is how long a player MAY stay outside, in seconds. It is turned into frames at 50 per second in eu and 60 elsewhere.

### struct GlRank

```c
struct GlRank
```

One 8 byte row of a ranking table: a score and whom it belongs to.

Behavior:

- gameLevelTick writes the rows of ranktableteam and ranktablechr through it, then bubbleSort orders pointers to them from the highest score down.

Invariants:

- `score` is the sort key: the team score or the character score.
- `id` is the team number in ranktableteam and the character index in ranktablechr.

### struct GPH

```c
struct GPH
```

A view of the first three words of the current game parameters, its player counts.

Behavior:

- gameReset writes through it on the menu levels 6, 101, 102, 103 and 105 to force one local player.

Invariants:

- `players` is the number of players, which becomes lvnumplayers. It is set to 1.
- `local` is the number of local players passed to ilinkSetNumLocalPlayers. It is set to 1.
- `param8` is the word at byte 8, the bot count of the game parameters. It is set to 0.

## Functions

### gameGetTeamName

```c
char *gameGetTeamName(int team);
```

Gets the display name of a team.

Behavior:

- Teams 1 and 2 of game type 4 have their own names. Any other case formats the team's colour name with vafmt.

Parameters:

- `team`: Team number, an index of teamNames.

Returns: Name text. A formatted name is valid until the next vafmt call.

### gameFormatBagTagTime

```c
char *gameFormatBagTagTime(int ticks);
```

Formats a bag hold time as minutes, seconds and tenths.

Behavior:

- Uses 60 frames a second, 50 in eu, and caps the minutes at 99.

Parameters:

- `ticks`: Time in frames.

Returns: Text in the shared format buffer, or the empty time text for 0.

### gameFormatTime

```c
char *gameFormatTime(int ticks);
```

Formats a time as hours, minutes, seconds and tenths, dropping leading zero units.

Behavior:

- Uses 60 frames a second, 50 in eu, caps the hours at 99 and builds the text in a static 24 byte buffer.

Parameters:

- `ticks`: Time in frames.

Returns: The static buffer, or the zero time text for 0.

### gameModeDisplayRank

```c
int gameModeDisplayRank(void);
```

Tells whether the current mode shows player rankings.

Behavior:

- In a challenge, false for challenges 0, 1 and 17, true for 2 and 26, and else true when its character list has a second entry. Outside one, false only in story. No side effects.

Returns: 1 when rankings are shown, else 0.

### unlockCombo

```c
int unlockCombo(void);
```

Holds the place of a level completion button combo.

Behavior:

- Does nothing.

Returns: Always 0.

### unlockCombo2

```c
int unlockCombo2(void);
```

Holds the place of a second button combo.

Behavior:

- Does nothing.

Returns: Always 0.

### gameStatusUpdated

```c
int gameStatusUpdated(void);
```

Derives the match stats and medals and writes the result into the save records.

Behavior:

- Calls statsCalc and statsCalcMedals. Unless a cheat is active or a demo is playing, updates story times, challenge records, play counts and lifetime stats, then combines them.

Returns: 1 when the records were updated, else 0.

Note: A new best story or challenge result sets bit 0x40000000 shifted by the player number in curgameparms.flags.

### gameEndLevelSound

```c
void gameEndLevelSound(void);
```

Plays the closing sound of a level.

Behavior:

- In story, challenge and game types 4 and 6, levels with their own win and loss lines mute the music and queue one. Every other case plays sound 222.

### gameLevelRestart

```c
void gameLevelRestart(void);
```

Requests a restart of the current level.

Behavior:

- Sets restart to 1 and gamestate to 5.

### gameLevelQuit

```c
void gameLevelQuit(void);
```

Requests leaving the current level.

Behavior:

- Sets restart to 0 and gamestate to 5.

### gameLevelCompleted

```c
void gameLevelCompleted(void);
```

Ends play on the current level and records the result.

Behavior:

- Records the stats, sets gamestate to 4, pauses the clock, plays the closing sound and, for game types 1 through 7, opens the in game menu of each local player.

### gmStoryTick

```c
void gmStoryTick(void);
```

Completes a story level once any character has scored.

Behavior:

- When any character's score field is above 0, or unlockCombo holds, sets the completed flag and calls gameLevelCompleted.

### gmDeathmatchTick

```c
void gmDeathmatchTick(void);
```

Runs the kill announcements and the team score limit of deathmatch.

Behavior:

- Announces the first kill once. With a team score limit, ends the match when a team reaches it and warns every player at 3 and 2 kills left.

### gmBagTagTick

```c
void gmBagTagTick(void);
```

Tracks the bag holder and adds up the holding time.

Behavior:

- Announces a new holder, adds updateframesi to the holder's score and shows the score to a human holder.

### gmCtfTick

```c
void gmCtfTick(void);
```

Ends capture the flag when a team reaches the score limit.

Behavior:

- Checks teams 1 through 5 for a score equal to a nonzero curgameparms.scorelimit.

### knockoutSetup

```c
void knockoutSetup(void);
```

Collects the bag spawn pads of knockout from the level setup.

Behavior:

- Reads the type 1 records allowed by the create flags into kobagpos, takes the bag prop from the first and zeroes the spawn timer.

Note: Keeps at most 20 pads.

### gmKnockOutTick

```c
void gmKnockOutTick(void);
```

Pointer hazard: The level MUST give at least one bag pad, or the random pick divides by zero.

Ends knockout on the score limit and keeps up to two bags in play.

Behavior:

- While fewer than two bags are active, counts down a timer of 180 frames, 150 in eu, then puts a bag on a random free pad, reusing an idle one, and plays sound 200.

### gmEscortSetup

```c
void gmEscortSetup(void);
```

Finds the destination pad of the escort mode.

Behavior:

- Sets escortee_destpad from the first allowed type 16 setup record, or to -1.

### gmEscorteeReachedDest

```c
int gmEscorteeReachedDest(void);
```

Tells whether the escorted character has arrived.

Behavior:

- Compares the pad of the escort in mode 8 with escortee_destpad. No side effects.

Returns: 1 when it has arrived, else 0.

### gmEscortTick

```c
void gmEscortTick(void);
```

Pointer hazard: escort[0] MUST exist, since its data is read without a check.

Ends an escort match on a team score or on arrival.

Behavior:

- A score by any of teams 1 through 5 sets the failed flag, and arrival or unlockCombo sets the completed flag. Each calls gameLevelCompleted.

### getLastStandInfo

```c
LastStandInfo *getLastStandInfo(int id);
```

Finds the Last Stand description of a level.

Behavior:

- Searches the 5 entries of lsdesc. No side effects.

Parameters:

- `id`: Level number.

Returns: The matching entry, or null when none matches.

### gmLastStandAllBasesDestroyed

```c
int gmLastStandAllBasesDestroyed(void);
```

Tells whether every enemy base is destroyed.

Behavior:

- Counts a base as destroyed when the float at offset 532 is 1.0 or more. No side effects.

Returns: 1 when there is at least one base and all are destroyed, else 0.

### gmLastStandTick

```c
void gmLastStandTick(void);
```

Pointer hazard: The level MUST have an lsdesc entry, or a null pointer is read.

Fails Last Stand on its loss conditions and kills players who stay outside the area.

Behavior:

- Fails the level when all bases are destroyed, or with no bases when all players are dead. A player outside the radius gets a countdown, reset by returning, and is killed when it runs out.

### gameGetRankTeam

```c
int gameGetRankTeam(int id);
```

Gets the place of a team in the current team ranking.

Behavior:

- Searches gameranksteam. No side effects.

Parameters:

- `id`: Team number.

Returns: Zero based place, or 0 when the team is not ranked, which matches first place.

### gameGetRankChr

```c
int gameGetRankChr(int id);
```

Gets the place of a character in the current character ranking.

Behavior:

- Searches gamerankschr. No side effects.

Parameters:

- `id`: Character index.

Returns: Zero based place, or 0 when the character is not ranked, which matches first place.

### gameLevelTick

```c
void gameLevelTick(void);
```

Advances one frame of play: clock, rankings, limits and the mode rules.

Behavior:

- Adds updateframesi to gameframe, rebuilds both rankings, runs a challenge, warns and ends on the time limit and calls the tick of the game type.

### gameDeferedReset

```c
void gameDeferedReset(GameGameParms *parms);
```

Queues the parameters of the next game and starts leaving the current level.

Behavior:

- Copies them to deferedgameparms, then stops the music, sets gamestate to 6 and arms a 5 frame end countdown.

Parameters:

- `parms`: Parameters of the next game.

Note: Going to or from level 104 ends the level at once.

### gameRestart

```c
void gameRestart(void);
```

Resets the run state at the start of a level.

Behavior:

- Sets gamestate to 2, zeroes the frame count, unpauses, clears the flag bits above the low 20, and rebuilds the active teams and the total of the bot values.

### gameReset

```c
void gameReset(void);
```

Loads the game parameters for the level about to start.

Behavior:

- Takes them from a demo file or from the queued ones, forces one player on menu levels, sets the level and player counts and limit flags, then resets cheats and run state.

### gameResetAfter

```c
void gameResetAfter(void);
```

Finishes game setup once the level is loaded.

Behavior:

- Sets gamestate to 1 on levels 6 and 101 through 105, else 3, and sets up bag tag, escort, knockout or challenge state.

### gameTick

```c
void gameTick(void);
```

Runs the per frame game state machine.

Behavior:

- Plays the level, queues the next menu level after leaving, and while ending clears pad input and counts down to the level end once the music stops. Any of buttons 0x9f0 leaves level 105.

### gameEnd

```c
void gameEnd(void);
```

Shuts the level down.

Behavior:

- Sets gamestate to 2 and calls lvEnd.

---

## Related

- Uses: [include/game](../../include/game.md), [game_layout](../../include/game_layout.md)
- Used By: none
- Related Blobs: none
