/* TimeSplitters (USA) v2.00, game/game.c. */
#include "../../include/types.h"
#include "../../include/boss.h"
#include "../../include/challenge_layout.h"
#include "../../include/game_layout.h"
#include "../../include/game.h"
#include "../../include/game_globals.h"
#include "../../include/player_layout.h"
#include "../../include/enemy.h"
#include "../../include/front_mpg_layout.h"
#include "../../include/lv.h"
#include "../../include/lvsetup_layout.h"
#include "../../include/timer.h"

LvPreSetup *lvGetLevelSetup(int level);
int lvCheckCreateFlags(int flags);
int padNumFromExtref(int extref);

void frontmpgSetFlags(int f);
void timePause(int pause);
void gameEndLevelSound(void);
void ingamemenuStart(int p);
int gameStatusUpdated(void);
int teamGetScore(int t);
int unlockCombo(void);
void gameLevelCompleted(void);
int enemyGetNumBases(void);
void lvEnd(void);
void musicEnd(void);

#ifdef VERSION_US_1_1
/** Story level title, referred to by storydata. */
char storyTitleSpaceways[] __attribute__((section(".rodata"))) = "2035 Spaceways";
/** Story level title, referred to by storydata. */
char storyTitleDocks[] __attribute__((section(".rodata"))) = "2000 Docks";
/** Story level title, referred to by storydata. */
char storyTitleMansion[] __attribute__((section(".rodata"))) = "1965 Mansion";
/** Story level title, referred to by storydata. */
char storyTitlePlanetX[] __attribute__((section(".rodata"))) = "2020 Planet-X";
/** Story level title, referred to by storydata. */
char storyTitleChemicalPlant[] __attribute__((section(".rodata"))) = "1985 Chemical Plant";
/** Story level title, referred to by storydata. */
char storyTitleVillage[] __attribute__((section(".rodata"))) = "1950 Village";
/** Story level title, referred to by storydata. */
char storyTitleCyberden[] __attribute__((section(".rodata"))) = "2005 Cyberden";
/** Story level title, referred to by storydata. */
char storyTitleChinese[] __attribute__((section(".rodata"))) = "1970 Chinese";
/** Story level title, referred to by storydata. */
char storyTitleTomb[] __attribute__((section(".rodata"))) = "1935 Tomb";
/** Name of the last stand mode. */
char modeNameLastStand[] __attribute__((section(".rodata"))) = "LastStand";
/** Name of the knockout mode. */
char modeNameKnockOut[] __attribute__((section(".rodata"))) = "KnockOut";
/** Name of the deathmatch mode. */
char modeNameDeathmatch[] __attribute__((section(".rodata"))) = "Deathmatch";
/** Name of the capture the bag mode. */
char modeNameCaptureTheBag[] __attribute__((section(".rodata"))) = "Capture the Bag";
/** Name of team 1 in game type 4. */
char teamNameFirst[] __attribute__((section(".rodata"))) = "DEFENDERS";
/** Name of team 2 in game type 4. */
char teamNameSecond[] __attribute__((section(".rodata"))) = "ATTACKERS";
/** Format of a tag time in minutes, seconds and tenths. */
char bagTagTimeFormat[] __attribute__((section(".rodata"))) = "%d:%02d.%d";
/** Format of the seconds and tenths of a time, padded to the end of the block. */
char gameTimeSecondsFormat[24] __attribute__((section(".rodata"))) = "%d.%dsecs";
#else
/** Format of a tag time in minutes, seconds and tenths. */
char bagTagTimeFormat[] __attribute__((section(".rodata"))) = "%d:%02d.%d";
#endif
#ifdef VERSION_US_1_1
/** Name of team 5. */
char teamNameGrey[] __attribute__((section(".sdata"))) = "GREY";
/** Name of team 4. */
char teamNameGreen[] __attribute__((section(".sdata"))) = "GREEN";
/** Name of team 3. */
char teamNameYellow[] __attribute__((section(".sdata"))) = "YELLOW";
/** Name of team 2. */
char teamNameBlue[] __attribute__((section(".sdata"))) = "BLUE";
/** Name of team 1. */
char teamNameRed[] __attribute__((section(".sdata"))) = "RED";
/** Name of the story mode. */
char modeNameStory[] __attribute__((section(".sdata"))) = "Story";
/** Name of the escort mode. */
char modeNameEscort[] __attribute__((section(".sdata"))) = "Escort";
/** Name of the bag tag mode. */
char modeNameBagTag[] __attribute__((section(".sdata"))) = "BagTag";
#endif
/* The first field of a story row: the title text id, or in US 1.1 the title string. */
#ifdef VERSION_US_1_1
#define STORY_TITLE(textId, title) (int)title
#else
#define STORY_TITLE(textId, title) textId
#endif
/**
 * Title, level number and characters of each story level.
 * @behavior Indexed 0 to 8 by the selected story level; read only.
 */
