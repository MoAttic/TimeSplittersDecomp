#ifndef UNLOCK_LAYOUT_H
#define UNLOCK_LAYOUT_H

typedef struct {
	int unk0;
	int unk4;
} ChallengeStat;

typedef struct {
	unsigned char pad0[328];
	struct {
		int solo[3];
		int coop[3];
		int pad[3];
	} levels[28];
	unsigned char pad718[68];
	ChallengeStat challenges[1];
} SaveData;

#endif
