<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../hud/hud.md) | [Up](../../Home.md) | [Next](../joy/joy.md)

# ilink

Source: `src/ilink/ilink.c`

## Data

None.

## Functions

### ilinkMake

```c
void ilinkMake(void);
```

Creation hook of the i.Link module.

Behavior:

- Does nothing.

### ilinkConnect

```c
void ilinkConnect(void);
```

Connection hook of the link, called for the link command line option.

Behavior:

- Does nothing.

### ilinkTick

```c
void ilinkTick(void);
```

Services the link once, which here only means the joypads.

Behavior:

- Calls joyTick.

### ilinkOKToTick

```c
int ilinkOKToTick(void);
```

Tells the main loop whether the game may advance a frame.

Behavior:

- Has no side effects and never makes the caller wait.

Returns: Always 1.

### ilinkGetNumLocalPlayers

```c
int ilinkGetNumLocalPlayers(void);
```

Gets the number of players on this console.

Behavior:

- Reads lvnumplayers.

Returns: The level player count.

### ilinkSetNumLocalPlayers

```c
void ilinkSetNumLocalPlayers(int n);
```

Hook for setting the number of players on this console.

Behavior:

- Does nothing.

Parameters:

- `n`: Requested count, ignored.

### ilinkGetStartLocalPlayerNum

```c
int ilinkGetStartLocalPlayerNum(void);
```

Gets the number of the first player on this console.

Behavior:

- Has no side effects.

Returns: Always 0.

### ilinkIsILinkGame

```c
int ilinkIsILinkGame(void);
```

Tells whether this is a link game.

Behavior:

- Has no side effects.

Returns: Always 0.

### ilinkSetFramesi

```c
void ilinkSetFramesi(int n);
```

Hook that shares the frame step over the link.

Behavior:

- Does nothing.

Parameters:

- `n`: Integer frame step of this tick, ignored.

### textDataSplit

```c
void textDataSplit(void);
```

Empty marker whose address splits code pointers from data pointers.

Behavior:

- Does nothing when called. menu.c treats a pointer value above this address as not being a function.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
