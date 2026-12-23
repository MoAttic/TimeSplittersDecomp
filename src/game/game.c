/* TimeSplitters (USA) v2.00, game/game.c. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int players, local, bots, numteams;
    u8 teams[33], values[15];
    int levelnum;
    int pad44;
    int gametype;
    int pad4c;
    int flags;
    int pad54[3];
    int scorelimit;
    u8 active[5], pad69[3];
    int total;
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

/**
 * Gets the name text of a team for the current game type.
 *
 * @param team Team number.
 * @return Team name text.
 */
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

/**
 * Formats a bag tag hold time as text.
 *
 * @param ticks Time in frames.
 * @return Text in the shared format buffer.
 * @note The frame rate is 50 per second in eu and 60 in the other versions.
 */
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

extern char gameTimeZero[];
extern char gameTimeHoursFormat[];
extern char gameTimeMinutesFormat[];
extern char gameTimeSecondsFormat[];
char *strcat(char *dst, const char *src);
#ifdef VERSION_US_1_1
__asm__(".set gameTimeZero, bagTagEmptyTime\n.set gameTimeHoursFormat, bagTagEmptyTime + 8\n"
        ".set gameTimeMinutesFormat, bagTagEmptyTime + 16\n.set gameTimeSecondsFormat, bagTagTimeFormat + 16");
#else
__asm__(".set gameTimeHoursFormat, teamNameFormat + 8\n.set gameTimeMinutesFormat, teamNameFormat + 16\n"
        ".set gameTimeSecondsFormat, teamNameFormat + 24");
#endif

/**
 * Formats a time in frames as minutes, seconds and fractions.
 *
 * @param ticks Time in frames.
 * @return Text in the shared format buffer.
 * @note The frame rate is 50 per second in eu and 60 in the other versions.
 */
char *gameFormatTime(int ticks) {
#ifdef VERSION_EU
    const int framesPerSecond = 50;
#else
    const int framesPerSecond = 60;
#endif
    int seconds;
    int minutes;
    int hours;
    int tenths;
    if (ticks == 0) {
#ifdef VERSION_US_1_1
        return gameTimeZero;
#else
        return languages[cur_language][440];
#endif
    }
    seconds = ticks / framesPerSecond;
    minutes = seconds / 60;
    hours = minutes / 60;
    tenths = (ticks % framesPerSecond) / (framesPerSecond / 10);
    if (hours >= 100) {
        hours = 99;
    }
    timestr_pad[0] = 0;
    if (hours > 0) {
        strcat(timestr_pad, vafmt(gameTimeHoursFormat, hours));
    }
    if (hours != 0 || minutes > 0) {
        strcat(timestr_pad, vafmt(gameTimeMinutesFormat, minutes % 60));
    }
#ifdef VERSION_US_1_1
    strcat(timestr_pad, vafmt(gameTimeSecondsFormat, seconds % 60, tenths));
#else
    strcat(timestr_pad, vafmt(gameTimeSecondsFormat, seconds % 60, tenths, languages[cur_language][707]));
#endif
    return timestr_pad;
}
typedef struct {
    int id;
    unsigned char pad04[12];
} RankChallengeChr;

typedef struct {
    unsigned char pad00[48];
    RankChallengeChr *characters;
} RankChallenge;

RankChallenge *challengeGetSetup(void);

/**
 * Gets the rank value that the current game mode shows.
 *
 * @return Rank value.
 */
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
            register int threshold = -1;
            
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

/**
 * Stub that never unlocks a combo.
 *
 * @return Always 0.
 */
int UnlockCombo(void) {
    return 0;
}

/**
 * Stub that never unlocks a second combo.
 *
 * @return Always 0.
 */
int UnlockCombo2(void) {
    return 0;
}


