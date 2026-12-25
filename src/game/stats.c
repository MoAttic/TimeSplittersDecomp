/* TimeSplitters (USA) v2.00, game/stats.c. */
#include "../../include/boss.h"
#include "../../include/enemy.h"
#include "../../include/stats_layout.h"
#include "../../include/stats.h"
#include "../../include/game.h"
#include "../../include/lv.h"



void statsReset(void);
void statsResetStruct(PlayerStats *s);
void statsAdd(int stat, int chr, float val);
float statsGetStat(int stat, int player);
int joyBut(int player);

#ifdef VERSION_US_1_1
/** A medal name: US 1.1 stores the English string itself. */
#define MEDAL(id, english) ((int)(english))
/** Element type of the medal name table: a string address. */
#define MEDAL_TEXT int
#else
/** A medal name: later builds store the string table id. */
#define MEDAL(id, english) (id)
/** Element type of the medal name table: a string table id. */
#define MEDAL_TEXT short
#endif

/** Name of each of the 48 medals, indexed by medal number. */
MEDAL_TEXT medaltext[48] = {
    MEDAL(717, "Most Lethal"), MEDAL(718, "Most Losses"), MEDAL(719, "Lemming Award"),
    MEDAL(720, "Most Professional"), MEDAL(721, "Multi Kill"), MEDAL(722, "Longest Spree"),
    MEDAL(723, "Most Effective"), MEDAL(724, "Pathetic Shot"), MEDAL(725, "Maniac"),
    MEDAL(726, "Brain Surgeon"), MEDAL(727, "Fists of Fury"), MEDAL(728, "Glass Jaw"),
    MEDAL(729, "Decapitator"), MEDAL(730, "Fists of Steel"), MEDAL(731, "Betrayer"),
    MEDAL(732, "Vandalism Award"), MEDAL(733, "Hypochondriac"), MEDAL(734, "AC -10 Award"),
    MEDAL(735, "Where's the Health?"), MEDAL(736, "Where's the Armor?"), MEDAL(737, "Hoarder"),
    MEDAL(738, "Sloth"), MEDAL(739, "Most Frantic"), MEDAL(740, "Backpeddler"), MEDAL(741, "Sidestepper"),
    MEDAL(742, "Ledgehopper"), MEDAL(743, "Most Sneaky"), MEDAL(744, "Most Cowardly"), MEDAL(745, "Dodger"),
    MEDAL(746, "Most Outgunned"), MEDAL(747, "Best Equipped"), MEDAL(748, "Unlucky to Lose"),
    MEDAL(749, "Weapons Expert"), MEDAL(750, "Porter"), MEDAL(751, "Bag Man"), MEDAL(752, "Most Useless"),
    MEDAL(753, "Ricochet King"), MEDAL(754, "Underequipped"), MEDAL(755, "Victim"), MEDAL(756, "Bully"),
    MEDAL(757, "Most Peaceful"), MEDAL(758, "Most Dishonorable"), MEDAL(759, "Most Manic"),
    MEDAL(760, "Cartographer?"), MEDAL(761, "Shortest Innings"), MEDAL(762, "Longest Innings"),
    MEDAL(763, "Survivor"), MEDAL(764, "Marksmanship Award")
};
/** Match stats of the 14 characters. */
PlayerStats matchstats[14] = { { { 0 } } };
/** Text of the up to three medals handed to each of the four players. */
int awards[4][3] = { { 0 } };
/** Medal number of the up to three medals handed to each of the four players. */
int medals[4][3] = { { 0 } };

/** The largest float, twice: the start values of a shortest life and of a minimum search. */
const float statsFloatLimits[2] = { 3.40282347e+38f, 3.40282347e+38f };
#ifdef VERSION_US_1_1
/** Medal text of a player who earned none. */
char noAward[] = "None\n";
#endif


/**
 * Clears the match stats of all 14 characters.
 *
 * @behavior Clears each record and its kill streak state.
 */
void statsReset(void) {
    int i;
    for (i = 0; i < 14; i++) {
        statsResetStruct(&matchstats[i]);
        matchstats[i].streak = 0;
        matchstats[i].cursor = 0;
        matchstats[i].last = -100.0f;
        matchstats[i].chain = 0;
    }
}
/**
 * Zeroes the counters of one match stats record.
 *
 * @behavior Zeroes the plain, per gun and per character stats, then sets stat 66, the shortest
 *   life, to the largest float. The kill streak fields are left.
 * @param s Record to clear.
 */
