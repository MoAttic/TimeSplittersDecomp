<!-- cakeunbake:generated, do not edit by hand -->

[Prev](MmMain) | [Up](Home) | [Next](MmObjs)

# MmMenus

Source: `src/mapmaker/mm_menus.c`

## Data

### struct ZoomBox

```c
struct ZoomBox
```

No docblock yet.

### struct FrontBox

```c
struct FrontBox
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

### struct GvVal

```c
struct GvVal
```

No docblock yet.

### struct PageInfo

```c
struct PageInfo
```

No docblock yet.

### struct FrontState

```c
struct FrontState
```

No docblock yet.

### struct WindowInfo

```c
struct WindowInfo
```

No docblock yet.

### struct MmTextBox

```c
struct MmTextBox
```

No docblock yet.

### struct TextBox

```c
struct TextBox
```

No docblock yet.

### struct MenuChoice

```c
struct MenuChoice
```

No docblock yet.

### struct MenuValue

```c
struct MenuValue
```

No docblock yet.

### struct IBx

```c
struct IBx
```

No docblock yet.

### struct IIt

```c
struct IIt
```

No docblock yet.

### struct IPt

```c
struct IPt
```

No docblock yet.

### struct MenuList

```c
struct MenuList
```

No docblock yet.

### struct MenuLayout

```c
struct MenuLayout
```

No docblock yet.

### struct MmStr12

```c
struct MmStr12
```

No docblock yet.

### struct MapFileMenu

```c
struct MapFileMenu
```

No docblock yet.

### struct FileBox

```c
struct FileBox
```

No docblock yet.

### struct PadObject

```c
struct PadObject
```

No docblock yet.

### struct PadItem

```c
struct PadItem
```

No docblock yet.

### struct PadInfo

```c
struct PadInfo
```

No docblock yet.

### struct ItemDef

```c
struct ItemDef
```

No docblock yet.

## Functions

### mmExitMenu

```c
void mmExitMenu(PageInfo *page);
```

No docblock yet.

### drawmenuitemtext

```c
void drawmenuitemtext(TextBox *box);
```

No docblock yet.

### draw_mi

```c
void draw_mi(void *ptr);
```

No docblock yet.

### menuitemmake

```c
void menuitemmake(IBx *b, IPt *p, IIt *it);
```

No docblock yet.

### menulistmake

```c
int menulistmake(IBx *boxes, MenuList *m);
```

No docblock yet.

### menumake

```c
int menumake(void *boxes, void *m);
```

No docblock yet.

### menutick

```c
static void menutick(PageInfo *page, void *m);
```

No docblock yet.

### pagebackgroundGfx

```c
static void pagebackgroundGfx(PageInfo *page);
```

No docblock yet.

### mmGetTuneNum

```c
int mmGetTuneNum(void);
```

No docblock yet.

### mmSetTuneNum

```c
void mmSetTuneNum(int tune);
```

No docblock yet.

### messageGetState

```c
int messageGetState(void);
```

No docblock yet.

### message_pageDraw

```c
void message_pageDraw(void);
```

No docblock yet.

### defaultmessagetick

```c
int defaultmessagetick(void);
```

No docblock yet.

### message_pageTick

```c
void message_pageTick(void);
```

No docblock yet.

### mmStartMessage

```c
void mmStartMessage(unsigned char *msg, int colour, int (*func)(void));
```

No docblock yet.

### settings_pageTick

```c
void settings_pageTick(PageInfo *page);
```

No docblock yet.

### mmenterdesc_pageDraw

```c
void mmenterdesc_pageDraw(PageInfo *page);
```

No docblock yet.

### mmenterdesc_pageTick

```c
void mmenterdesc_pageTick(PageInfo *page);
```

No docblock yet.

### mapsettings_pageTick

```c
void mapsettings_pageTick(PageInfo *page);
```

No docblock yet.

### testmap_pageDraw

```c
void testmap_pageDraw(PageInfo *page);
```

No docblock yet.

### testmap_pageTick

```c
void testmap_pageTick(PageInfo *page);
```

No docblock yet.

### mapnameedit_pageDraw

```c
void mapnameedit_pageDraw(PageInfo *page);
```

No docblock yet.

### mapnameedit_pageTick

```c
void mapnameedit_pageTick(PageInfo *page);
```

No docblock yet.

### confirmyesno

```c
int confirmyesno(void);
```

No docblock yet.

### CircleYesTriangleNo

```c
int CircleYesTriangleNo(void);
```

No docblock yet.

### updateDir

```c
void updateDir(int a);
```

No docblock yet.

### mapfile_pageDraw

```c
void mapfile_pageDraw(PageInfo *page);
```

No docblock yet.

### mapfile_pageTick

```c
void mapfile_pageTick(PageInfo *page);
```

No docblock yet.

### mmStartMainMenu

```c
void mmStartMainMenu(void);
```

No docblock yet.

### exitmapmaker

```c
void exitmapmaker(void);
```

No docblock yet.

### quitconfirmfunc

```c
int quitconfirmfunc(void);
```

No docblock yet.

### clearmapconfirmfunc

```c
int clearmapconfirmfunc(void);
```

No docblock yet.

### menu_pageDrawAfter

```c
void menu_pageDrawAfter(PageInfo *page);
```

No docblock yet.

### mmmain_pageTick

```c
void mmmain_pageTick(PageInfo *page);
```

No docblock yet.

### rollmenumake

```c
int rollmenumake(IBx *b, MenuLayout *menu, u16 id, int single);
```

No docblock yet.

### padact_pageDraw

```c
void padact_pageDraw(PageInfo *page);
```

No docblock yet.

### padact_pageTick

```c
void padact_pageTick(PageInfo *page);
```

No docblock yet.

---

## Related

- Uses: [MmFiles](MmFiles)
- Used By: none
- Related Blobs: none
