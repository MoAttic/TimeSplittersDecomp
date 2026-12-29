<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../pad/pad.md) | [Up](../../Home.md) | [Next](../prop/.unpin_us_2_0_0_q547091904_prop.md)

# player

Source: `src/player/player.c`

## Data

### struct TickFloor

```c
struct TickFloor
```

A floor triangle as the player tick reads it: its flags and three corners.

## Functions

### playerprintpos

```c
void playerprintpos(void);
```

Stub for a debug printout of player positions.

Behavior:

- Does nothing.

Note: The demo replay code calls it with a player index that this definition does not take.

### playerSetWindow

```c
void playerSetWindow(PlayerWin *w);
```

Lays out a player's screen rectangle for the number of local players.

Behavior:

- One player gets the full screen, two split top and bottom, three or four get quarters. Writes x1, y1, x2 and y2. Other counts change nothing.

Parameters:

- `w`: Window record. Its index picks the half or quarter.

Note: Quirk: the full height is 255 on EU and 223 on the other versions.

### playerSetStartGun

```c
void playerSetStartGun(PlayerRecord *p);
```

Arms a player with the starting weapon set of the game, if it defines one.

Behavior:

- Takes the challenge start gun (game flag 0x20) or the first level gun combo, at least 1 (flag 0x200). For a combo of 1 to 32 marks it owned, selects it and calls gunSetAmmoToMax. Otherwise does nothing.

Parameters:

- `p`: Player with its prop and character record set.

### playerSetStartPos

```c
void playerSetStartPos(void *player);
```

Places a player at a spawn point and rebuilds the position, view and room state that depend on it.

Behavior:

- Picks a pad (setup list in mode 7, challenge pad with flag 32, else random), writes player and prop positions, finds the nearest pad and room, restarts the spawn effect outside mode 7 and calls playerSetStartGun.

Parameters:

- `player`: Player record with a prop and character.

Note: Players beyond numpads are lined up along x at the origin. Level 6 forces z to 4. Levels 101, 102, 104 and 105 use room 0. Builds without VERSION_US_1_1 also reset the death camera scan state.

### playerPreload

```c
void playerPreload(void);
```

Queues the assets the local players need before the level starts.

Behavior:

- Preloads the sky prop if any, a character type for each local player (0 with game flag 0x2000, the challenge choice with 0x20, else the sign-on choice) and props 427 to 430.

### playerSetControls

```c
void playerSetControls(PscPlayer *p);
```

Applies a player's chosen button layout.

Behavior:

- Preset 0 copies the mapping saved in the config. Presets 1, 2 and 3 write fixed layouts. A null config uses preset 2. Other presets change nothing.

Parameters:

- `p`: Player to set up. Writes p->controls.

### playerRestart

```c
void playerRestart(void);
```

Pointer hazard: players and each player's 108 entry target buffer MUST already be allocated by playerReset.

Rebuilds every local player from scratch for a level start or restart.

Behavior:

- Sets window, prefs, controls, character, sky prop, team, marker prop, guns, view and movement state per player, sets the camera mode, points currentplayer at the first player and restarts auto aim. Levels 101 to 105 create no character.

Note: Team by game mode: 6 and 7 give team 1, modes 2, 4 and 5 the configured team, modes 1 and 3 the configured team only when teams are on. Each player's team marker is hidden from their own view.

### playerReset

```c
void playerReset(void);
```

Allocates the player array for a new level and initialises the players.

Behavior:

- Allocates lvnumplayers records of 1820 bytes into players and a 1296 byte auto aim target buffer for each, then calls playerRestart.

### playerClearGuns

```c
void playerClearGuns(PlayerRecord *p);
```

Takes away the guns a player holds in both hands.

Behavior:

- Deletes each hand's gun prop with its two sub props (only when the gun prop exists), zeroes both hand states, the selected combo and both clip arrays.

Parameters:

- `p`: Player whose guns are removed. Its prop and character record MUST be set.

