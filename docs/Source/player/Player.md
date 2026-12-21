<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Pad) | [Up](Home) | [Next](Car)

# Player

Source: `src/player/player.c`

## Data

### struct PlayerWin

```c
struct PlayerWin
```

No docblock yet.

### struct PlayerChallengeSetup

```c
struct PlayerChallengeSetup
```

No docblock yet.

### struct PlayerStartGunChr

```c
struct PlayerStartGunChr
```

No docblock yet.

### struct PlayerStartGunProp

```c
struct PlayerStartGunProp
```

No docblock yet.

### struct PlayerStartGun

```c
struct PlayerStartGun
```

No docblock yet.

### struct PlayerSignon

```c
struct PlayerSignon
```

No docblock yet.

### struct StartRef

```c
struct StartRef
```

No docblock yet.

### struct StartLevel

```c
struct StartLevel
```

No docblock yet.

### struct StartPad

```c
struct StartPad
```

No docblock yet.

### struct StartChr

```c
struct StartChr
```

No docblock yet.

### struct StartProp

```c
struct StartProp
```

No docblock yet.

### struct StartPlayer

```c
struct StartPlayer
```

No docblock yet.

### struct PscControls

```c
struct PscControls
```

No docblock yet.

### struct PscConfig

```c
struct PscConfig
```

No docblock yet.

### struct PscPlayer

```c
struct PscPlayer
```

No docblock yet.

### struct PlayerPos

```c
struct PlayerPos
```

No docblock yet.

### struct RestartPlayer

```c
struct RestartPlayer
```

No docblock yet.

### struct RestartProp

```c
struct RestartProp
```

No docblock yet.

### struct RestartDef

```c
struct RestartDef
```

No docblock yet.

### struct RestartParms

```c
struct RestartParms
```

No docblock yet.

### struct RestartHud

```c
struct RestartHud
```

No docblock yet.

### struct PlayerClearChr

```c
struct PlayerClearChr
```

No docblock yet.

### struct PlayerClearProp

```c
struct PlayerClearProp
```

No docblock yet.

### struct PlayerClear

```c
struct PlayerClear
```

No docblock yet.

### struct PrChrDef

```c
struct PrChrDef
```

No docblock yet.

### struct PrOb

```c
struct PrOb
```

No docblock yet.

### struct PrProp

```c
struct PrProp
```

No docblock yet.

### struct PrChr

```c
struct PrChr
```

No docblock yet.

### struct PrTarget

```c
struct PrTarget
```

No docblock yet.

### struct PrPlayer

```c
struct PrPlayer
```

No docblock yet.

### struct PrHud

```c
struct PrHud
```

No docblock yet.

### struct PlayerDieChr

```c
struct PlayerDieChr
```

No docblock yet.

### struct PlayerDieProp

```c
struct PlayerDieProp
```

No docblock yet.

### struct PlayerDie

```c
struct PlayerDie
```

No docblock yet.

### struct PlayerHud

```c
struct PlayerHud
```

No docblock yet.

### struct AaModel

```c
struct AaModel
```

No docblock yet.

### struct AaObj

```c
struct AaObj
```

No docblock yet.

### struct AaPChr

```c
struct AaPChr
```

No docblock yet.

### struct AaProp

```c
struct AaProp
```

No docblock yet.

### struct AaTarget

```c
struct AaTarget
```

No docblock yet.

### struct AaPlayer

```c
struct AaPlayer
```

No docblock yet.

### struct AaChr

```c
struct AaChr
```

No docblock yet.

### struct AaHit

```c
struct AaHit
```

No docblock yet.

### struct AaCur

```c
struct AaCur
```

No docblock yet.

### struct ViewChr

```c
struct ViewChr
```

No docblock yet.

### struct ViewActor

```c
struct ViewActor
```

No docblock yet.

### struct ViewPlayer

```c
struct ViewPlayer
```

No docblock yet.

## Functions

### playerprintpos

```c
void playerprintpos(void);
```

No docblock yet.

### playerSetWindow

```c
void playerSetWindow(PlayerWin *w);
```

No docblock yet.

### playerSetStartGun

```c
void playerSetStartGun(PlayerStartGun *p);
```

No docblock yet.

### playerSetStartPos

```c
void playerSetStartPos(void *player);
```

No docblock yet.

### playerPreload

```c
void playerPreload(void);
```

No docblock yet.

### playerSetControls

```c
void playerSetControls(PscPlayer *p);
```

No docblock yet.

### playerRestart

```c
void playerRestart(void);
```

No docblock yet.

### playerReset

```c
void playerReset(void);
```

No docblock yet.

### playerClearGuns

```c
void playerClearGuns(PlayerPos *player);
```

No docblock yet.

### playerDirtyPosReset

```c
void playerDirtyPosReset(void);
```

No docblock yet.

### playerRespawn

```c
void playerRespawn(void);
```

No docblock yet.

### playerDeathMessage

```c
void playerDeathMessage(PlayerDie *player);
```

No docblock yet.

### playerDie

```c
void playerDie(PlayerDie *p, PlayerDieProp *killer, int a1, int a2, int a3, int a4, int a5);
```

No docblock yet.

### playerOnGroundDie

```c
void playerOnGroundDie(PlayerDie *p, int a1, int a2, int a3, int a4, int a5);
```

No docblock yet.

### playerMessage

```c
void playerMessage(PlayerWin *player, const unsigned char *message);
```

No docblock yet.

### playerAutoAimRestart

```c
void playerAutoAimRestart(void);
```

No docblock yet.

### playerAutoAimCalc

```c
void playerAutoAimCalc(float *a, float *dir, float *out);
```

No docblock yet.

### playerAutoAimTick

```c
void playerAutoAimTick(void);
```

No docblock yet.

### playerDeathView

```c
void playerDeathView(void);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
