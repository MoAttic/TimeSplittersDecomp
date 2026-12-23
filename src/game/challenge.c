/* TimeSplitters (USA) v2.00, game/challenge.c. */
typedef struct {
	unsigned short flags;
	unsigned short pad02;
	int type;
	int unk08;
	int unk0c;
	int time;
} ChallengeCondition;

typedef struct {
	int chr;
	int pad;
	int flags;
	int unk0c;
} ChallengeChr;

typedef struct {
	int name;
	int level;
	int unk08;
	int unk0c;
	void *conditions;
	int numconditions;
	int unk18;
	int unk1c;
	int unk20;
	int unk24;
	int unk28;
	int unk2c;
	void *chrset;
	int unk34;
	int unk38;
	int unk3c;
} ChallengeDef;

typedef struct {
	int unk00[17];
	int challengenum;
	int fields48[3];
	unsigned int challengeflags;
} GameParms;

extern GameParms curgameparms;
extern int challengescore;
extern int leveltime;
extern int gameframe;
extern ChallengeDef challengedefs[27];

/**
 * Gets the definition of a challenge by number.
 *
 * @param idx Challenge number.
 * @return Challenge definition.
 */
ChallengeDef *challengeGetSetupNum(int idx) {
	return &challengedefs[idx];
}

/**
 * Gets the definition of the challenge being played.
 *
 * @return Challenge definition of the current game setup.
 */
ChallengeDef *challengeGetSetup(void) {
	return &challengedefs[curgameparms.challengenum];
}

/**
 * Gets the score of the current challenge run.
 *
 * @return Current challenge score.
 */
int challengeGetScore(void) {
	return challengescore;
}

#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/game/challenge.c.0/rodata.0000_1530.s\"");
#endif

typedef struct {
    int played;
    int score;
} ChallengeRecord;

typedef struct {
    unsigned char pad00[1400];
    ChallengeRecord scores[27];
} ChallengePlayerScores;

ChallengePlayerScores *statsGetPlayer(int player);
ChallengeCondition *challengeGetScoreCondition(int index);

/**
 * Tells whether the score of this run beats the saved record of the first player.
 *
 * @return 1 when it is a new best, else 0.
 * @note How the scores compare depends on the challenge, since some count down and some count up.
 */
int challengeIsBestScore(void) {
    ChallengePlayerScores *player = statsGetPlayer(0);
    ChallengeRecord *record = &player->scores[curgameparms.challengenum];

    if (curgameparms.fields48[2] & 0x10000000) {
        int score = challengeGetScore();
        int previous;
        ChallengeCondition *condition;
        if (!record->played) {
            return 1;
        }
        previous = record->score;
        condition = challengeGetScoreCondition(curgameparms.challengenum);
        switch (condition->unk0c) {
        case 0:
        case 1:
            if (score < previous) {
                return 1;
            }
            break;
        case 2:
            if (score != previous) {
                break;
            }
            return 1;
        case 3:
        case 4:
            if (previous < score) {
                return 1;
            }
            break;
        }
    }
    return 0;
}

extern char **languages[];
extern int cur_language;
extern char scoreCountFormat[];
extern char challengeKillsFormat[];
extern char challengeHealthFormat[];
char *vafmt(char *fmt, ...);
char *gameFormatTime(int ticks);

/**
 * Formats a challenge score as text according to the score type of the challenge.
 *
 * @param idx Challenge number.
 * @param score Raw score value.
 * @return Text in the shared format buffer.
 * @note The score type decides between a time, a count and a plain number.
 */
char *challengeFormatScore(int idx, int score) {
	char *s;
	switch (challengeGetScoreCondition(idx)->pad02) {
	case 1:
		s = gameFormatTime(score);
		break;
	case 2:
#ifdef VERSION_US_1_1
		s = vafmt(challengeKillsFormat, score);
#else
		s = vafmt(challengeKillsFormat, score, languages[cur_language][659]);
#endif
		break;
	case 3:
#ifdef VERSION_US_1_1
		s = vafmt(challengeHealthFormat, score * (1.0f / 65536.0f) * 100.0f);
#else
		s = vafmt(challengeHealthFormat, languages[cur_language][660], score * (1.0f / 65536.0f) * 100.0f);
#endif
		break;
	case 4:
		s = vafmt(scoreCountFormat, (int)(score * (1.0f / 65536.0f)));
		break;
	default:
		s = vafmt(scoreCountFormat, score);
		break;
	}
	return s;
}

/**
 * Finds the condition of a challenge that defines its score.
 *
 * @param idx Challenge number.
 * @return The condition with the score flag, or null when none is flagged.
 */
ChallengeCondition *challengeGetScoreCondition(int idx) {
    ChallengeDef *d = challengeGetSetupNum(idx);
    int i;
    for (i = 0; i < d->numconditions; i++) {
        if ((*(unsigned short *)&((ChallengeCondition *)d->conditions)[i]) & 8) {
            return &((ChallengeCondition *)d->conditions)[i];
        }
    }
    return 0;
}

/**
 * Clears the challenge score at the start of a run.
 */
