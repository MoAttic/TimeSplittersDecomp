<!-- cakeunbake:generated, do not edit by hand -->

[Prev](challenge_layout.md) | [Up](../Home.md) | [Next](chr.md)

# cheats_layout

Source: `include/cheats_layout.h`

## Data

### struct CheatsGameParms

```c
struct CheatsGameParms
```

View of the global match setup (curgameparms) exposing the game mode and match flags that decide which cheats a level allows.

Behavior:

- Not allocated through this type: it overlays the statically allocated curgameparms that other modules fill in during game setup. cheatsReset reads it when a level starts and writes nothing to it.

### struct cheatsUnlockDef

```c
struct cheatsUnlockDef
```

Unlock requirement of one cheat, laid out as an unlock set holding exactly one save data condition.

Behavior:

- One static instance per cheat in cheats.c, referenced by the cheatdefs table and passed to unlockedset, which reads it as an UnlockSet (a count followed by four word definitions). Never modified or freed.

Invariants:

- cheatId is 1 in every instance, so only one definition follows it.

Note: The field names do not match what unlockedset does with the words; the F descriptions give the real meaning.

## Functions

None.

---

## Related

- Uses: none
- Used By: [cheats](../src/game/cheats.md)
- Related Blobs: none
