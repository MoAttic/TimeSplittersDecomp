<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../ilink/ilink.md) | [Up](../../Home.md) | [Next](../lv/lv.md)

# joy

Source: `src/joy/joy.c`

## Data

### struct CheatDef

```c
struct CheatDef
```

A button code and the action it runs.

Behavior:

- The cheats table holds six of these; cheatTick matches them against the press history.

### struct CheatDefH

```c
struct CheatDefH
```

The cheat record with its button codes as halfwords.

Behavior:

- cheatTick casts a CheatDef to this to read one press at a time.

## Functions

### replayReset

```c
void replayReset(int mode, int len, unsigned char *buf, int numplayers);
```

Sets the replay mode and rewinds a recording for playback.

Behavior:

- Stores the mode. Mode 1 also points the reader past the 112 byte header, records the sizes, clears the end flag and reseeds the random generator with 1.

Parameters:

- `mode`: 0 off, 1 playback; other values are only stored
- `len`: number of players in the recording
- `buf`: recording including its header; MUST stay valid while playing
- `numplayers`: size of the recording in bytes

Note: The names of `len` and `numplayers` are crossed against their meaning.

### replayTick

```c
void replayTick(void);
```

Plays one recorded frame into the controllers and ends a finished replay.

Behavior:

- In mode 1, restores tick counts, game frame, buttons and sticks per player. It ends once, printing positions and calling demoEnd, on a button in mask 0x950 of player 0, a random seed mismatch or end of data.

Note: After the end each call feeds neutral input with 1 tick and 0 updates.

### joyNum

```c
int joyNum(void);
```

Counts the ready controllers among the first eight.

Behavior:

- Reads their states only.

Returns: the number in state 99

### joyUpdatePorts

```c
int joyUpdatePorts(void);
```

Rebuilds the local player map from the ready controllers.

Behavior:

- Writes the first four ready controller indexes into playercontrollers; unfilled entries keep their old values.

Returns: the number of ready controllers, up to 8

### joyFixVal

```c
float joyFixVal(int val, float centre);
```

Converts a raw stick byte to a signed fraction with a dead zone.

Behavior:

- Maps 128 to 0, then removes the dead zone and rescales the rest.

Parameters:

- `val`: raw axis value, 0 to 255
- `centre`: dead zone radius below 1; 0 or less for none

Returns: the position from -1 to 1

### controllerOpen

```c
void controllerOpen(Controller *c);
```

Opens the pad port of a controller and resets its rumble and dead zone.

Behavior:

- Zeroes the six actuator bytes, sets the dead zone to 0.25 and opens the port with the structure as its DMA area.

Parameters:

- `c`: controller with port and slot set; MUST stay allocated while open

Note: Calls exit(0) when the open fails.

### controllerClose

```c
void controllerClose(Controller *c);
```

Closes the pad port of a controller on us-1.1.

Behavior:

- Calls scePadPortClose.

Parameters:

- `c`: open controller

### controllerTick

```c
void controllerTick(Controller *c);
```

Original bug: Each ready frame adds 128 to a non-zero rumble byte, so the stored strength alternates.

Pointer hazard: When no actuators are found but alignment succeeds, the state moves past 99 and the pad stays unready.

Advances one controller's connection state and reads its input.

Behavior:

- Detects the pad, switches it to analog mode and sets up actuators; once ready it reads buttons and sticks, sends rumble and logs presses for cheats. Otherwise input is neutral.

Parameters:

- `c`: opened controller

Note: Sets joy_justdisconnected when a present pad vanishes.

### joyMtapTick

```c
void joyMtapTick(void);
```

Refreshes the multitap slot counts at a slow rate.

Behavior:

- Over a 120 call cycle queries port 0 on call 0 and port 1 on call 60.

### joyMtapGetSlots

```c
int joyMtapGetSlots(int port);
```

Gets the slot count of a port as last read.

Behavior:

- Reads the cached value.

Parameters:

- `port`: 0 or 1; not range checked

Returns: the number of slots

### setCheat

```c
void setCheat(int idx);
```

Flips one cheat flag with an audible confirmation.

Behavior:

- Toggles pcarray[idx] and plays sound 140 when now on, 142 when off.

Parameters:

- `idx`: flag index, 0 to 15; not range checked

### cheat1

```c
void cheat1(void);
```

Flips the cheat held in val1 with an audible confirmation.

Behavior:

- Toggles val1 and plays sound 140 when now on, 142 when off.

### setcheat1

```c
void setcheat1(void);
```

Cheat code action for flag 1.

Behavior:

- Calls setCheat(1), toggling the flag and playing its sound.

### setcheat2

```c
void setcheat2(void);
```

Cheat code action for flag 2.

Behavior:

- Calls setCheat(2), toggling the flag and playing its sound.

### setcheat3

```c
void setcheat3(void);
```

Cheat code action for flag 3.

Behavior:

