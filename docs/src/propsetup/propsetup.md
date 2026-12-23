<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../prop/special.md) | [Up](../../Home.md) | [Next](../sound/music.md)

# propsetup

Source: `src/propsetup/propsetup.c`

## Data

None.

## Functions

### propFileInName

```c
char *propFileInName(void);
```

Builds the prop setup file name of the current level.

Returns: The shared name buffer.

### propEditable

```c
int propEditable(void);
```

Tells whether props may be edited.

Returns: Always 1.

### propEditValidPropnum

```c
static int propEditValidPropnum(int n);
```

Tells whether a prop number may be placed by the editor. Only prop types 1 and 8 qualify.

Parameters:

- `n`: PropsetupProp table index.

Returns: Nonzero when valid.

### propEditDelete

```c
static void propEditDelete(PropsetupProp *prop);
```

Deletes a prop from the world.

Parameters:

- `prop`: PropsetupProp to delete.

### propEditCreate

```c
static PropsetupProp *propEditCreate(int num, int extref);
```

Creates a prop at the aim point of the current player.

Parameters:

- `num`: PropsetupProp table index.
- `extref`: External reference value for the new prop.

Returns: The new prop.

### propEditMove

```c
void propEditMove(PropsetupProp *prop);
```

Moves the held prop to the aim position of the current player.

Parameters:

- `prop`: PropsetupProp being moved.

### propEditChange

```c
void propEditChange(PropsetupProp *prop, int dir);
```

Steps a prop to the next valid prop number in a direction. Wraps at both ends of the table, whose last index is 713.

Parameters:

- `prop`: PropsetupProp being changed.
- `dir`: Step of 1 or -1.

### propEditGfx

```c
void propEditGfx(void);
```

Draws the prop editor display. Does nothing.

---

## Related

- Uses: [propsetup_layout](../../include/propsetup_layout.md)
- Used By: none
- Related Blobs: none