void challengeRestart(void) {
	challengescore = 0;
}

/**
 * Gets the frames left before the time limit of the current challenge.
 *
 * @return Frames remaining, or 0 when the challenge has no time limit.
 */
int GetChallengeTimeLeft(void) {
    ChallengeDef *d = challengeGetSetup();
    int i;
    for (i = 0; i < d->numconditions; i++) {
        ChallengeCondition *c = &((ChallengeCondition *)d->conditions)[i];
        if (c->type == 0) {
            return c->time - gameframe;
        }
    }
    return 0;
}

extern char **languages[];
extern int cur_language;

#if defined(VERSION_US_1_1)
__asm__(".pushsection .rodata\n.set challengeKillsFormat, . + 4\n.set challengeHealthFormat, . + 20\n.popsection");
__asm__(".include \"asm/data/game/challenge.c.0/rodata.1544_15a0.s\"");
#elif defined(VERSION_EU)
__asm__(".pushsection .rodata\n.set challengeHealthFormat, . + 4\n.popsection");
__asm__(".include \"asm/data/game/challenge.c.0/rodata.0014_0030.s\"");
#else
__asm__(
	".pushsection .rodata,\"a\",@progbits\n"
	"\t.align 0\n"
	"\t.word 0\n"
	"challengeHealthFormat:\n"
	"\t.word 0x25207325, 0x2566312e\n"
	"\t.word 0x00000025, 0, 0, 0\n"
	"\t.popsection\n"
);
#endif

extern unsigned char *chrinfo;
extern char scoreCountFormat[];
extern char scoreAccuracyFormat[];
char *vafmt(char *fmt, ...);
float StatsGet(int stat, int player);
int bgAmountGlassLeft(void);
int propNumBallelsNotBlownUp(void);
int teamGetScore(int team);

#ifdef VERSION_US_1_1
extern const char accuracyLabel[];
extern const char glassLeftLabel[];
extern const char barrelsLeftLabel[];
extern const char teamScoreLabel[];
__asm__(".pushsection .sdata\n.set scoreCountFormat, challengeSdataEnd - 24\n"
        ".set accuracyLabel, challengeSdataEnd - 16\n.set scoreAccuracyFormat, challengeSdataEnd - 8\n.popsection\n"
        ".pushsection .rodata\n.set glassLeftLabel, challengeRodataEnd - 496\n"
        ".set barrelsLeftLabel, challengeRodataEnd - 480\n.set teamScoreLabel, challengeRodataEnd - 464\n.popsection");
#else
__asm__(".pushsection .sdata\n.set challengeKillsFormat, challengeSdataEnd - 32\n"
        ".set scoreCountFormat, challengeSdataEnd - 24\n"
        ".set scoreAccuracyFormat, challengeSdataEnd - 16\n.popsection");
#endif

/**
 * Chooses the label and value text shown for the current challenge score.
 *
 * @param label Receives the label text, or null when none is shown.
 * @param value Receives the formatted value text.
 */
void challengeGetDisplayScore(const char **label, char **value) {
    *label = 0;
    switch (curgameparms.challengenum) {
    case 0:
    case 1:
    case 8: {
        ChallengeDef *challenge = challengeGetSetupNum(curgameparms.challengenum);
        int i;
#ifdef VERSION_US_1_1
        *label = accuracyLabel;
#else
        *label = languages[cur_language][661];
#endif
        for (i = 0; i < challenge->numconditions; i++) {
            ChallengeCondition *condition = &((ChallengeCondition *)challenge->conditions)[i];
            if (condition->type == 7) {
                *value = vafmt(scoreAccuracyFormat, (int)StatsGet(23, 0), (int)(condition->time * (1.0f / 65536.0f)));
                break;
            }
        }
        break;
    }
    case 9:
    case 10:
    case 11:
#ifdef VERSION_US_1_1
        *label = glassLeftLabel;
#else
        *label = languages[cur_language][662];
#endif
        *value = vafmt(scoreCountFormat, bgAmountGlassLeft());
        break;
    case 15:
#ifdef VERSION_US_1_1
        *label = barrelsLeftLabel;
#else
        *label = languages[cur_language][663];
#endif
        *value = vafmt(scoreCountFormat, propNumBallelsNotBlownUp());
        break;
    case 17:
#ifdef VERSION_US_1_1
        *label = teamScoreLabel;
#else
        *label = languages[cur_language][664];
#endif
        *value = vafmt(scoreCountFormat, teamGetScore(*(int *)(chrinfo + 4648)));
        break;
    }
}

typedef struct {
    unsigned char pad0[352];
    unsigned char *data;
    unsigned char pad164[164];
    float health;
} ChallengeProp;

extern ChallengeProp *escort[];
int chrCountKills(void *chr);

#ifdef VERSION_US_1_1
static const char diedFormat[16] = "%s died!";
static const char kingDead[16] = "The King died!";
static const char kingKills[32] = "Do not compete with the King!";
static const char scoreLabel[16] = "Your Score:";
#else
extern char diedFormat[];
__asm__(".pushsection .sdata\n.set diedFormat, challengeSdataEnd - 8\n.popsection");
#define scoreLabel languages[cur_language][463]
#endif

