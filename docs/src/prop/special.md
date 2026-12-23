<!-- cakeunbake:generated, do not edit by hand -->

[Prev](prop.md) | [Up](../../Home.md) | [Next](../propsetup/propsetup.md)

# special

Source: `src/prop/special.c`

## Data

### struct WaterParameters

```c
struct WaterParameters
```

No docblock yet.

### struct WaterTextureInfo

```c
struct WaterTextureInfo
```

No docblock yet.

### struct SwingVector

```c
struct SwingVector
```

No docblock yet.

## Functions

### specialPreload

```c
void specialPreload(void);
```

Preloads the sixteen water animation textures on the levels that use animated water. Only levels 2, 21 and 24 queue the textures.

### specialRestart

```c
void specialRestart(void);
```

Clears the temporary special data slots and the level special count for a level restart.

### specialReset

```c
void specialReset(void);
```

Allocates the level special data block and zeroes it, then restarts the special bookkeeping. The block holds 25 records of 148 bytes.

### specialEnd

```c
void specialEnd(void);
```

Drops the level special data pointer at level end unless the level is restarting.

### specialPropNew

```c
SpecialProp *specialPropNew(int id, int arg, float x, float y, float z, float angle);
```

Creates a special prop and gives it a 148 byte data record, then applies the per id setup for its flags, mode, sounds and damage hook. Props flagged 0x800 take one of 50 temporary slots. Others take the next of 25 level slots.

Parameters:

- `id`: Prop id that picks the special behavior.
- `arg`: Extra argument stored in the data record.
- `x`: World x position.
- `y`: World y position.
- `z`: World z position.
- `angle`: Initial angle.

Returns: The new prop, or 0 when no data slot is free.

Note: Quirk: case 276 falls into 277 and case 294 falls into 295 on purpose.

### specialPropDelete

```c
void specialPropDelete(SpecialProp *p);
```

Releases the temporary data slot of a special prop and deletes the prop.

Parameters:

- `p`: Prop to delete. A null pointer is ignored.

### vtxlistWaterxyzPre

```c
void vtxlistWaterxyzPre(int index, SpecialProp *p);
```

Prepares the water wave parameters for one water kind and fills the per vertex wave reduction table. The kind comes from the prop id minus 315. The table is memory allocated once and skipped on restart.

Parameters:

- `index`: Vertex list to use, 0 for the main vertices and 1 for the alternate ones.
- `p`: Water prop.

Note: Quirk: pinned registers and inline asm keep the original instruction order.

### vtxlistWaterxyz

```c
void vtxlistWaterxyz(const float source[][3], float destination[][3], int count, int mode, SpecialProp *p);
```

Writes the animated water surface positions. Each point gets two summed sine waves along x and z, scaled by the stored reduction value.

Parameters:

- `source`: Rest positions.
- `destination`: Output positions.
- `count`: Number of points.
- `mode`: Index of the reduction table to read.
- `p`: Water prop, unused.

### vtxlistWaterst

```c
void vtxlistWaterst(const float source[][4], float destination[][4], int count);
```

Scrolls the water texture coordinates with a small sine wobble and advances the scroll offsets.

Parameters:

- `source`: Rest texture coordinates.
- `destination`: Output texture coordinates.
- `count`: Number of coordinates.

Note: Quirk: the scroll offsets wrap back into the range once they pass -1.

### waterPropNew

```c
SpecialProp *waterPropNew(int id, float x, float y, float z, float angle);
```

Creates a water prop, picks its room from its id, loads the water animation textures and builds the wave tables.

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

Animates a water prop. It rewrites every part's positions and texture coordinates and cycles the surface texture every five frames across sixteen textures.

Parameters:

- `p`: Water prop.

### streamersPropTick

```c
void streamersPropTick(SpecialProp *p);
```

Waves the streamer vertices with three sine terms scaled by each vertex x, offset by a per prop phase.

Parameters:

- `p`: Streamer prop.

### reflectionsPropTick

```c
void reflectionsPropTick(SpecialProp *p);
```

Wobbles the reflection vertices in x and z with sine terms driven by the frame counter.

Parameters:

- `p`: Reflection prop.

Note: Quirk: register pinned asm keeps the original instruction schedule.