### playerDirtyPosReset

```c
void playerDirtyPosReset(void);
```

Sends every local player back to a start position.

Behavior:

- Calls playerSetStartPos for each player, then sets its frameStep and prevFrameStep fields to 1.

### playerRespawn

```c
void playerRespawn(void);
```

Brings the current player back to life after death.

Behavior:

- For currentplayer: resets death state, HUD flash, character state, eye height, ammo and guns, picks first or third person camera, moves to a start position, clears look, target visibility, velocity and bob, sets the field of view to 60 and restarts animation 3.

Note: The animation call is made twice, and the prop height is preserved across it. In mode 7 one extra character field is zeroed.

### playerDeathMessage

```c
void playerDeathMessage(PlayerDie *player);
```

Tells a killed player who killed them.

Behavior:

- When the recorded killer is a character prop, shows a message naming it, or clears the message for a suicide, and calls hudMessage with null. Otherwise does nothing.

Parameters:

- `player`: Player who died.

Note: Builds without VERSION_US_1_1 also pass a language string to the format.

### playerDie

```c
void playerDie(PlayerDie *p, PlayerDieProp *killer, int param1, int param2, int param3, int param4, int param5);
```

Processes a player's death: effects, statistics and the fall.

Behavior:

- Frees the spawn effect, calls statsKillMade and, unless deathState is 2, playerOnGroundDie.

Parameters:

- `p`: Player who died.
- `killer`: Prop that dealt the death, or null. Only a character prop (type 8) is credited.
- `param1`: Weapon argument for chrSelectDeathAnim, or -1.
- `param2`: Hit position argument for chrSelectDeathAnim.
- `param3`: Hit direction argument for chrSelectDeathAnim.
- `param4`: Hit part argument for chrSelectDeathAnim.
- `param5`: Front hit flag for chrSelectDeathAnim.

### playerOnGroundDie

```c
void playerOnGroundDie(PlayerDie *p, int param1, int param2, int param3, int param4, int param5);
```

Puts a dead player into the collapsing state.

Behavior:

- Sets deathState to 4, clears player flag 0x20 and the animation override, starts the death animation, shows the kill message, removes all guns, selects camera mode 7 and in game mode 7 opens the in-game menu.

Parameters:

- `p`: Player who died.
- `param1`: Weapon argument for chrSelectDeathAnim, or -1.
- `param2`: Hit position argument for chrSelectDeathAnim.
- `param3`: Hit direction argument for chrSelectDeathAnim.
- `param4`: Hit part argument for chrSelectDeathAnim.
- `param5`: Front hit flag for chrSelectDeathAnim.

### playerMessage

```c
void playerMessage(PlayerWin *player, const unsigned char *message);
```

Posts a timed message on a player's HUD, or removes the current one.

Behavior:

- Copies the text into the player's HUD buffer and sets its timer (150 on EU, 180 elsewhere). A null message only zeroes the timer.

Parameters:

- `player`: Player window record. Only its index is used.
- `message`: Null terminated text, or null to clear.

Note: Text longer than 255 characters is cut to 255.

### playerAutoAimRestart

```c
void playerAutoAimRestart(void);
```

Rewinds the round-robin position of the auto aim tests.

Behavior:

- Zeroes nexttestfrom and nexttestto, and autoaimskipframes in builds without VERSION_US_1_1.

### playerAutoAimCalc

```c
void playerAutoAimCalc(float *a, float *dir, float *out);
```

Pointer hazard: A zero dir divides by zero.

Measures how far a target is and how closely the aim points at it.

Behavior:

- Writes out[1] and out[2] only.

Parameters:

- `a`: Aim vector, expected to be unit length.
- `dir`: Vector to the target.
- `out`: Index 1 receives the dot of a with the unit of dir, index 2 the length of dir.

### playerAutoAimTick

```c
void playerAutoAimTick(void);
```

Advances the auto aim visibility scan by at most one line test.

Behavior:

