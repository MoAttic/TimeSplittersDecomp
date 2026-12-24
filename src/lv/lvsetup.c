/* TimeSplitters (USA) v2.00, lv/lvsetup.c. */
#include "../../include/enemy.h"
#include "../../include/gun_layout.h"
#include "../../include/lv.h"
#include "../../include/lvsetup.h"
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
#include "../../include/pad.h"
/* The compiled switches supply their original jump tables between these slices. */
/** Story mode progress state, cleared at program start. */
int story_state1 __attribute__((section(".sdata"))) = 0;
/** Weapon combo numbers built by `lvGetGunComboNums`. */
int tmpguns[6] __attribute__((section(".bss"))) = { 0 };
/** Candidate list shared by the random spawn and pad pickers. */
LastStandSpawn *tmparray[256] __attribute__((section(".bss"))) = { 0 };

/**
 * Header of one chunk of a map maker level file in `mmtempbuffer`.
 *
 * @behavior Names the data that follows and gives its length.
 */
typedef struct {
    /** Chunk tag: 0x1324627 tile counts, 0x1324628 tiles, 0x1324629 end. */
    int type;
    /** Bytes of data that follow the header. */
    int size;
} LvChunk;

void propAddPreLoad(int type);
#include "../../include/lvsetup_layout.h"
#include "../../include/lvsetup.h"
/**
 * Queues the prop models that the items of a map maker level need.
 *
 * @behavior Walks the tile chunks in `mmtempbuffer` and preloads the model of each item of type 5
 *     to 19, plus a team prop for types 5 to 8 when the team is on and `curgameparms[18]` is 2.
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
                    if ((unsigned int)k < 4 && ((LvTsParms *)curgameparms)->active[k] && curgameparms[18] == 2) {
                        propAddPreLoad(tileValue + 315);
                    }
                    q += 4;
                }
            }
        }
        p += hdr->size;
    }
}
void *memset(void *dst, int c, unsigned int n);
void *memAlloc(int size, int align);
/**
 * Sizes the setup tables of a map maker level.
 *
 * @behavior Zeroes the structure, counts items in `mmtempbuffer` (types 0 to 4 as pad references, 5
 *     to 19 as props) and allocates both arrays when nonempty.
 * @param[out] s setup to fill.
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
                    if (*(unsigned short *)q < 5) {
                        s->numextrefs++;
                    } else if ((unsigned short)(*(unsigned short *)q - 5) < 15) {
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

/**
 * Setup record that places a pad reference built from a tile item.
 *
 * @behavior Written by `lvCreateTileSetSetup` for item types 0 to 4.
 */
typedef struct {
    /** Set to 63. */
    int flags;
    /** Pad reference number, 1001 or above. */
    int ref;
    /** Value chosen by the item type: 127, 7, 11, 19 or 35. */
    int type;
    /** Not written. */
    int unused;
} TileRef;
/**
 * Setup record that places a prop or pickup built from a tile item.
 *
 * @behavior Written by `lvCreateTileSetSetup` for item types 5 to 19.
 */
