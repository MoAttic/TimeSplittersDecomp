<!-- cakeunbake:generated, do not edit by hand -->

[Prev](cartridge.md) | [Up](../../Home.md) | [Next](../hittest/hittest.md)

# gun

Source: `src/gun/gun.c`

## Data

None.

## Functions

### gunSetAmmoToMax

```c
void gunSetAmmoToMax(GunChr *chr, int combo);
```

Tops up the reserve ammo used by both guns of a combo.

Behavior:

- Sets the reserve of each gun's ammo type to `ammoinfo[].max`. Gun indexes outside 0 to 29 are skipped.

Parameters:

- `chr`: character whose reserve is written.
- `combo`: index into `guncombos`. It MUST be valid.

### gunPreload

```c
void gunPreload(void);
```

Queues the models and sounds of the guns a level can hand out, so they are loaded before play.

Behavior:

- Calls `propAddPreLoad` and `soundLoad` for the guns of the 5 combos from `lvGetGunComboNums`, plus the challenge combo (1 to 32) when `curgameparms[20]` has bit 0x20, then queues casing, projectile and mine prop models.

Note: With the cheat in bit 0x20 of the cheat masks active, the alternate shot sounds are loaded instead of the normal ones.

### gunRestart

```c
void gunRestart(void);
```

Level restart hook of the gun module.

Behavior:

- Does nothing.

### gunReset

```c
void gunReset(void);
```

Module reset entry for guns.

Behavior:

- Calls `gunRestart`, which does nothing.

### getnextcombo

```c
int getnextcombo(GunChr *chr);
```

Pointer hazard: The walk never ends when nothing is accepted and it cannot return to its start: the current combo is not listed, or it sits in the skipped slot.

Chooses the combo that a next weapon press selects.

Behavior:

- Walks `gunsinventory` forward from the current combo, wrapping, until `gunShouldSwitchTo` accepts an entry.

Parameters:

- `chr`: character holding the guns.

Returns: the accepted combo index, or `chr->combo` when the walk returns to its start.

Note: With `curgameparms[20]` bit 0x20, `curgameparms[17]` 0 and reserve ammo of type 3, combo slot 0 is skipped.

### getmostpowerfulcombo

```c
int getmostpowerfulcombo(GunHand *g);
```

Picks the best ranked combo that the character could switch to now.

Behavior:

- Scans all 33 combos and keeps the lowest `rank` below 100 that `gunShouldSwitchTo` accepts.

Parameters:

- `g`: gun owner.

Returns: the combo index, or 0 when none qualifies.

### getprevcombo

```c
int getprevcombo(GunChr *chr);
```

Pointer hazard: The walk never ends when nothing is accepted and it cannot return to its start: the current combo is not listed, or it sits in the skipped slot.

Chooses the combo that a previous weapon press selects.

Behavior:

- Walks `gunsinventory` backward from the current combo, wrapping, until `gunShouldSwitchTo` accepts an entry.

Parameters:

- `chr`: character holding the guns.

Returns: the accepted combo index, or `chr->combo` when the walk returns to its start.

Note: With `curgameparms[20]` bit 0x20, `curgameparms[17]` 0 and reserve ammo of type 3, combo slot 0 is skipped.

### changeToComboWithAmmo

```c
void changeToComboWithAmmo(GunHand *g);
```

Moves the character off a combo that has run dry.

Behavior:

- Unless the combo may be kept with no ammo, sets the combo to `getmostpowerfulcombo`, or to 0 when that is the current one.

Parameters:

- `g`: gun owner whose combo is rewritten.

### gunReloadCore

```c
int gunReloadCore(GunChr *chr, GunHandState *hand, void *view);
```

Transfers rounds from the reserve into one hand's clip.

Behavior:

- Moves as many rounds as the clip has room for and the reserve holds.

Parameters:

- `chr`: owner of the reserve ammo.
- `hand`: hand whose clip is filled. Its gun picks the ammo type and clip size.
- `view`: unused.

