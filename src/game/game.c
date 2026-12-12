/* TimeSplitters (USA) v2.00, game/game.c. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[64];
    int levelnum;
    int pad44;
    int gametype;
    int pad4c;
    int flags;
    int pad54[3];
    int scorelimit;
    int pad64[3];
} GameParms;

typedef struct {
    int pad0;
    int id;
    u8 pad8[8];
} RankEntry;

typedef struct {
    int id;
    u8 pad4[16];
} LastStandInfo;

typedef struct {
    u8 pad0[16];
    char *name;
    u8 pad14[228];
    int alive;
    u8 padfc[232];
    int hasBag;
    u8 pad1e8[4136];
} ChrInfo;

typedef struct {
    u8 pad0[248];
    int state;
    u8 padfc[680 - 252];
    int destpad;
} EscortData;

typedef struct {
    u8 pad0[8];
    int mode;
    u8 padc[340];
    EscortData *data;
} Prop;

typedef struct {
    int flags;
    int pad4;
    int type;
    u8 padc[12];
    int extref;
    u8 pad1c[16];
    int unk2c;
} LvSetupProp;

typedef struct {
    u8 pad0[16];
    LvSetupProp *props;
    int numprops;
} LvSetup;

extern int restart;
extern int lvend;
extern int lvlevelnum;
extern int lvnumplayers;
extern int numactivechars;
extern ChrInfo *chrinfo;
extern Prop *escort[];

LvSetup *lvGetLevelSetup(int level);
int lvCheckCreateFlags(int flags);
int padNumFromExtref(int extref);

void frontmpgSetFlags(int f);
void timePause(int pause);
void gameEndLevelSound(void);
void ingamemenuStart(int p);
int gameStatusUpdated(void);
int teamGetScore(int t);
int UnlockCombo(void);
void gameLevelCompleted(void);
int enemyGetNumBases(void);
u8 *enemyGetBase(int idx);
void lvEnd(void);
void musicEnd(void);

__asm__(".include \"asm/data/game/game.c.0/data.s\"");
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/game/game.c.0/rodata.0000_0120.s\"");
#else
__asm__(".include \"asm/data/game/game.c.0/rodata.0000_0010.s\"");
#endif
__asm__(".include \"asm/data/game/game.c.0/lit4.s\"");
__asm__(".include \"asm/data/game/game.c.0/sdata.s\"");

extern GameParms curgameparms;
extern RankEntry *gameranksteam[108];
extern RankEntry *gamerankschr[108];
extern LastStandInfo lsdesc[5];

extern int gameframe;
extern int gamestate;
extern int gameranksizeteam;
extern int gameranksizechr;

#if !defined(VERSION_US_1_1) && !defined(VERSION_EU)
__asm__(".include \"asm/data/game/game.c.0/sdata.p1.s\"");
#endif

int bagowner __attribute__((section(".sbss")));
int numkobagpos __attribute__((section(".sbss")));
int bagspawntimer __attribute__((section(".sbss")));
int kobagpropnum __attribute__((section(".sbss")));
int escortee_destpad __attribute__((section(".sbss")));
int endlevelcount __attribute__((section(".sbss")));

static char timestr_pad[24] __attribute__((section(".bss")));
u8 kobagpos[80] __attribute__((section(".bss")));
RankEntry ranktableteam[54] __attribute__((section(".bss")));
RankEntry ranktablechr[54] __attribute__((section(".bss")));
GameParms deferedgameparms __attribute__((section(".bss")));

typedef struct {
#ifdef VERSION_US_1_1
    char *name;
#else
    short textid;
    short pad;
#endif
    int colour;
} TeamName;

extern TeamName teamNames[];
extern char teamNameFormat[];
char *vafmt(char *fmt, ...);
__asm__(".set teamNames, teamdata - 8");

#ifdef VERSION_US_1_1
extern char teamNameFirst[];
extern char teamNameSecond[];
__asm__(".set teamNameFirst, gameRodataEnd - 600\n.set teamNameSecond, gameRodataEnd - 584");
__asm__(".pushsection .sdata\n.set teamNameFormat, . - 56\n.popsection\n");
#elif defined(VERSION_EU)
__asm__(".pushsection .sdata\n.set teamNameFormat, . - 64\n.popsection\n");
#else
__asm__(".pushsection .sdata\n.set teamNameFormat, . - 48\n.popsection\n");
#endif

#ifndef VERSION_US_1_1
extern int cur_language;
extern char **languages[];
#endif

char *gameGetTeamName(int team) {
    if (curgameparms.gametype == 4) {
        if (team == 1) {
#ifdef VERSION_US_1_1
            return teamNameFirst;
#else
            return languages[cur_language][423];
#endif
        }
        if (team == 2) {
#ifdef VERSION_US_1_1
            return teamNameSecond;
#else
            return languages[cur_language][424];
#endif
        }
    }
#ifdef VERSION_US_1_1
    return vafmt(teamNameFormat, teamNames[team].name);
#else
    return vafmt(teamNameFormat, languages[cur_language][706],
                 languages[cur_language][teamNames[team].textid]);
#endif
}
extern char bagTagTimeFormat[];

#ifdef VERSION_US_1_1
extern char bagTagEmptyTime[];
__asm__(".set bagTagTimeFormat, gameRodataEnd - 568");
__asm__(".pushsection .sdata\n.set bagTagEmptyTime, . - 48\n.popsection\n");
#else
__asm__(".set bagTagTimeFormat, gameRodataEnd - 384");
#endif

char *gameFormatBagTagTime(int ticks) {
#ifdef VERSION_EU
    const int framesPerSecond = 50;
#else
    const int framesPerSecond = 60;
#endif
    int seconds = ticks / framesPerSecond;
    int minutes = seconds / 60;
    int tenths = (ticks % framesPerSecond) / (framesPerSecond / 10);
    if (minutes >= 100) {
        minutes = 99;
    }
    if (ticks == 0) {
#ifdef VERSION_US_1_1
        return bagTagEmptyTime;
#else
        return languages[cur_language][440];
#endif
    }
    return vafmt(bagTagTimeFormat, minutes, seconds % 60, tenths);
}

__asm__(".include \"asm/fn/gameFormatTime.s\"");
typedef struct {
    int id;
    unsigned char pad04[12];
} RankChallengeChr;

typedef struct {
    unsigned char pad00[48];
    RankChallengeChr *characters;
} RankChallenge;

RankChallenge *challengeGetSetup(void);

int gameModeDisplayRank(void) {
    if (curgameparms.flags & 0x20) {
        RankChallenge *challenge = challengeGetSetup();
        switch (curgameparms.pad44) {
        case 0:
        case 1:
        case 17:
            return 0;
        case 2:
        case 26:
            return 1;
        default: {
            RankChallengeChr *characters = challenge->characters;
            /* Keep the signed comparison in the original R5900 instruction sequence. */
            register int threshold __asm__ ("$4") = -1;
            __asm__ volatile ("" : "+r" (threshold) : "r" (characters));
            return threshold < characters[1].id;
        }
        }
    }
    return curgameparms.gametype != 7;
}