typedef struct {
    /** Creation flags: 63, or 18, 1 or 16 for some item types. */
    int flags;
    /** Prop number. */
    int prop;
    /** Kind of prop: 16, 2, 1, 4 or 8. */
    int type;
    /** 0.5 or 1.0 for kinds 4 and 8, otherwise 0. */
    float value;
    /** Set to 0. */
    int a;
    /** Item type minus 4 for item types 5 to 8, otherwise 0. */
    int team;
    /** Pad reference number. */
    int ref;
    /** Set to 0. */
    int b;
    /** Set to 0. */
    int c;
    /** Set to 0. */
    int d;
    /** 0.17, or 0.47 for kind 1 other than prop 325. */
    float height;
    /** Not written. */
    int e;
} TileProp;
void exit(int);
/**
 * Turns the items placed in map maker tiles into a level setup.
 *
 * @behavior Allocates the tables, then writes a pad reference or prop entry for each item. Pad
 *     references number from 1001 across the tiles in order.
 * @param[out] s setup to fill.
 * @hazard An item whose pad is missing from the tile's pad data calls `exit(-1)`.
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
    prop = (TileProp *)s->props;
    ref = (TileRef *)s->extrefs;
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
                    int id, ext;
                    id = itemdefs[*(short *)q].prop;
                    for (k = 0; k < pads->count; k++)
                        if (pads->records[k].extref == *(short *)(q + 2))
                            break;
                    if (k >= pads->count)
                        exit(-1);
                    ext = start + k;
                    if (*(unsigned short *)q < 5) {
                        ref->flags = 63;
                        ref->ref = ext;
                        switch (*(short *)q) {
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
                    } else if ((unsigned short)(*(short *)q - 5) < 15) {
                        prop->flags = 63;
                        prop->prop = id;
                        prop->value = 0;
                        prop->a = 0;
                        prop->team = 0;
                        prop->b = 0;
                        prop->c = 0;
                        prop->d = 0;
                        prop->height = 0.17f;
                        switch ((short)(*(short *)q - 5)) {
                        case 0:
                        case 1:
                        case 2:
                        case 3:
                            prop->flags = 18;
                            prop->type = 16;
                            prop->team = *(short *)q - 4;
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
                            prop->value = valuesA[*(short *)q - 16];
                            break;
                        case 13:
                        case 14:
                            prop->type = 8;
                            prop->value = valuesB[*(short *)q - 18];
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
                    q += 4;
                }
                start += pads->count;
            }
        }
        p += hdr->size;
    }
}

/** The five objects of the prison setup, the `a` array of `setup_prison`. */
LvPreA prisonprops[5] = {
    { 0x1FF, 194, -9.1f, 0.0f, -14.1f, 1e+01f, -1 },
    { 0x1FF, 194, -9.1f, 0.0f, -14.9f, -5.0f, -1 },
    { 0x1FF, 194, -9.0f, 0.75f, -14.5f, 2.0f, -1 },
    { 0x1FF, 198, -4.6f, 0.0f, -28.0f, 0.0f, -1 },
    { 0x1FF, 196, -8.6f, 0.0f, -9.3f, 2.0f, -1 },
};

/**
 * The level setup table of the prison level.
 *
 * @behavior Holds the 28 words of an `LvPreSetup`: weapon preset 5 and the five objects of `prisonprops`. The other
 *     arrays are empty. `lvGetSTORYSetup` and `lvGetLevelSetup` hand it out.
 */
int setup_prison[28] = { 0, 5, (int)prisonprops, 5 };

/** Character type list of each level preset, chosen by `lvGetLevelChrTypeNums`. */
int chrpresets[17][11] = {
    { 71, 19, 26, 61, 60, 43, 44, 64, 42, 45, 41 },
    { 71, 45, 48, 49, 47, 46, 42, 64, 43, 44, 41 },
    { 71, 40, 41, 43, 44, 42, 64, 48, 49, 47, 45 },
    { 71, 28, 62, 63, 29, 27, 18, 18, 18, 18, 18 },
    { 71, 27, 18, 62, 50, 52, 51, 53, 63, 29, 28 },
    { 71, 55, 58, 57, 56, 50, 52, 51, 29, 18, 63 },
    { 69, 36, 38, 35, 37, 30, 57, 8, 9, 33, 34 },
    { 69, 33, 34, 32, 31, 30, 38, 36, 35, 37, 8 },
    { 69, 54, 30, 33, 34, 32, 31, 31, 37, 37, 36 },
    { 19, 44, 43, 60, 62, 63, 29, 36, 38, 35, 0 },
    { 12, 13, 14, 15, 19, 26, 44, 64, 60, 61, 0 },
    { 2, 3, 16, 17, 62, 63, 28, 29, 18, 27, 0 },
    { 8, 9, 6, 7, 33, 34, 36, 38, 35, 37, 0 },
    { 10, 11, 40, 41, 42, 49, 45, 48, 47, 46, 0 },
    { 0, 1, 4, 5, 50, 53, 51, 55, 58, 56, 0 },
    { 40, 41, 64, 43, 44, 42, 60, 61, 43, 44, 0 },
    { 69, 71, 69, 71, 69, 71, 69, 71, 69, 71, 0 },
};

