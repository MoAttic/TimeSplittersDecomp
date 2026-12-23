#ifndef BOSS_H
#define BOSS_H


#include "boss_layout.h"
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

extern char _gp[] __attribute__((section(".sdata")));
extern int alarm_activated;
extern unsigned char base_ptr[];
extern int bgcurtris;
extern int bgroomsdrawn;
extern int bgtris;
extern char bossCpuMainStart[];
extern char bossDmaFailed[];
extern char bossGsNotDoneEnd[];
extern char bossGsNotDoneStart[];
extern char bossILink[];
extern char bossIopImage[];
extern char bossModule1[];
extern char bossModule2[];
extern char bossModule3[];
extern char bossModule4[];
extern char bossModule5[];
extern char bossModule6[];
extern char bossModule7[];
extern char bossModule8[];
extern char bossPropView[];
extern int bosscammode;
extern int bosscampropnum;
extern int bufffree_sid;
extern int cpu_tid;
extern volatile int cpudone;
extern unsigned int cpustack[32768];
extern int cur_language;
extern volatile int curcpudmabuf;
extern volatile int curgsdmabuf;
extern char *defaultargs[];
extern int displayallfileops;
extern unsigned int dmalists[2];
extern char *english[];
extern int framedropcount;
extern char *french[];
extern char *german[];
extern float gfxendtime;
extern float gfxstarttime;
extern int gs_tid;
extern int gsavail_sid;
extern int gsdone_sid;
extern unsigned int gsstack[16384];
extern int gsstart_sid;
extern char *italian[];
extern int lastfrbuf;
extern volatile int li5;
extern volatile int li6;
extern int lognum;
extern int lvend;
extern int maxdmalistlen;
extern unsigned char membuffer[];
extern int myargc;
extern char **myargv;
extern int numdmafail;
extern int parmfound;
extern int restart;
extern char *spanish[];
extern int ucodecycles;
extern int ucodetris;

#if defined(VERSION_US_1_1)
extern int firsttime __asm__("firsttime.132");
extern int lvfirstframe __asm__("lvfirstframe.133");
#endif
#if !(defined(VERSION_US_1_1))
extern int firsttime __asm__("firsttime.129");
extern int lvfirstframe __asm__("lvfirstframe.130");
#endif
#if defined(VERSION_US_1_1)
extern int bossCpuCount __asm__("count.134");
extern float lastgfxstarttime;
#endif
#if !(defined(VERSION_US_1_1))
extern volatile float lastgfxstarttime;
#endif
extern float lastgfxendtime;

extern unsigned char db[];
extern DmaChan *dmaSpr;
extern DmaChan *dmaVif1;
extern BossPlayer *bossPlayers __asm__("players");
extern BossPlayer *bossCurrentplayer __asm__("currentplayer");
extern int lvnumplayers;
extern int lvlevelnum;
extern int turtlecpu;
extern int turtlegs;
extern int gamestate;
extern BossTag *bossGfxtag __asm__("gfxtag");
extern char ucode_loadstart[];
extern char ucode_loadend[];
extern int bossWindow[] __asm__("window");
extern volatile BossDbInfo dbinfo[2];
extern BossParms bossgameparms;

extern volatile int gsdone;
extern int gsdone;

#endif
