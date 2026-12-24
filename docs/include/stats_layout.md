<!-- cakeunbake:generated, do not edit by hand -->

[Prev](stats.md) | [Up](../Home.md) | [Next](texbuf.md)

# stats_layout

Source: `include/stats_layout.h`

## Data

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

## Functions

None.

---

## Related

- Uses: [challenge_layout](challenge_layout.md), [chr_layout](chr_layout.md)
- Used By: [include/stats](stats.md), [src/game/stats](../src/game/stats.md)
- Related Blobs: none
