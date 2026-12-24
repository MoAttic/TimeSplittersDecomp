<!-- cakeunbake:generated, do not edit by hand -->

[Prev](fwalk_layout.md) | [Up](../Home.md) | [Next](game_layout.md)

# game

Source: `include/game.h`

## Data

### struct TeamName

```c
struct TeamName
```

Name and colour of one team.

Behavior:

- Entries of a static table indexed by team number; read only. gameGetTeamName reads the name, and front_mpg.c reads the colour through a same-shaped teamdata declaration.

### struct BagSpawn

```c
struct BagSpawn
```

Pointer hazard: enemyAddToBagList stops its count at 6 but still writes entry 6, past the end, on any further call.

One bag prop placed in the level and the pad recorded for it.

Behavior:

- The six-entry bagspawn array is cleared and appended to by enemy.c; the knockout tick, AI and radar read the props. The props are not owned here.

## Functions

None.

---

## Related

- Uses: [game_layout](game_layout.md)
- Used By: [frontfx](../src/front/frontfx.md), [loading](../src/front/loading.md), [credits](../src/fx/credits.md), [imageproc](../src/fx/imageproc.md), [challenge](../src/game/challenge.md), [demo](../src/game/demo.md), [src/game/game](../src/game/game.md), [src/game/stats](../src/game/stats.md), [gun](../src/gun/gun.md), [debugmenu](../src/menu/debugmenu.md), [ob](../src/ob/ob.md), [car](../src/prop/car.md), [src/prop/prop](../src/prop/prop.md), [special](../src/prop/special.md), [timers](../src/timer/timers.md)
- Related Blobs: none
