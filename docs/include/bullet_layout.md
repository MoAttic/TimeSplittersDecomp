<!-- cakeunbake:generated, do not edit by hand -->

[Prev](boss_layout.md) | [Up](../Home.md) | [Next](cam_layout.md)

# bullet_layout

Source: `include/bullet_layout.h`

## Data

### struct Bullet

```c
struct Bullet
```

One slot of the fixed pool of shots, grenades, rockets and mines.

Behavior:

- bulletReset allocates 50 slots of 276 bytes; 0 to 19 hold shots and 20 to 49 mines, each group a doubly linked list by index. bulletNew recycles the tail slot, gunFire fills it, bulletTick advances it and bulletFree releases its props and particles.

Invariants:

- type is 0 for a free slot; next and prev are -1 at the list ends.

## Functions

None.

---

## Related

- Uses: [gun_layout](gun_layout.md)
- Used By: [src/chr/chr](../src/chr/chr.md), [src/enemy/enemy](../src/enemy/enemy.md), [bullet](../src/gun/bullet.md), [gun](../src/gun/gun.md)
- Related Blobs: none
