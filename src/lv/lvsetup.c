/* TimeSplitters (USA) v2.00, lv/lvsetup.c. */

extern int lvlevelnum;
extern int curgameparms[];
extern int setup_prison[];
int lvGetGunComboNums(int a0);
void *lvGetARCADESetup(int level);
void *lvGetSTORYSetup(int level);
int lvGetPropNum(int propid);
int padNumFromExtref(int extref);
int lvGetRandomPad(int a0, int a1);
int lvGetPseudoRandomPadExtref(void);
int getPropType(int type);
void *specialPropNew(int num, float x, float y, float z, float angle, int extref);
void *waterPropNew(int num, float x, float y, float z, float angle);
void *propNew(int num, float x, float y, float z, float angle);
void enemyAddToPropList(void *p);

__asm__(".include \"asm/data/lv/lvsetup.c.0/data.s\"");
/* The compiled switches supply their original jump tables between these slices. */
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/lv/lvsetup.c.0/rodata.0000_00d0.s\"");
#else
__asm__(".include \"asm/data/lv/lvsetup.c.0/rodata.0000_0060.s\"");
#endif
__asm__(".include \"asm/data/lv/lvsetup.c.0/lit4.s\"");
__asm__(".include \"asm/data/lv/lvsetup.c.0/sdata.s\"");
__asm__(".include \"asm/data/lv/lvsetup.c.0/bss.s\"");

typedef struct {
    int type;
    int size;
} LvChunk;
extern unsigned char *mmtempbuffer;

typedef struct {
    int name;
    int group;
    int pad8;
    int prop;
} LvItemDef;
extern LvItemDef itemdefs[];
void propAddPreLoad(int type);
typedef struct {
    unsigned char pad00[72];
    int gametype;
    unsigned char pad4c[24];
    unsigned char teams[4];
} LvTsParms;
void lvTileSetLevelPreload(void) {
    unsigned char *p;
    int numtiles = 0;
    int i;
    int j;
    p = mmtempbuffer + 8;
    while (p < mmtempbuffer + 8188) {
        LvChunk *hdr = (LvChunk *)p;
        p += 8;
        if (hdr->type == 0x1324629) {
            break;
        }
        if (hdr->type == 0x1324627) {
            numtiles = ((int *)p)[1];
        } else if (hdr->type == 0x1324628) {
            unsigned char *q = p;
            for (i = 0; i < numtiles; i++) {
                int n = *(unsigned short *)(q + 10);
                q += 36;
                for (j = 0; j < n; j++) {
                    int t = *(unsigned short *)q;
                    int t2;
                    int k;
                    if ((unsigned int)(t - 5) < 15) {
                        int num = lvGetPropNum(itemdefs[(short)t].prop);
                        if (num > 0) {
                            propAddPreLoad(num);
                        }
                    }
                    t2 = *(unsigned short *)q;
                    __asm__("" : "+r"(t2));
                    t2 = (short)t2;
                    k = t2 - 5;
                    if ((unsigned int)k < 4 && ((LvTsParms *)curgameparms)->teams[k] && curgameparms[18] == 2) {
                        propAddPreLoad(t2 + 315);
                    }
                    q += 4;
                }
            }
        }
        p += hdr->size;
    }
}
typedef struct {
    unsigned char pad0[16];
    void *props;
    int numprops;
    unsigned char pad18[8];
    void *extrefs;
    int numextrefs;
    unsigned char pad28[72];
} LvTileSetSetup;
extern unsigned char *mmtempbuffer;
void *memset(void *dst, int c, unsigned int n);
void *memAlloc(int size, int align);
void lvAllocTileSetSetup(LvTileSetSetup *s) {
    unsigned char *p;
    int numtiles = 0;
    int i;
    int j;
    memset(s, 0, 112);
    p = mmtempbuffer + 8;
    while (p < mmtempbuffer + 8188) {
        LvChunk *hdr = (LvChunk *)p;
        p += 8;
        if (hdr->type == 0x1324629) {
            break;
        }
        if (hdr->type == 0x1324627) {
            numtiles = ((int *)p)[1];
        } else if (hdr->type == 0x1324628) {
            unsigned char *q = p;
            for (i = 0; i < numtiles; i++) {
                int n = *(unsigned short *)(q + 10);
                q += 36;
                for (j = 0; j < n; j++) {
                    unsigned int t = *(unsigned short *)q;
                    __asm__("" : "+r"(t));
                    if (t < 5) {
                        s->numextrefs++;
                    } else if ((unsigned short)(t - 5) < 15) {
                        s->numprops++;
                    }
                    q += 4;
                }
            }
        }
        p += hdr->size;
    }
    if (s->numprops > 0) {
        s->props = memAlloc(s->numprops * 48, 1);
    }
    if (s->numextrefs > 0) {
        s->extrefs = memAlloc(s->numextrefs * 16, 1);
    }
}
__asm__(".include \"asm/fn/lvCreateTileSetSetup.s\"");
extern int chrpresets[][11];
extern int levelDefaultChrset[];
extern int challenge9cChrset[];

