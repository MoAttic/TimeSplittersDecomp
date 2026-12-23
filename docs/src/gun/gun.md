<!-- cakeunbake:generated, do not edit by hand -->

[Prev](cartridge.md) | [Up](../../Home.md) | [Next](../hittest/hittest.md)

# gun

Source: `src/gun/gun.c`

## Data

### struct GunCombo

```c
struct GunCombo
```

No docblock yet.

### struct AmmoInfo

```c
struct AmmoInfo
```

No docblock yet.

### struct GcuProp

```c
struct GcuProp
```

No docblock yet.

### struct FuseSeg

```c
struct FuseSeg
```

No docblock yet.

### struct FuseOb

```c
struct FuseOb
```

No docblock yet.

### struct ReloadView

```c
struct ReloadView
```

No docblock yet.

### struct CaseHand

```c
struct CaseHand
```

No docblock yet.

### struct CaseView

```c
struct CaseView
```

No docblock yet.

### struct CaseGun

```c
struct CaseGun
```

No docblock yet.

### struct ShotGun

```c
struct ShotGun
```

No docblock yet.

### struct ShotView

```c
struct ShotView
```

No docblock yet.

### struct ShotVector

```c
struct ShotVector
```

No docblock yet.

### struct FireMode

```c
struct FireMode
```

No docblock yet.

### struct ChrShooter

```c
struct ChrShooter
```

No docblock yet.

### struct ChrShotModel

```c
struct ChrShotModel
```

No docblock yet.

### struct ChrShotProp

```c
struct ChrShotProp
```

No docblock yet.

### struct RemoteSegment

```c
struct RemoteSegment
```

No docblock yet.

### struct RemoteModel

```c
struct RemoteModel
```

No docblock yet.

### struct RemotePlayer

```c
struct RemotePlayer
```

No docblock yet.

### struct RemoteOwner

```c
struct RemoteOwner
```

No docblock yet.

### struct RemoteState

```c
struct RemoteState
```

No docblock yet.

### struct RemoteProp

```c
struct RemoteProp
```

No docblock yet.

### struct NtgShot

```c
struct NtgShot
```

No docblock yet.

### struct NtgModel

```c
struct NtgModel
```

No docblock yet.

### struct NtgOb

```c
struct NtgOb
```

No docblock yet.

### struct NtgChr

```c
struct NtgChr
```

No docblock yet.

### struct NtgProp

```c
struct NtgProp
```

No docblock yet.

### struct FireEffect

```c
struct FireEffect
```

No docblock yet.

### struct FireActor

```c
struct FireActor
```

No docblock yet.

### struct FireView

```c
struct FireView
```

No docblock yet.

### struct ResetGunSub

```c
struct ResetGunSub
```

No docblock yet.

### struct ResetGun

```c
struct ResetGun
```

No docblock yet.

### struct ResetGunOwner

```c
struct ResetGunOwner
```

No docblock yet.

### struct PartsView

```c
struct PartsView
```

No docblock yet.

### struct PartsMode

```c
struct PartsMode
```

No docblock yet.

### struct PartsInfo

```c
struct PartsInfo
```

No docblock yet.

### struct FuseGun

```c
struct FuseGun
```

No docblock yet.

### struct FusePlayer

```c
struct FusePlayer
```

No docblock yet.

### struct GcuHand

```c
struct GcuHand
```

No docblock yet.

### struct GcuSub

```c
struct GcuSub
```

No docblock yet.

### struct GcuObj

```c
struct GcuObj
```

No docblock yet.

### struct GcuPos

```c
struct GcuPos
```

No docblock yet.

### struct GcuChr

```c
struct GcuChr
```

No docblock yet.

### struct GcuOwner

```c
struct GcuOwner
```

No docblock yet.

### struct GcuGun

```c
struct GcuGun
```

No docblock yet.

### struct CpgOb

```c
struct CpgOb
```

No docblock yet.

