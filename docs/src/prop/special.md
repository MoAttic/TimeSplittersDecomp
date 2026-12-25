<!-- cakeunbake:generated, do not edit by hand -->

[Prev](prop.md) | [Up](../../Home.md) | [Next](../propsetup/propsetup.md)

# special

Source: `src/prop/special.c`

## Data

None.

## Functions

### specialPreload

```c
void specialPreload(void);
```

Queues the water animation textures.

Behavior:

- Queues the sixteen watertexnames on levels 2, 21 and 24. Does nothing elsewhere.

### specialRestart

```c
void specialRestart(void);
```

Resets the special bookkeeping for a level restart.

Behavior:

- Frees all 50 temporary data slots and sets numspecials to 0.

### specialReset

```c
void specialReset(void);
```

Pointer hazard: The memAlloc result is not checked for null.

Allocates the level special data.

Behavior:

- Allocates and zeroes a 3712 byte block in levelspecials, then calls specialRestart.

### specialEnd

```c
void specialEnd(void);
```

Drops the level special data at level end.

Behavior:

- Clears levelspecials unless the level is restarting. It does not free the block.

### specialPropNew

```c
SpecialProp *specialPropNew(int id, int arg, float x, float y, float z, float angle);
```

Pointer hazard: The propNew result is not checked for null.

Creates a special prop with its data record.

Behavior:

- Flag 0x800 props take one of 50 temporary slots, others one of 25 level slots of 148 bytes. Initializes the record, then sets flags, room, mode, sounds and damage hook by id. Id 276 falls into 277 and 294 into 295.

Parameters:

- `id`: Prop id that picks the behavior.
- `arg`: Stored in record word 1.
- `x`: World x position.
- `y`: World y position.
- `z`: World z position.
- `angle`: Initial angle.

Returns: The new prop, or 0 when no data slot is free; the prop is deleted in that case.

### specialPropDelete

```c
void specialPropDelete(SpecialProp *p);
```

Deletes a special prop.

Behavior:

- Frees the temporary data slot when record word 0 is not -1, then calls propDelete.

Parameters:

- `p`: Prop to delete; a null pointer is ignored.

### vtxlistWaterxyzPre

```c
void vtxlistWaterxyzPre(int index, SpecialProp *p);
```

Pointer hazard: The kind is not range checked and the memAlloc result is not checked for null.

Prepares the wave parameters and reduction table of a water prop.

Behavior:

- Loads the wave globals for kind p->id - 315, then fills waterMemory[index] with one damping weight per point. The table is allocated unless the level is restarting.

Parameters:

- `index`: 0 for the main vertex list, 1 for the alternate one.
- `p`: Water prop, id 315 to 317.

### vtxlistWaterxyz

```c
void vtxlistWaterxyz(const float source[][3], float destination[][3], int count, int mode, SpecialProp *p);
```

Pointer hazard: waterMemory[mode] MUST hold at least count entries.

Writes the animated water surface positions.

Behavior:

- Adds two sine waves along x and z to each rest height, weighted by the reduction table. Copies x and z.

Parameters:

- `source`: Rest positions.
- `destination`: Output positions.
- `count`: Number of points.
- `mode`: Index of the reduction table.
- `p`: Ignored.

### vtxlistWaterst

```c
void vtxlistWaterst(const float source[][4], float destination[][4], int count);
```

Scrolls the water texture coordinates.

Behavior:

- Writes the scrolled coordinates with a sine wobble, then advances waterOffsets and waterOffsett and wraps them once past -1.

Parameters:

- `source`: Rest coordinates.
- `destination`: Output coordinates.
- `count`: Number of coordinates.

### waterPropNew

```c
SpecialProp *waterPropNew(int id, float x, float y, float z, float angle);
```

Pointer hazard: The propNew and preloadGetTexName results are not checked for null.

Creates a water prop.

Behavior:

- Picks the room by id, resets the scroll, loads the sixteen animation textures and builds both reduction tables.

Parameters:

- `id`: Water prop id, 315 to 317.
- `x`: World x position.
- `y`: World y position.
- `z`: World z position.
- `angle`: Initial angle.

Returns: The new prop.

### waterPropTick

```c
void waterPropTick(SpecialProp *p);
```

Animates a water prop.

Behavior:

- Rewrites the positions and coordinates of every part and switches the surface texture every five frames through sixteen textures.

Parameters:

- `p`: Water prop.

### streamersPropTick

```c
void streamersPropTick(SpecialProp *p);
```

Waves the streamer vertices.

Behavior:

- Offsets each vertex of part 0 by three sine terms scaled by its x, phased by record word 1.

Parameters:

- `p`: Streamer prop.

### reflectionsPropTick

```c
void reflectionsPropTick(SpecialProp *p);
```

Ripples the reflection surface.

Behavior:

- Offsets x and z of each vertex of part 0 by sine terms of its height and the frame counter. Copies y.

Parameters:

- `p`: Reflection prop.

### scannerPropTick

```c
void scannerPropTick(SpecialProp *p);
```

Turns the scanner.

Behavior:

- Sets mode 2 and turns x by 0.5 degrees per frame, wrapping at 360.

Parameters:

- `p`: Scanner prop.

### fanPropTick

```c
void fanPropTick(SpecialProp *p);
```

Spins the fan.

Behavior:

- Turns the y angle by 5 degrees per frame and wraps it once.

Parameters:

- `p`: Fan prop.

### fanshadowPropTick

```c
void fanshadowPropTick(SpecialProp *p);
```

Spins the fan shadow.

Behavior:

- Turns the y angle by 5 degrees per frame and wraps it once.

Parameters:

- `p`: Fan shadow prop.

### fanscifiPropTick

```c
void fanscifiPropTick(SpecialProp *p);
```

Spins the sci-fi fan.

Behavior:

- Turns the x angle by -2.5 degrees per frame and wraps it once.

Parameters:

- `p`: Sci-fi fan prop.

### fanChinesePropTick

```c
void fanChinesePropTick(SpecialProp *p);
```

Spins the Chinese level fan.

Behavior:

- Turns the y angle by -7 degrees per frame and wraps it once.

Parameters:

- `p`: Chinese level fan prop.

### mallfan1PropTick

```c
void mallfan1PropTick(SpecialProp *p);
```

Spins the first mall fan.

Behavior:

- Turns the z angle by -4 degrees per frame and wraps it once.

Parameters:

- `p`: First mall fan prop.

### mallfan2PropTick

```c
void mallfan2PropTick(SpecialProp *p);
```

Spins the second mall fan.

Behavior:

- Turns the z angle by -10 degrees per frame and wraps it once.

Parameters:

- `p`: Second mall fan prop.

### calculateClockTime

```c
void calculateClockTime(void);
```

Reads the clock into the hand globals.

Behavior:

- Stores hours, minutes and seconds and their hand angles in radians.

### clockPropTick

```c
void clockPropTick(SpecialProp *p);
```

Turns the clock hands.

Behavior:

- Refreshes the time, rotates the three hand matrices around x and plays the chime once at the top of each hour.

Parameters:

- `p`: Clock prop.

### mallclockPropTick

```c
static void mallclockPropTick(SpecialProp *p);
```

Turns the mall clock hands.

Behavior:

- Refreshes the time, rotates the three hand matrices around z and plays a tick on each new second.

Parameters:

- `p`: Mall clock prop.

### getSwingDirectionMultiplier

```c
float getSwingDirectionMultiplier(const float *direction, SwingVector *axis, SwingVector *angle);
```

Converts a hit direction into a swing push factor.

Behavior:

- Rotates the normalized direction by the angles and grades its angle to the axis.

Parameters:

