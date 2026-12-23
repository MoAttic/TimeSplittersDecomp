#ifndef MUSIC_H
#define MUSIC_H

#include "music_layout.h"

void musicPrintState(void);
int musicDefinitelyStopped(void);
void musicSetVol(int vol, int immediate);
void musicSetFrontEndVolume(void);
void musicMake(void);
void musicRestart(void);
void musicReset(void);
void musicEnd(void);
void musicTick(void);

extern MusicGameVar gv_playmusic;

#endif
