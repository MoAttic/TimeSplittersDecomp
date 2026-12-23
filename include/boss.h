#ifndef BOSS_H
#define BOSS_H

#ifdef VERSION_US_1_1
void logevent(int event);
#endif
int bossCheckParm(const char *parm);
int bossIsNextParm(void);
char *bossGetNextParm(void);
void bossMakeAll(void);
void sjeGsSetDefDBuff(short psm, short w, short h, short ztest, short zpsm, short clear, int fill);
void sjeGsSetHalfOffset(int buf, int dy);
void sjeGsSwapDBuff(int buf);
void bossMake(void);
void bossDmaFromSpr(unsigned int spraddr, void *addr, unsigned int size);
void bossTurtleCpu(void);
void bossTurtleGs(void);
void bossMainLoop(void);
void bossScreenDump(void);
void cpuMain(void);
void lockupalarm(int id, int time, int arg);
void gsMain(void);
int vblIntHandler(void);
void text_data_split(void);

#endif
