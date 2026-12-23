#ifndef SIGNON_LAYOUT_H
#define SIGNON_LAYOUT_H

typedef struct {
	int flags;
	int mode;
	int extra[18];
	int parms_80;
} SignonGameParms;

typedef struct {
	int col0;
	int col1;
	int col2;
	int col3;
	int col4;
	int col5;
	int col6;
	int col7;
	int col8;
} StatsRow;

typedef struct {
	int header[80];
	StatsRow rows[30];
	int pairs[27][2];
	unsigned char life[3][396];
} NewStats;

typedef struct {
	short version;
	short brightness;
	int values[23];
} PlayerPrefs;

typedef struct {
	unsigned char name[32];
	PlayerPrefs prefs;
	int settings;
	int stats[701];
} Signon;

typedef struct {
	int val;
	int disp_val;
} signonGVDisp;
typedef struct {
	int played;
	int score;
} StatsChallenge;
typedef struct {
	int count;
	int time;
	unsigned int solo[3];
	unsigned int coop[3];
	int kills;
} StatsLevel;
typedef struct {
	int totals[80];
	StatsLevel levels[30];
	StatsChallenge challenges[27];
} StatsData;

#endif
