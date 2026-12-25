<!-- cakeunbake:generated, do not edit by hand -->

[Prev](signon.md) | [Up](../../Home.md) | [Next](unlock.md)

# stats

Source: `src/game/stats.c`

## Data

None.

## Functions

### statsReset

```c
void statsReset(void);
```

Clears the match stats of all 14 characters.

Behavior:

- Clears each record and its kill streak state.

### statsResetStruct

```c
void statsResetStruct(PlayerStats *s);
```

Zeroes the counters of one match stats record.

Behavior:

- Zeroes the plain, per gun and per character stats, then sets stat 66, the shortest life, to the largest float. The kill streak fields are left.

Parameters:

- `s`: Record to clear.

### statsRestart

```c
void statsRestart(void);
```

Clears the match stats for a restart.

Behavior:

- Calls statsReset.

### statsTick

```c
int statsTick(void);
```

Reads the held buttons of the first player and changes nothing.

Behavior:

- Calls joyBut for player 0.

Returns: The held button mask.

### statsKillMade

```c
void statsKillMade(int *from, int *to);
```

Records one death in the stats of the victim and the killer.

Behavior:

- Counts kills, deaths and suicides, updates the kill streak, the most kills in 3 seconds and the chain of kills 2 seconds apart, and closes the life of the victim.

Parameters:

- `from`: Character record of the killer, or null for none.
- `to`: Character record of the victim. It MUST NOT be null.

Note: Characters are valid below 14, and in story, challenge and Last Stand only below 4.

### statsBodyPartHit

```c
void statsBodyPartHit(int *chr_from, int *chr_to, int part);
```

Counts a hit by the body part struck.

Behavior:

- Parts 0 to 2 add to stat 15 of the shooter, 3 to 10 to stat 16, 11 to stat 13 and 12 to 17 to stat 17. Part 11 also adds to stat 27 of the target.

Parameters:

- `chr_from`: Shooter record, or null.
- `chr_to`: Target record. It MUST NOT be null for part 11.
- `part`: Body part number, 0 through 17. Others are ignored.

### statsGetMax

```c
int statsGetMax(int stat, int count);
```

Finds the character with the highest value of a stat.

Behavior:

- Compares the first count characters. Ties keep the lowest index.

Parameters:

- `stat`: Stat number, 0 through 68. It is not checked.
- `count`: Number of characters to compare.

Returns: Its index, or -1 when no value is above -1.

### statsGetMin

```c
int statsGetMin(int stat, int count);
```

Finds the character with the lowest value of a stat.

Behavior:

- Compares the first count characters. Ties keep the lowest index.

Parameters:

- `stat`: Stat number, 0 through 68. It is not checked.
- `count`: Number of characters to compare.

Returns: Its index, or -1 when no value is below statsFloatLimits[1].

### statsGetAverage

```c
float statsGetAverage(int stat, int count);
```

Averages a stat over the first characters.

Behavior:

- Sums the stat and divides by count. No side effects.

Parameters:

- `stat`: Stat number, 0 through 68. It is not checked.
- `count`: Number of characters. It MUST NOT be 0.

Returns: The mean.

### statsCalc

```c
void statsCalc(void);
```

Derives the rates of the match stats from the raw counts.

Behavior:

- For each participant writes accuracy and hit ratios, the most used gun with its use and share, and a per second rate of gun stat 4.

### statsCalcMedals

```c
void statsCalcMedals(void);
```

Scores the characters and hands each human player up to three medals.

Behavior:

- Does nothing in story, challenge and Last Stand. After over 60 seconds it draws unused medals at random from those each player qualifies for and stores their ids and texts.

Note: With a single character in the match the only medal possible is 43, drawn one time in ten.

### statsSet

```c
void statsSet(int stat, int chr, float val);
```

Sets a match stat of a character.

Behavior:

- Writes the value, or nothing when chr is above the limit.

Parameters:

- `stat`: Stat number, 0 through 68. It is not checked.
- `chr`: Character index. A negative one is not rejected.
- `val`: New value.

Note: Characters are valid below 14, and in story, challenge and Last Stand only below 4.

### statsAdd

```c
void statsAdd(int stat, int chr, float val);
```

Adds to a match stat of a character.

Behavior:

- Adds the value, or nothing when chr is above the limit.

Parameters:

- `stat`: Stat number, 0 through 68. It is not checked.
- `chr`: Character index. A negative one is not rejected.
- `val`: Amount to add.

Note: Characters are valid below 14, and in story, challenge and Last Stand only below 4.

### statsGetStat

```c
float statsGetStat(int stat, int chr);
```

Reads a match stat of a character.

Behavior:

- No side effects.

Parameters:

- `stat`: Stat number, 0 through 68. It is not checked.
- `chr`: Character index. A negative one is not rejected.

Returns: The value, or 0 when chr is above the limit.

Note: Characters are valid below 14, and in story, challenge and Last Stand only below 4.

