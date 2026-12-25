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

### struct PlayerHand

```c
struct PlayerHand
```

State of one gun hand of a player.

Behavior:

- Embedded twice in PlayerRecord, left hand first. playerClearGuns deletes the props with propDelete and nulls the pointers; the player owns them while they are set.

Invariants:

- The attached props of a hand are only deleted when that hand's gun prop is non null.

### struct PlayerAim

```c
struct PlayerAim
```

What a player is aiming at, as held in the sway words of the player record.

Behavior:

- A view of PlayerRecord.sway written by the player tick.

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
- Used By: [blastring_layout](blastring_layout.md), [cam_layout](cam_layout.md), [gun_layout](gun_layout.md), [ingame_layout](ingame_layout.md), [sound_layout](sound_layout.md), [src/pad/pad](../src/pad/pad.md), [player](../src/player/player.md), [car](../src/prop/car.md), [src/prop/prop](../src/prop/prop.md), [special](../src/prop/special.md)
- Related Blobs: none