#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/game/game.c.0/rodata.018c_0190.s\"");
#else
__asm__(".include \"asm/data/game/game.c.0/rodata.007c_0080.s\"");
#endif

int UnlockCombo(void) {
    return 0;
}

int UnlockCombo2(void) {
    return 0;
}

__asm__(".include \"asm/fn/gameStatusUpdated.s\"");
void musicSetVol(int volume, int immediate);
int soundDelayStartEx(int sound, float *position, int volume, int delay);
int soundStart(int sound, float *position);

void gameEndLevelSound(void) {
    int sound = -1;

    if (curgameparms.gametype == 7 || (curgameparms.flags & 0x20) ||
        curgameparms.gametype == 4 || curgameparms.gametype == 6) {
        switch (lvlevelnum) {
        case 23:
            sound = (curgameparms.flags & 0x10000000) ? 77 : 78;
            break;
        case 21:
            sound = (curgameparms.flags & 0x10000000) ? 73 : 74;
            break;
        case 14:
            sound = (curgameparms.flags & 0x10000000) ? 63 : 64;
            break;
        case 2:
            sound = (curgameparms.flags & 0x10000000) ? 47 : 48;
            break;
        case 5:
            sound = (curgameparms.flags & 0x10000000) ? 49 : 50;
            break;
        case 9:
            sound = (curgameparms.flags & 0x10000000) ? 53 : 54;
            break;
        case 8:
            sound = (curgameparms.flags & 0x10000000) ? 51 : 52;
            break;
        case 24:
            sound = (curgameparms.flags & 0x10000000) ? 79 : 80;
            break;
        case 27:
            sound = (curgameparms.flags & 0x10000000) ? 85 : 86;
            break;
        case 26:
            sound = (curgameparms.flags & 0x10000000) ? 83 : 84;
            break;
        case 16:
            sound = (curgameparms.flags & 0x10000000) ? 67 : 68;
            break;
        case 13:
            sound = (curgameparms.flags & 0x10000000) ? 61 : 62;
            break;
        case 11:
            sound = (curgameparms.flags & 0x10000000) ? 57 : 58;
            break;
        case 22:
            sound = (curgameparms.flags & 0x10000000) ? 75 : 76;
            break;
        case 15:
            sound = (curgameparms.flags & 0x10000000) ? 65 : 66;
            break;
        case 17:
            sound = (curgameparms.flags & 0x10000000) ? 69 : 70;
            break;
        case 18:
            sound = (curgameparms.flags & 0x10000000) ? 71 : 72;
            break;
        case 10:
            sound = (curgameparms.flags & 0x10000000) ? 55 : 56;
            break;
        case 12:
            sound = (curgameparms.flags & 0x10000000) ? 59 : 60;
            break;
        }
    }
    if (sound >= 0) {
        musicSetVol(0, 1);
        soundDelayStartEx(sound, 0, 5, 0);
    } else {
        soundStart(222, 0);
    }
}

