<!-- cakeunbake:generated, do not edit by hand -->

[Prev](particle_layout.md) | [Up](../Home.md) | [Next](preload_layout.md)

# player_layout

Source: `include/player_layout.h`

## Data

### struct PlayerChallengeSetup

```c
struct PlayerChallengeSetup
```

View of the active challenge definition exposing the character, start pad and start gun it forces on players.

Behavior:

- Returned by challengeGetSetup and owned by the challenge tables; the player code only reads it when match flag 0x20 is set.

### struct PlayerStartGunChr

```c
struct PlayerStartGunChr
```

View of a character record exposing the selected gun combo and the owned combo slots set at spawn.

Behavior:

- Reached from the player's prop. playerSetStartGun marks the start combo as owned, selects it and fills its ammunition.

### struct PlayerStartGunProp

```c
struct PlayerStartGunProp
```

Player prop seen by the start gun code, which only needs its character record.

Behavior:

- Borrowed through the player record while a spawn is being set up.

### struct PlayerStartGun

```c
struct PlayerStartGun
```

Player record view through which playerSetStartGun finds the player's prop.

Behavior:

- Cast from the player pointer at the end of playerSetStartPos.

### struct PlayerSignon

```c
struct PlayerSignon
```

View of one sign on profile entry in signonarray, used to read the player's chosen character.

Behavior:

- Entries belong to the sign on module. The player code reads them at preload and restart, and stores a pointer to the entry in the character record.

Invariants:

- The size is 2936 bytes, the signonarray stride.

### struct StartChr

```c
struct StartChr
```

View of a character record with the pad it stands nearest and its spawn effect, as used when a player is placed.

Behavior:

- Reached from the player's prop. playerSetStartPos updates the pad, frees any previous spawn effect and creates a new one outside story mode.

### struct StartProp

```c
struct StartProp
```

View of a player prop with the position, heading and previous position that placement resets.

Behavior:

- playerSetStartPos copies the player's new position and heading into it so the prop does not interpolate from the old place.

### struct StartPlayer

```c
struct StartPlayer
```

Pointer hazard: On builds other than US 1.1 the words from byte 1792 hold the hit effect values here but the death camera state in ViewPlayer.

View of a player record with everything playerSetStartPos resets when a player is put on a start pad.

Behavior:

- Overlays one 1820 byte entry of players. Position, view angles, room tracking and camera are all reinitialised; the record itself is owned by the player module.

Note: Several names differ from their meaning: radius holds the body height, height the current eye height and limit the collision radius.

### struct PscControls

```c
struct PscControls
```

A player's complete button mapping as one copyable block.

Behavior:

- Embedded in the profile settings (PscConfig) and in the player record (PscPlayer). playerSetControls fills the live copy from a preset or from the profile.

### struct PscConfig

```c
struct PscConfig
```

Control settings at the start of a player's profile settings block: preset number, option bits and custom mapping.

Behavior:

- player prefs points at the block inside the sign on entry, or at the static demoplayer_prefs in a demo; the block is larger than this view and is read further through int indices.

### struct PscPlayer

```c
struct PscPlayer
```

Player record view holding the profile settings pointer and the live button mapping.

Behavior:

- playerSetControls reads cfg and writes controls. The pointed settings are borrowed from the sign on module.

### struct PlayerPos

```c
struct PlayerPos
```

View of a player record used when allocating the players and after forcibly repositioning them.

Behavior:

- playerReset allocates a 1296 byte buffer per player through it; playerDirtyPosReset places every player again and resets the movement frame steps.

Invariants:

- The size is 1820 bytes, the players stride.

### struct RestartPlayer

```c
struct RestartPlayer
```

Full layout of a player record as playerRestart initialises it for a level start.

Behavior:

- players holds one per local player, allocated by playerReset with memAlloc and reinitialised in place by playerRestart. prefs, prop and sky are borrowed pointers; targets was allocated once by playerReset.

Invariants:

- The size is 1820 bytes, enforced by the sizeCheck typedef.

Note: Most fields are declared in comma groups; each F line covers its whole group. Other views of the same record use different names for the same bytes.

### struct RestartProp

```c
struct RestartProp
```

View of a prop as created for a player at restart: ids, flags, model instance, position and links to character and player.

Behavior:

- Returned by chrNew and propNew and owned by the prop system. playerRestart sets the back link to the player and, in team games, creates a marker prop above it.

