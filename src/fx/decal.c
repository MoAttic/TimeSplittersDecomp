/* TimeSplitters (USA) v2.00, fx/decal.c. */

typedef unsigned char u8;

typedef struct {
    int unk0[2];
    int type;
    int room;
} PropRoom;

typedef struct {
    unsigned char pad0[244];
    void *prop;
} DecalCreateTarget;

typedef struct {
    int unk0;
    DecalCreateTarget *target;
    unsigned char pad8[36];
} DecalCreateItem;

#ifdef VERSION_US_1_1
typedef struct {
    unsigned char pad0[188];
    int room;
    int group;
    unsigned char padc4[4];
    void *prop;
    float alpha;
    unsigned char padcc[4];
} Decal;
#else
typedef struct Decal {
    unsigned char pad0[192];
    struct Decal *next;
    struct Decal *prev;
    unsigned char padc8[4];
    int room;
    int unkd0;
    unsigned char padd4[4];
    void *prop;
    float unkdc;
    float alpha;
    unsigned char pade4[12];
} Decal;
#endif

extern int restart;
extern Decal *s_Decals;
extern int s_MovingPropRoom;
extern int s_MaxNumDecals;
extern DecalCreateItem s_DecalCreateList[];
extern Decal *s_pDecalDrawList[];
#ifdef VERSION_US_1_1
extern int s_DecalsToGroup;
extern int s_NextDecal[];
#endif

/* Return type unconfirmed: decalRemoveDecal ends with a jal to this function and then returns, and this
   compiler makes that sequence only when the call's value is returned; otherwise it makes a tail call. */
int decalRemoveFromDrawList(Decal *d);
int dlSetZB(int zb);
void dlSetBlend(int mode);
void dlSetDitherMatrix(int mode);
void decalDraw(Decal *d, float alpha);
void decalRestart(void);
void *memAlloc(int size, int align);
extern void *memset(void *s, int c, unsigned int n);

typedef struct {
    int id;
    float f;
    char *name;
} DecalTex;

extern DecalTex s_DecalTextures[];
void preloadAddTexName(char *name, int flag);

__asm__(".include \"asm/data/fx/decal.c.0/data.s\"");
__asm__(".include \"asm/data/fx/decal.c.0/rodata.s\"");
__asm__(".include \"asm/data/fx/decal.c.0/lit4.s\"");
__asm__(".include \"asm/data/fx/decal.c.0/sdata.s\"");
__asm__(".include \"asm/data/fx/decal.c.0/bss.s\"");

void decalPreload(void) {
    int i;
    for (i = 0; i < 12; i++) {
        preloadAddTexName(s_DecalTextures[i].name, 0);
    }
}
#ifdef VERSION_US_1_1
__asm__(".include \"asm/fn/decalRestart.s\"");
#else
extern int bgNumRooms;
extern int s_NumGroups;
extern int s_DecalsToGroup;
extern int s_NextDecal[];
extern int s_DecalCreateListRead;
extern int s_DecalCreateListWrite;
typedef struct {
    unsigned char pad0[20];
    int tex;
} DecalTexName;
DecalTexName *preloadGetTexName(char *name);
void decalRestart(void) {
    int i;
    s_MovingPropRoom = bgNumRooms;
    s_NumGroups = (bgNumRooms + 8) / 8;
    if (s_NumGroups < 1) {
        s_NumGroups = 1;
    }
    s_DecalsToGroup = s_MaxNumDecals / s_NumGroups;
    if (s_DecalsToGroup > 75) {
        s_DecalsToGroup = 75;
    }
    for (i = 0; i < s_NumGroups; i++) {
        s_NextDecal[i] = 0;
    }
    for (i = 211; i >= 0; i--) {
        s_pDecalDrawList[i] = 0;
    }
    for (i = 0; i < s_MaxNumDecals; i++) {
        s_Decals[i].room = -1;
        s_Decals[i].next = 0;
        s_Decals[i].prev = 0;
        s_Decals[i].unkd0 = 0;
    }
    for (i = 0; i < 12; i++) {
        s_DecalTextures[i].id = preloadGetTexName(s_DecalTextures[i].name)->tex;
    }
    for (i = 14; i >= 0; i--) {
        s_DecalCreateList[i].target = 0;
    }
    s_DecalCreateListRead = 0;
    s_DecalCreateListWrite = 0;
}
#endif
#ifdef VERSION_US_1_1
void decalReset(void) {
    s_Decals = memAlloc(500 * sizeof(Decal), 1);
    memset(s_Decals, 0, 500 * sizeof(Decal));
    decalRestart();
}
#else
__asm__(".include \"asm/fn/decalReset.s\"");
#endif
void decalEnd(void) {
    if (!restart) {
        s_Decals = 0;
    }
}
__asm__(".include \"asm/fn/decalClipToPoly.s\"");

int decalGetRoomFromProp(PropRoom *p) {
    return (p->type == 256) ? s_MovingPropRoom : p->room;
}