StoryEntry storydata[9] = {
    {STORY_TITLE(685, storyTitleTomb), 23, 12, 13},
    {STORY_TITLE(686, storyTitleChinese), 21, 0, 1},
    {STORY_TITLE(687, storyTitleCyberden), 14, 4, 5},
    {STORY_TITLE(688, storyTitleVillage), 2, 14, 15},
    {STORY_TITLE(689, storyTitleChemicalPlant), 5, 2, 3},
    {STORY_TITLE(690, storyTitlePlanetX), 9, 6, 7},
    {STORY_TITLE(691, storyTitleMansion), 8, 10, 11},
    {STORY_TITLE(692, storyTitleDocks), 24, 16, 17},
    {STORY_TITLE(693, storyTitleSpaceways), 27, 8, 9},
};
/* The name field of a team or game mode row: the text id, or in US 1.1 the string. */
#ifdef VERSION_US_1_1
#define TEAM_NAME(textId, text, colour) {text, colour}
#define MODE_NAME(textId, text) (int)text
#else
#define TEAM_NAME(textId, text, colour) {textId, colour}
#define MODE_NAME(textId, text) textId
#endif
/**
 * Name and colour of teams 1 to 5.
 * @behavior Indexed by team number minus 1; read only.
 */
TeamName teamdata[5] = {
    TEAM_NAME(694, teamNameRed, 0x7f101080),
    TEAM_NAME(695, teamNameBlue, 0x203f7f80),
    TEAM_NAME(696, teamNameYellow, 0x7f7f0080),
    TEAM_NAME(697, teamNameGreen, 0x107f1080),
    TEAM_NAME(698, teamNameGrey, 0x50505080),
};
/** Name and custom map requirements of each game mode, indexed by game type. */
GameModeData gamemodedata[8] = {
    {0, 0, 0},
    {MODE_NAME(699, modeNameBagTag), 0, 0},
    {MODE_NAME(700, modeNameCaptureTheBag), 1, 1},
    {MODE_NAME(701, modeNameDeathmatch), 0, 0},
    {MODE_NAME(702, modeNameEscort), 1, 0},
    {MODE_NAME(703, modeNameKnockOut), 1, 1},
    {MODE_NAME(704, modeNameLastStand), 1, 0},
    {MODE_NAME(705, modeNameStory), 1, 1},
};
/** Packed colours a character can be given. */
unsigned int charcolours[14] = {
    0x207f2080, 0x20207f80, 0x64202080, 0x64207f80,
    0x20647f80, 0x64642080, 0x7f005080, 0x50007f80,
    0x507f0080, 0x507f5080, 0x507f7f80, 0x7f505080,
    0x007f5080, 0x007f7f80,
};
/** Play area of each Last Stand level. */
LastStandInfo lsdesc[5] = {
    {25, 0.0f, 0.0f, 10.0f, 5.0f},
    {9, 32.78f, 6.37f, 8.0f, 5.0f},
    {12, -12.29f, -4.51f, 4.0f, 5.0f},
    {5, 15.86f, -56.9f, 4.0f, 2.0f},
    {8, -0.28f, -0.05f, 10.0f, 2.0f},
};
/** Setup and running counters of the current match; gameReset fills it. */
GameGameParms curgameparms = {0};
/** Team ranking rows ordered from the highest score down. */
RankEntry *gameranksteam[108] = {0};
/** Character ranking rows ordered from the highest score down. */
RankEntry *gamerankschr[108] = {0};
#ifdef VERSION_US_1_1
/** Format of a team display name. */
char teamNameFormat[] __attribute__((section(".sdata"))) = "Team %s";
/** Text shown for a time of 0. */
char bagTagEmptyTime[] __attribute__((section(".sdata"))) = "--";
/** Format of the hours of a time. */
char gameTimeHoursFormat[] __attribute__((section(".sdata"))) = "%dh ";
/** Format of the minutes of a time. */
char gameTimeMinutesFormat[] __attribute__((section(".sdata"))) = "%dm ";
/** Format of the closing countdown. */
char gameLevelTickFormat[] __attribute__((section(".sdata"))) = "%d...";
#else
/** Format of a team display name, also of the message that a character took the bag. */
char teamNameFormat[] __attribute__((section(".sdata"))) = "%s %s";
/** Format of the hours of a time. */
char gameTimeHoursFormat[] __attribute__((section(".sdata"))) = "%dh ";
/** Format of the minutes of a time. */
char gameTimeMinutesFormat[] __attribute__((section(".sdata"))) = "%dm ";
/** Format of the seconds and tenths of a time. */
char gameTimeSecondsFormat[] __attribute__((section(".sdata"))) = "%d.%d%s";
/** Format of the first kill announcement. */
char firstKillFormat[] __attribute__((section(".sdata"))) = "%s\n%s!";
/** Format of the closing countdown. */
char gameLevelTickFormat[] __attribute__((section(".sdata"))) = "%d...";
#endif
/* US 2.0 keeps the four counters in a second small data piece of this unit. */
#ifdef VERSION_US_2_0
#define COUNTER_SECTION ".sdata.p1"
#else
#define COUNTER_SECTION ".sdata"
#endif
/** Frames run since the level started. */
int gameframe __attribute__((section(COUNTER_SECTION))) = 0;
/** Current step of the level flow. */
int gamestate __attribute__((section(COUNTER_SECTION))) = 0;
/** Number of rows in the team ranking. */
int gameranksizeteam __attribute__((section(COUNTER_SECTION))) = 0;
/** Number of rows in the character ranking. */
int gameranksizechr __attribute__((section(COUNTER_SECTION))) = 0;

