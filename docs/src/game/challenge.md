<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../fx/zbtest.md) | [Up](../../Home.md) | [Next](cheats.md)

# challenge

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

## Functions

### challengeGetSetupNum

```c
ChallengeDef *challengeGetSetupNum(int idx);
```

Gets the definition of a challenge by number.

Parameters:

- `idx`: Challenge number.

Returns: Challenge definition.

### challengeGetSetup

```c
ChallengeDef *challengeGetSetup(void);
```

Gets the definition of the challenge being played.

Returns: Challenge definition of the current game setup.

### challengeGetScore

```c
int challengeGetScore(void);
```

Gets the score of the current challenge run.

Returns: Current challenge score.

### challengeIsBestScore

```c
int challengeIsBestScore(void);
```

Tells whether the score of this run beats the saved record of the first player.

Returns: 1 when it is a new best, else 0.

Note: How the scores compare depends on the challenge, since some count down and some count up.

### challengeFormatScore

```c
char *challengeFormatScore(int idx, int score);
```

Formats a challenge score as text according to the score type of the challenge.

Parameters:

- `idx`: Challenge number.
- `score`: Raw score value.

Returns: Text in the shared format buffer.

Note: The score type decides between a time, a count and a plain number.

### challengeGetScoreCondition

```c
ChallengeCondition *challengeGetScoreCondition(int idx);
```

Finds the condition of a challenge that defines its score.

Parameters:

- `idx`: Challenge number.

Returns: The condition with the score flag, or null when none is flagged.

### challengeRestart

```c
void challengeRestart(void);
```

Clears the challenge score at the start of a run.

### GetChallengeTimeLeft

```c
int GetChallengeTimeLeft(void);
```

Gets the frames left before the time limit of the current challenge.

Returns: Frames remaining, or 0 when the challenge has no time limit.

### challengeGetDisplayScore

```c
void challengeGetDisplayScore(const char **label, char **value);
```

Chooses the label and value text shown for the current challenge score.

Parameters:

- `label`: Receives the label text, or null when none is shown.
- `value`: Receives the formatted value text.

### challengeGetDisplayFailed

```c
void challengeGetDisplayFailed(const char **outLabel, char **value, const char **message);
```

Chooses the label, value and message shown when the challenge is failed.

Parameters:

- `outLabel`: Receives the label text.
- `value`: Receives the value text.
- `message`: Receives the failure message.

### DisplayChallengeDebug

```c
void DisplayChallengeDebug(void);
```

Debug hook that refreshes the time left of the current challenge.

### challengeMessagesTick

```c
void challengeMessagesTick(void);
```

Shows the time warning and other timed messages of a challenge.

Note: The warning frame count is 500 in eu and 600 in the other versions.

### challengeTick

```c
void challengeTick(void);
```

Checks the conditions of the current challenge each frame and completes or fails it.

---

## Related

- Uses: [challenge_layout](../../include/challenge_layout.md)
- Used By: none
- Related Blobs: none
