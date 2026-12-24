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

Behavior:

- Formats lvlevelnum into the static propfileinname.

Returns: The shared name buffer, overwritten by the next call.

### propEditable

```c
int propEditable(void);
```

Tells whether props may be edited.

Behavior:

- Has no side effects.

Returns: Always 1.

### propEditValidPropnum

```c
static int propEditValidPropnum(int n);
```

Pointer hazard: n is not range checked.

Tells whether the editor may place a prop number.

Behavior:

- Reads the proptable type. Has no side effects.

Parameters:

- `n`: Prop table index.

Returns: 1 when the type is 1 or 8, else 0.

### propEditDelete

```c
static void propEditDelete(PropsetupProp *prop);
```

Deletes a prop from the editor.

Behavior:

- Calls propDelete.

Parameters:

- `prop`: Prop to delete.

### propEditCreate

```c
static PropsetupProp *propEditCreate(int num, int extref);
```

Pointer hazard: The propNew result is not checked for null.

Creates a prop at the aim point of the current player.

Behavior:

- Calls propNew at the aim position, with the yaw of the aim direction in degrees (0 when its y is 1 or -1), and sets the external reference.

Parameters:

- `num`: Prop table index.
- `extref`: External reference for the prop, or -1 to take a new one from propGetNewExtref.

Returns: The new prop.

### propEditMove

```c
void propEditMove(PropsetupProp *prop);
```

Moves the held prop to where the current player aims.

Behavior:

- Clears flag 0x20 on the prop, the player prop and its attachments, traces the aim line with bgLineTest into the player aim fields and hit, then sets flag 0x20 on all of them. Writes the prop position and yaw from the aim.

Parameters:

- `prop`: Prop being moved.

Note: Flag 0x20 is set afterwards even where it was clear before.

### propEditChange

```c
void propEditChange(PropsetupProp *prop, int dir);
```

Original bug: The first candidate is tested before the wrap, so stepping down from 0 or up from 713 reads proptable out of range.

Replaces a prop with the next placeable prop number in a direction.

Behavior:

- Steps through prop numbers 0 to 713 with wrap, deletes the prop, creates one of the new number with the same external reference and stores the number in lasteditpropnum.

Parameters:

- `prop`: Prop being changed. It is deleted and the new prop is not returned.
- `dir`: Step, 1 or -1.

### propEditGfx

```c
void propEditGfx(void);
```

Draws the prop editor display.

Behavior:

- Does nothing.

---

## Related

- Uses: [propsetup_layout](../../include/propsetup_layout.md)
- Used By: none
- Related Blobs: none