### struct CpgPlayer

```c
struct CpgPlayer
```

No docblock yet.

### struct CpgInfo

```c
struct CpgInfo
```

No docblock yet.

### struct TickPlayer

```c
struct TickPlayer
```

No docblock yet.

## Functions

### gunSetAmmoToMax

```c
void gunSetAmmoToMax(GunChr *chr, int combo);
```

Fills the reserve ammo for both guns of a combo to their limit.

Parameters:

- `chr`: Character whose ammo is filled.
- `combo`: Gun combo index.

### gunPreload

```c
void gunPreload(void);
```

Queues the models and shot sounds of the guns the level may hand out, plus the shell casing and fixed prop models. It also handles the gun of a challenge setup.

Note: Quirk: the sound choice follows the alternate shot cheat flags.

### gunRestart

```c
void gunRestart(void);
```

Restart hook for the gun module. It does nothing.

### gunReset

```c
void gunReset(void);
```

Resets the gun module, the same as a restart.

### getnextcombo

```c
int getnextcombo(GunChr *chr);
```

Finds the next gun combo in the inventory order that the character may switch to. The search wraps around.

Parameters:

- `chr`: Character that owns the guns.

Returns: The next combo index, or the current combo when no other fits.

### getmostpowerfulcombo

```c
int getmostpowerfulcombo(GunHand *g);
```

Finds the usable combo with the lowest rank value, which is the strongest.

Parameters:

- `g`: Gun owner data.

Returns: The combo index, or 0 when none is found.

### getprevcombo

```c
int getprevcombo(GunChr *chr);
```

Finds the previous gun combo in the inventory order that the character may switch to. The search wraps around.

Parameters:

- `chr`: Character that owns the guns.

Returns: The previous combo index, or the current combo when no other fits.

### changeToComboWithAmmo

```c
void changeToComboWithAmmo(GunHand *g);
```

Switches away from a combo that has run dry. It picks the strongest usable combo, or combo 0 when that is the current one.

Parameters:

- `g`: Gun owner data.

### gunReloadCore

```c
int gunReloadCore(GunChr *chr, GunFlashChr *hand, void *view);
```

Moves ammo from the reserve into the clip of one hand as far as the clip size and the reserve allow.

Parameters:

- `chr`: Character with the reserve ammo.
- `hand`: Hand whose clip is filled.
- `view`: Gun view data. Not used.

Returns: The number of rounds moved, or 0 when nothing could be loaded.

### gunReload

```c
void gunReload(GunChr *chr, GunFlashChr *hand, ReloadView *view, int manual, int left);
```

Starts a reload of a hand. It plays the reload sound and sets the view state. The shotgun style gun also creates two shell props. When there is no ammo left and the reload was not manual, it switches combo.

Parameters:

- `chr`: Character that owns the guns.
- `hand`: Hand to reload.
- `view`: Gun view state.
- `manual`: Nonzero when the player asked for the reload.
- `left`: Nonzero when this is the left hand.

### gunFireSfx

```c
void gunFireSfx(GunFlashChr *hand, int right, float *position);
```

Plays the shot sound of a hand and its echo. Nothing plays while the game is paused. The alternate shot sound is used when the matching cheat is on.

Parameters:

- `hand`: Hand that fired.
- `right`: Nonzero to use the right gun data.
- `position`: Sound position, or null for a flat sound.

### fireCartridges

```c
void fireCartridges(CaseView *v, CaseHand *hand, CaseGun *gun, int *mode);
```

Works out the barrel points of the first person view and hand models and spawns a shell casing when the mode has one.

Parameters:

- `v`: First person view data.
- `hand`: Hand model data. Its barrel points are updated.
- `gun`: Gun data with the vertex indexes.
- `mode`: Fire mode data. Index 1 is the casing type, or -1 for none.

### chrMuzzleFlash

```c
void chrMuzzleFlash(GunFlashChr *c);
```

