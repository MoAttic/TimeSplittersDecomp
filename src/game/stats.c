/* TimeSplitters (USA) v2.00, game/stats.c. */

typedef struct {
    float vals[69];
    float gunstats[33][5];
    float charstats[14][6];
    int streak;
    float times[20];
    int cursor;
    int chain;
    float last;
} PlayerStats;

typedef struct {
    unsigned char pad0[72];
    int gametype;
    int pad4c;
    int flags;
} StatsGameParms;

typedef struct {
    int unk00[16];
    int unk40[34];
    float unkc8[33];
    float unk14c;
    int unk150;
    int unk154;
    int unk158;
    unsigned char unk15c[48];
} LifeStats;

extern PlayerStats matchstats[14];
extern StatsGameParms curgameparms;
extern int lvnumplayers;
extern int numactivechars;
extern int awards[4][3];
void StatsReset(void);
void StatsResetStruct(PlayerStats *s);
void StatsAdd(int stat, int chr, float val);
float StatsGet(int stat, int player);
int joyBut(int player);

__asm__(".include \"asm/data/game/stats.c.0/data.s\"");
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/game/stats.c.0/rodata.0000_02b0.s\"");
#endif

/* The original linker placed these two limits with signon data in US 2.0. */
#ifndef VERSION_US_2_0
__asm__(".include \"asm/data/game/stats.c.0/sdata.s\"");
#ifdef VERSION_US_1_1
__asm__(".pushsection .sdata\n.set statsFloatLimits, . - 16\n.popsection\n");
#else
__asm__(".pushsection .sdata\n.set statsFloatLimits, . - 12\n.popsection\n");
#endif
#else
__asm__(".set statsFloatLimits, signonarray + 4");
#endif
extern const float statsFloatLimits[];

/**
 * Clears the match stats of all characters.
 */
void StatsReset(void) {
    int i;
    for (i = 0; i < 14; i++) {
        StatsResetStruct(&matchstats[i]);
        matchstats[i].streak = 0;
        matchstats[i].cursor = 0;
        matchstats[i].last = -100.0f;
        matchstats[i].chain = 0;
    }
}
/**
 * Clears the stats of one character.
 *
 * @param s Stats record to clear.
 */
void StatsResetStruct(PlayerStats *s) {
    register float (*gunbase)[5] __asm__ ("$5") = s->gunstats;
    float (*gunstats)[5];
    register float (*charstats)[6] __asm__ ("$6") = s->charstats;
    int i;
    int j;
    float *value;
    /* Keep the two array bases in their original argument registers. */
    __asm__ volatile ("" : : "r" (gunbase), "r" (charstats));
    i = 68;
    value = s->vals + 68;
    for (; i >= 0; i--) {
        *value = 0.0f;
        value = (float *)((unsigned int)value - sizeof(*value));
    }
    gunstats = gunbase;
    s->vals[66] = statsFloatLimits[0];
    for (i = 0; i < 33; i++) {
        value = gunstats[i] + 4;
        for (j = 4; j >= 0; j--) {
            *value = 0.0f;
            value = (float *)((unsigned int)value - sizeof(*value));
        }
    }
    for (i = 0; i < 14; i++) {
        value = charstats[i] + 5;
        for (j = 5; j >= 0; j--) {
            *value = 0.0f;
            value = (float *)((unsigned int)value - sizeof(*value));
        }
    }
}

/**
 * Clears the match stats, which is the same work as a reset.
 */
void StatsRestart(void) {
    StatsReset();
}

/**
 * Stats tick that reports the buttons the first player holds.
 *
 * @return Held buttons of the first player.
 */
int StatsTick(void) {
    return joyBut(0);
}
#define STATS_VALID_CHR(c) ((c) < 14 && ((curgameparms.gametype != 6 && curgameparms.gametype != 7 && !(curgameparms.flags & 0x20)) ? ((c) < lvnumplayers + numactivechars) : ((c) < 4)))
extern int gameframe;
void StatsAddChar(int stat, int chr, int chr2, float val);
void StatsAddGun(int stat, int chr, int gun, float val);
void StatsSet(int stat, int chr, float val);
#ifdef VERSION_EU
#define FRAME_SECONDS (1.0f / 50.0f)
#else
#define FRAME_SECONDS (1.0f / 60.0f)
#endif

/**
 * Records a kill in the stats of the killer and the victim.
 *
 * @param from Character that made the kill, or null for none.
 * @param to Character that died.
 */
