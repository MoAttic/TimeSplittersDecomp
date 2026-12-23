<!-- cakeunbake:generated, do not edit by hand -->

[Prev](sound.md) | [Up](../../Home.md) | [Next](streamrpc.md)

# soundtool

Source: `src/sound/soundtool.c`

## Data

### struct SoundDef

```c
struct SoundDef
```

No docblock yet.

### struct Menu

```c
struct Menu
```

No docblock yet.

### struct MenuItem

```c
struct MenuItem
```

No docblock yet.

### struct MenuBox

```c
struct MenuBox
```

No docblock yet.

### struct FrontBox

```c
struct FrontBox
```

No docblock yet.

### struct PageInfo

```c
struct PageInfo
```

No docblock yet.

### struct PageDef

```c
struct PageDef
```

No docblock yet.

### struct DispVal

```c
struct DispVal
```

No docblock yet.

### struct GvVal

```c
struct GvVal
```

No docblock yet.

### struct ZoomBox

```c
struct ZoomBox
```

No docblock yet.

### struct StWindow

```c
struct StWindow
```

No docblock yet.

### struct SndToolState

```c
struct SndToolState
```

No docblock yet.

## Functions

### calcPitches

```c
void calcPitches(void);
```

Fills the pitch table for six octaves of twelve notes with eight fine steps each.

### getNote

```c
int getNote(u16 pitch);
```

Finds the note index whose pitch range holds a pitch value.

Parameters:

- `pitch`: Pitch value.

Returns: Note index, or the end of the table when none matches.

### setcursound

```c
void setcursound(int s);
```

Selects a sound in the tool and loads its envelope.

Parameters:

- `s`: Sound number.

### sounddataSave

```c
void sounddataSave(void);
```

Writes the edited sound definitions back to the sound data source file.

### menutick

```c
static void menutick(PageInfo *page, Menu *m);
```

Tick of the menu items of the sound tool pages.

Parameters:

- `page`: Page being ticked.
- `m`: Menu of the page.

### pagedrawbg

```c
void pagedrawbg(PageInfo *page, char *title);
```

Draws the background box and title of a sound tool page.

Parameters:

- `page`: Page being drawn.
- `title`: Title text.

### soundselectPageDraw

```c
void soundselectPageDraw(PageInfo *page);
```

Draws the sound select page.

Parameters:

- `page`: Page being drawn.

### soundselectPageTick

```c
void soundselectPageTick(PageInfo *page);
```

Tick of the sound select page that scrolls and picks a sound.

Parameters:

- `page`: Page being ticked.

### messagePageDraw

```c
static void messagePageDraw(void);
```

Draws the message page of the sound tool.

### defaultmessagetick

```c
static int defaultmessagetick(void);
```

Default message wait that ends on a button press.

Returns: 1 when a button was pressed, else 0.

### messagePageTick

```c
static void messagePageTick(void);
```

Ticks the message page and pops it when its wait function ends.

### startMessage

```c
void startMessage(char *msg, u32 col, int (*fn)(void));
```

Opens a message box page.

Parameters:

- `msg`: Message text.
- `col`: Packed text color.
- `fn`: Wait function that returns non zero to close, or null.

### envelopeDraw

```c
void envelopeDraw(FrontBox *box);
```

Draws the ADSR envelope of the current sound as a curve in a box.

Parameters:

- `box`: Box to draw into.

### adsrvalueDraw

```c
void adsrvalueDraw(FrontBox *box);
```

Draws the ADSR values of the current sound as text in a box.

Parameters:

- `box`: Box to draw into.

### mainPageDraw

```c
void mainPageDraw(PageInfo *page);
```

Draws the main page of the sound tool, with note, pitch and sound details.

Parameters:

- `page`: Page being drawn.

### mainPageTick

```c
static void mainPageTick(PageInfo *page);
```

Tick of the main sound tool page, handling sound choice and value edits.

Parameters:

- `page`: Page being ticked.

### soundtoolStart

```c
void soundtoolStart(void);
```

Opens the sound tool and shows its main page.

---

## Related

- Uses: [soundtool_layout](../../include/soundtool_layout.md)
- Used By: none
- Related Blobs: none
