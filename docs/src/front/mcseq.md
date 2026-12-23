<!-- cakeunbake:generated, do not edit by hand -->

[Prev](loading.md) | [Up](../../Home.md) | [Next](menus.md)

# mcseq

Source: `src/front/mcseq.c`

## Data

### struct Window

```c
struct Window
```

No docblock yet.

### struct FrontDef

```c
struct FrontDef
```

No docblock yet.

### struct PageDef

```c
struct PageDef
```

No docblock yet.

## Functions

### mcseqSlotMakeName

```c
char *mcseqSlotMakeName(int card);
```

Builds the display name of a memory card slot.

Parameters:

- `card`: Card index, with the port in the high bits and the slot in the low two bits.

Returns: Name in a shared buffer.

### mcseqSlotGetLongName

```c
char *mcseqSlotGetLongName(void);
```

Gets the long name of the current memory card slot.

Returns: Name text, or null when no card is chosen.

### mcseqSlotGetShortName

```c
char *mcseqSlotGetShortName(void);
```

Gets the short name of the current memory card slot.

Returns: Name text without the prefix word.

### mcseqAwait

```c
static inline void mcseqAwait(int success, int failure);
```

Sets the states to go to when the pending card call succeeds or fails.

Parameters:

- `success`: State to enter on success.
- `failure`: State to enter on failure.

### mcseqTick

```c
int mcseqTick(void);
```

Steps the memory card sequencer state machine.

Returns: Result of the current step, or the user choice while a prompt is up.

---

## Related

- Uses: [include/mcard](../../include/mcard.md), [mcseq_layout](../../include/mcseq_layout.md), [include/signon](../../include/signon.md), [include/text](../../include/text.md)
- Used By: none
- Related Blobs: none
