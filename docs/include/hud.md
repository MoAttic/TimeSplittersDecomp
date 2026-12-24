<!-- cakeunbake:generated, do not edit by hand -->

[Prev](gun_layout.md) | [Up](../Home.md) | [Next](hud_layout.md)

# hud

Source: `include/hud.h`

## Data

### struct HudTeamData

```c
struct HudTeamData
```

View of a team table entry that exposes its colour.

Behavior:

- teamdata is a static table. The HUD reads colours to tint the bag icon, radar blips and the escort title; team numbers start at 1, so lookups use teamdata minus one.

## Functions

None.

---

## Related

- Uses: [hud_layout](hud_layout.md)
- Used By: [src/hud/hud](../src/hud/hud.md)
- Related Blobs: none
