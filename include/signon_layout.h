#ifndef SIGNON_LAYOUT_H
#define SIGNON_LAYOUT_H

/**
 * Sign on code's view of the global current game parameters, used to test the game flags.
 * @behavior curgameparms is owned by the game code and viewed by many modules; signon.c only reads the word at byte
 * offset 80.
 */
typedef struct {
	/** First word of the parameters. Not read or written through this type. */
	int flags;
	/** Second word of the parameters. Not read or written through this type. */
	int mode;
	/** Not read or written through this type; places parms_80 at byte offset 80. */
	int extra[18];
	/**
	 * Game flag word; when bit 0x2000 (demo playback) is set, stats go to the shared multiplayer block instead of a
	 * profile.
	 */
	int parms_80;
} SignonGameParms;

/**
 * One 36 byte per level record of a stats block, as nine untyped words.
 * @behavior statsNew zeroes every word through this view. The named meaning of the words is given by StatsLevel, which
 * overlays the same bytes.
 */
typedef struct {
	/** Times the level was played in story mode. */
	int col0;
	/** Total frames spent in the level in story mode. */
	int col1;
	/** Best solo time in frames for the first difficulty. */
	int col2;
	/** Best solo time in frames for the second difficulty. */
	int col3;
	/** Best solo time in frames for the third difficulty. */
	int col4;
	/** Best cooperative time in frames for the first difficulty. */
	int col5;
	/** Best cooperative time in frames for the second difficulty. */
	int col6;
	/** Best cooperative time in frames for the third difficulty. */
	int col7;
	/** Times the level was played outside story and challenge modes. */
	int col8;
} StatsRow;

/**
 * Layout of a whole 2804 byte stats block as statsNew clears it.
 * @behavior An overlay on the stats array of a Signon or on multiplayer_gamestatus; it owns no memory of its own.
 */
typedef struct {
	/** Per character play counts (80 words). */
	int header[80];
	/** Per level records, one for each of 30 levels. */
	StatsRow rows[30];
	/** Per challenge pair of win count and best score, for 27 challenges. */
	int pairs[27][2];
	/** Three 396 byte lifetime records (story, arcade, challenge), each reset with statsLifeReset. */
	unsigned char life[3][396];
} NewStats;

/**
 * A player's saved control, character and game preferences.
 * @behavior Stored inside each Signon and filled with defaults by playerprefsNew. A player's prefs pointer refers to it
 * in place during a game, through other structs that view the same bytes.
 * @note The names of the first two members do not match their use: other views treat them as the control preset and a
 * control option flag word.
 */
typedef struct {
	/** Control preset number (0 custom, 1 to 3 built in), as read by playerSetControls; default 0. */
	short version;
	/**
	 * Control option bit flags (autoaim 0x80, vibration 0x10, vibration mode 0x60, aim, crouch, look ahead and invert bits
	 * 0xf); default 253.
	 */
	short brightness;
	/**
	 * Words 0 to 18 are the button mapping copied for preset 0; 19 is the team, 20 the character index, 21 the automatic
	 * weapon change choice (0 always, 1 never, 2 not to a higher rank) and 22 the handicap.
	 */
	int values[23];
} PlayerPrefs;

/**
 * One player profile: name, preferences, settings word and statistics, 2936 bytes as stored in save files.
 * @behavior signonMake allocates the main list of 144 records in signonarray. A save file holds a 16 byte header
 * followed by 16 records, which signonAddFile copies into the main list. signonDelete closes gaps by shifting later
 * records down.
 * @invariant Used records are contiguous from index 0; signonCount stops at the first empty name.
 * @hazard signonNew copies the name with strcpy, so a name MUST fit in 32 bytes including the terminator.
 */
typedef struct {
	/** Terminated profile name; an empty string marks a free record. */
	unsigned char name[32];
	/** The player's preferences. */
	PlayerPrefs prefs;
	/** Settings word, cleared for a new profile. */
	int settings;
	/** The profile's stats block of 701 words (see StatsData and NewStats). */
	int stats[701];
} Signon;

/**
 * One entry of a menu variable's choice list, mapping a value to its text.
 * @behavior Lists are static arrays such as disp_yesno, referenced by a GameVar; the front end walks them until
 * disp_val is 0.
 */
typedef struct {
	/** Variable value this choice stands for. */
	int val;
	/** Language string index when below 1246, otherwise a string pointer; 0 ends the list. */
	int disp_val;
} signonGVDisp;
/**
 * A profile's record for one challenge: how often it was won and the best score.
 * @behavior Part of StatsData. The game updates it after a successful challenge, and statsCombine merges the records of
 * several players into the shared block.
 */
typedef struct {
	/** Despite the name, the number of times the challenge was won. */
	int played;
	/** Best score; 0 when none. Whether lower or higher is better depends on the challenge's score condition. */
	int score;
} StatsChallenge;
/**
 * A profile's record for one level: play counts, total time and best completion times.
 * @behavior Part of StatsData. The game updates it when a level ends without cheats or demo playback, and statsCombine
 * sums counts and takes the fastest times across players.
 */
typedef struct {
	/** Times the level was played in story mode. */
	int count;
	/** Total frames spent in the level in story mode. */
	int time;
	/** Best single player completion time in frames per difficulty; 0 when not completed. */
	unsigned int solo[3];
	/** Best multi player story completion time in frames per difficulty; 0 when not completed. */
	unsigned int coop[3];
	/** Despite the name, the number of plays outside story and challenge modes. */
	int kills;
} StatsLevel;
/**
 * The leading 1616 bytes of a stats block: character, level and challenge records.
 * @behavior An overlay on Signon stats or on multiplayer_gamestatus. statsCombine builds the shared block by merging
 * the signed on players' records through this view and leaves the lifetime records that follow cleared.
 */
typedef struct {
	/** Per character play counts, indexed by character number. */
	int totals[80];
	/** Per level records. */
	StatsLevel levels[30];
	/** Per challenge records. */
	StatsChallenge challenges[27];
} StatsData;

#endif
