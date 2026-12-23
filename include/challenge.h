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
extern int c1a_conditions[];
extern int c1b_conditions[];
extern int c1c_conditions[];
extern int c2a_conditions[];
extern int c2b_conditions[];
extern int c2c_conditions[];
extern int c3a_conditions[];
extern int c3b_conditions[];
extern int c3c_conditions[];
extern int c4a_conditions[];
extern int c4b_conditions[];
extern int c4c_conditions[];
extern int c5a_conditions[];
extern int c5b_conditions[];
extern int c5c_conditions[];
extern int c6a_conditions[];
extern int c6c_conditions[];
extern int c7a_conditions[];
extern int c7b_conditions[];
extern int c7c_conditions[];
extern int c8a_conditions[];
extern int c8b_conditions[];
extern int c8c_conditions[];
extern int c9a_conditions[];
extern int c9c_conditions[];
extern char challengeHealthFormat[];
extern const char challengeHurryMessage[];
extern char challengeKillsFormat[];
extern ChallengeDef challengedefs[27];
extern int challengescore;
extern int chrset1a[];
extern int chrset1c[];
extern int chrset2a[];
extern int chrset2b[];
extern int chrset2c[];
extern int chrset3a[];
extern int chrset3b[];
extern int chrset3c[];
extern int chrset4a[];
extern int chrset4b[];
extern int chrset4c[];
extern int chrset5a[];
extern int chrset5b[];
extern int chrset5c[];
extern int chrset6a[];
extern int chrset6b[];
extern int chrset6c[];
extern int chrset7a[];
extern int chrset7b[];
extern int chrset7c[];
extern int chrset8a[];
extern int chrset8b[];
extern int chrset8c[];
extern int chrset9a[];
extern int chrset9b[];
extern int chrset9c[];
extern const char glassLeftLabel[];
extern int leveltime;
extern char scoreAccuracyFormat[];
extern char scoreCountFormat[];
extern const char teamScoreLabel[];

extern ChallengeDef challengedefs[27];
extern char **languages[];
extern char **languages[];
#if defined(VERSION_US_1_1)
extern const char accuracyLabel[];
#endif
#if !((defined(VERSION_US_1_1) || defined(VERSION_EU)))
extern int c1a_conditions[];
extern int c1b_conditions[];
extern int c1c_conditions[];
extern int c2a_conditions[];
extern int c2b_conditions[];
extern int c2c_conditions[];
extern int c3a_conditions[];
extern int c3b_conditions[];
extern int c3c_conditions[];
extern int c4a_conditions[];
extern int c4b_conditions[];
extern int c4c_conditions[];
extern int c5a_conditions[];
extern int c5b_conditions[];
extern int c5c_conditions[];
extern int c6a_conditions[];
extern int c6c_conditions[];
extern int c7a_conditions[];
extern int c7b_conditions[];
extern int c7c_conditions[];
extern int c8a_conditions[];
extern int c8b_conditions[];
extern int c8c_conditions[];
extern int c9a_conditions[];
extern int c9c_conditions[];
extern int chrset1a[];
extern int chrset1c[];
extern int chrset2a[];
extern int chrset2b[];
extern int chrset2c[];
extern int chrset3a[];
extern int chrset3b[];
extern int chrset3c[];
extern int chrset4a[];
extern int chrset4b[];
extern int chrset4c[];
extern int chrset5a[];
extern int chrset5b[];
extern int chrset5c[];
extern int chrset6a[];
extern int chrset6b[];
extern int chrset6c[];
extern int chrset7a[];
extern int chrset7b[];
extern int chrset7c[];
extern int chrset8a[];
extern int chrset8b[];
extern int chrset8c[];
extern int chrset9a[];
extern int chrset9b[];
extern int chrset9c[];
#endif

extern GameParms challengeCurgameparms __asm__("curgameparms");
extern unsigned char *challengeChrinfo __asm__("chrinfo");
extern ChallengeProp *challengeEscort[] __asm__("escort");
#if !(defined(VERSION_US_1_1))
extern char diedFormat[];
#endif

#endif
