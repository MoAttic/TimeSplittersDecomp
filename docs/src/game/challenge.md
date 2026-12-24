<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../fx/zbtest.md) | [Up](../../Home.md) | [Next](cheats.md)

# challenge

Source: `src/game/challenge.c`

## Data

### struct ChallengeChr

```c
struct ChallengeChr
```

One 16 byte entry of the character list of a challenge.

Behavior:

- displayChallengeDebug walks chrset from its first entry until one with a negative chr, and changes nothing.

Invariants:

- `chr` is the character number of the entry. A negative value MUST end the list.
- `pad` fills bytes 4 through 7. This unit does not read it.
- `flags` is the word at byte 8. This unit does not read it.
- `unk0c` is the word at byte 12. This unit does not read it.

## Functions

### challengeGetSetupNum

```c
ChallengeDef *challengeGetSetupNum(int idx);
```

Gets the definition of a challenge by number.

Behavior:

- Indexes challengedefs. No side effects.

Parameters:

- `idx`: Challenge number, 0 through 26. It is not checked.

Returns: Its definition.

### challengeGetSetup

```c
ChallengeDef *challengeGetSetup(void);
```

Gets the definition of the challenge selected in the game parameters.

Behavior:

- Indexes challengedefs with curgameparms.challengenum. No side effects.

Returns: The definition of that challenge.

### challengeGetScore

```c
int challengeGetScore(void);
```

Gets the score of the current challenge run.

Behavior:

- Reads challengescore. No side effects.

Returns: The raw score.

### challengeIsBestScore

```c
int challengeIsBestScore(void);
```

Tells whether this run beats the first player's saved record for the challenge.

Behavior:

- Only a completed run can count. A challenge never played counts as beaten, and else the compare type of the score condition decides whether lower, equal or higher wins.

Returns: 1 for a new best, else 0.

### challengeFormatScore

```c
char *challengeFormatScore(int idx, int score);
```

Pointer hazard: The challenge MUST have a score condition, or a null pointer is read.

Formats a raw challenge score as text for display.

Behavior:

- The score type of the challenge picks a time, a kill count, a health percentage from a 16.16 value, a whole number from a 16.16 value, or a plain number.

Parameters:

- `idx`: Challenge number, 0 through 26.
- `score`: Raw score in the units of that challenge.

Returns: Text in a shared format buffer, valid until the next formatting call.

### challengeGetScoreCondition

```c
ChallengeCondition *challengeGetScoreCondition(int idx);
```

Finds the condition of a challenge whose value is its score.

Behavior:

- Returns the first condition with flag bit 8 set. No side effects.

Parameters:

- `idx`: Challenge number, 0 through 26.

Returns: The condition, or null when none is flagged.

### challengeRestart

```c
void challengeRestart(void);
```

Clears the challenge score at the start of a run.

Behavior:

- Zeroes challengescore.

### getChallengeTimeLeft

```c
int getChallengeTimeLeft(void);
```

Gets the frames left before the time condition of the current challenge.

Behavior:

- Uses the first condition of type 0 and subtracts gameframe from its time. No side effects.

Returns: The frames left, negative once past the limit, or 0 when the challenge has no time condition.

### challengeGetDisplayScore

```c
void challengeGetDisplayScore(const char **label, char **value);
```

Picks the progress label and value text of the current challenge.

Behavior:

- Always writes label. Challenges 0, 1 and 8 show stat 23 of player 0 against the stat target, 9 through 11 the glass left, 15 the barrels left and 17 the team score of character 1.

Parameters:

- `label`: Receives the label, or null for any other challenge.
- `value`: Receives text in a shared buffer. It is left as it was when there is nothing to show.

### challengeGetDisplayFailed

```c
void challengeGetDisplayFailed(const char **outLabel, char **value, const char **message);
```

Picks the text shown when the current challenge is failed.

Behavior:

- Clears all three outputs. In an escort game it only reports a dead escort. Else it gives a king death or rule message for challenges 12 through 14, or a score label and value.

Parameters:

- `outLabel`: Receives the value label, or null.
- `value`: Receives the value text in a shared buffer, or null.
- `message`: Receives the failure message, or null.

### displayChallengeDebug

```c
void displayChallengeDebug(void);
```

Holds the remains of a challenge debug display.

Behavior:

- Reads the current challenge, its time left and for challenges 12 through 14 its character list, and changes nothing.

### challengeMessagesTick

```c
void challengeMessagesTick(void);
```

Warns the first player once when a losing time limit is near.

Behavior:

- When a type 0 condition with flag bit 1 has under 600 frames left, 500 in eu, shows the hurry message, plays sound 200 and sets bit 2 of curgameparms.challengeflags.

### challengeTick

```c
void challengeTick(void);
```

Judges the conditions of the current challenge and ends the level on a win or a loss.

Behavior:

- Compares each condition value with its target, records the flagged one as the score, sets completed bit 0x10000000 or failed bit 0x20000000 and calls gameLevelCompleted, then runs challengeMessagesTick.

Note: A met condition with flag bit 1 fails the run at once. Flag bit 2 marks a condition a win requires, and bit 4 one that ends the run.

---

## Related

- Uses: [challenge_layout](../../include/challenge_layout.md), [include/game](../../include/game.md)
- Used By: none
- Related Blobs: none
