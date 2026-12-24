#ifndef STATS_LAYOUT_H
#define STATS_LAYOUT_H

/**
 * The fields of the global game settings that statistics depend on.
 * @behavior The type stats.h gives curgameparms; stats.c only reads it. Game types 6 and 7 and flag 0x20 limit the
 * counted characters to four.
 */
typedef struct {
    /** Settings not used here. */
    unsigned char pad0[72];
    /** Game type number; 2 and 5 enable extra medals, 7 is story play. */
    int gametype;
    /** Setting not used here. */
    int pad4c;
    /** Game flag bits; 0x20 marks a challenge and bit 0 suppresses the team medal. */
    int flags;
} StatsGameParms;

/**
 * Career statistics of a profile for one play category, accumulated match by match and saved with the profile.
 * @behavior A profile holds three (story, arcade, challenge). statsAddToLife adds a finished match,
 * statsGetOverallLifestats sums the three, and statsLifeReset clears one. The front end reads the same bytes as
 * LifeStats.
 * @invariant gunTimes and gunTimeLast MUST stay adjacent: statsGetOverallLifestats sums 34 floats starting at gunTimes.
 * @note statsLifeReset does not clear gunTimes or gunTimeLast; statsNew zeroes the whole profile block before calling
 * it.
 */
typedef struct {
    /**
     * [0] games, [1] frames, [2] kills, [3] deaths, [4] to [6] best streaks, [7] shots, [8] hits, [9] to [12] float hit
     * counts by body area, [13] to [15] stats 23 minus 24, 24 and 32.
     */
    int totals[16];
    /** Shots per weapon; entry 33 counts the extra weapon of stat 62. */
    int gunUses[34];
    /** Seconds held per weapon. */
    float gunTimes[33];
    /** Seconds of the extra weapon of stat 63. */
    float gunTimeLast;
    /** Total of stat 64; set to -1 in a summed record. */
    int splitters;
    /** Cleared on reset and set to -1 in a summed record; stats.c never counts into it. */
    int wins;
    /** A float held in an int member: total distance from stat 46. */
    int distance;
    /** One byte per medal, set to 1 once earned outside challenges and game types 6 and 7. */
    unsigned char earned[48];
} StatsLifeStats;

/**
 * Per character record seen only for the team number.
 * @behavior Elements of the global chrinfo array, owned by the character system; statsCalcMedals reads the team of one
 * winner.
 */
typedef struct {
    /** Character data not used here. */
    int pad[6];
    /** Team number, passed to gameGetRankTeam. */
    int team;
    /** Remaining character data; keeps the element stride. */
    char rest[4596];
} StatsChrInfo;

extern StatsChrInfo *chrinfo;

#endif