- Calls setCheat(3), toggling the flag and playing its sound.

### setcheat4

```c
void setcheat4(void);
```

Cheat code action for flag 4.

Behavior:

- Calls setCheat(4), toggling the flag and playing its sound.

### setcheat5

```c
void setcheat5(void);
```

Cheat code action for flag 5.

Behavior:

- Calls setCheat(5), toggling the flag and playing its sound.

### cheatTick

```c
void cheatTick(void);
```

Runs any cheat whose button code was just entered.

Behavior:

- Compares the newest entries of the 20 press history with each of 6 codes; a match calls its action and clears the history.

### joyTick

```c
void joyTick(void);
```

Runs the per-frame controller update.

Behavior:

- Refreshes multitap counts, clears the disconnect flag and every hidden-button mask, polls the first eight controllers, scans cheats and runs replay playback.

Note: us-1.1 does not scan for cheats.

### joyBut

```c
int joyBut(int player);
```

Gets the buttons a player is holding.

Behavior:

- Reads the mapped controller.

Parameters:

- `player`: player index 0 to 7; on levels other than 102, an index at or above the local player count uses map entry player + 4 - local

Returns: held button bits without the hidden ones

### joyNewBut

```c
int joyNewBut(int player);
```

Gets the buttons a player pressed this frame.

Behavior:

- Reads the mapped controller.

Parameters:

- `player`: player index 0 to 7; on levels other than 102, an index at or above the local player count uses map entry player + 4 - local

Returns: newly pressed button bits

### joyReleaseBut

```c
int joyReleaseBut(int player);
```

Gets the buttons a player released this frame.

Behavior:

- Reads the mapped controller.

Parameters:

- `player`: player index 0 to 7; on levels other than 102, an index at or above the local player count uses map entry player + 4 - local

Returns: released button bits

### joyClearButs

```c
void joyClearButs(int player, int mask);
```

Consumes buttons so later reads in this frame miss them.

Behavior:

- Adds the bits to the hidden mask of the held state and removes them from the new presses.

Parameters:

- `player`: player index 0 to 7; on levels other than 102, an index at or above the local player count uses map entry player + 4 - local
- `mask`: button bits

Note: The hidden mask lasts only until the next joyTick.

### joyClearAll

```c
void joyClearAll(int player);
```

Consumes all input of a player for the current frame.

Behavior:

- Hides every held and newly pressed button and centres the four stick values; releases are kept.

Parameters:

- `player`: player index 0 to 7; on levels other than 102, an index at or above the local player count uses map entry player + 4 - local

### joySetCentreZone

```c
void joySetCentreZone(int player, float zone);
```

Sets the stick dead zone of a player's controller.

Behavior:

- Stores the radius; it stays until changed or the port is reopened.

Parameters:

- `player`: player index 0 to 7; on levels other than 102, an index at or above the local player count uses map entry player + 4 - local
- `zone`: radius, 0 or more and below 1

### joyGetAxis

```c
float joyGetAxis(int player, int axis);
```

Reads one stick axis of a player with the dead zone applied.

Behavior:

- Converts the mapped controller's raw value with joyFixVal.

Parameters:

- `player`: player index 0 to 7; on levels other than 102, an index at or above the local player count uses map entry player + 4 - local
- `axis`: 0 and 1: x and y of the stick in report bytes 6 and 7; 2 and 3: x and y of bytes 4 and 5; y is positive upwards

Returns: -1 to 1, or 0 for another axis number

### joySetShock

```c
void joySetShock(int player, int left, int right);
```

Sets the rumble strengths of a player's controller.

Behavior:

- Stores both values, capped at 127; they are sent on following frames until changed.

Parameters:

- `player`: player index 0 to 7; on levels other than 102, an index at or above the local player count uses map entry player + 4 - local
- `left`: left actuator value, 0 or more
- `right`: right actuator value, 0 or more

Note: Negative values are not clamped and wrap in the byte.

### joyGetShockLeft

```c
int joyGetShockLeft(int player);
```

Gets the stored left rumble byte of a player.

Behavior:

- Reads the mapped controller.

Parameters:

- `player`: player index 0 to 7; on levels other than 102, an index at or above the local player count uses map entry player + 4 - local

Returns: the stored value, which may be the set strength plus 128

Note: controllerTick alters the byte each ready frame.

### joyGetShockRight

```c
int joyGetShockRight(int player);
```

Gets the stored right rumble byte of a player.

Behavior:

- Reads the mapped controller.

Parameters:

- `player`: player index 0 to 7; on levels other than 102, an index at or above the local player count uses map entry player + 4 - local

Returns: the stored value, which may be the set strength plus 128

Note: controllerTick alters the byte each ready frame.

### joyNewButLOCAL

```c
int joyNewButLOCAL(int player);
```

Gets new presses through the player map without remote remapping.

Behavior:

- Reads the mapped controller.

