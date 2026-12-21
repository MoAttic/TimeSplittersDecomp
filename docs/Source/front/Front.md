<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Preload) | [Up](Home) | [Next](FrontMpg)

# Front

Source: `src/front/front.c`

## Data

### struct GVDisp

```c
struct GVDisp
```

No docblock yet.

### struct GameVar

```c
struct GameVar
```

No docblock yet.

### struct Box

```c
struct Box
```

No docblock yet.

### struct PageDef

```c
struct PageDef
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

## Functions

### gvGetStringValue

```c
char *gvGetStringValue(GameVar *gv);
```

No docblock yet.

### gvSetValue

```c
void gvSetValue(GameVar *gv, int val);
```

No docblock yet.

### gvDispIndex

```c
int gvDispIndex(GVDisp *d, int val);
```

No docblock yet.

### frontGetPageSize

```c
void frontGetPageSize(Page *p, int *rect);
```

No docblock yet.

### frontGetBox

```c
Box *frontGetBox(Page *p, unsigned short id);
```

No docblock yet.

### frontControlsTick

```c
void frontControlsTick(int player);
```

No docblock yet.

### frontMouseTick

```c
void frontMouseTick(void);
```

No docblock yet.

### frontFocusTick

```c
void frontFocusTick(Page *p);
```

No docblock yet.

### frontRestart

```c
void frontRestart(void);
```

No docblock yet.

### frontReset

```c
void frontReset(void);
```

No docblock yet.

### frontSet

```c
void frontSet(int idx);
```

No docblock yet.

### frontGet

```c
FrontDef *frontGet(int idx);
```

No docblock yet.

### frontTick

```c
void frontTick(void);
```

No docblock yet.

### frontGfx

```c
void frontGfx(void);
```

No docblock yet.

### frontEnd

```c
void frontEnd(void);
```

No docblock yet.

### frontPageSet

```c
void frontPageSet(int idx, PageDef *page);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
