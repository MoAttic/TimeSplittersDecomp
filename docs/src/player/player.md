<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../pad/pad.md) | [Up](../../Home.md) | [Next](../prop/car.md)

# player

Source: `src/player/player.c`

## Data

### struct PlayerWin

```c
struct PlayerWin
```

No docblock yet.

### struct StartRef

```c
struct StartRef
```

No docblock yet.

### struct StartLevel

```c
struct StartLevel
```

No docblock yet.

### struct StartPad

```c
struct StartPad
```

No docblock yet.

### struct RestartParms

```c
struct RestartParms
```

No docblock yet.

### struct RestartHud

```c
struct RestartHud
```

No docblock yet.

## Functions

### playerprintpos

```c
void playerprintpos(void);
```

Debug position print hook. It does nothing in this build.

### playerSetWindow

```c
void playerSetWindow(PlayerWin *w);
```

Sets a player's screen rectangle from the number of local players. One player gets the full screen, two split it in half vertically, three or four split it into quarters.

Parameters:

- `w`: Window record with the player index. Receives x1, y1, x2 and y2.

Note: Quirk: the height is 255 on EU and 223 on the other versions.

### playerSetStartGun

```c
void playerSetStartGun(PlayerStartGun *p);
```

Gives a player their starting guns and ammo. The combo comes from the challenge setup, the level gun combos or the default, then the ammo is filled to the maximum.

Parameters:

- `p`: Player with the character record.

### playerSetStartPos

```c
void playerSetStartPos(void *player);
```

Places a player at a start pad and resets position, view and room state. Story mode uses the level setup pads. Challenge mode uses the challenge pad. Other modes pick a random spawn. It then finds the room and the spawn effect, and sets the start gun.

Parameters:

- `player`: Player to place.

Note: Quirk: players beyond the pad count are lined up at the origin. Level 6 forces z to 4.

### playerPreload

```c
void playerPreload(void);
```

Preloads what the players need. It loads the sky prop, one character model per local player and the four team marker props 427 to 430.

### playerSetControls

```c
void playerSetControls(PscPlayer *p);
```

Sets a player's button mapping from the control preset. Preset 0 copies the saved mapping. Presets 1 and 2 fill fixed layouts. A missing config uses preset 2.

Parameters:

- `p`: Player to set up.

### playerRestart

```c
void playerRestart(void);
```

Resets every local player for a level restart. It rebuilds the player state from the start definitions, sets team, model, controls and window, and restarts auto aim.

### playerReset

```c
void playerReset(void);
```

Allocates the player array and one 1296 byte buffer per player, then restarts the players.

### playerClearGuns

```c
void playerClearGuns(PlayerPos *player);
```

Removes the guns a player holds. It deletes the left and right gun props and their sub props and clears the gun states and clips.

Parameters:

- `player`: Player to clear.

### playerDirtyPosReset

```c
void playerDirtyPosReset(void);
```

Puts every player back at their start position and marks their position data dirty.

### playerRespawn

```c
void playerRespawn(void);
```

Respawns the current player. It revives the character, restores the eye height and ammo, picks the first or third person camera, clears the guns and moves the player to a start position.

### playerDeathMessage

```c
void playerDeathMessage(PlayerDie *player);
```

Shows the kill message on the HUD when another player killed this one. A suicide clears the message instead.

Parameters:

- `player`: Player who died.

Note: Quirk: later versions pass a language string to the format.

### playerDie

```c
void playerDie(PlayerDie *p, PlayerDieProp *killer, int param1, int param2, int param3, int param4, int param5);
```

Handles a player death. It frees the spawn effect, records the kill in the stats and starts the on ground death unless the player is in state 2.

Parameters:

- `p`: Player who died.
- `killer`: Prop that dealt the death, or null.
- `param1`: Death animation argument.
- `param2`: Death animation argument.
- `param3`: Death animation argument.
- `param4`: Death animation argument.
- `param5`: Death animation argument.

### playerOnGroundDie

```c
void playerOnGroundDie(PlayerDie *p, int param1, int param2, int param3, int param4, int param5);
```

Starts the ground death. It picks the death animation, shows the message, clears the guns, switches the camera to mode 7 and opens the in game menu in story mode.

Parameters:

- `p`: Player who died.
- `param1`: Death animation argument.
- `param2`: Death animation argument.
- `param3`: Death animation argument.
- `param4`: Death animation argument.
- `param5`: Death animation argument.

### playerMessage

```c
void playerMessage(PlayerWin *player, const unsigned char *message);
```

Shows a message on a player's HUD or clears it.

Parameters:

- `player`: Player window record that holds the index.
- `message`: Text to show, or null to clear it.

Note: Quirk: the text is cut to 255 characters. The timer is 150 on EU and 180 elsewhere.

### playerAutoAimRestart

```c
void playerAutoAimRestart(void);
```

Resets the auto aim test cursor.

### playerAutoAimCalc

```c
void playerAutoAimCalc(float *a, float *dir, float *out);
```

Measures a direction for auto aim. It outputs the length and the dot of the aim vector with the unit direction.

Parameters:

- `a`: Aim vector.
- `dir`: Direction to the target.
- `out`: Receives the distance at index 2 and the dot at index 1.

### playerAutoAimTick

```c
void playerAutoAimTick(void);
```

Tests one player and character pair per call for auto aim. It builds the target chest position, runs a line test and records whether the target is visible.

Note: Quirk: later versions run it once every four frames and skip dead targets.

### playerDeathView

```c
void playerDeathView(void);
```

Runs the death camera. It eases the eye height, follows a focused character and scans for the best character to look at, using the dot with the view direction and a line test.

Note: Quirk: the scan delay and step differ by version. Later versions spread the scan over eight frames.

---

## Related

- Uses: [player_layout](../../include/player_layout.md)
- Used By: none
- Related Blobs: none
