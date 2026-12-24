<!-- cakeunbake:generated, do not edit by hand -->

[Prev](vsprintf_layout.md) | [Up](../Home.md) | [Next](wsetup_layout.md)

# weather_layout

Source: `include/weather_layout.h`

## Data

### struct Weather

```c
struct Weather
```

Original bug: In US 1.1 weatherCalcWindStrengthInDir ignores the position and direction and returns the z component of the current wind.

State of the level weather, which supplies the wind used by particle and prop effects; its members differ between US 1.1 and the other builds.

Behavior:

- A single static object in weather.c, zeroed by weatherRestart, configured by weatherSet and advanced by weatherTick each frame. US 1.1 blends between random wind vectors; other builds evaluate sine based gusts from a clock and a position.

Note: weatherSet takes no arguments, so the weather type and intensity that lvsetup.c passes from the level setup are ignored.

## Functions

None.

---

## Related

- Uses: none
- Used By: [weather](../src/fx/weather.md)
- Related Blobs: none
