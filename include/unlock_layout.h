#ifndef UNLOCK_LAYOUT_H
#define UNLOCK_LAYOUT_H

typedef struct {
	int score;
	int attempts;
} ChallengeStat;

typedef struct {
	unsigned char header[328];
	struct {
		int solo[3];
		int coop[3];
		int pad[3];
	} levels[28];
	unsigned char pad718[68];
	ChallengeStat challenges[1];
} SaveData;

typedef struct {
	int type;
	int param0;
	int param1;
	int param2;
} UnlockDef;

typedef struct {
	int numdefs;
	UnlockDef defs[1];
} UnlockSet;

#endif
