<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../em/image.md) | [Up](../../Home.md) | [Next](../file/file.md)

# enemy

Source: `src/enemy/enemy.c`

## Data

### struct EnemyBase

```c
struct EnemyBase
```

No docblock yet.

### struct EnemySpawn

```c
struct EnemySpawn
```

No docblock yet.

### struct ResetChr

```c
struct ResetChr
```

No docblock yet.

### struct EpGameParms

```c
struct EpGameParms
```

No docblock yet.

## Functions

### enemyRestart

```c
void enemyRestart(void);
```

Resets all enemy bookkeeping for a level restart. It clears the trigger pads, pickup spawn tables, bases, escorts, explosion data and team flags, resets each character's AI fields and the spawn points of the level setup, and sets the phase and attack timers to their idle values.

Note: Quirk: the active character count is 0 on levels 6 and 101 to 104 and comes from the game parameters otherwise.

### enemyReset

```c
void enemyReset(void);
```

Resets the enemy module, the same as a restart.

### enemyPreload

```c
void enemyPreload(void);
```

Preloads the character models the level will spawn. Story mode loads the eleven setup characters. Other modes load each character listed in the game parameters, and level 25 always loads model 79.

### enemySetup

```c
void enemySetup(void);
```

Spawns the level characters and runs the per level setup. Story mode builds the characters from the level setup list. Other modes spawn them from the game parameters, pick their teams, set their idle animations and add team marker props when requested.

Note: It also sets up escorts, doors and phases for the mode.
Note: Quirk: the character constructor takes coordinates in float registers, so it is reached through an asm name alias.

### aiTickBefore

```c
void aiTickBefore(void);
```

Runs the AI work done before the characters tick. It runs the current level event handler, updates pad positions and camping detection, then checks one sleeping character per four frames and one active character per frame for a line of sight to its target.

Note: Quirk: the line test mask is 112 for sleep and player checks and 48 for ordinary targets.

### enemyTick

```c
void enemyTick(Enemy *e);
```

Runs one frame of a character. It advances the character timers by the frame time, applies the animation flag rules and then calls the handler for the current state.

Parameters:

- `e`: Character to update.

Note: Quirk: the frame rate is 50 on EU and 60 elsewhere. A dead state name is written when the state is 0.

---

## Related

- Uses: [enemy_layout](../../include/enemy_layout.md)
- Used By: none
- Related Blobs: none