extern int allowedcheats, selectedcheats, unlockedcheats;
typedef struct {
    int plays;
    unsigned time;
    unsigned solo[3], coop[3];
    int arcadePlays;
} LevelStats;
typedef struct {
    int wins, score;
} ChallengeStats;
typedef struct {
    int chars[80];
    LevelStats levels[30];
    ChallengeStats challenges[27];
    int story[85];
    int completed;
    int pad[13];
    int arcade[99];
    int challenge[99];
} StatusStats;
typedef struct {
    int pad;
    short id;
} StatusChar;
typedef struct {
    u8 pad[352];
    StatusChar *chr;
} StatusProp;
typedef struct {
    u8 pad[296];
    int state;
    u8 gap[84];
    StatusProp *prop;
    u8 tail[1432];
} StatusPlayer;
extern StatusPlayer *statusPlayers __asm__("players");
void StatsCalc(void);
void StatsCalcMedals(void);
StatusStats *statsGetPlayer(int);
int challengeIsBestScore(void);
int challengeGetScore(void);
void StatsAddToLife(int *, int);
void statsCombine(int);
/**
 * Computes the match stats and medals and records any new unlock.
 *
 * @return 1 when a record or unlock changed, else 0.
 * @note Does not record when a cheat is active.
 */
int gameStatusUpdated(void) {
    int updated = 0, i;
    LevelStats *levelStats;
    StatsCalc();
    StatsCalcMedals();
    if (!(allowedcheats & selectedcheats & unlockedcheats) && !(curgameparms.flags & 0x2000)) {
        if (curgameparms.gametype == 7 && (unsigned)lvlevelnum < 30) {
            unsigned time = gameframe;
            for (i = 0; i < lvnumplayers; i++) {
                levelStats = &statsGetPlayer(i)->levels[lvlevelnum];
                levelStats->plays++;
                levelStats->time += time;
                if (curgameparms.flags & 0x10000000)
                    statsGetPlayer(i)->completed++;
            }
            if ((curgameparms.flags & 0x30000000) == 0x10000000) {
                for (i = 0; i < lvnumplayers; i++) {
                    if (statusPlayers[i].state != 4) {
                        unsigned *record;
                        levelStats = &statsGetPlayer(i)->levels[lvlevelnum];
                        record = lvnumplayers == 1 ? levelStats->solo : levelStats->coop;
                        if (!record[curgameparms.pad4c] || record[curgameparms.pad4c] >= time) {
                            curgameparms.flags |= 0x40000000u << i;
                            record[curgameparms.pad4c] = time;
                        }
                    }
                }
            }
        }
        if (curgameparms.flags & 32) {
            ChallengeStats *c = &statsGetPlayer(0)->challenges[curgameparms.pad44];
            if (curgameparms.flags & 0x10000000) {
                if (challengeIsBestScore()) {
                    curgameparms.flags |= 0x40000000;
                    c->score = challengeGetScore();
                }
                c->wins++;
            }
        }
        for (i = 0; i < lvnumplayers; i++) {
            StatusChar *chr = statusPlayers[i].prop->chr;
            if ((unsigned)chr->id < 80)
                statsGetPlayer(i)->chars[chr->id]++;
        }
        for (i = 0; i < lvnumplayers; i++) {
            if (curgameparms.flags & 32) {
                statsGetPlayer(i)->challenge[0]++;
                StatsAddToLife(statsGetPlayer(i)->challenge, i);
            } else if (curgameparms.gametype == 7) {
                statsGetPlayer(i)->story[0]++;
                StatsAddToLife(statsGetPlayer(i)->story, i);
            } else {
                LevelStats *p = &statsGetPlayer(i)->levels[lvlevelnum];
                p->arcadePlays++;
                statsGetPlayer(i)->arcade[0]++;
                StatsAddToLife(statsGetPlayer(i)->arcade, i);
            }
        }
        statsCombine(lvnumplayers);
        updated = 1;
    }
    return updated;
}

void musicSetVol(int volume, int immediate);
int soundDelayStartEx(int sound, float *position, int volume, int delay);
int soundStart(int sound, float *position);

