#ifndef SOUNDTOOL_H
#define SOUNDTOOL_H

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

#endif