int bagowner __attribute__((section(".sbss")));
int numkobagpos __attribute__((section(".sbss")));
int bagspawntimer __attribute__((section(".sbss")));
int kobagpropnum __attribute__((section(".sbss")));
int escortee_destpad __attribute__((section(".sbss")));
int endlevelcount __attribute__((section(".sbss")));

static char timestr_pad[24] __attribute__((section(".bss")));
u8 kobagpos[80] __attribute__((section(".bss")));
RankEntry ranktableteam[108] __attribute__((section(".bss")));
RankEntry ranktablechr[108] __attribute__((section(".bss")));
GameGameParms deferedgameparms __attribute__((section(".bss")));



char *vafmt(char *fmt, ...);

/**
 * Gets the display name of a team.
 *
 * @behavior Teams 1 and 2 of game type 4 have their own names. Any other case formats the team's
 *   colour name with vafmt.
 * @param team Team number from 1, one above its index in teamdata.
 * @return Name text. A formatted name is valid until the next vafmt call.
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
    return vafmt(teamNameFormat, (teamdata - 1)[team].name);
#else
    return vafmt(teamNameFormat, languages[cur_language][706],
                 languages[cur_language][(teamdata - 1)[team].textid]);
#endif
}

/**
 * Formats a bag hold time as minutes, seconds and tenths.
 *
 * @behavior Uses 60 frames a second, 50 in eu, and caps the minutes at 99.
 * @param ticks Time in frames.
 * @return Text in the shared format buffer, or the empty time text for 0.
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





char *strcat(char *dst, const char *src);

/**
 * Formats a time as hours, minutes, seconds and tenths, dropping leading zero units.
 *
 * @behavior Uses 60 frames a second, 50 in eu, caps the hours at 99 and builds the text in a
 *   static 24 byte buffer.
 * @param ticks Time in frames.
 * @return The static buffer, or the zero time text for 0.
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
        return bagTagEmptyTime;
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


ChallengeDef *challengeGetSetup(void);

/**
 * Tells whether the current mode shows player rankings.
 *
 * @behavior In a challenge, false for challenges 0, 1 and 17, true for 2 and 26, and else true
 *   when its character list has a second entry. Outside one, false only in story. No side effects.
 * @return 1 when rankings are shown, else 0.
 */
