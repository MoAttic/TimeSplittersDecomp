<!-- cakeunbake:generated, do not edit by hand -->

[Prev](em_layout.md) | [Up](../Home.md) | [Next](fflush_layout.md)

# enemy_layout

Source: `include/enemy_layout.h`

## Data

### struct EnemyDropData

```c
struct EnemyDropData
```

Game record of a bag drop-off prop, exposing the team that owns it.

Behavior:

- Reached through EnemyDropProp. The enemy code compares team to find its own drop point and reads other words of the record by raw offset (36 is its pad).

### struct EnemyDropProp

```c
struct EnemyDropProp
```

View of a drop-off or bag prop that exposes its game record.

Behavior:

- Cast from the prop pointers in dropspawn and bagspawn and from a character's held bag. The prop system owns the prop and its record.

### struct EnemyProp

```c
struct EnemyProp
```

View of a prop's flag word as the enemy code updates it.

Behavior:

- Points at props owned by the prop system: a character's body and the items in its hands.

### struct EnemyGroup

```c
struct EnemyGroup
```

View of the spawn point that created a character, exposing its live count.

Behavior:

- The spawn handler stores the SpawnPoint in the character's group pointer. enemyDeleteNPC decrements the count and clears the pointer.

### struct EnemyChr

```c
struct EnemyChr
```

Pointer hazard: target is an int that holds a prop address. Only the first 30 bytes of stateName are a string; later words of its 52 bytes are separate fields used by raw offset.

Per-character AI and combat record, 4624 bytes, for both players and computer characters.

Behavior:

- chrinfo is an array of these indexed by character number, players first. Character creation and respawn fill it, and enemyTick drives the state machine from behavior. The enemy code reads many words inside the padding arrays by raw offset. Prop pointers in it are owned by the prop system.

Note: enemyTick passes this record to enemyCheckSpawnfx cast as an Enemy, so the spawnfx access there lands at offset 4516 of this record.

### struct EnemyInstance

```c
struct EnemyInstance
```

View of a model instance that exposes its animation rig.

Behavior:

- Reached from the prop word at offset 32 in one attack step, to pick between two animations. The instance is owned by the object system.

### struct EnemyPlayer

```c
struct EnemyPlayer
```

Original bug: camptimer is only ever set to 0 (playerCampingDetection and player respawn) and nothing adds time to it, so every test for a timer above 4 fails and camping is never detected.

Player record as used by the AI: position, prop, camping state and visible rooms.

Behavior:

- players points at the game's player array. The AI reads it every frame and updates only the camping position and timer.

### struct EnemyPad

```c
struct EnemyPad
```

Navigation pad record of the loaded level as the AI reads it.

Behavior:

- levelpads is allocated and filled by the pad module; the enemy code only reads it. The record is 28 bytes.

Note: The member named hall is at offset 10, which the pad module calls room. The hall number at offset 8 is what NPad exposes.

### struct Enemy

```c
struct Enemy
```

Pointer hazard: The word at chr points to a character record only for class 8 props; other classes attach their own record there.

View of a prop as the AI handles it, both for character bodies and for the objects they target.

Behavior:

- chr holds the computer characters' props. Props are created and freed by the prop and character code. Much of the padding is read by raw offset.

### struct SpawnPoint

```c
struct SpawnPoint
```

Original bug: enemyCreateNPC returns -1 when no character slot is free, but the handler tests only for non-zero, so it then writes chrinfo[-1].group and counts a character that does not exist.

Script-driven spawner entry of a level setup, with its limits and run-time counters.

Behavior:

- Part of the level setup data. enemyRestart clears the run-time counters and the started bit, and the default spawn handler creates characters from it.

### struct PatrolInfo

```c
struct PatrolInfo
```

Level setup record of one scripted patrol-mode character.

Behavior:

- Element of SpawnSetup chars, read at level setup and when such a character respawns. Level data owns it.

### struct PatrolPath

```c
struct PatrolPath
```

One patrol route: a list of pads walked in order.

Behavior:

- Element of SpawnSetup paths, part of the level data. The character's position in the list is kept in its own record.

### struct SpawnSetup

```c
struct SpawnSetup
```

AI portion of a level setup: scripted characters, patrol paths, event handlers and spawn points.

Behavior:

- Returned by lvGetLevelSetup and held in setup. The level data owns it and all its arrays.

### struct EnemyBase

```c
struct EnemyBase
```

Original bug: enemyAddToPropList stores before checking the limit, so an eleventh base is written past the end of the array.

A last-stand base that enemies attack: its nearest pad and its prop.

