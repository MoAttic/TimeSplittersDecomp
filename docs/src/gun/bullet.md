<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../game/unlock.md) | [Up](../../Home.md) | [Next](cartridge.md)

# bullet

Source: `src/gun/bullet.c`

## Data

None.

## Functions

### bulletRestart

```c
void bulletRestart(void);
```

Returns every bullet slot to the free state and rebuilds the two group lists.

Behavior:

- Clears type, prop, particle and emitter references and the owner index of all 50 slots, then links slots 0 to 19 as list 0 (shots) and slots 20 to 49 as list 1 (mines).

Note: It only forgets the references. No prop or particle is released.

### bulletReset

```c
void bulletReset(void);
```

Pointer hazard: The allocation is not checked before it is written.

Module reset entry that allocates the bullet pool.

Behavior:

- Allocates 13808 bytes with `memAlloc`, stores them in `bullets` and calls `bulletRestart`.

### disconnect

```c
void disconnect(int idx, int group);
```

Pointer hazard: The caller MUST relink the slot with `addhead` or `addtail` straight after, or it drops out of the pool.

Strips a bullet slot of everything it owns and takes it out of its group list.

Behavior:

- Removes the slot from its owner's `mines` entries, deletes its three props, stops its trail and glow emitters, frees its trail particles and unlinks it, updating `bullethead` or `bullettail` when it was at an end.

Parameters:

- `idx`: bullet slot index, 0 to 49.
- `group`: list that holds the slot, 0 for shots or 1 for mines.

Note: The slot type is left unchanged.

### bulletGetGroupType

```c
int bulletGetGroupType(int type);
```

Picks the pool list that serves a bullet type, so mines do not compete with shots for slots.

Behavior:

- Pure range test with no side effects.

Parameters:

- `type`: bullet type.

Returns: 1 for the mine types 14 to 16, otherwise 0.

### bulletTypeExplosive

```c
int bulletTypeExplosive(int type);
```

Classifies a bullet type as explosive for damage handling.

Behavior:

- Pure range test with no side effects.

Parameters:

- `type`: bullet type.

Returns: 1 for types 8 to 18, otherwise 0.

### addhead

```c
void addhead(int idx, int group);
```

Puts an unlinked slot at the head of a group list.

Behavior:

- Updates the slot's links, the old head's `prev` and `bullethead`.

Parameters:

- `idx`: bullet slot index. It MUST NOT already be in the list.
- `group`: list index, 0 or 1. The list MUST NOT be empty.

### addtail

```c
void addtail(int idx, int group);
```

Puts an unlinked slot at the tail of a group list.

Behavior:

- Updates the slot's links, the old tail's `next` and `bullettail`.

Parameters:

- `idx`: bullet slot index. It MUST NOT already be in the list.
- `group`: list index, 0 or 1. The list MUST NOT be empty.

### bulletNew

```c
Bullet *bulletNew(int type);
```

Hands out a bullet slot from the pool of the given type, recycling a live one when none is free.

Behavior:

- Takes the tail slot of the group list, releases whatever it held with `disconnect` and moves it to the head.

Parameters:

- `type`: bullet type, used only to choose the list.

Returns: the slot. It is never null. Its fields other than the released resources are stale and the caller MUST fill them.

### bulletFree

```c
void bulletFree(Bullet *b);
```

Ends a bullet and makes its slot the next one handed out.

Behavior:

- Sets the type to 0, releases the slot's resources and owner references and moves it to the tail of its list, which `bulletNew` takes from.

Parameters:

- `b`: a slot inside `bullets`. It MUST NOT be used after the call.

### updateProximityProps

```c
void updateProximityProps(Bullet *b, void *owner);
```

Pointer hazard: `b` is freed when the bomb explodes.

Runs one frame of a proximity mine: its arming light, its pop up and the bomb it throws.

Behavior:

- Places the light and bomb props on the mine body until they detach. A detached light falls, bouncing off the launch height when the mine faces up. A detached bomb flies and, on hitting the world or after 0.65 s, plays a blast sound, spawns explosion, smoke and decal and frees the bullet. `state` steps from 0 (arm after 3 s) through 1 (wait for a moving prop within 5.0), 2 (pop the light), 3 (launch the bomb once `age` passes 0.75) and 4.

Parameters:

