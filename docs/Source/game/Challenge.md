<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Zbtest) | [Up](Home) | [Next](Cheats)

# Challenge

Source: `src/game/challenge.c`

## Data

### struct ChallengeCondition

```c
struct ChallengeCondition
```

No docblock yet.

### struct ChallengeChr

```c
struct ChallengeChr
```

No docblock yet.

### struct ChallengeDef

```c
struct ChallengeDef
```

No docblock yet.

### struct GameParms

```c
struct GameParms
```

No docblock yet.

### struct ChallengeRecord

```c
struct ChallengeRecord
```

No docblock yet.

### struct ChallengePlayerScores

```c
struct ChallengePlayerScores
```

No docblock yet.

### struct ChallengeProp

```c
struct ChallengeProp
```

No docblock yet.

## Functions

### challengeGetSetupNum

```c
ChallengeDef *challengeGetSetupNum(int idx);
```

No docblock yet.

### challengeGetSetup

```c
ChallengeDef *challengeGetSetup(void);
```

No docblock yet.

### challengeGetScore

```c
int challengeGetScore(void);
```

No docblock yet.

### challengeIsBestScore

```c
int challengeIsBestScore(void);
```

No docblock yet.

### challengeFormatScore

```c
char *challengeFormatScore(int idx, int score);
```

No docblock yet.

### challengeGetScoreCondition

```c
ChallengeCondition *challengeGetScoreCondition(int idx);
```

No docblock yet.

### challengeRestart

```c
void challengeRestart(void);
```

No docblock yet.

### GetChallengeTimeLeft

```c
int GetChallengeTimeLeft(void);
```

No docblock yet.

### challengeGetDisplayScore

```c
void challengeGetDisplayScore(const char **label, char **value);
```

No docblock yet.

### challengeGetDisplayFailed

```c
void challengeGetDisplayFailed(const char **outLabel, char **value, const char **message);
```

No docblock yet.

### DisplayChallengeDebug

```c
void DisplayChallengeDebug(void);
```

No docblock yet.

### challengeMessagesTick

```c
void challengeMessagesTick(void);
```

No docblock yet.

### challengeTick

```c
void challengeTick(void);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