/**
 * Chooses the label, value and message shown when the challenge is failed.
 *
 * @param outLabel Receives the label text.
 * @param value Receives the value text.
 * @param message Receives the failure message.
 */
void challengeGetDisplayFailed(const char **outLabel, char **value, const char **message) {
    const char **label = outLabel;
    int mode;
    *(void **)label = 0;
    *(void **)value = 0;
    *(void **)message = 0;
    mode = curgameparms.fields48[0];
    if (mode == 4) {
        if (escort[0]->health <= 0.0f) {
#ifdef VERSION_US_1_1
            *message = vafmt((char *)diedFormat, *(char **)(escort[0]->data + 16));
#else
            *message = vafmt(diedFormat, *(char **)(escort[0]->data + 16), languages[cur_language][665]);
#endif
        }
        return;
    }
    switch (curgameparms.challengenum) {
    case 0:
    case 1:
    case 8:
    case 9:
    case 10:
    case 11:
    case 15:
    case 17:
        challengeGetDisplayScore(label, value);
        break;
    case 12:
    case 13:
    case 14:
        if ((*(ChallengeProp **)(chrinfo + 7644))->health <= 0.0f) {
#ifdef VERSION_US_1_1
            *message = kingDead;
#else
            *message = languages[cur_language][666];
#endif
        } else if (curgameparms.challengenum == 14 && chrCountKills(chrinfo) >= 4) {
#ifdef VERSION_US_1_1
            *message = kingKills;
#else
            *message = languages[cur_language][667];
#endif
        } else {
            *label = scoreLabel;
#ifdef VERSION_US_1_1
            *value = vafmt(challengeKillsFormat, teamGetScore(*(int *)(chrinfo + 24)));
#else
            *value = vafmt(challengeKillsFormat, teamGetScore(*(int *)(chrinfo + 24)), languages[cur_language][668]);
#endif
        }
        break;
    }
    if (!*message && !*label && !*value) {
        *label = scoreLabel;
        *value = challengeFormatScore(curgameparms.challengenum, challengeGetScore());
    }
}
#ifndef VERSION_US_1_1
#undef scoreLabel
#endif


/**
 * Debug hook that refreshes the time left of the current challenge.
 */
void DisplayChallengeDebug(void) {
    ChallengeDef *challenge = challengeGetSetup();
    ChallengeChr *character;

    GetChallengeTimeLeft();
    /* Keep the original jump table for all 27 challenge slots. */
    switch (curgameparms.challengenum) {
    case 0: case 1: case 2: case 3: case 4: case 5:
    case 6: case 7: case 8: case 9: case 10: case 11:
    case 15: case 16: case 17: case 18: case 19: case 20:
    case 21: case 22: case 23: case 24: case 25: case 26:
        break;
    case 12: case 13: case 14:
        character = challenge->chrset;
        while (character->chr >= 0) {
            character++;
        }
        break;
    }
}

void hudMessage(int player, const char *message);
int soundStart(int sound, float *position);

#ifdef VERSION_US_1_1
extern const char challengeHurryMessage[];
__asm__(".set challengeHurryMessage, challengeRodataEnd - 96");
#endif

/**
 * Shows the time warning and other timed messages of a challenge.
 *
 * @note The warning frame count is 500 in eu and 600 in the other versions.
 */
void challengeMessagesTick(void) {
#ifdef VERSION_EU
    const int warningFrames = 500;
#else
    const int warningFrames = 600;
#endif
    ChallengeDef *challenge = challengeGetSetup();
    int i;

    for (i = 0; i < challenge->numconditions; i++) {
        ChallengeCondition *condition = &((ChallengeCondition *)challenge->conditions)[i];
        if (condition->type == 0 && (condition->flags & 1) &&
            condition->time - gameframe < warningFrames &&
            !(curgameparms.challengeflags & 2)) {
#ifdef VERSION_US_1_1
            hudMessage(0, challengeHurryMessage);
#else
            hudMessage(0, languages[cur_language][466]);
#endif
            soundStart(200, 0);
            curgameparms.challengeflags |= 2;
        }
    }
}

/* challengeTick supplies its two jump tables after this slice. */
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/game/challenge.c.0/rodata.16fc_1710.s\"");
#else
__asm__(".include \"asm/data/game/challenge.c.0/rodata.013c_0140.s\"");
#endif

int gameGetRankChr(int id);
int gameGetRankTeam(int team);
int chrCountLosses(void *chr);
void gameLevelCompleted(void);
void challengeMessagesTick(void);

/**
 * Checks the conditions of the current challenge each frame and completes or fails it.
 */
