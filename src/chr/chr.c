/* TimeSplitters (USA) v2.00, chr/chr.c. */

typedef unsigned char u8;

typedef struct {
    short unk0;
    short name;
#ifdef VERSION_US_1_1
    char *text;
#endif
    int unk4;
    int model;
    int model2;
    u8 pad[24];
    float scale;
} ChrDef;

extern int restart;
extern int lvlevelnum;
typedef struct {
    unsigned char pad0[24];
    int team;
    int unk1c;
    short losses[2296];
} ChrLossEntry;

typedef struct {
    unsigned char pad0[16];
    int homeTeam;
} ChrFlag;

typedef struct {
    unsigned char pad0[352];
    ChrLossEntry *chr;
} ChrTeamProp;

typedef struct {
    unsigned char pad0[352];
    ChrFlag *flag;
} ChrFlagProp;

extern void *chrinfo;
extern int curgameparms[];
extern int teamflag[5];
extern int lvnumplayers;
extern int numactivechars;
extern ChrDef chrs[];
#ifdef VERSION_EU
extern int s_LastHitPart__003c9c94;
extern int s_PossibleLastHitPart__003c9c98;
#define chr_s_LastHitPart s_LastHitPart__003c9c94
#define chr_s_PossibleLastHitPart s_PossibleLastHitPart__003c9c98
#elif defined(VERSION_US_1_1)
extern int s_LastHitPart__003a40f8;
extern int s_PossibleLastHitPart__003a40fc;
#define chr_s_LastHitPart s_LastHitPart__003a40f8
#define chr_s_PossibleLastHitPart s_PossibleLastHitPart__003a40fc
#else
extern int s_LastHitPart__003afa2c;
extern int s_PossibleLastHitPart__003afa30;
#define chr_s_LastHitPart s_LastHitPart__003afa2c
#define chr_s_PossibleLastHitPart s_PossibleLastHitPart__003afa30
#endif

void *memset(void *dst, int c, unsigned int n);
void *memAlloc(int size, int align);

typedef struct {
    unsigned char pad0[108];
    int owner;
} ChrMine;

typedef struct {
    unsigned char pad0[8];
    int unk8;
    unsigned char padc[260 - 12];
    int combo;
    int unk108;
    int lefttype;
    unsigned char pad110[332 - 272];
    void *leftprop;
    unsigned char pad150[376 - 336];
    int righttype;
    unsigned char pad17c[440 - 380];
    void *rightprop;
    unsigned char pad1bc[484 - 444];
    void *bagprop;
    int clip[33];
    unsigned char pad26c[2704 - 620];
    unsigned int flags;
    unsigned char pada94[3020 - 2708];
    void *prop;
    unsigned char padbd0[4544 - 3024];
    ChrMine *mines[20];
} ChrGunClear;

void updateTeamFlags(ChrTeamProp *prop, ChrFlagProp *bagprop, int pickedUp);
void propDrop(void *prop, ChrGunClear *chr, void *hand);

__asm__(".include \"asm/data/chr/chr.c.0/data.s\"");
#if defined(VERSION_US_1_1)
__asm__(".include \"asm/data/chr/chr.c.0/rodata.0000_0490.s\"");
#elif defined(VERSION_EU)
__asm__(".include \"asm/data/chr/chr.c.0/rodata.0000_0030.s\"");
#else
__asm__(".include \"asm/data/chr/chr.c.0/rodata.0000_0010.s\"");
#endif
__asm__(".include \"asm/data/chr/chr.c.0/lit4.s\"");
__asm__(".include \"asm/data/chr/chr.c.0/sdata.s\"");

void chrReset(void);
void chrRestart(void) {
    int n = (lvlevelnum == 102) ? 4 : 108;
    memset(chrinfo, 0, n * 4624);
}
void chrReset(void) {
    int n = (lvlevelnum == 102) ? 4 : 108;
    chrinfo = memAlloc(n * 4624, 1);
    chrRestart();
}
void chrEnd(void) {
    if (!restart) {
        chrinfo = 0;
    }
}

