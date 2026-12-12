/* TimeSplitters (USA) v2.00, chr/chr.c. */

typedef unsigned char u8;

typedef struct {
#ifdef VERSION_US_1_1
    u8 pad[44];
#else
    u8 pad[40];
#endif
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
__asm__(".include \"asm/fn/chrNew.s\"");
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
__asm__(".include \"asm/fn/chrPreload.s\"");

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
__asm__(".include \"asm/fn/chrSelectDeathAnim.s\"");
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
