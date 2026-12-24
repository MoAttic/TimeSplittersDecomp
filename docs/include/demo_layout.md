<!-- cakeunbake:generated, do not edit by hand -->

[Prev](decal_layout.md) | [Up](../Home.md) | [Next](dl_layout.md)

# demo_layout

Source: `include/demo_layout.h`

## Data

### struct DemoStart

```c
struct DemoStart
```

Game parameter block, 112 bytes, that demoStart builds on the stack to start a level for demo playback.

Behavior:

- demoStart zeroes it, sets two words and passes it to gameDeferedReset, which copies it as GameGameParms. It does not outlive the call.

## Functions

None.

---

## Related

- Uses: none
- Used By: [demo](../src/game/demo.md)
- Related Blobs: none
