#ifndef CHALLENGE_H
#define CHALLENGE_H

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
