<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../ilink/ilink.md) | [Up](../../Home.md) | [Next](../lv/lv.md)

# joy

Source: `src/joy/joy.c`

## Data

### struct CheatDef

```c
struct CheatDef
```

No docblock yet.

### struct CheatDefH

```c
struct CheatDefH
```

No docblock yet.

## Functions

### replayReset

```c
void replayReset(int mode, int len, unsigned char *buf, int numplayers);
```

Switches the replay mode and, for playback, points the reader at the recorded data and reseeds the random generator.

Parameters:

- `mode`: Replay mode, 0 for off and 1 for playback.
- `len`: Number of players stored in the recording.
- `buf`: Buffer holding the recording, its first 112 bytes are a header that is skipped.
- `numplayers`: Length of the recording in bytes.

Note: The parameter names are crossed against the stored fields, len is the player count and numplayers is the byte length.

### replayTick

```c
void replayTick(void);
```

Feeds recorded frame timing, buttons and sticks into the player controllers during playback and ends the replay when data runs out or the game state diverges.

Note: Ends too when a start or cancel press is held, or the stored random seed no longer matches. Ending prints player positions and calls demoEnd.

### joyNum

```c
int joyNum(void);
```

Counts the controllers in the connected state.

Returns: Number of connected pads.

### joyUpdatePorts

```c
int joyUpdatePorts(void);
```

Rebuilds the player to controller map from the connected pads, first four only.

Returns: Number of connected pads.

### joyFixVal

```c
float joyFixVal(int val, float centre);
```

Converts a raw 0 to 255 stick value into a float from -1 to 1, with a dead zone removed.

Parameters:

- `val`: Raw axis byte.
- `centre`: Dead zone radius, 0 for none.

Returns: Scaled value in the range of -1 to 1.

Note: The negative half is scaled by 128 and the positive half by 127, so the range is slightly asymmetric.

### controllerOpen

```c
void controllerOpen(Controller *c);
```

Opens the pad port of a controller and resets its rumble state and dead zone.

Parameters:

- `c`: Controller to open.

Note: Exits when the open fails.

### controllerClose

```c
void controllerClose(Controller *c);
```

Closes the pad port of a controller.

Parameters:

- `c`: Controller to close.

### controllerTick

```c
void controllerTick(Controller *c);
```

Polls one controller, tracks connect and disconnect, and updates its buttons, sticks and rumble state.

Parameters:

- `c`: Controller to poll.

### joyMtapTick

```c
void joyMtapTick(void);
```

Polls the multitap slot count of port 0 and port 1 on alternating frames.

Note: Each port is queried once every 120 frames.

### joyMtapGetSlots

```c
int joyMtapGetSlots(int port);
```

Gets the number of multitap slots of a port.

Parameters:

- `port`: Port number.

Returns: Slot count last read.

### setCheat

```c
void setCheat(int idx);
```

Toggles a cheat flag and plays a confirmation sound.

Parameters:

- `idx`: Index into the cheat flag array.

Note: The sound differs between on and off.

### cheat1

```c
void cheat1(void);
```

Toggles the first cheat flag and plays a confirmation sound.

### setcheat1

```c
void setcheat1(void);
```

Toggles cheat flag 1.

### setcheat2

```c
void setcheat2(void);
```

Toggles cheat flag 2.

### setcheat3

```c
void setcheat3(void);
```

Toggles cheat flag 3.

### setcheat4

```c
void setcheat4(void);
```

Toggles cheat flag 4.

### setcheat5

```c
void setcheat5(void);
```

Toggles cheat flag 5.

### cheatTick

```c
void cheatTick(void);
```

Matches the recent button history against each cheat code and runs the cheat on a match.

### joyTick

```c
void joyTick(void);
```

Polls all controllers once a frame.

Note: Cheat code scanning is built in for every version except us-1.1.

### joyBut

```c
int joyBut(int player);
```

Gets the held buttons of a player's controller.

Parameters:

- `player`: Player index.

Returns: Held button mask with cleared buttons removed.

Note: Players beyond the local count are shifted down, except on level 102.

### joyNewBut

```c
int joyNewBut(int player);
```

Gets the buttons newly pressed this frame.

Parameters:

- `player`: Player index.

Returns: New press mask.

Note: Players beyond the local count are shifted down, except on level 102.

### joyReleaseBut

```c
int joyReleaseBut(int player);
```

Gets the buttons released this frame.

Parameters:

- `player`: Player index.

Returns: Release mask.

Note: Players beyond the local count are shifted down, except on level 102.

### joyClearButs

```c
void joyClearButs(int player, int mask);
```

Hides buttons from the player until they are released.

Parameters:

- `player`: Player index.
- `mask`: Button mask to hide.

### joyClearAll

```c
void joyClearAll(int player);
```

Clears all buttons and recentres the sticks of a player's controller.