void StatsKillMade(int *from, int *to) {
    int i, index, count;
    float latest;
    StatsAdd(1, *to, 1.0f);
    if (from) {
        StatsAdd(0, *from, 1.0f);
        StatsAddChar(1, *to, *from, 1.0f);
        StatsAddChar(0, *from, *to, 1.0f);
        StatsAddGun(1, *from, from[65], 1.0f);
        if (to[2] == 2)
            StatsAdd(64, *from, 1.0f);
    }
    if (STATS_VALID_CHR(*to)) {
        matchstats[*to].streak = 0;
        matchstats[*to].chain = 0;
        matchstats[*to].cursor = 0;
    }
    if (from == to) {
        StatsAdd(2, *to, 1.0f);
    } else {
        StatsAdd(4, *to, 1.0f);
        if (from) {
            StatsAdd(3, *from, 1.0f);
            if (STATS_VALID_CHR(*from)) {
                if (matchstats[*from].streak) {
                    matchstats[*from].cursor = (matchstats[*from].cursor + 1) % 20;
                }
                matchstats[*from].times[matchstats[*from].cursor] = gameframe * FRAME_SECONDS;
                matchstats[*from].streak++;
                if (matchstats[*from].streak > matchstats[*from].vals[5]) {
                    StatsSet(5, *from, matchstats[*from].streak);
                }
                index = matchstats[*from].cursor;
                latest = matchstats[*from].times[index];
                count = 0;
                for (i = 0; i < (matchstats[*from].streak > 20 ? 20 : matchstats[*from].streak); i++) {
                    if (matchstats[*from].times[index] > latest - 3.0f)
                        count++;
                    index = (index + 19) % 20;
                }
                if (count > matchstats[*from].vals[6])
                    StatsSet(6, *from, count);
                if (!matchstats[*from].chain)
                    matchstats[*from].chain = 1;
                if (gameframe * FRAME_SECONDS < matchstats[*from].last + 2.0f)
                    matchstats[*from].chain++;
                if (matchstats[*from].chain > StatsGet(7, *from))
                    StatsSet(7, *from, matchstats[*from].chain);
                matchstats[*from].last = gameframe * FRAME_SECONDS;
            }
        }
    }
    if (STATS_VALID_CHR(*to)) {
        if (StatsGet(65, *to) < StatsGet(66, *to))
            StatsSet(66, *to, StatsGet(65, *to));
        if (StatsGet(65, *to) > StatsGet(67, *to))
            StatsSet(67, *to, StatsGet(65, *to));
        StatsSet(65, *to, 0.0f);
    }
}

/**
 * Counts a hit on a body part for the shooter and the target.
 *
 * @param chr_from Shooter character, or null.
 * @param chr_to Target character, or null.
 * @param part Body part number.
 */
void StatsBodyPartHit(int *chr_from, int *chr_to, int part) {
    switch (part) {
    case 0:
    case 1:
    case 2:
        if (chr_from) {
            StatsAdd(15, *chr_from, 1.0f);
        }
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        if (chr_from) {
            StatsAdd(16, *chr_from, 1.0f);
        }
        break;
    case 11:
        if (chr_from) {
            StatsAdd(13, *chr_from, 1.0f);
        }
        StatsAdd(27, *chr_to, 1.0f);
        break;
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
        if (chr_from) {
            StatsAdd(17, *chr_from, 1.0f);
        }
        break;
    }
}
__asm__("\t.pushsection .rodata,\"a\",@progbits\n\t.p2align 4\n\t.popsection\n");
/**
 * Finds the character with the highest value of a stat.
 *
 * @param stat Stat number.
 * @param count Number of characters to compare.
 * @return Index of the winner, or -1 when none.
 */
int StatsGetMax(int stat, int count) {
    int bestidx = -1;
    float best = -1.0f;
    int i;
    for (i = 0; i < count; i++) {
        if (StatsGet(stat, i) > best) {
            bestidx = i;
            best = StatsGet(stat, i);
        }
    }
    return bestidx;
}
/**
 * Finds the character with the lowest value of a stat.
 *
 * @param stat Stat number.
 * @param count Number of characters to compare.
 * @return Index of the winner, or -1 when none.
 */
int StatsGetMin(int stat, int count) {
    int bestidx = -1;
    float best = statsFloatLimits[1];
    int i;
    for (i = 0; i < count; i++) {
        if (StatsGet(stat, i) < best) {
            bestidx = i;
            best = StatsGet(stat, i);
        }
    }
    return bestidx;
}
/**
 * Averages a stat over the characters.
 *
 * @param stat Stat number.
 * @param count Number of characters.
 * @return Mean value.
 */
float StatsGetAverage(int stat, int count) {
    float sum = 0.0f;
    int i;
    for (i = 0; i < count; i++) {
        sum += StatsGet(stat, i);
    }
    /* Keep the division in the shared return path. */
    return sum / count;
}
float StatsGetGun(int stat, int chr, int gun);

/**
 * Derives the rates and ratios of the match stats from the raw counts.
 */