void challengeTick(void) {
	int ok = 1;
	int res = 0;
	int done = 0;
	int i;
	ChallengeDef *challenge = challengeGetSetup();
	DisplayChallengeDebug();
	for (i = 0; i < challenge->numconditions; i++) {
		ChallengeCondition *c = &((ChallengeCondition *)challenge->conditions)[i];
		int v;
		int cond;
		int x;
		switch (c->type) {
		case 0:
			v = gameframe;
			break;
		case 1:
			v = gameGetRankChr(*(int *)(chrinfo + c->unk08 * 4624));
			break;
		case 2:
			v = gameGetRankTeam(*(int *)(chrinfo + c->unk08 * 4624 + 24));
			break;
		case 4:
			v = chrCountKills(chrinfo + c->unk08 * 4624);
			break;
		case 5:
			v = chrCountLosses(chrinfo + c->unk08 * 4624);
			break;
		case 3:
			v = (*(float **)(chrinfo + c->unk08 * 4624 + 3020))[130] * 65536.0f;
			break;
		case 6:
			v = teamGetScore(*(int *)(chrinfo + c->unk08 * 4624 + 24));
			break;
		case 7:
			v = StatsGet(c->unk08 & 0xffff, (unsigned int)c->unk08 >> 16) * 65536.0f;
			break;
		case 8:
			v = ((int (*)(void))c->unk08)();
			break;
		default:
			continue;
		}
		switch (c->unk0c) {
		case 0:
			cond = v < c->time;
			break;
		case 1:
			cond = !(c->time < v);
			break;
		case 2:
			cond = v == c->time;
			break;
		case 3:
			cond = c->time < v;
			break;
		case 4:
			cond = !(v < c->time);
			break;
		default:
			continue;
		}
#ifdef VERSION_EU
		x = v / 50;
#else
		x = v / 60;
#endif
		x = cond ? ok : 0;
		if (c->flags & 2) {
			ok = x;
		}
		if (c->flags & 8) {
			challengescore = v;
		}
		if ((c->flags & 1) && cond) {
			res = 1;
			ok = 0;
			break;
		}
		if (c->flags & 4) {
			res = cond;
			done = 1;
		}
	}
	if (ok && (!done || res)) {
		curgameparms.fields48[2] |= 0x10000000;
		gameLevelCompleted();
	}
	if (!ok && res) {
		curgameparms.fields48[2] |= 0x20000000;
		gameLevelCompleted();
	}
	challengeMessagesTick();
}
__asm__(".pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");
/* The padding after challengeTick's second jump table. */
__asm__(".pushsection .rodata\n\t.word 0, 0, 0\n\t.popsection\n");

#if defined(VERSION_US_1_1) || defined(VERSION_EU)
__asm__(
	".include \"asm/data/game/challenge.c.0/data.s\"\n"
	".include \"asm/data/game/challenge.c.0/sdata.s\"\n"
	".include \"asm/data/game/challenge.c.0/sbss.s\"\n"
);
#else
extern int c1a_conditions[];
extern int c1b_conditions[];
extern int c1c_conditions[];
extern int c2a_conditions[];
extern int c2b_conditions[];
extern int c2c_conditions[];
extern int c3a_conditions[];
extern int c3b_conditions[];
extern int c3c_conditions[];
extern int c4a_conditions[];
extern int c4b_conditions[];
extern int c4c_conditions[];
extern int c5a_conditions[];
extern int c5b_conditions[];
extern int c5c_conditions[];
extern int c6a_conditions[];
extern int c6c_conditions[];
extern int c7a_conditions[];
extern int c7b_conditions[];
extern int c7c_conditions[];
extern int c8a_conditions[];
extern int c8b_conditions[];
extern int c8c_conditions[];
extern int c9a_conditions[];
extern int c9c_conditions[];
extern int chrset1a[];
extern int chrset1c[];
extern int chrset2a[];
extern int chrset2b[];
extern int chrset2c[];
extern int chrset3a[];
extern int chrset3b[];
extern int chrset3c[];
extern int chrset4a[];
extern int chrset4b[];
extern int chrset4c[];
extern int chrset5a[];
extern int chrset5b[];
extern int chrset5c[];
extern int chrset6a[];
extern int chrset6b[];
extern int chrset6c[];
extern int chrset7a[];
extern int chrset7b[];
extern int chrset7c[];
extern int chrset8a[];
extern int chrset8b[];
extern int chrset8c[];
extern int chrset9a[];
extern int chrset9b[];
extern int chrset9c[];

