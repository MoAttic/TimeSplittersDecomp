<!-- cakeunbake:generated, do not edit by hand -->

[Prev](loading.md) | [Up](../../Home.md) | [Next](menus.md)

# mcseq

Source: `src/front/mcseq.c`

## Data

None.

## Functions

### mcseqSlotMakeName

```c
char *mcseqSlotMakeName(int card);
```

Names a memory card slot the way the player knows it, by port number and multitap letter.

Behavior:

- Writes the localized slot wording, fixed English on US 1.1, then the port digit from 1. With a multitap of two or more slots on that port it adds a dash and a slot letter from A.

Parameters:

- `card`: Card index 0 to 7: port in the upper bits, slot in the low two bits. It MUST NOT be -1.

Returns: The shared `mcseq_slotname` buffer, which the next call overwrites.

### mcseqSlotGetLongName

```c
char *mcseqSlotGetLongName(void);
```

Provides the full name of the card in use for on screen messages.

Behavior:

- Formats the name of `mcseq_curcard` when there is one.

Returns: The shared name buffer, or null when no card is chosen.

### mcseqSlotGetShortName

```c
char *mcseqSlotGetShortName(void);
```

Pointer hazard: No current card is not checked. Callers MUST NOT call this while `mcseq_curcard` is -1.

Provides the card name for text that already supplies the slot wording itself.

Behavior:

- Formats the name of the current card and skips the leading localized wording.

Returns: A pointer into the shared name buffer. On US 1.1 it is the full name.

### mcseqAwait

```c
static inline void mcseqAwait(int success, int failure);
```

Parks the sequencer until the card command that was just started reports back.

Behavior:

- Stores the two follow up states and sets the state to 0, which polls `mcardGetResult`.

Parameters:

- `success`: State to enter when the command succeeds.
- `failure`: State to enter for any error result.

### mcseqTick

```c
int mcseqTick(void);
```

Drives a memory card load or save one step per call, from finding a card to moving the data.

Behavior:

- Runs the `mcseq_state` machine: scan the cards, choose one, offer to format it, create the save folder if there is room, then read or write the file. It starts the `mcard` commands, reads `mcseq_controller` at the format prompt, and sets `mcseq_result` on failure or success. States 23 and 24 recheck the chosen card about once a second.

Returns: The `user` tag once finished (states 1 and 2), 0 at a message, 3 or 5 to 8 from a card recheck, and -1 otherwise.

Note: Result 6 means a load found an unformatted card and 7 means there is not enough free space. A recheck returns 5 for an unchanged card, 6 for a newly seen one, 7 for unformatted, 8 otherwise and 3 when it fails.

---

## Related

- Uses: [game_libc](../../include/game_libc.md), [include/mcard](../../include/mcard.md), [mcseq_layout](../../include/mcseq_layout.md), [mm_files](../../include/mm_files.md), [include/signon](../../include/signon.md), [include/text](../../include/text.md)
- Used By: none
- Related Blobs: none