int gameModeDisplayRank(void) {
    if (curgameparms.flags & 0x20) {
        ChallengeDef *challenge = challengeGetSetup();
        switch (curgameparms.challenge) {
        case 0:
        case 1:
        case 17:
            return 0;
        case 2:
        case 26:
            return 1;
        default: {
            ChallengeChr *characters = challenge->chrset;
            /* Keep the signed comparison in the original R5900 instruction sequence. */
            register int threshold = -1;
            
            return threshold < characters[1].chr;
        }
        }
    }
    return curgameparms.gametype != 7;
}

/**
 * Holds the place of a level completion button combo.
 *
 * @behavior Does nothing.
 * @return Always 0.
 */
int unlockCombo(void) {
    return 0;
}

/**
 * Holds the place of a second button combo.
 *
 * @behavior Does nothing.
 * @return Always 0.
 */
int unlockCombo2(void) {
    return 0;
}


void statsCalc(void);
void statsCalcMedals(void);
StatusStats *statsGetPlayer(int);
int challengeIsBestScore(void);
int challengeGetScore(void);
void statsAddToLife(int *, int);
void statsCombine(int);
/**
 * Derives the match stats and medals and writes the result into the save records.
 *
 * @behavior Calls statsCalc and statsCalcMedals. Unless a cheat is active or a demo is playing,
 *   updates story times, challenge records, play counts and lifetime stats, then combines them.
 * @return 1 when the records were updated, else 0.
 * @note A new best story or challenge result sets bit 0x40000000 shifted by the player number in
 *   curgameparms.flags.
 */