- `direction`: Hit direction; MUST NOT be zero.
- `axis`: Swing axis to compare against.
- `angle`: Rotation in degrees.

Returns: A factor from -1 to 1.

### pubsignDamage

```c
void pubsignDamage(SpecialProp *p, float damage, void *source, const float *pos, int hitPart, int hitType, const float *direction);
```

Handles a hit on the pub sign.

Behavior:

- Adds damage times 24 times the direction factor to the swing speed and plays sound 34.

Parameters:

- `p`: Prop that was hit.
- `damage`: Damage dealt.
- `source`: Ignored.
- `pos`: Ignored.
- `hitPart`: Ignored.
- `hitType`: Ignored.
- `direction`: Hit direction.

### boatsignDamage

```c
void boatsignDamage(SpecialProp *p, float damage, void *source, const float *pos, int hitPart, int hitType, const float *direction);
```

Handles a hit on the boat sign.

Behavior:

- Adds damage times 18 times the direction factor to the swing speed.

Parameters:

- `p`: Prop that was hit.
- `damage`: Damage dealt.
- `source`: Ignored.
- `pos`: Ignored.
- `hitPart`: Ignored.
- `hitType`: Ignored.
- `direction`: Hit direction.

### gongDamage

```c
void gongDamage(SpecialProp *p, float damage, void *source, const float *pos, int hitPart, int hitType, const float *direction);
```

Handles a hit on the gong.

Behavior:

- Adds damage times 9 times the direction factor to the swing speed and plays sound 14.

Parameters:

- `p`: Prop that was hit.
- `damage`: Damage dealt.
- `source`: Ignored.
- `pos`: Ignored.
- `hitPart`: Ignored.
- `hitType`: Ignored.
- `direction`: Hit direction.

### bannerDamage

```c
void bannerDamage(SpecialProp *p, float damage, void *source, const float *pos, int hitPart, int hitType, const float *direction);
```

Handles a hit on the banner.

Behavior:

- Adds damage times 18 times the direction factor to the swing speed, negated when p->yaw is at least 180.

Parameters:

- `p`: Prop that was hit.
- `damage`: Damage dealt.
- `source`: Ignored.
- `pos`: Ignored.
- `hitPart`: Ignored.
- `hitType`: Ignored.
- `direction`: Hit direction.

### lanternDamage

```c
void lanternDamage(SpecialProp *p, float damage, void *source, const float *pos, int hitPart, int hitType, const float *direction);
```

Handles a hit on the lantern.

Behavior:

- Adds damage times 18 times the direction factor to the swing speed of both axes.

Parameters:

- `p`: Prop that was hit.
- `damage`: Damage dealt.
- `source`: Ignored.
- `pos`: Ignored.
- `hitPart`: Ignored.
- `hitType`: Ignored.
- `direction`: Hit direction.

### chandelierDamage

```c
void chandelierDamage(SpecialProp *p, float damage, void *source, const float *pos, int hitPart, int hitType, const float *direction);
```

Handles a hit on the chandelier.

Behavior:

- Adds damage times a scale times the direction factor to both axes. The scale is 24 on US 1.10 and 10 elsewhere.

Parameters:

- `p`: Prop that was hit.
- `damage`: Damage dealt.
- `source`: Ignored.
- `pos`: Ignored.
- `hitPart`: Ignored.
- `hitType`: Ignored.
- `direction`: Hit direction.

### pubsignPropTick

```c
void pubsignPropTick(SpecialProp *p);
```

Swings the pub sign.

Behavior:

- Adds wind except on US 1.10, steps the swing once per frame and rotates the sign.

Parameters:

- `p`: Pub sign prop.

### boatsignPropTick

```c
void boatsignPropTick(SpecialProp *p);
```

Swings the boat sign.

Behavior:

- Steps the swing once per frame and rotates the sign around x.

Parameters:

- `p`: Boat sign prop.

### gongPropTick

