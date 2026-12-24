<!-- cakeunbake:generated, do not edit by hand -->

[Prev](cheats.md) | [Up](../../Home.md) | [Next](game.md)

# demo

Source: `src/game/demo.c`

## Data

None.

## Functions

### demoMakeHeader

```c
void demoMakeHeader(void);
```

Allocates the demo header buffer.

Behavior:

- Allocates 112 bytes and keeps the pointer as the demo header.

Note: Exits the program when the allocation fails.

### demoFileName

```c
char *demoFileName(int n);
```

Builds the host file path of a demo recording.

Behavior:

- Formats the path with vafmt. eu uses the paldemo names.

Parameters:

- `n`: Demo number, written with two digits.

Returns: The path in the shared format buffer, valid until the next vafmt call.

### demoLoad

```c
void demoLoad(int n);
```

Loads a demo recording and arms replay playback.

Behavior:

- Loads the file, keeps its start as the demo header and calls replayReset in playback mode with the first word of the file.

Parameters:

- `n`: Demo number. Its file MUST exist.

Note: The loaded file replaces the pointer demoMakeHeader allocated.

### demoGetHeader

```c
int *demoGetHeader(void);
```

Gets the header of the loaded demo.

Behavior:

- Reads the header pointer. No side effects.

Returns: The header, which starts with the recorded game parameters.

### demoStart

```c
void demoStart(int n);
```

Requests a game session that plays a demo.

Behavior:

- Calls gameDeferedReset with the demo flag 0x2000 and the demo number in place of the level.

Parameters:

- `n`: Demo number.

### demoEnd

```c
void demoEnd(void);
```

Ends demo playback.

Behavior:

- Sets gamestate to 5, leaving the level.

---

## Related

- Uses: [challenge_layout](../../include/challenge_layout.md), [include/game](../../include/game.md)
- Used By: none
- Related Blobs: none