Returns: rounds moved. 0 when the reserve is empty or the gun has no positive clip size.

### gunReload

```c
void gunReload(GunChr *chr, GunHandState *hand, GunViewState *view, int manual, int left);
```

Begins a reload of one hand, or switches weapon when there is nothing to reload with.

Behavior:

- Ignored while the current shot delay runs. A gun with clip size -1 restarts its ready state from the reserve. A clip gun loads its clip, plays the reload sound and sets the view state. Gun 24 also creates two shell props for its reload animation. With no reserve it may call `changeToComboWithAmmo`.

Parameters:

- `chr`: character that owns the guns.
- `hand`: hand to reload.
- `view`: first person view state of that hand. It MUST NOT be null.
- `manual`: nonzero when the player asked, which suppresses the automatic weapon switch.
- `left`: nonzero for the left hand. With two guns held, the switch then waits until the other clip is also empty.

### gunFireSfx

```c
void gunFireSfx(GunHandState *hand, int right, float *position);
```

Sounds a shot and its echo.

Behavior:

- Plays the shot sound and queues the echo at volume 40. Does nothing while `updateframesi` is not positive. The cheat in bit 0x20 swaps in the alternate shot sound.

Parameters:

- `hand`: hand that fired, which selects the gun.
- `right`: 0 takes the sounds of fire mode 0, nonzero those of mode 1.
- `position`: sound position of three floats, or null for a flat sound.

### fireCartridges

```c
void fireCartridges(GunViewState *v, GunHandState *hand, GunInfo *gun, GunMode *mode);
```

Locates the ejection points of the first person gun and throws out a casing.

Behavior:

- Computes the barrel points of the hand model and of the view model, the latter in world space, then calls `addCartridge` when the fire mode names a casing and the gun has an ejection vertex. Returns early when a model is missing.

Parameters:

- `v`: first person view state. It MAY be null.
- `hand`: hand data whose barrel points are written.
- `gun`: gun record with the two ejection vertex indexes, -1 for none.
- `mode`: fire mode record. Entry 1 is the casing prop model, -1 for none.

### chrMuzzleFlash

```c
void chrMuzzleFlash(GunHandState *c);
```

Shows the muzzle flash on the gun held in a hand.

Behavior:

- Sets flag bit 0 of the gun object.

Parameters:

- `c`: hand that fired. Its `prop` and object MUST exist.

### playerFireShots

```c
void playerFireShots(GunViewState *view);
```

Releases the shot of one first person gun, with its recoil, effects, projectiles and sound.

Behavior:

- Spins barrel parts, flashes the muzzle, sets recoil and shake, spawns sparks and calls `gunFire` for 1 bullet (6 for bullet type 4, 3 for type 9) with random spread along the aim. It records shot statistics, ejects a casing, sounds the shot, marks the view as fired and starts the follow up state of guns 14 to 18 and 25.

Parameters:

- `view`: view state of the firing hand. It does nothing when the view, hand or models are missing.

Note: View flag 2 cuts the spread of a single bullet to a tenth.

### gunPlayerFire

```c
void gunPlayerFire(GunHandState *hand, GunViewState *view, int mode, int alt, int left);
```

Handles one trigger pull of the local player, from ammo check to the shot.

Behavior:

- Does nothing while paused. Secondary fire of gun 15 detonates the placed mines instead. An empty clip reloads or clicks and an empty reserve clicks or switches weapon. Otherwise it takes the ammo cost, fills the view state and fires at once unless the gun delays its shot.

Parameters:

- `hand`: hand that fires.
- `view`: view state of that hand.
- `mode`: 0 for primary, 1 for secondary fire.
- `alt`: nonzero to charge the alternate cost.
- `left`: nonzero for the left hand.

Note: The infinite ammo cheat (bit 8) and `curgameparms[20]` bit 128 skip the ammo cost.

### gunChrFire

```c
void gunChrFire(Prop *prop, GunHandState *hand, int mode);
```