void StatsCalc(void) {
    float minutes = gameframe * FRAME_SECONDS;
    int i;
    if (minutes == 0.0f) {
        minutes = 0.1f;
    }
    for (i = 0; (curgameparms.gametype != 6 && curgameparms.gametype != 7 && !(curgameparms.flags & 0x20))
                    ? i < lvnumplayers + numactivechars
                    : i < 4;
         i++) {
        if (StatsGet(8, i) != 0.0f) {
            StatsSet(10, i, StatsGet(9, i) / StatsGet(8, i));
            StatsSet(11, i, (StatsGet(8, i) - StatsGet(9, i)) / StatsGet(8, i));
        } else {
            StatsSet(10, i, 0.0f);
            StatsSet(11, i, 1.0f);
        }
        if (StatsGet(9, i) != 0.0f) {
            StatsSet(18, i, StatsGet(13, i) / StatsGet(9, i));
            StatsSet(19, i, StatsGet(15, i) / StatsGet(9, i));
            StatsSet(20, i, StatsGet(16, i) / StatsGet(9, i));
            StatsSet(21, i, StatsGet(17, i) / StatsGet(9, i));
            StatsSet(22, i, StatsGet(12, i) / StatsGet(9, i));
        } else {
            StatsSet(18, i, 0.0f);
            StatsSet(19, i, 0.0f);
            StatsSet(20, i, 0.0f);
            StatsSet(21, i, 0.0f);
            StatsSet(22, i, 0.0f);
        }
    }
    for (i = 0; (curgameparms.gametype != 6 && curgameparms.gametype != 7 && !(curgameparms.flags & 0x20))
                    ? i < lvnumplayers + numactivechars
                    : i < 4;
         i++) {
        int bestgun = 0;
        int bestval = 0;
        float best = 0.0f;
        float total = 0.0f;
        int g;
        for (g = 0; g < 33; g++) {
            if (StatsGetGun(3, i, g) > best) {
                bestgun = g;
                bestval = StatsGetGun(0, i, g);
                best = StatsGetGun(3, i, g);
            }
            total += StatsGetGun(4, i, g);
        }
        if (StatsGet(63, i) > best) {
            best = StatsGet(63, i);
            bestgun = 33;
            bestval = StatsGet(62, i);
        }
        StatsSet(43, i, bestgun);
        StatsSet(44, i, bestval);
        if (StatsGet(8, i) > 0.0f) {
            StatsSet(45, i, (float)bestval / StatsGet(8, i));
        } else {
            StatsSet(45, i, 0.0f);
        }
        StatsSet(59, i, total / minutes);
    }
}

#ifdef VERSION_US_1_1
extern int guncombos[33][4];
#else
extern short guncombos[33][4];
#endif
float StatsGetChar(int, int, int);
void StatsSetChar(int, int, int, float);
#define INDIVIDUAL (curgameparms.gametype != 6 && curgameparms.gametype != 7 && !(curgameparms.flags & 0x20))
#define PARTICIPANTS (INDIVIDUAL ? lvnumplayers + numactivechars : 4)
#define EACH_PLAYER(i) for (i = 0; INDIVIDUAL ? i < lvnumplayers + numactivechars : i < 4; i++)


extern int medals[4][3];
extern int cur_language;
extern int *languages[];
extern struct { int pad[6]; int team; char rest[4596]; } *chrinfo;
int gameGetRankTeam(int team);
unsigned int newrnd(void);
#ifdef VERSION_US_1_1
extern int medaltext[];
extern char noAward[];
__asm__(".pushsection .sdata\n.set noAward, statsFloatLimits + 8\n.popsection");
#else
extern short medaltext[];
#endif
/**
 * Scores the characters and picks the medal winners of the match.
 */
