<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Mcseq) | [Up](Home) | [Next](Textbox)

# Menus

Source: `src/front/menus.c`

## Data

### struct Box

```c
struct Box
```

No docblock yet.

### struct Page

```c
struct Page
```

No docblock yet.

### struct FrontDef

```c
struct FrontDef
```

No docblock yet.

### struct MenuItem

```c
struct MenuItem
```

No docblock yet.

### struct MenuList

```c
struct MenuList
```

No docblock yet.

### struct Menu

```c
struct Menu
```

No docblock yet.

### struct MenuFont

```c
struct MenuFont
```

No docblock yet.

### struct MenuWindow

```c
struct MenuWindow
```

No docblock yet.

### struct MenuChoice

```c
struct MenuChoice
```

No docblock yet.

### struct MenuVariable

```c
struct MenuVariable
```

No docblock yet.

## Functions

### makebox

```c
void makebox(Box *b, short x, short y, short w, short h, unsigned short id, unsigned char flags, void (*gfx)(void *));
```

No docblock yet.

### std_drawmenuitemtext

```c
void std_drawmenuitemtext(Box *b);
```

No docblock yet.

### draw_slider

```c
void draw_slider(int x, int y, int value, int max, int enabled);
```

No docblock yet.

### draw_menuitem

```c
void draw_menuitem(void *arg);
```

No docblock yet.

### std_menugetmargins

```c
void std_menugetmargins(MenuItem *it, int n, short x, short *margins);
```

No docblock yet.

### std_menuitemmake

```c
void std_menuitemmake(Box *b, short *p, MenuItem *it);
```

No docblock yet.

### std_menulistmake

```c
int std_menulistmake(Box *start, MenuList *menu);
```

No docblock yet.

### std_menumake

```c
int std_menumake(Box *b, Menu *m);
```

No docblock yet.

### menuitem

```c
MenuItem *menuitem(Menu *m, unsigned short id);
```

No docblock yet.

### menuitemGetSelect

```c
MenuItem *menuitemGetSelect(Menu *m);
```

No docblock yet.

### menuitemSelect

```c
void menuitemSelect(Menu *m, unsigned short id);
```

No docblock yet.

### menuitemHighlight

```c
void menuitemHighlight(Page *p);
```

No docblock yet.

### isinlist

```c
MenuList *isinlist(Menu *m, unsigned short id);
```

No docblock yet.

### std_menutick

```c
void std_menutick(Page *p, Menu *m);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
