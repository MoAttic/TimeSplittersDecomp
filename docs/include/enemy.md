<!-- cakeunbake:generated, do not edit by hand -->

[Prev](em_layout.md) | [Up](../Home.md) | [Next](enemy_layout.md)

# enemy

Source: `include/enemy.h`

## Data

None.

## Functions

### enemyGetBase

```c
Prop *enemyGetBase(int idx);
```

Return the prop of a base.

Behavior:

- Reads the base table without a range check.

Parameters:

- `idx`: base index from 0 to enemyGetNumBases() - 1

Returns: the base prop; its health reaching 1.0 means the base is destroyed

---

## Related

- Uses: [enemy_layout](enemy_layout.md)
- Used By: [src/chr/chr](../src/chr/chr.md), [src/enemy/enemy](../src/enemy/enemy.md), [src/game/game](../src/game/game.md), [src/game/stats](../src/game/stats.md), [gun](../src/gun/gun.md), [src/hud/hud](../src/hud/hud.md), [lvsetup](../src/lv/lvsetup.md), [src/menu/ingame](../src/menu/ingame.md), [player](../src/player/player.md), [special](../src/prop/special.md)
- Related Blobs: none
