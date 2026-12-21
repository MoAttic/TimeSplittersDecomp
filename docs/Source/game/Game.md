<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Demo) | [Up](Home) | [Next](Signon)

# Game

Source: `src/game/game.c`

## Data

### struct GameParms

```c
struct GameParms
```

No docblock yet.

### struct RankEntry

```c
struct RankEntry
```

No docblock yet.

### struct LastStandInfo

```c
struct LastStandInfo
```

No docblock yet.

### struct ChrInfo

```c
struct ChrInfo
```

No docblock yet.

### struct EscortData

```c
struct EscortData
```

No docblock yet.

### struct Prop

```c
struct Prop
```

No docblock yet.

### struct LvSetupProp

```c
struct LvSetupProp
```

No docblock yet.

### struct LvSetup

```c
struct LvSetup
```

No docblock yet.

### struct TeamName

```c
struct TeamName
```

No docblock yet.

### struct RankChallengeChr

```c
struct RankChallengeChr
```

No docblock yet.

### struct RankChallenge

```c
struct RankChallenge
```

No docblock yet.

### struct LevelStats

```c
struct LevelStats
```

No docblock yet.

### struct ChallengeStats

```c
struct ChallengeStats
```

No docblock yet.

### struct StatusStats

```c
struct StatusStats
```

No docblock yet.

### struct StatusChar

```c
struct StatusChar
```

No docblock yet.

### struct StatusProp

```c
struct StatusProp
```

No docblock yet.

### struct StatusPlayer

```c
struct StatusPlayer
```

No docblock yet.

### struct BagTagPlayer

```c
struct BagTagPlayer
```

No docblock yet.

### struct BagPad

```c
struct BagPad
```

No docblock yet.

### struct BagData

```c
struct BagData
```

No docblock yet.

### struct BagProp

```c
struct BagProp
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

### struct LsData

```c
struct LsData
```

No docblock yet.

### struct LsProp

```c
struct LsProp
```

No docblock yet.

### struct LsPlayer

```c
struct LsPlayer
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

### struct GameTickFront

```c
struct GameTickFront
```

No docblock yet.

## Functions

### gameGetTeamName

```c
char *gameGetTeamName(int team);
```

No docblock yet.

### gameFormatBagTagTime

```c
char *gameFormatBagTagTime(int ticks);
```

No docblock yet.

### gameFormatTime

```c
char *gameFormatTime(int ticks);
```

No docblock yet.

### gameModeDisplayRank

```c
int gameModeDisplayRank(void);
```

No docblock yet.

### UnlockCombo

```c
int UnlockCombo(void);
```

No docblock yet.

### UnlockCombo2

```c
int UnlockCombo2(void);
```

No docblock yet.

### gameStatusUpdated

```c
int gameStatusUpdated(void);
```

No docblock yet.

### gameEndLevelSound

```c
void gameEndLevelSound(void);
```

No docblock yet.

### gameLevelRestart

```c
void gameLevelRestart(void);
```

No docblock yet.

### gameLevelQuit

```c
void gameLevelQuit(void);
```

No docblock yet.

### gameLevelCompleted

```c
void gameLevelCompleted(void);
```

No docblock yet.

### gmStoryTick

```c
void gmStoryTick(void);
```

No docblock yet.

### gmDeathmatchTick

```c
void gmDeathmatchTick(void);
```

No docblock yet.

### gmBagTagTick

```c
void gmBagTagTick(void);
```

No docblock yet.

### gmCtfTick

```c
void gmCtfTick(void);
```

No docblock yet.

### knockoutSetup

```c
void knockoutSetup(void);
```

No docblock yet.

### gmKnockOutTick

```c
void gmKnockOutTick(void);
```

No docblock yet.

### gmEscortSetup

```c
void gmEscortSetup(void);
```

No docblock yet.

### gmEscorteeReachedDest

```c
int gmEscorteeReachedDest(void);
```

No docblock yet.

### gmEscortTick

```c
void gmEscortTick(void);
```

No docblock yet.

### getLastStandInfo

```c
LastStandInfo *getLastStandInfo(int id);
```

No docblock yet.

### gmLastStandAllBasesDestroyed

```c
int gmLastStandAllBasesDestroyed(void);
```

No docblock yet.

### gmLastStandTick

```c
void gmLastStandTick(void);
```

No docblock yet.

### gameGetRankTeam

```c
int gameGetRankTeam(int id);
```

No docblock yet.

### gameGetRankChr

```c
int gameGetRankChr(int id);
```

No docblock yet.

### gameLevelTick

```c
void gameLevelTick(void);
```

No docblock yet.

### gameDeferedReset

```c
void gameDeferedReset(GameParms *parms);
```

No docblock yet.

### gameRestart

```c
void gameRestart(void);
```

No docblock yet.

### gameReset

```c
void gameReset(void);
```

No docblock yet.

### gameResetAfter

```c
void gameResetAfter(void);
```

No docblock yet.

### gameTick

```c
void gameTick(void);
```

No docblock yet.

### gameEnd

```c
void gameEnd(void);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