void chrConfirmLastHitPart(void) {
    chr_s_LastHitPart = chr_s_PossibleLastHitPart;
}

int chrGetLastHitPart(void) {
    return chr_s_LastHitPart;
}

void chrSetLastHitPart(int part) {
    chr_s_LastHitPart = part;
}

__asm__(".include \"asm/fn/chrAddFloorMoveToPos.s\"");
__asm__(".include \"asm/fn/FindBestBonePos.s\"");
__asm__(".include \"asm/fn/FindPartCenterPos.s\"");
__asm__(".include \"asm/fn/InitialiseChrBoundingBoxData.s\"");
__asm__(".include \"asm/fn/chrLineTestChr.s\"");
__asm__(".include \"asm/fn/chrSwipeTestChr.s\"");
typedef struct {
    unsigned char pad0[292];
    unsigned short flags;
} CnObj;

typedef struct {
    unsigned char pad0[12];
    float x;
    float y;
    float z;
    float angle;
} CnPad;

typedef struct CnChr CnChr;

typedef struct {
    unsigned char pad0[16];
    int type;
    unsigned char pad14[12];
    CnObj *obj;
    unsigned char pad24[40];
    float unk4c;
    float unk50;
    unsigned char pad54[268];
    CnChr *chr;
} CnProp;

struct CnChr {
    int chrnum;
    short type;
    short head;
    int unk8;
    int padc;
    char *name;
    int colour;
    int team;
    int pad1c;
    unsigned char unk20[216];
    int unkf8;
    unsigned char padfc[80];
    int unk14c;
    unsigned char pad150[104];
    int unk1b8;
    unsigned char pad1bc[40];
    int unk1e4;
    unsigned char pad1e8[2352];
    float scale;
    unsigned char padb1c[176];
    CnProp *prop;
    unsigned char padbd0[1600];
};

typedef struct {
    int unk0;
    int colour;
} CnTeam;

extern int chrnew_lastchrnum;
extern CnPad *levelpads;
#ifndef VERSION_US_1_1
extern int cur_language;
extern char **languages[];
#endif
extern unsigned int charcolours[];
extern CnTeam teamNames[];
__asm__(".set teamNames, teamdata - 8");
CnProp *propNew(int model, float x, float y, float z, float angle);
void chrRespawnCn(CnChr *c) __asm__("chrRespawn");
void InitialiseChrBoundingBoxData(CnChr *c);

