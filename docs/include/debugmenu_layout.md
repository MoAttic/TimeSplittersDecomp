<!-- cakeunbake:generated, do not edit by hand -->

[Prev](credits_layout.md) | [Up](../Home.md) | [Next](decal_layout.md)

# debugmenu_layout

Source: `include/debugmenu_layout.h`

## Data

### struct DeferedResetArg

```c
struct DeferedResetArg
```

Original bug: exitlevel sets only mode, so every other member of the copied game parameters, including flags, is uninitialised stack data when gameReset later reads them.

GameGameParms-sized argument block for gameDeferedReset, of which the debug menu fills only the level number.

Behavior:

- exitlevel builds it on the stack and passes it as a GameGameParms. gameDeferedReset copies all 112 bytes into deferedgameparms before returning.

### struct Player

```c
struct Player
```

Debug menu view of a player record, reaching the player's own prop and the camera's viewed prop.

Behavior:

- currentplayer is cast to this by cyclepropview and getpropview. The player record is owned elsewhere.

### struct DebugmenuMenuItem

```c
struct DebugmenuMenuItem
```

Static definition of one debug menu entry, laid out as the MenuMenuItem that the menu code runs.

Behavior:

- Defined as initialised globals directly after their DebugmenuMenu header, which the menu code indexes as an array. menuStart lays each item out and overwrites its position and alignment in place.

Invariants:

- The member names differ from MenuMenuItem: 32-bit values here pack an alignment byte in the low byte and a coordinate in the high half.

### struct DebugmenuMenu

```c
struct DebugmenuMenu
```

Static header of one debug menu, laid out as the Menu that the menu code runs.

Behavior:

- Defined as an initialised global and passed to menuStart, directly or through an item with flag 0x40. Its items are the DebugmenuMenuItem globals that follow it in memory.

Invariants:

- The numitems items MUST be contiguous immediately after the header.

## Functions

None.

---

## Related

- Uses: none
- Used By: [debugmenu](../src/menu/debugmenu.md)
- Related Blobs: none