Original bug: The distance to the target uses the X offset for all three terms.

Pointer hazard: Target kinds other than 1, 8 and 256 leave the aim point unset.

Fires a computer character's gun at its current target.

Behavior:

- Aims by target kind and places the muzzle from the model, then calls `gunFire` with spread and sounds the shot. A computer character target that is off screen is damaged directly with `propDamage`, scaled by the difficulty of the shooter and its miss factor. Does nothing without a target, a room or elapsed time.

Parameters:

- `prop`: shooter. Its room MAY be rewritten when it is not drawn.
- `hand`: hand that fires.
- `mode`: fire mode 0 or 1. It only affects the direct damage path, as projectiles always use mode 0.

Note: The muzzle flash and shot timer are updated even when the aim is too far off and no bullet leaves. Bullet type 4 fires 3 pellets here, not the 6 of a player.
Note: Both model branches look up `gun` although the value is replaced before use. The lookup reproduces the original code, which loads the upper half of the `guns` address in each branch.

### gunRemoteFire

```c
void gunRemoteFire(Prop *prop, GunHandState *hand, int right, int repeat, int kind, int player);
```

Fires the gun of a remotely operated prop.

Behavior:

- Refills the clip, then once the gun delay has passed flashes the muzzle, takes the muzzle point and direction from the model, calls `gunFire` and sounds the shot. Prop 425 alternates two barrels, aims with its owner's aim and spread when it has one and records statistics 8 and 62.

Parameters:

- `prop`: operated prop.
- `hand`: gun hand data of the prop.
- `right`: 0 for fire mode 0, nonzero for fire mode 1.
- `repeat`: picks the second of the two shot delays when nonzero.
- `kind`: shot source code passed to `gunFire`.
- `player`: player index credited with the shot.

### npcThrowGrenade

```c
void npcThrowGrenade(Prop *prop, float *vel, Prop *target);
```

Has a computer character lob a grenade from its hand toward a target.

Behavior:

- Only for a character that is drawn and lacks flag 0x80: scales `vel` by the distance to the target and calls `gunFire` with gun 13.

Parameters:

- `prop`: thrower.
- `vel`: throw direction, three floats. It is scaled in place.
- `target`: prop being thrown at.

### gunGetBulletType

```c
int gunGetBulletType(GunHand *g);
```

Reports what a hand's gun shoots in primary fire.

Behavior:

- Reads `g` as a first person view record and looks up the gun of its hand.

Parameters:

- `g`: gun owner.

Returns: the bullet type of fire mode 0.

### gunFire

```c
void gunFire(Prop *prop, GunHandState *hand, int viewAddr, int right, float *velocity, int source, int player, int id);
```

Original bug: Bullet type 10 falls through into the type 11 colour, so both look the same.

Spawns one bullet for a shot and sets up its flight, visuals and ownership.

Behavior:

- Takes a slot from `bulletNew`, copies damage, force and radius from the fire mode, adds tracer, pulse or model props by bullet type, and records remote mines on the shooter, dropping the oldest of 20. Sources other than 3 and 4 also record the shot on the shooter.

Parameters:

- `prop`: shooter.
- `hand`: shot data naming the gun and muzzle position.
- `viewAddr`: address of the first person view state. Read only when `source` is 1, otherwise it MAY be 0.
- `right`: 0 for fire mode 0, nonzero for fire mode 1.
- `velocity`: bullet velocity, three floats.
- `source`: 1 for the local player's view, 2 for a computer character. 3 and 4 leave the shooter record alone.
- `player`: player or character index credited with the bullet.
- `id`: value stored in the bullet, 0 for the extra pellets of a shotgun blast.

Note: A held gun 18 shot ages by its charge time and loses its velocity past 1.7 s (1.0 s in mode 1).

### resetPlayerGunReload

```c
void resetPlayerGunReload(GunViewState *g, GunHandState *c);
```

Returns a view's reload animation to idle.

Behavior:

- Clears the reload fields. For guns 11 and 13 it also rebuilds the visible rounds from the clip count.