CnProp *chrNew(int type, int head, int alt, int chrnum, int pad, int bbox, float x, float y, float z, float angle) {
    CnProp *prop;
    CnChr *c;
    int model;
    chrnew_lastchrnum = type;
    if (alt) {
        model = chrs[type].model2;
    } else {
        model = chrs[type].model;
    }
    if (pad < 0) {
        prop = propNew(model, x, y, z, angle);
    } else {
        prop = propNew(model, levelpads[pad].x, levelpads[pad].y, levelpads[pad].z, levelpads[pad].angle);
    }
    c = &((CnChr *)chrinfo)[chrnum];
    prop->type = 289;
    prop->obj->flags |= 0xc000;
    c->chrnum = chrnum;
    c->unk8 = 0;
    prop->unk50 = prop->unk4c;
    prop->chr = c;
    c->prop = prop;
    c->type = type;
    c->head = head;
    if (curgameparms[18] == 7 || (curgameparms[20] & 0x100) || (curgameparms[18] == 6 && lvlevelnum == 8)) {
        if ((head >= 40 && head < 45) || head == 60 || head == 61 || head == 64) {
            if (c->chrnum >= lvnumplayers) {
                c->unk8 = 1;
            }
        }
    }
    if (head >= 79) {
        c->unk8 = 3;
    }
    if (curgameparms[18] == 7 || (curgameparms[20] & 0x400)) {
        if (head >= 69 && head < 73) {
            c->unk8 = 2;
        }
    }
    if (curgameparms[20] & 1) {
        switch (curgameparms[18]) {
        case 6:
            c->team = 5;
            break;
        case 7:
            if (c->chrnum < lvnumplayers) {
                c->team = 1;
                break;
            }
            c->team = 5;
            break;
        default:
            c->team = 5;
            break;
        }
        c->colour = (c->team + teamNames)->colour;
    } else {
        c->team = chrnum + 1;
        c->colour = charcolours[chrnum % 14];
    }
#ifdef VERSION_US_1_1
    c->name = chrs[type].text;
#else
    c->name = languages[cur_language][chrs[type].name];
#endif
    memset(c->unk20, 0, 216);
    c->unkf8 = 0;
    c->unk1b8 = 0;
    c->unk14c = 0;
    c->unk1e4 = 0;
    chrRespawnCn(c);
    c->scale = chrs[type].scale;
    if (bbox) {
        InitialiseChrBoundingBoxData(c);
    }
    return prop;
}
__asm__(".include \"asm/fn/chrRespawn.s\"");
int chrGetChrHeadPropUse(int body, int head) {
    head = -1;
    switch (body) {
    case 0:
        head = 431;
        break;
    case 1:
        head = 432;
        break;
    case 2:
        head = 433;
        break;
    case 3:
        head = 434;
        break;
    case 4:
        head = 435;
        break;
    case 5:
        head = 436;
        break;
    case 6:
        head = 437;
        break;
    case 7:
        head = 438;
        break;
    case 8:
        head = 439;
        break;
    case 9:
        head = 440;
        break;
    case 10:
        head = 441;
        break;
    case 11:
        head = 442;
        break;
    case 12:
        head = 443;
        break;
    case 13:
        head = 444;
        break;
    case 14:
        head = 445;
        break;
    case 15:
        head = 446;
        break;
    case 16:
        head = 447;
        break;
    case 17:
        head = 448;
        break;
    case 18:
        head = 449;
        break;
    case 19:
        head = 450;
        break;
    case 20:
        head = 451;
        break;
    case 21:
        head = 452;
        break;
    case 22:
        head = 453;
        break;
    case 23:
        head = 454;
        break;
    case 24:
        head = 455;
        break;
    case 26:
        head = 456;
        break;
    case 27:
        head = 457;
        break;
    case 28:
        head = 458;
        break;
    case 29:
        head = 459;
        break;
    case 30:
        head = 460;
        break;
    case 31:
        head = 461;
        break;
    case 32:
        head = 462;
        break;
    case 33:
        head = 463;
        break;
    case 34:
        head = 464;
        break;
    case 35:
        head = 465;
        break;
    case 36:
        head = 466;
        break;
    case 37:
        head = 467;
        break;
    case 38:
        head = 468;
        break;
    case 40:
        head = 469;
        break;
    case 41:
        head = 470;
        break;
    case 42:
        head = 471;
        break;
    case 43:
        head = 472;
        break;
    case 44:
        head = 473;
        break;
    case 45:
        head = 474;
        break;
    case 46:
        head = 475;
        break;
    case 47:
        head = 476;
        break;
    case 48:
        head = 477;
        break;
    case 49:
        head = 478;
        break;
    case 50:
        head = 479;
        break;
    case 51:
        head = 480;
        break;
    case 52:
        head = 481;
        break;
    case 53:
        head = 482;
        break;
    case 54:
        head = 483;
        break;
    case 55:
        head = 484;
        break;
    case 56:
        head = 485;
        break;
    case 57:
        head = 486;
        break;
    case 58:
        head = 487;
        break;
    case 60:
        head = 488;
        break;
    case 61:
        head = 489;
        break;
    case 62:
        head = 490;
        break;
    case 63:
        head = 491;
        break;
    case 64:
        head = 492;
        break;
    case 69:
        head = 493;
        break;
    case 70:
        head = 494;
        break;
    case 71:
        head = 495;
        break;
    case 72:
        head = 496;
        break;
    }
    return head;
}
#if defined(VERSION_US_1_1)
__asm__(".include \"asm/data/chr/chr.c.0/rodata.05b4_05c0.s\"");
#elif defined(VERSION_EU)
__asm__(".include \"asm/data/chr/chr.c.0/rodata.0154_0160.s\"");
#else
__asm__(".include \"asm/data/chr/chr.c.0/rodata.0134_0140.s\"");
#endif
extern unsigned int allowedcheats;
extern unsigned int selectedcheats;
extern unsigned int unlockedcheats;
int chrGetChrHeadPropUse(int body, int head);