__asm__(".set levelDefaultChrset, default_chrset.99\n"
        ".set challenge9cChrset, challenge9c_chrset.100");

int *lvGetLevelChrTypeNums(int level) {
    if ((curgameparms[20] & 0x20) && curgameparms[17] == 26) {
        return challenge9cChrset;
    }
    switch (level) {
    case 2:
    case 13:
    case 22:
        return chrpresets[1];
    case 5:
    case 15:
        return chrpresets[4];
    case 8:
        return chrpresets[2];
    case 9:
    case 17:
        return chrpresets[7];
    case 6:
    case 10:
    case 11:
    case 19:
    case 20:
    case 25:
    case 29:
    case 30:
    case 100:
    case 101:
    case 102:
    case 103:
    case 104:
    case 105:
        return levelDefaultChrset;
    case 12:
    case 27:
        return chrpresets[8];
    case 14:
    case 18:
    case 28:
        return chrpresets[6];
    case 16:
    case 23:
    case 26:
        return chrpresets[0];
    case 21:
        return chrpresets[3];
    case 24:
        return chrpresets[5];
    }
    return levelDefaultChrset;
}

#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/lv/lvsetup.c.0/rodata.0270_02b0.s\"");
#endif
extern int allowedcheats;
extern int selectedcheats;
extern int unlockedcheats;

void lvGetChrTypeNumFromSetup(int slot, int *selected, int *levelDefault) {
    int index = 0;
    int inRange;
    int mode;
    register int *parms __asm__("$5");

    *selected = -1;
    parms = curgameparms;
    mode = parms[18];
    inRange = slot < 11;
    if (inRange) {
        index = slot;
    }
    if (mode == 7) {
        {
            int allowed = allowedcheats & 0x100;
            int active = unlockedcheats & selectedcheats;
            if (allowed & active) {
                *selected = 21;
            }
        }
        {
            int allowed = allowedcheats & 0x200;
            int active = unlockedcheats & selectedcheats;
            if (allowed & active) {
                *selected = 23;
            }
        }
        {
            int allowed = allowedcheats & 0x400;
            int active = unlockedcheats & selectedcheats;
            if (allowed & active) {
                *selected = 22;
            }
        }
        {
            int allowed = allowedcheats & 0x800;
            int active = unlockedcheats & selectedcheats;
            if (allowed & active) {
                *selected = 20;
            }
        }
        {
            int allowed = allowedcheats & 0x1000;
            int active = unlockedcheats & selectedcheats;
            if (allowed & active) {
                *selected = 24;
            }
        }
    }
    if (*selected == -1) {
        *selected = lvGetLevelChrTypeNums(lvlevelnum)[index];
    }
    *levelDefault = lvGetLevelChrTypeNums(lvlevelnum)[index];
}

