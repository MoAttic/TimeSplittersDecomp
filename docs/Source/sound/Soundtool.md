<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Sound) | [Up](Home) | [Next](Streamrpc)

# Soundtool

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

### struct FrontState

```c
struct FrontState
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

No docblock yet.

### getNote

```c
int getNote(u16 pitch);
```

No docblock yet.

### setcursound

```c
void setcursound(int s);
```

No docblock yet.

### sounddataSave

```c
void sounddataSave(void);
```

No docblock yet.

### menutick

```c
static void menutick(PageInfo *page, Menu *m);
```

No docblock yet.

### pagedrawbg

```c
void pagedrawbg(PageInfo *page, char *title);
```

No docblock yet.

### soundselect_pageDraw

```c
void soundselect_pageDraw(PageInfo *page);
```

No docblock yet.

### soundselect_pageTick

```c
void soundselect_pageTick(PageInfo *page);
```

No docblock yet.

### message_pageDraw

```c
static void message_pageDraw(void);
```

No docblock yet.

### defaultmessagetick

```c
static int defaultmessagetick(void);
```

No docblock yet.

### message_pageTick

```c
static void message_pageTick(void);
```

No docblock yet.

### startMessage

```c
void startMessage(char *msg, u32 col, int (*fn)(void));
```

No docblock yet.

### envelope_draw

```c
void envelope_draw(FrontBox *box);
```

No docblock yet.

### adsrvalue_draw

```c
void adsrvalue_draw(FrontBox *box);
```

No docblock yet.

### main_pageDraw

```c
void main_pageDraw(PageInfo *page);
```

No docblock yet.

### main_pageTick

```c
static void main_pageTick(PageInfo *page);
```

No docblock yet.

### soundtoolStart

```c
void soundtoolStart(void);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