#ifndef VERSION_US_1_1
__asm__(".include \"asm/fn/decalAddToDrawList.s\"");
int decalRemoveFromDrawList(Decal *d) {
    if (d->next == 0 && d->prev == 0) {
        if (d->unkd0 > 0 && s_pDecalDrawList[d->unkd0] == d) {
            s_pDecalDrawList[d->unkd0] = 0;
        }
    } else if (d->prev == 0) {
        s_pDecalDrawList[d->unkd0] = d->next;
        d->next->prev = 0;
        d->next = 0;
    } else if (d->next == 0) {
        d->prev->next = 0;
        d->prev = 0;
    } else {
        d->next->prev = d->prev;
        d->prev->next = d->next;
        d->prev = 0;
        d->next = 0;
    }
    d->unkd0 = 0;
}
#endif
__asm__(".include \"asm/fn/decalAddNewDecal.s\"");
__asm__(".include \"asm/fn/decalNewDecalMain.s\"");
__asm__(".include \"asm/fn/decalNewDecal.s\"");
__asm__(".include \"asm/fn/decalGetBulletTexScaleCol.s\"");
__asm__(".include \"asm/fn/decalNewGlassDecal.s\"");
#ifdef VERSION_US_1_1
/* With an int return type $2 stays live at the return, and the compiler no longer fills the delay slot as the
   program does. */
void decalRemoveDecal(int idx) {
    if (idx >= 0) {
        s_Decals[idx].room = -1;
    }
}
#else
/* Return type unconfirmed, see decalRemoveFromDrawList. */
int decalRemoveDecal(int idx) {
    if (idx < s_MaxNumDecals && idx >= 0) {
        s_Decals[idx].room = -1;
        return decalRemoveFromDrawList(&s_Decals[idx]);
    }
}
#endif
void decalRemoveDecalsFromProp(void *p) {
    int i;
#ifdef VERSION_US_1_1
    for (i = 0; i < 500; i++) {
        if (s_Decals[i].prop == p) {
            s_Decals[i].room = -1;
        }
    }
#else
    for (i = 0; i < s_MaxNumDecals; i++) {
        if (s_Decals[i].prop == p) {
            s_Decals[i].room = -1;
            decalRemoveFromDrawList(&s_Decals[i]);
        }
    }
#endif
    for (i = 0; i < 15; i++) {
        if (s_DecalCreateList[i].target != 0 && s_DecalCreateList[i].target->prop == p) {
            s_DecalCreateList[i].target = 0;
        }
    }
}

void decalSetAlphaScale(int idx, float alpha) {
#ifdef VERSION_US_1_1
    s_Decals[idx].alpha = alpha;
#else
    s_Decals[idx].unkdc = alpha;
#endif
}

__asm__(".include \"asm/fn/decalTick.s\"");
__asm__(".include \"asm/fn/decalDraw.s\"");
#ifdef VERSION_US_1_1
void decalGfx(int room) {
    int group = room / 8;
    int base = group * s_DecalsToGroup;
    int zb;
    int i;
    float alpha;
    zb = dlSetZB(2);
    alpha = 1.0f;
    dlSetBlend(2);
    dlSetDitherMatrix(2);
    for (i = 0; i < s_DecalsToGroup; i++) {
        Decal *d = &s_Decals[base + i];
        if (d->room >= 0 && d->group == room) {
            int age = (s_DecalsToGroup + i - s_NextDecal[group]) % s_DecalsToGroup;
            if (age < 11) {
                alpha = age / 10.0f;
            }
            decalDraw(d, alpha);
        }
    }
    dlSetDitherMatrix(1);
    dlSetZB(zb);
}
#else
void decalGfx(int room) {
    int zb = dlSetZB(2);
    Decal *decal;
    dlSetBlend(1);
    dlSetDitherMatrix(2);
    {
        register Decal **list __asm__("$3") = s_pDecalDrawList;
        decal = list[room];
        while (decal) {
            decalDraw(decal, decal->alpha);
            decal = decal->next;
        }
    }
    dlSetDitherMatrix(1);
    dlSetZB(zb);
}
#endif

#ifdef VERSION_US_1_1
void decalGfxMoving(void) {
    int group = s_MovingPropRoom / 8;
    int base = group * s_DecalsToGroup;
    int zb;
    int i;
    float alpha;
    zb = dlSetZB(2);
    alpha = 1.0f;
    dlSetBlend(2);
    dlSetDitherMatrix(2);
    for (i = 0; i < s_DecalsToGroup; i++) {
        Decal *d = &s_Decals[base + i];
        if (d->room >= 0 && d->group == s_MovingPropRoom) {
            int age = (s_DecalsToGroup + i - s_NextDecal[group]) % s_DecalsToGroup;
            if (age < 11) {
                alpha = age / 10.0f;
            }
            decalDraw(d, alpha);
        }
    }
    dlSetDitherMatrix(1);
    dlSetZB(zb);
}
#else
void decalGfxMoving(void) {
    int zb = dlSetZB(2);
    Decal *d;
    dlSetBlend(1);
    dlSetDitherMatrix(2);
    d = s_pDecalDrawList[s_MovingPropRoom];
    while (d != 0) {
        decalDraw(d, d->alpha);
        d = d->next;
    }
    dlSetDitherMatrix(1);
    dlSetZB(zb);
}
#endif

__asm__("	.pushsection .text,\"ax\",@progbits
	.p2align 3
	.popsection
");
