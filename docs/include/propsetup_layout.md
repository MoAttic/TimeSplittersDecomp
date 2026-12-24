<!-- cakeunbake:generated, do not edit by hand -->

[Prev](prop_layout.md) | [Up](../Home.md) | [Next](ps2regs.md)

# propsetup_layout

Source: `include/propsetup_layout.h`

## Data

### struct PropData

```c
struct PropData
```

View of a character record with its two hands and the direction used for the editor's aim ray.

Behavior:

- Reached from the current player's prop in propEditMove; owned by the character system.

### struct PropsetupPlayer

```c
struct PropsetupPlayer
```

View of the current player as the prop editor sees it: position, prop, room and the result of the last aim test.

Behavior:

- Overlays currentplayer. propEditMove writes the hit result fields and propEditCreate reads them to place a new prop.

Note: aimpos and aimdir are the two output vectors of bgLineTest.

## Functions

None.

---

## Related

- Uses: [chr_layout](chr_layout.md)
- Used By: [propsetup](../src/propsetup/propsetup.md)
- Related Blobs: none