Parameters:

- `g`: view state.
- `c`: hand that names the gun and clip.

### resetPlayerGun

```c
void resetPlayerGun(GunViewState *g, GunHandState *p);
```

Puts a first person view into its freshly drawn state.

Behavior:

- Clears the animation, sway, recoil and kick fields, sets state 5 and ready to fire, resets the reload and sets both idle timers to 1000.

Parameters:

- `g`: view state. Its model object MUST exist.
- `p`: hand data of that view.

### gunUpdateParts

```c
void gunUpdateParts(GunViewState *v, GunHandState *hand);
```

Animates the moving parts of the first person gun each frame.

Behavior:

- Resets the part matrices, fires a delayed shot once due, applies sway, recoil and spin to the model, may rumble the pad, and poses slide, barrel and lever parts by the fire mode data. Gun 20 ejects its casing from here.

Parameters:

- `v`: view state.
- `hand`: hand holding the gun.

Note: Timing and damping constants differ between the three builds.

### updateShotgunReload

```c
void updateShotgunReload(GunViewState *v, GunHandState *hand);
```

Animates the break barrel reload and its two shells.

Behavior:

- Poses the barrel hinge by `v->barrelAngle`. The two shell props ride the barrel, or in state 11 fly on by their velocity once per call.

Parameters:

- `v`: view state with the shell props.
- `hand`: unused.

### updateFuse

```c
void updateFuse(GunViewState *g, GunHandState *hand, float frac);
```

Draws the burning fuse of a held explosive.

Behavior:

- Interpolates between the first two model vertices and spawns sparks there on two frames of every three, visible only to the current player.

Parameters:

- `g`: fuse gun data with its object.
- `hand`: unused.
- `frac`: position along the fuse, 0 at the first vertex to 1 at the second.

### gunSetPlayerZoom

```c
void gunSetPlayerZoom(GunPlayer *chr, int id);
```

Gives a player the zoom levels of a gun.

Behavior:

- Copies the two field of view values from the gun table.

Parameters:

- `chr`: player record to write.
- `id`: gun index.

### gunUpdate

```c
void gunUpdate(GunViewState *v, int left);
```

Runs one hand of the current player's first person weapon for a frame: places the view model, then advances its state.

Behavior:

- Advances the shot timers, adds walk sway to the model, then runs `v->state`: 0 empty hand, turret fire or melee body; 1 ready (fire, reload, switch); 2 and 6 lower and raise; 3 to 5 put away and switch; 7 and 8 reload; 9 to 14 shotgun reload; 15 to 17 fuse grenade; 18 and 19 after the throw. State 4 does nothing here. Ends by setting model flag 0x1 from `viewguns`.

Parameters:

- `v`: view state of the hand. It belongs to the current player.
- `left`: nonzero for the left hand.

Note: State 0 copies no eye offset into `offset` when the player model's gender word is neither 0 nor 1 and the character type is not 24, so the melee body is placed from stack contents.
Note: The melee body is created with the character type passed as both the type and the head of `chrNew`.
Note: Timers advance by `updateframesf` over 60, or over 50 in the EU build. The angles added to the model that also equal 60 do not change.

### gunCreatePlayerGun

```c
void gunCreatePlayerGun(GunViewState *g, GunHandState *hand, int left);
```

Builds the first person view model and world prop for the gun now in a hand.

Behavior:

- Deletes the old hand prop, then creates the view model and hand prop, attaches it, resets the view, refills the clip from the reserve and sets the field of view. A left hand the character may not use only gets `state` 0.

Parameters:

- `g`: view state of the hand.
- `hand`: hand data naming the gun.
- `left`: nonzero for the left hand. Nothing more happens unless the right hand's gun matches the combo's right gun.

Note: Every clip entry is zeroed before reloading, and this function does not return the old rounds to the reserve.

### gunIsLeftGunVisible

```c
int gunIsLeftGunVisible(GunHandState *hand);
```