#ifdef VERSION_US_1_1
/** Menu names of the character sets of the arcade options. */
char *arcadechrsetnames[8] = {
    "Default", "Period Horror", "Usual Suspects", "Space Opera",
    "Horror Shocker", "Law and Order", "The Living Dead", "TimeSplitters",
};
#else
/** Text ids of the character set names of the arcade options. */
s16 arcadechrsetnames[8] = { 855, 856, 857, 858, 859, 860, 861, 862 };
#endif

/** Character type list of the levels without a preset of their own. */
int default_chrset[12] = { 12, 0, 21, 1, 4, 5, 14, 15, 0, 0, 0, 0 };

/** Character type list of challenge 26. */
int challenge9c_chrset[12] = {
    69, 70, 69, 71, 69, 72, 69, 71, 69, 69, 69, 0,
};

/** The five weapon combo numbers of each weapon set preset. */
int gunpresets[18][5] = {
    { 28, 12, 27, 22, 21 },
    { 12, 13, 22, 30, 21 },
    { 1, 22, 30, 25, 3 },
    { 1, 25, 3, 30, 26 },
    { 1, 26, 30, 6, 16 },
    { 1, 5, 24, 6, 16 },
    { 10, 24, 18, 14, 11 },
    { 7, 8, 9, 17, 11 },
    { 7, 8, 9, 14, 11 },
    { 1, 3, 10, 9, 11 },
    { 27, 13, 22, 30, 23 },
    { 2, 25, 3, 30, 26 },
    { 10, 8, 16, 14, 11 },
    { 28, 12, 1, 10, 7 },
    { 1, 25, 3, 24, 19 },
    { 2, 10, 5, 16, 18 },
    { 12, 22, 30, 21, 20 },
    { 32, 32, 32, 32, 32 },
};





/**
 * Gives the set of character types that populate a level.
 *
 * @behavior Picks a preset list by level, or the challenge 26 set when that challenge runs.
 * @param level level id.
 * @return character type list. Unlisted levels get `default_chrset`.
 */
