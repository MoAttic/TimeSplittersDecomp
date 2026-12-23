#ifndef CHALLENGE_LAYOUT_H
#define CHALLENGE_LAYOUT_H

typedef struct {
	int unk00[17];
	int challengenum;
	int fields48[3];
	unsigned int challengeflags;
} GameParms;

typedef struct {
    int played;
    int score;
} ChallengeRecord;

typedef struct {
    unsigned char pad00[1400];
    ChallengeRecord scores[27];
} ChallengePlayerScores;

typedef struct {
    unsigned char pad0[352];
    unsigned char *data;
    unsigned char pad164[164];
    float health;
} ChallengeProp;

typedef struct {
	unsigned short flags;
	unsigned short scoreType;
	int type;
	int unk08;
	int unk0c;
	int time;
} ChallengeCondition;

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

#endif