void statsResetStruct(PlayerStats *s) {
    int i;
    int j;
    for (i = 0; i < 69; i++)
        s->vals[i] = 0.0f;
    s->vals[66] = statsFloatLimits[0];
    for (i = 0; i < 33; i++)
        for (j = 0; j < 5; j++)
            s->gunstats[i][j] = 0.0f;
    for (i = 0; i < 14; i++)
        for (j = 0; j < 6; j++)
            s->charstats[i][j] = 0.0f;
}

/**
 * Clears the match stats for a restart.
 *
 * @behavior Calls statsReset.
 */
void statsRestart(void) {
    statsReset();
}

/**
 * Reads the held buttons of the first player and changes nothing.
 *
 * @behavior Calls joyBut for player 0.
 * @return The held button mask.
 */
int statsTick(void) {
    return joyBut(0);
}
#define STATS_VALID_CHR(c) ((c) < 14 && ((curgameparms.gametype != 6 && curgameparms.gametype != 7 && !(curgameparms.flags & 0x20)) ? ((c) < lvnumplayers + numactivechars) : ((c) < 4)))

void statsAddChar(int stat, int chr, int chr2, float val);
void statsAddGun(int stat, int chr, int gun, float val);
void statsSet(int stat, int chr, float val);
#ifdef VERSION_EU
#define FRAME_SECONDS (1.0f / 50.0f)
#else
#define FRAME_SECONDS (1.0f / 60.0f)
#endif

/**
 * Records one death in the stats of the victim and the killer.
 *
 * @behavior Counts kills, deaths and suicides, updates the kill streak, the most kills in 3
 *   seconds and the chain of kills 2 seconds apart, and closes the life of the victim.
 * @param from Character record of the killer, or null for none.
 * @param to Character record of the victim. It MUST NOT be null.
 * @note Characters are valid below 14, and in story, challenge and Last Stand only below 4.
 */