extern int unlockedcheats;
extern int selectedcheats;
extern int gunpresets[][5];
extern int tmpguns[] __asm__("tmpguns.107");
int frontmpgGetGunComboNum(int i);
int *challengeGetSetup(void);
int lvGetGunComboNums(int a0) {
    int i;
    if (curgameparms[18] == 7) {
        int allowed = allowedcheats & 0x40;
        int active = unlockedcheats & selectedcheats;
        if (allowed & active) {
            {
                int val = 11;
                for (i = 4; i >= 0; i--) {
                    tmpguns[i] = val;
                }
            }
            return (int)tmpguns;
        }
        allowed = allowedcheats & 0x80;
        if (allowed & active) {
            return (int)gunpresets[17];
        } else {
            int *setup = lvGetLevelSetup(lvlevelnum);
            if (setup) {
                return (int)gunpresets[setup[1]];
            }
            for (i = 0; i < 5; i++) {
                tmpguns[i] = frontmpgGetGunComboNum(i);
            }
            return (int)tmpguns;
        }
    }
    if (curgameparms[18] == 6) {
        switch (lvlevelnum) {
        case 9:
        case 12:
            return (int)gunpresets[7];
        case 5:
            return (int)gunpresets[4];
        case 8:
            return (int)gunpresets[2];
        default:
            return (int)gunpresets[12];
        }
    }
    if (curgameparms[20] & 0x20) {
        int *challenge = challengeGetSetup();
        if (challenge[6] >= 0) {
            return (int)gunpresets[challenge[6]];
        }
        return (int)&challenge[7];
    }
    for (i = 0; i < 5; i++) {
        tmpguns[i] = frontmpgGetGunComboNum(i);
    }
    return (int)tmpguns;
}

int lvIsValidGunCombo(int combo, int a1) {
    int *p = (int *)lvGetGunComboNums(combo);
    int i;
    for (i = 0; i < 5; i++) {
        if (p[i] == combo) {
            return 1;
        }
    }
    return 0;
}

extern unsigned char setup_industrial_arcade[];
extern unsigned char setup_village_arcade[];
extern unsigned char setup_mansion_arcade[];
extern unsigned char setup_planet_arcade[];
extern unsigned char setup_compound_arcade[];
extern unsigned char setup_streets_arcade[];
extern unsigned char setup_future_arcade[];
extern unsigned char setup_site_dm[];
extern unsigned char setup_scifi_arcade[];
extern unsigned char setup_bank_arcade[];
extern unsigned char setup_graveyard_arcade[];
extern unsigned char setup_spaceship_arcade[];
extern unsigned char setup_mall_arcade[];
extern unsigned char setup_chinese_arcade[];
extern unsigned char setup_lab_arcade[];
extern unsigned char setup_docks_arcade[];
extern unsigned char setup_ron_ls[];
extern unsigned char setup_tomb_arcade[];
extern unsigned char setup_launch_arcade[];
extern unsigned char setup_tech_arcade[];
extern unsigned char setup_tileset[];

void *lvGetARCADESetup(int level) {
    void *setup = 0;

    switch (level) {
    case 1:
        setup = setup_prison;
        break;
    case 5:
        setup = setup_industrial_arcade;
        break;
    case 2:
        setup = setup_village_arcade;
        break;
    case 8:
        setup = setup_mansion_arcade;
        break;
    case 9:
        setup = setup_planet_arcade;
        break;
    case 10:
        setup = setup_compound_arcade;
        break;
    case 11:
        setup = setup_streets_arcade;
        break;
    case 12:
        setup = setup_future_arcade;
        break;
    case 13:
        setup = setup_site_dm;
        break;
    case 14:
        setup = setup_scifi_arcade;
        break;
    case 15:
        setup = setup_bank_arcade;
        break;
    case 16:
        setup = setup_graveyard_arcade;
        break;
    case 17:
        setup = setup_spaceship_arcade;
        break;
    case 18:
        setup = setup_mall_arcade;
        break;
    case 21:
        setup = setup_chinese_arcade;
        break;
    case 22:
        setup = setup_lab_arcade;
        break;
    case 24:
        setup = setup_docks_arcade;
        break;
    case 25:
        setup = setup_ron_ls;
        break;
    case 26:
        setup = setup_tomb_arcade;
        break;
    case 27:
        setup = setup_launch_arcade;
        break;
    case 28:
        setup = setup_tech_arcade;
        break;
    case 100:
        setup = setup_tileset;
        break;
    case 101:
    case 102:
    case 103:
    case 104:
    case 105:
        break;
    }
    return setup;
}