int gameStatusUpdated(void) {
    int updated = 0, i;
    LevelStats *levelStats;
    statsCalc();
    statsCalcMedals();
    if (!(allowedcheats & selectedcheats & unlockedcheats) && !(curgameparms.flags & 0x2000)) {
        if (curgameparms.gametype == 7 && (unsigned)lvlevelnum < 30) {
            unsigned time = gameframe;
            for (i = 0; i < lvnumplayers; i++) {
                levelStats = &statsGetPlayer(i)->levels[lvlevelnum];
                levelStats->plays++;
                levelStats->time += time;
                if (curgameparms.flags & 0x10000000)
                    statsGetPlayer(i)->story.wins++;
            }
            if ((curgameparms.flags & 0x30000000) == 0x10000000) {
                for (i = 0; i < lvnumplayers; i++) {
                    if (players[i].moveState != 4) {
                        unsigned *record;
                        levelStats = &statsGetPlayer(i)->levels[lvlevelnum];
                        record = lvnumplayers == 1 ? levelStats->solo : levelStats->coop;
                        if (!record[curgameparms.difficulty] || record[curgameparms.difficulty] >= time) {
                            curgameparms.flags |= 0x40000000u << i;
                            record[curgameparms.difficulty] = time;
                        }
                    }
                }
            }
        }
        if (curgameparms.flags & 32) {
            ChallengeStats *c = &statsGetPlayer(0)->challenges[curgameparms.challenge];
            if (curgameparms.flags & 0x10000000) {
                if (challengeIsBestScore()) {
                    curgameparms.flags |= 0x40000000;
                    c->score = challengeGetScore();
                }
                c->wins++;
            }
        }
        for (i = 0; i < lvnumplayers; i++) {
            ChrInfo *chr = (ChrInfo *)players[i].prop->door;
            if ((unsigned)chr->type < 80)
                statsGetPlayer(i)->chars[chr->type]++;
        }
        for (i = 0; i < lvnumplayers; i++) {
            if (curgameparms.flags & 32) {
                statsGetPlayer(i)->challenge.totals[0]++;
                statsAddToLife(statsGetPlayer(i)->challenge.totals, i);
            } else if (curgameparms.gametype == 7) {
                statsGetPlayer(i)->story.totals[0]++;
                statsAddToLife(statsGetPlayer(i)->story.totals, i);
            } else {
                LevelStats *p = &statsGetPlayer(i)->levels[lvlevelnum];
                p->arcadePlays++;
                statsGetPlayer(i)->arcade.totals[0]++;
                statsAddToLife(statsGetPlayer(i)->arcade.totals, i);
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
 * Plays the closing sound of a level.
 *
 * @behavior In story, challenge and game types 4 and 6, levels with their own win and loss lines
 *   mute the music and queue one. Every other case plays sound 222.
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
/** Format of the first kill announcement. */
char firstKillFormat[] __attribute__((section(".rodata"))) = "First kill: %s!";
/** Warning that three kills remain. */
const char threeKillsLeft[] __attribute__((section(".rodata"))) = "3 more kills to go...";
/** Warning that two kills remain. */
const char twoKillsLeft[] __attribute__((section(".rodata"))) = "2 more kills to go!...";
/** Format of the message that a character took the bag. */
char bagTagPickupFormat[] __attribute__((section(".rodata"))) = "%s got the bag!";
/** Message shown to the player who took the bag. */
const char bagTagPickupMessage[] __attribute__((section(".rodata"))) = "Got the bag!";
/** Message shown to a player killed for leaving the area. */
char gmLastStandTooLate[] __attribute__((section(".rodata"))) = "Too late!";
/** Format of the out of area countdown. */
char gmLastStandCountdown[] __attribute__((section(".rodata"))) = "You have %d seconds to return!";
/** Warning that one minute of the match remains. */
char gameOneMinuteLeft[] __attribute__((section(".rodata"))) = "1 minute left";
/** Warning that ten seconds of the match remain. */
char gameTenSecondsLeft[] __attribute__((section(".rodata"))) = "10 seconds left!";
#else
/** Format of the Last Stand survival time message. */
char gmLastStandFormat[] __attribute__((section(".rodata"))) = "%s %d %s";
#endif

/**
 * Requests a restart of the current level.
 *
 * @behavior Sets restart to 1 and gamestate to 5.
 */
void gameLevelRestart(void) {
    restart = 1;
    gamestate = 5;
}

/**
 * Requests leaving the current level.
 *
 * @behavior Sets restart to 0 and gamestate to 5.
 */
void gameLevelQuit(void) {
    restart = 0;
    gamestate = 5;
}

/**
 * Ends play on the current level and records the result.
 *
 * @behavior Records the stats, sets gamestate to 4, pauses the clock, plays the closing sound
 *   and, for game types 1 through 7, opens the in game menu of each local player.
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
 * Completes a story level once any character has scored.
 *
 * @behavior When any character's score field is above 0, or unlockCombo holds, sets the completed
 *   flag and calls gameLevelCompleted.
 */
void gmStoryTick(void) {
    int i = 0;
    while (i < lvnumplayers + numactivechars) {
        if (chrinfo[i].score > 0) {
            curgameparms.flags |= 0x10000000;
            gameLevelCompleted();
            break;
        }
        i++;
    }
    if (unlockCombo()) {
        curgameparms.flags |= 0x10000000;
        gameLevelCompleted();
    }
}


int chrCountKills(ChrInfo *chr);
void hudMessage(int player, const char *message);
void *memset(void *output, int value, unsigned int size);

/**
 * Runs the kill announcements and the team score limit of deathmatch.
 *
 * @behavior Announces the first kill once. With a team score limit, ends the match when a team
 *   reaches it and warns every player at 3 and 2 kills left.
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
            int team = chrinfo[i].team;
            if (!seen[team]) {
                int score;
                seen[team] = 1;
                score = teamGetScore(team);
                if (best < score) {
                    best = score;
                }
                if (score >= curgameparms.teamScoreLimit) {
                    gameLevelCompleted();
                    break;
                }
            }
        }
    }
    if (best != (int)0x80000000 && best < curgameparms.teamScoreLimit) {
        int remaining = curgameparms.teamScoreLimit - best;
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
    if (unlockCombo()) {
        gameLevelCompleted();
    }
}



void hudMessage(int player, const char *message);
void hudShowScore(int player, int value);
void playerMessage(PlayerRecord *player, const char *message);

/**
 * Tracks the bag holder and adds up the holding time.
 *
 * @behavior Announces a new holder, adds updateframesi to the holder's score and shows the score
 *   to a human holder.
 */
void gmBagTagTick(void) {
    int owner = -1;
    int i;

    for (i = 0; i < lvnumplayers + numactivechars; i++) {
        if (chrinfo[i].bagprop) {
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
            message = vafmt(teamNameFormat, chrinfo[bagowner].name, languages[cur_language][711]);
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
        chrinfo[bagowner].score += updateframesi;
        if (bagowner < lvnumplayers) {
#ifdef VERSION_EU
            hudShowScore(bagowner, 264);
#else
            hudShowScore(bagowner, 304);
#endif
        }
    }
    if (unlockCombo()) {
        gameLevelCompleted();
    }
}

/**
 * Ends capture the flag when a team reaches the score limit.
 *
 * @behavior Checks teams 1 through 5 for a score equal to a nonzero curgameparms.scorelimit.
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
    if (unlockCombo()) {
        gameLevelCompleted();
    }
}

/**
 * Collects the bag spawn pads of knockout from the level setup.
 *
 * @behavior Reads the type 1 records allowed by the create flags into kobagpos, takes the bag
 *   prop from the first and zeroes the spawn timer.
 * @note Keeps at most 20 pads.
 */
void knockoutSetup(void) {
    LvPreSetup *setup = lvGetLevelSetup(lvlevelnum);
    int i;
    numkobagpos = 0;
    kobagpropnum = 0;
    for (i = 0; i < setup->numprops && numkobagpos < 20; i++) {
        LvPreB *p = &setup->props[i];
        if (lvCheckCreateFlags(p->flags) && p->type == 1) {
            if (kobagpropnum == 0) {
                kobagpropnum = p->prop;
            }
            ((int *)kobagpos)[numkobagpos++] = p->padnum;
        }
    }
    bagspawntimer = 0;
}




unsigned int newrnd(void);
BagProp *propNewPickupOnPadExtref(int, int, int, int, int, int, int, int, float, float, float,
                                  float, float);
void enemyAddToBagList(void *prop, int pad);

/**
 * Ends knockout on the score limit and keeps up to two bags in play.
 *
 * @behavior While fewer than two bags are active, counts down a timer of 180 frames, 150 in eu,
 *   then puts a bag on a random free pad, reusing an idle one, and plays sound 200.
 * @hazard The level MUST give at least one bag pad, or the random pick divides by zero.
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
        if (bagspawn[i].prop->flags10 & 1)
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
                    BagData *data = (BagData *)prop->door;
                    if ((prop->flags10 & 1) && ((data->state == 1 && data->lastPadnum == pad) ||
                                              (data->state == 2 && data->padnum == pad))) {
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
            data = (BagData *)prop->door;
            prop->flags10 |= 1;
            data->lastPadnum = pad;
            prop->pos[0] = levelpads[pad].pos[0];
            prop->pos[1] = levelpads[pad].pos[1] + data->yOffset;
            prop->pos[2] = levelpads[pad].pos[2];
            soundStart(200, 0);
        }
    }
    if (unlockCombo())
        gameLevelCompleted();
}

/**
 * Finds the destination pad of the escort mode.
 *
 * @behavior Sets escortee_destpad from the first allowed type 16 setup record, or to -1.
 */
void gmEscortSetup(void) {
    LvPreSetup *setup = lvGetLevelSetup(lvlevelnum);
    escortee_destpad = -1;
    if (setup != 0) {
        int i;
        for (i = 0; i < setup->numprops; i++) {
            LvPreB *p = &setup->props[i];
            if (lvCheckCreateFlags(p->flags) && p->type == 16) {
                escortee_destpad = padNumFromExtref(p->extref);
                break;
            }
        }
    }
}

/**
 * Tells whether the escorted character has arrived.
 *
 * @behavior Compares the pad of the escort in mode 8 with escortee_destpad. No side effects.
 * @return 1 when it has arrived, else 0.
 */
int gmEscorteeReachedDest(void) {
    if (escortee_destpad >= 0 && escort[0] != 0 && escort[0]->type == 8 && ((EscortData *)escort[0]->door)->curpad == escortee_destpad) {
        return 1;
    }
    return 0;
}
/**
 * Ends an escort match on a team score or on arrival.
 *
 * @behavior A score by any of teams 1 through 5 sets the failed flag, and arrival or unlockCombo
 *   sets the completed flag. Each calls gameLevelCompleted.
 * @hazard escort[0] MUST exist, since its data is read without a check.
 */
void gmEscortTick(void) {
    EscortData *data = (EscortData *)escort[0]->door;
    int i;
    for (i = 0; i < 5; i++) {
        if (teamGetScore(i + 1) > 0) {
            curgameparms.flags |= 0x20000000;
            gameLevelCompleted();
            break;
        }
    }
    if (gmEscorteeReachedDest()) {
        data->score = 1;
        curgameparms.flags |= 0x10000000;
        gameLevelCompleted();
    }
    if (unlockCombo()) {
        curgameparms.flags |= 0x10000000;
        gameLevelCompleted();
    }
}

/**
 * Finds the Last Stand description of a level.
 *
 * @behavior Searches the 5 entries of lsdesc. No side effects.
 * @param id Level number.
 * @return The matching entry, or null when none matches.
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
 * Tells whether every enemy base is destroyed.
 *
 * @behavior Counts a base as destroyed when the float at offset 532 is 1.0 or more. No side
 *   effects.
 * @return 1 when there is at least one base and all are destroyed, else 0.
 */
int gmLastStandAllBasesDestroyed(void) {
    int i;
    for (i = 0; i < enemyGetNumBases(); i++) {
        if (enemyGetBase(i)->health < 1.0f) {
            break;
        }
    }
    if (i != 0 && i == enemyGetNumBases()) {
        return 1;
    }
    return 0;
}
int gmLastStandAllBasesDestroyed(void);
float sqrtf(float x);
void propKill(Prop *prop);
void hudMessage(int player, const char *message);
char *vafmt(char *fmt, ...);

/**
 * Fails Last Stand on its loss conditions and kills players who stay outside the area.
 *
 * @behavior Fails the level when all bases are destroyed, or with no bases when all players are
 *   dead. A player outside the radius gets a countdown, reset by returning, and is killed when it
 *   runs out.
 * @hazard The level MUST have an lsdesc entry, or a null pointer is read.
 */
void gmLastStandTick(void) {
#ifdef VERSION_EU
    const int fps = 50;
#else
    const int fps = 60;
#endif
    int dead = 0;
    LastStandInfo *info = getLastStandInfo(lvlevelnum);
    int i;
    if (enemyGetNumBases() <= 0) {
        for (i = 0; i < lvnumplayers; i++) {
            if (players[i].moveState == 4) {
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
        Prop *p = players[i].prop;
        LsData *d = (LsData *)p->door;
        float dx = p->pos[0] - info->x;
        float dz = -(p->pos[2] - info->z);
        float dist = sqrtf(dx * dx + dz * dz);
        if (players[i].moveState == 4) {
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
                playerMessage(&players[i], gmLastStandTooLate);
#else
                playerMessage(&players[i], languages[cur_language][713]);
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
 * Gets the place of a team in the current team ranking.
 *
 * @behavior Searches gameranksteam. No side effects.
 * @param id Team number.
 * @return Zero based place, or 0 when the team is not ranked, which matches first place.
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
 * Gets the place of a character in the current character ranking.
 *
 * @behavior Searches gamerankschr. No side effects.
 * @param id Character index.
 * @return Zero based place, or 0 when the character is not ranked, which matches first place.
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
 * Advances one frame of play: clock, rankings, limits and the mode rules.
 *
 * @behavior Adds updateframesi to gameframe, rebuilds both rankings, runs a challenge, warns and
 *   ends on the time limit and calls the tick of the game type.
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
        team = chrinfo[i].team;
        if (!seen[team]) {
            seen[team] = 1;
            ranktableteam[gameranksizeteam].score = teamGetScore(team);
            ranktableteam[gameranksizeteam].id = team;
            gameranksizeteam++;
        }
    }
    bubbleSort(ranktableteam, gameranksteam, gameranksizeteam);
    gameranksizechr = 0;
    for (i = 0; i < lvnumplayers + numactivechars; i++) {
        ranktablechr[gameranksizechr].score = chrGetScore(i);
        ranktablechr[gameranksizechr].id = i;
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
        if (curgameparms.timeLimit > 0) {
            char *msg = 0;
#ifdef VERSION_EU
            int secs = curgameparms.timeLimit / 50;
#else
            int secs = curgameparms.timeLimit / 60;
#endif
            if (secs < 60 && !(curgameparms.timeWarned & 1)) {
                curgameparms.timeWarned |= 1;
#ifdef VERSION_US_1_1
                msg = gameOneMinuteLeft;
#else
                msg = languages[cur_language][441];
#endif
                soundStart(199, 0);
            } else {
                int k;
                for (k = 9; k >= 0; k--) {
                    if (secs < k + 1 && !(curgameparms.timeWarned & (2 << k))) {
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
                        curgameparms.timeWarned |= 2 << k;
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
            curgameparms.timeLimit -= updateframesi;
            if (curgameparms.timeLimit <= 0) {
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
 * Queues the parameters of the next game and starts leaving the current level.
 *
 * @behavior Copies them to deferedgameparms, then stops the music, sets gamestate to 6 and arms a
 *   5 frame end countdown.
 * @param parms Parameters of the next game.
 * @note Going to or from level 104 ends the level at once.
 */
void gameDeferedReset(GameGameParms *parms) {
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
 * Resets the run state at the start of a level.
 *
 * @behavior Sets gamestate to 2, zeroes the frame count, unpauses, clears the flag bits above the
 *   low 20, and rebuilds the active teams and the total of the bot values.
 * @note Ends by walking the teams, players and bots in loops with empty bodies.
 */
void gameRestart(void) {
    int i, j;
    gamestate = 2;
    gameframe = 0;
    timePause(0);
    curgameparms.flags &= 0xfffff;
    curgameparms.timeWarned = 0;
    memset(curgameparms.active, 0, 5);
    for (i = 0; i < curgameparms.numteams; i++) {
        curgameparms.active[curgameparms.teams[i] - 1] = 1;
    }
    curgameparms.total = 0;
    for (i = curgameparms.players; i < curgameparms.players + curgameparms.bots; i++) {
        curgameparms.total += curgameparms.values[i];
    }
    if (curgameparms.numteams) {
        for (j = 0; j < curgameparms.numteams; j++) {
        }
        if (curgameparms.numteams) {
            for (j = 0; j < curgameparms.players; j++) {
            }
            for (; j < curgameparms.players + curgameparms.bots; j++) {
            }
        }
    }
}
void demoLoad(int level);
GameGameParms *demoGetHeader(void);
void *memset(void *dst, int c, unsigned int n);
void statsCombine(int numplayers);
void replayReset(int a, int b, int c, int d);
int signonGet(int idx);
int levelAvail(int level);
void ilinkSetNumLocalPlayers(int n);
void cheatsReset(void);
void gameRestart(void);

/**
 * A view of the first three words of the current game parameters, its player counts.
 *
 * @behavior gameReset writes through it on the menu levels 6, 101, 102, 103 and 105 to force one
 *   local player.
 * @invariant `players` is the number of players, which becomes lvnumplayers. It is set to 1.
 * @invariant `local` is the number of local players passed to ilinkSetNumLocalPlayers. It is set to
 *   1.
 * @invariant `param8` is the word at byte 8, the bot count of the game parameters. It is set to 0.
 */
typedef struct {
    int players;
    int local;
    int param8;
} GPH;
/**
 * Loads the game parameters for the level about to start.
 *
 * @behavior Takes them from a demo file or from the queued ones, forces one player on menu
 *   levels, sets the level and player counts and limit flags, then resets cheats and run state.
 */
void gameReset(void) {
    if (deferedgameparms.flags & 0x2000) {
        GameGameParms *hdr;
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
    if (curgameparms.timeLimit > 0) {
        curgameparms.flags |= 0x4000;
    }
    if (curgameparms.teamScoreLimit > 0) {
        curgameparms.flags |= 0x8000;
    }
    cheatsReset();
    gameRestart();
}

void challengeRestart(void);

/**
 * Finishes game setup once the level is loaded.
 *
 * @behavior Sets gamestate to 1 on levels 6 and 101 through 105, else 3, and sets up bag tag,
 *   escort, knockout or challenge state.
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

void *memset(void *output, int value, unsigned int size);
void gameLevelTick(void);
int joyNewBut(int pad);
void joyClearAll(int pad);
int timeGetPause(void);
int levelAvail(int level);
void frontSet(int pad);
int musicDefinitelyStopped(void);

/**
 * Runs the per frame game state machine.
 *
 * @behavior Plays the level, queues the next menu level after leaving, and while ending clears
 *   pad input and counts down to the level end once the music stops. Any of buttons 0x9f0 leaves
 *   level 105.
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
        GameGameParms parms;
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
                front->numpages = 0;
                front->flags = 0;
            }
        }
        if (endlevelcount > 0 && musicDefinitelyStopped() && --endlevelcount == 0) {
            lvend = 666;
        }
        break;
    }
}

/**
 * Shuts the level down.
 *
 * @behavior Sets gamestate to 2 and calls lvEnd.
 */
void gameEnd(void) {
    gamestate = 2;
    lvEnd();
}