void statsKillMade(int *from, int *to) {
    int i, index, count;
    float latest;
    statsAdd(1, *to, 1.0f);
    if (from) {
        statsAdd(0, *from, 1.0f);
        statsAddChar(1, *to, *from, 1.0f);
        statsAddChar(0, *from, *to, 1.0f);
        statsAddGun(1, *from, from[65], 1.0f);
        if (to[2] == 2)
            statsAdd(64, *from, 1.0f);
    }
    if (STATS_VALID_CHR(*to)) {
        matchstats[*to].streak = 0;
        matchstats[*to].chain = 0;
        matchstats[*to].cursor = 0;
    }
    if (from == to) {
        statsAdd(2, *to, 1.0f);
    } else {
        statsAdd(4, *to, 1.0f);
        if (from) {
            statsAdd(3, *from, 1.0f);
            if (STATS_VALID_CHR(*from)) {
                if (matchstats[*from].streak) {
                    matchstats[*from].cursor = (matchstats[*from].cursor + 1) % 20;
                }
                matchstats[*from].times[matchstats[*from].cursor] = gameframe * FRAME_SECONDS;
                matchstats[*from].streak++;
                if (matchstats[*from].streak > matchstats[*from].vals[5]) {
                    statsSet(5, *from, matchstats[*from].streak);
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
                    statsSet(6, *from, count);
                if (!matchstats[*from].chain)
                    matchstats[*from].chain = 1;
                if (gameframe * FRAME_SECONDS < matchstats[*from].last + 2.0f)
                    matchstats[*from].chain++;
                if (matchstats[*from].chain > statsGetStat(7, *from))
                    statsSet(7, *from, matchstats[*from].chain);
                matchstats[*from].last = gameframe * FRAME_SECONDS;
            }
        }
    }
    if (STATS_VALID_CHR(*to)) {
        if (statsGetStat(65, *to) < statsGetStat(66, *to))
            statsSet(66, *to, statsGetStat(65, *to));
        if (statsGetStat(65, *to) > statsGetStat(67, *to))
            statsSet(67, *to, statsGetStat(65, *to));
        statsSet(65, *to, 0.0f);
    }
}

/**
 * Counts a hit by the body part struck.
 *
 * @behavior Parts 0 to 2 add to stat 15 of the shooter, 3 to 10 to stat 16, 11 to stat 13 and 12
 *   to 17 to stat 17. Part 11 also adds to stat 27 of the target.
 * @param chr_from Shooter record, or null.
 * @param chr_to Target record. It MUST NOT be null for part 11.
 * @param part Body part number, 0 through 17. Others are ignored.
 */
void statsBodyPartHit(int *chr_from, int *chr_to, int part) {
    switch (part) {
    case 0:
    case 1:
    case 2:
        if (chr_from) {
            statsAdd(15, *chr_from, 1.0f);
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
            statsAdd(16, *chr_from, 1.0f);
        }
        break;
    case 11:
        if (chr_from) {
            statsAdd(13, *chr_from, 1.0f);
        }
        statsAdd(27, *chr_to, 1.0f);
        break;
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
        if (chr_from) {
            statsAdd(17, *chr_from, 1.0f);
        }
        break;
    }
}
/**
 * Finds the character with the highest value of a stat.
 *
 * @behavior Compares the first count characters. Ties keep the lowest index.
 * @param stat Stat number, 0 through 68. It is not checked.
 * @param count Number of characters to compare.
 * @return Its index, or -1 when no value is above -1.
 */
int statsGetMax(int stat, int count) {
    int bestidx = -1;
    float best = -1.0f;
    int i;
    for (i = 0; i < count; i++) {
        if (statsGetStat(stat, i) > best) {
            bestidx = i;
            best = statsGetStat(stat, i);
        }
    }
    return bestidx;
}
/**
 * Finds the character with the lowest value of a stat.
 *
 * @behavior Compares the first count characters. Ties keep the lowest index.
 * @param stat Stat number, 0 through 68. It is not checked.
 * @param count Number of characters to compare.
 * @return Its index, or -1 when no value is below statsFloatLimits[1].
 */
int statsGetMin(int stat, int count) {
    int bestidx = -1;
    float best = statsFloatLimits[1];
    int i;
    for (i = 0; i < count; i++) {
        if (statsGetStat(stat, i) < best) {
            bestidx = i;
            best = statsGetStat(stat, i);
        }
    }
    return bestidx;
}
/**
 * Averages a stat over the first characters.
 *
 * @behavior Sums the stat and divides by count. No side effects.
 * @param stat Stat number, 0 through 68. It is not checked.
 * @param count Number of characters. It MUST NOT be 0.
 * @return The mean.
 */
float statsGetAverage(int stat, int count) {
    float sum = 0.0f;
    int i;
    for (i = 0; i < count; i++) {
        sum += statsGetStat(stat, i);
    }
    /* Keep the division in the shared return path. */
    return sum / count;
}
float statsGetGun(int stat, int chr, int gun);

/**
 * Derives the rates of the match stats from the raw counts.
 *
 * @behavior For each participant writes accuracy and hit ratios, the most used gun with its use
 *   and share, and a per second rate of gun stat 4.
 */
void statsCalc(void) {
    float minutes = gameframe * FRAME_SECONDS;
    int i;
    if (minutes == 0.0f) {
        minutes = 0.1f;
    }
    for (i = 0; (curgameparms.gametype != 6 && curgameparms.gametype != 7 && !(curgameparms.flags & 0x20))
                    ? i < lvnumplayers + numactivechars
                    : i < 4;
         i++) {
        if (statsGetStat(8, i) != 0.0f) {
            statsSet(10, i, statsGetStat(9, i) / statsGetStat(8, i));
            statsSet(11, i, (statsGetStat(8, i) - statsGetStat(9, i)) / statsGetStat(8, i));
        } else {
            statsSet(10, i, 0.0f);
            statsSet(11, i, 1.0f);
        }
        if (statsGetStat(9, i) != 0.0f) {
            statsSet(18, i, statsGetStat(13, i) / statsGetStat(9, i));
            statsSet(19, i, statsGetStat(15, i) / statsGetStat(9, i));
            statsSet(20, i, statsGetStat(16, i) / statsGetStat(9, i));
            statsSet(21, i, statsGetStat(17, i) / statsGetStat(9, i));
            statsSet(22, i, statsGetStat(12, i) / statsGetStat(9, i));
        } else {
            statsSet(18, i, 0.0f);
            statsSet(19, i, 0.0f);
            statsSet(20, i, 0.0f);
            statsSet(21, i, 0.0f);
            statsSet(22, i, 0.0f);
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
            if (statsGetGun(3, i, g) > best) {
                bestgun = g;
                bestval = statsGetGun(0, i, g);
                best = statsGetGun(3, i, g);
            }
            total += statsGetGun(4, i, g);
        }
        if (statsGetStat(63, i) > best) {
            best = statsGetStat(63, i);
            bestgun = 33;
            bestval = statsGetStat(62, i);
        }
        statsSet(43, i, bestgun);
        statsSet(44, i, bestval);
        if (statsGetStat(8, i) > 0.0f) {
            statsSet(45, i, (float)bestval / statsGetStat(8, i));
        } else {
            statsSet(45, i, 0.0f);
        }
        statsSet(59, i, total / minutes);
    }
}

float statsGetChar(int, int, int);
void statsSetChar(int, int, int, float);
#define INDIVIDUAL (curgameparms.gametype != 6 && curgameparms.gametype != 7 && !(curgameparms.flags & 0x20))
#define PARTICIPANTS (INDIVIDUAL ? lvnumplayers + numactivechars : 4)
#define EACH_PLAYER(i) for (i = 0; INDIVIDUAL ? i < lvnumplayers + numactivechars : i < 4; i++)




#include "../../include/challenge.h"
int gameGetRankTeam(int team);
unsigned int newrnd(void);
/**
 * Scores the characters and hands each human player up to three medals.
 *
 * @behavior Does nothing in story, challenge and Last Stand. After over 60 seconds it draws
 *   unused medals at random from those each player qualifies for and stores their ids and texts.
 * @note With a single character in the match the only medal possible is 43, drawn one time in
 *   ten.
 */
void statsCalcMedals(void) {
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
            statsSetChar(5, i, j, statsGetChar(4, i, j) / seconds);
        }
        if (statsGetStat(47, i)) {
            statsSet(49, i, statsGetStat(48, i) / statsGetStat(47, i));
            statsSet(51, i, statsGetStat(50, i) / statsGetStat(47, i));
        } else {
            statsSet(49, i, 0.0f);
            statsSet(51, i, 0.0f);
        }
        statsSet(53, i, statsGetStat(52, i) / seconds);
        statsSet(55, i, statsGetStat(54, i) / seconds);
        statsSet(57, i, statsGetStat(56, i) / seconds);
    }
    EACH_PLAYER(j) {
        weighted[j] = 0.0f;
        for (g = 0; g < 33; g++) {
            weighted[j] += (statsGetGun(3, j, g) / seconds) * (1.0f - guncombos[g][0] / 100.0f);
        }
        total += weighted[j];
    }
    EACH_PLAYER(j) {
        float value = 0.0f;
        if (total != 0.0f) value = weighted[j] / (total / PARTICIPANTS);
        statsSet(42, j, value);
    }
    EACH_PLAYER(i) statsSet(58, i, 0.0f);
    for (i = 0; i < lvnumplayers; i++) {
        for (j = 0; j < lvnumplayers; j++) {
            statsAdd(58, i, statsGetChar(5, j, i));
        }
    }
    EACH_PLAYER(i) {
        for (k = 47; k >= 0; k--) scores[i][k] = 0.0f;
    }
    i = statsGetMax(0, PARTICIPANTS);
    if (i >= 0 && statsGetStat(0, i) > 15.0f) scores[i][0] = 1.0f;
    i = statsGetMax(1, PARTICIPANTS);
    if (i >= 0 && statsGetStat(1, i) > 10.0f) scores[i][1] = 1.0f;
    EACH_PLAYER(i) if (!statsGetStat(0, i)) scores[i][40] = 1.0f;
    i = statsGetMax(2, lvnumplayers);
    if (i >= 0 && statsGetStat(2, i) > 4.0f) scores[i][2] = 1.0f;
    EACH_PLAYER(i) if (matchstats[i].vals[5] >= 7.0f) scores[i][3] = 1.0f;
    EACH_PLAYER(i) if (matchstats[i].vals[6] >= 4.0f) scores[i][4] = 1.0f;
    EACH_PLAYER(i) if (matchstats[i].vals[7] > 10.0f) scores[i][5] = 1.0f;
    i = statsGetMax(10, lvnumplayers);
    if (i >= 0 && statsGetStat(8, i) > 20.0f && statsGetStat(10, i) > 0.7f) scores[i][6] = 1.0f;
    i = statsGetMax(11, lvnumplayers);
    if (i >= 0 && statsGetStat(8, i) > 20.0f && statsGetStat(11, i) > 0.7f) scores[i][7] = 1.0f;
    i = statsGetMax(22, lvnumplayers);
    if (i >= 0 && statsGetStat(8, i) > 30.0f && statsGetStat(22, i) > 0.1f) scores[i][8] = 1.0f;
    i = statsGetMax(13, lvnumplayers);
    if (i >= 0 && statsGetStat(8, i) > 15.0f && statsGetStat(18, i) > 0.1f) scores[i][9] = 1.0f;
    i = statsGetMax(14, PARTICIPANTS);
    if (i >= 0 && statsGetStat(14, i) > 6.0f) scores[i][10] = 1.0f;
    i = statsGetMax(28, PARTICIPANTS);
    if (i >= 0 && statsGetStat(28, i) > 6.0f) scores[i][11] = 1.0f;
    i = statsGetMax(23, PARTICIPANTS);
    if (i >= 0 && statsGetStat(23, i) > 5.0f) scores[i][12] = 1.0f;
    i = statsGetMax(24, PARTICIPANTS);
    if (i >= 0 && statsGetStat(24, i) > 3.0f) scores[i][13] = 1.0f;
    avg25 = statsGetAverage(25, PARTICIPANTS);
    EACH_PLAYER(i) {
        if (avg25 > 0.0f && statsGetStat(25, i) >= 20.0f) scores[i][14] = 1.0f;
    }
    avg32 = statsGetAverage(32, PARTICIPANTS);
    EACH_PLAYER(i) {
        if (avg32 > 0.0f && statsGetStat(32, i) >= 20.0f && statsGetStat(32, i) / statsGetStat(8, i) >= 0.04f) scores[i][15] = 1.0f;
    }
    i = statsGetMax(33, PARTICIPANTS);
    if (i >= 0 && statsGetStat(33, i) > 3.0f) {
        scores[i][16] = 1.0f;
        for (i = 0; i < lvnumplayers; i++) {
            if (gameframe * FRAME_SECONDS > 120.0f && statsGetStat(33, i) < 1.0f) scores[i][18] = 1.0f;
        }
    }
    i = statsGetMax(34, PARTICIPANTS);
    if (i >= 0 && statsGetStat(34, i) > 2.0f) {
        scores[i][17] = 1.0f;
        for (i = 0; i < lvnumplayers; i++) {
            if (gameframe * FRAME_SECONDS > 120.0f && statsGetStat(34, i) < 1.0f) scores[i][19] = 1.0f;
        }
    }
    avg46 = statsGetAverage(46, PARTICIPANTS);
    EACH_PLAYER(i) {
        float value = matchstats[i].vals[46];
        float ratio = 0.0f;
        if (avg46 > 0.0f) ratio = value / avg46;
        if (ratio > 0.0f) scores[i][21] = (1.0f / ratio) * 0.5f;
    }
    avg59 = statsGetAverage(46, PARTICIPANTS);
    for (i = 0; i < lvnumplayers; i++) {
        float value = matchstats[i].vals[46];
        float ratio = 0.0f;
        if (avg59 > 0.0f) ratio = value / avg59;
        if (ratio > 0.0f) scores[i][20] = (1.0f / ratio) * 65.0f * statsGetStat(59, i);
    }
    avgAll = statsGetAverage(46, PARTICIPANTS);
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
        if (statsGetStat(53, i) > 0.1f) scores[i][25] = 1.0f;
    }
    if (lvnumplayers >= 2) {
        for (i = 0; i < lvnumplayers; i++) scores[i][27] = (1.0f - matchstats[i].vals[58]) * 1.2f;
    }
    for (i = 0; i < lvnumplayers; i++) {
        if (scores[i][27] >= 1.0f && statsGetStat(0, i) > statsGetAverage(0, PARTICIPANTS)) {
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
    i = statsGetMax(60, lvnumplayers);
    if (i >= 0 && statsGetStat(60, i) >= 15.0f) scores[i][32] = 1.0f;
    if (curgameparms.gametype == 2) {
        i = statsGetMax(38, PARTICIPANTS);
        if (i >= 0 && statsGetStat(38, i) >= 4.0f) scores[i][33] = 1.0f;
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
        if (statsGetStat(0, j) < statsGetAverage(0, PARTICIPANTS)) scores[j][35] = 1.0f;
    }
    EACH_PLAYER(i) if (statsGetStat(61, i) >= 5.0f) scores[i][36] = 1.0f;
    EACH_PLAYER(i) {
        if (statsGetStat(0, i) >= 20.0f && PARTICIPANTS >= 3) {
            int count = 0;
            EACH_PLAYER(j) count += statsGetChar(0, i, j);
            average = count / PARTICIPANTS;
            if (average > 0.0f) {
                EACH_PLAYER(j) {
                    if (statsGetChar(0, i, j) / average > 3.0f) {
                        scores[i][39] = 1.0f;
                        if (statsGetStat(1, j) > 20.0f && i < lvnumplayers) scores[j][38] = 1.0f;
                    }
                }
            }
        }
    }
    EACH_PLAYER(i) if (scores[i][39]) scores[i][38] = 0.0f;
    fastest = statsGetMin(66, PARTICIPANTS);
    if (fastest >= 0 && lvnumplayers + numactivechars >= 4) scores[fastest][44] = 1.0f;
    i = statsGetMax(67, PARTICIPANTS);
    if (i >= 0 && lvnumplayers + numactivechars >= 4 && statsGetStat(67, i) > 25.0f) scores[i][46] = scores[i][45] = 1.0f;
    i = statsGetMax(68, lvnumplayers);
    if (i >= 0 && statsGetStat(68, i) > 4.0f && statsGetStat(68, i) / statsGetStat(0, i) > 0.3f) scores[i][47] = 1.0f;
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
 * @behavior Writes the value, or nothing when chr is above the limit.
 * @param stat Stat number, 0 through 68. It is not checked.
 * @param chr Character index. A negative one is not rejected.
 * @param val New value.
 * @note Characters are valid below 14, and in story, challenge and Last Stand only below 4.
 */
void statsSet(int stat, int chr, float val) {
    if (STATS_VALID_CHR(chr)) {
        matchstats[chr].vals[stat] = val;
    }
}

/**
 * Adds to a match stat of a character.
 *
 * @behavior Adds the value, or nothing when chr is above the limit.
 * @param stat Stat number, 0 through 68. It is not checked.
 * @param chr Character index. A negative one is not rejected.
 * @param val Amount to add.
 * @note Characters are valid below 14, and in story, challenge and Last Stand only below 4.
 */
void statsAdd(int stat, int chr, float val) {
    if (STATS_VALID_CHR(chr)) {
        matchstats[chr].vals[stat] += val;
    }
}

/**
 * Reads a match stat of a character.
 *
 * @behavior No side effects.
 * @param stat Stat number, 0 through 68. It is not checked.
 * @param chr Character index. A negative one is not rejected.
 * @return The value, or 0 when chr is above the limit.
 * @note Characters are valid below 14, and in story, challenge and Last Stand only below 4.
 */
float statsGetStat(int stat, int chr) {
    if (STATS_VALID_CHR(chr)) {
        return matchstats[chr].vals[stat];
    }
    return 0.0f;
}

/**
 * Reads a per gun match stat of a character.
 *
 * @behavior No side effects.
 * @param stat Gun stat, 0 through 4.
 * @param chr Character index. A negative one is not rejected.
 * @param gun Gun number below 33.
 * @return The value, or 0 when chr or gun is above its limit.
 * @note Characters are valid below 14, and in story, challenge and Last Stand only below 4.
 */
float statsGetGun(int stat, int chr, int gun) {
    if (STATS_VALID_CHR(chr) && gun < 33) {
        return matchstats[chr].gunstats[gun][stat];
    }
    return 0.0f;
}

/**
 * Reads a match stat of one character against another.
 *
 * @behavior No side effects.
 * @param stat Pair stat, 0 through 5.
 * @param chr Character index. A negative one is not rejected.
 * @param other Other character index, with the same limit as chr.
 * @return The value, or 0 when an index is above the limit.
 * @note Characters are valid below 14, and in story, challenge and Last Stand only below 4.
 */
float statsGetChar(int stat, int chr, int other) {
    if (STATS_VALID_CHR(chr) && STATS_VALID_CHR(other)) {
        return matchstats[chr].charstats[other][stat];
    }
    return 0.0f;
}

/**
 * Sets a per gun match stat of a character.
 *
 * @behavior Writes the value, or nothing when chr or gun is above its limit.
 * @param stat Gun stat, 0 through 4.
 * @param chr Character index. A negative one is not rejected.
 * @param gun Gun number below 33.
 * @param val New value.
 * @note Characters are valid below 14, and in story, challenge and Last Stand only below 4.
 */
void statsSetGun(int stat, int chr, int gun, float val) {
    if (STATS_VALID_CHR(chr) && gun < 33) {
        matchstats[chr].gunstats[gun][stat] = val;
    }
}

/**
 * Adds to a per gun match stat of a character.
 *
 * @behavior Adds the value, or nothing when chr or gun is above its limit.
 * @param stat Gun stat, 0 through 4.
 * @param chr Character index. A negative one is not rejected.
 * @param gun Gun number below 33.
 * @param val Amount to add.
 * @note Characters are valid below 14, and in story, challenge and Last Stand only below 4.
 */
void statsAddGun(int stat, int chr, int gun, float val) {
    if (STATS_VALID_CHR(chr) && gun < 33) {
        matchstats[chr].gunstats[gun][stat] += val;
    }
}

/**
 * Sets a match stat of one character against another.
 *
 * @behavior Writes the value, or nothing when an index is above the limit.
 * @param stat Pair stat, 0 through 5.
 * @param chr Character index. A negative one is not rejected.
 * @param chr2 Other character index, with the same limit as chr.
 * @param val New value.
 * @note Characters are valid below 14, and in story, challenge and Last Stand only below 4.
 */
void statsSetChar(int stat, int chr, int chr2, float val) {
    if (STATS_VALID_CHR(chr) && STATS_VALID_CHR(chr2)) {
        matchstats[chr].charstats[chr2][stat] = val;
    }
}

/**
 * Adds to a match stat of one character against another.
 *
 * @behavior Adds the value, or nothing when an index is above the limit.
 * @param stat Pair stat, 0 through 5.
 * @param chr Character index. A negative one is not rejected.
 * @param chr2 Other character index, with the same limit as chr.
 * @param val Amount to add.
 * @note Characters are valid below 14, and in story, challenge and Last Stand only below 4.
 */
void statsAddChar(int stat, int chr, int chr2, float val) {
    if (STATS_VALID_CHR(chr) && STATS_VALID_CHR(chr2)) {
        matchstats[chr].charstats[chr2][stat] += val;
    }
}

/**
 * Empties a lifetime stats record.
 *
 * @behavior Zeroes the totals, gun use counts, splitters, wins, distance and earned medals. The
 *   gun times are left as they were.
 * @param stats Record to clear.
 */
void statsLifeReset(StatsLifeStats *stats) {
    int i;
    stats->totals[0] = 0;
    stats->totals[1] = 0;
    stats->totals[2] = 0;
    stats->totals[3] = 0;
    stats->totals[4] = 0;
    stats->totals[5] = 0;
    stats->totals[6] = 0;
    stats->totals[7] = 0;
    stats->totals[8] = 0;
    stats->totals[9] = 0;
    stats->totals[10] = 0;
    stats->totals[11] = 0;
    stats->totals[12] = 0;
    stats->totals[13] = 0;
    stats->totals[14] = 0;
    stats->totals[15] = 0;
    for (i = 0; i < 34; i++) {
        stats->gunUses[i] = 0;
    }
    stats->splitters = 0;
    stats->wins = 0;
    stats->distance = 0;
    for (i = 0; i < 48; i++) {
        stats->earned[i] = 0;
    }
}



/**
 * Folds the match stats of a player into a lifetime record.
 *
 * @behavior Adds the totals and gun use, keeps the best streaks and marks the medals won outside
 *   story, challenge and Last Stand. totals[0] is left to the caller.
 * @param life Record to update.
 * @param player Player index, 0 through 3.
 */
void statsAddToLife(StatsLifeStats *life, int player) {
    int i;
    int m;
    int j;

    life->totals[1] += gameframe;
    life->totals[2] += statsGetStat(0, player);
    life->totals[3] += statsGetStat(1, player);
    if (statsGetStat(5, player) > life->totals[4]) {
        life->totals[4] = statsGetStat(5, player);
    }
    if (statsGetStat(6, player) > life->totals[5]) {
        life->totals[5] = statsGetStat(6, player);
    }
    if (statsGetStat(7, player) > life->totals[6]) {
        life->totals[6] = statsGetStat(7, player);
    }
    life->totals[7] += statsGetStat(8, player);
    life->totals[8] += statsGetStat(9, player);
    ((float *)life->totals)[9] += statsGetStat(13, player);
    ((float *)life->totals)[10] += statsGetStat(15, player);
    ((float *)life->totals)[11] += statsGetStat(16, player);
    ((float *)life->totals)[12] += statsGetStat(17, player);
    life->totals[13] += statsGetStat(23, player) - statsGetStat(24, player);
    life->totals[14] += statsGetStat(24, player);
    life->totals[15] += statsGetStat(32, player);
    for (i = 0; i < 33; i++) {
        life->gunUses[i] += statsGetGun(0, player, i);
        life->gunTimes[i] += statsGetGun(3, player, i);
    }
    life->gunUses[33] += statsGetStat(62, player);
    life->gunTimeLast += statsGetStat(63, player);
    life->splitters += statsGetStat(64, player);
    *(float *)&life->distance += statsGetStat(46, player);
    for (m = 0; m < 48; m++) {
        for (j = 0; j < 3; j++) {
            if (medals[player][j] == m &&
                (unsigned int)(curgameparms.gametype - 6) >= 2 &&
                !(curgameparms.flags & 0x20)) {
                life->earned[m] = 1;
            }
        }
    }
}
/**
 * Combines three lifetime records into one.
 *
 * @behavior Sums the counts, times and distance and keeps the best of the three streak values.
 * @param out Receives the combined record.
 * @param lifeA First record.
 * @param lifeB Second record, which alone supplies the earned medals.
 * @param lifeC Third record.
 * @note splitters and wins are set to -1 rather than summed.
 */
void statsGetOverallLifestats(StatsLifeStats *out, StatsLifeStats *lifeA, StatsLifeStats *lifeB, StatsLifeStats *lifeC) {
    int i;
    int m;

    out->totals[0] = lifeA->totals[0] + lifeB->totals[0] + lifeC->totals[0];
    out->totals[1] = lifeA->totals[1] + lifeB->totals[1] + lifeC->totals[1];
    out->totals[2] = lifeA->totals[2] + lifeB->totals[2] + lifeC->totals[2];
    out->totals[3] = lifeA->totals[3] + lifeB->totals[3] + lifeC->totals[3];
    {
        int best = lifeC->totals[4];
        if (lifeB->totals[4] > best) {
            best = lifeB->totals[4];
        }
        if (lifeA->totals[4] > best) {
            best = lifeA->totals[4];
        }
        out->totals[4] = best;
    }
    {
        int best = lifeC->totals[5];
        if (lifeB->totals[5] > best) {
            best = lifeB->totals[5];
        }
        if (lifeA->totals[5] > best) {
            best = lifeA->totals[5];
        }
        out->totals[5] = best;
    }
    {
        int best = lifeC->totals[6];
        if (lifeB->totals[6] > best) {
            best = lifeB->totals[6];
        }
        if (lifeA->totals[6] > best) {
            best = lifeA->totals[6];
        }
        out->totals[6] = best;
    }
    out->totals[7] = lifeA->totals[7] + lifeB->totals[7] + lifeC->totals[7];
    out->totals[8] = lifeA->totals[8] + lifeB->totals[8] + lifeC->totals[8];
    ((float *)out->totals)[9] = ((float *)lifeA->totals)[9] + ((float *)lifeB->totals)[9] + ((float *)lifeC->totals)[9];
    out->totals[13] = lifeA->totals[13] + lifeB->totals[13] + lifeC->totals[13];
    ((float *)out->totals)[10] = ((float *)lifeA->totals)[10] + ((float *)lifeB->totals)[10] + ((float *)lifeC->totals)[10];
    out->totals[14] = lifeA->totals[14] + lifeB->totals[14] + lifeC->totals[14];
    ((float *)out->totals)[11] = ((float *)lifeA->totals)[11] + ((float *)lifeB->totals)[11] + ((float *)lifeC->totals)[11];
    out->totals[15] = lifeA->totals[15] + lifeB->totals[15] + lifeC->totals[15];
    ((float *)out->totals)[12] = ((float *)lifeA->totals)[12] + ((float *)lifeB->totals)[12] + ((float *)lifeC->totals)[12];
    for (i = 0; i < 34; i++) {
        out->gunUses[i] = lifeA->gunUses[i] + lifeB->gunUses[i] + lifeC->gunUses[i];
        out->gunTimes[i] = lifeA->gunTimes[i] + lifeB->gunTimes[i] + lifeC->gunTimes[i];
    }
    *(float *)&out->distance = *(float *)&lifeA->distance + *(float *)&lifeB->distance + *(float *)&lifeC->distance;
    out->splitters = -1;
    out->wins = -1;
    for (m = 0; m < 48; m++) {
        out->earned[m] = lifeB->earned[m];
    }
}
/**
 * Gets the award text of a player by slot.
 *
 * @behavior Reads the awards table. No side effects.
 * @param player Player index below 4.
 * @param slot Award slot below 3.
 * @return The stored text pointer as an int, or 0 for an empty or out of range slot.
 */
int statsGetAward(int player, int slot) {
    if (player < 4 && slot < 3) {
        return awards[player][slot];
    }
    return 0;
}

/**
 * Counts the awards of a player.
 *
 * @behavior Counts the nonzero award slots. No side effects.
 * @param player Player index below 4.
 * @return 0 through 3, and 0 for a player of 4 or more.
 */
int statsGetNumAwards(int player) {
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
