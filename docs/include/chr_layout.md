<!-- cakeunbake:generated, do not edit by hand -->

[Prev](chr.md) | [Up](../Home.md) | [Next](credits_layout.md)

# chr_layout

Source: `include/chr_layout.h`

## Data

### struct LevelPad

```c
struct LevelPad
```

Level pad: a spawn or navigation position with its facing and hall.

Behavior:

- Elements of the level pad array loaded with the level; the character and player code only read it.

### struct FpModel

```c
struct FpModel
```

Model header view giving the part count used to locate the part table.

Behavior:

- The part table lies numparts * 80 bytes before the header; the character code only reads it.

### struct ChrInstance

```c
struct ChrInstance
```

A character's object instance: model, part matrices, lighting state, skeleton, animation slots and draw data.

Behavior:

- Owned by the character's prop (Prop.ob) and laid out as ObInst, declaring the matrices as a plain array. The bounds and hit test code reads the model and matrices, chrNew sets mask bits, and respawn resets the positions and root movement of slot a.

### struct ChrHitShape

```c
struct ChrHitShape
```

Hit volume of one model part, a sphere or a cylinder stored in the space of one bone.

Behavior:

- initialiseChrBoundingBoxData writes one per part into the character record; chrLineTestChr and chrSwipeTestChr transform it by the bone matrix and test it.

Note: bone, radiusSq and the points are filled only for parts that have geometry.

### struct GunHandState

```c
struct GunHandState
```

Pointer hazard: prop is null or stale when the hand holds no model, so it MUST be checked or known valid before the muzzle flash is touched.

One hand of an armed character: gun, loaded rounds, model prop, shot timer, muzzle and casing points.

Behavior:

- Embedded twice in CnChr, left hand first. Kept up by gunChrUpdate, gunCreatePlayerGun and the reload code and read when the hand fires. chrClearGuns drops the held prop and playerClearGuns empties the loaded ammunition. npcThrowGrenade builds a partial one on the stack.

### struct CnChr

```c
struct CnChr
```

The 4624-byte character record shared by players and computer characters.

Behavior:

- chrReset allocates the chrinfo array (4 records in level 102, otherwise 108) and chrRestart zeroes it. chrNew fills a slot and links it to its prop; chrRespawn resets its transient state. The player module reaches it through the player's prop.

### struct ChrDef

```c
struct ChrDef
```

One entry of the chrs table describing a character type: name, sounds, models, body sizes and scale.

Behavior:

- Static data indexed by character type. chrNew, chrPreload and chrGetScale read it, and playerRestart copies the body sizes to the player. The front end views the same entries as FrontMpgChrDef.

### struct ModelVerts

```c
struct ModelVerts
```

Vertex data of one geometry set of a model part, as used by the bone fitting, bounds and hit test code.

Behavior:

- Embedded in ModelPart; the arrays belong to the loaded model and are read only.

### struct ModelPart

```c
struct ModelPart
```

80-byte model part record with its geometry, as read by the bounds code and the character hit tests.

Behavior:

- The records precede the model header in loaded model data and are read only. ob.c views the same record as ObPart.

## Functions

None.

---

## Related

- Uses: [anim_layout](anim_layout.md), [prop_layout](prop_layout.md)
- Used By: [include/chr](chr.md), [front_mpg_layout](front_mpg_layout.md), [game_layout](game_layout.md), [ingame_layout](ingame_layout.md), [player_layout](player_layout.md), [include/prop](prop.md), [specialfx_layout](specialfx_layout.md), [stats_layout](stats_layout.md), [anim](../src/anim/anim.md), [src/chr/chr](../src/chr/chr.md), [src/enemy/enemy](../src/enemy/enemy.md), [src/hud/hud](../src/hud/hud.md), [lv](../src/lv/lv.md), [.unpin_us_2_0_0_q547091904_prop](../src/prop/.unpin_us_2_0_0_q547091904_prop.md), [.unpin_us_2_0_0_q581263105_prop](../src/prop/.unpin_us_2_0_0_q581263105_prop.md), [.unpin_us_2_0_0_q709438002_prop](../src/prop/.unpin_us_2_0_0_q709438002_prop.md), [.unpin_us_2_0_0_q907171455_prop](../src/prop/.unpin_us_2_0_0_q907171455_prop.md), [car](../src/prop/car.md), [src/prop/prop](../src/prop/prop.md), [special](../src/prop/special.md)
- Related Blobs: none