#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/game/game.c.0/rodata.01f8_02d0.s\"");
#else
__asm__(".include \"asm/data/game/game.c.0/rodata.00e8_0120.s\"");
#endif


void gameLevelRestart(void) {
    restart = 1;
    gamestate = 5;
}

void gameLevelQuit(void) {
    restart = 0;
    gamestate = 5;
}

void gameLevelCompleted(void) {
    int i;
    if (gameStatusUpdated()) {
        frontmpgSetFlags(0x10000);
    }
    gamestate = 4;
    timePause(1);
    gameEndLevelSound();
    if (curgameparms.gametype < 8) {
        if (curgameparms.gametype > 0) {
            for (i = 0; i < lvnumplayers; i++) {
                ingamemenuStart(i);
            }
        }
    }
}

void gmStoryTick(void) {
    int i = 0;
    while (i < lvnumplayers + numactivechars) {
        if (chrinfo[i].alive > 0) {
            curgameparms.flags |= 0x10000000;
            gameLevelCompleted();
            break;
        }
        i++;
    }
    if (UnlockCombo()) {
        curgameparms.flags |= 0x10000000;
        gameLevelCompleted();
    }
}

extern char firstKillFormat[];
int chrCountKills(ChrInfo *chr);
void hudMessage(int player, const char *message);
void *memset(void *output, int value, unsigned int size);

#ifdef VERSION_US_1_1
extern const char threeKillsLeft[], twoKillsLeft[];
__asm__(".pushsection .rodata\n.set firstKillFormat, gameRodataEnd - 312\n"
        ".set threeKillsLeft, gameRodataEnd - 296\n"
        ".set twoKillsLeft, gameRodataEnd - 272\n.popsection");
#elif defined(VERSION_EU)
__asm__(".pushsection .sdata\n.set firstKillFormat, . - 32\n.popsection");
#else
__asm__(".pushsection .sdata\n.set firstKillFormat, . - 16\n.popsection");
#endif