### scannerPropTick

```c
void scannerPropTick(SpecialProp *p);
```

Spins the scanner around x and sets mode 2.

Parameters:

- `p`: Scanner prop.

### fanPropTick

```c
void fanPropTick(SpecialProp *p);
```

Spins the fan around y at 5 degrees per frame.

Parameters:

- `p`: Fan prop.

### fanshadowPropTick

```c
void fanshadowPropTick(SpecialProp *p);
```

Spins the fan shadow around y at 5 degrees per frame, matching the fan.

Parameters:

- `p`: Fan shadow prop.

### fanscifiPropTick

```c
void fanscifiPropTick(SpecialProp *p);
```

Spins the sci-fi fan around x in the negative direction at 2.5 degrees per frame.

Parameters:

- `p`: Sci-fi fan prop.

### fanChinesePropTick

```c
void fanChinesePropTick(SpecialProp *p);
```

Spins the Chinese level fan around y in the negative direction at 7 degrees per frame.

Parameters:

- `p`: Fan prop.

### mallfan1PropTick

```c
void mallfan1PropTick(SpecialProp *p);
```

Spins the first mall fan around z in the negative direction at 4 degrees per frame.

Parameters:

- `p`: Mall fan prop.

### mallfan2PropTick

```c
void mallfan2PropTick(SpecialProp *p);
```

Spins the second mall fan around z in the negative direction at 10 degrees per frame.

Parameters:

- `p`: Mall fan prop.

### calculateClockTime

```c
void calculateClockTime(void);
```

Reads the wall clock and stores hours, minutes and seconds along with the hand angles in radians.

### clockPropTick

```c
void clockPropTick(SpecialProp *p);
```

Updates the clock hand matrices from the current time and plays the chime once at the top of each hour.

Parameters:

- `p`: Clock prop.

### mallclockPropTick

```c
static void mallclockPropTick(SpecialProp *p);
```

Updates the mall clock hand matrices from the current time and ticks a sound each new second.

Parameters:

- `p`: Mall clock prop.

### getSwingDirectionMultiplier

```c
float getSwingDirectionMultiplier(const float *direction, SwingVector *axis, SwingVector *angle);
```

Turns a hit direction into a swing push factor. It rotates the direction by the prop angles and measures the angle to an axis.

Parameters:

- `direction`: Hit direction vector.
- `axis`: Swing axis to compare against.
- `angle`: Prop rotation in degrees.

Returns: A factor from -1 to 1.

Note: Quirk: the sqrt.s macro emits the R5900 encoding.

### pubsignDamage

```c
void pubsignDamage(SpecialProp *p, float damage, void *source, const float *pos, int hitPart, int hitType, const float *direction);
```

Pushes the pub sign swing when it is hit and plays a hit sound.

Parameters:

- `p`: Sign prop.
- `damage`: Damage dealt.
- `source`: Attacker, unused.
- `pos`: Hit position, unused.
- `hitPart`: Hit part, unused.
- `hitType`: Hit type, unused.
- `direction`: Hit direction.

### boatsignDamage

```c
void boatsignDamage(SpecialProp *p, float damage, void *source, const float *pos, int hitPart, int hitType, const float *direction);
```

Pushes the boat sign swing when it is hit.

Parameters:

- `p`: Sign prop.
- `damage`: Damage dealt.
- `source`: Attacker, unused.
- `pos`: Hit position, unused.
- `hitPart`: Hit part, unused.
- `hitType`: Hit type, unused.
- `direction`: Hit direction.

### gongDamage

```c
void gongDamage(SpecialProp *p, float damage, void *source, const float *pos, int hitPart, int hitType, const float *direction);
```

Pushes the gong swing when it is hit and plays the gong sound.

Parameters:

- `p`: Gong prop.
- `damage`: Damage dealt.
- `source`: Attacker, unused.
- `pos`: Hit position, unused.
- `hitPart`: Hit part, unused.
- `hitType`: Hit type, unused.
- `direction`: Hit direction.

### bannerDamage

```c
void bannerDamage(SpecialProp *p, float damage, void *source, const float *pos, int hitPart, int hitType, const float *direction);
```