/**
 * Plays the sound that closes the level, which depends on the game type and level.
 */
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

/* gameLevelTick supplies the jump table that follows this slice. */
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/game/game.c.0/rodata.01f8_02b0.s\"");
#else
__asm__(".include \"asm/data/game/game.c.0/rodata.00e8_0100.s\"");
#endif


/**
 * Requests a restart of the current level.
 */
void gameLevelRestart(void) {
    restart = 1;
    gamestate = 5;
}

/**
 * Requests leaving the current level.
 */
void gameLevelQuit(void) {
    restart = 0;
    gamestate = 5;
}

/**
 * Marks the level as completed, records the result and starts the end sequence.
 */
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

/**
 * Per frame check of story mode, which completes the level when a character dies.
 */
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

/**
 * Per frame check of deathmatch, which ends the match on the kill or time limit.
 */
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

/**
 * Per frame update of bag tag, which scores the holder of the bag.
 */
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


/**
 * Per frame check of capture the flag, which ends the match when a team reaches the score limit.
 */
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

/**
 * Collects the bag positions of the knockout mode from the level setup.
 *
 * @note Keeps at most 20 positions.
 */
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

typedef struct {
    int extref;
    int pad4[2];
    float pos[3];
    int pad18;
} BagPad;

typedef struct {
    u8 pad0[20];
    float height;
    u8 pad18[12];
    int pad;
    u8 pad28[24];
    int dest;
    int state;
} BagData;

typedef struct {
    u8 pad0[16];
    int flags;
    u8 pad14[28];
    float pos[3];
    u8 pad3c[292];
    BagData *data;
} BagProp;

typedef struct {
    int pad;
    BagProp *prop;
} BagSpawn;

extern BagSpawn bagspawn[];
extern int numPickupBags;
extern BagPad *levelpads;
unsigned int newrnd(void);
BagProp *propNewPickupOnPadExtref(int, int, int, int, int, int, int, int, float, float, float,
                                  float, float);
void enemyAddToBagList(void *prop, int pad);

/**
 * Per frame update of knockout, which moves the bag and ends the match on the score limit.
 */
void gmKnockOutTick(void) {
    int i, freeIndex = -1, active;
    if (curgameparms.scorelimit) {
        for (i = 0; i < 5; i++) {
            if (teamGetScore(i + 1) == curgameparms.scorelimit) {
                gameLevelCompleted();
                break;
            }
        }
    }
    active = 0;
    for (i = 0; i < numPickupBags; i++) {
        if (bagspawn[i].prop->flags & 1)
            active++;
        else
            freeIndex = i;
    }
    if (active < 2 && bagspawntimer-- == 0) {
        int pad = -1, start, index;
        BagProp *prop;
        BagData *data;
#ifdef VERSION_EU
        bagspawntimer = 150;
#else
        bagspawntimer = 180;
#endif
        start = index = newrnd() % numkobagpos;
        do {
            if (pad == -1) {
                pad = ((int *)kobagpos)[index];
                for (i = 0; i < numPickupBags; i++) {
                    BagProp *prop = bagspawn[i].prop;
                    BagData *data = prop->data;
                    if ((prop->flags & 1) && ((data->state == 1 && data->pad == pad) ||
                                              (data->state == 2 && data->dest == pad))) {
                        if (++index == numkobagpos)
                            index = 0;
                        pad = -1;
                        if (index == start) {
                            bagspawntimer = 0;
                            break;
                        }
                    }
                }
            }
            if (pad != -1)
                break;
        } while (index != start);
        if (pad != -1) {
            if (freeIndex < 0) {
                float height = 0.47f;
                if (kobagpropnum == 325)
                    height = 0.17f;
                prop = propNewPickupOnPadExtref(kobagpropnum, 1, kobagpropnum, 5,
                                                levelpads[pad].extref, 0, 0, 0, 0, 0, 0, 0, height);
                enemyAddToBagList(prop, pad);
            } else {
                prop = bagspawn[freeIndex].prop;
            }
            data = prop->data;
            prop->flags |= 1;
            data->pad = pad;
            prop->pos[0] = levelpads[pad].pos[0];
            prop->pos[1] = levelpads[pad].pos[1] + data->height;
            prop->pos[2] = levelpads[pad].pos[2];
            soundStart(200, 0);
        }
    }
    if (UnlockCombo())
        gameLevelCompleted();
}