int *lvGetLevelChrTypeNums(int level) {
    if ((curgameparms[20] & 0x20) && curgameparms[17] == 26) {
        return challenge9c_chrset;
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
        return default_chrset;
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
    return default_chrset;
}

#ifdef VERSION_US_1_1
/** Menu names of the weapon sets of the arcade options, ended by null. */
char *arcadegunsetnames[10] = {
    "Default", "Retro", "Heat", "Plasma", "Handguns",
    "Remote Mines", "Proximity Mines", "Timed Mines", "Bricks",
};
#else
/** Text ids of the weapon set names of the arcade options. */
s16 arcadegunsetnames[9] = { 855, 863, 864, 865, 866, 867, 868, 869, 870 };
#endif

/** The level setup table of a map maker level, filled by the tile set setup functions. */
unsigned char setup_tileset[112] = { 0 };

/**
 * Resolves the character type of one enemy slot.
 *
 * @behavior Starts from the level list. In game mode 7, active character cheats replace the choice
 *     with type 20 to 24.
 * @param slot slot number. 11 and above use entry 0.
 * @param[out] selected type to use.
 * @param[out] levelDefault type the level itself assigns to the slot.
 * @note With several cheats on, the one with the highest bit wins.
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


int frontmpgGetGunComboNum(int i);
int *challengeGetSetup(void);
/**
 * Gives the five weapon combos available in the current game.
 *
 * @behavior Chooses by cheats, game mode, level setup, challenge or the front end weapon choices.
 * @param param0 unused.
 * @return address of five combo numbers, as an int.
 * @hazard The result MAY be the shared `tmpguns` buffer, which the next call overwrites.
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
            LvPreSetup *setup = lvGetLevelSetup(lvlevelnum);
            if (setup) {
                return (int)gunpresets[setup->gunpreset];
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
 * Tells whether a weapon combo is allowed in the current game.
 *
 * @behavior Searches the list from `lvGetGunComboNums`.
 * @param combo combo number.
 * @param param1 unused.
 * @return 1 when listed, otherwise 0.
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






















/**
 * Gives the arcade setup table of a level.
 *
 * @behavior Maps the level id to its table. Level 100 gives the tile set table.
 * @param level level id.
 * @return the table, or null when the level has none.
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












/**
 * Gives the story setup table of a level.
 *
 * @behavior Maps the level id to its table.
 * @param level level id.
 * @return the table, or null when the level has none.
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
 * Gives the setup table that the current game mode uses for a level.
 *
 * @behavior Level 1 always uses the prison table and levels 3, 4 and 7 have none. Otherwise game
 *     mode 7 takes the story table and other modes the arcade table.
 * @param level level id.
 * @return the table, or null.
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
unsigned short *mmfileGetInfo(void *buf);

/**
 * Resolves a setup prop id, which may be symbolic, to a prop model number.
 *
 * @behavior Negative ids stand for the current weapons, team items or themed scenery chosen by
 *     level or map file.
 * @param propid prop id from a setup.
 * @return model number, -25 to -21 unchanged, or 0x80000000 when it resolves to nothing.
 * @note Challenge 7 turns prop 324 into 334. Level 100 takes its theme from the loaded map file.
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
        int gun = gc->right;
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





unsigned int newrnd(void);

/**
 * Picks the next spawn of a Last Stand group, avoiding occupied pads.
 *
 * @behavior Starts at a random member of the group and steps on past any whose pad an active
 *     character stands on.
 * @param group spawn group.
 * @return the spawn entry, or null when there is none or all pads are taken.
 * @hazard Candidates are collected in `tmparray` without a capacity check.
 */
LastStandSpawn *lvGetRandomLastStandNPC(int group) {
    LvPreSetup *setup = lvGetLevelSetup(lvlevelnum);
    int count = 0;
    int i;
    int choice;
    int first;
    LastStandSpawn *spawn;
    LastStandSpawn **list;

    if (!setup || !setup->numchars) {
        return 0;
    }
    for (i = 0; i < setup->numchars; i++) {
        if (setup->chars[i].group == group) {
            count++;
        }
    }
    if (count == 0) {
        return 0;
    }
    list = tmparray;
    count = 0;
    for (i = 0; i < setup->numchars; i++) {
        if (setup->chars[i].group == group) {
            list[count++] = &setup->chars[i];
        }
    }
    choice = newrnd() % count;
    first = choice;
    do {
        int pad;
        spawn = list[choice];
        pad = padNumFromExtref(spawn->extref);
        for (i = 0; i < lvnumplayers + numactivechars; i++) {
            if (chrinfo[i].behavior && chrinfo[i].curPad == pad) {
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

int lvCheckCreateFlags(unsigned int flags);
int lvCheckCreateFlagsChallenge(unsigned int flags);


/**
 * Picks a spawn pad suited to a character and free of other characters.
 *
 * @behavior Chooses at random among setup spawn pads whose create flags apply and whose mask holds
 *     the required bits, adding the team bit in team games, then steps past occupied pads.
 * @param chr address of the spawning character's info record.
 * @param input required spawn mask bits.
 * @return pad number.
 * @note Without a spawn list or a match it returns any level pad. When every match is occupied it
 *     returns a random match.
 */
int lvGetRandomPad(int chr, int input) {
    register int flags __asm__("$19") = input;
    register LvPreSetup *setup __asm__("$17") = lvGetLevelSetup(lvlevelnum);
    int count, i, choice, first, pad;
    int *list;
    __asm__("" : "+r"(setup));
    if (!setup || !setup->numextrefs)
        return (int)(numpads * (newrnd() * (1.0f / 4294967296.0f)));
    if ((curgameparms[20] & 0x20001) == 1)
        flags |= 1 << (*(int *)(chr + 24) + 1);
    {
        register int *out __asm__("$20");
        count = 0;
        list = (int *)tmparray;
        i = 0;
        if (setup->numextrefs > 0) {
            unsigned off;
            off = 0;
            out = list;
            do {
                int ok;
                if ((curgameparms[20] & 0x20) && (unsigned int)curgameparms[17] < 2)
                    ok = lvCheckCreateFlagsChallenge(((SpawnPad *)(off + (unsigned)setup->extrefs))->kind);
                else
                    ok = lvCheckCreateFlags(((SpawnPad *)(off + (unsigned)setup->extrefs))->kind);
                if (ok && (((SpawnPad *)(off + (unsigned)setup->extrefs))->mask & flags) == flags) {
                    *out++ = i;
                    count++;
                }
                off += sizeof(SpawnPad);
            } while (++i < setup->numextrefs);
        }
    }
    if (!count)
        return newrnd() % numpads;
    first = choice = newrnd() % count;
    do {
        pad = setup->extrefs[list[choice]].padnum;
        for (i = 0; i < lvnumplayers + numactivechars; i++) {
            if (chr != (int)&chrinfo[i] && chrinfo[i].curPad == pad) {
                if (++choice == count)
                    choice = 0;
                pad = -1;
                if (choice == first) {
                    choice = newrnd() % count;
                    return setup->extrefs[list[choice]].padnum;
                }
                break;
            }
        }
    } while (pad == -1);
    return pad;
}

/**
 * Picks a spawn pad for a player.
 *
 * @behavior `lvGetRandomPad` with mask bit 2.
 * @param param0 address of the player's character info record.
 * @return pad number.
 */
int lvGetRandomPlayerSpawn(int param0) {
    return lvGetRandomPad(param0, 2);
}

/**
 * Picks a spawn pad for a computer character.
 *
 * @behavior `lvGetRandomPad` with mask bit 1.
 * @param param0 address of the character's info record.
 * @return pad number.
 */
int lvGetRandomAiSpawn(int param0) {
    return lvGetRandomPad(param0, 1);
}

unsigned int newrnd(void);
/**
 * Picks a random pad within a distance band of a position.
 *
 * @behavior Tries up to half as many random pads as the level has. Level 100 accepts only pads with
 *     flag 0x10.
 * @param flags bit 30 enables the minimum distance in bits 0 to 7, bit 29 the maximum in bits 8 to
 *     15.
 * @param pos reference position, three floats.
 * @return the pad's external reference, or 0 when no try fits.
 * @note Without bit 29 the maximum is 0, so only a pad exactly at `pos` passes.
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
float sqrtf(float);

/**
 * Picks a pad near a player, filtered by distance and by where that player is looking.
 *
 * @behavior Uses player 0, or with even odds player 1 in multiplayer. It searches pads fanning out
 *     from that character's pad, testing the distance band and the view direction.
 * @param flags bits 30 and 29 enable the distances in bits 0 to 7 and 8 to 15. Bits 28, 27 and 26
 *     require the pad in view (cosine at least 0.96, 0.71 or 0). Bit 25 requires it behind.
 * @return the pad's external reference, or 0 when none fits.
 * @note Without bit 29 the maximum distance is 0.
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
            int index = chrinfo[0].curPad + off;
            if (index >= numpads)
                index -= numpads;
            if (index < 0)
                index += numpads;
            player = 0;
            pad = &levelpads[index];
            ok = 1;
            d[0] = pad->pos[0] - players[player].origin[0];
            d[1] = pad->pos[1] - players[player].origin[1];
            d[2] = pad->pos[2] - players[player].origin[2];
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
                if (e[0] * players[player].dir[1][0] + e[1] * players[player].dir[1][1] +
                        e[2] * players[player].dir[1][2] <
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
                if (e[0] * players[player].dir[1][0] + e[1] * players[player].dir[1][1] +
                        e[2] * players[player].dir[1][2] >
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
            int index = chrinfo[1].curPad + off;
            if (index >= numpads)
                index -= numpads;
            if (index < 0)
                index += numpads;
            player = 1;
            pad = &levelpads[index];
            ok = 1;
            d[0] = pad->pos[0] - players[player].origin[0];
            d[1] = pad->pos[1] - players[player].origin[1];
            d[2] = pad->pos[2] - players[player].origin[2];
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
                if (e[0] * players[player].dir[1][0] + e[1] * players[player].dir[1][1] +
                        e[2] * players[player].dir[1][2] <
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
                if (e[0] * players[player].dir[1][0] + e[1] * players[player].dir[1][1] +
                        e[2] * players[player].dir[1][2] >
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
 * Resolves a setup pad value that may ask for a random pad.
 *
 * @behavior Negative values are passed as flags to `lvGetPseudoRandomPadExtref`.
 * @param data pad external reference, or negative flags.
 * @return pad external reference.
 */
int lvGetPadExtrefFromData(int data) {
    if (data < 0) {
        data = lvGetPseudoRandomPadExtref(data);
    }
    return data;
}


/**
 * Translates the pad references of the level setup into pad numbers.
 *
 * @behavior Writes `padnum` of every pad reference entry and of each prop whose id resolves to a
 *     model.
 */
void lvLevelSetPadNumbers(void) {
    LvsetupLvSetup *s = (LvsetupLvSetup *)lvGetLevelSetup(lvlevelnum);
    int i;
    if (s != 0) {
        for (i = 0; i < s->numprops; i++) {
            LvPreB *p = &s->props[i];
            if (lvGetPropNum(p->prop) >= 0) {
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
 * Spawns one scenery entry of a level setup.
 *
 * @behavior Creates a special or water prop according to its type, otherwise a plain prop that is
 *     added to the enemy prop list.
 * @param p setup entry.
 */
void setupProp(LvsetupLvSetupProp *p) {
    switch (getPropType(p->prop)) {
    case 128:
        specialPropNew(p->prop, p->x, p->y, p->z, p->angle, p->extref);
        break;
    case 1024:
        waterPropNew(p->prop, p->x, p->y, p->z, p->angle);
        break;
    default:
        enemyAddToPropList(propNew(p->prop, p->x, p->y, p->z, p->angle));
        break;
    }
}
/**
 * Tells whether a setup entry belongs to the current game mode and difficulty.
 *
 * @behavior Tests the bit for game modes 1 to 6, or for mode 7 the bit of the difficulty (0x40,
 *     0x80, 0x100).
 * @param flags create flags of the entry.
 * @return 1 when the entry applies, otherwise 0.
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
 * Tells whether a setup entry belongs to a challenge.
 *
 * @behavior Tests bit 0x200.
 * @param flags create flags of the entry.
 * @return 1 when set, otherwise 0.
 */
int lvCheckCreateFlagsChallenge(unsigned int flags) {
    unsigned int f = flags & 0x200;
    return f != 0;
}

void lvTileSetLevelPreload(void);
void propAddPreLoad(int prop);

/**
 * Queues the models that the level setup will spawn.
 *
 * @behavior Preloads the props, pickups, doors, cars, remote props and effects of the setup, or the
 *     map maker items on level 100, plus the barrel of challenge 15.
 * @note Levels 6 and 101 to 105 are skipped.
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
        for (i = 0; i < setup->numprops; i++) {
            LvPreB *p = &setup->props[i];
            if (lvCheckCreateFlags(p->flags)) {
                int n = lvGetPropNum(p->prop);
                if (n >= 0) {
                    propAddPreLoad(n);
                } else if (p->prop < -20) {
                    if (p->prop >= -25) {
                        LvGunCombo *gc = &guncombos[combo[-(p->prop + 20) - 1]];
                        propAddPreLoad(guns[gc->right].pickup);
                    }
                }
                if ((unsigned int)(-6 - p->prop) < 4 && ((LvPreParms *)curgameparms)->active[-6 - p->prop] &&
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
 * Populates the level from its setup table.
 *
 * @behavior Spawns scenery, pickups, doors, cars, remote props and special effects that match the
 *     game, sets the weather, places the players and runs `enemySetup`. Level 100 first builds its
 *     table from the map tiles.
 * @note Levels 6 and 101 to 105 are skipped. Level 27 has cars only in game mode 7. Game mode 5
 *     spawns no type 1 pickups from the pickup list.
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
                setupProp((LvsetupLvSetupProp *)p);
        }
        for (i = 0; i < setup->numf; i++) {
            LvPreA *p = &setup->f[i];
            if (lvCheckCreateFlags(p->flags))
                setupProp((LvsetupLvSetupProp *)p);
        }
        for (i = 0; i < setup->numprops; i++) {
            LvPreB *p = &setup->props[i];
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

                        ammo = guns[guncombos[id].right].ammotype;
                        quantity = guns[guncombos[id].right].quantity;
                        if (guns[guncombos[id].left].ammotype == ammo)
                            quantity *= 2;
                    }
                    if (curgameparms[18] != 5 || p->type != 1) {
                        obj = propNewPickupOnPadExtref(n, p->type, id, p->height, p->options, p->extref,
                                                       ammo, quantity, 0, p->x, p->y, p->z, p->angle);
                    }
                    switch (p->type) {
                    case 2:
                        enemyAddToWeaponList(obj, p->padnum);
                        break;
                    case 4:
                    case 8:
                        enemyAddToHealthList(obj, p->padnum);
                        break;
                    case 16:
                        enemyAddToDropList(obj, p->padnum);
                        break;
                    case 1:
                        if (curgameparms[18] != 5)
                            enemyAddToBagList(obj, p->padnum);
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
                        p->options = guns[gc->right].ammotype;
                        {
                            int qty = guns[gc->right].quantity;
                            int item = guns[gc->right].pickup;
                            propNewPickupOnPadExtref(item, p->type, qty, p->height, p->options,
                                                     p->extref, 0, 0, 0, p->x, p->y, p->z, p->angle);
                        }
                    }
                }
            }
        }
        for (i = 0; i < setup->numc; i++) {
            LvPreC *p = &setup->c[i];
            if (lvCheckCreateFlags(p->create))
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
            if (lvCheckCreateFlags(p->create)) {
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
 * @behavior Depends only on the level number.
 * @return 1 for levels 2 and 23, otherwise 0.
 */
int lvGetOverseerState(void) {
    if (lvlevelnum == 2 || lvlevelnum == 23) {
        return 1;
    }
    return 0;
}

/**
 * Gives the overseer back sleep time of the current level.
 *
 * @behavior Depends only on the level number.
 * @return 6.0 on level 23, 1.5 on level 2, otherwise 0.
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


void doorClose(int id);
void doorOpen(int id);
void doorLock(int id);
int padGetLinkNum(int from, int to);
void linkDisable(int link);
void bgPortalDisableFromRooms(int from, int to);
void bgPortalDisable(int portal);

/**
 * Locks the level into its opening story state.
 *
 * @behavior Clears `story_state1`, then closes, opens and locks doors and disables path links and
 *     portals for the current level, some only at certain difficulties.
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
#endif
