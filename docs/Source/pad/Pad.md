<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Ob) | [Up](Home) | [Next](Player)

# Pad

Source: `src/pad/pad.c`

## Data

### struct Pad

```c
struct Pad
```

No docblock yet.

### struct Link

```c
struct Link
```

No docblock yet.

### struct Route

```c
struct Route
```

No docblock yet.

### struct GameParms

```c
struct GameParms
```

No docblock yet.

### struct Hall

```c
struct Hall
```

No docblock yet.

### struct PadPlayer

```c
struct PadPlayer
```

No docblock yet.

### struct PiWindow

```c
struct PiWindow
```

No docblock yet.

### struct PadTile

```c
struct PadTile
```

No docblock yet.

### struct Plug

```c
struct Plug
```

No docblock yet.

### struct TileLink

```c
struct TileLink
```

No docblock yet.

### struct PadPreload

```c
struct PadPreload
```

No docblock yet.

## Functions

### padFileInName

```c
char *padFileInName(void);
```

No docblock yet.

### padFileOutName

```c
char *padFileOutName(void);
```

No docblock yet.

### padMake

```c
void padMake(void);
```

No docblock yet.

### padPreload

```c
void padPreload(void);
```

No docblock yet.

### padRestart

```c
void padRestart(void);
```

No docblock yet.

### padReset

```c
void padReset(void);
```

No docblock yet.

### padEnd

```c
void padEnd(void);
```

No docblock yet.

### padOnePadLabelGfx

```c
void padOnePadLabelGfx(void);
```

No docblock yet.

### padOnePadLabelExtrefGfx

```c
void padOnePadLabelExtrefGfx(void);
```

No docblock yet.

### padPadExtrefGfx

```c
void padPadExtrefGfx(void);
```

No docblock yet.

### padOnePadGfx

```c
void padOnePadGfx(void);
```

No docblock yet.

### padDrawLineGfx

```c
void padDrawLineGfx(void);
```

No docblock yet.

### padOneLinkGfx

```c
void padOneLinkGfx(void);
```

No docblock yet.

### printpadinfo

```c
void printpadinfo(Pad *p);
```

No docblock yet.

### generatepad

```c
void generatepad(Pad *p);
```

No docblock yet.

### createpad

```c
void createpad(void);
```

No docblock yet.

### deletelink

```c
void deletelink(Link *l);
```

No docblock yet.

### deletepad

```c
void deletepad(Pad *p);
```

No docblock yet.

### newlink

```c
Link *newlink(void);
```

No docblock yet.

### findlink

```c
Link *findlink(Pad *p1, Pad *p2);
```

No docblock yet.

### padGetLinkNum

```c
int padGetLinkNum(int extref1, int extref2);
```

No docblock yet.

### findpadslinked2pad

```c
int findpadslinked2pad(int pad, int *out, int max);
```

No docblock yet.

### padvalid

```c
int padvalid(Pad *p);
```

No docblock yet.

### createlink

```c
void createlink(Pad *p1, Pad *p2);
```

No docblock yet.

### counthallpads

```c
int counthallpads(int hall);
```

No docblock yet.

### padFlagsToString

```c
char *padFlagsToString(int flags, int n, char *buf);
```

No docblock yet.

### padTogglePadFlag

```c
void padTogglePadFlag(Pad *p, int flag);
```

No docblock yet.

### padInfoGfx

```c
void padInfoGfx(Pad *p);
```

No docblock yet.

### padDisplayPads

```c
void padDisplayPads(void);
```

No docblock yet.

### padGfx

```c
void padGfx(void);
```

No docblock yet.

### padNumFromExtref

```c
int padNumFromExtref(int extref);
```

No docblock yet.

### linkEnable

```c
void linkEnable(int idx);
```

No docblock yet.

### linkDisable

```c
void linkDisable(int idx);
```

No docblock yet.

### findTwinPlugPad

```c
int findTwinPlugPad(float *pos, int flags, int hall);
```

No docblock yet.

### padLinkTileSetPads

```c
void padLinkTileSetPads(void);
```

No docblock yet.

### padAddTilePads

```c
void padAddTilePads(int *data, float *matrix, PadTile *tile);
```

No docblock yet.

### padLoad

```c
void padLoad(char *name);
```

No docblock yet.

### padSetRoomNums

```c
void padSetRoomNums(void);
```

No docblock yet.

### padCheckLinks

```c
void padCheckLinks(void);
```

No docblock yet.

### padSave

```c
void padSave(void);
```

No docblock yet.

### editTranslate

```c
void editTranslate(float *v);
```

No docblock yet.

### editRotate

```c
void editRotate(float *rot);
```

No docblock yet.

### hr_initroutes

```c
void hr_initroutes(void);
```

No docblock yet.

### hr_addroute

```c
void hr_addroute(int parent, int pad, int dest, float g, float f);
```

No docblock yet.

### hr_findroute

```c
int hr_findroute(int *head, int dest);
```

No docblock yet.

### hr_findroutetohall

```c
int hr_findroutetohall(int *head, int hall);
```

No docblock yet.

### hr_deleteroute

```c
void hr_deleteroute(int *head, int r);
```

No docblock yet.

### hr_calcestcost

```c
float hr_calcestcost(int from, int to);
```

No docblock yet.

### hr_calclinkcost

```c
float hr_calclinkcost(int *link);
```

No docblock yet.

### hr_addnewroutes

```c
int hr_addnewroutes(int parent, int pad, float cost);
```

No docblock yet.

### hallrouteCalc

```c
int hallrouteCalc(int from, int to, int *out, int max);
```

No docblock yet.

### r_initroutes

```c
void r_initroutes(void);
```

No docblock yet.

### r_addroute

```c
void r_addroute(int parent, int pad, int dest, float g, float f);
```

No docblock yet.

### r_findroute

```c
int r_findroute(int *head, int dest);
```

No docblock yet.

### r_deleteroute

```c
void r_deleteroute(int *head, int r);
```

No docblock yet.

### r_calcestcost

```c
float r_calcestcost(int from, int to);
```

No docblock yet.

### r_calclinkcost

```c
float r_calclinkcost(int *link);
```

No docblock yet.

### r_addnewroutes

```c
int r_addnewroutes(int parent, int pad, float cost);
```

No docblock yet.

### routeCalc

```c
int routeCalc(int from, int to, int *out, int max);
```

No docblock yet.

### closestpad

```c
int closestpad(float *pos, float mindist);
```

No docblock yet.

### closestpadinlist

```c
int closestpadinlist(float *pos, int n, int *list);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