/**
 * Finds the destination pad of the escort mode in the level setup.
 */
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

/**
 * Tells whether the escorted character is at its destination.
 *
 * @return 1 when it has arrived, else 0.
 */
int gmEscorteeReachedDest(void) {
    if (escortee_destpad >= 0 && escort[0] != 0 && escort[0]->mode == 8 && escort[0]->data->destpad == escortee_destpad) {
        return 1;
    }
    return 0;
}
/**
 * Per frame check of escort mode, which ends the match when a team scores.
 */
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

/**
 * Finds the description of a Last Stand variant by id.
 *
 * @param id Variant id.
 * @return Description entry, or null when none matches.
 */
LastStandInfo *getLastStandInfo(int id) {
    int i;
    for (i = 0; i < 5; i++) {
        if (lsdesc[i].id == id) {
            return &lsdesc[i];
        }
    }
    return 0;
}

/**
 * Tells whether every enemy base has been destroyed.
 *
 * @return 1 when all bases are down, else 0.
 */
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
typedef struct {
    int id;
    float x;
    float z;
    float radius;
    float time;
} LsInfo;
typedef struct {
    u8 pad0[252];
    int deadline;
} LsData;
typedef struct {
    u8 pad0[48];
    float pos[3];
    u8 pad3c[292];
    LsData *data;
} LsProp;
typedef struct {
    u8 pad0[296];
    int state;
    u8 pad12c[84];
    LsProp *prop;
    u8 pad184[1432];
} LsPlayer;
extern LsPlayer *lsPlayers __asm__("players");
extern char gmLastStandFormat[];
extern char gmLastStandTooLate[];
extern char gmLastStandCountdown[];
#ifdef VERSION_US_1_1
__asm__(".set gmLastStandTooLate, gameRodataEnd - 216\n.set gmLastStandCountdown, gameRodataEnd - 200");
#else
__asm__(".set gmLastStandFormat, gameRodataEnd - 152");
#endif
int gmLastStandAllBasesDestroyed(void);
float sqrtf(float x);
void propKill(LsProp *prop);
void lsPlayerMessage(LsPlayer *player, const char *message) __asm__("playerMessage");
void hudMessage(int player, const char *message);
char *vafmt(char *fmt, ...);

/**
 * Per frame update of Last Stand, which tracks waves, deaths and the end of the match.
 *
 * @note The frame rate used for timers is 50 in eu and 60 in the other versions.
 */
void gmLastStandTick(void) {
#ifdef VERSION_EU
    const int fps = 50;
#else
    const int fps = 60;
#endif
    int dead = 0;
    LsInfo *info = (LsInfo *)getLastStandInfo(lvlevelnum);
    int i;
    if (enemyGetNumBases() <= 0) {
        for (i = 0; i < lvnumplayers; i++) {
            if (lsPlayers[i].state == 4) {
                dead++;
            } else {
                break;
            }
        }
        if (dead == lvnumplayers) {
            curgameparms.flags |= 0x20000000;
            gameLevelCompleted();
            return;
        }
    } else if (gmLastStandAllBasesDestroyed()) {
        curgameparms.flags |= 0x20000000;
        gameLevelCompleted();
        return;
    }
    for (i = 0; i < lvnumplayers; i++) {
        LsProp *p = lsPlayers[i].prop;
        LsData *d = p->data;
        float dx = p->pos[0] - info->x;
        float dz = -(p->pos[2] - info->z);
        float dist = sqrtf(dx * dx + dz * dz);
        if (lsPlayers[i].state == 4) {
            continue;
        }
        if (info->radius < dist) {
            int t;
            if (d->deadline == 0) {
                d->deadline = gameframe + info->time * fps;
            }
            t = d->deadline - gameframe;
            if (t <= 0) {
                propKill(p);
#ifdef VERSION_US_1_1
                lsPlayerMessage(&lsPlayers[i], gmLastStandTooLate);
#else
                lsPlayerMessage(&lsPlayers[i], languages[cur_language][713]);
#endif
            } else if (t % fps == 0) {
#ifdef VERSION_US_1_1
                hudMessage(i, vafmt(gmLastStandCountdown, t / fps));
#else
                {
                    int secs = t / fps;
                    hudMessage(i, vafmt(gmLastStandFormat, languages[cur_language][714], secs, languages[cur_language][715]));
                }
#endif
                soundStart(200, 0);
            }
        } else if (d->deadline) {
            d->deadline = 0;
            hudMessage(i, 0);
        }
    }
}