Decides whether the current player's left gun should be drawn.

Behavior:

- Checks that the left hand is usable, holds a gun and that the right hand matches the combo.

Parameters:

- `hand`: left hand data.

Returns: 1 when visible, otherwise 0.

### gunDetonateRemoteMines

```c
void gunDetonateRemoteMines(GunChr *chr);
```

Fires the player's detonator.

Behavior:

- Explodes and forgets all recorded mines and plays sound 195 if there were any. Switches weapon when the reserve of ammo type 11 is empty.

Parameters:

- `chr`: owner of the mines.

### gunChrMuzzleOff

```c
void gunChrMuzzleOff(Prop *p, int hand);
```

Hides a character's muzzle flash.

Behavior:

- Clears flag bits 0 and 1 of the gun object, if the hand has one.

Parameters:

- `p`: character prop.
- `hand`: nonzero for the left hand, 0 for the right.

### gunChrUpdate

```c
void gunChrUpdate(Prop *p, int left);
```

Keeps a character's held gun prop matching its combo.

Behavior:

- When the wanted gun changes, deletes the old prop and attaches a new one. An unusable hand holds nothing. It then sets flag bit 0 of the prop when `viewguns` is set and clears it otherwise.

Parameters:

- `p`: character prop.
- `left`: nonzero for the left hand.

### gunTick

```c
void gunTick(void);
```

Runs the current player's weapon logic for one frame.

Behavior:

- Handles the weapon switch buttons, advances the walk bob, updates both views and builds a new gun for a hand in state 4. Records the right clip count in `righthandprevammo` and clears some character fields after 0.6 s.

Note: Editing links or props forces combo 0. The EU build counts 50 frames per second.

### chrgunTick

```c
void chrgunTick(void);
```

Updates the weapons of every active computer character.

Behavior:

- Calls `enemyGunUpdate` for the `numactivechars` entries after the players in `chrinfo`.

### gunGfx

```c
void gunGfx(void);
```

Draws the current player's first person guns over the scene.

Behavior:

- Draws the player's gun room in three passes with different depth and blend modes, then restores the depth and dither modes. Draws nothing when the field of view is below 13.5.

Note: The blend mode numbers differ on US 1.1. The blend mode is not restored.

### gunEnd

```c
void gunEnd(void);
```

Teardown hook of the gun module.

Behavior:

- Does nothing.

### gunAddAmmo

```c
void gunAddAmmo(GunChr *chr, int ammotype, int amount);
```

Gives a character ammo without exceeding the carry limit.

Behavior:

- Adds to the reserve, then trims it so reserve plus loaded rounds is at most `ammoinfo[].max`.

Parameters:

- `chr`: owner.
- `ammotype`: ammo type.
- `amount`: rounds to add.

### gunGetGunAmmo

```c
int gunGetGunAmmo(GunChr *chr, int ammotype);
```

Counts the rounds of one ammo type already loaded in the held guns.

Behavior:

- Sums the clips of the hands of `chr->pendingCombo` whose gun uses the type.

Parameters:

- `chr`: owner of the guns.
- `ammotype`: ammo type.

Returns: loaded round count.

### gunShouldSwitchTo

```c
int gunShouldSwitchTo(GunHand *g, int idx);
```

Decides whether a combo is a legal choice for a character right now.

Behavior:

- Requires ownership, and ammo counting reserve and loaded rounds for each gun unless the combo may be kept empty. A character without a usable left hand may not pick a combo with the current right gun.

Parameters:

- `g`: gun owner.
- `idx`: combo index. 0 is always allowed.

Returns: 1 when allowed, otherwise 0.

### gunPickedUpAmmo

```c
void gunPickedUpAmmo(GunChr *chr, int ammotype, int flag);
```

Switches to a gun that new ammo has made usable again, if the player's preference allows.

Behavior:

- Scans owned combos using the ammo type whose clip is empty and selects each whose rank is no worse than the combo then selected.

Parameters:

- `chr`: character that took the ammo. Non players are ignored.
- `ammotype`: ammo type taken.
- `flag`: nonzero to suppress the switch.

Note: Only auto switch preferences 0 and 2 switch.

### gunShouldSwitchToOnPickup

```c
int gunShouldSwitchToOnPickup(GunChr *chr, int combo);
```

Decides whether a newly collected weapon should be drawn at once.

Behavior:

- Computer characters take any combo of equal or better rank. Players follow their auto switch preference: 0 any legal combo, 1 never, 2 only a legal one of equal or better rank.

Parameters:

- `chr`: character that picked up the weapon.
- `combo`: combo index picked up.

Returns: 1 to switch, otherwise 0.

### gunDebugPrintStats

```c
void gunDebugPrintStats(void);
```

Debug hook for gun statistics.

Behavior:

- Does nothing.

### gunShouldKeepWithNoAmmo

```c
int gunShouldKeepWithNoAmmo(GunChr *chr, int type);
```

Keeps the detonator selectable while its mines are still out.

Behavior:

- Checks the 20 mine entries for combo 19.

Parameters:

- `chr`: owner.
- `type`: combo index.

Returns: 1 when the combo is 19 and a mine is recorded, otherwise 0.

### gunCanDetonateMines

```c
int gunCanDetonateMines(GunChr *chr);
```

Tells whether the detonator has anything to set off.

Behavior:

- Checks the 20 mine entries.

Parameters:

- `chr`: owner of the mines.

Returns: 1 when one is recorded, otherwise 0.

### gunLeftHandAble

```c
int gunLeftHandAble(GunHand *g);
```

Tells whether the character can use its left hand.

Behavior:

- Reads `g->bagprop`.

Parameters:

- `g`: gun owner.

Returns: 1 when `flags` is 0, otherwise 0.

### gunRightHandAble

```c
int gunRightHandAble(GunHand *g);
```

Tells whether the character can use its right hand.

Behavior:

- Reads `g->bagprop` and the game option bits.

Parameters:

- `g`: gun owner.

Returns: 0 when `flags` is set and `curgameparms[20]` has bit 0x800, otherwise 1.

### gunLeftHandActive

```c
int gunLeftHandActive(GunHand *g);
```

Tells whether the left hand is wielding a gun.

Behavior:

- Combines `gunLeftHandAble` with the combo's left gun.

Parameters:

- `g`: gun owner.

Returns: 1 when usable and armed, otherwise 0.

### gunRightHandActive

```c
int gunRightHandActive(GunHand *g);
```

Tells whether the right hand is wielding a gun.

Behavior:

- Combines `gunRightHandAble` with the combo's right gun.

Parameters:

- `g`: gun owner.

Returns: 1 when usable and armed, otherwise 0.

### gunBothHandsActive

```c
int gunBothHandsActive(GunHand *g);
```

Tells whether the character is dual wielding.

Behavior:

- Tests both hands.

Parameters:

- `g`: gun owner.

Returns: 1 when both are active, otherwise 0.

### gunIsPunching

```c
int gunIsPunching(GunHand *g);
```

Detects a player in the middle of an unarmed punch.

Behavior:

- Checks for combo 0 with the right view holding a model, its shot issued and object flag 0x8000.

Parameters:

- `g`: gun owner. It MAY be null. Non players never punch.

Returns: 1 while punching, otherwise 0.

### gunDoesAutoAim

```c
int gunDoesAutoAim(GunHand *g);
```

Tells whether auto aim applies to the weapon held.

Behavior:

- Excludes combos 6 and 17.

Parameters:

- `g`: gun owner. It MAY be null.

Returns: 0 for combos 6 and 17, otherwise 1.

---

## Related

- Uses: [bullet_layout](../../include/bullet_layout.md), [cartridge_layout](../../include/cartridge_layout.md), [include/enemy](../../include/enemy.md), [include/game](../../include/game.md), [gun_layout](../../include/gun_layout.md)
- Used By: none
- Related Blobs: none