#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/lv/lvsetup.c.0/rodata.0454_0460.s\"");
#else
__asm__(".include \"asm/data/lv/lvsetup.c.0/rodata.03a4_03b0.s\"");
#endif

extern unsigned char setup_industrial_1up[];
extern unsigned char setup_village_1up[];
extern unsigned char setup_mansion_1up[];
extern unsigned char setup_planet_1up[];
extern unsigned char setup_scifi_1up[];
extern unsigned char setup_chinese_1up[];
extern unsigned char setup_tomb_1up[];
extern unsigned char setup_docks_1up[];
extern unsigned char setup_launch_1up[];

void *lvGetSTORYSetup(int level) {
    void *setup = 0;
    switch (level) {
    case 5:
        setup = setup_industrial_1up;
        break;
    case 2:
        setup = setup_village_1up;
        break;
    case 8:
        setup = setup_mansion_1up;
        break;
    case 9:
        setup = setup_planet_1up;
        break;
    case 14:
        setup = setup_scifi_1up;
        break;
    case 21:
        setup = setup_chinese_1up;
        break;
    case 23:
        setup = setup_tomb_1up;
        break;
    case 24:
        setup = setup_docks_1up;
        break;
    case 27:
        setup = setup_launch_1up;
        break;
    case 100:
    case 101:
    case 102:
    case 103:
    case 104:
    case 105:
        break;
    }
    return setup;
}

void *lvGetLevelSetup(int level) {
    void *ret = 0;
    switch (level) {
    case 1:
        ret = setup_prison;
        break;
    case 3:
    case 4:
    case 7:
        break;
    default:
        if (curgameparms[18] == 7) {
            ret = lvGetSTORYSetup(level);
        } else {
            ret = lvGetARCADESetup(level);
        }
        break;
    }
    return ret;
}
typedef struct {
    int pad00;
#ifdef VERSION_US_1_1
    int pad04;
    int gun;
    int pad0c;
#else
    short gun;
    short pad06;
#endif
} LvGunCombo;
typedef struct {
    int pad00;
    int pad04;
    int prop;
    int pickup;
    unsigned char pad10[384];
} LvGun;
extern LvGunCombo guncombos[];
extern LvGun guns[];
unsigned short *mmfileGetInfo(void *buf);

int lvGetPropNum(int propid) {
    if ((curgameparms[20] & 0x20) && curgameparms[17] == 7 && propid == 324) {
        return 334;
    }
    if (propid >= 0) {
        return propid;
    }
    if (lvlevelnum == 100) {
        int n = mmfileGetInfo(mmtempbuffer)[4];
        switch (propid) {
        case -34:
            switch (n) {
            case 0:
                return 324;
            case 2:
                return 335;
            case 1:
                return 333;
            case 3:
                return 334;
            case 4:
                return 337;
            }
            break;
        case -32:
            switch (n) {
            case 0:
                return 240;
            case 2:
                return 354;
            case 1:
                return 356;
            case 3:
            case 4:
                return 358;
            }
            break;
        case -33:
            switch (n) {
            case 0:
                return 241;
            case 2:
                return 355;
            case 1:
                return 357;
            case 3:
            case 4:
                return 359;
            }
            break;
        }
    }
    switch (propid) {
    case -5:
    case -4:
    case -3:
    case -2:
    case -1: {
        int *combo = ((int *(*)(void))lvGetGunComboNums)();
        LvGunCombo *gc = &guncombos[combo[~propid]];
        int gun = gc->gun;
        if (gun == -1) {
            return 0x80000000;
        }
        return guns[gun].prop;
    }
    case -9:
    case -8:
    case -7:
    case -6: {
        int want = -5 - propid;
        int i;
        for (i = 0; i < curgameparms[3]; i++) {
            if (((unsigned char *)curgameparms)[16 + i] == want) {
                break;
            }
        }
        if (i < curgameparms[3]) {
            return want + 337;
        }
        break;
    }
    case -31:
    case -30:
        return 353;
    case -33:
    case -32:
        switch (lvlevelnum) {
        case 2:
        case 8:
        case 16:
        case 22:
        case 23:
        case 26:
            return propid != -32 ? 355 : 354;
        case 5:
        case 10:
        case 13:
        case 15:
        case 18:
        case 21:
        case 24:
            return propid != -32 ? 357 : 356;
        case 27:
        default:
            return propid != -32 ? 359 : 358;
        }
    case -25:
    case -24:
    case -23:
    case -22:
    case -21:
        return propid;
    }
    return 0x80000000;
}
typedef struct {
    int extref;
    unsigned char pad04[16];
    int group;
} LastStandSpawn;