int c1a_conditions[16] = { 1, 0, 0, 3, 0x00001c20, 0x0001000a, 0, 0, 1, 0x00001c20, 2, 7, 23, 4, 0x00320000, 0 };
int c1b_conditions[16] = { 1, 0, 0, 3, 0x00000e10, 0x0001000a, 0, 0, 1, 0x00000e10, 2, 7, 23, 4, 0x001e0000, 0 };
int c1c_conditions[10] = { 4, 5, 0, 4, 1, 10, 6, 0, 4, 0x00002710 };
int c2a_conditions[16] = { 4, 0, 0, 3, 0x00004650, 2, 2, 0, 2, 0, 0x0002000a, 6, 0, 4, 100, 0 };
int c2b_conditions[16] = { 4, 0, 0, 3, 0x00006270, 2, 2, 0, 2, 0, 0x0002000a, 6, 0, 4, 100, 0 };
int c2c_conditions[16] = { 1, 5, 1, 4, 1, 4, 8, 0x0021de28, 2, 1, 0x0003000a, 3, 1, 4, 0, 0 };
int c3a_conditions[16] = { 4, 0, 0, 3, 0x00004650, 2, 2, 0, 2, 0, 0x0001000a, 6, 0, 4, 0x00000e10, 0 };
int c3b_conditions[16] = { 4, 0, 0, 3, 0x00004d58, 2, 2, 0, 2, 0, 10, 6, 0, 4, 15, 0 };
int c3c_conditions[16] = { 4, 0, 0, 3, 0x00004650, 2, 2, 0, 2, 0, 0x0004000a, 7, 23, 4, 0x00280000, 0 };
int c4a_conditions[16] = { 1, 0, 0, 3, 0x00001068, 0x0001000a, 0, 0, 1, 0x00001068, 2, 8, 0x0025a398, 2, 1, 0 };
int c4b_conditions[16] = { 1, 0, 0, 3, 0x00002a30, 0x0001000a, 0, 0, 1, 0x00002a30, 2, 8, 0x0025a398, 2, 1, 0 };
int c4c_conditions[16] = { 1, 0, 0, 3, 0x00003f48, 0x0001000a, 0, 0, 1, 0x00003f48, 2, 8, 0x0025a398, 2, 1, 0 };
int c5a_conditions[26] = { 1, 5, 1, 4, 1, 1, 0, 0, 3, 0x00000e10, 0x0001000a, 0, 0, 1, 0x00000e10, 2, 2, 0, 2, 0, 2, 6, 0, 4, 10, 0 };
int c5b_conditions[26] = { 1, 5, 1, 4, 1, 1, 0, 0, 3, 0x00001194, 0x0001000a, 0, 0, 1, 0x00001194, 2, 2, 0, 2, 0, 2, 6, 0, 4, 25, 0 };
int c5c_conditions[26] = { 1, 5, 1, 4, 1, 1, 4, 0, 4, 4, 1, 0, 0, 3, 0x00001194, 0x0001000a, 0, 0, 1, 0x00001194, 2, 6, 1, 4, 25, 0 };
int c6a_conditions[16] = { 1, 0, 0, 3, 0x00005460, 0x0001000a, 0, 0, 1, 0x00005460, 2, 8, 0x002756b0, 2, 1, 0 };
int c6c_conditions[16] = { 4, 0, 0, 3, 0x00004650, 1, 6, 1, 3, 5, 10, 6, 1, 0, 5, 0 };
int c7a_conditions[16] = { 4, 0, 0, 3, 0x00002a30, 2, 2, 0, 2, 0, 10, 6, 0, 4, 15, 0 };
int c7b_conditions[16] = { 4, 0, 0, 3, 0x00002a30, 2, 2, 0, 2, 0, 10, 6, 0, 4, 5, 0 };
int c7c_conditions[16] = { 4, 0, 0, 3, 0x00002a30, 2, 2, 0, 2, 0, 0x0002000a, 6, 0, 4, 45, 0 };
int c8a_conditions[16] = { 4, 0, 0, 3, 0x00004650, 2, 2, 0, 2, 0, 0x0002000a, 6, 0, 4, 80, 0 };
int c8b_conditions[16] = { 4, 0, 0, 3, 0x00004650, 2, 2, 0, 2, 0, 10, 6, 0, 4, 5, 0 };
int c8c_conditions[16] = { 4, 0, 0, 3, 0x00004650, 2, 2, 0, 2, 0, 0x0001000a, 6, 0, 4, 0x00002a30, 0 };
int c9a_conditions[16] = { 4, 0, 0, 3, 0x00004650, 2, 2, 0, 2, 0, 0x0002000a, 6, 0, 4, 60, 0 };
int c9c_conditions[10] = { 4, 8, 0x0021df90, 2, 1, 10, 6, 0, 4, 0x000061a8 };
int chrset1a[28] = { 0, 0x40a00000, 0x3f800000, 1, 40, 0x3f800000, 0x3f800000, 4, 41, 0x3f800000, 0x3f800000, 4, 42, 0x3f800000, 0x3f800000, 4, 43, 0x3f800000, 0x3f800000, 4, 64, 0x3f800000, 0x3f800000, 4, 0xffffffff, 0, 0, 0 };
int chrset1c[8] = { 0, 0x3f800000, 0x3f800000, 0, 0xffffffff, 0, 0, 0 };
int chrset2a[32] = { 29, 0x3f800000, 0x3f800000, 1, 20, 0x40400000, 0x3ba3d70a, 4, 20, 0x40400000, 0x3ba3d70a, 4, 20, 0x40400000, 0x3ba3d70a, 4, 20, 0x40400000, 0x3ba3d70a, 4, 20, 0x40400000, 0x3ba3d70a, 4, 20, 0x40400000, 0x3ba3d70a, 4, 0xffffffff, 0, 0, 0 };
int chrset2b[44] = { 29, 0x3f800000, 0x3f800000, 1, 20, 0x40400000, 0x3ba3d70a, 4, 20, 0x40400000, 0x3ba3d70a, 4, 20, 0x40400000, 0x3ba3d70a, 4, 20, 0x40400000, 0x3ba3d70a, 4, 20, 0x40400000, 0x3ba3d70a, 4, 20, 0x40400000, 0x3ba3d70a, 4, 20, 0x40400000, 0x3ba3d70a, 4, 33, 0x3fa66666, 0x3f000000, 2, 34, 0x3fa66666, 0x3f000000, 2, 0xffffffff, 0, 0, 0 };
int chrset2c[20] = { 29, 0x3f800000, 0x3f800000, 1, 20, 0x3f400000, 0x3f800000, 1, 63, 0x3f800000, 0x3f400000, 2, 28, 0x3f800000, 0x3f400000, 2, 0xffffffff, 0, 0, 0 };
int chrset3a[48] = { 24, 0x3f400000, 0x3f800000, 0, 8, 0x3f800000, 0x3f800000, 0, 9, 0x3f800000, 0x3f800000, 0, 8, 0x3f800000, 0x3f800000, 0, 9, 0x3f800000, 0x3f800000, 0, 8, 0x3f800000, 0x3f800000, 0, 9, 0x3f800000, 0x3f800000, 0, 8, 0x3f800000, 0x3f800000, 0, 9, 0x3f800000, 0x3f800000, 0, 8, 0x3f800000, 0x3f800000, 0, 9, 0x3f800000, 0x3f800000, 0, 0xffffffff, 0, 0, 0 };
int chrset3b[24] = { 24, 0x3f000000, 0x3f800000, 1, 46, 0x3f800000, 0x3f800000, 3, 46, 0x3f800000, 0x3f800000, 3, 63, 0x40000000, 0x3f800000, 4, 63, 0x40000000, 0x3f800000, 4, 0xffffffff, 0, 0, 0 };
int chrset3c[24] = { 24, 0x3f000000, 0x3f800000, 1, 45, 0x3f800000, 0x3f800000, 2, 47, 0x3f800000, 0x3f800000, 2, 48, 0x3f800000, 0x3f800000, 2, 49, 0x3f800000, 0x3f800000, 2, 0xffffffff, 0, 0, 0 };
int chrset4a[8] = { 2, 0x3f800000, 0x3f800000, 0, 0xffffffff, 0, 0, 0 };
int chrset4b[8] = { 28, 0x3f800000, 0x3f800000, 0, 0xffffffff, 0, 0, 0 };
int chrset4c[8] = { 63, 0x3f800000, 0x3f800000, 0, 0xffffffff, 0, 0, 0 };
int chrset5a[24] = { 11, 0x3f59999a, 0x3f800000, 1, 21, 0x3e19999a, 0x3f800000, 1, 62, 0x3f8ccccd, 0x3f800000, 2, 62, 0x3f8ccccd, 0x3f800000, 2, 62, 0x3f8ccccd, 0x3f800000, 2, 0xffffffff, 0, 0, 0 };
int chrset5b[24] = { 11, 0x3f800000, 0x3f800000, 1, 21, 0x3d4ccccd, 0x3f800000, 1, 26, 0x3f8ccccd, 0x3f800000, 2, 19, 0x3f8ccccd, 0x3f800000, 2, 19, 0x3f8ccccd, 0x3f800000, 2, 0xffffffff, 0, 0, 0 };
int chrset5c[24] = { 11, 0x3dcccccd, 0x40a00000, 1, 21, 0x3d4ccccd, 0x3fa00000, 1, 26, 0x3f8ccccd, 0x3f800000, 2, 19, 0x3f8ccccd, 0x3f800000, 2, 19, 0x3f8ccccd, 0x3f800000, 2, 0xffffffff, 0, 0, 0 };
int chrset6a[8] = { 50, 0x3f800000, 0x3f800000, 0, 0xffffffff, 0, 0, 0 };
int chrset6b[44] = { 51, 0x3f800000, 0x3fc00000, 1, 1, 0x3ecccccd, 0x3f800000, 1, 16, 0x3f800000, 0x3f800000, 2, 17, 0x3f800000, 0x3f800000, 2, 27, 0x3f800000, 0x3f800000, 2, 2, 0x3f800000, 0x3f800000, 2, 3, 0x3f800000, 0x3f800000, 2, 29, 0x3f800000, 0x3f800000, 2, 62, 0x3f800000, 0x3f800000, 2, 63, 0x3f800000, 0x3f800000, 2, 0xffffffff, 0, 0, 0 };
int chrset6c[40] = { 52, 0x3ecccccd, 0x3f800000, 3, 2, 0x3f800000, 0x3f800000, 1, 3, 0x3f800000, 0x3f800000, 1, 16, 0x3f800000, 0x3f800000, 1, 17, 0x3f800000, 0x3f800000, 1, 63, 0x3f800000, 0x3f800000, 1, 28, 0x3f800000, 0x3f800000, 1, 18, 0x3f800000, 0x3f800000, 1, 27, 0x3f800000, 0x3f800000, 1, 0xffffffff, 0, 0, 0 };
int chrset7a[40] = { 22, 0x3f800000, 0x3f800000, 1, 11, 0x3f800000, 0x3f800000, 1, 10, 0x3f800000, 0x3f800000, 1, 35, 0x3f800000, 0x3f800000, 2, 37, 0x3f800000, 0x3f800000, 2, 38, 0x3f800000, 0x3f800000, 2, 49, 0x3f800000, 0x3f800000, 3, 46, 0x3f800000, 0x3f800000, 3, 45, 0x3f800000, 0x3f800000, 3, 0xffffffff, 0, 0, 0 };
int chrset7b[40] = { 22, 0x3f800000, 0x3f800000, 1, 15, 0x3f800000, 0x3f800000, 1, 14, 0x3f800000, 0x3f800000, 1, 35, 0x3f800000, 0x3f800000, 2, 36, 0x3f800000, 0x3f800000, 2, 38, 0x3f800000, 0x3f800000, 2, 49, 0x3f800000, 0x3f800000, 3, 46, 0x3f800000, 0x3f800000, 3, 47, 0x3f800000, 0x3f800000, 3, 0xffffffff, 0, 0, 0 };
int chrset7c[40] = { 22, 0x3f800000, 0x3f800000, 1, 54, 0x3f800000, 0x3f800000, 1, 27, 0x3f800000, 0x3f800000, 1, 35, 0x3f800000, 0x3f800000, 2, 37, 0x3f800000, 0x3f800000, 2, 36, 0x3f800000, 0x3f800000, 2, 45, 0x3f800000, 0x3f800000, 3, 48, 0x3f800000, 0x3f800000, 3, 47, 0x3f800000, 0x3f800000, 3, 0xffffffff, 0, 0, 0 };
int chrset8a[44] = { 23, 0x3f800000, 0x3f800000, 1, 35, 0x3f800000, 0x3f800000, 1, 9, 0x3f800000, 0x3f800000, 1, 5, 0x3f800000, 0x3f800000, 1, 7, 0x3f800000, 0x3f800000, 1, 36, 0x3f800000, 0x3f800000, 2, 8, 0x3f800000, 0x3f800000, 2, 4, 0x3f800000, 0x3f800000, 2, 6, 0x3f800000, 0x3f800000, 2, 37, 0x3f800000, 0x3f800000, 2, 0xffffffff, 0, 0, 0 };
int chrset8b[44] = { 23, 0x3f800000, 0x3f800000, 1, 1, 0x3f800000, 0x3f800000, 1, 53, 0x3f800000, 0x3f800000, 1, 58, 0x3f800000, 0x3f800000, 1, 17, 0x3f800000, 0x3f800000, 1, 0, 0x3f800000, 0x3f800000, 2, 12, 0x3f800000, 0x3f800000, 2, 50, 0x3f800000, 0x3f800000, 2, 16, 0x3f800000, 0x3f800000, 2, 55, 0x3f800000, 0x3f800000, 2, 0xffffffff, 0, 0, 0 };
int chrset8c[44] = { 23, 0x3f800000, 0x3f800000, 1, 15, 0x3f800000, 0x3f800000, 1, 13, 0x3f800000, 0x3f800000, 1, 11, 0x3f800000, 0x3f800000, 1, 26, 0x3f800000, 0x3f800000, 1, 14, 0x3f800000, 0x3f800000, 2, 12, 0x3f800000, 0x3f800000, 2, 10, 0x3f800000, 0x3f800000, 2, 19, 0x3f800000, 0x3f800000, 2, 49, 0x3f800000, 0x3f800000, 2, 0xffffffff, 0, 0, 0 };
int chrset9a[48] = { 6, 0x3f800000, 0x3f800000, 1, 69, 0x3f800000, 0x3f800000, 2, 70, 0x3f800000, 0x3f800000, 2, 71, 0x3f800000, 0x3f800000, 2, 72, 0x3f800000, 0x3f800000, 2, 69, 0x3f800000, 0x3f800000, 2, 70, 0x3f800000, 0x3f800000, 2, 71, 0x3f800000, 0x3f800000, 2, 72, 0x3f800000, 0x3f800000, 2, 70, 0x3f800000, 0x3f800000, 2, 71, 0x3f800000, 0x3f800000, 2, 0xffffffff, 0, 0, 0 };
int chrset9b[36] = { 9, 0x3f800000, 0x3f800000, 1, 54, 0x3f000000, 0x3f800000, 1, 69, 0x3f800000, 0x3f800000, 2, 70, 0x3f800000, 0x3f800000, 2, 71, 0x3f800000, 0x3f800000, 2, 72, 0x3f800000, 0x3f800000, 2, 70, 0x3f800000, 0x3f800000, 2, 71, 0x3f800000, 0x3f800000, 2, 0xffffffff, 0, 0, 0 };
int chrset9c[8] = { 8, 0x3f800000, 0x3f800000, 0, 0xffffffff, 0, 0, 0 };
ChallengeDef challengedefs[27] = {
	{ 0x25d, 8, 3, 0x103, c1a_conditions, 3, -1, 30, 30, 0, 0, 0, chrset1a, 0x58f, 30, 0x25e },
	{ 0x25f, 8, 3, 0x103, c1b_conditions, 3, -1, 0, 0, 0, 0, 0, chrset1a, 0x58f, 0, 0x260 },
	{ 0x261, 8, 6, 2, c1c_conditions, 2, -1, 0, 0, 0, 0, 0, chrset1c, -1, 0, 0x262 },
	{ 0x263, 24, 3, 0x20003, c2a_conditions, 3, 11, 0, 0, 0, 0, 0, chrset2a, -1, 0, 0x264 },
	{ 0x265, 24, 3, 0x20003, c2b_conditions, 3, -1, 1, 25, 24, 30, 16, chrset2b, -1, 0, 0x266 },
	{ 0x267, 24, 4, 3, c2c_conditions, 3, 3, 0, 0, 0, 0, 0, chrset2c, -1, 0, 0x268 },
	{ 0x269, 11, 1, 2, c3a_conditions, 3, -1, 7, 8, 9, 10, 11, chrset3a, -1, 0, 0x26a },
	{ 0x26b, 2, 5, 3, c3b_conditions, 3, -1, 2, 5, 14, 4, 30, chrset3b, -1, 0, 0x26c },
	{ 0x26d, 22, 3, 0x20003, c3c_conditions, 3, -1, 1, 28, 24, 26, 4, chrset3c, -1, 0, 0x26e },
	{ 0x26f, 13, 3, 192, c4a_conditions, 3, -1, 0, 0, 0, 0, 0, chrset4a, 0x52d, 15, 0x270 },
	{ 0x271, 21, 3, 192, c4b_conditions, 3, -1, 0, 0, 0, 0, 0, chrset4b, 0x3f4, 4, 0x272 },
	{ 0x273, 21, 3, 192, c4c_conditions, 3, -1, 0, 0, 0, 0, 0, chrset4c, 0x3f4, 32, 0x274 },
	{ 0x275, 10, 3, 3, c5a_conditions, 5, 13, 0, 0, 0, 0, 0, chrset5a, -1, 0, 0x276 },
	{ 0x277, 26, 3, 3, c5b_conditions, 5, -1, 29, 2, 13, 23, 23, chrset5b, -1, 0, 0x278 },
	{ 0x279, 26, 3, 3, c5c_conditions, 5, -1, 29, 2, 13, 23, 23, chrset5c, -1, 0, 0x27a },
	{ 0x27b, 5, 3, 128, c6a_conditions, 3, -1, 0, 0, 0, 0, 0, chrset6a, 0x56f, 24, 0x27c },
	{ 0x27d, 5, 4, 3, c2c_conditions, 3, -1, 1, 25, 3, 0, 26, chrset6b, -1, 0, 0x27e },
	{ 0x27f, 15, 5, 3, c6c_conditions, 3, -1, 1, 2, 28, 25, 26, chrset6c, -1, 25, 0x280 },
	{ 0x281, 18, 5, 3, c7a_conditions, 3, 11, 0, 0, 0, 0, 0, chrset7a, -1, 0, 0x282 },
	{ 0x283, 18, 2, 3, c7b_conditions, 3, -1, 1, 25, 3, 14, 11, chrset7b, -1, 0, 0x284 },
	{ 0x285, 18, 3, 0x20003, c7c_conditions, 3, 15, 0, 0, 0, 0, 0, chrset7c, -1, 0, 0x286 },
	{ 0x287, 14, 3, 0x2000b, c8a_conditions, 3, 6, 0, 0, 0, 0, 0, chrset8a, -1, 0, 0x288 },
	{ 0x289, 21, 2, 11, c8b_conditions, 3, 3, 0, 0, 0, 0, 0, chrset8b, -1, 0, 0x28a },
	{ 0x28b, 16, 1, 0x2020b, c8c_conditions, 3, -1, 1, 22, 25, 3, 11, chrset8c, -1, 1, 0x28c },
	{ 0x28d, 17, 3, 0x20403, c9a_conditions, 3, -1, 9, 9, 9, 9, 9, chrset9a, -1, 0, 0x28e },
	{ 0x28f, 27, 4, 0x403, c2c_conditions, 3, 8, 0, 0, 0, 0, 0, chrset9b, -1, 0, 0x290 },
	{ 0x291, 9, 6, 2, c9c_conditions, 2, -1, 0, 0, 0, 0, 0, chrset9c, -1, 0, 0x292 },
};

__asm__(
	".pushsection .sdata,\"aw\",@progbits\n"
	"\t.align 0\n"
	"\t.word 0x25206425, 0x00000073, 0x00006425, 0x00000000\n"
	"\t.word 0x252f6425, 0x00000064, 0x25207325, 0x00000073\n"
	"\t.popsection\n"
	".pushsection .sbss,\"aw\",@nobits\n"
	"\t.align 0\n"
	"\t.globl challengescore\n"
	"challengescore:\n"
	"\t.space 4\n"
	"\t.popsection\n"
);
#endif

__asm__(".pushsection .rodata\nchallengeRodataEnd:\n.popsection\n"
        ".pushsection .sdata\nchallengeSdataEnd:\n.popsection");