void gmDeathmatchTick(void) {
    int best = (int)0x80000000;
    int i;

    if (!(curgameparms.flags & 0x08000000)) {
        for (i = 0; i < lvnumplayers + numactivechars; i++) {
            if (chrCountKills(&chrinfo[i]) > 0) {
                const char *message;
#ifdef VERSION_US_1_1
                message = vafmt(firstKillFormat, chrinfo[i].name);
#else
                message = vafmt(firstKillFormat, languages[cur_language][443], chrinfo[i].name);
#endif
                for (i = 0; i < lvnumplayers; i++) {
                    hudMessage(i, message);
                }
                curgameparms.flags |= 0x08000000;
                break;
            }
        }
    }
    if (curgameparms.flags & 0x8000) {
        unsigned char seen[108];
        memset(seen, 0, sizeof(seen));
        for (i = 0; i < lvnumplayers + numactivechars; i++) {
            int team = *(int *)((unsigned char *)&chrinfo[i] + 24);
            if (!seen[team]) {
                int score;
                seen[team] = 1;
                score = teamGetScore(team);
                if (best < score) {
                    best = score;
                }
                if (score >= curgameparms.pad54[2]) {
                    gameLevelCompleted();
                    break;
                }
            }
        }
    }
    if (best != (int)0x80000000 && best < curgameparms.pad54[2]) {
        int remaining = curgameparms.pad54[2] - best;
        const char *message = 0;
        if (remaining >= 4) {
            curgameparms.flags &= ~0x01000000;
        }
        if (remaining >= 3) {
            curgameparms.flags &= ~0x02000000;
        }
        if (remaining == 3 && !(curgameparms.flags & 0x01000000)) {
            curgameparms.flags |= 0x01000000;
#ifdef VERSION_US_1_1
            message = threeKillsLeft;
#else
            message = languages[cur_language][708];
#endif
            soundStart(199, 0);
        } else if (remaining == 2 && !(curgameparms.flags & 0x02000000)) {
            curgameparms.flags |= 0x02000000;
#ifdef VERSION_US_1_1
            message = twoKillsLeft;
#else
            message = languages[cur_language][709];
#endif
            soundStart(199, 0);
        }
        if (message) {
            for (i = 0; i < lvnumplayers; i++) {
                hudMessage(i, message);
            }
        }
    }
    if (UnlockCombo()) {
        gameLevelCompleted();
    }
}
typedef struct {
    unsigned char bytes[1820];
} BagTagPlayer;

extern BagTagPlayer *players;
extern int updateframesi;
extern char bagTagPickupFormat[];
void hudMessage(int player, const char *message);
void hudShowScore(int player, int value);
void playerMessage(BagTagPlayer *player, const char *message);

#ifdef VERSION_US_1_1
extern const char bagTagPickupMessage[];
__asm__(".pushsection .rodata\n.set bagTagPickupFormat, gameRodataEnd - 248\n"
        ".set bagTagPickupMessage, gameRodataEnd - 232\n.popsection");
#elif defined(VERSION_EU)
__asm__(".pushsection .sdata\n.set bagTagPickupFormat, . - 64\n.popsection");
#else
__asm__(".pushsection .sdata\n.set bagTagPickupFormat, . - 48\n.popsection");
#endif

void gmBagTagTick(void) {
    int owner = -1;
    int i;

    for (i = 0; i < lvnumplayers + numactivechars; i++) {
        if (chrinfo[i].hasBag) {
            owner = i;
            break;
        }
    }

    if (owner != bagowner) {
        bagowner = owner;
        if (owner >= 0) {
            char *message;
#ifdef VERSION_US_1_1
            message = vafmt(bagTagPickupFormat, chrinfo[bagowner].name);
            if (bagowner < lvnumplayers) {
                hudMessage(bagowner, bagTagPickupMessage);
            }
#else
            message = vafmt(bagTagPickupFormat, chrinfo[bagowner].name, languages[cur_language][711]);
            if (bagowner < lvnumplayers) {
                hudMessage(bagowner, languages[cur_language][712]);
            }
#endif
            for (i = 0; i < lvnumplayers; i++) {
                if (i != bagowner) {
                    playerMessage(&players[i], message);
                }
            }
        }
    }

    if (bagowner >= 0) {
        chrinfo[bagowner].alive += updateframesi;
        if (bagowner < lvnumplayers) {
#ifdef VERSION_EU
            hudShowScore(bagowner, 264);
#else
            hudShowScore(bagowner, 304);
#endif
        }
    }
    if (UnlockCombo()) {
        gameLevelCompleted();
    }
}


void gmCtfTick(void) {
    if (curgameparms.scorelimit != 0) {
        int i;
        for (i = 0; i < 5; i++) {
            if (teamGetScore(i + 1) == curgameparms.scorelimit) {
                gameLevelCompleted();
                break;
            }
        }
    }
    if (UnlockCombo()) {
        gameLevelCompleted();
    }
}