Pushes the banner swing when it is hit. The push reverses when the banner faces the other way.

Parameters:

- `p`: Banner prop.
- `damage`: Damage dealt.
- `source`: Attacker, unused.
- `pos`: Hit position, unused.
- `hitPart`: Hit part, unused.
- `hitType`: Hit type, unused.
- `direction`: Hit direction.

### lanternDamage

```c
void lanternDamage(SpecialProp *p, float damage, void *source, const float *pos, int hitPart, int hitType, const float *direction);
```

Pushes the lantern swing on both axes when it is hit.

Parameters:

- `p`: Lantern prop.
- `damage`: Damage dealt.
- `source`: Attacker, unused.
- `pos`: Hit position, unused.
- `hitPart`: Hit part, unused.
- `hitType`: Hit type, unused.
- `direction`: Hit direction.

### chandelierDamage

```c
void chandelierDamage(SpecialProp *p, float damage, void *source, const float *pos, int hitPart, int hitType, const float *direction);
```

Pushes the chandelier swing on both axes when it is hit.

Parameters:

- `p`: Chandelier prop.
- `damage`: Damage dealt.
- `source`: Attacker, unused.
- `pos`: Hit position, unused.
- `hitPart`: Hit part, unused.
- `hitType`: Hit type, unused.
- `direction`: Hit direction.

Note: Quirk: the push scale is 24 on US 1.1 and 10 on the other versions.

### pubsignPropTick

```c
void pubsignPropTick(SpecialProp *p);
```

Swings the pub sign. It adds wind on versions after US 1.1, steps the swing once per frame and rotates the sign.

Parameters:

- `p`: Pub sign prop.

### boatsignPropTick

```c
void boatsignPropTick(SpecialProp *p);
```

Swings the boat sign with its damping and rotates it around x.

Parameters:

- `p`: Boat sign prop.

### gongPropTick

```c
void gongPropTick(SpecialProp *p);
```

Swings the gong with its damping and rotates it around x.

Parameters:

- `p`: Gong prop.

### bannerPropTick

```c
void bannerPropTick(SpecialProp *p);
```

Swings the banner under wind and rotates it. Wind pushes the other way when the banner faces back.

Parameters:

- `p`: Banner prop.

Note: Quirk: stiffness is 3 on US 1.1 and 2 on other versions.

### lanternPropTick

```c
void lanternPropTick(SpecialProp *p);
```

Swings the lantern on two axes under wind and applies the angles to its matrix.

Parameters:

- `p`: Lantern prop.

### chandelierPropTick

```c
void chandelierPropTick(SpecialProp *p);
```

Swings the chandelier on two axes under wind and applies the angles to its matrix.

Parameters:

- `p`: Chandelier prop.

### swingProp

```c
void swingProp(SpecialProp *p, int part, float stiffness, float damping, float limit);
```

Advances one pendulum step on one axis. It clamps the velocity, adds a restoring force by angle quadrant, wraps the angle and enforces the swing limit.

Parameters:

- `p`: Prop with swing data.
- `part`: Axis index in the swing data.
- `stiffness`: Restoring force scale.
- `damping`: Velocity scale per step.
- `limit`: Largest swing angle in degrees. Zero means no limit.

Note: Quirk: a local mtc1 macro avoids the delay after a zero move.

### polePropTick

```c
void polePropTick(SpecialProp *p);
```

Spins the pole around y at 1.5 degrees per frame.

Parameters:

- `p`: Pole prop.

### electricityPropTick

```c
void electricityPropTick(SpecialProp *p);
```

Animates the electric arcs. Active arcs get a jittered surface and scrolling texture. Arcs time out at random and new ones start so about four stay on, with a random zap sound.

Parameters:

- `p`: Electricity prop.

Note: Quirk: the lifetime step is 1/50 s on EU and 1/60 s elsewhere. A local madd macro supplies the R5900 form.

### outerwheelsPropTick

```c
void outerwheelsPropTick(SpecialProp *p);
```

Bobs the outer wheel up and down on a sine wave.

Parameters:

- `p`: Wheel prop.

### innerwheelsPropTick

```c
void innerwheelsPropTick(SpecialProp *p);
```