typedef struct {
    unsigned char pad00[40];
    LastStandSpawn *spawns;
    int count;
} LastStandLevel;

typedef struct {
    unsigned char pad00[680];
    int pad;
    unsigned char pad2ac[2032];
    int active;
    unsigned char padaa0[1904];
} LastStandCharacter;

extern LastStandCharacter *chrinfo;
extern LastStandSpawn *tmparray[];
extern int lvnumplayers;
extern int numactivechars;
unsigned int newrnd(void);

LastStandSpawn *lvGetRandomLastStandNPC(int group) {
    LastStandLevel *setup = lvGetLevelSetup(lvlevelnum);
    int count = 0;
    int i;
    int choice;
    int first;
    LastStandSpawn *spawn;
    register LastStandSpawn **out __asm__("$4");
    LastStandSpawn **list;
    register int remaining __asm__("$6");
    register unsigned int offset __asm__("$5");
    register int spawnCount __asm__("$8");

    if (!setup || !(spawnCount = setup->count)) {
        return 0;
    }
    for (i = 0; i < spawnCount; i++) {
        if (setup->spawns[i].group == group) {
            count++;
        }
    }
    if (count == 0) {
        return 0;
    }
    list = tmparray;
    count = 0;
    if (spawnCount > 0) {
        remaining = spawnCount;
        offset = 0;
        out = list;
        __asm__ volatile ("" : : "r" (out), "r" (remaining), "r" (offset));
        do {
            LastStandSpawn *candidate = (LastStandSpawn *)(offset + (unsigned int)setup->spawns);
            if (candidate->group == group) {
                *out++ = candidate;
                count++;
            }
            offset += sizeof(*candidate);
        } while (--remaining != 0);
    }
    choice = newrnd() % count;
    first = choice;
    do {
        int pad;
        spawn = list[choice];
        pad = padNumFromExtref(spawn->extref);
        for (i = 0; i < lvnumplayers + numactivechars; i++) {
            if (chrinfo[i].active && chrinfo[i].pad == pad) {
                choice++;
                if (choice == count) {
                    choice = 0;
                }
                spawn = 0;
                if (choice == first) {
                    return 0;
                }
                break;
            }
        }
    } while (!spawn);
    return spawn;
}

__asm__(".include \"asm/fn/lvGetRandomPad.s\"");

int lvGetRandomPlayerSpawn(int a0) {
    return lvGetRandomPad(a0, 2);
}

int lvGetRandomAiSpawn(int a0) {
    return lvGetRandomPad(a0, 1);
}