int chrGetChrHeadProp(int body, int head) {
    int prop;

    if ((allowedcheats & selectedcheats & unlockedcheats & 0x4000) != 0) {
        prop = chrGetChrHeadPropUse(body, head);
    } else {
        switch (head) {
        case 40:
        case 41:
        case 42:
        case 43:
        case 44:
        case 45:
        case 46:
        case 47:
        case 48:
        case 49:
        case 60:
        case 61:
        case 64:
            prop = chrGetChrHeadPropUse(body, head);
            break;
        default:
            prop = -1;
            break;
        }
    }
    return prop;
}
#if defined(VERSION_US_1_1)
__asm__(".include \"asm/data/chr/chr.c.0/rodata.0624_0630.s\"");
#elif defined(VERSION_EU)
__asm__(".include \"asm/data/chr/chr.c.0/rodata.01c4_01d0.s\"");
#else
__asm__(".include \"asm/data/chr/chr.c.0/rodata.01a4_01b0.s\"");
#endif
typedef struct {
    int idx;
    int pad4[4];
    unsigned int col;
    int team;
} ChrSelect;

typedef struct {
    int unk0;
    unsigned int col;
} ChrTeamCol;

extern ChrTeamCol teamdata[];
extern unsigned int charcolours[];

void chrSelectTeam(ChrSelect *chr) {
    int idx = chr->idx;
    int team;
    if (lvlevelnum == 25) {
    t5:
        chr->team = 5;
        chr->col = (teamdata - 1)[5].col;
        return;
    }
    switch (curgameparms[18]) {
    case 6:
        goto t5;
    case 7:
        chr->team = 5;
        chr->col = (teamdata - 1)[5].col;
        break;
    case 1: case 2: case 3: case 4: case 5:
        if (curgameparms[20] & 1) {
            team = ((unsigned char *)curgameparms)[35 + idx];
            chr->team = team;
            chr->col = (teamdata - 1)[team].col;
        } else {
            chr->team = idx + 1;
            chr->col = charcolours[idx % 14];
        }
        break;
    }
}
typedef struct {
    short a[18];
    short b[6];
} CpSounds;

void propAddPreLoad(int prop);
void soundAddPreLoad(int snd);

void chrPreload(int chr, int head) {
    CpSounds *s = (CpSounds *)chrs[chr].unk4;
    int i;
    int p;
    propAddPreLoad(chrs[chr].model);
    for (i = 0; s->a[i] != 0 && i < 18; i++) {
        soundAddPreLoad(s->a[i]);
    }
    for (i = 0; s->b[i] != 0 && i < 6; i++) {
        soundAddPreLoad(s->b[i]);
    }
    p = chrGetChrHeadProp(chr, head);
    if (p != -1) {
        propAddPreLoad(p);
    }
}

void chrResetAmmo(u8 *chr) {
    memset(chr + 620, 0, 60);
}

void chrClearGuns(ChrGunClear *chr) {
    int i;
    ChrMine **mines;
    if (chr->unk8 == 2 || chr->unk8 == 3) {
        return;
    }
    if (chr->bagprop != 0) {
        updateTeamFlags(chr->prop, chr->bagprop, 0);
        propDrop(chr->bagprop, chr, 0);
        chr->bagprop = 0;
    }
    if (chr->rightprop != 0) {
        propDrop(chr->rightprop, chr, &chr->righttype);
        chr->rightprop = 0;
    }
    if (chr->leftprop != 0) {
        propDrop(chr->leftprop, chr, &chr->lefttype);
        chr->leftprop = 0;
    }
    chr->combo = 0;
    chr->unk108 = 0;
    chr->righttype = -1;
    chr->lefttype = -1;
    mines = chr->mines;
    for (i = 32; i >= 0; i--) {
        chr->clip[i] = 0;
    }
    chr->flags &= ~6U;
    for (i = 0; i < 20; i++) {
        if (mines[i] != 0) {
            mines[i]->owner = -1;
        }
        mines[i] = 0;
    }
}
typedef struct {
    int unk0;
    int flags;
    unsigned char pad8[20];
} SdPad;

