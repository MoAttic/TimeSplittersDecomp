/* TimeSplitters (USA) v2.00, lv/lvsetup.c. */

extern int lvlevelnum;
extern int curgameparms[];
extern int setup_prison[];
int lvGetGunComboNums(int);
void *lvGetARCADESetup(int level);
void *lvGetSTORYSetup(int level);
int lvGetPropNum(int propid);
int padNumFromExtref(int extref);
int lvGetRandomPad(int, int);
int lvGetPseudoRandomPadExtref(int flags);
int getPropType(int type);
void *specialPropNew(int num, float x, float y, float z, float angle, int extref);
void *waterPropNew(int num, float x, float y, float z, float angle);
void *propNew(int num, float x, float y, float z, float angle);
void enemyAddToPropList(void *p);

__asm__(".include \"asm/data/lv/lvsetup.c.0/data.s\"");
/* The compiled switches supply their original jump tables between these slices. */
__asm__(".include \"asm/data/lv/lvsetup.c.0/sdata.0000_0008.s\"");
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
/**
 * Walks the loaded tile set level file and queues the textures its tiles use.
 */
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
                    int tileValue;
                    int k;
                    if ((unsigned int)(t - 5) < 15) {
                        int num = lvGetPropNum(itemdefs[(short)t].prop);
                        if (num > 0) {
                            propAddPreLoad(num);
                        }
                    }
                    tileValue = *(unsigned short *)q;
                    
                    tileValue = (short)tileValue;
                    k = tileValue - 5;
                    if ((unsigned int)k < 4 && ((LvTsParms *)curgameparms)->teams[k] && curgameparms[18] == 2) {
                        propAddPreLoad(tileValue + 315);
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
/**
 * Counts the chunks of the loaded tile set file and sizes the setup buffers for it.
 *
 * @param s Setup structure to fill.
 */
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

typedef struct {
    int unknown;
    int count;
    int pad;
    struct {
        int id;
        int rest[6];
    } pads[0];
} TilePads;
typedef struct {
    int flags, ref, type, unused;
} TileRef;
typedef struct {
    int flags, prop, type;
    float value;
    int a, team, ref, b, c, d;
    float height;
    int e;
} TileProp;
extern TilePads *tilepaddata[];
void exit(int);
/**
 * Builds the setup of a tile set level from the chunks of the loaded file.
 *
 * @param s Setup structure to fill.
 */
void lvCreateTileSetSetup(LvTileSetSetup *s) {
    float valuesA[2] = {0.5f, 1.0f};
    float valuesB[2] = {0.5f, 1.0f};
    int numtiles = 0;
    int start;
    unsigned char *p;
    TileRef *ref;
    TileProp *prop;
    int i, j, k;
    lvAllocTileSetSetup(s);
    start = 1001;
    p = mmtempbuffer + 8;
    prop = s->props;
    ref = s->extrefs;
    while (p < mmtempbuffer + 8188) {
        LvChunk *hdr = (LvChunk *)p;
        p += 8;
        if (hdr->type == 0x1324629)
            break;
        if (hdr->type == 0x1324627)
            numtiles = ((int *)p)[1];
        else if (hdr->type == 0x1324628) {
            unsigned char *q = p;
            for (i = 0; i < numtiles; i++) {
                TilePads *pads = tilepaddata[*(int *)q];
                int n = *(unsigned short *)(q + 10);
                q += 36;
                for (j = 0; j < n; j++) {
                    register unsigned int t __asm__("$8") = *(volatile unsigned short *)q;
                    int id, ext;
                    unsigned int code;
                    code = t;
                    id = itemdefs[(short)t].prop;
                    __asm__("" : "+r"(t));
                    for (k = 0; k < pads->count; k++)
                        if (pads->pads[k].id == *(short *)(q + 2))
                            break;
                    if (k >= pads->count)
                        exit(-1);
                    ext = start + k;
                    {
                        int raw = t;
                        if ((unsigned short)t < 5) {
                            ref->flags = 63;
                            ref->ref = ext;
                            switch ((short)code) {
                            case 0:
                                ref->type = 127;
                                break;
                            case 1:
                                ref->type = 7;
                                break;
                            case 2:
                                ref->type = 11;
                                break;
                            case 3:
                                ref->type = 19;
                                break;
                            case 4:
                                ref->type = 35;
                                break;
                            }
                            ref++;
                        } else if ((unsigned short)(code - 5) < 15) {
                            prop->flags = 63;
                            prop->prop = id;
                            prop->value = 0;
                            prop->a = 0;
                            prop->team = 0;
                            prop->b = 0;
                            prop->c = 0;
                            prop->d = 0;
                            prop->height = 0.17f;
                            switch ((short)(code - 5)) {
                            case 0:
                            case 1:
                            case 2:
                            case 3:
                                prop->flags = 18;
                                prop->type = 16;
                                prop->team = (short)raw - 4;
                                break;
                            case 4:
                            case 5:
                            case 6:
                            case 7:
                            case 8:
                                prop->type = 2;
                                break;
                            case 9:
                                prop->flags = 1;
                                prop->type = 1;
                                prop->prop = lvGetPropNum(id);
                                break;
                            case 10:
                                prop->flags = 16;
                                prop->type = 1;
                                prop->prop = lvGetPropNum(id);
                                break;
                            case 11:
                            case 12:
                                prop->type = 4;
                                prop->value = valuesA[(short)raw - 16];
                                break;
                            case 13:
                            case 14:
                                prop->type = 8;
                                prop->value = valuesB[(short)raw - 18];
                                break;
                            }
                            if (prop->type == 1) {
                                if (lvGetPropNum(itemdefs[*(short *)q].prop) == 325)
                                    prop->height = 0.17f;
                                else
                                    prop->height = 0.47f;
                            }
                            prop->ref = ext;
                            prop++;
                        }
                    }
                    q += 4;
                }
                start += pads->count;
            }
        }
        p += hdr->size;
    }
}

#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/lv/lvsetup.c.0/rodata.005c_00d0.s\"");
__asm__(".include \"asm/data/lv/lvsetup.c.0/sdata.0010_0038.s\"");
#else
__asm__(".include \"asm/data/lv/lvsetup.c.0/rodata.005c_0060.s\"");
#endif

extern int chrpresets[][11];
extern int levelDefaultChrset[];
extern int challenge9cChrset[];

__asm__(".set levelDefaultChrset, default_chrset.99\n"
        ".set challenge9cChrset, challenge9c_chrset.100");

/**
 * Gets the list of character types allowed in a level.
 *
 * @param level Level id.
 * @return Pointer to the character preset list.
 * @note A special challenge setting overrides the level list.
 */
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

/**
 * Looks up the character type chosen in the current game setup, and the default of the level.
 *
 * @param slot Slot in the setup.
 * @param selected Receives the chosen type, or -1 when the setup picks none.
 * @param levelDefault Receives the default type of the level.
 */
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
/**
 * Gets the list of five gun combos for the current game mode.
 *
 * @param param0 Unused.
 * @return Pointer to the combo number list.
 * @note The cheat mode may change the list.
 */
int lvGetGunComboNums(int param0) {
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

/**
 * Tells whether a gun combo is in the list of the current mode.
 *
 * @param combo Combo number to test.
 * @param param1 Unused.
 * @return 1 when listed, else 0.
 */
int lvIsValidGunCombo(int combo, int param1) {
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

/**
 * Gets the arcade mode setup table of a level.
 *
 * @param level Level id.
 * @return Setup table, or null when the level has none.
 */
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

/**
 * Gets the story mode setup table of a level.
 *
 * @param level Level id.
 * @return Setup table, or null when the level has none.
 */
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

/**
 * Gets the setup table of a level for the current game mode.
 *
 * @param level Level id.
 * @return Setup table, or null when the level has none.
 */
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
#ifdef VERSION_US_1_1
    int pad00;
    int other;
    int gun;
    int pad0c;
#else
    short pad00, other, gun, pad06;
#endif
} LvGunCombo;
typedef struct {
    int pad00;
    int pad04;
    int prop;
    int pickup;
    int ammo, pad14, quantity;
    unsigned char pad1c[372];
} LvGun;
extern LvGunCombo guncombos[];
extern LvGun guns[];
unsigned short *mmfileGetInfo(void *buf);

/**
 * Resolves a setup prop id, which may be an indirect id, to a real prop number.
 *
 * @param propid Prop id from the setup, negative for an indirect lookup.
 * @return Prop number.
 * @note Level 100 reads indirect ids from the loaded map file.
 */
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

/**
 * Picks a random spawn for a Last Stand wave from a group.
 *
 * @param group Spawn group.
 * @return Chosen spawn entry, or null when the group has none.
 */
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

typedef struct {
    unsigned int flags;
    int unused;
    int mask;
    int pad;
} SpawnPad;
typedef struct {
    unsigned char pad0[32];
    SpawnPad *pads;
    int count;
} SpawnLevel;
int lvCheckCreateFlags(unsigned int flags);
int lvCheckCreateFlagsChallenge(unsigned int flags);
extern int numpads;

/**
 * Picks a random spawn pad that fits the flags and is not already used by another character.
 *
 * @param chr Address of the character info of the spawning character, passed as an int.
 * @param input Required spawn flag bits.
 * @return Pad number.
 * @note Falls back to any pad when the level has no spawn list or none fits.
 */
int lvGetRandomPad(int chr, int input) {
    register int flags __asm__("$19") = input;
    register SpawnLevel *setup __asm__("$17") = lvGetLevelSetup(lvlevelnum);
    int count, i, choice, first, pad;
    int *list;
    __asm__("" : "+r"(setup));
    if (!setup || !setup->count)
        return (int)(numpads * (newrnd() * (1.0f / 4294967296.0f)));
    if ((curgameparms[20] & 0x20001) == 1)
        flags |= 1 << (*(int *)(chr + 24) + 1);
    {
        register int *out __asm__("$20");
        count = 0;
        list = (int *)tmparray;
        i = 0;
        if (setup->count > 0) {
            unsigned off;
            off = 0;
            out = list;
            do {
                int ok;
                if ((curgameparms[20] & 0x20) && (unsigned int)curgameparms[17] < 2)
                    ok = lvCheckCreateFlagsChallenge(((SpawnPad *)(off + (unsigned)setup->pads))->flags);
                else
                    ok = lvCheckCreateFlags(((SpawnPad *)(off + (unsigned)setup->pads))->flags);
                if (ok && (((SpawnPad *)(off + (unsigned)setup->pads))->mask & flags) == flags) {
                    *out++ = i;
                    count++;
                }
                off += sizeof(SpawnPad);
            } while (++i < setup->count);
        }
    }
    if (!count)
        return newrnd() % numpads;
    first = choice = newrnd() % count;
    do {
        pad = setup->pads[list[choice]].pad;
        for (i = 0; i < lvnumplayers + numactivechars; i++) {
            if (chr != (int)&chrinfo[i] && chrinfo[i].pad == pad) {
                if (++choice == count)
                    choice = 0;
                pad = -1;
                if (choice == first) {
                    choice = newrnd() % count;
                    return setup->pads[list[choice]].pad;
                }
                break;
            }
        }
    } while (pad == -1);
    return pad;
}

/**
 * Picks a random spawn pad for a player.
 *
 * @param param0 Address of the character info of the player, passed as an int.
 * @return Pad number.
 */
int lvGetRandomPlayerSpawn(int param0) {
    return lvGetRandomPad(param0, 2);
}

/**
 * Picks a random spawn pad for an AI character.
 *
 * @param param0 Address of the character info of the character, passed as an int.
 * @return Pad number.
 */
int lvGetRandomAiSpawn(int param0) {
    return lvGetRandomPad(param0, 1);
}

typedef struct {
    int extref;
    unsigned int flags;
    int pad8;
    float pos[3];
    int pad18;
} LvPad;
extern LvPad *levelpads;
unsigned int newrnd(void);
/**
 * Picks a random pad within distance limits of a position.
 *
 * @param flags Flags carrying the minimum distance in the low byte and maximum in the next byte.
 * @param pos Reference position.
 * @return Pad external reference number.
 */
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
typedef struct {
    unsigned char pad0[140];
    float pos[3];
    unsigned char pad98[36];
    float look[3];
    unsigned char padc8[1620];
} LvPlayer;
extern LvPlayer *players;
float sqrtf(float);

/**
 * Picks a pad by distance limits and the position and facing of the players, so a spawn avoids their view.
 *
 * @param flags Flags carrying the distance limits and player reference.
 * @return Pad external reference number.
 */
int lvGetPseudoRandomPadExtref(int flags) {
    int n = numpads * 0.5f;
    float mind2 = 0.0f, maxd2 = mind2, threshold = mind2;
    LvPad *pad = 0;
    int ok = 0;
    int i, player;
    if (flags & 0x40000000) {
        float m = flags & 0xff;
        mind2 = m * m;
    }
    if (flags & 0x20000000) {
        float m = (flags & 0xff00) >> 8;
        maxd2 = m * m;
    }
    if (flags & 0x10000000)
        threshold = 0.96f;
    if (flags & 0x08000000)
        threshold = 0.71f;
    if (flags & 0x04000000)
        threshold = 0.0f;
    if (flags & 0x02000000)
        threshold = 0.0f;
    if (lvnumplayers == 1 || newrnd() * (1.0f / 4294967296.0f) > 0.5f) {

        for (i = 0; i < n; i++) {
            float d[4], e[4], dist, scale;
            int off = (i & 1) ? i : -i;
            int index = chrinfo[0].pad + off;
            if (index >= numpads)
                index -= numpads;
            if (index < 0)
                index += numpads;
            player = 0;
            pad = &levelpads[index];
            ok = 1;
            d[0] = pad->pos[0] - players[player].pos[0];
            d[1] = pad->pos[1] - players[player].pos[1];
            d[2] = pad->pos[2] - players[player].pos[2];
            dist = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
            if (dist > maxd2)
                ok = 0;
            if (ok && dist < mind2)
                ok = 0;
            if (ok && (flags & 0x1c000000)) {
                e[0] = d[0];
                e[1] = d[1];
                e[2] = d[2];
                {
                    float scale;
                    scale = 1.0f / sqrtf(e[0] * e[0] + e[1] * e[1] + e[2] * e[2]);
                    e[0] *= scale;
                    e[1] *= scale;
                    e[2] *= scale;
                }
                if (e[0] * players[player].look[0] + e[1] * players[player].look[1] +
                        e[2] * players[player].look[2] <
                    threshold)
                    ok = 0;
            }
            if (ok && (flags & 0x02000000)) {
                e[0] = d[0];
                e[1] = d[1];
                e[2] = d[2];
                scale = 1.0f / sqrtf(e[0] * e[0] + e[1] * e[1] + e[2] * e[2]);
                e[0] *= scale;
                e[1] *= scale;
                e[2] *= scale;
                if (e[0] * players[player].look[0] + e[1] * players[player].look[1] +
                        e[2] * players[player].look[2] >
                    threshold)
                    ok = 0;
            }
            if (ok)
                i = n;
        }
    } else {

        for (i = 0; i < n; i++) {
            float d[4], e[4], dist, scale;
            int off = (i & 1) ? i : -i;
            int index = chrinfo[1].pad + off;
            if (index >= numpads)
                index -= numpads;
            if (index < 0)
                index += numpads;
            player = 1;
            pad = &levelpads[index];
            ok = 1;
            d[0] = pad->pos[0] - players[player].pos[0];
            d[1] = pad->pos[1] - players[player].pos[1];
            d[2] = pad->pos[2] - players[player].pos[2];
            dist = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
            if (dist > maxd2)
                ok = 0;
            if (ok && dist < mind2)
                ok = 0;
            if (ok && (flags & 0x1c000000)) {
                e[0] = d[0];
                e[1] = d[1];
                e[2] = d[2];
                scale = 1.0f / sqrtf(e[0] * e[0] + e[1] * e[1] + e[2] * e[2]);
                e[0] *= scale;
                e[1] *= scale;
                e[2] *= scale;
                if (e[0] * players[player].look[0] + e[1] * players[player].look[1] +
                        e[2] * players[player].look[2] <
                    threshold)
                    ok = 0;
            }
            if (ok && (flags & 0x02000000)) {
                e[0] = d[0];
                e[1] = d[1];
                e[2] = d[2];
                scale = 1.0f / sqrtf(e[0] * e[0] + e[1] * e[1] + e[2] * e[2]);
                e[0] *= scale;
                e[1] *= scale;
                e[2] *= scale;
                if (e[0] * players[player].look[0] + e[1] * players[player].look[1] +
                        e[2] * players[player].look[2] >
                    threshold)
                    ok = 0;
            }
            if (ok)
                i = n;
        }
    }
    return ok ? pad->extref : ok;
}

/**
 * Resolves a setup data value to a pad reference.
 *
 * @param data Pad reference, or a negative value for a random pick.
 * @return Pad external reference number.
 */
int lvGetPadExtrefFromData(int data) {
    if (data < 0) {
        data = lvGetPseudoRandomPadExtref(data);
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

/**
 * Fills the pad number of each setup prop from its external reference.
 */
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
/**
 * Creates a prop from a setup entry, with special handling for special and water props.
 *
 * @param p Setup entry to create.
 */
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
/**
 * Tells whether a setup entry is active for the current game mode.
 *
 * @param flags Create flag bits of the entry.
 * @return 1 when the entry applies, else 0.
 */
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
/**
 * Tells whether a setup entry is active in a challenge.
 *
 * @param flags Create flag bits of the entry.
 * @return 1 when bit 0x200 is set, else 0.
 */
int lvCheckCreateFlagsChallenge(unsigned int flags) {
    unsigned int f = flags & 0x200;
    return f != 0;
}

typedef struct {
    int type;
    float pos[3];
    int param;
} LvEffect;
typedef struct {
    unsigned int flags;
    int prop;
    unsigned char pad08[20];
} LvPreA;
typedef struct {
    unsigned int flags;
    int prop;
    int type;
    float height;
    int pad10, options, extref;
    float x, y, z, angle;
    int pad;
} LvPreB;
typedef struct {
    int pad00;
    int prop;
    int volume, options;
} LvPreC;
typedef struct {
    unsigned int flags;
    int prop;
    int args[6];
} LvPreD;
typedef struct {
    int pad00;
    int prop;
    int flags, owner;
    float pos[3], yaw, origin[3], range, min, max, angle, velocity;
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
    LvEffect *fx;
    int numfx, intensity, weather;
} LvPreSetup;
void lvTileSetLevelPreload(void);
typedef struct {
    unsigned char pad00[100];
    unsigned char teams[4];
} LvPreParms;
void propAddPreLoad(int prop);

/**
 * Queues the assets that the level setup of the current level needs.
 *
 * @note Does nothing for the menu, demo and special levels.
 */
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
extern int challenge6a_barrel_pads[];

void *propNewPickupOnPadExtref(int, int, int, float, int, int, int, int, int, float, float, float,
                               float);
void enemyAddToWeaponList(void *, int);
void enemyAddToHealthList(void *, int);
void enemyAddToDropList(void *, int);
void enemyAddToBagList(void *, int);
void doorNewInVolume(int, int, int);
void *carPropNew(int, int, int, int, int, int, int);
void enemyAddToEscortList(void *);
void *remotePropNew(int, float *, float, float *, float, int, float, float, float, float, int, int);
void *specialfxNew(int, float *, float *, float *, int, int, int);
void weatherSet(int, int);
void playerSetStartPos(void *);
void enemySetup(void);

/**
 * Creates the props, enemies and pads of the current level from its setup table.
 *
 * @note Does nothing for the menu, demo and special levels.
 */
void lvLevelSetup(void) {
    LvPreSetup *setup = lvGetLevelSetup(lvlevelnum);
    int i;
    void *obj;
    if (lvlevelnum == 6 || lvlevelnum == 101 || lvlevelnum == 102 || lvlevelnum == 103 ||
        lvlevelnum == 104 || lvlevelnum == 105)
        return;
    if (lvlevelnum == 100)
        lvCreateTileSetSetup((LvTileSetSetup *)setup);
    if (setup) {
        int *combo = ((int *(*)(void))lvGetGunComboNums)();
        lvLevelSetPadNumbers();
        for (i = 0; i < setup->numa; i++) {
            LvPreA *p = &setup->a[i];
            if (lvCheckCreateFlags(p->flags))
                setupProp((LvSetupProp *)p);
        }
        for (i = 0; i < setup->numf; i++) {
            LvPreA *p = &setup->f[i];
            if (lvCheckCreateFlags(p->flags))
                setupProp((LvSetupProp *)p);
        }
        for (i = 0; i < setup->numb; i++) {
            LvPreB *p = &setup->b[i];
            obj = 0;
            if (lvCheckCreateFlags(p->flags)) {
                int n = lvGetPropNum(p->prop);
                if (n >= 0) {
                    int ammo = 0, quantity = 0;
                    int id;
                    if (p->prop >= 0)
                        id = p->prop;
                    else if (p->prop >= -5)
                        id = combo[-p->prop - 1];
                    else
                        id = 0;
                    if (p->type == 2) {

                        ammo = guns[guncombos[id].gun].ammo;
                        quantity = guns[guncombos[id].gun].quantity;
                        if (guns[guncombos[id].other].ammo == ammo)
                            quantity *= 2;
                    }
                    if (curgameparms[18] != 5 || p->type != 1) {
                        obj = propNewPickupOnPadExtref(n, p->type, id, p->height, p->options, p->extref,
                                                       ammo, quantity, 0, p->x, p->y, p->z, p->angle);
                    }
                    switch (p->type) {
                    case 2:
                        enemyAddToWeaponList(obj, p->pad);
                        break;
                    case 4:
                    case 8:
                        enemyAddToHealthList(obj, p->pad);
                        break;
                    case 16:
                        enemyAddToDropList(obj, p->pad);
                        break;
                    case 1:
                        if (curgameparms[18] != 5)
                            enemyAddToBagList(obj, p->pad);
                        break;
                    }
                    if ((unsigned)(-6 - p->prop) < 4 && curgameparms[18] == 2) {
                        void *bag = propNewPickupOnPadExtref(314 - p->prop, 1, id, p->height, p->options,
                                                             p->extref, 0, 0, 0, p->x, p->y, p->z, 0.5f);
                        enemyAddToBagList(bag, padNumFromExtref(p->extref));
                    }
                } else if (p->prop < -20) {
                    if (p->prop >= -25) {
                        LvGunCombo *gc = &guncombos[combo[-(p->prop + 20) - 1]];
                        p->options = guns[gc->gun].ammo;
                        {
                            int qty = guns[gc->gun].quantity;
                            int item = guns[gc->gun].pickup;
                            propNewPickupOnPadExtref(item, p->type, qty, p->height, p->options,
                                                     p->extref, 0, 0, 0, p->x, p->y, p->z, p->angle);
                        }
                    }
                }
            }
        }
        for (i = 0; i < setup->numc; i++) {
            LvPreC *p = &setup->c[i];
            if (lvCheckCreateFlags(p->pad00))
                doorNewInVolume(p->prop, p->volume, p->options);
        }
        if (lvlevelnum != 27 || curgameparms[18] == 7) {
            for (i = 0; i < setup->numd; i++) {
                LvPreD *p = &setup->d[i];
                if (lvCheckCreateFlags(p->flags)) {
                    obj = carPropNew(p->prop, p->args[0], p->args[1], p->args[2], p->args[3], p->args[4],
                                     p->args[5]);
                    if (curgameparms[18] == 4 && lvlevelnum == 11)
                        enemyAddToEscortList(obj);
                }
            }
        }
        for (i = 0; i < setup->nume; i++) {
            LvPreE *p = &setup->e[i];
            if (lvCheckCreateFlags(p->pad00)) {
                remotePropNew(p->prop, p->pos, p->yaw, p->origin, p->range, p->flags, p->min, p->max,
                              p->angle, p->velocity, p->owner, 0);
            }
        }
        for (i = 0; i < setup->numfx; i++) {
            LvEffect *p = &setup->fx[i];
            specialfxNew(p->type, p->pos, 0, 0, p->param, -1, 0);
        }
        weatherSet(setup->weather, setup->intensity);
    }
    for (i = 0; i < lvnumplayers; i++)
        playerSetStartPos(&players[i]);
    enemySetup();
    if ((curgameparms[20] & 0x20) && curgameparms[17] == 15) {
        for (i = 0; challenge6a_barrel_pads[i] >= 0; i++) {
            LvPad *p = &levelpads[padNumFromExtref(challenge6a_barrel_pads[i])];
            propNew(202, p->pos[0], p->pos[1] + 0.01f, p->pos[2], 0.0f);
        }
    }
}

/**
 * Tells whether the current level has an overseer.
 *
 * @return 1 for levels 2 and 23, else 0.
 */
int lvGetOverseerState(void) {
    if (lvlevelnum == 2 || lvlevelnum == 23) {
        return 1;
    }
    return 0;
}

/**
 * Gets the overseer sleep time of the current level.
 *
 * @return Seconds, 6 for level 23, 1.5 for level 2 and 0 otherwise.
 */
float lvGetOverseerBackSleepTime(void) {
    switch (lvlevelnum) {
    case 23:
        return 6.0f;
    case 2:
        return 1.5f;
    }
    return 0.0f;
}

extern int story_state1;
void doorClose(int id);
void doorOpen(int id);
void doorLock(int id);
int padGetLinkNum(int from, int to);
void linkDisable(int link);
void bgPortalDisableFromRooms(int from, int to);
void bgPortalDisable(int portal);

/**
 * Sets the starting doors, links and story flags of the current story level.
 */
void lvInitStoryState(void) {
    story_state1 = 0;
    switch (lvlevelnum) {
    case 23:
        doorClose(2);
        doorLock(2);
        linkDisable(padGetLinkNum(1035, 1238));
        doorClose(1);
        doorLock(1);
        linkDisable(padGetLinkNum(1029, 1428));
        if (curgameparms[19] == 0) {
            doorClose(3);
            doorLock(3);
            linkDisable(padGetLinkNum(1112, 1116));
            doorClose(4);
            doorLock(4);
            linkDisable(padGetLinkNum(1113, 1236));
        }
        if (curgameparms[19] == 1) {
            doorClose(5);
            doorLock(5);
            linkDisable(padGetLinkNum(1214, 1218));
        }
        if (curgameparms[19] == 1 || curgameparms[19] == 2) {
            doorClose(6);
            doorLock(6);
            linkDisable(padGetLinkNum(1169, 1505));
        }
        break;
    case 21:
        doorClose(2);
        doorLock(2);
        linkDisable(padGetLinkNum(1042, 1044));
        bgPortalDisableFromRooms(30, 33);
        doorClose(1);
        doorLock(1);
        linkDisable(padGetLinkNum(1143, 1050));
        bgPortalDisableFromRooms(36, 35);
        break;
    case 14:
        doorOpen(1);
        doorLock(1);
        doorClose(2);
        doorLock(2);
        linkDisable(padGetLinkNum(1141, 1381));
        doorOpen(3);
        doorLock(3);
        doorClose(4);
        doorLock(4);
        linkDisable(padGetLinkNum(1237, 1152));
        break;
    case 2:
        doorClose(1);
        doorLock(1);
        linkDisable(padGetLinkNum(1324, 1127));
        bgPortalDisableFromRooms(18, 21);
        break;
    case 5:
        if (curgameparms[19] == 1 || curgameparms[19] == 2) {
            linkDisable(padGetLinkNum(1244, 1245));
        }
        if (curgameparms[19] == 2) {
            linkDisable(padGetLinkNum(1212, 1396));
        }
        /* Fall through. */
    case 9:
        linkDisable(padGetLinkNum(1067, 1070));
        break;
    case 8:
        doorClose(1);
        doorClose(2);
        doorClose(3);
        doorClose(4);
        doorClose(5);
        doorClose(6);
        doorClose(7);
        doorClose(8);
        doorClose(9);
        doorClose(10);
        doorClose(11);
        doorClose(12);
        doorClose(13);
        doorLock(1);
        doorLock(2);
        doorLock(3);
        doorLock(4);
        doorLock(5);
        doorLock(6);
        doorLock(7);
        doorLock(8);
        doorLock(9);
        doorLock(10);
        doorLock(11);
        doorLock(12);
        doorLock(13);
        linkDisable(padGetLinkNum(1098, 1102));
        linkDisable(padGetLinkNum(1081, 1008));
        linkDisable(padGetLinkNum(1012, 1037));
        linkDisable(padGetLinkNum(1314, 1037));
        linkDisable(padGetLinkNum(1031, 1037));
        linkDisable(padGetLinkNum(1193, 1194));
        linkDisable(padGetLinkNum(1185, 1186));
        linkDisable(padGetLinkNum(1128, 1388));
        linkDisable(padGetLinkNum(1152, 1154));
        bgPortalDisableFromRooms(92, 93);
        bgPortalDisableFromRooms(90, 69);
        bgPortalDisableFromRooms(71, 95);
        bgPortalDisableFromRooms(70, 95);
        bgPortalDisable(91);
        bgPortalDisable(92);
        bgPortalDisable(93);
        bgPortalDisableFromRooms(78, 69);
        bgPortalDisableFromRooms(3, 18);
        bgPortalDisableFromRooms(5, 13);
        bgPortalDisableFromRooms(13, 14);
        bgPortalDisableFromRooms(86, 98);
        bgPortalDisableFromRooms(37, 31);
        if (curgameparms[19] == 1 || curgameparms[19] == 2) {
            doorClose(14);
            doorLock(14);
        }
        break;
    case 24:
        doorClose(1);
        doorLock(1);
        bgPortalDisableFromRooms(71, 15);
        linkDisable(padGetLinkNum(1173, 1101));
        doorClose(2);
        doorLock(2);
        bgPortalDisableFromRooms(48, 12);
        linkDisable(padGetLinkNum(1194, 1182));
        doorClose(3);
        doorLock(3);
        bgPortalDisableFromRooms(37, 75);
        linkDisable(padGetLinkNum(1157, 1118));
        doorClose(5);
        doorLock(5);
        bgPortalDisableFromRooms(72, 31);
        linkDisable(padGetLinkNum(1165, 1088));
        linkDisable(padGetLinkNum(1308, 1428));
        linkDisable(padGetLinkNum(1308, 1156));
        linkDisable(padGetLinkNum(1309, 1428));
        linkDisable(padGetLinkNum(1309, 1155));
        linkDisable(padGetLinkNum(1445, 1248));
        linkDisable(padGetLinkNum(1210, 1245));
        linkDisable(padGetLinkNum(1298, 1245));
        linkDisable(padGetLinkNum(1298, 1246));
        break;
    case 27:
        doorClose(5);
        doorLock(5);
        doorClose(6);
        doorLock(6);
        linkDisable(padGetLinkNum(1742, 1018));
        doorClose(7);
        doorLock(7);
        doorClose(8);
        doorLock(8);
        linkDisable(padGetLinkNum(1029, 1030));
        doorClose(1);
        doorLock(1);
        doorClose(2);
        doorLock(2);
        linkDisable(padGetLinkNum(1065, 1067));
        doorClose(3);
        doorLock(3);
        doorClose(4);
        doorLock(4);
        linkDisable(padGetLinkNum(1070, 1570));
        break;
    }
}
#ifdef VERSION_EU
__asm__(".pushsection .rodata\n.space 8\n.popsection");
#endif