typedef struct {
    int extref;
    unsigned int flags;
    int pad8;
    float pos[3];
    int pad18;
} LvPad;
extern int numpads;
extern LvPad *levelpads;
unsigned int newrnd(void);
int lvGetRandomPadExtref(int flags, float *pos) {
    int n = numpads * 0.5f;
    float mind2 = 0.0f;
    float maxd2 = mind2;
    LvPad *pad = 0;
    int ok = 0;
    int i;
    if (flags & 0x40000000) {
        float m = flags & 0xff;
        mind2 = m * m;
    }
    if (flags & 0x20000000) {
        float m = (flags & 0xff00) >> 8;
        maxd2 = m * m;
    }
    for (i = 0; i < n; i++) {
        float d[3];
        float e[3];
        float dist;
        pad = &levelpads[(int)(numpads * (newrnd() * (1.0f / 4294967296.0f)))];
        ok = 1;
        d[0] = pad->pos[0] - pos[0];
        d[1] = pad->pos[1] - pos[1];
        d[2] = pad->pos[2] - pos[2];
        dist = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
        if (maxd2 < dist) {
            ok = 0;
        }
        if (ok && dist < mind2) {
            ok = 0;
        }
        if (!pad) {
            ok = 0;
        }
        if (lvlevelnum == 100 && !(pad->flags & 0x10)) {
            ok = 0;
        }
        if (ok) {
            i = n;
        }
    }
    return ok ? pad->extref : ok;
}
__asm__(".include \"asm/fn/lvGetPseudoRandomPadExtref.s\"");

int lvGetPadExtrefFromData(int data) {
    if (data < 0) {
        data = lvGetPseudoRandomPadExtref();
    }
    return data;
}

typedef struct {
    int unk0;
    int propid;
    float x;
    float y;
    float z;
    float angle;
    int extref;
    unsigned char pad1c[16];
    int padnum;
} LvSetupProp;

typedef struct {
    int unk0;
    int extref;
    int unk8;
    int padnum;
} LvSetupExtref;

typedef struct {
    unsigned char pad0[16];
    LvSetupProp *props;
    int numprops;
    unsigned char pad18[8];
    LvSetupExtref *extrefs;
    int numextrefs;
} LvSetup;

void lvLevelSetPadNumbers(void) {
    LvSetup *s = (LvSetup *)lvGetLevelSetup(lvlevelnum);
    int i;
    if (s != 0) {
        for (i = 0; i < s->numprops; i++) {
            LvSetupProp *p = &s->props[i];
            if (lvGetPropNum(p->propid) >= 0) {
                p->padnum = padNumFromExtref(p->extref);
            }
        }
        for (i = 0; i < s->numextrefs; i++) {
            LvSetupExtref *e = &s->extrefs[i];
            e->padnum = padNumFromExtref(e->extref);
        }
    }
}
void setupProp(LvSetupProp *p) {
    switch (getPropType(p->propid)) {
    case 128:
        specialPropNew(p->propid, p->x, p->y, p->z, p->angle, p->extref);
        break;
    case 1024:
        waterPropNew(p->propid, p->x, p->y, p->z, p->angle);
        break;
    default:
        enemyAddToPropList(propNew(p->propid, p->x, p->y, p->z, p->angle));
        break;
    }
}
int lvCheckCreateFlags(unsigned int flags) {
    switch (curgameparms[18]) {
    case 1:
        if (flags & 0x1) {
            return 1;
        }
        break;
    case 2:
        if (flags & 0x2) {
            return 1;
        }
        break;
    case 3:
        if (flags & 0x4) {
            return 1;
        }
        break;
    case 4:
        if (flags & 0x8) {
            return 1;
        }
        break;
    case 5:
        if (flags & 0x10) {
            return 1;
        }
        break;
    case 6:
        if (flags & 0x20) {
            return 1;
        }
        break;
    case 7:
        if (curgameparms[19] == 0 && (flags & 0x40)) {
            return 1;
        }
        if (curgameparms[19] == 1 && (flags & 0x80)) {
            return 1;
        }
        if (curgameparms[19] == 2 && (flags & 0x100)) {
            return 1;
        }
        break;
    }
    return 0;
}
#if defined(VERSION_US_1_1)
__asm__(".include \"asm/data/lv/lvsetup.c.0/rodata.077c_0828.s\"");
#elif defined(VERSION_EU)
__asm__(".include \"asm/data/lv/lvsetup.c.0/rodata.06cc_0780.s\"");
#else
__asm__(".include \"asm/data/lv/lvsetup.c.0/rodata.06cc_0778.s\"");
#endif

int lvCheckCreateFlagsChallenge(unsigned int flags) {
    unsigned int f = flags & 0x200;
    return f != 0;
}