/**
 * Gets the rank of a team in the sorted team list.
 *
 * @param id Team id.
 * @return Zero based rank, or 0 when the team is not ranked.
 */
int gameGetRankTeam(int id) {
    int i;
    for (i = 0; i < gameranksizeteam; i++) {
        if (gameranksteam[i]->id == id) {
            return i;
        }
    }
    return 0;
}

/**
 * Gets the rank of a character in the sorted character list.
 *
 * @param id Character id.
 * @return Zero based rank, or 0 when the character is not ranked.
 */
int gameGetRankChr(int id) {
    int i;
    for (i = 0; i < gameranksizechr; i++) {
        if (gamerankschr[i]->id == id) {
            return i;
        }
    }
    return 0;
}

typedef struct {
    int score;
    int id;
} GlRank;
extern int updateframesi;
extern char gameLevelTickFormat[];
extern char gameOneMinuteLeft[];
extern char gameTenSecondsLeft[];
#ifdef VERSION_US_1_1
__asm__(".set gameLevelTickFormat, bagTagEmptyTime + 24\n.set gameOneMinuteLeft, gameRodataEnd - 168\n"
        ".set gameTenSecondsLeft, gameRodataEnd - 152");
#else
__asm__(".set gameLevelTickFormat, teamNameFormat + 40");
#endif
void *memset(void *dst, int c, unsigned int n);
void bubbleSort(void *table, void *ranks, int n);
int chrGetScore(int chr);
void challengeTick(void);
void hudMessage(int player, const char *message);
void gmDeathmatchTick(void);
void gmBagTagTick(void);
void gmCtfTick(void);
void gmKnockOutTick(void);
void gmEscortTick(void);
void gmLastStandTick(void);

/**
 * Per frame update of a running level that advances the frame count and ranks and runs the mode
 * tick.
 */
