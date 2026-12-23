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

Clears all 50 bullet slots and rebuilds the two linked lists. Slots 0 to 19 form group 0 for shots and slots 20 to 49 form group 1 for mines.

### bulletReset

```c
void bulletReset(void);
```

Allocates the bullet array and restarts it.

### disconnect

```c
void disconnect(int idx, int group);
```

Releases everything a bullet slot owns and unlinks it from its group list. This drops the slot from its owner's attached list and deletes its props and particles.

Parameters:

- `idx`: Bullet slot index.
- `group`: List group, 0 for shots or 1 for mines.

### bulletGetGroupType

```c
int bulletGetGroupType(int type);
```

Maps a bullet type to its list group.

Parameters:

- `type`: Bullet type.

Returns: 1 for types 14 to 16 (mines), otherwise 0.

### bulletTypeExplosive

```c
int bulletTypeExplosive(int type);
```

Tests whether a bullet type explodes.

Parameters:

- `type`: Bullet type.

Returns: 1 for types 8 to 18, otherwise 0.

### addhead

```c
void addhead(int idx, int group);
```

Links a slot in at the head of a group list.

Parameters:

- `idx`: Bullet slot index.
- `group`: List group.

### addtail

```c
void addtail(int idx, int group);
```

Links a slot in at the tail of a group list.

Parameters:

- `idx`: Bullet slot index.
- `group`: List group.

### bulletNew

```c
Bullet *bulletNew(int type);
```

Takes the oldest slot of the right group, frees what it held and moves it to the head of the list.

Parameters:

- `type`: Bullet type that picks the group.

Returns: The recycled bullet slot.

### bulletFree

```c
void bulletFree(Bullet *b);
```

Clears a bullet, releases its resources and moves the slot to the tail of its list so it is reused last.

Parameters:

- `b`: Bullet to free.

### updateProximityProps

```c
void updateProximityProps(Bullet *b, void *owner);
```

Advances the three props of a proximity mine. The mine body follows its base. The arming light follows the base until it pops off and falls. A thrown bomb prop flies on until it hits something and then explodes. The state value steps through the sequence.

Parameters:

- `b`: Mine bullet.
- `owner`: Prop that owns the mine, used for blame on the explosion.

### bulletInitialiseStraightLineTest

```c
void bulletInitialiseStraightLineTest(Bullet *b);
```

Tests the bullet path against the instance of the prop of its room and stores the hit point, normal and hit data on the bullet.

Parameters:

- `b`: Bullet to test.

Note: Quirk: the last hit instance state is saved and restored around the test.

### bulletStraightLineTest

```c
void *bulletStraightLineTest(Bullet *b, float *dir, float *point, float *normal, void **glass);
```

Traces a straight shot. On the first call it also traces from the shooter to the bullet to catch walls in between. It compares the world hit with the room prop hit and returns the nearer one.

Parameters:

- `b`: Bullet being traced.
- `dir`: Movement vector of this step.
- `point`: Receives the hit point.
- `normal`: Receives the hit normal.
- `glass`: Receives a glass hit if one is found.

Returns: The hit result or prop, or 0 for no hit.

Note: Quirk: register pins and empty asm statements keep the original codegen.

### bulletNonStraightLineTest

```c
int bulletNonStraightLineTest(Bullet *b, float *dir, float *point, float *normal, void **glass);
```

Traces a bullet that does not fly straight such as a grenade or mine. It does the same first call trace from the shooter as the straight test. Type 19 is lowered a little to start below the center.

Parameters:

- `b`: Bullet being traced.
- `dir`: Movement vector of this step.
- `point`: Receives the hit point.
- `normal`: Receives the hit normal.
- `glass`: Receives a glass hit if one is found.

Returns: The hit result, or 0 for no hit.

### bulletExplodeMines

```c
void bulletExplodeMines(float *pos, float radius);
```

Blows up the mines in range that have a clear line to the blast. Remote mines of type 16 only get armed to explode. Other mines explode at once.

Parameters:

- `pos`: Center of the blast.
- `radius`: Blast radius.

### bulletGetMinesAttachedToProp

```c
void bulletGetMinesAttachedToProp(void *prop, int *a, int *b, int *c);
```

Counts the mines that are stuck to a prop for each mine type.

Parameters:

- `prop`: Prop to look at.
- `a`: Receives the count of type 16.
- `b`: Receives the count of type 14.
- `c`: Receives the count of type 15.

### bulletExplodeRemoteMine

```c
void bulletExplodeRemoteMine(Bullet *b);
```

Explodes one mine with sound, particles and a decal, and frees it.

Parameters:

- `b`: Mine to explode.

### ricochetsfx

```c
void ricochetsfx(int type, float *pos);
```

Plays a random ricochet sound for a surface type.

Parameters:

- `type`: Surface type that picks the sound list.
- `pos`: Sound position.

### bulletGfx

```c
void bulletGfx(void);
```

Draw hook for bullets. It draws nothing.

### bulletEnd

```c
void bulletEnd(void);
```

End hook for bullets. It does nothing.

### bulletGetBulletColour

```c
void bulletGetBulletColour(int type, float *rgb);
```

Gets the tracer color for a bullet type.

Parameters:

- `type`: Bullet type.
- `rgb`: Receives red, green and blue as floats. Unknown types give black.

### bulletGetClosest

```c
Bullet *bulletGetClosest(float *pos, float *distance);
```

Finds the closest live bullet of the shot types to a point.

Parameters:

- `pos`: Point to measure from.
- `distance`: Receives the distance to that bullet.

Returns: The closest bullet, or 0 if none is in range.

Note: Quirk: the start range and the write of the distance differ by version.

### bulletProcessGlasshits

```c
void bulletProcessGlasshits(Bullet *b, void *param1);
```

Sends a glass hit to the background code for a bullet. Strong types always use full damage. The shooter gets a glass hit stat when it is a player.

Parameters:

- `b`: Bullet that hit glass.
- `param1`: Glass hit data.

### bulletMakeAttachedMinesInvisible

```c
void bulletMakeAttachedMinesInvisible(void *prop);
```

Hides the mines attached to a prop and shows every other mine.

Parameters:

- `prop`: Prop whose mines are hidden.

---

## Related

- Uses: [bullet_layout](../../include/bullet_layout.md)
- Used By: none
- Related Blobs: none