void StatsCalcMedals(void) {
    float seconds = gameframe * FRAME_SECONDS;
    float total = 0.0f;
    float weighted[14];
    float scores[14][48];
    float average, avg25, avg32, avg46, avg59, avgAll;
    int i, j, k, l, slot, g, winner, bestScore, fastest;

    if (!seconds) seconds = 0.1f;
    if (!INDIVIDUAL) return;
    EACH_PLAYER(i) {
        EACH_PLAYER(j) {
            StatsSetChar(5, i, j, StatsGetChar(4, i, j) / seconds);
        }
        if (StatsGet(47, i)) {
            StatsSet(49, i, StatsGet(48, i) / StatsGet(47, i));
            StatsSet(51, i, StatsGet(50, i) / StatsGet(47, i));
        } else {
            StatsSet(49, i, 0.0f);
            StatsSet(51, i, 0.0f);
        }
        StatsSet(53, i, StatsGet(52, i) / seconds);
        StatsSet(55, i, StatsGet(54, i) / seconds);
        StatsSet(57, i, StatsGet(56, i) / seconds);
    }
    EACH_PLAYER(j) {
        weighted[j] = 0.0f;
        for (g = 0; g < 33; g++) {
            weighted[j] += (StatsGetGun(3, j, g) / seconds) * (1.0f - guncombos[g][0] / 100.0f);
        }
        total += weighted[j];
    }
    EACH_PLAYER(j) {
        float value = 0.0f;
        if (total != 0.0f) value = weighted[j] / (total / PARTICIPANTS);
        StatsSet(42, j, value);
    }
    EACH_PLAYER(i) StatsSet(58, i, 0.0f);
    for (i = 0; i < lvnumplayers; i++) {
        for (j = 0; j < lvnumplayers; j++) {
            StatsAdd(58, i, StatsGetChar(5, j, i));
        }
    }
    EACH_PLAYER(i) {
        for (k = 47; k >= 0; k--) scores[i][k] = 0.0f;
    }
    i = StatsGetMax(0, PARTICIPANTS);
    if (i >= 0 && StatsGet(0, i) > 15.0f) scores[i][0] = 1.0f;
    i = StatsGetMax(1, PARTICIPANTS);
    if (i >= 0 && StatsGet(1, i) > 10.0f) scores[i][1] = 1.0f;
    EACH_PLAYER(i) if (!StatsGet(0, i)) scores[i][40] = 1.0f;
    i = StatsGetMax(2, lvnumplayers);
    if (i >= 0 && StatsGet(2, i) > 4.0f) scores[i][2] = 1.0f;
    EACH_PLAYER(i) if (matchstats[i].vals[5] >= 7.0f) scores[i][3] = 1.0f;
    EACH_PLAYER(i) if (matchstats[i].vals[6] >= 4.0f) scores[i][4] = 1.0f;
    EACH_PLAYER(i) if (matchstats[i].vals[7] > 10.0f) scores[i][5] = 1.0f;
    i = StatsGetMax(10, lvnumplayers);
    if (i >= 0 && StatsGet(8, i) > 20.0f && StatsGet(10, i) > 0.7f) scores[i][6] = 1.0f;
    i = StatsGetMax(11, lvnumplayers);
    if (i >= 0 && StatsGet(8, i) > 20.0f && StatsGet(11, i) > 0.7f) scores[i][7] = 1.0f;
    i = StatsGetMax(22, lvnumplayers);
    if (i >= 0 && StatsGet(8, i) > 30.0f && StatsGet(22, i) > 0.1f) scores[i][8] = 1.0f;
    i = StatsGetMax(13, lvnumplayers);
    if (i >= 0 && StatsGet(8, i) > 15.0f && StatsGet(18, i) > 0.1f) scores[i][9] = 1.0f;
    i = StatsGetMax(14, PARTICIPANTS);
    if (i >= 0 && StatsGet(14, i) > 6.0f) scores[i][10] = 1.0f;
    i = StatsGetMax(28, PARTICIPANTS);
    if (i >= 0 && StatsGet(28, i) > 6.0f) scores[i][11] = 1.0f;
    i = StatsGetMax(23, PARTICIPANTS);
    if (i >= 0 && StatsGet(23, i) > 5.0f) scores[i][12] = 1.0f;
    i = StatsGetMax(24, PARTICIPANTS);
    if (i >= 0 && StatsGet(24, i) > 3.0f) scores[i][13] = 1.0f;
    avg25 = StatsGetAverage(25, PARTICIPANTS);
    EACH_PLAYER(i) {
        if (avg25 > 0.0f && StatsGet(25, i) >= 20.0f) scores[i][14] = 1.0f;
    }
    avg32 = StatsGetAverage(32, PARTICIPANTS);
    EACH_PLAYER(i) {
        if (avg32 > 0.0f && StatsGet(32, i) >= 20.0f && StatsGet(32, i) / StatsGet(8, i) >= 0.04f) scores[i][15] = 1.0f;
    }
    i = StatsGetMax(33, PARTICIPANTS);
    if (i >= 0 && StatsGet(33, i) > 3.0f) {
        scores[i][16] = 1.0f;
        for (i = 0; i < lvnumplayers; i++) {
            if (gameframe * FRAME_SECONDS > 120.0f && StatsGet(33, i) < 1.0f) scores[i][18] = 1.0f;
        }
    }
    i = StatsGetMax(34, PARTICIPANTS);
    if (i >= 0 && StatsGet(34, i) > 2.0f) {
        scores[i][17] = 1.0f;
        for (i = 0; i < lvnumplayers; i++) {
            if (gameframe * FRAME_SECONDS > 120.0f && StatsGet(34, i) < 1.0f) scores[i][19] = 1.0f;
        }
    }
    avg46 = StatsGetAverage(46, PARTICIPANTS);
    EACH_PLAYER(i) {
        float value = matchstats[i].vals[46];
        float ratio = 0.0f;
        if (avg46 > 0.0f) ratio = value / avg46;
        if (ratio > 0.0f) scores[i][21] = (1.0f / ratio) * 0.5f;
    }
    avg59 = StatsGetAverage(46, PARTICIPANTS);
    for (i = 0; i < lvnumplayers; i++) {
        float value = matchstats[i].vals[46];
        float ratio = 0.0f;
        if (avg59 > 0.0f) ratio = value / avg59;
        if (ratio > 0.0f) scores[i][20] = (1.0f / ratio) * 65.0f * StatsGet(59, i);
    }
    avgAll = StatsGetAverage(46, PARTICIPANTS);
    EACH_PLAYER(i) avgAll += matchstats[i].vals[46];
    avgAll /= PARTICIPANTS;
    EACH_PLAYER(i) {
        float value = matchstats[i].vals[46];
        float score = 0.0f;
        if (avgAll > 0.0f) score = value / avgAll;
        scores[i][42] = scores[i][22] = score * 0.8f;
    }
    EACH_PLAYER(i) scores[i][23] = matchstats[i].vals[49] * 2.7f;
    for (i = 0; i < lvnumplayers; i++) scores[i][24] = matchstats[i].vals[51] * 1.2f;
    for (i = 0; i < lvnumplayers; i++) {
        if (StatsGet(53, i) > 0.1f) scores[i][25] = 1.0f;
    }
    if (lvnumplayers >= 2) {
        for (i = 0; i < lvnumplayers; i++) scores[i][27] = (1.0f - matchstats[i].vals[58]) * 1.2f;
    }
    for (i = 0; i < lvnumplayers; i++) {
        if (scores[i][27] >= 1.0f && StatsGet(0, i) > StatsGetAverage(0, PARTICIPANTS)) {
            scores[i][41] = scores[i][26] = 1.0f;
        }
    }
    for (i = 0; i < lvnumplayers; i++) scores[i][28] = matchstats[i].vals[55] * 15.0f;
    EACH_PLAYER(i) scores[i][37] = scores[i][29] = 1.0f / matchstats[i].vals[42] - 1.0f + 0.7f;
    EACH_PLAYER(i) scores[i][30] = (matchstats[i].vals[42] - 1.0f) * 0.5f + 0.7f;
    if (!(curgameparms.flags & 1)) {
        float high = 0.0f;
        j = -1;
        EACH_PLAYER(i) {
            if (matchstats[i].vals[40] > high) {
                high = matchstats[i].vals[40];
                j = i;
            }
        }
        if (j >= 0 && gameGetRankTeam(chrinfo[j].team)) scores[j][31] = 1.0f;
    }
    i = StatsGetMax(60, lvnumplayers);
    if (i >= 0 && StatsGet(60, i) >= 15.0f) scores[i][32] = 1.0f;
    if (curgameparms.gametype == 2) {
        i = StatsGetMax(38, PARTICIPANTS);
        if (i >= 0 && StatsGet(38, i) >= 4.0f) scores[i][33] = 1.0f;
    }
    if (curgameparms.gametype == 5 || curgameparms.gametype == 2) {
        int low;
        bestScore = -1;
        winner = -1;
        EACH_PLAYER(i) {
            if (matchstats[i].vals[39] >= bestScore) {
                bestScore = matchstats[i].vals[39];
                winner = i;
            }
        }
        if (bestScore >= 4) scores[winner][34] = 1.0f;
        low = 999999;
        j = -1;
        EACH_PLAYER(i) {
            if (matchstats[i].vals[39] <= low) {
                low = matchstats[i].vals[39];
                j = i;
            }
        }
        if (StatsGet(0, j) < StatsGetAverage(0, PARTICIPANTS)) scores[j][35] = 1.0f;
    }
    EACH_PLAYER(i) if (StatsGet(61, i) >= 5.0f) scores[i][36] = 1.0f;
    EACH_PLAYER(i) {
        if (StatsGet(0, i) >= 20.0f && PARTICIPANTS >= 3) {
            int count = 0;
            EACH_PLAYER(j) count += StatsGetChar(0, i, j);
            average = count / PARTICIPANTS;
            if (average > 0.0f) {
                EACH_PLAYER(j) {
                    if (StatsGetChar(0, i, j) / average > 3.0f) {
                        scores[i][39] = 1.0f;
                        if (StatsGet(1, j) > 20.0f && i < lvnumplayers) scores[j][38] = 1.0f;
                    }
                }
            }
        }
    }
    EACH_PLAYER(i) if (scores[i][39]) scores[i][38] = 0.0f;
    fastest = StatsGetMin(66, PARTICIPANTS);
    if (fastest >= 0 && lvnumplayers + numactivechars >= 4) scores[fastest][44] = 1.0f;
    i = StatsGetMax(67, PARTICIPANTS);
    if (i >= 0 && lvnumplayers + numactivechars >= 4 && StatsGet(67, i) > 25.0f) scores[i][46] = scores[i][45] = 1.0f;
    i = StatsGetMax(68, lvnumplayers);
    if (i >= 0 && StatsGet(68, i) > 4.0f && StatsGet(68, i) / StatsGet(0, i) > 0.3f) scores[i][47] = 1.0f;
    /* Fill each slot across all players before advancing to the next. */
    for (slot = 0; slot < 3; slot++) {
        for (i = 0; i < lvnumplayers; i++) {
            int tries = 0;
            medals[i][slot] = -1;
            if (gameframe * FRAME_SECONDS > 60.0f) {
                while (medals[i][slot] == -1 && tries < 24.0f) {
                    int candidate = newrnd() % 48;
                    if (scores[i][candidate] >= 1.0f) {
                        int used = 0;
                        for (k = 0; k <= slot; k++) {
                            if (k == slot) {
                                for (l = 0; l < i; l++) {
                                    if (medals[l][k] == candidate) used = 1;
                                }
                            } else {
                                for (l = 0; l < lvnumplayers; l++) {
                                    if (medals[l][k] == candidate) used = 1;
                                }
                            }
                        }
                        if (!used) {
                            switch (slot) {
                            case 0:
                                medals[i][0] = candidate;
                                break;
                            case 1:
                                if (medals[i][0] != -1) medals[i][slot] = candidate;
                                break;
                            case 2:
                                if (medals[i][0] != -1 && medals[i][1] != -1) medals[i][slot] = candidate;
                                break;
                            }
                        }
                    }
                    tries++;
                }
            }
            if (lvnumplayers + numactivechars == 1) {
                if (newrnd() % 10 == 0 && !slot) medals[i][0] = 43;
                else medals[i][slot] = -1;
            }
            if (medals[i][slot] == -1) {
#ifdef VERSION_US_1_1
                if (!slot) awards[i][slot] = (int)noAward;
                else awards[i][slot] = 0;
#else
                if (!slot) awards[i][slot] = languages[cur_language][770];
                else awards[i][slot] = 0;
#endif
            } else {
#ifdef VERSION_US_1_1
                awards[i][slot] = medaltext[medals[i][slot]];
#else
                awards[i][slot] = languages[cur_language][medaltext[medals[i][slot]]];
#endif
            }
        }
    }
    /* The original retains both empty scans before removing duplicate text. */
    for (i = 0; i < lvnumplayers; i++) {
        int medal;
        for (medal = 47; medal >= 0; medal--) {}
    }
    EACH_PLAYER(i) {}
    for (i = 0; i < lvnumplayers; i++) {
        if (awards[i][0] == awards[i][1] && awards[i][0]) awards[i][1] = 0;
        if (awards[i][1] == awards[i][2] && awards[i][1]) awards[i][2] = 0;
        if (awards[i][0] == awards[i][2] && awards[i][0]) awards[i][2] = 0;
    }
}