```c
void gongPropTick(SpecialProp *p);
```

Swings the gong.

Behavior:

- Steps the swing once per frame and rotates the gong around x.

Parameters:

- `p`: Gong prop.

### bannerPropTick

```c
void bannerPropTick(SpecialProp *p);
```

Swings the banner under wind.

Behavior:

- Adds wind, reversed when p->yaw is at least 180, steps the swing and rotates the banner. US 1.10 uses a stiffer, windier swing.

Parameters:

- `p`: Banner prop.

### lanternPropTick

```c
void lanternPropTick(SpecialProp *p);
```

Swings the lantern under wind.

Behavior:

- Adds wind, steps both swing axes and rebuilds the matrix.

Parameters:

- `p`: Lantern prop.

### chandelierPropTick

```c
void chandelierPropTick(SpecialProp *p);
```

Swings the chandelier under wind.

Behavior:

- Adds wind, steps both swing axes and rebuilds the matrix.

Parameters:

- `p`: Chandelier prop.

### swingProp

```c
void swingProp(SpecialProp *p, int part, float stiffness, float damping, float limit);
```

Advances one pendulum step on one axis.

Behavior:

- Clamps the speed to 90, applies damping and a restoring force by quadrant, wraps the angle and enforces the limit.

Parameters:

- `p`: Prop with swing data.
- `part`: Axis index in the swing data.
- `stiffness`: Restoring force scale.
- `damping`: Speed scale per step.
- `limit`: Largest swing angle in degrees; 0 means no limit.

### polePropTick

```c
void polePropTick(SpecialProp *p);
```

Spins the pole.

Behavior:

- Turns the y angle by 1.5 degrees per frame and wraps it once.

Parameters:

- `p`: Pole prop.

### electricityPropTick

```c
void electricityPropTick(SpecialProp *p);
```

Original bug: Part 0 tests electricityOn[-1], one entry before the array.

Animates the electric arcs.

Behavior:

- Jitters and scrolls the active arcs, ends them at random and starts new ones so that four are on, each with a zap sound.

Parameters:

- `p`: Electricity prop.

### outerwheelsPropTick

```c
void outerwheelsPropTick(SpecialProp *p);
```

Bobs the outer wheel.

Behavior:

- Sets y on a sine of the frame counter around the base height plus 0.16.

Parameters:

- `p`: Wheel prop.

### innerwheelsPropTick

```c
void innerwheelsPropTick(SpecialProp *p);
```

Bobs an inner wheel.

Behavior:

- Sets y on a sine phased by the base height; a negative base height reverses the direction.

Parameters:

- `p`: Wheel prop.

### spaceship1PropTick

```c
void spaceship1PropTick(SpecialProp *p);
```

Moves the first spaceship.

Behavior:

- Follows sine paths, rolls, and scrolls a texture. A new random motion scale is drawn when the roll crosses zero downwards.

Parameters:

- `p`: Spaceship prop.

### spaceship2PropTick

```c
void spaceship2PropTick(SpecialProp *p);
```

Moves the second spaceship.

Behavior:

- Sets x, y and z on three sine paths around the base position.

Parameters:

- `p`: Spaceship prop.

### spaceship3PropTick

```c
void spaceship3PropTick(SpecialProp *p);
```

Bobs the third spaceship.

Behavior:

- Sets y on a sine of the frame counter.

Parameters:

- `p`: Spaceship prop.

### bigshipPropTick

```c
void bigshipPropTick(SpecialProp *p);
```

Bobs the big ship.

Behavior:

- Sets y on a slow sine of the frame counter.

Parameters:

- `p`: Ship prop.

### greenthingPropTick

```c
void greenthingPropTick(SpecialProp *p);
```

Ripples the green thing outward.

Behavior:

- Lowers or raises each vertex of part 0 by a radial sine wave that fades out at radius 2.6 and reverses beyond it.

Parameters:

- `p`: Green thing prop.

### waterfallPropTick

```c
void waterfallPropTick(SpecialProp *p, int mode);
```

Pointer hazard: On US 1.10 any other mode leaves the speed uninitialized.

Scrolls a waterfall texture.

Behavior:

- Writes the coordinates with the current scroll added, then advances the scroll and wraps it at 1.

Parameters:

- `p`: Waterfall prop.
- `mode`: 0 for the fast scroll, 1 for the slow scroll.

### hologramPropTick

```c
void hologramPropTick(SpecialProp *p);
```

Original bug: Every part writes the color chunk of part 0.

Fades and spins the hologram.

Behavior:

- Fades in while a live character is within 8 units and out otherwise, writes the alpha into the vertex colors and spins the prop.

Parameters:

- `p`: Hologram prop.

### laserPropTick

```c
void laserPropTick(SpecialProp *p);
```

Original bug: Every part writes the color chunk of part 0.

Animates the laser.

Behavior:

- Writes the hologram alpha into the vertex colors, sweeps x and pulses the y scale.

Parameters:

- `p`: Laser prop.

### liftPropTick

```c
void liftPropTick(SpecialProp *p);
```

Runs the lift.

Behavior:

- A player within 1 unit starts it. It then cycles with cosine easing: 4 s to the target, 3 s held there, 4 s back and 3 s held at the base.

Parameters:

- `p`: Lift prop.

### planetspawnPropTick

```c
void planetspawnPropTick(SpecialProp *p);
```

Colors and scales the planet spawn.

Behavior:

- Writes a color gradient by vertex height from the spawn data and sets the y scale.

Parameters:

- `p`: Planet spawn prop.

### planetspawn2PropTick

```c
void planetspawn2PropTick(SpecialProp *p);
```

Handles the second planet spawn.

Behavior:

- Does nothing.

Parameters:

- `p`: Ignored.

### rotatespawnPropTick

```c
void rotatespawnPropTick(SpecialProp *p);
```

Animates the rotating spawn.

Behavior:

- Scales every part by the spawn size and turns x and y by 8 degrees per frame.

Parameters:

- `p`: Rotating spawn prop.

### blastspawnPropTick

```c
void blastspawnPropTick(SpecialProp *p);
```

Animates the blast spawn.

Behavior:

- Turns y by 10 degrees per frame and scales every part from the spawn data.

Parameters:

- `p`: Blast spawn prop.

### ringspawnPropTick

```c
void ringspawnPropTick(SpecialProp *p);
```

Animates the ring spawn.

Behavior:

- Scales every part with width 0.9 and the spawn height and turns y by 6 degrees per frame.

Parameters:

- `p`: Ring spawn prop.

### splitterdomePropTick

```c
void splitterdomePropTick(SpecialProp *p);
```

Animates the splitter dome.

Behavior:

- Scales every part by the spawn height and turns y by -2 degrees per frame.

Parameters:

- `p`: Splitter dome prop.

### tombtorchPropTick

```c
void tombtorchPropTick(SpecialProp *p);
```

Animates the tomb torch.

Behavior:

- Scrolls the flame coordinates of part 1, wraps the scroll below 0 and turns y by 0.5 degrees per call.

Parameters:

- `p`: Tomb torch prop.

### specialPropTick

```c
void specialPropTick(SpecialProp *p);
```

Runs one frame of a special prop.

Behavior:

- Dispatches to the tick of its id. Ids without a tick do nothing.

Parameters:

- `p`: Special prop.

---

## Related

- Uses: [challenge_layout](../../include/challenge_layout.md), [chr_layout](../../include/chr_layout.md), [include/enemy](../../include/enemy.md), [include/game](../../include/game.md), [ob_layout](../../include/ob_layout.md), [player_layout](../../include/player_layout.md), [special_layout](../../include/special_layout.md)
- Used By: none
- Related Blobs: none
