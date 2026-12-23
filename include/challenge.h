#ifndef CHALLENGE_H
#define CHALLENGE_H

#include "challenge_layout.h"

ChallengeDef *challengeGetSetupNum(int idx);
ChallengeDef *challengeGetSetup(void);
ChallengeCondition *challengeGetScoreCondition(int idx);
int challengeGetScore(void);
int challengeIsBestScore(void);
char *challengeFormatScore(int idx, int score);
void challengeRestart(void);
int GetChallengeTimeLeft(void);
void challengeGetDisplayScore(const char **label, char **value);
void challengeGetDisplayFailed(const char **outLabel, char **value, const char **message);
void DisplayChallengeDebug(void);
void challengeMessagesTick(void);
void challengeTick(void);

#endif