typedef struct {
    unsigned char pad0[12];
    int mode;
} SdSkel;

typedef struct {
    unsigned char pad0[88];
    SdSkel *skel;
} SdModel;

typedef struct {
    unsigned char pad0[8];
    int unk8;
    unsigned char padc[668];
    int pad;
    unsigned char pad2ac[2024];
    int flags;
    unsigned char pada98[148];
    float f2860;
    unsigned char padb30[12];
    float f2876;
} SdChr;

typedef struct {
    unsigned char pad0[32];
    SdModel *model;
    unsigned char pad24[316];
    SdChr *chr;
    int unk164;
} SdProp;

unsigned int newrnd(void);
int curAnim(SdProp *p, int anim);
void setAnimSd(SdProp *p, int anim, float a, float b) __asm__("setAnim");
int checkInFront(SdProp *p, float *v, float f);

void chrSelectDeathAnim(SdProp *prop, int weapon, float *pos, float *dir, int hit, int front) {
    SdChr *chr = prop->chr;
    int anim;
    unsigned int r;
    float v[3];
    if (chr->unk8 != 1) {
        if (weapon == -1) {
            setAnimSd(prop, 471, 0.0f, 1.0f);
            return;
        }
        if (((SdPad *)levelpads)[chr->pad].flags & 2) {
            anim = 570;
            r = newrnd() % 3;
            if (r != 0) {
                anim = r == 1 ? 571 : 578;
            }
        } else if (weapon >= 8 && weapon < 19 && front == 1) {
            anim = 572;
            r = newrnd() & 3;
            if (r != 0) {
                if (r == front) {
                    anim = 573;
                } else {
                    anim = r == 2 ? 574 : 575;
                }
            }
        } else if (hit == 5 || hit == 3 || hit == 6 || hit == 4) {
            switch (hit) {
            case 3:
                anim = 582;
                break;
            case 5:
                anim = 583;
                break;
            case 4:
                anim = 584;
                break;
            case 6:
                anim = 585;
                break;
            }
        } else if (weapon > 0) {
            v[0] = pos[0] - dir[0] * 100.0f;
            v[1] = pos[1] - dir[1] * 100.0f;
            v[2] = pos[2] - dir[2] * 100.0f;
            if (checkInFront(prop, v, 0.0f)) {
                anim = newrnd() % 9 + 568;
                if (anim >= 572) {
                    anim += 4;
                }
                if (anim == 580) {
                    anim++;
                }
                if (prop->unk164 != 0 && (anim == 568 || anim == 579)) {
                    anim = newrnd() % 3 + 576;
                }
            } else {
                r = newrnd() & 1;
                anim = !r ? 566 : 567;
            }
            if (prop->unk164 == 0 && chr->flags == 1 && chr->f2876 > chr->f2860) {
                if (newrnd() % 5 == 0) {
                    anim = 580;
                }
            }
        } else {
            anim = newrnd() % 9 + 568;
            if (anim >= 572) {
                anim += 4;
            }
            if (anim == 580) {
                anim++;
            }
        }
    } else {
        if (curAnim(prop, 577) || curAnim(prop, 579)) {
            return;
        }
        if (newrnd() * 2.3283064e-10f > 0.5f) {
            setAnimSd(prop, 577, 0.0f, 1.0f);
        } else {
            setAnimSd(prop, 579, 0.0f, 1.0f);
        }
        return;
    }
    if (prop->model->skel->mode == 1) {
        anim += 21;
    }
    if (anim == 599) {
        setAnimSd(prop, 599, 0.0f, 2.0f);
    } else {
        setAnimSd(prop, anim, 0.0f, 1.0f);
    }
}
void updateTeamFlags(ChrTeamProp *prop, ChrFlagProp *bagprop, int pickedUp) {
    int team = prop->chr->team;
    int homeTeam = bagprop->flag->homeTeam;
    int i;

    if (pickedUp == 0) {
        if (team != homeTeam) {
            for (i = 0; i < 5; i++) {
                if (i == team) {
                    teamflag[i] &= ~1;
                } else {
                    teamflag[i] &= ~4;
                }
            }
        } else {
            for (i = 0; i < 5; i++) {
                if (i == team) {
                    teamflag[i] &= ~2;
                } else {
                    teamflag[i] &= ~8;
                }
            }
        }
    } else if (pickedUp == 1) {
        if (team != homeTeam) {
            for (i = 0; i < 5; i++) {
                if (i == team) {
                    teamflag[i] |= 1;
                } else {
                    teamflag[i] |= 4;
                }
            }
        } else {
            for (i = 0; i < 5; i++) {
                if (i == team) {
                    teamflag[i] |= 2;
                } else {
                    teamflag[i] |= 8;
                }
            }
        }
    }
}
int chrCountKills(ChrLossEntry *c) {
    int sum = 0;
    int i;
    for (i = 0; i < lvnumplayers + numactivechars; i++) {
        if (((ChrLossEntry *)chrinfo)[i].team != c->team) {
            sum += c->losses[i];
        }
    }
    if (curgameparms[20] & 0x10) {
        for (i = 0; i < lvnumplayers + numactivechars; i++) {
            sum -= ((ChrLossEntry *)chrinfo)[i].losses[*(int *)c];
        }
    }
    return sum;
}
int chrCountLosses(int *c) {
    int total = lvnumplayers + numactivechars;
    int sum = 0;
    int i;
    for (i = 0; i < total; i++) {
        sum += ((ChrLossEntry *)chrinfo)[i].losses[*c];
    }
    return sum;
}
typedef struct {
    unsigned char pad0[24];
    int team;
    unsigned char pad1C[220];
    int score;
    unsigned char padFC[4372];
} ChrScoreEntry;