Turns on the muzzle flash object of a hand.

Parameters:

- `c`: Hand that fired.

### playerFireShots

```c
void playerFireShots(ReloadView *view);
```

Fires the local player's shot. It spins the muzzle model, sets recoil, shake and flash, finds the muzzle position, spawns sparks and fires one to six bullets with random spread. It then ejects a casing, plays the sound and sets the follow up state.

Parameters:

- `view`: Gun view state of the firing hand.

Note: Quirk: the shot function is bound to the gun fire symbol by an asm name.

### gunPlayerFire

```c
void gunPlayerFire(GunFlashChr *hand, ReloadView *view, int mode, int alt, int left);
```

Handles a fire request from the local player. It checks the clip and reserve, plays the empty click, starts a reload when needed, takes the ammo cost and starts the shot. The mine trigger mode detonates remote mines instead.

Parameters:

- `hand`: Hand that fires.
- `view`: Gun view state.
- `mode`: Fire mode, 0 for primary or 1 for secondary.
- `alt`: Nonzero for the alternate cost.
- `left`: Nonzero when this is the left hand.

### gunChrFire

```c
void gunChrFire(ChrShotProp *prop, GunFlashChr *hand, int mode);
```

Fires a gun for a computer character at its target. It builds the muzzle position from the model, applies accuracy by difficulty and distance and sends the shots, or deals damage directly when the target is far and off screen.

Parameters:

- `prop`: Character prop that fires.
- `hand`: Hand that fires.
- `mode`: Fire mode, 0 or 1.

Note: Quirk: several floats are pinned to registers and the gun table high half is a fixed constant to keep the original codegen.

### gunRemoteFire

```c
void gunRemoteFire(RemoteProp *prop, GunFlashChr *hand, int right, int repeat, int kind, int player);
```

Fires a gun for a character seen from another player's view. It builds the muzzle position from the model and sends the shot.

Parameters:

- `prop`: Character prop that fires.
- `hand`: Hand that fires.
- `right`: Nonzero for the right hand.
- `repeat`: Repeat count of the burst.
- `kind`: Fire kind.
- `player`: Player index of the shooter.

### npcThrowGrenade

```c
void npcThrowGrenade(NtgProp *prop, float *vel, NtgProp *target);
```

Makes a computer character throw a grenade at a target. The throw speed is scaled by the distance. Nothing is thrown when the character is not visible to anyone.

Parameters:

- `prop`: Character prop that throws.
- `vel`: Throw direction. It is scaled in place.
- `target`: Target prop.

### gunGetBulletType

```c
int gunGetBulletType(GunHand *g);
```

Gets the bullet type of the first fire mode of a hand's gun.

Parameters:

- `g`: Gun owner data.

Returns: The bullet type.

### gunFire

```c
void gunFire(NtgProp *prop, NtgShot *hand, int viewAddr, int right, float *velocity, int source, int player, int id);
```

Creates the bullet for one shot and fills in its owner, direction and visuals. It also adds the tracer and pulse particles and tracks mines on the shooter.

Parameters:

- `prop`: Shooter prop.
- `hand`: Hand or shot data that names the gun.
- `viewAddr`: Address of the view data.
- `right`: Nonzero for the second fire mode.
- `velocity`: Shot velocity.
- `source`: Shot source code. Sources 3 and 4 do not update the shooter state.
- `player`: Player index.
- `id`: Shot id.

### resetPlayerGunReload

```c
void resetPlayerGunReload(ResetGun *g, GunFlashChr *c);
```

Clears the reload state of a gun view. The shotgun style guns also reset their shell display from the clip count.

Parameters:

- `g`: Gun view state.
- `c`: Hand whose clip is read.

### resetPlayerGun

```c
void resetPlayerGun(ResetGun *g, ResetGunOwner *p);
```

Clears the animation and state fields of a first person gun view.

Parameters:

- `g`: Gun view state.
- `p`: Hand owner data.