Parameters:

- `player`: entry of playercontrollers, 0 to 7, used without remapping

Returns: newly pressed button bits

### joyButLOCAL

```c
int joyButLOCAL(int player);
```

Gets held buttons through the player map without remote remapping.

Behavior:

- Reads the mapped controller.

Parameters:

- `player`: entry of playercontrollers, 0 to 7, used without remapping

Returns: held button bits without the hidden ones

### joyGetAxisLOCAL

```c
float joyGetAxisLOCAL(int player, int axis);
```

Reads a stick axis through the player map without remote remapping.

Behavior:

- Converts the raw value with joyFixVal.

Parameters:

- `player`: entry of playercontrollers, 0 to 7, used without remapping
- `axis`: 0 and 1: x and y of the stick in report bytes 6 and 7; 2 and 3: x and y of bytes 4 and 5; y is positive upwards

Returns: -1 to 1, or 0 for another axis number

### joyMake

```c
void joyMake(void);
```

Brings up the multitap and pad libraries at boot.

Behavior:

- Initialises both libraries, opens multitap ports 0 to 3 and eight controllers, and reads slot counts for ports 0 and 1, using 1 where no multitap is connected.

### buffAddu8

```c
void buffAddu8(unsigned char **buf, unsigned char val);
```

Appends a byte to a packet being written.

Behavior:

- Copies it in native byte order with no alignment requirement and advances the cursor by 1.

Parameters:

- `buf`: write cursor; MUST have 1 bytes of room
- `val`: value to append

### buffAddu16

```c
void buffAddu16(unsigned char **buf, unsigned short val);
```

Appends a 16 bit value to a packet being written.

Behavior:

- Copies it in native byte order with no alignment requirement and advances the cursor by 2.

Parameters:

- `buf`: write cursor; MUST have 2 bytes of room
- `val`: value to append

### buffAddu32

```c
void buffAddu32(unsigned char **buf, unsigned int val);
```

Appends a 32 bit value to a packet being written.

Behavior:

- Copies it in native byte order with no alignment requirement and advances the cursor by 4.

Parameters:

- `buf`: write cursor; MUST have 4 bytes of room
- `val`: value to append

### buffAddfloat

```c
void buffAddfloat(unsigned char **buf, float val);
```

Appends a float to a packet being written.

Behavior:

- Copies it in native byte order with no alignment requirement and advances the cursor by 4.

Parameters:

- `buf`: write cursor; MUST have 4 bytes of room
- `val`: value to append

### buffRemoveu8

```c
unsigned char buffRemoveu8(unsigned char **buf);
```

Takes the next byte from a packet being read.

Behavior:

- Advances the cursor by 1; no alignment is required.

Parameters:

- `buf`: read cursor; MUST have 1 readable bytes

Returns: the value read

### buffRemoveu16

```c
unsigned short buffRemoveu16(unsigned char **buf);
```

Takes the next 16 bit value from a packet being read.

Behavior:

- Advances the cursor by 2; no alignment is required.

Parameters:

- `buf`: read cursor; MUST have 2 readable bytes

Returns: the value read

### buffRemoveu32

```c
unsigned int buffRemoveu32(unsigned char **buf);
```

Takes the next 32 bit value from a packet being read.

Behavior:

- Advances the cursor by 4; no alignment is required.

Parameters:

- `buf`: read cursor; MUST have 4 readable bytes

Returns: the value read

### buffRemovefloat

```c
float buffRemovefloat(unsigned char **buf);
```

Takes the next float from a packet being read.

Behavior:

- Advances the cursor by 4; no alignment is required.

Parameters:

- `buf`: read cursor; MUST have 4 readable bytes

Returns: the value read

### putControllerInBuff

```c
void putControllerInBuff(int player, unsigned char *buf);
```

Serialises a player's controller state for the network.

Behavior:

- Writes held, hidden, new and released buttons, four stick bytes and the dead zone: 16 bytes.

Parameters:

- `player`: player index 0 to 7; at or above the local count it uses map entry player + 4 - local
- `buf`: destination of at least 16 bytes

### getControllerFromBuff

```c
void getControllerFromBuff(int player, unsigned char *buf);
```

Applies a received controller state to a player.

Behavior:

- Overwrites buttons, hidden mask, sticks and dead zone of the mapped controller from 16 bytes.

Parameters:

- `player`: player index 0 to 7; at or above the local count it uses map entry player + 4 - local
- `buf`: data written by putControllerInBuff

### getControllerNumber

```c
int getControllerNumber(int player);
```

Maps a player to the controller that drives them.

Behavior:

- Looks up the player map.

Parameters:

- `player`: player index 0 to 7; at or above the local count it uses map entry player + 4 - local

Returns: the controller index

---

## Related

- Uses: [game_libc](../../include/game_libc.md), [joy_layout](../../include/joy_layout.md)
- Used By: none
- Related Blobs: none
