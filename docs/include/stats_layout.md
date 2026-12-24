<!-- cakeunbake:generated, do not edit by hand -->

[Prev](stats.md) | [Up](../Home.md) | [Next](texbuf.md)

# stats_layout

Source: `include/stats_layout.h`

## Data

### struct StatsGameParms

```c
struct StatsGameParms
```

The fields of the global game settings that statistics depend on.

Behavior:

- The type stats.h gives curgameparms; stats.c only reads it. Game types 6 and 7 and flag 0x20 limit the counted characters to four.

### struct StatsLifeStats

```c
struct StatsLifeStats
```

Career statistics of a profile for one play category, accumulated match by match and saved with the profile.

Behavior:

- A profile holds three (story, arcade, challenge). statsAddToLife adds a finished match, statsGetOverallLifestats sums the three, and statsLifeReset clears one. The front end reads the same bytes as LifeStats.

Invariants:

- gunTimes and gunTimeLast MUST stay adjacent: statsGetOverallLifestats sums 34 floats starting at gunTimes.

Note: statsLifeReset does not clear gunTimes or gunTimeLast; statsNew zeroes the whole profile block before calling it.

### struct StatsChrInfo

```c
struct StatsChrInfo
```

Per character record seen only for the team number.

Behavior:

- Elements of the global chrinfo array, owned by the character system; statsCalcMedals reads the team of one winner.

## Functions

None.

---

## Related

- Uses: none
- Used By: [include/stats](stats.md), [src/game/stats](../src/game/stats.md)
- Related Blobs: none