- `b`: proximity mine bullet (type 16). Its props `model`, `extra1` and `extra2` MUST exist.
- `owner`: prop credited with the explosion. It MAY be null.

Note: A thrown bomb that crosses glass reports it with `bgProcessGlasshits`.

### bulletInitialiseStraightLineTest

```c
void bulletInitialiseStraightLineTest(Bullet *b);
```

Pointer hazard: `roomprops[b->room]` is dereferenced without a null check.

Finds where a shot would strike the prop of its current room, ahead of tracing the world.

Behavior:

- Line tests the prop instance of `b->room`. On a hit it stores the prop, point, normal and hit instance on the bullet, confirms the hit and then restores the previous global last hit. On a miss it clears `hitProp`.

Parameters:

- `b`: bullet whose position, direction and room drive the test.

### bulletStraightLineTest

```c
void *bulletStraightLineTest(Bullet *b, float *dir, float *point, float *normal, void **glass);
```

Finds the first thing a straight flying bullet strikes during one movement step, either world or room prop.

Behavior:

- On the first call it also traces from the shooter to the bullet, so walls between them are not skipped, and tests the room prop. It then traces the step through the world, updating `b->room`, and retests the prop when the room changes. The prop hit wins when it lies within the step and no nearer than the world hit is found. The owner's flag 0x20 is cleared during the traces and restored.

Parameters:

- `b`: bullet being traced.
- `dir`: movement of this step, three floats.
- `point`: receives the hit point, three floats.
- `normal`: receives the hit normal, three floats.
- `glass`: receives the number of glass panes the trace recorded, carried in a pointer sized slot. It MAY be null.

Returns: 0 for no hit, the `bgLineTest` result for a world hit, or the struck prop.

Note: A glass hit on the shooter to bullet segment is processed only when nothing else blocks it.

### bulletNonStraightLineTest

```c
int bulletNonStraightLineTest(Bullet *b, float *dir, float *point, float *normal, void **glass);
```

World line test for thrown and arcing bullets, which ignore the room prop test.

Behavior:

- On the first call it traces from the shooter to the bullet and returns at once on a hit. Otherwise it traces the movement step, updates `b->room` and moves the body prop to that room. The owner's flag 0x20 is cleared during the traces and restored.

Parameters:

- `b`: bullet being traced.
- `dir`: movement of this step, three floats.
- `point`: receives the hit point, three floats.
- `normal`: receives the hit normal, three floats.
- `glass`: receives the number of glass panes the trace recorded, carried in a pointer sized slot. It MAY be null.

Returns: the `bgLineTest` result, 0 for no hit.

Note: Type 19 is traced from 0.07 below its position. Mine types 14 to 16 pass an extra mask of 4.

### bulletExplodeMines

```c
void bulletExplodeMines(float *pos, float radius);
```

Sets off the mines caught by a blast.

Behavior:

- For each mine within `radius` that has a clear line to the centre: a proximity mine (type 16) still in state 0 or 1 jumps to state 2 to start its trigger sequence. Types 14 and 15 explode at once with sound, explosion, smoke and decal, and are freed.

Parameters:

- `pos`: blast centre, three floats.
- `radius`: blast radius in world units. The test is strictly inside.

### bulletGetMinesAttachedToProp

```c
void bulletGetMinesAttachedToProp(void *prop, int *a, int *b, int *c);
```

Reports how many mines of each kind are stuck to a prop.

Behavior:

- Scans mine slots 20 to 49 and counts the live ones whose `attachProp` is `prop`.

Parameters:

- `prop`: prop to match.
- `a`: number of type 16 (proximity) mines.
- `b`: number of type 14 (remote) mines.
- `c`: number of type 15 mines.

### bulletExplodeRemoteMine

```c
void bulletExplodeRemoteMine(Bullet *b);
```

Detonates one placed mine and credits its owner.

Behavior:

- Plays one of sounds 98 to 103, spawns explosion, smoke and decal at the mine and frees it. The blast is credited to the owning player or character prop, or to nobody.

Parameters:

- `b`: live mine. It MUST NOT be used after the call.

### ricochetsfx

```c
void ricochetsfx(int type, float *pos);
```

Pointer hazard: An empty list divides by zero.

Plays a ricochet fitting the surface that was struck.

Behavior:

