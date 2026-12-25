<!-- cakeunbake:generated, do not edit by hand -->

[Prev](ob_layout.md) | [Up](../Home.md) | [Next](pad_layout.md)

# pad

Source: `include/pad.h`

## Data

### struct Plug

```c
struct Plug
```

Connection point of a map tile: which tile pad it is and which doors it belongs to.

Behavior:

- Static lists reached through tileplugpads by tile number; read by padAddTilePads. A list ends with an extref of 0 or less.

## Functions

None.

---

## Related

- Uses: [pad_layout](pad_layout.md)
- Used By: [src/enemy/enemy](../src/enemy/enemy.md), [lvsetup](../src/lv/lvsetup.md), [src/pad/pad](../src/pad/pad.md), [player](../src/player/player.md)
- Related Blobs: none
