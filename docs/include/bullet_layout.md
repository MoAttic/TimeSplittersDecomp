<!-- cakeunbake:generated, do not edit by hand -->

[Prev](boss_layout.md) | [Up](../Home.md) | [Next](cam_layout.md)

# bullet_layout

Source: `include/bullet_layout.h`

## Data

### struct BulletOb

```c
struct BulletOb
```

View of a prop owned by a bullet, with the motion fields the mine code drives.

Behavior:

- gunFire creates the props and stores them on the bullet; disconnect deletes them with propDelete. updateProximityProps positions them and moves the falling and thrown parts.

### struct BulletPart

```c
struct BulletPart
```

View of one 80-byte model part record that exposes its point list.

Behavior:

- The part records sit directly before the model header; updateProximityProps reads the attachment points of a mine model through the first one.

### struct BulletRoomProp

```c
struct BulletRoomProp
```

View of a room prop with its object instance, for testing shots against room geometry.

Behavior:

- bulletInitialiseStraightLineTest reads it through roomprops, and the prop pointer is kept in Bullet.hitprop when the line hits.

### struct BulletOwnerProp

```c
struct BulletOwnerProp
```

View of the prop that fired a bullet, with what the first trace needs to find the muzzle side.

Behavior:

- Bullet.owner points at it; the bullet does not own it. The trace temporarily clears flag 0x20 so the shooter cannot hit itself, then restores the flags.

### struct Bullet

```c
struct Bullet
```

One slot of the fixed pool of shots, grenades, rockets and mines.

Behavior:

- bulletReset allocates 50 slots; 0 to 19 hold shots and 20 to 49 mines, each group a doubly linked list by index. bulletNew recycles the tail slot, gunFire fills it, bulletTick advances it and bulletFree releases its props and particles. gun.c names the same record FireEffect.

Invariants:

- type is 0 for a free slot; next and prev are -1 at the list ends.

### struct BulletPlayer

```c
struct BulletPlayer
```

View of an 1820-byte player record that exposes the player's prop for blame.

Behavior:

- The bullet code looks up the prop of a player-owned mine when it explodes.

### struct BulletChr

```c
struct BulletChr
```

View of a 4624-byte character record with its prop and the bullets attached to it.

Behavior:

- Used to blame explosions and, in disconnect, to drop references to a bullet slot before it is reused. The entries are borrowed pointers into the bullet pool.

Invariants:

- A recycled bullet MUST NOT stay listed in attached; disconnect clears matching entries of the owner index.

## Functions

None.

---

## Related

- Uses: none
- Used By: [bullet](../src/gun/bullet.md)
- Related Blobs: none
