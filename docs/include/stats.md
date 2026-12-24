<!-- cakeunbake:generated, do not edit by hand -->

[Prev](starfield_layout.md) | [Up](../Home.md) | [Next](stats_layout.md)

# stats

Source: `include/stats.h`

## Data

### struct PlayerStats

```c
struct PlayerStats
```

Original bug: statsCalcMedals averages stat 46 by adding every value to the already computed average before dividing by the participant count, so that average is too high for the scores that use it.

Statistics of one character for the current match: numbered totals, per weapon and per opponent tables, and kill streak tracking.

Behavior:

- matchstats holds 14, one per character; statsReset clears them at the start of a match, game code adds to them through statsAdd and its relatives, and statsCalc and statsCalcMedals derive ratios and awards at the end. Accessors ignore character numbers past the participants of the game type.

## Functions

None.

---

## Related

- Uses: [stats_layout](stats_layout.md)
- Used By: [src/game/stats](../src/game/stats.md)
- Related Blobs: none
