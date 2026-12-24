<!-- cakeunbake:generated, do not edit by hand -->

[Prev](prop_layout.md) | [Up](../Home.md) | [Next](ps2regs.md)

# propsetup_layout

Source: `include/propsetup_layout.h`

## Data

### struct PropsetupProp

```c
struct PropsetupProp
```

View of a prop as the in game prop placement editor handles it: ids, flags, position, heading and data record.

Behavior:

- Instances are created with propNew and destroyed with propDelete by the editor; the prop system owns their storage, so a pointer is invalid after propEditChange replaces the prop.

### struct PropData

```c
struct PropData
```

View of a character record with its two attached props and the direction used for the editor's aim ray.

Behavior:

- Reached from the current player's prop in propEditMove; owned by the character system.

### struct PropType

```c
struct PropType
```

One entry of the prop definition table, exposing only the prop type.

Behavior:

- proptable is static data indexed by prop number; the editor reads indices 0 to 713.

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

- Uses: none
- Used By: [propsetup](../src/propsetup/propsetup.md)
- Related Blobs: none
