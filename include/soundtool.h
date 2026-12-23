#ifndef SOUNDTOOL_H
#define SOUNDTOOL_H


#include "types.h"

typedef struct {
    char *name;
    char *fname;
    short adsr[5];
    u16 pitch;
    u16 vol;
    u16 flags;
    int loopStart;
    int loopEnd;
    int len;
} SoundDef;
void calcPitches(void);
void setcursound(int s);
void sounddataSave(void);
void soundtoolStart(void);

extern const char _st_rodata_start[];
extern int envmax[6];
extern float expdectable[128];
extern int first_sound __attribute__((section(".sdata")));
extern float lindectable[128];
extern float lininctable[128];
extern char st_s_ar[];
extern char st_s_dr[];
extern char st_s_pitch[];
extern char st_s_rr[];
extern char st_s_save[];
extern char st_s_sl[];
extern char st_s_sound[];
extern char st_s_sr[];
extern char st_s_vol[];

extern int menujoy;
extern int *currentplayer;
#if defined(VERSION_US_1_1)
extern const char _st_rodata_start[];
extern int envmax[6];
extern float lindectable[128];
extern float lininctable[128];
extern float expdectable[128];
#endif
#if !(defined(VERSION_US_1_1))
extern char st_s_save[];
extern char st_s_vol[];
extern char st_s_pitch[];
extern char st_s_rr[];
extern char st_s_sl[];
extern char st_s_sr[];
extern char st_s_dr[];
extern char st_s_ar[];
#endif
extern u8 flashalpha;
extern char st_first_sound_area[] __asm__("first_sound");
#endif
