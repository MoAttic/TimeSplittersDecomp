<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Cartridge) | [Up](Home) | [Next](Hittest)

# Gun

Source: `src/gun/gun.c`

## Data

### struct GunFlashOb

```c
struct GunFlashOb
```

No docblock yet.

### struct GunFlashInfo

```c
struct GunFlashInfo
```

No docblock yet.

### struct GunFlashChr

```c
struct GunFlashChr
```

No docblock yet.

### struct GunSwitchPlayer

```c
struct GunSwitchPlayer
```

No docblock yet.

### struct GunSwitchProp

```c
struct GunSwitchProp
```

No docblock yet.

### struct GunChr

```c
struct GunChr
```

No docblock yet.

### struct GunZoomPlayer

```c
struct GunZoomPlayer
```

No docblock yet.

### struct GunProp

```c
struct GunProp
```

No docblock yet.

### struct GunCombo

```c
struct GunCombo
```

No docblock yet.

### struct GunHand

```c
struct GunHand
```

No docblock yet.

### struct GunPlayer

```c
struct GunPlayer
```

No docblock yet.

### struct GunCurrentPlayer

```c
struct GunCurrentPlayer
```

No docblock yet.

### struct GunChrEntry

```c
struct GunChrEntry
```

No docblock yet.

### struct AmmoInfo

```c
struct AmmoInfo
```

No docblock yet.

### struct GunHandInfo

```c
struct GunHandInfo
```

No docblock yet.

### struct GunSoundInfo

```c
struct GunSoundInfo
```

No docblock yet.

### struct GunInfo

```c
struct GunInfo
```

No docblock yet.

### struct GcuProp

```c
struct GcuProp
```

No docblock yet.

### struct FuseSeg

```c
struct FuseSeg
```

No docblock yet.

### struct FuseOb

```c
struct FuseOb
```

No docblock yet.

### struct ReloadView

```c
struct ReloadView
```

No docblock yet.

### struct CaseHand

```c
struct CaseHand
```

No docblock yet.

### struct CaseView

```c
struct CaseView
```

No docblock yet.

### struct CaseGun

```c
struct CaseGun
```

No docblock yet.

### struct ShotMode

```c
struct ShotMode
```

No docblock yet.

### struct ShotGun

```c
struct ShotGun
```

No docblock yet.

### struct ShotView

```c
struct ShotView
```

No docblock yet.

### struct ShotVector

```c
struct ShotVector
```

No docblock yet.

### struct FireMode

```c
struct FireMode
```

No docblock yet.

### struct ChrShooter

```c
struct ChrShooter
```

No docblock yet.

### struct ChrShotModel

```c
struct ChrShotModel
```

No docblock yet.

### struct ChrShotProp

```c
struct ChrShotProp
```

No docblock yet.

### struct RemoteSegment

```c
struct RemoteSegment
```

No docblock yet.

### struct RemoteModel

```c
struct RemoteModel
```

No docblock yet.

### struct RemotePlayer

```c
struct RemotePlayer
```

No docblock yet.

### struct RemoteOwner

```c
struct RemoteOwner
```

No docblock yet.

### struct RemoteState

```c
struct RemoteState
```

No docblock yet.

### struct RemoteProp

```c
struct RemoteProp
```

No docblock yet.

### struct RemoteMode

```c
struct RemoteMode
```

No docblock yet.

### struct NtgShot

```c
struct NtgShot
```

No docblock yet.

### struct NtgModel

```c
struct NtgModel
```

No docblock yet.

### struct NtgOb

```c
struct NtgOb
```

No docblock yet.

### struct NtgChr

```c
struct NtgChr
```

No docblock yet.

### struct NtgProp

```c
struct NtgProp
```

No docblock yet.

### struct FireEffect

```c
struct FireEffect
```

No docblock yet.

### struct FireActor

```c
struct FireActor
```

No docblock yet.

### struct EffectMode

```c
struct EffectMode
```

No docblock yet.

### struct FireView

```c
struct FireView
```

No docblock yet.

### struct ResetGunSub

```c
struct ResetGunSub
```

No docblock yet.

### struct ResetGun

```c
struct ResetGun
```

No docblock yet.

### struct ResetGunOwner

```c
struct ResetGunOwner
```

No docblock yet.

### struct PartsView

```c
struct PartsView
```

No docblock yet.

### struct PartsMode

```c
struct PartsMode
```

No docblock yet.

### struct PartsInfo

```c
struct PartsInfo
```

No docblock yet.

### struct FuseGun

```c
struct FuseGun
```

No docblock yet.

### struct FusePlayer

```c
struct FusePlayer
```

No docblock yet.

### struct GcuHand

```c
struct GcuHand
```

No docblock yet.

### struct GcuSub

```c
struct GcuSub
```

No docblock yet.

### struct GcuObj

```c
struct GcuObj
```

No docblock yet.

### struct GcuPos

```c
struct GcuPos
```

No docblock yet.

### struct GcuChr

```c
struct GcuChr
```

No docblock yet.

### struct GcuOwner

```c
struct GcuOwner
```

No docblock yet.

### struct GcuGun

```c
struct GcuGun
```

No docblock yet.

### struct CpgOb

```c
struct CpgOb
```

No docblock yet.

### struct CpgPlayer

```c
struct CpgPlayer
```

No docblock yet.

### struct CpgInfo

```c
struct CpgInfo
```

No docblock yet.

### struct TickPlayer

```c
struct TickPlayer
```

No docblock yet.

## Functions

### gunSetAmmoToMax

```c
void gunSetAmmoToMax(GunChr *chr, int combo);
```

No docblock yet.

### gunPreload

```c
void gunPreload(void);
```

No docblock yet.

### gunRestart

