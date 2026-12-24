<!-- cakeunbake:generated, do not edit by hand -->

[Prev](gui_layout.md) | [Up](../Home.md) | [Next](hud.md)

# gun_layout

Source: `include/gun_layout.h`

## Data

### struct GunFlashOb

```c
struct GunFlashOb
```

The draw flags of an object instance, used by the gun code to show and hide muzzle flashes and other parts.

Behavior:

- A view into an instance owned by a prop. The gun code only sets and clears bits.

### struct GunFlashInfo

```c
struct GunFlashInfo
```

The gun model prop of a hand, reduced to its object instance pointer.

Behavior:

- GunFlashChr.info points here. It is the prop created for the hand and deleted when the hand changes gun.

### struct GunFlashChr

```c
struct GunFlashChr
```

Pointer hazard: info is null or stale when the hand holds no model, so it MUST be checked or known valid before the muzzle flash is touched.

One hand of an armed character: the gun it holds, its loaded rounds, its model prop, the shot timer and the muzzle position.

Behavior:

- Embedded twice in GunChr (left and right). Kept up by gunChrUpdate, gunCreatePlayerGun and the reload code; read when the hand fires.

Note: Other views of the same record are GcuHand, HandCaseRec, CaseHand and NtgShot.

### struct GunSwitchPlayer

```c
struct GunSwitchPlayer
```

View of a player record that exposes the preference block used for automatic weapon switching.

Behavior:

- Reached through the character's prop; computer characters have none. The record is only read.

### struct GunSwitchProp

```c
struct GunSwitchProp
```

View of a character prop that leads to its player record.

Behavior:

- GunChr.prop is read through this type by the pickup rules; it does not own the player.

### struct GunChr

```c
struct GunChr
```

Weapon state of a character: selected combo, both hands, owned combos, reserve ammo and placed remote mines.

Behavior:

- A view of the 4624 byte character record owned by the character system. The gun code updates it on switching, firing, reloading and pickups.

Note: GunHand, GcuChr, FireActor and ChrShooter are other views of the same record.

### struct GunZoomPlayer

```c
struct GunZoomPlayer
```

View of a player record that receives the two field of view values of a gun.

Behavior:

- Written by gunSetPlayerZoom from the gun table.

### struct GunProp

```c
struct GunProp
```

View of a character prop as the gun code needs it: its object instance and its character record.

Behavior:

- Owned by the prop system. Reached through currentplayer and view records; used for the muzzle off and punch checks and to find the shooter.

### struct GunHand

```c
struct GunHand
```

Pointer hazard: gunIds is meaningful only when the pointer is a view record; type and x484 only when it is a character record.

A mixed view used by the hand and combo queries: the owner index, selected combo and hand lock of a character, or the hand pointer of a view record.

Behavior:

- The combo and hand tests receive a character record cast to this type. gunGetBulletType instead receives a 192 byte first person view record, as ob.c does.

### struct GunPlayer

```c
struct GunPlayer
```

View of one 1820 byte player record used to detect a punch in progress.

Behavior:

- Elements of the players array, owned by the player system and only read here.

### struct GunCurrentPlayer

```c
struct GunCurrentPlayer
```

The gun code's view of the current player: index, aim state, field of view, prop and the two first person view records.

Behavior:

- The type of the currentplayer global in gun.h. The player record is owned by the game; other views such as TickPlayer and CpgPlayer overlay it.

### struct GunChrEntry

```c
struct GunChrEntry
```

Entry of the chrinfo array seen only for the character's prop pointer.

Behavior:

- chrgunTick walks the computer characters after the players and passes this pointer to enemyGunUpdate.

### struct GunHandInfo

```c
struct GunHandInfo
```

The shot sounds of one fire mode inside a gun table entry.

Behavior:

- Overlays one 136 byte fire mode of guns, read by gunFireSfx and gunPreload.

### struct GunSoundInfo

```c
struct GunSoundInfo
```

View of a gun table entry giving the models to preload and the sounds of both fire modes.

Behavior:

- The guns table cast to this type; static data.

### struct ShotMode

```c
struct ShotMode
```

Parameters of one fire mode as used when a shot is made: bullet type, speed, spread, view kick, shake and rumble.

