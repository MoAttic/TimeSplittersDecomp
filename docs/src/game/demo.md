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

Note: Exits when the allocation fails.

### demoFileName

```c
char *demoFileName(int n);
```

Builds the file path of a demo recording.

Parameters:

- `n`: Demo number.

Returns: Path in the shared format buffer.

Note: eu uses the pal demo file names.

### demoLoad

```c
void demoLoad(int n);
```

Loads a demo recording and starts its playback.

Parameters:

- `n`: Demo number.

### demoGetHeader

```c
int *demoGetHeader(void);
```

Gets the header of the loaded demo.

Returns: Pointer to the demo header.

### demoStart

```c
void demoStart(int n);
```

Starts a game session that plays a demo.

Parameters:

- `n`: Demo number.

### demoEnd

```c
void demoEnd(void);
```

Ends demo playback by switching the game state to leaving the level.

---

## Related

- Uses: [demo_layout](../../include/demo_layout.md), [include/game](../../include/game.md)
- Used By: none
- Related Blobs: none