/**
 * Sets a match stat of a character.
 *
 * @param stat Stat number.
 * @param chr Character id.
 * @param val New value.
 * @note Ignored when the character id is out of range.
 */
void StatsSet(int stat, int chr, float val) {
    if (STATS_VALID_CHR(chr)) {
        matchstats[chr].vals[stat] = val;
    }
}

/**
 * Adds to a match stat of a character.
 *
 * @param stat Stat number.
 * @param chr Character id.
 * @param val Amount to add.
 * @note Ignored when the character id is out of range.
 */
void StatsAdd(int stat, int chr, float val) {
    if (STATS_VALID_CHR(chr)) {
        matchstats[chr].vals[stat] += val;
    }
}

/**
 * Reads a match stat of a character.
 *
 * @param stat Stat number.
 * @param chr Character id.
 * @return Value, or 0 when the character id is out of range.
 */
float StatsGet(int stat, int chr) {
    if (STATS_VALID_CHR(chr)) {
        return matchstats[chr].vals[stat];
    }
    return 0.0f;
}

/**
 * Reads a per gun stat of a character.
 *
 * @param stat Stat number.
 * @param chr Character id.
 * @param gun Gun number below 33.
 * @return Value, or 0 when an index is out of range.
 */
float StatsGetGun(int stat, int chr, int gun) {
    if (STATS_VALID_CHR(chr) && gun < 33) {
        return matchstats[chr].gunstats[gun][stat];
    }
    return 0.0f;
}