void gameLevelTick(void) {
    u8 seen[109];
    int team;
    int i;
    int j;
    gameframe += updateframesi;
    memset(seen, 0, 109);
    gameranksizeteam = 0;
    for (i = 0; i < lvnumplayers + numactivechars; i++) {
        team = *(int *)((u8 *)&chrinfo[i] + 24);
        if (!seen[team]) {
            seen[team] = 1;
            ((GlRank *)ranktableteam)[gameranksizeteam].score = teamGetScore(team);
            ((int *)ranktableteam)[gameranksizeteam * 2 + 1] = team;
            gameranksizeteam++;
        }
    }
    bubbleSort(ranktableteam, gameranksteam, gameranksizeteam);
    gameranksizechr = 0;
    for (i = 0; i < lvnumplayers + numactivechars; i++) {
        ((GlRank *)ranktablechr)[gameranksizechr].score = chrGetScore(i);
        ((int *)ranktablechr)[gameranksizechr * 2 + 1] = i;
        gameranksizechr++;
    }
    bubbleSort(ranktablechr, gamerankschr, gameranksizechr);
    if (curgameparms.flags & 0x20) {
        challengeTick();
        if (curgameparms.flags & 0x30000000) {
            return;
        }
    }
    if (curgameparms.flags & 0x4000) {
        if (curgameparms.pad54[1] > 0) {
            char *msg = 0;
#ifdef VERSION_EU
            int secs = curgameparms.pad54[1] / 50;
#else
            int secs = curgameparms.pad54[1] / 60;
#endif
            if (secs < 60 && !(curgameparms.pad54[0] & 1)) {
                curgameparms.pad54[0] |= 1;
#ifdef VERSION_US_1_1
                msg = gameOneMinuteLeft;
#else
                msg = languages[cur_language][441];
#endif
                soundStart(199, 0);
            } else {
                int k;
                for (k = 9; k >= 0; k--) {
                    if (secs < k + 1 && !(curgameparms.pad54[0] & (2 << k))) {
#ifdef VERSION_US_1_1
                        if (k + 1 != 10) {
                            msg = vafmt(gameLevelTickFormat, k + 1);
                        } else {
                            msg = gameTenSecondsLeft;
                        }
#else
                        if (k + 1 == 10) {
                            msg = languages[cur_language][442];
                        } else {
                            msg = vafmt(gameLevelTickFormat, k + 1);
                        }
#endif
                        curgameparms.pad54[0] |= 2 << k;
                        soundStart(200, 0);
                        break;
                    }
                }
            }
            if (msg) {
                for (j = 0; j < lvnumplayers; j++) {
                    hudMessage(j, msg);
                }
            }
            curgameparms.pad54[1] -= updateframesi;
            if (curgameparms.pad54[1] <= 0) {
                gameLevelCompleted();
                soundStart(198, 0);
            }
        }
    }
    switch (curgameparms.gametype) {
    case 7:
        gmStoryTick();
        break;
    case 3:
        gmDeathmatchTick();
        break;
    case 1:
        gmBagTagTick();
        break;
    case 2:
        gmCtfTick();
        break;
    case 5:
        gmKnockOutTick();
        break;
    case 4:
        gmEscortTick();
        break;
    case 6:
        gmLastStandTick();
        break;
    }
}
/**
 * Stores new game parameters and begins leaving the level so the next reset uses them.
 *
 * @param parms Parameters of the next game.
 * @note Level 104 skips the music fade and ends at once.
 */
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
void *memset(void *dst, int c, unsigned int n);

/**
 * Prepares the game state at the start of a level run.
 */
void gameRestart(void) {
    int i;
    gamestate = 2;
    gameframe = 0;
    timePause(0);
    curgameparms.flags &= 0xfffff;
    curgameparms.pad54[0] = 0;
    memset(curgameparms.active, 0, 5);
    for (i = 0; i < curgameparms.numteams; i++) {
        curgameparms.active[curgameparms.teams[i] - 1] = 1;
    }
    curgameparms.total = 0;
    for (i = curgameparms.players; i < curgameparms.players + curgameparms.bots; i++) {
        curgameparms.total += curgameparms.values[i];
    }
    {
        register int teams __asm__("$3") = curgameparms.numteams;
        
        if (teams) {
            for (i = 0; i < curgameparms.numteams; i++) {
            }
            if (curgameparms.numteams) {
                for (i = 0; i < curgameparms.players; i++) {
                }
                for (; i < curgameparms.players + curgameparms.bots; i++) {
                }
            }
        }
    }
}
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
    int param8;
} GPH;
/**
 * Loads the game parameters for the next level from the deferred setup, or from a demo.
 */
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
        ((GPH *)&curgameparms)->param8 = 0;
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

/**
 * Finishes the setup after the level is loaded and starts the mode specific state.
 */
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

/**
 * Per frame state machine of the game, which runs the level and the end of level screens.
 */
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
        parms.players = 1;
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

/**
 * Leaves the game and ends the level.
 */
void gameEnd(void) {
    gamestate = 2;
    lvEnd();
}

__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");
