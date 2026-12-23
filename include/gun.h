#ifndef GUN_H
#define GUN_H

#include "gun_layout.h"

void gunSetAmmoToMax(GunChr *chr, int combo);
void gunPreload(void);
void gunRestart(void);
void gunReset(void);
void gunChrFire(ChrShotProp *prop, GunFlashChr *hand, int mode);
void gunRemoteFire(RemoteProp *prop, GunFlashChr *hand, int right, int repeat, int kind, int player);
void npcThrowGrenade(NtgProp *prop, float *vel, NtgProp *target);
int gunGetBulletType(GunHand *g);
void gunSetPlayerZoom(GunZoomPlayer *chr, int id);
int gunIsLeftGunVisible(GunFlashChr *hand);
void gunDetonateRemoteMines(GunChr *chr);
void gunChrMuzzleOff(GunProp *p, int hand);
void gunChrUpdate(GcuOwner *p, int left);
void gunTick(void);
void chrgunTick(void);
void gunGfx(void);
void gunEnd(void);
void gunAddAmmo(GunChr *chr, int ammotype, int amount);
void gunPickedUpAmmo(GunChr *chr, int ammotype, int flag);
int gunShouldSwitchToOnPickup(GunChr *chr, int combo);
int gunCanDetonateMines(GunChr *chr);
int gunIsPunching(GunHand *g);

extern int df;
extern int gunsinventory[33];
extern int offscreenshots;
extern int propershots;
extern int righthandprevammo;

extern GunSoundInfo gunSoundInfo[] __asm__("guns");
extern AmmoInfo ammoinfo[];
extern GunCurrentPlayer *currentplayer;
extern GunChrEntry *chrinfo;
extern GunPlayer *players;
extern unsigned int curgameparms[];
extern unsigned int unlockedcheats;
extern unsigned int selectedcheats;
extern unsigned int allowedcheats;
extern ComboPair guncombos[];
extern PartsInfo partInfo[] __asm__("guns");

extern GunInfo gunGuns[] __asm__("guns");
extern float gunG_SinTable[] __asm__("g_SinTable");

#endif