- Picks a random entry of the zero terminated sound list `ricochetsoundarrays[type]` and queues it at `pos` with volume 5 for type 0 and 15 otherwise.

Parameters:

- `type`: surface type index into `ricochetsoundarrays`.
- `pos`: sound position, three floats.

### bulletRecordShot

```c
static inline void bulletRecordShot(Bullet *b);
```

Pointer hazard: `b->player` is used as an index without a range check; the caller MUST know it is not -1.

Stores a bullet's position and type on the character record of its shooter.

Behavior:

- Writes `clearedAfterShot` and `bulletType` of `chrinfo[b->player]`. gunTick zeroes the position again 0.6 s after the shooter's last shot.

Parameters:

- `b`: bullet whose position and type are recorded.

### bulletTick

```c
void bulletTick(void);
```

Original bug: Type 19 records its position on the shooter's character without testing that `player` is not -1.

Pointer hazard: `model` of projectiles and mines is used without a null check, and a mine reads the model of the prop it is stuck to on the assumption that the prop still exists.

Advances every live bullet, grenade, rocket and mine by one frame.

Behavior:

- For each live slot it moves the bullet by its velocity and ages it, then acts by type: 2 to 7 are straight shots that hit, damage and may ricochet; 8 to 13 and 17 to 19 are projectiles that fly, bounce, trail particles and explode, burst or come to rest; 14 to 16 are mines that stick to what they hit and follow it. The shooter's own prop is taken out of the line tests while its shot is young.

Note: A bullet with a shooter player has prop flag 0x20 set on that player's prop after its step, even when the flag was left alone before it. A computer shooter has it cleared for every step.
Note: US 1.1 turns the rotating part of a type 15 mine by a fixed amount each call; the other builds scale it by the frame time.

### bulletGfx

```c
void bulletGfx(void);
```

Draw hook of the bullet module.

Behavior:

- Runs an empty loop over the 20 shot slots and draws nothing.

### bulletEnd

```c
void bulletEnd(void);
```

Teardown hook of the bullet module.

Behavior:

- Does nothing.

### bulletGetBulletColour

```c
void bulletGetBulletColour(int type, float *rgb);
```

Gives the display colour of a bullet type.

Behavior:

- Writes three floats and has no other effect.

Parameters:

- `type`: bullet type.
- `rgb`: red, green and blue in 0 to 1. Types outside 2 to 18 give black.

### bulletGetClosest

```c
Bullet *bulletGetClosest(float *pos, float *distance);
```

Original bug: US 1.1 writes `distance` even when it returns null. The other builds leave it untouched.

Finds the shot bullet nearest to a point, for effects that react to passing fire.

Behavior:

- Scans shot slots 0 to 19 for types 2 to 8, 10, 11, 17 and 18 and keeps the smallest distance.

Parameters:

- `pos`: point to measure from, three floats.
- `distance`: distance to the returned bullet.

Returns: the closest bullet, or null when there is none in range.

Note: US 2.0 only considers bullets whose squared distance is below `bulletMaxDistance[0]`. The other builds have no limit.
Note: The single pass `do` block around the scan keeps the original register assignment.

### bulletProcessGlasshits

```c
void bulletProcessGlasshits(Bullet *b, void *param1);
```

Forwards a bullet's glass hit to the background and records the shooter's statistic.

Behavior:

- Calls `bgProcessGlasshits` with the bullet damage, raised to 1.0 for types 5 to 7 and 10 to 19. A player owner gains 1 on stat 32. When `glasshitreverse` is set, `b->ricochetChance` is cleared first.

Parameters:

- `b`: bullet that hit the glass. Its type, damage and `tint` are forwarded.
- `param1`: number of glass panes recorded by the line test, passed through as a pointer sized value.

### bulletMakeAttachedMinesInvisible

```c
void bulletMakeAttachedMinesInvisible(void *prop);
```

Hides the mines stuck to one prop, typically the viewing player, so they do not block that view.

Behavior:

- Clears flag bit 0 on the props of every live mine attached to `prop`, and sets that bit on the props of every other live mine.

Parameters:

- `prop`: prop whose mines are hidden.

Note: Because it also shows all other mines, each viewport MUST call it before drawing.

---

## Related

- Uses: [bullet_layout](../../include/bullet_layout.md)
- Used By: none
- Related Blobs: none