### struct RestartDef

```c
struct RestartDef
```

View of a character definition exposing the body sizes and speed copied to a player at restart.

Behavior:

- Elements of the static chrs table indexed by character model number; read only.

### struct PlayerClearChr

```c
struct PlayerClearChr
```

View of a character record with the selected combo and the loaded ammunition of both hands, cleared when a player's guns are removed.

Behavior:

- Reached from the player's prop by playerClearGuns.

### struct PlayerClearProp

```c
struct PlayerClearProp
```

Player prop seen by playerClearGuns, used to reach the character record.

Behavior:

- Borrowed through the player record.

### struct PlayerClear

```c
struct PlayerClear
```

View of a player record with the gun props and gun state of both hands.

Behavior:

- playerClearGuns deletes every non null prop with propDelete and nulls the pointer; the player owns these gun props while they are set.

Invariants:

- The attached props of a hand are only deleted when that hand's gun prop is non null.

### struct PrChrDef

```c
struct PrChrDef
```

Character definition view used by respawn to restore the eye drop of the character.

Behavior:

- Read from the chrs table; its stride and field offset differ between US 1.1 and the other builds.

### struct PrOb

```c
struct PrOb
```

View of a model instance with the two positions and velocity that respawn resets.

Behavior:

- Belongs to the player's prop; playerRespawn moves both positions to the new feet position and stops the motion.

### struct PrProp

```c
struct PrProp
```

View of a player prop with the flags, model instance and height touched by respawn.

Behavior:

- Borrowed through the player record.

Note: playerRespawn also reads the character pointer at byte 352 of this prop through a word index.

### struct PrChr

```c
struct PrChr
```

View of a character record with the definition number and a timer that respawn resets.

Behavior:

- Obtained from the respawning player's prop.

### struct PrTarget

```c
struct PrTarget
```

Auto aim record of one character, seen by respawn which only drops its visibility.

Behavior:

- Elements of the player's target buffer; the stride matches AaTarget.

### struct PrPlayer

```c
struct PrPlayer
```

View of a player record with the values playerRespawn restores after a death.

Behavior:

- Applied to currentplayer only; the record is owned by the player module.

### struct PrHud

```c
struct PrHud
```

HUD entry view with the damage flash and message timer that respawn clears.

Behavior:

- Overlays one entry of hudparms, indexed by player number.

Note: hitFlash does not hold the flash: byte 268 is the damage flash and byte 272 is PlayerHud messageTimer.

### struct PlayerDieChr

```c
struct PlayerDieChr
```

View of a character record with the identity, killer and death bookkeeping used when a player dies.

Behavior:

- Reached from the player's prop. The killer prop and spawn effect are referenced, the effect being freed and nulled on death.

### struct PlayerDieProp

```c
struct PlayerDieProp
```

View of a prop taking part in a player death, either the victim or whatever killed it.

Behavior:

- Borrowed from the prop system.

### struct PlayerDie

```c
struct PlayerDie
```

Player record view driven by playerDie and playerOnGroundDie.

Behavior:

- The player record is passed in by the damage code; nothing is owned.

### struct PlayerHud

```c
struct PlayerHud
```

One player's HUD entry holding the on screen message and how long it remains.

Behavior:

- hudparms is indexed by player number; playerMessage copies the text in, so the caller's string need not persist.

Invariants:

- message is terminated within its 256 bytes after playerMessage.

### struct AaModel

```c
struct AaModel
```

View of a model definition giving the joint that auto aim targets.

Behavior:

- Static model data reached from a character's prop instance; read only.

### struct AaObj

```c
struct AaObj
```

View of a model instance with its joint matrices and model, used to locate the aim point.

Behavior:

- Owned by the target character's prop.

### struct AaPChr

```c
struct AaPChr
```

Character record of an aiming player's prop, seen only for its team.

Behavior:

- Borrowed from the character system.

### struct AaProp

```c
struct AaProp
```

View of a prop as auto aim and the death camera need it: flags, instance, position, heading and character.

Behavior:

- Borrowed from the prop system for player and character props.

### struct AaTarget

```c
struct AaTarget
```

Auto aim result for one character as seen by one player.

Behavior:

- Elements of a player's target buffer (108 entries, one per character), rewritten one pair at a time by playerAutoAimTick.