Bobs the inner wheel on a sine wave with the phase set by its height and the direction set by the height sign.

Parameters:

- `p`: Wheel prop.

### spaceship1PropTick

```c
void spaceship1PropTick(SpecialProp *p);
```

Moves the first spaceship on slow sine paths, rolls it and scrolls its texture. The roll scale is picked at random when the roll swings through zero.

Parameters:

- `p`: Spaceship prop.

### spaceship2PropTick

```c
void spaceship2PropTick(SpecialProp *p);
```

Moves the second spaceship on three slow sine paths.

Parameters:

- `p`: Spaceship prop.

### spaceship3PropTick

```c
void spaceship3PropTick(SpecialProp *p);
```

Bobs the third spaceship up and down on a sine wave.

Parameters:

- `p`: Spaceship prop.

### bigshipPropTick

```c
void bigshipPropTick(SpecialProp *p);
```

Bobs the big ship up and down on a sine wave.

Parameters:

- `p`: Ship prop.

### greenthingPropTick

```c
void greenthingPropTick(SpecialProp *p);
```

Ripples the green thing vertices outward from its center with a radial sine wave.

Parameters:

- `p`: Green thing prop.

Note: Quirk: heavy register pinning and a custom sqrt.s encoding keep the original code.

### waterfallPropTick

```c
void waterfallPropTick(SpecialProp *p, int mode);
```

Scrolls the waterfall texture vertically. The scroll wraps at 1.

Parameters:

- `p`: Waterfall prop.
- `mode`: 0 for the fast scroll, 1 for the slow scroll.

Note: Quirk: the US 1.1 build keeps a goto layout for the original register use.

### hologramPropTick

```c
void hologramPropTick(SpecialProp *p);
```

Fades the hologram in when a live character is within 8 units and out otherwise, writes the alpha into the vertex colors and spins the prop.

Parameters:

- `p`: Hologram prop.

### laserPropTick

```c
void laserPropTick(SpecialProp *p);
```

Applies the shared hologram alpha to the laser colors, sweeps its angle and pulses its scale.

Parameters:

- `p`: Laser prop.

### liftPropTick

```c
void liftPropTick(SpecialProp *p);
```

Runs the lift. Once a player stands near, it eases between the base and target positions with a cosine curve and holds at each end.

Parameters:

- `p`: Lift prop.

Note: Quirk: the time step is 1/50 s on EU and 1/60 s elsewhere.

### planetspawnPropTick

```c
void planetspawnPropTick(SpecialProp *p);
```

Colors the planet vertices with a gradient from the spawn data and sets its vertical scale.

Parameters:

- `p`: Planet spawn prop.

### planetspawn2PropTick

```c
void planetspawn2PropTick(SpecialProp *p);
```

Does nothing. The second planet spawn needs no per frame work.

Parameters:

- `p`: Planet spawn prop, unused.

### rotatespawnPropTick

```c
void rotatespawnPropTick(SpecialProp *p);
```

Scales every part from the spawn data and spins the prop on x and y.

Parameters:

- `p`: Rotating spawn prop.

### blastspawnPropTick

```c
void blastspawnPropTick(SpecialProp *p);
```

Spins the blast spawn on y and scales every part from the spawn data.

Parameters:

- `p`: Blast spawn prop.

### ringspawnPropTick

```c
void ringspawnPropTick(SpecialProp *p);
```

Scales every ring part with a fixed width and spawn height and spins the ring on y.

Parameters:

- `p`: Ring spawn prop.

### splitterdomePropTick

```c
void splitterdomePropTick(SpecialProp *p);
```

Scales the dome parts by the spawn height and turns the dome slowly on y.

Parameters:

- `p`: Splitter dome prop.

### tombtorchPropTick

```c
void tombtorchPropTick(SpecialProp *p);
```

Scrolls the torch flame texture, wraps the scroll back into range and turns the torch.

Parameters:

- `p`: Tomb torch prop.

### specialPropTick

```c
void specialPropTick(SpecialProp *p);
```

Dispatches the per frame update of a special prop by its id.

Parameters:

- `p`: Special prop.

---

## Related

- Uses: [special_layout](../../include/special_layout.md)
- Used By: none
- Related Blobs: none
