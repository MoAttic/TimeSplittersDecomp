#ifndef HUD_H
#define HUD_H

#include "types.h"

#include "hud_layout.h"

typedef struct {
    int pad0;
    u32 col;
} HudTeamData;

char *hudGetBagIconFileName(int index);
void hudPreload(void);
void hudRestart(void);
void hudReset(void);
void hudMessage(int player, const char *msg);
void hudMessageTick(int player);
void hudMessageDraw(int player);
void hudTick(void);
void hudShowScore(int player, int val);
void hudBaseGfx(void);
void hudAmountBarGfx(int x, int in_y, int w, int h, float amount);
int hudScoreWidth(void);
void hudScoreGfx(int *input, int y, int xoff);
void hudChallengeTimeLeftGfx(int y);
int hudChallengeScoreGfx(int y);
void hudLSScoreGfx(int unused, int y, int xoff);
#if defined(VERSION_US_1_1)
void hudRankGfx(int *p, int y, int xoff);
#endif
#if !(defined(VERSION_US_1_1))
void hudRankGfx(int *p, int y, int xoff);
#endif
void hudBagIconGfx(int y);
void hudAmmoGfx(int *weapon, int unused, int x);
void hudMinesGfx(HudProp *prop, int y);
int hudRadarGfx(void);
void hudGfx(void);
void hudEnd(void);

extern char bagIconPathFormat[];
extern int bagicon;
extern char *bagiconfiles[];
extern float bludangle __attribute__((section(".sbss")));
extern char hudBagTimeLabel[];
extern char hudBaseFormat[];
extern char hudBloodTexName[];
extern char hudScoreLabel[];
extern char hudSpotTexName[];
extern int ti1[4];
extern int ti2[4];
extern int txammo[15];
extern int txbag;
extern int txblood;
extern char *txfilenames[15];
extern int txspot;

extern u8 flashalpha;
extern unsigned char fontflags;
extern HudFont *curfont;
extern HudParms hudparms[4];
extern HudPlayer *currentplayer;
extern int curgameparms[];
extern HudGun guns[];
extern float g_SinTable[];
extern char **languages[];
extern int tickframenum;
#if (defined(VERSION_US_1_1))
extern char hudFirst[] __asm__("flashcount.166-40");
extern char hudSecond[] __asm__("flashcount.166-32");
extern char hudThird[] __asm__("flashcount.166-24");
extern char hudRankFormat[] __asm__("flashcount.166-16");
extern char hudRankLabel[] __asm__("flashcount.166-8");
#endif
#if !((defined(VERSION_US_1_1)))
extern char *hudnth[][4] __asm__("nth.144");
#endif
extern int gameframe;
extern RadarChr *chrinfo;
#if defined(VERSION_US_1_1)
extern char pausedText[] __asm__("flashcount.166+8");
extern char escortText[] __asm__("hudBagTimeLabel+48");
#endif

extern HudTeamData hudTeamdata[] __asm__("teamdata");
extern HudTexBuf *hudThistexbuf __asm__("thistexbuf");
extern HudWindow hudWindow __asm__("window");
extern HudCombo hudGuncombos[] __asm__("guncombos");
extern HudAmmo hudAmmoinfo[] __asm__("ammoinfo");
#ifdef VERSION_US_1_1
extern RadarSpot spots[] __asm__("spots.156");
#endif
#if !(defined(VERSION_US_1_1))
extern RadarSpot spots[] __asm__("spots.157");
#endif
extern int *hudFront __asm__("front");
#ifdef VERSION_US_1_1
extern int flashcount __asm__("flashcount.166");
#endif
#if !(defined(VERSION_US_1_1))
extern int flashcount __asm__("flashcount.167");
#endif

#endif
