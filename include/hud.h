#ifndef HUD_H
#define HUD_H

#include "types.h"

#include "hud_layout.h"

/**
 * View of a team table entry that exposes its colour.
 * @behavior teamdata is a static table. The HUD reads colours to tint the bag icon, radar blips and the escort title;
 * team numbers start at 1, so lookups use teamdata minus one.
 */
typedef struct {
    /** Not accessed by the HUD. */
    int pad0;
    /** Packed team colour. */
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
extern struct PlayerRecord *currentplayer;
extern int curgameparms[];
extern HudGun guns[];
extern float g_SinTable[];
extern char **languages[];
extern int tickframenum;
#if (defined(VERSION_US_1_1))
extern char hudFirst[];
extern char hudSecond[];
extern char hudThird[];
extern char hudRankFormat[];
extern char hudRankLabel[];
#endif
#if !((defined(VERSION_US_1_1)))
extern char *nth[][4];
#endif
extern int gameframe;
extern RadarChr *chrinfo;
#if defined(VERSION_US_1_1)
extern char pausedText[];
extern char escortText[];
#endif

extern HudTeamData teamdata[];
extern HudTexBuf *thistexbuf;
extern HudWindow window;
extern HudCombo guncombos[];
extern HudAmmo ammoinfo[];
extern RadarSpot spots[];
extern int *front;
extern int flashcount;

#endif