Behavior:

- Overlays GunInfo.modes[n] in the static gun table. FireMode, RemoteMode, EffectMode and PartsMode read the same bytes for other purposes.

### struct RemoteMode

```c
struct RemoteMode
```

Fire mode parameters read for shots by characters shown from another viewpoint: firing intervals, bullet speed and spread.

Behavior:

- Overlays GunInfo.modes[n] in the static gun table; used by gunRemoteFire.

### struct EffectMode

```c
struct EffectMode
```

Fire mode parameters copied into each new bullet: its type and damage figures.

Behavior:

- Overlays GunInfo.modes[n] in the static gun table; read by gunFire.

### struct GunMode

```c
struct GunMode
```

The 136 byte record of one fire mode, readable through the shot, remote or effect parameter views.

Behavior:

- Two per GunInfo entry: primary and secondary. Static table data.

### struct GunInfo

```c
struct GunInfo
```

One 400 byte entry of the gun table: ammo type, clip size, zoom values, two fire modes and shot timing.

Behavior:

- The static guns array, indexed by gun number. PartsInfo, GunSoundInfo, CpgInfo, ShotGun and GunCaseRec read the same entry.

### struct ComboPair

```c
struct ComboPair
```

One selectable weapon setup: its strength rank and the guns held in each hand.

Behavior:

- Entries of the static guncombos table, indexed by combo number; 0 is the empty hand. Field width is int in the US 1.1 build and short otherwise.

### struct AmmoInfo

```c
struct AmmoInfo
```

Per ammo type limit on carried rounds.

Behavior:

- Entries of the static ammoinfo table, indexed by ammo type.

### struct GcuProp

```c
struct GcuProp
```

View of a small prop the gun code creates and moves: hand held guns, ejected shells and bullet models.

Behavior:

- Created by propNew and freed with propDelete by whichever record holds the pointer.

### struct FuseSeg

```c
struct FuseSeg
```

Pointer hazard: Vertex indices from the gun table are not range checked against count.

The 80 byte vertex record that precedes a model's segment list: a vertex count and the vertex array.

Behavior:

- Found by stepping back from the first entry of the model data by the count stored there. Owned by the loaded model.

### struct FuseOb

```c
struct FuseOb
```

View of a gun model prop as the animation code needs it: instance data, position and rotation.

Behavior:

- Borrowed pointer to a prop created by the gun module; the first person gun of a view record or a hand held gun.

### struct ReloadState

```c
struct ReloadState
```

Pointer hazard: playerFireShots and gunUpdateParts read the same memory through other types, so offsets MUST stay aligned across these views.

First person view record of one hand, seen by the fire and reload code.

Behavior:

- The 192 byte record embedded in the player (ResetGun layout), viewed by gunPlayerFire, gunReload and updateShotgunReload. ShotState and PartsState overlay it too.

### struct HandCaseRec

```c
struct HandCaseRec
```

View of a hand record giving its gun prop and the two barrel points of casing ejection.

Behavior:

- A GunFlashChr cast to this type; fireCartridges writes the points and addCartridge reads them as CaseHand.

### struct CaseFireState

```c
struct CaseFireState
```

First person view record as casing ejection uses it: the gun prop, barrel points, kick offset and owner.

Behavior:

- The player's view record (ResetGun layout) cast to this type; passed on to addCartridge as CaseModelState.

### struct GunCaseRec

```c
struct GunCaseRec
```

View of a gun table entry giving the model vertices that mark the ejection port and direction.

Behavior:

- A guns entry cast to this type by playerFireShots and gunUpdateParts.

### struct ShotGun

```c
struct ShotGun
```

View of a gun table entry giving the model indices used for muzzle effects.

Behavior:

- A guns entry cast to this type by playerFireShots. Indices are -1 when the gun lacks the feature.

### struct ShotState

```c
struct ShotState
```

First person view record as a shot updates it: model offsets, recoil, shake, muzzle flash and shot count.

Behavior:

- The same 192 byte record as ReloadState, cast by playerFireShots. PartsState animates the values it sets.

### struct ShotVector

```c
struct ShotVector
```

A three float vector wrapped in a struct so it can be initialised and copied as one value.

