#ifndef CHALLENGE_LAYOUT_H
#define CHALLENGE_LAYOUT_H

typedef struct {
	int head[17];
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
	int operand;
	int compare;
	int time;
} ChallengeCondition;

typedef struct {
	int name;
	int level;
	int difficulty;
	int unk0c;
	void *conditions;
	int numconditions;
	int bronze;
	int unk1c;
	int silver;
	int gold;
	int par;
	int unk2c;
	void *chrset;
	int unlockFlag;
	int unlockMask;
	int unk3c;
} ChallengeDef;

#endif