void knockoutSetup(void) {
    LvSetup *setup = lvGetLevelSetup(lvlevelnum);
    int i;
    numkobagpos = 0;
    kobagpropnum = 0;
    for (i = 0; i < setup->numprops && numkobagpos < 20; i++) {
        LvSetupProp *p = &setup->props[i];
        if (lvCheckCreateFlags(p->flags) && p->type == 1) {
            if (kobagpropnum == 0) {
                kobagpropnum = p->pad4;
            }
            ((int *)kobagpos)[numkobagpos++] = p->unk2c;
        }
    }
    bagspawntimer = 0;
}
__asm__(".include \"asm/fn/gmKnockOutTick.s\"");
void gmEscortSetup(void) {
    LvSetup *setup = lvGetLevelSetup(lvlevelnum);
    escortee_destpad = -1;
    if (setup != 0) {
        int i;
        for (i = 0; i < setup->numprops; i++) {
            LvSetupProp *p = &setup->props[i];
            if (lvCheckCreateFlags(p->flags) && p->type == 16) {
                escortee_destpad = padNumFromExtref(p->extref);
                break;
            }
        }
    }
}

int gmEscorteeReachedDest(void) {
    if (escortee_destpad >= 0 && escort[0] != 0 && escort[0]->mode == 8 && escort[0]->data->destpad == escortee_destpad) {
        return 1;
    }
    return 0;
}
void gmEscortTick(void) {
    EscortData *data = escort[0]->data;
    int i;
    for (i = 0; i < 5; i++) {
        if (teamGetScore(i + 1) > 0) {
            curgameparms.flags |= 0x20000000;
            gameLevelCompleted();
            break;
        }
    }
    if (gmEscorteeReachedDest()) {
        data->state = 1;
        curgameparms.flags |= 0x10000000;
        gameLevelCompleted();
    }
    if (UnlockCombo()) {
        curgameparms.flags |= 0x10000000;
        gameLevelCompleted();
    }
}

LastStandInfo *getLastStandInfo(int id) {
    int i;
    for (i = 0; i < 5; i++) {
        if (lsdesc[i].id == id) {
            return &lsdesc[i];
        }
    }
    return 0;
}

int gmLastStandAllBasesDestroyed(void) {
    int i;
    for (i = 0; i < enemyGetNumBases(); i++) {
        if (*(float *)(enemyGetBase(i) + 532) < 1.0f) {
            break;
        }
    }
    if (i != 0 && i == enemyGetNumBases()) {
        return 1;
    }
    return 0;
}
__asm__(".include \"asm/fn/gmLastStandTick.s\"");

int gameGetRankTeam(int id) {
    int i;
    for (i = 0; i < gameranksizeteam; i++) {
        if (gameranksteam[i]->id == id) {
            return i;
        }
    }
    return 0;
}

int gameGetRankChr(int id) {
    int i;
    for (i = 0; i < gameranksizechr; i++) {
        if (gamerankschr[i]->id == id) {
            return i;
        }
    }
    return 0;
}

__asm__(".include \"asm/fn/gameLevelTick.s\"");
void gameDeferedReset(GameParms *parms) {
    deferedgameparms = *parms;
    if (parms->levelnum == 104 || lvlevelnum == 104) {
        lvend = 666;
    } else {
        musicEnd();
        endlevelcount = 5;
        gamestate = 6;
    }
}
__asm__(".include \"asm/fn/gameRestart.s\"");
void demoLoad(int level);
GameParms *demoGetHeader(void);
void *memset(void *dst, int c, unsigned int n);
void statsCombine(int numplayers);
void replayReset(int a, int b, int c, int d);
int signonGet(int idx);
int levelAvail(int level);
void ilinkSetNumLocalPlayers(int n);
void cheatsReset(void);
void gameRestart(void);