/**
 * Reads a stat of one character against another.
 *
 * @param stat Stat number.
 * @param chr Character id.
 * @param other Other character id.
 * @return Value, or 0 when an id is out of range.
 */
float StatsGetChar(int stat, int chr, int other) {
    if (STATS_VALID_CHR(chr) && STATS_VALID_CHR(other)) {
        return matchstats[chr].charstats[other][stat];
    }
    return 0.0f;
}

/**
 * Sets a per gun stat of a character.
 *
 * @param stat Stat number.
 * @param chr Character id.
 * @param gun Gun number below 33.
 * @param val New value.
 * @note Ignored when an index is out of range.
 */
void StatsSetGun(int stat, int chr, int gun, float val) {
    if (STATS_VALID_CHR(chr) && gun < 33) {
        matchstats[chr].gunstats[gun][stat] = val;
    }
}

/**
 * Adds to a per gun stat of a character.
 *
 * @param stat Stat number.
 * @param chr Character id.
 * @param gun Gun number below 33.
 * @param val Amount to add.
 * @note Ignored when an index is out of range.
 */
void StatsAddGun(int stat, int chr, int gun, float val) {
    if (STATS_VALID_CHR(chr) && gun < 33) {
        matchstats[chr].gunstats[gun][stat] += val;
    }
}