```c
void gunRestart(void);
```

No docblock yet.

### gunReset

```c
void gunReset(void);
```

No docblock yet.

### getnextcombo

```c
int getnextcombo(GunChr *chr);
```

No docblock yet.

### getmostpowerfulcombo

```c
int getmostpowerfulcombo(GunHand *g);
```

No docblock yet.

### getprevcombo

```c
int getprevcombo(GunChr *chr);
```

No docblock yet.

### changeToComboWithAmmo

```c
void changeToComboWithAmmo(GunHand *g);
```

No docblock yet.

### gunReloadCore

```c
int gunReloadCore(GunChr *chr, GunFlashChr *hand, void *view);
```

No docblock yet.

### gunReload

```c
void gunReload(GunChr *chr, GunFlashChr *hand, ReloadView *view, int manual, int left);
```

No docblock yet.

### gunFireSfx

```c
void gunFireSfx(GunFlashChr *hand, int right, float *position);
```

No docblock yet.

### fireCartridges

```c
void fireCartridges(CaseView *v, CaseHand *hand, CaseGun *gun, int *mode);
```

No docblock yet.

### chrMuzzleFlash

```c
void chrMuzzleFlash(GunFlashChr *c);
```

No docblock yet.

### playerFireShots

```c
void playerFireShots(ReloadView *view);
```

No docblock yet.

### gunPlayerFire

```c
void gunPlayerFire(GunFlashChr *hand, ReloadView *view, int mode, int alt, int left);
```

No docblock yet.

### gunChrFire

```c
void gunChrFire(ChrShotProp *prop, GunFlashChr *hand, int mode);
```

No docblock yet.

### gunRemoteFire

```c
void gunRemoteFire(RemoteProp *prop, GunFlashChr *hand, int right, int repeat, int kind, int player);
```

No docblock yet.

### npcThrowGrenade

```c
void npcThrowGrenade(NtgProp *prop, float *vel, NtgProp *target);
```

No docblock yet.

### gunGetBulletType

```c
int gunGetBulletType(GunHand *g);
```

No docblock yet.

### gunFire

```c
void gunFire(NtgProp *prop, NtgShot *hand, int viewAddr, int right, float *velocity, int source, int player, int id);
```

No docblock yet.

### resetPlayerGunReload

```c
void resetPlayerGunReload(ResetGun *g, GunFlashChr *c);
```

No docblock yet.

### resetPlayerGun

```c
void resetPlayerGun(ResetGun *g, ResetGunOwner *p);
```

No docblock yet.

### gunUpdateParts

```c
void gunUpdateParts(PartsView *v, GunFlashChr *hand);
```

No docblock yet.

### updateShotgunReload

```c
void updateShotgunReload(ReloadView *v, GunFlashChr *hand);
```

No docblock yet.

### updateFuse

```c
void updateFuse(FuseGun *g, float frac);
```

No docblock yet.

### gunSetPlayerZoom

```c
void gunSetPlayerZoom(GunZoomPlayer *chr, int id);
```

No docblock yet.

### gunCreatePlayerGun

```c
void gunCreatePlayerGun(ResetGun *g, GcuHand *hand, int left);
```

No docblock yet.

### gunIsLeftGunVisible

```c
int gunIsLeftGunVisible(GunFlashChr *hand);
```

No docblock yet.

### gunDetonateRemoteMines

```c
void gunDetonateRemoteMines(GunChr *chr);
```

No docblock yet.

### gunChrMuzzleOff

```c
void gunChrMuzzleOff(GunProp *p, int hand);
```

No docblock yet.

### gunChrUpdate

```c
void gunChrUpdate(GcuOwner *p, int left);
```

No docblock yet.

### gunTick

```c
void gunTick(void);
```

No docblock yet.

### chrgunTick

```c
void chrgunTick(void);
```

No docblock yet.

### gunGfx

```c
void gunGfx(void);
```

No docblock yet.

### gunEnd

```c
void gunEnd(void);
```

No docblock yet.

### gunAddAmmo

```c
void gunAddAmmo(GunChr *chr, int ammotype, int amount);
```

No docblock yet.

### gunGetGunAmmo

```c
int gunGetGunAmmo(GunChr *chr, int ammotype);
```

No docblock yet.

### gunShouldSwitchTo

```c
int gunShouldSwitchTo(GunHand *g, int idx);
```

No docblock yet.

### gunPickedUpAmmo

```c
void gunPickedUpAmmo(GunChr *chr, int ammotype, int flag);
```

No docblock yet.

### gunShouldSwitchToOnPickup

```c
int gunShouldSwitchToOnPickup(GunChr *chr, int combo);
```

No docblock yet.

### gunDebugPrintStats

```c
void gunDebugPrintStats(void);
```

No docblock yet.

### gunShouldKeepWithNoAmmo

```c
int gunShouldKeepWithNoAmmo(GunChr *chr, int type);
```

No docblock yet.

### gunCanDetonateMines

```c
int gunCanDetonateMines(GunChr *chr);
```

No docblock yet.

### gunLeftHandAble

```c
int gunLeftHandAble(GunHand *g);
```

No docblock yet.

### gunRightHandAble

```c
int gunRightHandAble(GunHand *g);
```

No docblock yet.

### gunLeftHandActive

```c
int gunLeftHandActive(GunHand *g);
```

No docblock yet.

### gunRightHandActive

```c
int gunRightHandActive(GunHand *g);
```

No docblock yet.

### gunBothHandsActive

```c
int gunBothHandsActive(GunHand *g);
```

No docblock yet.

### gunIsPunching

```c
int gunIsPunching(GunHand *g);
```

No docblock yet.

### gunDoesAutoAim

```c
int gunDoesAutoAim(GunHand *g);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