Behavior:

- bases holds up to 10, appended by enemyAddToPropList as type 201 and 202 props are registered.

### struct EnemySpawn

```c
struct EnemySpawn
```

Original bug: The add functions store before checking the limit, so one entry beyond capacity is written past the end of the array.

A registered level pickup or drop point: its pad and its prop.

Behavior:

- The bagspawn, dropspawn, healthspawn and weaponspawn arrays are filled by the enemyAddTo*List functions while the level places props, with capacities 6, 20, 25 and 35.

### struct ResetChr

```c
struct ResetChr
```

View of the last reset word of a character record.

Behavior:

- enemyRestart casts each chrinfo entry to set the word, which spawn-effect code later reads and clears.

### struct EpGameParms

```c
struct EpGameParms
```

View of the game parameters exposing the bot count, character choices and game type.

Behavior:

- Cast from curgameparms during preload and setup; read only.

### struct EnemyVec

```c
struct EnemyVec
```

Three-component float vector used for directions and movement steps.

Behavior:

- Used for animation movement deltas and as the rotated forward and side vectors of facing tests. Value type.

### struct LinePlayer

```c
struct LinePlayer
```

View of the current player that exposes its view matrix for debug line drawing.

Behavior:

- Reached through currentplayer by drawLine; nothing is drawn when the pointer is null. Raw offset 132 of the same record supplies the movement radius.

### struct DieGun

```c
struct DieGun
```

View of one 400-byte gun definition with the fields the AI needs.

Behavior:

- guns is indexed by gun type. The gun module owns the table; the AI only reads it.

### struct NavRoute

```c
struct NavRoute
```

Route request and result for pad-to-pad navigation, as a pair of link stacks.

Behavior:

- enemyPreCalcEnemyRoutes builds one on the stack; findNextPad is also given the address of a character's curpad, which has this layout. The route is computed only when both counts are 0.

### struct NLink

```c
struct NLink
```

A 20-byte link between two navigation pads.

Behavior:

- levellinks is allocated and built by the pad module; findNextPad only reads the endpoints.

### struct NPad

```c
struct NPad
```

View of a navigation pad that exposes its hall number.

Behavior:

- findNextPad casts levelpads to it to decide whether a route must cross halls. 28 bytes, matching the pad record.

### struct ReactParms

```c
struct ReactParms
```

View of the game parameters that exposes the difficulty of each character.

Behavior:

- Cast from curgameparms and indexed by character number to choose reaction delays and burst length; read only.

### struct AttackRange

```c
struct AttackRange
```

Engagement distances and burst length of one gun type.

Behavior:

- firerange is a static table of 30 entries indexed by gun type and only read.

### struct EnemyTarget

```c
struct EnemyTarget
```

View of a targeted prop: its class and attached record.

Behavior:

- Cast from a character's target to decide which pad to walk to and when to drop the target. The prop system owns it.

### struct PadExtra

```c
struct PadExtra
```

Per-pad list of the preferred weapon pickups for bots standing there.

Behavior:

- levelpadsextra is allocated by the pad module; enemyPreCalcEnemyRoutes fills one 28-byte record per pad and selectWeaponPad reads it.

### struct LineTag

```c
struct LineTag
```

DMA source-chain tag written by the debug line renderer.

Behavior:

- drawLine writes at gfxtag and advances it. The referenced packet comes from memdbAlloc.

### struct StandAttack

```c
struct StandAttack
```

One batch of attackers inside a last-stand phase.

Behavior:

- Static level tables read by the last-stand handler; never written.

### struct StandPhase

```c
struct StandPhase
```

One wave of a last-stand level: its opening delay, batches, repeat count and par time.

Behavior:

- The phase tables are static data chosen per level at setup and indexed by curphase.

### struct StandSnipers

```c
struct StandSnipers
```

Sniper spawning settings of a last-stand level.

Behavior:

- Static per-level record pointed to by snipergrp; the handler creates one sniper at random intervals.

### struct StandNPC

```c
struct StandNPC
```

Pointer hazard: The sniper path indexes the gun combo list with item without the -1 check that the wave path makes.

Level setup entry describing one character that the last-stand handler may spawn.

Behavior:

- lvGetRandomLastStandNPC returns one from the level data for a spawn group. The handler only reads it.

## Functions

None.

---

## Related

- Uses: none
- Used By: [anim_layout](anim_layout.md), [hud_layout](hud_layout.md), [lvsetup_layout](lvsetup_layout.md), [enemy](../src/enemy/enemy.md), [lv](../src/lv/lv.md)
- Related Blobs: none