/**
 * Sets a stat of one character against another.
 *
 * @param stat Stat number.
 * @param chr Character id.
 * @param chr2 Other character id.
 * @param val New value.
 * @note Ignored when an id is out of range.
 */
void StatsSetChar(int stat, int chr, int chr2, float val) {
    if (STATS_VALID_CHR(chr) && STATS_VALID_CHR(chr2)) {
        matchstats[chr].charstats[chr2][stat] = val;
    }
}

/**
 * Adds to a stat of one character against another.
 *
 * @param stat Stat number.
 * @param chr Character id.
 * @param chr2 Other character id.
 * @param val Amount to add.
 * @note Ignored when an id is out of range.
 */
void StatsAddChar(int stat, int chr, int chr2, float val) {
    if (STATS_VALID_CHR(chr) && STATS_VALID_CHR(chr2)) {
        matchstats[chr].charstats[chr2][stat] += val;
    }
}

/**
 * Clears a lifetime stats record.
 *
 * @param stats Record to clear.
 */
void StatsLifeReset(LifeStats *stats) {
    int i;
    stats->unk00[0] = 0;
    stats->unk00[1] = 0;
    stats->unk00[2] = 0;
    stats->unk00[3] = 0;
    stats->unk00[4] = 0;
    stats->unk00[5] = 0;
    stats->unk00[6] = 0;
    stats->unk00[7] = 0;
    stats->unk00[8] = 0;
    stats->unk00[9] = 0;
    stats->unk00[10] = 0;
    stats->unk00[11] = 0;
    stats->unk00[12] = 0;
    stats->unk00[13] = 0;
    stats->unk00[14] = 0;
    stats->unk00[15] = 0;
    for (i = 0; i < 34; i++) {
        stats->unk40[i] = 0;
    }
    stats->unk150 = 0;
    stats->unk154 = 0;
    stats->unk158 = 0;
    for (i = 0; i < 48; i++) {
        stats->unk15c[i] = 0;
    }
}
extern int gameframe;
extern float StatsGetGun(int stat, int player, int gun);

/**
 * Adds the match stats of a player into a lifetime record.
 *
 * @param life Lifetime record to update.
 * @param player Player index.
 */
void StatsAddToLife(LifeStats *life, int player) {
    int i;
    int m;
    int j;

    life->unk00[1] += gameframe;
    life->unk00[2] += StatsGet(0, player);
    life->unk00[3] += StatsGet(1, player);
    if (StatsGet(5, player) > life->unk00[4]) {
        life->unk00[4] = StatsGet(5, player);
    }
    if (StatsGet(6, player) > life->unk00[5]) {
        life->unk00[5] = StatsGet(6, player);
    }
    if (StatsGet(7, player) > life->unk00[6]) {
        life->unk00[6] = StatsGet(7, player);
    }
    life->unk00[7] += StatsGet(8, player);
    life->unk00[8] += StatsGet(9, player);
    ((float *)life->unk00)[9] += StatsGet(13, player);
    ((float *)life->unk00)[10] += StatsGet(15, player);
    ((float *)life->unk00)[11] += StatsGet(16, player);
    ((float *)life->unk00)[12] += StatsGet(17, player);
    life->unk00[13] += StatsGet(23, player) - StatsGet(24, player);
    life->unk00[14] += StatsGet(24, player);
    life->unk00[15] += StatsGet(32, player);
    for (i = 0; i < 33; i++) {
        life->unk40[i] += StatsGetGun(0, player, i);
        life->unkc8[i] += StatsGetGun(3, player, i);
    }
    life->unk40[33] += StatsGet(62, player);
    life->unk14c += StatsGet(63, player);
    life->unk150 += StatsGet(64, player);
    *(float *)&life->unk158 += StatsGet(46, player);
    for (m = 0; m < 48; m++) {
        for (j = 0; j < 3; j++) {
            if (medals[player][j] == m &&
                (unsigned int)(curgameparms.gametype - 6) >= 2 &&
                !(curgameparms.flags & 0x20)) {
                life->unk15c[m] = 1;
            }
        }
    }
}
/**
 * Sums three lifetime records into one overall record.
 *
 * @param out Receives the sum.
 * @param lifeA First record.
 * @param lifeB Second record.
 * @param lifeC Third record.
 */