typedef struct {
    int players;
    int local;
    int f8;
} GPH;
void gameReset(void) {
    if (deferedgameparms.flags & 0x2000) {
        GameParms *hdr;
        demoLoad(deferedgameparms.levelnum);
        hdr = demoGetHeader();
        memset(&curgameparms, 0, 112);
        curgameparms = *hdr;
        curgameparms.flags = (curgameparms.flags & 0xfffffffdU) | 0x2000;
        statsCombine(0);
    } else {
        curgameparms = deferedgameparms;
        replayReset(0, 0, 0, 0);
        if (signonGet(0) >= 0 && levelAvail(105)) {
            curgameparms.flags |= 0x1000;
        }
    }
    switch (curgameparms.levelnum) {
    case 6:
    case 101:
    case 102:
    case 103:
    case 105:
        curgameparms.gametype = 0;
        ((GPH *)&curgameparms)->players = 1;
        ((GPH *)&curgameparms)->f8 = 0;
        ((GPH *)&curgameparms)->local = 1;
        break;
    }
    switch (curgameparms.gametype) {
    case 2:
    case 4:
    case 5:
    case 6:
        curgameparms.flags |= 1;
        break;
    case 1:
    case 3:
        break;
    }
    lvlevelnum = curgameparms.levelnum;
    lvnumplayers = ((int *)&curgameparms)[0];
    ilinkSetNumLocalPlayers(((int *)&curgameparms)[1]);
    if (curgameparms.pad54[1] > 0) {
        curgameparms.flags |= 0x4000;
    }
    if (curgameparms.pad54[2] > 0) {
        curgameparms.flags |= 0x8000;
    }
    cheatsReset();
    gameRestart();
}

/* gameReset supplies its jump table ahead of these two words. */
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/game/game.c.0/rodata.02e8_02f0.s\"");
#else
__asm__(".include \"asm/data/game/game.c.0/rodata.0138_0140.s\"");
#endif
void challengeRestart(void);

void gameResetAfter(void) {
    switch (lvlevelnum) {
    case 6:
    case 101:
    case 102:
    case 103:
    case 104:
    case 105:
        gamestate = 1;
        break;
    default:
        gamestate = 3;
        break;
    }
    switch (curgameparms.gametype) {
    case 1:
        bagowner = -1;
        break;
    case 4:
        gmEscortSetup();
        break;
    case 5:
        knockoutSetup();
        break;
    case 2:
    case 3:
    case 6:
        break;
    }
    if (curgameparms.flags & 0x20) {
        challengeRestart();
    }
}

#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/game/game.c.0/rodata.0308_0310.s\"");
#else
__asm__(".include \"asm/data/game/game.c.0/rodata.0158_0160.s\"");
#endif

typedef struct {
    unsigned char pad00[12];
    unsigned int flags;
    int repeatTimer;
    int numPages;
} GameTickFront;

extern GameTickFront *front;
void *memset(void *output, int value, unsigned int size);
void gameLevelTick(void);
int joyNewBut(int pad);
void joyClearAll(int pad);
int timeGetPause(void);
int levelAvail(int level);
void frontSet(int pad);
int musicDefinitelyStopped(void);

void gameTick(void) {
    int pad;
    switch (gamestate) {
    case 1:
        if (lvlevelnum == 105 && (joyNewBut(0) & 0x9f0)) {
            gamestate = 5;
        }
        break;
    case 3:
        if (!timeGetPause()) {
            gameLevelTick();
        }
        break;
    case 5: {
        GameParms parms;
        memset(&parms, 0, sizeof(parms));
        if (curgameparms.flags & 0x2000) {
            parms.levelnum = 102;
        } else if (curgameparms.flags & 0x40000) {
            parms.levelnum = 103;
        } else if (curgameparms.flags & 0x1000) {
            parms.levelnum = 102;
        } else if (levelAvail(105)) {
            parms.levelnum = 105;
        } else {
            parms.levelnum = 102;
        }
        *(int *)parms.pad0 = 1;
        musicEnd();
        gameDeferedReset(&parms);
        gamestate = 6;
        break;
    }
    case 2:
    case 4:
        break;
    case 6:
        for (pad = 0; pad < 4; pad++) {
            joyClearAll(pad);
            if (lvlevelnum != 102) {
                frontSet(pad);
                front->numPages = 0;
                front->flags = 0;
            }
        }
        if (endlevelcount > 0 && musicDefinitelyStopped() && --endlevelcount == 0) {
            lvend = 666;
        }
        break;
    }
}

#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/game/game.c.0/rodata.0328_0330.s\"");
#else
__asm__(".include \"asm/data/game/game.c.0/rodata.0178_0180.s\"");
#endif
__asm__(".pushsection .rodata\ngameRodataEnd:\n.popsection");

void gameEnd(void) {
    gamestate = 2;
    lvEnd();
}

__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");
