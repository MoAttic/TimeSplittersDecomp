<!-- cakeunbake:generated, do not edit by hand -->

[Prev](gui_layout.md) | [Up](../Home.md) | [Next](hud.md)

# gun_layout

Source: `include/gun_layout.h`

## Data

### struct GunMode

```c
struct GunMode
```

The parameters of one of a gun's two fire modes, 136 bytes.

Behavior:

- Embedded twice in GunInfo. Read when the trigger is pulled, when a shot and its bullets are made, when its sounds play and each frame by the view model animation. Static table data.

### struct GunInfo

```c
struct GunInfo
```

One 400 byte entry of the gun table: models, ammo, zoom values, two fire modes, model indices and shot timing.

Behavior:

- The static guns array, indexed by gun number. Read only.

### struct GunHandState

```c
struct GunHandState
```

Pointer hazard: prop is null or stale when the hand holds no model, so it MUST be checked or known valid before the muzzle flash is touched.

One hand of an armed character: gun, loaded rounds, model prop, shot timer, muzzle and casing points.

Behavior:

- Embedded twice in GunChr. Kept up by gunChrUpdate, gunCreatePlayerGun and the reload code; read when the hand fires. npcThrowGrenade builds a partial one on the stack.

### struct GunViewState

```c
struct GunViewState
```

First person view record of one hand: state machine, model prop, animation offsets and reload and fire bookkeeping.

Behavior:

- Two are embedded in each player record at bytes 408 and 600. gunUpdate (assembly) drives the state and resetPlayerGun clears it.

### struct GunPlayer

```c
struct GunPlayer
```

One 1820 byte player record as the gun, casing, bullet and turret code use it.

Behavior:

- Allocated by the player module and owned by the game. currentplayer points into the players array. Other modules declare their own views of the same bytes.

### struct GunChr

```c
struct GunChr
```

One 4624 byte character record, player or computer, as the gun code and bullet code use it.

Behavior:

- Allocated by the character system. The gun code updates it on switching, firing, reloading and pickups, and computer shooters aim through it.

### struct ComboPair

```c
struct ComboPair
```

One selectable weapon setup: its strength rank and the guns held in each hand.

Behavior:

- Entries of the static guncombos table, indexed by combo number; 0 is the empty hand. Field width is int in the US 1.1 build and short otherwise.

### struct AmmoInfo

```c
struct AmmoInfo
```

Per ammo type limit on carried rounds.

Behavior:

- Entries of the static ammoinfo table, indexed by ammo type.

### struct ShotVector

```c
struct ShotVector
```

A three float vector wrapped in a struct so it can be initialised and copied as one value.

Behavior:

- Local to playerFireShots, holding the shooter's movement for the muzzle sparks.

## Functions

None.

---

## Related

- Uses: [ob_layout](ob_layout.md), [player_layout](player_layout.md), [prop_layout](prop_layout.md)
- Used By: [bullet_layout](bullet_layout.md), [cartridge_layout](cartridge_layout.md), [game_layout](game_layout.md), [bg](../src/bg/bg.md), [gun](../src/gun/gun.md), [lvsetup](../src/lv/lvsetup.md)
- Related Blobs: none
