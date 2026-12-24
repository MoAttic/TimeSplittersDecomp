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

- hudparms holds one 352-byte record for each of 4 players. hudRestart zeroes all of them; hudTick and hudGfx advance and draw them. The player and prop code write the same array through their own views.

### struct HudPlayer

```c
struct HudPlayer
```

View of the player record with the number, position, heading and death state the HUD reads.

Behavior:

- Reached through currentplayer while each local player's HUD is ticked and drawn; read only.

### struct HudFont

```c
struct HudFont
```

View of the selected font that exposes its line height.

Behavior:

- Reached through curfont, which textSelect changes; the HUD only reads it.

### struct HudTexInfo

```c
struct HudTexInfo
```

One 40-byte texture buffer slot, of which the HUD reads the dimensions.

Behavior:

- Indexed by texture number from the current texture buffer; owned by the display system.

### struct HudProp

```c
struct HudProp
```

View of a prop that exposes its attached game record.

Behavior:

- Used for the player's own prop, whose record is its character record, and for the carried bag prop. The prop system owns both.

### struct HudBagData

```c
struct HudBagData
```

View of a carried bag's record that exposes its team.

Behavior:

- Reached from the bag prop's data when drawing the bag icon; read only.

### struct HudPlayerData

```c
struct HudPlayerData
```

View of the player's character record that exposes the carried bag.

Behavior:

- Cast from the player prop's data when drawing the bag icon; read only.

### struct HudPlayerFull

```c
struct HudPlayerFull
```

View of the player record that exposes the player's prop.

Behavior:

- The HUD casts currentplayer to this to reach the character record and health. The player does not change while the HUD is drawn.

### struct HudTexName

```c
struct HudTexName
```

View of a preload entry that exposes the texture number assigned to a queued texture.

Behavior:

- hudRestart looks entries up by name with preloadGetTexName; the preload module owns them.

Invariants:

- hudPreload MUST have queued every name looked up, since the result is not checked for null.

### struct HudGun

```c
struct HudGun
```

View of one 400-byte gun definition with its ammunition type and clip capacity.

Behavior:

- guns is indexed by the gun type held in a hand; the HUD only reads it.

### struct HudItem

```c
struct HudItem
```

One prop entry of an arcade level setup, scanned to choose the bag icon.

Behavior:

- Part of the level data returned by lvGetARCADESetup; read only.

### struct HudSetup

```c
struct HudSetup
```

View of an arcade level setup that exposes its prop list.

Behavior:

- Returned by lvGetARCADESetup during hudPreload; the level data owns it.

### struct HudLSData

```c
struct HudLSData
```

View of the player's character record with the colour and score shown in the score boxes.

Behavior:

- Cast from the player prop's data while score boxes are drawn; read only.

### struct RadarProp

```c
struct RadarProp
```

View of a prop's flags and position for radar plotting.

Behavior:

- Characters, bags and the escort are plotted from it; the prop system owns the props.

### struct RadarChr

```c
struct RadarChr
```

View of a 4624-byte character record with the data the radar needs.

Behavior:

- chrinfo indexed by character number; hudRadarGfx reads one per player and computer character.

### struct HudEscort

```c
struct HudEscort
```

View of the escort table that exposes the first escorted prop.

Behavior:

- escort is owned by the enemy module; the HUD reads the first entry for the radar blip and the escort health bar.

### struct HudTexBuf

```c
struct HudTexBuf
```

View of the current texture buffer that exposes its slot table.

Behavior:

- Reached through thistexbuf while drawing; owned by the display system.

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

One weapon combination as the HUD reads it; the words are 32-bit in US 1.1 and 16-bit in the other builds.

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

- Uses: none
- Used By: [include/hud](hud.md), [player_layout](player_layout.md), [src/hud/hud](../src/hud/hud.md)
- Related Blobs: none
