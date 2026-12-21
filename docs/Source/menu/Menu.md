<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Ingame) | [Up](Home) | [Next](Move)

# Menu

Source: `src/menu/menu.c`

## Data

### struct MenuItem

```c
struct MenuItem
```

No docblock yet.

### struct Menu

```c
struct Menu
```

No docblock yet.

### struct Player

```c
struct Player
```

No docblock yet.

### struct Window

```c
struct Window
```

No docblock yet.

## Functions

### toggledebug

```c
void toggledebug(void);
```

No docblock yet.

### focusnext

```c
void focusnext(void);
```

No docblock yet.

### focusprev

```c
void focusprev(void);
```

No docblock yet.

### istext

```c
int istext(unsigned int ptr);
```

No docblock yet.

### gettextfromfunction

```c
void *gettextfromfunction(void *(*fn)(MenuItem *), MenuItem *it);
```

No docblock yet.

### menuitemCalcSize

```c
void menuitemCalcSize(MenuItem *it, int *sz);
```

No docblock yet.

### menuitemCalcPos

```c
int menuitemCalcPos(int align, int x, int sz, int r1, int r2);
```

No docblock yet.

### menuitemInit

```c
void menuitemInit(MenuItem *it);
```

No docblock yet.

### menuStart

```c
void menuStart(Menu *m);
```

No docblock yet.

### menuEnd

```c
void menuEnd(void);
```

No docblock yet.

### menuTick

```c
void menuTick(void);
```

No docblock yet.

### menuitemGfx

```c
void menuitemGfx(MenuItem *it);
```

No docblock yet.

### menuGfx

```c
void menuGfx(void);
```

No docblock yet.

### menuDefMsgWaitFunc

```c
void menuDefMsgWaitFunc(void);
```

No docblock yet.

### menuStartMessage

```c
void menuStartMessage(char *msg, void (*tick)(void));
```

No docblock yet.

### menuEndMessage

```c
void menuEndMessage(void);
```

No docblock yet.

### menuTextBoxGfx

```c
void menuTextBoxGfx(void);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
