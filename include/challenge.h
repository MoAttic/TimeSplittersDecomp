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
int getChallengeTimeLeft(void);
void challengeGetDisplayScore(const char **label, char **value);
void challengeGetDisplayFailed(const char **outLabel, char **value, const char **message);
void displayChallengeDebug(void);
void challengeMessagesTick(void);
void challengeTick(void);

extern const char barrelsLeftLabel[];
extern ChallengeCondition c1a_conditions[];
extern ChallengeCondition c1b_conditions[];
extern ChallengeCondition c1c_conditions[];
extern ChallengeCondition c2a_conditions[];
extern ChallengeCondition c2b_conditions[];
extern ChallengeCondition c2c_conditions[];
extern ChallengeCondition c3a_conditions[];
extern ChallengeCondition c3b_conditions[];
extern ChallengeCondition c3c_conditions[];
extern ChallengeCondition c4a_conditions[];
extern ChallengeCondition c4b_conditions[];
extern ChallengeCondition c4c_conditions[];
extern ChallengeCondition c5a_conditions[];
extern ChallengeCondition c5b_conditions[];
extern ChallengeCondition c5c_conditions[];
extern ChallengeCondition c6a_conditions[];
extern ChallengeCondition c6c_conditions[];
extern ChallengeCondition c7a_conditions[];
extern ChallengeCondition c7b_conditions[];
extern ChallengeCondition c7c_conditions[];
extern ChallengeCondition c8a_conditions[];
extern ChallengeCondition c8b_conditions[];
extern ChallengeCondition c8c_conditions[];
extern ChallengeCondition c9a_conditions[];
extern ChallengeCondition c9c_conditions[];
extern const char challengeHealthFormat[];
extern const char challengeHurryMessage[];
#if defined(VERSION_US_1_1)
extern const char challengeKillsFormat[];
#else
extern char challengeKillsFormat[];
#endif
extern ChallengeDef challengedefs[27];
extern int challengescore;
extern ChallengeChr chrset1a[];
extern ChallengeChr chrset1c[];
extern ChallengeChr chrset2a[];
extern ChallengeChr chrset2b[];
extern ChallengeChr chrset2c[];
extern ChallengeChr chrset3a[];
extern ChallengeChr chrset3b[];
extern ChallengeChr chrset3c[];
extern ChallengeChr chrset4a[];
extern ChallengeChr chrset4b[];
extern ChallengeChr chrset4c[];
extern ChallengeChr chrset5a[];
extern ChallengeChr chrset5b[];
extern ChallengeChr chrset5c[];
extern ChallengeChr chrset6a[];
extern ChallengeChr chrset6b[];
extern ChallengeChr chrset6c[];
extern ChallengeChr chrset7a[];
extern ChallengeChr chrset7b[];
extern ChallengeChr chrset7c[];
extern ChallengeChr chrset8a[];
extern ChallengeChr chrset8b[];
extern ChallengeChr chrset8c[];
extern ChallengeChr chrset9a[];
extern ChallengeChr chrset9b[];
extern ChallengeChr chrset9c[];
extern const char glassLeftLabel[];
extern int leveltime;
extern char scoreAccuracyFormat[];
extern char scoreCountFormat[];
extern const char teamScoreLabel[];

extern char **languages[];

extern ChallengeProp *escort[];
#if !(defined(VERSION_US_1_1))
extern char diedFormat[];
#endif

#endif
