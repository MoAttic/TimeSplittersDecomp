#ifndef SOUNDTOOL_H
#define SOUNDTOOL_H


#include "types.h"
#include "soundtool_layout.h"

/**
 * Definition of one game sound, edited by the sound tool and saved back as source text.
 * @behavior The static sounds array holds 1215 of them. Playback code aliases the same memory as SoundEntry, reusing
 * the last three words for load state.
 * @note In the running game loopStart, loopEnd and len hold the sound memory address, the EE data address and the byte
 * size.
 */
typedef struct {
    /** Display name; borrowed static string. */
    char *name;
    /** Sample file name; borrowed static string. */
    char *fname;
    /** Attack, decay, sustain rate, sustain level (0 to 15) and release values. */
    short adsr[5];
    /** SPU pitch value. */
    u16 pitch;
    /** Volume as a percentage, 0 to 100. */
    u16 vol;
    /** 0x1 gun, 0x2 character, 0x4 front end, 0x8 level specific (level in bits 8 to 15), 0x10 special. */
    u16 flags;
    /** Sound memory address at run time (SoundEntry bufOffset). */
    int loopStart;
    /** EE data address at run time (SoundEntry data). */
    int loopEnd;
    /** Sample size in bytes; the tool shows a duration of len * 1000 / 22528 ms. */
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
extern u8 flashalpha;
extern char st_first_sound_area[] __asm__("first_sound");

extern SoundDef sounds[1215];
extern SoundtoolFrontState *front;
extern SoundtoolZoomBox zoomboxes[];
extern StWindow window;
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
extern SoundtoolPageDef main_page;
#endif
#if defined(VERSION_US_1_1)
extern SoundtoolPageDef message_page;
#endif

#endif
