<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Debugmenu) | [Up](Home) | [Next](Menu)

# Ingame

Source: `src/menu/ingame.c`

## Data

### struct MenuPage

```c
struct MenuPage
```

No docblock yet.

### struct IgmItem

```c
struct IgmItem
```

No docblock yet.

### struct IgmParms

```c
struct IgmParms
```

No docblock yet.

### struct IgmPlayer

```c
struct IgmPlayer
```

No docblock yet.

### struct SavedControls

```c
struct SavedControls
```

No docblock yet.

### struct IgmControlConfig

```c
struct IgmControlConfig
```

No docblock yet.

### struct GameParms

```c
struct GameParms
```

No docblock yet.

### struct PageDef

```c
struct PageDef
```

No docblock yet.

### struct GameVar

```c
struct GameVar
```

No docblock yet.

### struct IgmWindow

```c
struct IgmWindow
```

No docblock yet.

### struct IgmFront

```c
struct IgmFront
```

No docblock yet.

### struct IgmFont

```c
struct IgmFont
```

No docblock yet.

### struct ControlItem

```c
struct ControlItem
```

No docblock yet.

### struct ControlList

```c
struct ControlList
```

No docblock yet.

### struct RankChr

```c
struct RankChr
```

No docblock yet.

### struct RankEntry

```c
struct RankEntry
```

No docblock yet.

### struct ControlBox

```c
struct ControlBox
```

No docblock yet.

## Functions

### topmenuTick

```c
void topmenuTick(MenuPage *page);
```

No docblock yet.

### topmenuGfx

```c
void topmenuGfx(MenuPage *page);
```

No docblock yet.

### inPage

```c
void inPage(int player, IgmItem *item);
```

No docblock yet.

### outPage

```c
void outPage(int player, IgmItem *item);
```

No docblock yet.

### ingame_menutick

```c
void ingame_menutick(MenuPage *page, void *menu);
```

No docblock yet.

### drawRankingsTable

```c
void drawRankingsTable(int cur);
```

No docblock yet.

### controlOnChange

```c
void controlOnChange(GameVar *var);
```

No docblock yet.

### setupControlItems

```c
static inline void setupControlItems(void);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
