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

Clears the match stats of all characters.

### statsResetStruct

```c
void statsResetStruct(PlayerStats *s);
```

Clears the stats of one character.

Parameters:

- `s`: Stats record to clear.

### statsRestart

```c
void statsRestart(void);
```

Clears the match stats, which is the same work as a reset.

### statsTick

```c
int statsTick(void);
```

Stats tick that reports the buttons the first player holds.

Returns: Held buttons of the first player.

### statsKillMade

```c
void statsKillMade(int *from, int *to);
```

Records a kill in the stats of the killer and the victim.

Parameters:

- `from`: Character that made the kill, or null for none.
- `to`: Character that died.

### statsBodyPartHit

```c
void statsBodyPartHit(int *chr_from, int *chr_to, int part);
```

Counts a hit on a body part for the shooter and the target.

Parameters:

- `chr_from`: Shooter character, or null.
- `chr_to`: Target character, or null.
- `part`: Body part number.

### statsGetMax

```c
int statsGetMax(int stat, int count);
```

Finds the character with the highest value of a stat.

Parameters:

- `stat`: Stat number.
- `count`: Number of characters to compare.

Returns: Index of the winner, or -1 when none.

### statsGetMin

```c
int statsGetMin(int stat, int count);
```

Finds the character with the lowest value of a stat.

Parameters:

- `stat`: Stat number.
- `count`: Number of characters to compare.

Returns: Index of the winner, or -1 when none.

### statsGetAverage

```c
float statsGetAverage(int stat, int count);
```

Averages a stat over the characters.

Parameters:

- `stat`: Stat number.
- `count`: Number of characters.

Returns: Mean value.

### statsCalc

```c
void statsCalc(void);
```

Derives the rates and ratios of the match stats from the raw counts.

### statsCalcMedals

```c
void statsCalcMedals(void);
```

Scores the characters and picks the medal winners of the match.

### statsSet

```c
void statsSet(int stat, int chr, float val);
```

Sets a match stat of a character.

Parameters:

- `stat`: Stat number.
- `chr`: Character id.
- `val`: New value.

Note: Ignored when the character id is out of range.

### statsAdd

```c
void statsAdd(int stat, int chr, float val);
```

Adds to a match stat of a character.

Parameters:

- `stat`: Stat number.
- `chr`: Character id.
- `val`: Amount to add.

Note: Ignored when the character id is out of range.

### statsGetStat

```c
float statsGetStat(int stat, int chr);
```

Reads a match stat of a character.

Parameters:

- `stat`: Stat number.
- `chr`: Character id.

Returns: Value, or 0 when the character id is out of range.

### statsGetGun

```c
float statsGetGun(int stat, int chr, int gun);
```

Reads a per gun stat of a character.

Parameters:

- `stat`: Stat number.
- `chr`: Character id.
- `gun`: Gun number below 33.

Returns: Value, or 0 when an index is out of range.

### statsGetChar

```c
float statsGetChar(int stat, int chr, int other);
```

Reads a stat of one character against another.

Parameters:

- `stat`: Stat number.
- `chr`: Character id.
- `other`: Other character id.

Returns: Value, or 0 when an id is out of range.

### statsSetGun

```c
void statsSetGun(int stat, int chr, int gun, float val);
```

Sets a per gun stat of a character.

Parameters:

- `stat`: Stat number.
- `chr`: Character id.
- `gun`: Gun number below 33.
- `val`: New value.

Note: Ignored when an index is out of range.

### statsAddGun

```c
void statsAddGun(int stat, int chr, int gun, float val);
```

Adds to a per gun stat of a character.

Parameters:

- `stat`: Stat number.
- `chr`: Character id.
- `gun`: Gun number below 33.
- `val`: Amount to add.

Note: Ignored when an index is out of range.

### statsSetChar

```c
void statsSetChar(int stat, int chr, int chr2, float val);
```

Sets a stat of one character against another.

Parameters:

- `stat`: Stat number.
- `chr`: Character id.
- `chr2`: Other character id.
- `val`: New value.

Note: Ignored when an id is out of range.

### statsAddChar

```c
void statsAddChar(int stat, int chr, int chr2, float val);
```

Adds to a stat of one character against another.

Parameters:

- `stat`: Stat number.
- `chr`: Character id.
- `chr2`: Other character id.
- `val`: Amount to add.

Note: Ignored when an id is out of range.

### statsLifeReset

```c
void statsLifeReset(StatsLifeStats *stats);
```

Clears a lifetime stats record.

Parameters:

- `stats`: Record to clear.

### statsAddToLife

```c
void statsAddToLife(StatsLifeStats *life, int player);
```

Adds the match stats of a player into a lifetime record.

Parameters:

- `life`: Lifetime record to update.
- `player`: Player index.

### statsGetOverallLifestats

```c
void statsGetOverallLifestats(StatsLifeStats *out, StatsLifeStats *lifeA, StatsLifeStats *lifeB, StatsLifeStats *lifeC);
```

Sums three lifetime records into one overall record.

Parameters:

- `out`: Receives the sum.
- `lifeA`: First record.
- `lifeB`: Second record.
- `lifeC`: Third record.

### statsGetAward

```c
int statsGetAward(int player, int slot);
```

Gets one of the awards a player won.

Parameters:

- `player`: Player index below 4.
- `slot`: Award slot below 3.

Returns: Award id, or 0 when out of range.

### statsGetNumAwards

```c
int statsGetNumAwards(int player);
```

Counts the awards a player won.

Parameters:

- `player`: Player index below 4.

Returns: Number of awards, up to 3.

---

## Related

- Uses: [include/game](../../include/game.md), [include/stats](../../include/stats.md), [stats_layout](../../include/stats_layout.md)
- Used By: none
- Related Blobs: none
