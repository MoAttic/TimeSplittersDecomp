<!-- cakeunbake:generated, do not edit by hand -->

[Prev](impure_layout.md) | [Up](../Home.md) | [Next](ingame_layout.md)

# ingame

Source: `include/ingame.h`

## Data

### struct IgmParms

```c
struct IgmParms
```

Per player state of the in game pause and results menu: the current tab, the page shown under each tab and the menu status flags.

Behavior:

- Four static instances (igmparms), zeroed by ingamemenuRestart. ingamemenuStart, ingamemenuRoot and setRootPages fill one in when a player's menu opens. The page pointers refer to static page data and are never freed.

Invariants:

- cur is a tab number from 0 to 9, and tabs whose tabMask bit is set are skipped when switching.

### struct SavedControls

```c
struct SavedControls
```

Snapshot of one player's button bindings, copied as a block so a custom control edit can be cancelled.

Behavior:

- Held in the static savecustomcontrols array indexed by player. setup_pageTick saves it from the profile when the custom controls page is opened; setupcontrols_pageTick copies it back to the live bindings and the profile when the triangle button cancels.

Note: It spans 19 words, one more than IgmPlayer declares for bindings; it matches PscControls.

## Functions

None.

---

## Related

- Uses: [front_layout](front_layout.md), [ingame_layout](ingame_layout.md)
- Used By: [src/menu/ingame](../src/menu/ingame.md)
- Related Blobs: none
