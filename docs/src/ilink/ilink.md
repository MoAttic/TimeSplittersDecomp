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

Creates the link module. Does nothing because i.Link is not used.

### ilinkConnect

```c
void ilinkConnect(void);
```

Connects the link. Does nothing.

### ilinkTick

```c
void ilinkTick(void);
```

Ticks the link, which only polls the joypads here.

### ilinkOKToTick

```c
int ilinkOKToTick(void);
```

Tells whether the game may tick.

Returns: Always 1.

### ilinkGetNumLocalPlayers

```c
int ilinkGetNumLocalPlayers(void);
```

Gets the number of local players.

Returns: The level player count.

### ilinkSetNumLocalPlayers

```c
void ilinkSetNumLocalPlayers(int n);
```

Sets the number of local players. Does nothing.

Parameters:

- `n`: Requested count, ignored.

### ilinkGetStartLocalPlayerNum

```c
int ilinkGetStartLocalPlayerNum(void);
```

Gets the first local player number.

Returns: Always 0.

### ilinkIsILinkGame

```c
int ilinkIsILinkGame(void);
```

Tells whether this is a link game.

Returns: Always 0.

### ilinkSetFramesi

```c
void ilinkSetFramesi(int n);
```

Sets the integer frame count. Does nothing.

Parameters:

- `n`: Frame count, ignored.

### textDataSplit

```c
void textDataSplit(void);
```

Empty marker function that splits the text and data sections of the link.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