### gunUpdateParts

```c
void gunUpdateParts(PartsView *v, GunFlashChr *hand);
```

Animates the moving parts of the first person gun model each frame. It resets the part matrices, fires the shot when its delay is up and then applies sway, recoil and part motion for the gun type.

Parameters:

- `v`: Gun view state.
- `hand`: Hand that holds the gun.

### updateShotgunReload

```c
void updateShotgunReload(ReloadView *v, GunFlashChr *hand);
```

Animates the shell loading of the shotgun style gun. It rotates the barrel hinge and moves the two shell props along the reload states.

Parameters:

- `v`: Gun view state.
- `hand`: Hand that holds the gun.

### updateFuse

```c
void updateFuse(FuseGun *g, float frac);
```

Places a sparking fuse point on the model by blending between its first two vertices. It spawns sparks on two of every three frames.

Parameters:

- `g`: Fuse gun data.
- `frac`: Position along the fuse from 0 to 1.

### gunSetPlayerZoom

```c
void gunSetPlayerZoom(GunZoomPlayer *chr, int id);
```

Copies the field of view values of a gun to the player.

Parameters:

- `chr`: Player data that receives the values.
- `id`: Gun index.

### gunCreatePlayerGun

```c
void gunCreatePlayerGun(ResetGun *g, GcuHand *hand, int left);
```

Creates the first person gun and its hand prop for a hand. The old prop is deleted first. A left hand is only created when the combo has a matching right gun. It then loads the clip and sets the field of view.

Parameters:

- `g`: Gun view state.
- `hand`: Hand data.
- `left`: Nonzero for the left hand.

### gunIsLeftGunVisible

```c
int gunIsLeftGunVisible(GunFlashChr *hand);
```

Tests whether the left gun of the current player should show.

Parameters:

- `hand`: Left hand data.

Returns: 1 when it is visible, otherwise 0.

### gunDetonateRemoteMines

```c
void gunDetonateRemoteMines(GunChr *chr);
```

Explodes all remote mines the character has placed. It plays a confirm sound and switches combo when the mine ammo is gone.

Parameters:

- `chr`: Character that owns the mines.

### gunChrMuzzleOff

```c
void gunChrMuzzleOff(GunProp *p, int hand);
```

Turns off the muzzle flash object of a hand.

Parameters:

- `p`: Character prop.
- `hand`: Nonzero for the left hand, 0 for the right.

### gunChrUpdate

```c
void gunChrUpdate(GcuOwner *p, int left);
```

Updates the held gun of a computer character for one hand. It keeps the hand data in line with the current combo.

Parameters:

- `p`: Character owner data.
- `left`: Nonzero for the left hand.

### gunTick

```c
void gunTick(void);
```

Runs the gun logic of the current player each frame. It handles the combo switch buttons, advances the walk bob and updates both hands. It also creates a new first person gun when a hand asks for one.

Note: Quirk: the bob timer uses a different divisor on the EU build.

### chrgunTick

```c
void chrgunTick(void);
```

Updates the guns of all active computer characters.

### gunGfx

```c
void gunGfx(void);
```

Draws the first person guns of the current player in three passes with different depth and blend modes. It restores the previous depth and dither modes after. Nothing draws when the field of view is very narrow.

Note: Quirk: the blend mode numbers differ on the 1.1 build.

### gunEnd

```c
void gunEnd(void);
```

End hook for the gun module. It does nothing.

### gunAddAmmo

```c
void gunAddAmmo(GunChr *chr, int ammotype, int amount);
```

Adds reserve ammo and trims it so the reserve plus the loaded rounds stays under the limit.

Parameters:

- `chr`: Character that owns the ammo.
- `ammotype`: Ammo type.
- `amount`: Rounds to add.

### gunGetGunAmmo

```c
int gunGetGunAmmo(GunChr *chr, int ammotype);
```