int teamGetScore(int team) {
    int score = 0;
    int i;

    for (i = 0; i < lvnumplayers + numactivechars; i++) {
        ChrScoreEntry *entries = (ChrScoreEntry *)chrinfo;

        if (entries[i].team == team) {
            switch (curgameparms[18]) {
            case 3:
                score += chrCountKills(&((ChrLossEntry *)entries)[i]);
                break;
            case 1:
            case 2:
            case 4:
            case 5:
            case 6:
            case 7:
                score += entries[i].score;
                break;
            }
        }
    }
    return score;
}
#if defined(VERSION_US_1_1)
__asm__(".include \"asm/data/chr/chr.c.0/rodata.064c_0650.s\"");
#elif defined(VERSION_EU)
__asm__(".include \"asm/data/chr/chr.c.0/rodata.01ec_01f0.s\"");
#else
__asm__(".include \"asm/data/chr/chr.c.0/rodata.01cc_01d0.s\"");
#endif
int chrGetScore(int index) {
    int score;

    switch (curgameparms[18]) {
    case 3:
        score = chrCountKills(&((ChrLossEntry *)chrinfo)[index]);
        break;
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
    case 7: {
        const ChrScoreEntry *entry = chrinfo;
        return (entry + index)->score;
    }
    default:
        score = 0;
        break;
    }
    return score;
}

#if defined(VERSION_US_1_1)
__asm__(".include \"asm/data/chr/chr.c.0/rodata.066c_0670.s\"");
#elif defined(VERSION_EU)
__asm__(".include \"asm/data/chr/chr.c.0/rodata.020c_0210.s\"");
#else
__asm__(".include \"asm/data/chr/chr.c.0/rodata.01ec_01f0.s\"");
#endif
float chrGetScale(int type) {
    return chrs[type].scale;
}

__asm__("	.pushsection .text,\"ax\",@progbits
	.p2align 3
	.popsection
");
