<!-- cakeunbake:generated, do not edit by hand -->

[Prev](loading.md) | [Up](../../Home.md) | [Next](menus.md)

# mcseq

Source: `src/front/mcseq.c`

## Data

### struct McBox

```c
struct McBox
```

Rectangle prefix of a menu box, as the memory card window reads it.

Behavior:

- `mcseq_pageDraw` takes `y` and `h` of the focused box to place the highlight bar.

### struct McPage

```c
struct McPage
```

Head of the page record, as the memory card painter reads it.

Behavior:

- `mcseq_pageDraw` reads the focused box id to decide which row to highlight.

### struct McMenuBox

```c
struct McMenuBox
```

Storage of one menu box, used by the memory card page only as a stride.

Behavior:

- `mcseq_pageTick` passes each element to `stdMenuitemmake`, which fills it, and counts the elements used.

### struct McMenuPage

```c
struct McMenuPage
```

Page record of the memory card window, as its tick rewrites it.

Behavior:

- `mcseq_pageTick` moves the focus through `current`, rebuilds `boxes` and stores their number in `count`.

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

### mcseqWindowSet

```c
void mcseqWindowSet(void);
```

Sizes the memory card window to the current screen.

Behavior:

- Sets zoom box 0, without animation, to the screen inset by an eighth of its width and a quarter of its height.

### mcseq_pageDraw

```c
void mcseq_pageDraw(void *pagev);
```

Paints the memory card window beneath its menu rows.

Behavior:

- Sets a full screen window and clip and draws zoom box 0. At a message it centers the one or two message texts in the box. Otherwise it draws a flashing bar behind the focused row and records it as highlighted.

Parameters:

- `pagev`: The `Page` of the window.

Note: The full screen window and clip are left set.

### mcseq_pageTick

```c
void mcseq_pageTick(void *pagev);
```

Advances the card sequencer and rebuilds the window rows that describe its state.

Behavior:

- Calls `mcseqTick` and lays out rows for the state: a card chooser, or a title with wait and do not remove warnings. In the chooser up and down move, Cross picks a card or extra option and Triangle cancels with result 8. At a message it records the enabled buttons in `mcseq_msgflags` and swallows the pad input.

Parameters:

- `pagev`: The `Page` of the window. Its boxes and count are rewritten.

Note: Picking an extra option finishes with result 9 and no current card.

### mcseqWindowOpen

```c
void mcseqWindowOpen(void);
```

Brings up the memory card window.

Behavior:

- Sizes zoom box 0 and marks the window open. It does not add the page itself.

### mcseqWindowClose

```c
void mcseqWindowClose(void);
```

Takes the memory card window off the screen when an operation is done.

Behavior:

- If the window is marked open, drops the top page of `front` and clears the mark. Otherwise it does nothing.

Invariants:

- `front` MUST be the player that opened the window, with the card page on top.

### mcseqGetRequiredSpace

```c
int mcseqGetRequiredSpace(void);
```

Reports the space the last save check asked for, for the card full message.

Behavior:

- Returns `useclusters`. It has no side effects.

Returns: Required space in KB clusters.

### mcseqGetResult

```c
int mcseqGetResult(void);
```

Tells why the last card operation ended.

Behavior:

- Returns `mcseq_result`. It has no side effects.

Returns: 1 success, 2 to 5 the card layer errors, 6 unformatted card, 7 not enough space, 8 cancelled, 9 extra option chosen.

### mcseqGetState

```c
int mcseqGetState(void);
```

Lets a menu poll whether a card operation or message is finished.

Behavior:

- Reports the finished tag, the answer to a message, or during a recheck steps the sequencer through `mcseqTick`.

Returns: The `user` tag when finished. At a message 1 Circle, 2 Cross, 3 Triangle, 4 Square or 0. The `mcseqTick` value while rechecking, else -1.

### mcseqLoad

```c
void mcseqLoad(int user, char *title, char *activeTitle, const char *filename, void *buffer, int length, int seek);
```

Starts reading a file from a memory card, letting the player pick the card.

Behavior:

- Stores the request, clears the extra options and controller, and restarts the sequencer at the card scan. With a title it also opens the card window as a new page unless one is open.

Invariants:

- The sequencer advances only while the window page ticks or a caller calls `mcseqTick`.

Parameters:

- `user`: Tag from 1 up that `mcseqGetState` returns when the load is finished.
- `title`: Window title, or null to leave the window and titles alone.
- `activeTitle`: Title while transferring, or null to reuse `title`.
- `filename`: Card path of the file. It is copied.
- `buffer`: Destination of `length` bytes. It MUST stay valid until finished.
- `length`: Number of bytes to read.
- `seek`: Offset in the file in bytes.

### mcseqSave