Parameters:

- `player`: Player index.

### joySetCentreZone

```c
void joySetCentreZone(int player, float zone);
```

Sets the stick dead zone of a player's controller.

Parameters:

- `player`: Player index.
- `zone`: New dead zone radius.

### joyGetAxis

```c
float joyGetAxis(int player, int axis);
```

Reads a stick axis as a float after dead zone handling.

Parameters:

- `player`: Player index.
- `axis`: Axis number from 0 to 3.

Returns: Value from -1 to 1, or 0 for an unknown axis.

Note: Axes 1 and 3 are inverted, and 1 and 2 map to the swapped raw fields.

### joySetShock

```c
void joySetShock(int player, int left, int right);
```

Sets the rumble strength of a player's controller.

Parameters:

- `player`: Player index.
- `left`: Left motor strength.
- `right`: Right motor strength.

Note: Both strengths are capped at 127.

### joyGetShockLeft

```c
int joyGetShockLeft(int player);
```

Gets the left rumble motor strength of a player.

Parameters:

- `player`: Player index.

Returns: Strength from 0 to 127.

### joyGetShockRight

```c
int joyGetShockRight(int player);
```

Gets the right rumble motor strength of a player.

Parameters:

- `player`: Player index.

Returns: Strength from 0 to 127.

### joyNewButLOCAL

```c
int joyNewButLOCAL(int player);
```

Gets new button presses for a controller slot without remapping by player count.

Parameters:

- `player`: Player index.

Returns: New press mask.

### joyButLOCAL

```c
int joyButLOCAL(int player);
```

Gets held buttons for a controller slot without remapping by player count.

Parameters:

- `player`: Player index.

Returns: Held button mask with cleared buttons removed.

### joyGetAxisLOCAL

```c
float joyGetAxisLOCAL(int player, int axis);
```

Reads a stick axis for a controller slot without remapping by player count.

Parameters:

- `player`: Player index.
- `axis`: Axis number from 0 to 3.

Returns: Value from -1 to 1, or 0 for an unknown axis.

### joyMake

```c
void joyMake(void);
```

Initializes the multitap and pad libraries, opens all eight controllers and reads the multitap slot counts.

Note: A port with no multitap gets one slot.

### buffAddu8

```c
void buffAddu8(unsigned char **buf, unsigned char val);
```

Appends a byte to a write cursor.

Parameters:

- `buf`: Write cursor, advanced by one.
- `val`: Value to store.

### buffAddu16

```c
void buffAddu16(unsigned char **buf, unsigned short val);
```

Appends a 16 bit value to a write cursor.

Parameters:

- `buf`: Write cursor, advanced by two.
- `val`: Value to store.

### buffAddu32

```c
void buffAddu32(unsigned char **buf, unsigned int val);
```

Appends a 32 bit value to a write cursor.

Parameters:

- `buf`: Write cursor, advanced by four.
- `val`: Value to store.

### buffAddfloat

```c
void buffAddfloat(unsigned char **buf, float val);
```

Appends a float to a write cursor.

Parameters:

- `buf`: Write cursor, advanced by four.
- `val`: Value to store.

### buffRemoveu8

```c
unsigned char buffRemoveu8(unsigned char **buf);
```

Reads a byte from a read cursor.

Parameters:

- `buf`: Read cursor, advanced by one.

Returns: Value read.

### buffRemoveu16

```c
unsigned short buffRemoveu16(unsigned char **buf);
```

Reads a 16 bit value from a read cursor.

Parameters:

- `buf`: Read cursor, advanced by two.

Returns: Value read.

### buffRemoveu32

```c
unsigned int buffRemoveu32(unsigned char **buf);
```

Reads a 32 bit value from a read cursor.

Parameters:

- `buf`: Read cursor, advanced by four.

Returns: Value read.

### buffRemovefloat

```c
float buffRemovefloat(unsigned char **buf);
```

Reads a float from a read cursor.

Parameters:

- `buf`: Read cursor, advanced by four.

Returns: Value read.

### putControllerInBuff

```c
void putControllerInBuff(int player, unsigned char *buf);
```

Packs the state of a player's controller into a network packet buffer.

Parameters:

- `player`: Player index.
- `buf`: Destination buffer.

### getControllerFromBuff

```c
void getControllerFromBuff(int player, unsigned char *buf);
```

Loads a player's controller state from a network packet buffer.

Parameters:

- `player`: Player index.
- `buf`: Source buffer.

### getControllerNumber

```c
int getControllerNumber(int player);
```

Maps a player to the index of the controller that drives it.

Parameters:

- `player`: Player index.

Returns: Controller slot index.

Note: Players beyond the local count are shifted down.

---

## Related

- Uses: [game_libc](../../include/game_libc.md), [joy_layout](../../include/joy_layout.md)
- Used By: none
- Related Blobs: none
