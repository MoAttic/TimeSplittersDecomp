#ifndef SOUNDTOOL_H
#define SOUNDTOOL_H


#include "types.h"
#include "soundtool_layout.h"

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

extern SoundDef soundtoolSounds[1215] __asm__("sounds");
extern SoundtoolFrontState *soundtoolFront __asm__("front");
extern SoundtoolZoomBox soundtoolZoomboxes[] __asm__("zoomboxes");
extern StWindow soundtoolWindow __asm__("window");
#if defined(VERSION_US_1_1)
extern SndToolState snd __attribute__((section(".sdata")));
#endif
#if defined(VERSION_US_1_1)
extern SoundtoolGvVal gv_volume;
#endif
#if defined(VERSION_US_1_1)
extern SoundtoolMenu main_menu;
#endif
#if defined(VERSION_US_1_1)
extern SoundtoolMenuItem i0000[12];
#endif
#if defined(VERSION_US_1_1)
extern SoundtoolMenu soundselect_menu;
#endif
#if defined(VERSION_US_1_1)
extern SoundtoolMenuItem soundselect_menuitems[21];
#endif
#if defined(VERSION_US_1_1)
extern SoundtoolPageDef main_page __asm__("main_page__0031e450");
#endif
#if defined(VERSION_US_1_1)
extern SoundtoolPageDef soundtoolMessage_page __asm__("message_page__0031e278");
#endif

#endif