typedef struct {
    unsigned int flags;
    int prop;
    unsigned char pad08[20];
} LvPreA;
typedef struct {
    unsigned int flags;
    int prop;
    unsigned char pad08[40];
} LvPreB;
typedef struct {
    int pad00;
    int prop;
    unsigned char pad08[8];
} LvPreC;
typedef struct {
    unsigned int flags;
    int prop;
    unsigned char pad08[24];
} LvPreD;
typedef struct {
    int pad00;
    int prop;
    unsigned char pad08[56];
} LvPreE;
typedef struct {
    unsigned char pad00[8];
    LvPreA *a;
    int numa;
    LvPreB *b;
    int numb;
    LvPreC *c;
    int numc;
    unsigned char pad20[40];
    LvPreD *d;
    int numd;
    LvPreE *e;
    int nume;
    LvPreA *f;
    int numf;
} LvPreSetup;
void lvTileSetLevelPreload(void);
typedef struct {
    unsigned char pad00[100];
    unsigned char teams[4];
} LvPreParms;
void propAddPreLoad(int prop);

void lvLevelSetupPreload(void) {
    LvPreSetup *setup = lvGetLevelSetup(lvlevelnum);
    int i;
    if (lvlevelnum == 6 || lvlevelnum == 101 || lvlevelnum == 102 || lvlevelnum == 103 || lvlevelnum == 104 ||
        lvlevelnum == 105) {
        return;
    }
    if (lvlevelnum == 100) {
        lvTileSetLevelPreload();
    } else if (setup) {
        int *combo = ((int *(*)(void))lvGetGunComboNums)();
        for (i = 0; i < setup->numa; i++) {
            LvPreA *p = &setup->a[i];
            if (lvCheckCreateFlags(p->flags)) {
                propAddPreLoad(p->prop);
            }
        }
        for (i = 0; i < setup->numf; i++) {
            LvPreA *p = &setup->f[i];
            if (lvCheckCreateFlags(p->flags)) {
                propAddPreLoad(p->prop);
            }
        }
        for (i = 0; i < setup->numb; i++) {
            LvPreB *p = &setup->b[i];
            if (lvCheckCreateFlags(p->flags)) {
                int n = lvGetPropNum(p->prop);
                if (n >= 0) {
                    propAddPreLoad(n);
                } else if (p->prop < -20) {
                    if (p->prop >= -25) {
                        LvGunCombo *gc = &guncombos[combo[-(p->prop + 20) - 1]];
                        propAddPreLoad(guns[gc->gun].pickup);
                    }
                }
                if ((unsigned int)(-6 - p->prop) < 4 && ((LvPreParms *)curgameparms)->teams[-6 - p->prop] &&
                    curgameparms[18] == 2) {
                    propAddPreLoad(314 - p->prop);
                }
            }
        }
        for (i = 0; i < setup->numc; i++) {
            LvPreC *p = &setup->c[i];
            propAddPreLoad(p->prop);
        }
        if (lvlevelnum != 27 || curgameparms[18] == 7) {
            for (i = 0; i < setup->numd; i++) {
                LvPreD *p = &setup->d[i];
                if (lvCheckCreateFlags(p->flags)) {
                    propAddPreLoad(p->prop);
                }
            }
        }
        for (i = 0; i < setup->nume; i++) {
            LvPreE *p = &setup->e[i];
            propAddPreLoad(p->prop);
        }
    }
    if (!(curgameparms[20] & 0x20) || curgameparms[17] != 15) {
        return;
    }
    propAddPreLoad(202);
}
__asm__(".include \"asm/fn/lvLevelSetup.s\"");
int lvGetOverseerState(void) {
    if (lvlevelnum == 2 || lvlevelnum == 23) {
        return 1;
    }
    return 0;
}

float lvGetOverseerBackSleepTime(void) {
    switch (lvlevelnum) {
    case 23:
        return 6.0f;
    case 2:
        return 1.5f;
    }
    return 0.0f;
}
__asm__(".include \"asm/fn/lvInitStoryState.s\"");