- Steps through player and character pairs, skipping self, team mates and inactive non-players. Scores the target's chest joint against the player's aim and, above 0.5, runs bgLineTest. Updates the target's visible flag and the character's target and flags.

Note: Builds without VERSION_US_1_1 run once every four frames and also skip behavior 8192. VERSION_US_1_1 returns instead of moving to the next pair. The state 4 check reads currentplayer, not the scanning player.

### playerDeathView

```c
void playerDeathView(void);
```

Runs the death camera of the current player: lower the eye and keep looking at someone interesting.

Behavior:

- Eases eye height, places the camera, and turns the view toward the focused character. After a delay, when the focus is self, dead or hidden, picks the visible living character closest to the view direction as the new focus. Writes the view direction and ipblur.

Note: The scan delay is 20 (EU), 30 (US 1.1) or 24 timer units and the turn step also differs. Builds without VERSION_US_1_1 spread the scan over eight frames and only turn while the focus is another character.

### playerTick

```c
void playerTick(void);
```

Advances the current player by one update: input, aiming, movement, view vectors and the state of the player's prop.

Behavior:

- Reads the pad unless the debug menu owns it, updates crouch, zoom, auto aim and view angles, then moves by moveState: 0 on the ground, 1 pushed, 2 airborne, 3 settling until it lands, 4 dead, 6 walking to a turret, 7 operating it. It then rebuilds the view basis, traces the aim line, turns the body to the look direction and applies shake, sky and kill floors.

Note: Retail bug: in moveState 1 the applied step is subtracted from drift[0] three times, so drift[1] and drift[2] never shrink.
Note: moveResult is only set inside the input block, so while the debug menu reads the pad the kill floor checks at the end see 0.

### playerFrustrumGfx

```c
void playerFrustrumGfx(void);
```

Stub for drawing the players' view frustums.

Behavior:

- Does nothing.

### playerHitPosGfx

```c
void playerHitPosGfx(void);
```

Stub for drawing player hit positions, called from level rendering.

Behavior:

- Does nothing.

### testanims

```c
void testanims(void);
```

Debug control for browsing animations on the current player's prop.

Behavior:

- Control mapping word 2 steps playanim through 223 to 442, word 3 steps the prop's timer through 0 to 9. Starts playanim if not playing and writes the player's heading into the prop's yawMin and yawMax.

### playerselectanim

```c
void playerselectanim(float forward, float side, float turn);
```

Chooses the current player's body animation, facing and playback speed from its movement.

Behavior:

- State 4 freezes body yaw to the heading. State 7 turns in place from the turn input. State 2 more than 1 above the floor plays 469. Otherwise picks idle, turn, walk, run or strafe animations (flag bit 0 selects a second set) and matches speed to root motion. Also eases the character weight value.

Parameters:

- `forward`: Forward movement input, full deflection 1. Negative is backward.
- `side`: Sideways movement input, full deflection 1.
- `turn`: Turn input, used only in state 7.

### playerEnd

```c
void playerEnd(void);
```

Level shutdown hook for the player module.

Behavior:

- Does nothing.

### anglediff

```c
float anglediff(float a, float b);
```

Gives the signed turn from one heading to another the short way round.

Behavior:

- Computes b - a and wraps it once by 360 degrees. No side effects.

Parameters:

- `a`: Start angle in degrees.
- `b`: End angle in degrees.

Returns: b - a, within -180 to 180 when a and b differ by at most 540 degrees.

### debugtesthits

```c
void debugtesthits(void);
```

Debug visualisation of a line test from the first player toward its target point.

Behavior:

- Temporarily clears flag 0x20 of the player's character, runs bgLineTest from 1.5 above the player and draws a line when it hits something, in one colour for the recorded target and another for anything else.

---

## Related

- Uses: [include/enemy](../../include/enemy.md), [include/pad](../../include/pad.md), [player_layout](../../include/player_layout.md), [specialfx_layout](../../include/specialfx_layout.md)
- Used By: none
- Related Blobs: none
