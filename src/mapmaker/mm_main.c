/* TimeSplitters (USA) v2.00, mapmaker/mm_main.c. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int w;
    int h;
    int numlevels;
    u8 *cells;
} MmTileDef;

typedef struct MmObj {
    int unk0;
    u32 flags;
    int unk8;
    int x;
    int z;
    int level;
    int dir;
    int unk1c[2];
    MmTileDef *defs[4];
    int unk34;
    struct MmObj *next;
} MmObj;

typedef struct {
    int pad0[13];
    void *items;
} MmObjItems;

#if defined(VERSION_US_1_1) || defined(VERSION_EU)
__asm__(".include \"asm/data/mapmaker/mm_main.c.0/sdata.s\"");
extern void *mmtempbuffer;
extern int editmode;
extern unsigned int editflags;
extern int editlevel;
extern int otherlevel;
extern int warnlevel;
extern int select_box;
extern int mapcost;
extern int flyingobjcost;
extern int highlightobj;
extern MmObj *usedobj;
extern MmObj *mmcellobject;
#else
void *mmtempbuffer = 0;
int editmode = 0;
unsigned int editflags = 0;
int editlevel = 0;
int otherlevel = 0;
int warnlevel = 0;
int select_box = 0;
int mapcost = 0;
int flyingobjcost = 0;
int highlightobj = 0;
MmObj *usedobj = 0;
MmObj *mmcellobject = 0;
#endif
extern char mapname[];
extern char mapdesc[];
extern int nummapobjects;
typedef struct {
    u8 pad0[28];
    u8 r;
    u8 g;
    u8 pad1e[2];
    int light;
} MmTileLight;

typedef struct {
    u8 pad[32];
    int mouse_x;
    int mouse_y;
} MmMainFront;

int joyNewBut(int player);
void mmFreeItem(MmObj *obj, void *item);
void mmDoPaste(void);
void mmFreeObject(MmObj *obj);
int mmMapCost(void);
int mmItemListCount(void *list, int type);

extern MmMainFront *front;
extern MmObj *mapobjects;
#if defined(VERSION_US_1_1) || defined(VERSION_EU)
extern int lasso_x;
extern int lasso_y;
extern int lassocount;
extern int savemouse_x;
extern int savemouse_y;
#else
int lasso_x = 0;
int lasso_y = 0;
int lassocount = 0;
int savemouse_x = 0;
int savemouse_y = 0;
#endif
void mmClearObjects(void);
void *memAlloc(int size, int align);
void *memset(void *dst, int c, unsigned int n);
void mmDialogsMake(void);
void zoomtilePreload(void);
void zoomboxPreload(void);
void guiPreload(void);
void mmfilePreloadBuiltinMaps(void);
int mmSaveMapFile(void *buf, int flag);
void mmLoadMapFile(void *buf, int flag);
int mmBackupMap(void);
void mmFreeSingleObject(MmObj *obj);
int mmObjCount(int flag);
int mmItemCount(int flag);

#ifdef VERSION_US_1_1
__asm__(
    ".pushsection .rodata,\"a\",@progbits\n"
    ".globl mmItemGroupStrings\n"
    ".set mmItemGroupStrings, . + 0x1c8\n"
    ".globl mmGmStr916\n"
    ".set mmGmStr916, . + 0xe8\n"
    ".globl mmGmStr918\n"
    ".set mmGmStr918, . + 0x118\n"
    ".globl mmGmStr917\n"
    ".set mmGmStr917, . + 0x158\n"
    ".popsection"
);
#endif
__asm__(".include \"asm/data/mapmaker/mm_main.c.0/rodata.s\"");
__asm__(".include \"asm/data/mapmaker/mm_main.c.0/lit4.s\"");

MmObj *mmCheckObject(int x, int z) {
    MmObj *o;
    for (o = mapobjects; o; o = o->next) {
        MmTileDef *d;
        u32 wl, hl, dx, dz;
        if (o->unk0 != 1) continue;
        d = o->defs[o->dir];
        if ((u32)(editlevel - o->level) >= (u32)d->numlevels) continue;
        wl = d->w << 21;
        hl = d->h << 21;
        dx = x - o->x;
        if (dx < wl) {
            dz = z - o->z;
            if (dz < hl) {
                if (d->cells[((int)dz >> 21) * d->w + ((int)dx >> 21)]) break;
            }
        }
    }
    return o;
}
__asm__(".include \"asm/fn/mmCellBits.s\"");
__asm__(".include \"asm/fn/mmObjectUnderCursor.s\"");
__asm__(".include \"asm/fn/mmCheckPlacement.s\"");
__asm__(".include \"asm/fn/mmFindLassoed.s\"");

void mmClearLassoed(void) {
    MmObj *obj = mapobjects;
    while (obj != 0) {
        obj->flags &= ~1;
        obj = obj->next;
    }
    lassocount = 0;
}

void mmCenterFlyingObj(void) {
    MmObj *head = usedobj;
    if (head != 0 && head->unk0 == 1) {
        int minz = 0x7fffffff;
        int minx = 0x7fffffff;
        int maxz = 0x80000000;
        int maxx = 0x80000000;
        MmObj *obj = head;
        int cx, cz;
        while (obj != 0) {
            MmTileDef *def = obj->defs[obj->dir];
            if (obj->x < minx) {
                minx = obj->x;
            }
            if (obj->z < minz) {
                minz = obj->z;
            }
            if (obj->x + (def->w << 21) > maxx) {
                maxx = obj->x + (def->w << 21);
            }
            if (obj->z + (def->h << 21) > maxz) {
                maxz = obj->z + (def->h << 21);
            }
            obj = obj->next;
        }
        cx = ((maxx + minx) >> 1) & 0xffe00000;
        cz = ((maxz + minz) >> 1) & 0xffe00000;
        for (obj = head; obj != 0; obj = obj->next) {
            obj->x -= cx;
            obj->z -= cz;
        }
    }
}

void mmDeleteAllMarked(void) {
    MmObj *obj;
    mmBackupMap();
    obj = mapobjects;
    while (obj != 0) {
        MmObj *next = obj->next;
        if (obj->flags != 0) {
            mmFreeSingleObject(obj);
        }
        obj = next;
    }
    lassocount = 0;
}

__asm__(".include \"asm/fn/mmDoCopy.s\"");
__asm__(".include \"asm/fn/mmDoPaste.s\"");

void mmSetTileLight(MmTileLight *t, u8 r, u8 g, int light) {
    t->r = r;
    t->light = light;
    t->g = g;
}


extern float lighthue;
extern float lightsaturation;
extern float lightvolume;
void mmSetLightFromRGB(u32 col) {
    float r = ((col >> 23) & 0xfe) * 0.00390625f;
    float g = ((col >> 15) & 0xfe) * 0.00390625f;
    float b = ((col >> 7) & 0xfe) * 0.00390625f;
    float max, min, delta;
    max = r < g ? g : r;
    max = max < b ? b : max;
    min = g < r ? g : r;
    min = b < min ? b : min;
    lightvolume = max;
    if (max == 0.0f) {
        lightsaturation = 0.0f;
    } else {
        lightsaturation = (max - min) / max;
    }
    if (lightsaturation == 0.0f) {
        lighthue = 0.0f;
        return;
    }
    delta = max - min;
    if (max == r) {
        lighthue = (g - b) / delta;
    } else if (max == g) {
        lighthue = (b - r) / delta + 2.0f;
    } else if (max == b) {
        lighthue = (r - g) / delta + 4.0f;
    }
    lighthue *= 60.0f;
    if (lighthue < 0.0f) {
        lighthue += 360.0f;
    }
}
void mmClearMap(void) {
    mmClearObjects();
    mapname[0] = 0;
    mapdesc[0] = 0;
    highlightobj = 0;
    nummapobjects = 0;
    mapobjects = 0;
}
extern int m_x, m_y, m_w, m_h;
void mmPanWindow(int dx, int dy);
void mmClampView(void) {
    int cx = m_x + m_w / 2;
    int cy = m_y + m_h / 2;
    if (cx < -0x2800000) {
        mmPanWindow(-0x2800000 - cx, 0);
    } else if (cx > 0x2800000) {
        mmPanWindow(0x2800000 - cx, 0);
    }
    if (cy < -0x2800000) {
        mmPanWindow(0, -0x2800000 - cy);
    } else if (cy > 0x2800000) {
        mmPanWindow(0, 0x2800000 - cy);
    }
}
__asm__(".include \"asm/fn/mmMapViewHelp.s\"");
void mmClampMouse(int *rect) {
    if (front->mouse_x < rect[2]) {
        front->mouse_x = rect[2];
    } else if (front->mouse_x > rect[3]) {
        front->mouse_x = rect[3];
    }
    if (front->mouse_y < rect[0]) {
        front->mouse_y = rect[0];
    } else if (front->mouse_y > rect[1]) {
        front->mouse_y = rect[1];
    }
}
void mmUpdateMapCost(void) {
    MmObj *obj;
    mapcost = mmMapCost();
    flyingobjcost = 0;
    if (usedobj != 0) {
        obj = usedobj;
        do {
            flyingobjcost += obj->unk8;
            if (obj->unk0 == 1 && ((MmObjItems *)obj)->items != 0) {
                flyingobjcost += mmItemListCount(((MmObjItems *)obj)->items, -1);
            }
            obj = obj->next;
        } while (obj != 0);
    }
    if (mapcost + flyingobjcost > 5000) {
        editflags |= 0x400000;
    } else {
        editflags &= ~0x400000;
    }
}
int confirmPasteTileNoItems(void) {
    if (joyNewBut(0) & 0x40) {
        MmObj *obj = usedobj;
        while (obj != 0) {
            while (((MmObjItems *)obj)->items != 0) {
                mmFreeItem(obj, ((MmObjItems *)obj)->items);
            }
            obj = obj->next;
        }
        front->mouse_x = savemouse_x;
        front->mouse_y = savemouse_y;
        mmDoPaste();
        return 1;
    }
    if (joyNewBut(0) & 0x10) {
        mmFreeObject(usedobj);
        usedobj = 0;
        return 2;
    }
    return 0;
}
__asm__(".include \"asm/fn/mapmakerTick.s\"");

int mmWriteChunk(u8 *base, int off, int a, int b) {
    u8 *p = base + off;
    *(int *)(p + 0) = a;
    *(int *)(p + 4) = b;
    return off + 8;
}

__asm__(".include \"asm/fn/mmMakeSeals.s\"");

typedef struct MmItemN {
    u16 unk0;
    u16 type;
    struct MmItemN *next;
} MmItemN;
extern int *languages[];
extern int cur_language;
#ifdef VERSION_US_1_1
extern char mmGmStr916[], mmGmStr917[], mmGmStr918[];
#define GMMSG(n) ((int)mmGmStr##n)
#else
#define GMMSG(n) languages[cur_language][n]
#endif
void mmStartMessage(int msg, int col, int x);
int mmCheckGameModes(int flags) {
    int A[4];
    int B[4];
    int res = 4;
    int a = 0, b = 0;
    int msg = 0;
    int i, count;
    MmObj *o;
    for (o = mapobjects; o; o = o->next) {
        if (o->unk0 == 1) {
            MmItemN *it;
            for (it = *(MmItemN **)((char *)o + 52); it; it = it->next) {
                switch (it->type) {
                case 14: a++; break;
                case 15: b++; break;
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        A[i] = mmItemCount(i + 1);
        B[i] = mmItemCount(i + 5);
    }
    if (a == 1) res = 5;
    else if (flags & 1) msg = GMMSG(916);
    count = 0;
    for (i = 0; i < 4; i++) {
        if (A[i] && B[i]) count++;
    }
    if (count >= 2) res |= 2;
    else if (flags & 2) msg = GMMSG(918);
    if (count >= 2 && b > 0) res |= 0x10;
    else if (flags & 0x10) msg = GMMSG(917);
    if (msg) mmStartMessage(msg, 0x6464647f, 0);
    return res;
}

int mmCalcFileSize(void) {
    int n = mmObjCount(1) * 36 + 204;
    return n + (mmItemCount(-1) << 2);
}

__asm__(".include \"asm/fn/mmSaveMapFile.s\"");
__asm__(".include \"asm/fn/mmLoadMapFile.s\"");
int mmBackupMap(void) {
    int size = mmSaveMapFile(mmtempbuffer, 1);
    if (size >= 8189) {
        editflags &= ~0x100;
        return 0;
    }
    if (size > 0) {
        editflags |= 0x1100;
    } else {
        memset(mmtempbuffer, 0, 8188);
        editflags &= ~0x100;
    }
    return 1;
}

void mmUndoMap(void) {
    mmLoadMapFile(mmtempbuffer, 1);
    editflags = (editflags & ~0x100) | 0x1000;
}

void mapmakerMake(void) {
    mmtempbuffer = memAlloc(8192, 2);
    memset(mmtempbuffer, 0, 8192);
    editflags = 0;
    mmDialogsMake();
}

void mapmakerPreload(void) {
    zoomtilePreload();
    zoomboxPreload();
    guiPreload();
    mmfilePreloadBuiltinMaps();
}

__asm__(".include \"asm/fn/mapmakerReset.s\"");

void mapmakerEnd(void) {
}