```c
void mcseqSave(int user, char *title, char *activeTitle, const char *filename, void *buffer, int length, int seek);
```

Starts writing a file to a memory card, creating the save folder first when needed.

Behavior:

- Does the same setup as `mcseqLoad` but for writing. The card is modified as the sequencer runs.

Parameters:

- `user`: Tag from 1 up that `mcseqGetState` returns when the save is finished.
- `title`: Window title, or null to leave the window and titles alone.
- `activeTitle`: Title while transferring, or null to reuse `title`.
- `filename`: Card path of the file. It is copied.
- `buffer`: Data of `length` bytes. It MUST stay valid until finished.
- `length`: Number of bytes to write.
- `seek`: Offset in the file in bytes.

### mcseqController

```c
void mcseqController(int c);
```

Gives one player's pad control of the card prompts.

Behavior:

- Sets `mcseq_controller`.

Parameters:

- `c`: Player index. Call this after `mcseqLoad` or `mcseqSave`, which reset it to 0.

### mcseqAddOption

```c
void mcseqAddOption(int opt);
```

Pointer hazard: Nothing checks the count. On US 2.0 the storage holds one entry, so a second overwrites `mcseq_controller`.

Adds a choice to the card chooser that is not a card, such as skipping.

Behavior:

- Appends the label to `mcseq_extra` and counts it.

Parameters:

- `opt`: Address of the label text. Call this after `mcseqLoad` or `mcseqSave`, which clear the options.

### mcseqPollLoop

```c
void mcseqPollLoop(void);
```

Starts watching the chosen card so a menu notices when it is swapped or removed.

Behavior:

- Clears the poll count and, with a current card, puts the sequencer in the recheck state with the first check due at once. Without one it marks the poll as done.

### mcseqPollCount

```c
int mcseqPollCount(void);
```

Says whether the first card recheck has completed.

Behavior:

- Returns `mcseq_pollcount`. It has no side effects.

Returns: 0 until a recheck finished after `mcseqPollLoop`, then 1.

### mcseqUnvalidateCards

```c
void mcseqUnvalidateCards(void);
```

Forgets what is known about the cards so the next operation looks again.

Behavior:

- Marks all 8 cards as needing a check, clears the current card and the flags that say its save folder was verified.

### mcseqGetCurCard

```c
int mcseqGetCurCard(void);
```

Reports which card the last operation used.

Behavior:

- Returns `mcseq_curcard`. It has no side effects.

Returns: Card index 0 to 7, or -1 for none.

### mcseqSetCurCard

```c
void mcseqSetCurCard(int card);
```

Preselects a card so the next operation skips the chooser.

Behavior:

- Makes the card current, marks it for a fresh check and clears the verified folder flags.

Parameters:

- `card`: Card index 0 to 7. It MUST NOT be -1.

### mcseqGetNumCards

```c
int mcseqGetNumCards(void);
```

Counts the usable cards, to decide whether offering another choice makes sense.

Behavior:

- Counts cards last seen as PS2 memory cards, formatted or not. It has no side effects.

Returns: Number of such cards, 0 to 8.

### mcseqMake

```c
void mcseqMake(void);
```

Prepares the sequencer once at program start.

Behavior:

- Forgets all cards, marks the window closed and clears the controller and extra options.

### mcseqMessage

```c
void mcseqMessage(int flags, const char *line1, const char *line2);
```

Turns the card window into a message box that waits for a button.

Behavior:

- Copies up to 255 characters of each line, points the message texts at the copies and enters the message state, which `mcseqGetState` reports.

Invariants:

- The card window SHOULD be open, or the message is not shown and no button is read.

Parameters:

- `flags`: Accepted buttons: 1 Circle, 2 Cross, 4 Triangle, 8 Square.
- `line1`: First text, or null to keep the previous one.
- `line2`: Second text, or null to keep the previous one.

### mcseqGetMsg

```c
char *mcseqGetMsg(int message);
```

Supplies the standard wording for a card outcome.

Behavior:

- Picks the text and fills in the current card name and required space where the message needs them. Text is localized except on US 1.1.

Parameters:

- `message`: 0 no card, 1 no card in slot, 2 unformatted, 3 load failed, 4 loaded, 5 or 6 save failed, 7 saved, 8 delete failed, 9 deleted, 10 corrupt sign ons, 11 no space for sign ons, 12 no space for maps. Anything else gives a general failure.

Returns: The message. Formatted messages share the `vafmt` buffer.

---

## Related

- Uses: [game_libc](../../include/game_libc.md), [include/mcard](../../include/mcard.md), [mcseq_layout](../../include/mcseq_layout.md), [mm_files](../../include/mm_files.md), [include/signon](../../include/signon.md), [include/text](../../include/text.md)
- Used By: none
- Related Blobs: none