### statsGetGun

```c
float statsGetGun(int stat, int chr, int gun);
```

Reads a per gun match stat of a character.

Behavior:

- No side effects.

Parameters:

- `stat`: Gun stat, 0 through 4.
- `chr`: Character index. A negative one is not rejected.
- `gun`: Gun number below 33.

Returns: The value, or 0 when chr or gun is above its limit.

Note: Characters are valid below 14, and in story, challenge and Last Stand only below 4.

### statsGetChar

```c
float statsGetChar(int stat, int chr, int other);
```

Reads a match stat of one character against another.

Behavior:

- No side effects.

Parameters:

- `stat`: Pair stat, 0 through 5.
- `chr`: Character index. A negative one is not rejected.
- `other`: Other character index, with the same limit as chr.

Returns: The value, or 0 when an index is above the limit.

Note: Characters are valid below 14, and in story, challenge and Last Stand only below 4.

### statsSetGun

```c
void statsSetGun(int stat, int chr, int gun, float val);
```

Sets a per gun match stat of a character.

Behavior:

- Writes the value, or nothing when chr or gun is above its limit.

Parameters:

- `stat`: Gun stat, 0 through 4.
- `chr`: Character index. A negative one is not rejected.
- `gun`: Gun number below 33.
- `val`: New value.

Note: Characters are valid below 14, and in story, challenge and Last Stand only below 4.

### statsAddGun

```c
void statsAddGun(int stat, int chr, int gun, float val);
```

Adds to a per gun match stat of a character.

Behavior:

- Adds the value, or nothing when chr or gun is above its limit.

Parameters:

- `stat`: Gun stat, 0 through 4.
- `chr`: Character index. A negative one is not rejected.
- `gun`: Gun number below 33.
- `val`: Amount to add.

Note: Characters are valid below 14, and in story, challenge and Last Stand only below 4.

### statsSetChar

```c
void statsSetChar(int stat, int chr, int chr2, float val);
```

Sets a match stat of one character against another.

Behavior:

- Writes the value, or nothing when an index is above the limit.

Parameters:

- `stat`: Pair stat, 0 through 5.
- `chr`: Character index. A negative one is not rejected.
- `chr2`: Other character index, with the same limit as chr.
- `val`: New value.

Note: Characters are valid below 14, and in story, challenge and Last Stand only below 4.

### statsAddChar

```c
void statsAddChar(int stat, int chr, int chr2, float val);
```

Adds to a match stat of one character against another.

Behavior:

- Adds the value, or nothing when an index is above the limit.

Parameters:

- `stat`: Pair stat, 0 through 5.
- `chr`: Character index. A negative one is not rejected.
- `chr2`: Other character index, with the same limit as chr.
- `val`: Amount to add.

Note: Characters are valid below 14, and in story, challenge and Last Stand only below 4.

### statsLifeReset

```c
void statsLifeReset(StatsLifeStats *stats);
```

Empties a lifetime stats record.

Behavior:

- Zeroes the totals, gun use counts, splitters, wins, distance and earned medals. The gun times are left as they were.

Parameters:

- `stats`: Record to clear.

### statsAddToLife

```c
void statsAddToLife(StatsLifeStats *life, int player);
```

Folds the match stats of a player into a lifetime record.

Behavior:

- Adds the totals and gun use, keeps the best streaks and marks the medals won outside story, challenge and Last Stand. totals[0] is left to the caller.

Parameters:

- `life`: Record to update.
- `player`: Player index, 0 through 3.

### statsGetOverallLifestats

```c
void statsGetOverallLifestats(StatsLifeStats *out, StatsLifeStats *lifeA, StatsLifeStats *lifeB, StatsLifeStats *lifeC);
```

Combines three lifetime records into one.

Behavior:

- Sums the counts, times and distance and keeps the best of the three streak values.

Parameters:

- `out`: Receives the combined record.
- `lifeA`: First record.
- `lifeB`: Second record, which alone supplies the earned medals.
- `lifeC`: Third record.

Note: splitters and wins are set to -1 rather than summed.

### statsGetAward

```c
int statsGetAward(int player, int slot);
```

Gets the award text of a player by slot.

Behavior:

- Reads the awards table. No side effects.

Parameters:

- `player`: Player index below 4.
- `slot`: Award slot below 3.

Returns: The stored text pointer as an int, or 0 for an empty or out of range slot.

### statsGetNumAwards

```c
int statsGetNumAwards(int player);
```

Counts the awards of a player.

Behavior:

- Counts the nonzero award slots. No side effects.

Parameters:

- `player`: Player index below 4.

Returns: 0 through 3, and 0 for a player of 4 or more.

---

## Related

- Uses: [include/enemy](../../include/enemy.md), [include/game](../../include/game.md), [include/stats](../../include/stats.md), [stats_layout](../../include/stats_layout.md)
- Used By: none
- Related Blobs: none