### struct AaPlayer

```c
struct AaPlayer
```

View of a player record as the auto aim test uses it: eye position, view direction, room and result buffer.

Behavior:

- The global players pointer is typed with this view; entries are allocated by playerReset.

Invariants:

- The size is 1820 bytes, so players can be indexed directly.

### struct AaChr

```c
struct AaChr
```

View of a character record with the fields auto aim tests and updates.

Behavior:

- chrinfo entries, one per player and active character; owned by the character system.

Invariants:

- The size is 4624 bytes.

### struct AaHit

```c
struct AaHit
```

Head of a line test hit, read to tell what blocked the auto aim ray.

Behavior:

- Returned by bgLineTest; only valid for immediate inspection.

### struct AaCur

```c
struct AaCur
```

Current player view used to check whether that player is dead during auto aim.

Behavior:

- Overlays currentplayer.

### struct ViewChr

```c
struct ViewChr
```

View of a character record used by the death camera to choose something to look at.

Behavior:

- chrinfo entries, read only.

Invariants:

- The size is 4624 bytes.

### struct ViewActor

```c
struct ViewActor
```

Character record of the dead player, seen for the prop the death camera follows.

Behavior:

- Reached from the dead player's prop; the camera may replace the followed prop with a better one.

### struct ViewPlayer

```c
struct ViewPlayer
```

Pointer hazard: The bytes from 1792 are shared with other views, including hit effect fields reset on placement.

View of a player record as the death camera drives it: eye drop, position, view direction and scan state.

Behavior:

- playerDeathView applies it to currentplayer each tick while the player is dead. On US 1.1 the words after timer are a goal direction and the camera direction instead of the scan fields.

### struct TestProp

```c
struct TestProp
```

View of a player prop's animation heading words, used by the testanims debug routine and animation calls.

Behavior:

- Borrowed prop; no caller of testanims exists in the sources.

### struct TestPlayer

```c
struct TestPlayer
```

Player record view used by the testanims debug routine to step through animations.

Behavior:

- Overlays currentplayer; no caller of testanims exists in the sources.

### struct ChrMotion

```c
struct ChrMotion
```

View of a character record with the values the movement animation selector blends and reads.

Behavior:

- Reached from the player's prop inside playerselectanim.

### struct PropMotion

```c
struct PropMotion
```

View of a player prop with the animation instance and the headings the animation selector sets.

Behavior:

- Borrowed through the player record.

### struct AnimPlayer

```c
struct AnimPlayer
```

Player record view from which playerselectanim picks the movement animation.

Behavior:

- Overlays currentplayer while the player tick runs.

### struct DbgChr

```c
struct DbgChr
```

Prop flags view used by the debug hit test to toggle one flag.

Behavior:

- Borrowed player prop.

### struct DbgPlayer

```c
struct DbgPlayer
```

Pointer hazard: tx, ty, tz and target lie past the 1820 byte record, in the second player's entry. With one local player they are outside the allocation.

View spanning the first two player records, used by the debugtesthits routine to test a shot from player 0 to player 1.

Behavior:

- Overlays the start of players; no caller of debugtesthits exists in the sources.

### struct PlayerWin

```c
struct PlayerWin
```

Start of a player record: player number and screen rectangle.

Behavior:

- playerSetWindow fills the rectangle for split screen from the number of local players; playerMessage uses only the number.

### struct StartRef

```c
struct StartRef
```

One story mode start position entry: creation filter and pad number.

Behavior:

- Part of the static level setup; read while choosing a player's start pad.

### struct StartLevel

```c
struct StartLevel
```

View of a level setup exposing its list of player start references.

Behavior:

- Returned by lvGetLevelSetup; read only.

### struct StartPad

```c
struct StartPad
```

Level pad as a player start: position and heading.

Behavior:

- Elements of the level pad array loaded with the level; read only.

### struct RestartParms

```c
struct RestartParms
```

Byte level view of the match setup used to assign characters and teams at restart.

Behavior:

- Cast from curgameparms; read only.

### struct RestartHud

```c
struct RestartHud
```

View of a HUD entry used to zero the damage flash and message timer at restart.

Behavior:

- Overlays one hudparms entry per player.

## Functions

None.

---

## Related

- Uses: none
- Used By: [gun_layout](gun_layout.md), [player](../src/player/player.md)
- Related Blobs: none