Counts the rounds of an ammo type that are loaded in the guns of the current combo.

Parameters:

- `chr`: Character that owns the guns.
- `ammotype`: Ammo type.

Returns: The loaded round count.

### gunShouldSwitchTo

```c
int gunShouldSwitchTo(GunHand *g, int idx);
```

Tests whether a character may switch to a combo. The character must own the combo and have ammo for it, unless the combo is kept with no ammo. A single hand must not duplicate the current right gun.

Parameters:

- `g`: Gun owner data.
- `idx`: Combo index.

Returns: 1 when the switch is allowed, otherwise 0.

### gunPickedUpAmmo

```c
void gunPickedUpAmmo(GunChr *chr, int ammotype, int flag);
```

Switches to a better combo after ammo is picked up when the player's auto switch preference allows it and the combo was empty.

Parameters:

- `chr`: Character that picked up the ammo.
- `ammotype`: Ammo type picked up.
- `flag`: Nonzero to skip the switch.

### gunShouldSwitchToOnPickup

```c
int gunShouldSwitchToOnPickup(GunChr *chr, int combo);
```

Tests whether a picked up combo should be selected right away. It follows the player's auto switch preference. Computer characters take any combo of equal or better rank.

Parameters:

- `chr`: Character that picked up the gun.
- `combo`: Combo index picked up.

Returns: 1 to switch, otherwise 0.

### gunDebugPrintStats

```c
void gunDebugPrintStats(void);
```

Debug hook that once printed gun stats. It does nothing.

### gunShouldKeepWithNoAmmo

```c
int gunShouldKeepWithNoAmmo(GunChr *chr, int type);
```

Tests whether a combo may stay selected with no ammo. This is true for the mine combo while mines are still placed.

Parameters:

- `chr`: Character that owns the guns.
- `type`: Combo index.

Returns: 1 to keep it, otherwise 0.

### gunCanDetonateMines

```c
int gunCanDetonateMines(GunChr *chr);
```

Tests whether the character has any placed mines.

Parameters:

- `chr`: Character that owns the mines.

Returns: 1 when a mine exists, otherwise 0.

### gunLeftHandAble

```c
int gunLeftHandAble(GunHand *g);
```

Tests whether the left hand may be used.

Parameters:

- `g`: Gun owner data.

Returns: 1 when it can be used.

### gunRightHandAble

```c
int gunRightHandAble(GunHand *g);
```

Tests whether the right hand may be used. A game option can disable it while the hand state is set.

Parameters:

- `g`: Gun owner data.

Returns: 1 when it can be used, otherwise 0.

### gunLeftHandActive

```c
int gunLeftHandActive(GunHand *g);
```

Tests whether the left hand is usable and the combo has a left gun.

Parameters:

- `g`: Gun owner data.

Returns: 1 when active, otherwise 0.

### gunRightHandActive

```c
int gunRightHandActive(GunHand *g);
```

Tests whether the right hand is usable and the combo has a right gun.

Parameters:

- `g`: Gun owner data.

Returns: 1 when active, otherwise 0.

### gunBothHandsActive

```c
int gunBothHandsActive(GunHand *g);
```

Tests whether both hands have a gun in use.

Parameters:

- `g`: Gun owner data.

Returns: 1 when both are active, otherwise 0.

### gunIsPunching

```c
int gunIsPunching(GunHand *g);
```

Tests whether a player is mid punch with the empty hand combo.

Parameters:

- `g`: Gun owner data. May be null.

Returns: 1 while punching, otherwise 0.

### gunDoesAutoAim

```c
int gunDoesAutoAim(GunHand *g);
```

Tests whether the current gun uses auto aim. Gun types 6 and 17 do not.

Parameters:

- `g`: Gun owner data. May be null.

Returns: 1 when auto aim applies, otherwise 0.

---

## Related

- Uses: [gun_layout](../../include/gun_layout.md)
- Used By: none
- Related Blobs: none