void StatsGetOverallLifestats(LifeStats *out, LifeStats *lifeA, LifeStats *lifeB, LifeStats *lifeC) {
    int i;
    int m;

    out->unk00[0] = lifeA->unk00[0] + lifeB->unk00[0] + lifeC->unk00[0];
    out->unk00[1] = lifeA->unk00[1] + lifeB->unk00[1] + lifeC->unk00[1];
    out->unk00[2] = lifeA->unk00[2] + lifeB->unk00[2] + lifeC->unk00[2];
    out->unk00[3] = lifeA->unk00[3] + lifeB->unk00[3] + lifeC->unk00[3];
    {
        int best = lifeC->unk00[4];
        if (lifeB->unk00[4] > best) {
            best = lifeB->unk00[4];
        }
        if (lifeA->unk00[4] > best) {
            best = lifeA->unk00[4];
        }
        out->unk00[4] = best;
    }
    {
        int best = lifeC->unk00[5];
        if (lifeB->unk00[5] > best) {
            best = lifeB->unk00[5];
        }
        if (lifeA->unk00[5] > best) {
            best = lifeA->unk00[5];
        }
        out->unk00[5] = best;
    }
    {
        int best = lifeC->unk00[6];
        if (lifeB->unk00[6] > best) {
            best = lifeB->unk00[6];
        }
        if (lifeA->unk00[6] > best) {
            best = lifeA->unk00[6];
        }
        out->unk00[6] = best;
    }
    out->unk00[7] = lifeA->unk00[7] + lifeB->unk00[7] + lifeC->unk00[7];
    out->unk00[8] = lifeA->unk00[8] + lifeB->unk00[8] + lifeC->unk00[8];
    ((float *)out->unk00)[9] = ((float *)lifeA->unk00)[9] + ((float *)lifeB->unk00)[9] + ((float *)lifeC->unk00)[9];
    out->unk00[13] = lifeA->unk00[13] + lifeB->unk00[13] + lifeC->unk00[13];
    ((float *)out->unk00)[10] = ((float *)lifeA->unk00)[10] + ((float *)lifeB->unk00)[10] + ((float *)lifeC->unk00)[10];
    out->unk00[14] = lifeA->unk00[14] + lifeB->unk00[14] + lifeC->unk00[14];
    ((float *)out->unk00)[11] = ((float *)lifeA->unk00)[11] + ((float *)lifeB->unk00)[11] + ((float *)lifeC->unk00)[11];
    out->unk00[15] = lifeA->unk00[15] + lifeB->unk00[15] + lifeC->unk00[15];
    ((float *)out->unk00)[12] = ((float *)lifeA->unk00)[12] + ((float *)lifeB->unk00)[12] + ((float *)lifeC->unk00)[12];
    for (i = 0; i < 34; i++) {
        out->unk40[i] = lifeA->unk40[i] + lifeB->unk40[i] + lifeC->unk40[i];
        out->unkc8[i] = lifeA->unkc8[i] + lifeB->unkc8[i] + lifeC->unkc8[i];
    }
    *(float *)&out->unk158 = *(float *)&lifeA->unk158 + *(float *)&lifeB->unk158 + *(float *)&lifeC->unk158;
    out->unk150 = -1;
    out->unk154 = -1;
    for (m = 0; m < 48; m++) {
        out->unk15c[m] = lifeB->unk15c[m];
    }
}
/**
 * Gets one of the awards a player won.
 *
 * @param player Player index below 4.
 * @param slot Award slot below 3.
 * @return Award id, or 0 when out of range.
 */
int StatsGetAward(int player, int slot) {
    if (player < 4 && slot < 3) {
        return awards[player][slot];
    }
    return 0;
}

/**
 * Counts the awards a player won.
 *
 * @param player Player index below 4.
 * @return Number of awards, up to 3.
 */
int StatsGetNumAwards(int player) {
    int n = 0;
    int i;
    if (player < 4) {
        for (i = 0; i < 3; i++) {
            if (awards[player][i]) {
                n++;
            }
        }
    }
    return n;
}

__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");
