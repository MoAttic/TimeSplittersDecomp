#ifndef SOUND_H
#define SOUND_H

#include "types.h"

#include "sound_layout.h"

void soundMake(void);
void soundSelectBuffer(int idx);
void soundResetBuffer(int idx);
void soundRestart(void);
void soundReset(void);
void soundRestartAfter(void);
void soundResetAfter(void);
void soundPreload(void);
void soundEnd(void);
void soundSetChannel(int core, int voice);
void soundBatchExec(void);
void soundBatchReset(void);
void soundCalcVol(SoundEntry *entry, float *pos, int *left, int *right, float dist, int range);
void announceTick(void);
void soundTick(void);
void soundLoad(int snd);
void soundStop(int ch);
void soundDelayStop(int idx);
int soundStart(int snd, float *pos);
void getNextChannel(int *pc, int *pv);
int soundStartRange(int snd, float *pos, int range, float dist);
int soundDelayStartEx(int snd, float *pos, int vol, int delay);
int soundStartLoop(int snd, float *pos);
int soundStartLoopRange(int snd, float *pos, float dist);
void soundSetLoopPos(int ch, float *pos);
void soundAddPreLoad(int snd);

extern float s_sdata_fltmax[];

extern int tickframesi;
extern u8 scratchbuffer[];
extern int gv_playsound[];
extern int tickframenum;

extern u8 sounds[];

extern SoundPlayer *players;
extern SoundSlot soundslots[] __asm__("sounds");
extern SoundEntry soundtab[] __asm__("sounds");

#endif

#ifdef SOUND_NAMES_FLTMAX
/**
 * Names the scalar storage of sound.c as the array s_sdata_fltmax. Only sound.c asks for this, after its
 * last use, so that every use addresses an array of unknown size.
 */
extern float s_sdata_fltmax[1] __attribute__((alias("s_fltmaxStorage")));
#endif