Behavior:

- Local to playerFireShots, holding the shooter's movement for the muzzle sparks.

### struct FireMode

```c
struct FireMode
```

Ammo cost and view reaction of a fire mode as read when the trigger is pulled.

Behavior:

- Overlays GunInfo.modes[n] in the static gun table; used by gunPlayerFire.

### struct ChrShooter

```c
struct ChrShooter
```

Character record of a computer controlled shooter: its index, kind, target and aiming data.

Behavior:

- Reached through the shooting prop in gunChrFire. Owned by the character system; gunChrFire writes the aim vector.

### struct ChrShotModel

```c
struct ChrShotModel
```

Object instance of a character prop as aiming uses it: model data, part matrices and the bone index table.

Behavior:

- Owned by the prop's instance and only read.

### struct ChrShotProp

```c
struct ChrShotProp
```

Original bug: When deciding whether the shooter is within 2.5 units of the target, gunChrFire uses the X difference for all three axes, so Y and Z separation are ignored.

World prop as computer controlled firing sees it, either the shooter or its target.

Behavior:

- Owned by the prop system. gunChrFire reads it and may update the shooter's room.

### struct RemoteSegment

```c
struct RemoteSegment
```

Vertex record of a model used for remote shots, holding muzzle points.

Behavior:

- Found by stepping back from the model's first segment by its index value. Owned by the loaded model.

### struct RemoteModel

```c
struct RemoteModel
```

Object instance of a prop that fires a remote shot: segment data, part matrices and muzzle flash flags.

Behavior:

- Owned by the prop's instance; gunRemoteFire sets the flash bits.

### struct RemotePlayer

```c
struct RemotePlayer
```

View of a player controlling a turret, giving the aim basis and locked target.

Behavior:

- Reached from the turret state through its owner; only read.

### struct RemoteOwner

```c
struct RemoteOwner
```

Prop that controls a turret, reduced to its player pointer.

Behavior:

- Borrowed through RemoteState.owner.

### struct RemoteState

```c
struct RemoteState
```

Per turret firing state: owner, next barrel and flash pulses.

Behavior:

- Data block of a prop of type 425, read and updated by gunRemoteFire. Also reached, unused, for other remote shooters.

### struct RemoteProp

```c
struct RemoteProp
```

World prop firing a shot that is simulated for other viewpoints.

Behavior:

- Passed to gunRemoteFire by prop logic; owned by the prop system.

### struct NtgShot

```c
struct NtgShot
```

The part of a hand record that bullet creation reads: gun index and launch position.

Behavior:

- A GunFlashChr cast to this type by the fire functions; npcThrowGrenade builds one on the stack.

### struct NtgModel

```c
struct NtgModel
```

Bone index table of a thrower's model, reduced to the hand part.

Behavior:

- Reached through NtgOb.model; read by npcThrowGrenade.

### struct NtgOb

```c
struct NtgOb
```

Object instance of a grenade thrower: its part matrices and bone table.

Behavior:

- Owned by the thrower's prop and only read.

### struct NtgChr

```c
struct NtgChr
```

First word of a thrower's character record, its character index.

Behavior:

- Read by npcThrowGrenade to credit the grenade.

### struct NtgProp

```c
struct NtgProp
```

Shooter or thrower prop as bullet creation reads it.

Behavior:

- Owned by the prop system. FireEffect.owner keeps a borrowed pointer to it for the life of the bullet.

### struct FireEffect

```c
struct FireEffect
```

Bullet record as gunFire initialises it: visuals, motion, damage figures, model props, particles and ownership.

Behavior:

- A slot of the bullet pool returned by bulletNew, simulated and freed by bullet.c, which declares it as Bullet. Its props and particle handles are released there.

Note: Several names differ from Bullet at the same offset, for example source is ownerKind, active is first and targetSlot is the sound handle.

### struct FireActor

```c
struct FireActor
```

Character record of a shooter as bullet creation updates it: last shot data and placed mines.

Behavior:

- NtgProp.chr cast to this type by gunFire. The record is owned by the character system.

### struct FireState

```c
struct FireState
```

View record of a local shot as bullet creation reads it: launch position and hold time.

Behavior:

- The player's view record passed to gunFire by address; only meaningful when the source is 1.

### struct ResetGunSub

```c
struct ResetGunSub
```

First person gun prop as the view reset touches it: its instance and rotation.

Behavior:

- Created by gunCreatePlayerGun through gunNew and held in ResetGun.sub; deleted when the gun is put away.

### struct ResetGun

```c
struct ResetGun
```

First person view record of one hand: state machine, model prop, animation offsets and reload and fire bookkeeping.

Behavior:

- Two are embedded in each player record. gunUpdate (assembly) drives the state; resetPlayerGun clears it. ReloadState, ShotState and PartsState describe the same 192 bytes with truer types.

Note: Many member names and int types here do not match use; several words hold floats or pointers.

### struct ResetGunOwner

```c
struct ResetGunOwner
```

Hand record seen only for its shot timer during a view reset.

Behavior:

- A hand cast to this type by resetPlayerGun.

### struct PartsState

```c
struct PartsState
```

First person view record as the part animation integrates it: offsets, recoil, spin, shake, kick angles and rumble.

Behavior:

- The same record as ResetGun and ShotState, updated each frame by gunUpdateParts.

### struct PartsMode

```c
struct PartsMode
```

Damping and kick animation constants of one fire mode.

Behavior:

- Overlays GunInfo.modes[n] in the static gun table; read by gunUpdateParts.

### struct PartsInfo

```c
struct PartsInfo
```

View of a gun table entry giving the animation constants, the animated parts and the shot timing.

Behavior:

- The guns table cast to this type by gunUpdateParts. Indices are -1 when a part is absent.

### struct FuseGun

```c
struct FuseGun
```

View record reduced to the first person gun prop, for placing fuse sparks.

Behavior:

- Passed to updateFuse by the grenade states of gunUpdate.

### struct FusePlayer

```c
struct FusePlayer
```

View of the current player giving its index and view matrix.

Behavior:

- The currentplayer record cast to this type by updateFuse.

### struct GcuHand

```c
struct GcuHand
```

Hand record as model setup uses it: gun index, clips and hand held prop.

Behavior:

- The same memory as GunFlashChr. gunChrUpdate and gunCreatePlayerGun delete and recreate the prop when the gun changes.

### struct GcuSub

```c
struct GcuSub
```

Attachment points of a character model for the two hands.

Behavior:

- Reached through the owner's object instance.

### struct GcuObj

```c
struct GcuObj
```

Object instance of a character, reduced to its attachment table.

Behavior:

- Passed to propSetAttached when a gun prop is fixed to a hand.

### struct GcuPos

```c
struct GcuPos
```

Character prop reduced to its position.

Behavior:

- Borrowed through GcuChr.prop and copied into new gun props.

### struct GcuChr

```c
struct GcuChr
```

Character record as model setup uses it: selected combo, both hands and the world prop.

Behavior:

- A view of the same record as GunChr.

### struct GcuOwner

```c
struct GcuOwner
```

Character prop that carries gun models.

Behavior:

- Passed to gunChrUpdate and read through CpgPlayer.prop; owned by the prop system.

### struct GcuGun

```c
struct GcuGun
```

Gun table entry reduced to its model numbers, with the 400 byte stride.

Behavior:

- The guns table cast to this type by gunChrUpdate.

### struct CpgOb

```c
struct CpgOb
```

First person gun prop as it is set up after creation.

Behavior:

- Returned by gunNew in gunCreatePlayerGun and stored in the view record.

### struct CpgPlayer

```c
struct CpgPlayer
```

Current player view used to create a first person gun and set the field of view.

Behavior:

- The currentplayer record cast to this type by gunCreatePlayerGun.

### struct CpgInfo

```c
struct CpgInfo
```

Gun table entry as gun creation reads it: both model numbers and the zoom values.

Behavior:

- A guns entry cast to this type by gunCreatePlayerGun.

### struct TickPlayer

```c
struct TickPlayer
```

Current player view used by gunTick for weapon switching, walk bob and the two view records.

Behavior:

- The currentplayer record cast to this type each frame; owned by the player system.

## Functions

None.

---

## Related

- Uses: none
- Used By: [gun](../src/gun/gun.md)
- Related Blobs: none
