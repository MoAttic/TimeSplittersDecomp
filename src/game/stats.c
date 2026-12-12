/* TimeSplitters (USA) v2.00, game/stats.c. */

typedef struct {
    float vals[69];
    float gunstats[33][5];
    float charstats[14][6];
    int unk4f8;
    int pad4fc[20];
    int unk54c;
    int unk550;
    float unk554;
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
/* StatsCalc supplies the next two .lit4 words. */
__asm__(".include \"asm/data/game/stats.c.0/lit4.0000_0008.s\"");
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

void StatsReset(void) {
    int i;
    for (i = 0; i < 14; i++) {
        StatsResetStruct(&matchstats[i]);
        matchstats[i].unk4f8 = 0;
        matchstats[i].unk54c = 0;
        matchstats[i].unk554 = -100.0f;
        matchstats[i].unk550 = 0;
    }
}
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

void StatsRestart(void) {
    StatsReset();
}

void StatsTick(void) {
    joyBut(0);
    /* Preserve the original call and return sequence. */
    __asm__ volatile ("" ::: "memory");
}
__asm__(".include \"asm/fn/StatsKillMade.s\"");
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
float StatsGetAverage(int stat, int count) {
    float sum = 0.0f;
    int i;
    for (i = 0; i < count; i++) {
        sum += StatsGet(stat, i);
    }
    /* Keep the division in the shared return path. */
    __asm__ volatile ("" ::: "memory");
    return sum / count;
}
extern int gameframe;
extern int lvnumplayers;
extern int numactivechars;
void StatsSet(int stat, int chr, float val);
float StatsGetGun(int stat, int chr, int gun);

void StatsCalc(void) {
#ifdef VERSION_EU
    float minutes = gameframe * (1.0f / 50.0f);
#else
    float minutes = gameframe * (1.0f / 60.0f);
#endif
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
__asm__(".include \"asm/data/game/stats.c.0/lit4.0010_0058.s\"");
__asm__(".include \"asm/fn/StatsCalcMedals.s\"");

#define STATS_VALID_CHR(c) ((c) < 14 && ((curgameparms.gametype != 6 && curgameparms.gametype != 7 && !(curgameparms.flags & 0x20)) ? ((c) < lvnumplayers + numactivechars) : ((c) < 4)))

void StatsSet(int stat, int chr, float val) {
    if (STATS_VALID_CHR(chr)) {
        matchstats[chr].vals[stat] = val;
    }
}

void StatsAdd(int stat, int chr, float val) {
    if (STATS_VALID_CHR(chr)) {
        matchstats[chr].vals[stat] += val;
    }
}

float StatsGet(int stat, int chr) {
    if (STATS_VALID_CHR(chr)) {
        return matchstats[chr].vals[stat];
    }
    return 0.0f;
}

float StatsGetGun(int stat, int chr, int gun) {
    if (STATS_VALID_CHR(chr) && gun < 33) {
        return matchstats[chr].gunstats[gun][stat];
    }
    return 0.0f;
}

float StatsGetChar(int stat, int chr, int other) {
    if (STATS_VALID_CHR(chr) && STATS_VALID_CHR(other)) {
        return matchstats[chr].charstats[other][stat];
    }
    return 0.0f;
}

void StatsSetGun(int stat, int chr, int gun, float val) {
    if (STATS_VALID_CHR(chr) && gun < 33) {
        matchstats[chr].gunstats[gun][stat] = val;
    }
}

void StatsAddGun(int stat, int chr, int gun, float val) {
    if (STATS_VALID_CHR(chr) && gun < 33) {
        matchstats[chr].gunstats[gun][stat] += val;
    }
}

void StatsSetChar(int stat, int chr, int chr2, float val) {
    if (STATS_VALID_CHR(chr) && STATS_VALID_CHR(chr2)) {
        matchstats[chr].charstats[chr2][stat] = val;
    }
}

void StatsAddChar(int stat, int chr, int chr2, float val) {
    if (STATS_VALID_CHR(chr) && STATS_VALID_CHR(chr2)) {
        matchstats[chr].charstats[chr2][stat] += val;
    }
}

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
extern int medals[4][3];
extern float StatsGetGun(int stat, int player, int gun);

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
void StatsGetOverallLifestats(LifeStats *out, LifeStats *s1, LifeStats *s2, LifeStats *s3) {
    int i;
    int m;

    out->unk00[0] = s1->unk00[0] + s2->unk00[0] + s3->unk00[0];
    out->unk00[1] = s1->unk00[1] + s2->unk00[1] + s3->unk00[1];
    out->unk00[2] = s1->unk00[2] + s2->unk00[2] + s3->unk00[2];
    out->unk00[3] = s1->unk00[3] + s2->unk00[3] + s3->unk00[3];
    {
        int best = s3->unk00[4];
        if (s2->unk00[4] > best) {
            best = s2->unk00[4];
        }
        if (s1->unk00[4] > best) {
            best = s1->unk00[4];
        }
        out->unk00[4] = best;
    }
    {
        int best = s3->unk00[5];
        if (s2->unk00[5] > best) {
            best = s2->unk00[5];
        }
        if (s1->unk00[5] > best) {
            best = s1->unk00[5];
        }
        out->unk00[5] = best;
    }
    {
        int best = s3->unk00[6];
        if (s2->unk00[6] > best) {
            best = s2->unk00[6];
        }
        if (s1->unk00[6] > best) {
            best = s1->unk00[6];
        }
        out->unk00[6] = best;
    }
    out->unk00[7] = s1->unk00[7] + s2->unk00[7] + s3->unk00[7];
    out->unk00[8] = s1->unk00[8] + s2->unk00[8] + s3->unk00[8];
    ((float *)out->unk00)[9] = ((float *)s1->unk00)[9] + ((float *)s2->unk00)[9] + ((float *)s3->unk00)[9];
    out->unk00[13] = s1->unk00[13] + s2->unk00[13] + s3->unk00[13];
    ((float *)out->unk00)[10] = ((float *)s1->unk00)[10] + ((float *)s2->unk00)[10] + ((float *)s3->unk00)[10];
    out->unk00[14] = s1->unk00[14] + s2->unk00[14] + s3->unk00[14];
    ((float *)out->unk00)[11] = ((float *)s1->unk00)[11] + ((float *)s2->unk00)[11] + ((float *)s3->unk00)[11];
    out->unk00[15] = s1->unk00[15] + s2->unk00[15] + s3->unk00[15];
    ((float *)out->unk00)[12] = ((float *)s1->unk00)[12] + ((float *)s2->unk00)[12] + ((float *)s3->unk00)[12];
    for (i = 0; i < 34; i++) {
        out->unk40[i] = s1->unk40[i] + s2->unk40[i] + s3->unk40[i];
        out->unkc8[i] = s1->unkc8[i] + s2->unkc8[i] + s3->unkc8[i];
    }
    *(float *)&out->unk158 = *(float *)&s1->unk158 + *(float *)&s2->unk158 + *(float *)&s3->unk158;
    out->unk150 = -1;
    out->unk154 = -1;
    for (m = 0; m < 48; m++) {
        out->unk15c[m] = s2->unk15c[m];
    }
}
int StatsGetAward(int player, int slot) {
    if (player < 4 && slot < 3) {
        return awards[player][slot];
    }
    return 0;
}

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
