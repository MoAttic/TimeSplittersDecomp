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

#endif
