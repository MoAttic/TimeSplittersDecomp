<!-- cakeunbake:generated, do not edit by hand -->

[Prev](sound.md) | [Up](../../Home.md) | [Next](streamrpc.md)

# soundtool

Source: `src/sound/soundtool.c`

## Data

### struct MenuBox

```c
struct MenuBox
```

Header of a scrolling list in a sound tool menu; its items follow it in memory.

Behavior:

- menutick scrolls it for the player in focus and records the item selected with cross.

### struct SndToolState

```c
struct SndToolState
```

The sound the editor is working on.

Behavior:

- setcursound fills it; the page tick and draw functions read it.

## Functions

### calcPitches

```c
void calcPitches(void);
```

Builds the sound tool's table of playback pitches.

Behavior:

- Fills pitches with 576 values in eighth-semitone steps over six octaves; index 288 is 1877.

### getNote

```c
int getNote(u16 pitch);
```

Finds the pitch table step that contains a pitch value.

Behavior:

- Scans for the index whose value is at most `pitch` and below the next one.

Parameters:

- `pitch`: pitch value

Returns: the matching index 0 to 574, or 288 when none matches

Note: calcPitches MUST have filled the table.

### setcursound

```c
void setcursound(int s);
```

Makes a sound the one being edited in the sound tool.

Behavior:

- Stores the number and points snd.adsr at the sound's envelope, so edits change the live table.

Parameters:

- `s`: sound number, 0 to 1214; not range checked

### sounddataSave

```c
void sounddataSave(void);
```

Pointer hazard: Writes are not bounded to the buffer size.

Exports all sound definitions as C source to the development host.

Behavior:

- Formats 1215 entries into a 1 MB heap buffer, copies an existing host0:sound/sounddata.c to a .bak file, writes the new file and frees the buffer. Does nothing if the allocation fails.

### menutick

```c
static void menutick(SoundtoolPageInfo *page, SoundtoolMenu *m);
```

Handles controller input for a sound tool menu.

Behavior:

- Moves the highlight by direction, scrolls list boxes, adjusts value items with left and right, and on cross selects a list entry, opens a submenu or goes back. Triangle also closes the page.

Parameters:

- `page`: page whose highlighted item changes; nothing happens when its `cur` is 0
- `m`: menu shown on the page

### pagedrawbg

```c
void pagedrawbg(SoundtoolPageInfo *page, char *title);
```

Draws the frame, title and highlight of a sound tool page.

Behavior:

- Draws a bordered background sized to the page and title, the menu highlight and a flashing bar under the current box.

Parameters:

- `page`: page being drawn
- `title`: title text centred above the page

### soundselectPageDraw

```c
void soundselectPageDraw(SoundtoolPageInfo *page);
```

Draws the sound selection page.

Behavior:

- Sets the blend mode and draws the page frame titled for sound selection.

Parameters:

- `page`: page being drawn

### soundselectPageTick

```c
void soundselectPageTick(SoundtoolPageInfo *page);
```

Runs input and list filling for the sound selection page.

Behavior:

- Scrolls in pages of ten, previews with START, picks with cross and closes the page, then handles the menu and rebuilds the ten visible number and name rows.

Parameters:

- `page`: page being ticked

Note: first_sound set to 0x80000000 makes the next tick jump to the current sound.

### messagePageDraw

```c
static void messagePageDraw(void);
```

Draws the sound tool's message box.

Behavior:

- Draws zoom box 0 and, once its state is 0, prints msgbox_msg inside it.

### defaultmessagetick

```c
static int defaultmessagetick(void);
```

Checks for the button that dismisses a message box.

Behavior:

- Reads newly pressed buttons of pad 0.

Returns: 1 when cross or triangle was just pressed, else 0

### messagePageTick

```c
static void messagePageTick(void);
```

Closes the message page once it is dismissed.

Behavior:

- Pops the page when msgbox_func returns non-zero or cross or triangle is pressed; otherwise animates zoom box 0.

### startMessage

```c
void startMessage(char *msg, u32 col, int (*fn)(void));
```

Pointer hazard: The box is measured from `msg` itself, not from the truncated copy.

Pushes a message box page over the sound tool.

Behavior:

- Copies the text to msgbox_msg, stores color and wait function, sizes and starts zoom box 0 at the window centre and pushes the message page.

Parameters:

- `msg`: NUL terminated text; only the first 1023 characters are kept
- `col`: packed text color
- `fn`: called every tick, non-zero closes the box; null to wait for a button only

### envelopeDraw

```c
void envelopeDraw(SoundtoolFrontBox *box);
```

Draws the envelope panel with the current sustain level line.

Behavior:

- Fills and outlines the box and draws one horizontal line at the height of the sustain level out of 15. No attack, decay or release curve is drawn.

Parameters:

- `box`: screen rectangle to fill

### adsrvalueDraw

```c
void adsrvalueDraw(SoundtoolFrontBox *box);
```

Prints one envelope value of the current sound in real units.

Behavior:

- Picks the value by box id (5 to 9). Sustain level prints as a fraction of 15; rates print as time from their lookup tables, or "Reserved" or "Infinity".

Parameters:

- `box`: menu box of the value; null does nothing

Note: The box id MUST be 5 to 9.

### mainPageDraw

```c
void mainPageDraw(SoundtoolPageInfo *page);
```

Draws the sound editor page with details of the current sound.

Behavior:

- Draws the frame and, once the menu boxes exist, the envelope values, pitch offset from the original in fine steps, semitones and octaves, volume percent and duration.

Parameters:

- `page`: page being drawn

### mainPageTick

```c
static void mainPageTick(SoundtoolPageInfo *page);
```

Runs the sound editor page and applies edits to the current sound.

Behavior:

- Changes sound, previews, saves, opens the selector or closes the tool by button; left and right edit envelope values with wrap-around or step pitch. Writes pitch and volume back and rebuilds the page boxes.

Parameters:

- `page`: page being ticked

### soundtoolStart

```c
void soundtoolStart(void);
```

Opens the in-game sound editor.

Behavior:

- Builds the pitch table, clears the page stack and pad flags, shows the main page and reloads the current sound.

---

## Related

- Uses: [include/soundtool](../../include/soundtool.md), [soundtool_layout](../../include/soundtool_layout.md)
- Used By: none
- Related Blobs: none
