<!-- cakeunbake:generated, do not edit by hand -->

[Prev](hud.md) | [Up](../Home.md) | [Next](image_layout.md)

# hud_layout

Source: `include/hud_layout.h`

## Data

### struct HudParms

```c
struct HudParms
```

Per-player HUD state: pickup message, health meter memory, flash timers, score popup and banner message.

Behavior:

- hudparms holds one 352-byte record for each of 4 players. hudRestart zeroes all of them; hudTick and hudGfx advance and draw them. propDamage raises painTimer in proportion to damage, capped at 600 (500 in the EU build). The player code writes the same array through its own view.

### struct HudPlayer

```c
struct HudPlayer
```

View of the player record with the number, position, heading, death state and prop the HUD reads.

Behavior:

- Reached through currentplayer while each local player's HUD is ticked and drawn; read only.

### struct HudWindow

```c
struct HudWindow
```

Screen window record the HUD uses to lay itself out for full or split screen.

Behavior:

- The window module owns and updates the single global; the HUD only reads it.

### struct HudCombo

```c
struct HudCombo
```

One weapon combination; the words are 32-bit in US 1.1 and 16-bit in the other builds.

Behavior:

- guncombos is a static table indexed by combo number; hudPreload reads it to queue ammunition icons.

### struct HudAmmo

```c
struct HudAmmo
```

Ammunition type table entry giving its HUD icon.

Behavior:

- ammoinfo is a static table indexed by ammunition type; hudPreload queues the icons it names.

### struct RadarSpot

```c
struct RadarSpot
```

One radar blip in polar form relative to the player.

Behavior:

- hudRadarGfx refills the spots array every frame and then draws it.

## Functions

None.

---

## Related

- Uses: [em_layout](em_layout.md), [enemy_layout](enemy_layout.md), [gui_layout](gui_layout.md), [lvsetup_layout](lvsetup_layout.md), [preload_layout](preload_layout.md), [prop_layout](prop_layout.md)
- Used By: [include/hud](hud.md), [ingame_layout](ingame_layout.md), [player_layout](player_layout.md), [include/prop](prop.md), [src/hud/hud](../src/hud/hud.md)
- Related Blobs: none
