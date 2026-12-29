<!-- cakeunbake:generated, do not edit by hand -->

[Prev](particle_layout.md) | [Up](../Home.md) | [Next](preload_layout.md)

# player_layout

Source: `include/player_layout.h`

## Data

### struct PscControls

```c
struct PscControls
```

A player's complete button mapping as one copyable block.

Behavior:

- Embedded in the profile settings (PscConfig) and in PlayerRecord. playerSetControls fills the live copy from a preset or from the profile.

### struct PscConfig

```c
struct PscConfig
```

Control settings at the start of a player's profile settings block: preset number, option bits and custom mapping.

Behavior:

- player prefs points at the block inside the sign on entry, or at the static demoplayer_prefs in a demo; the block is larger than this view and is read further through int indices.

### struct AaTarget

```c
struct AaTarget
```

Auto aim result for one character as seen by one player.

Behavior:

- Elements of a player's target buffer (108 entries, one per character), rewritten one pair at a time by playerAutoAimTick.

### struct GunViewState

```c
struct GunViewState
```

First person view record of one hand: state machine, model prop, animation offsets and reload and fire bookkeeping.

Behavior:

- Two are embedded in each player record at bytes 408 and 600. gunUpdate drives the state and resetPlayerGun clears it. playerClearGuns deletes model, firstShell and secondShell with propDelete. bgBulletGetClosest lights an object with a hand's muzzle flash, at pos, while bit 0 of the model instance's mask is set.

Invariants:

- The shell props of a hand are only deleted when that hand's model is non null.

### struct PlayerAim

```c
struct PlayerAim
```

What a player is aiming at.

Behavior:

- Embedded in PlayerRecord as aim. The player tick writes it, the gun code aims at it while lookedAt is set and generatepad reads the two vectors.

### struct PlayerRecord

```c
struct PlayerRecord
```

The 1820-byte record of one local player.

Behavior:

- players holds one per local player, allocated by playerReset with memAlloc and reinitialised in place by playerRestart. prefs, prop, sky and targets are borrowed or allocated once by playerReset.

Invariants:

- The size is 1820 bytes, enforced by the sizeCheck typedef.

### struct PlayerWin

```c
struct PlayerWin
```

Start of a player record: player number and screen rectangle.

Behavior:

- playerSetWindow fills the rectangle for split screen from the number of local players; playerMessage uses only the number.

### struct RestartParms

```c
struct RestartParms
```

Byte level view of the match setup used to assign characters and teams at restart.

Behavior:

- Cast from curgameparms; read only.

## Functions

None.

---

## Related

- Uses: [challenge_layout](challenge_layout.md), [chr_layout](chr_layout.md), [hud_layout](hud_layout.md), [lvsetup_layout](lvsetup_layout.md), [signon_layout](signon_layout.md)
- Used By: [blastring_layout](blastring_layout.md), [cam_layout](cam_layout.md), [gun_layout](gun_layout.md), [ingame_layout](ingame_layout.md), [include/prop](prop.md), [sound_layout](sound_layout.md), [bg](../src/bg/bg.md), [src/enemy/enemy](../src/enemy/enemy.md), [src/hud/hud](../src/hud/hud.md), [lv](../src/lv/lv.md), [mm_dialogs](../src/mapmaker/mm_dialogs.md), [ob](../src/ob/ob.md), [src/pad/pad](../src/pad/pad.md), [player](../src/player/player.md), [.unpin_us_2_0_0_q547091904_prop](../src/prop/.unpin_us_2_0_0_q547091904_prop.md), [.unpin_us_2_0_0_q581263105_prop](../src/prop/.unpin_us_2_0_0_q581263105_prop.md), [.unpin_us_2_0_0_q709438002_prop](../src/prop/.unpin_us_2_0_0_q709438002_prop.md), [.unpin_us_2_0_0_q907171455_prop](../src/prop/.unpin_us_2_0_0_q907171455_prop.md), [car](../src/prop/car.md), [src/prop/prop](../src/prop/prop.md), [special](../src/prop/special.md)
- Related Blobs: none
