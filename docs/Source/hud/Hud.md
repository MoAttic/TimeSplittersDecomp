<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Hittest) | [Up](Home) | [Next](Ilink)

# Hud

Source: `src/hud/hud.c`

## Data

### struct HudParms

```c
struct HudParms
```

No docblock yet.

### struct HudPlayer

```c
struct HudPlayer
```

No docblock yet.

### struct HudWindow

```c
struct HudWindow
```

No docblock yet.

### struct HudFont

```c
struct HudFont
```

No docblock yet.

### struct HudTeamData

```c
struct HudTeamData
```

No docblock yet.

### struct HudTexInfo

```c
struct HudTexInfo
```

No docblock yet.

### struct HudTexBuf

```c
struct HudTexBuf
```

No docblock yet.

### struct HudProp

```c
struct HudProp
```

No docblock yet.

### struct HudBagData

```c
struct HudBagData
```

No docblock yet.

### struct HudPlayerData

```c
struct HudPlayerData
```

No docblock yet.

### struct HudPlayerFull

```c
struct HudPlayerFull
```

No docblock yet.

### struct HudTexName

```c
struct HudTexName
```

No docblock yet.

### struct HudGun

```c
struct HudGun
```

No docblock yet.

### struct HudCombo

```c
struct HudCombo
```

No docblock yet.

### struct HudAmmo

```c
struct HudAmmo
```

No docblock yet.

### struct HudItem

```c
struct HudItem
```

No docblock yet.

### struct HudSetup

```c
struct HudSetup
```

No docblock yet.

### struct HudLSData

```c
struct HudLSData
```

No docblock yet.

### struct HudVertex

```c
struct HudVertex
```

No docblock yet.

### struct RadarProp

```c
struct RadarProp
```

No docblock yet.

### struct RadarChr

```c
struct RadarChr
```

No docblock yet.

### struct RadarSpot

```c
struct RadarSpot
```

No docblock yet.

### struct RadarPair

```c
struct RadarPair
```

No docblock yet.

## Functions

### hudGetBagIconFileName

```c
char *hudGetBagIconFileName(int index);
```

No docblock yet.

### hudPreload

```c
void hudPreload(void);
```

No docblock yet.

### hudRestart

```c
void hudRestart(void);
```

No docblock yet.

### hudReset

```c
void hudReset(void);
```

No docblock yet.

### hudMessage

```c
void hudMessage(int player, const char *msg);
```

No docblock yet.

### hudMessageTick

```c
void hudMessageTick(int player);
```

No docblock yet.

### hudMessageDraw

```c
void hudMessageDraw(int player);
```

No docblock yet.

### hudTick

```c
void hudTick(void);
```

No docblock yet.

### hudShowScore

```c
void hudShowScore(int player, int val);
```

No docblock yet.

### drawTitleBox

```c
void drawTitleBox(int num, int x, int y, int w, int h, u32 bg);
```

No docblock yet.

### hudBaseGfx

```c
void hudBaseGfx(void);
```

No docblock yet.

### hudAmountBarGfx

```c
void hudAmountBarGfx(int x, int in_y, int w, int h, float amount);
```

No docblock yet.

### drawValueBox

```c
void drawValueBox(int num, int str_arg, int x, int y, int w, int h, u32 bg, u32 fg, int flags);
```

No docblock yet.

### hudScoreWidth

```c
int hudScoreWidth(void);
```

No docblock yet.

### hudScoreGfx

```c
void hudScoreGfx(int *input, int y, int xoff);
```

No docblock yet.

### hudChallengeTimeLeftGfx

```c
void hudChallengeTimeLeftGfx(int y);
```

No docblock yet.

### hudChallengeScoreGfx

```c
int hudChallengeScoreGfx(int y);
```

No docblock yet.

### hudLSScoreGfx

```c
void hudLSScoreGfx(int unused, int y, int xoff);
```

No docblock yet.

### hudRankGfx

```c
void hudRankGfx(int *p, int y, int xoff);
```

No docblock yet.

### hudBagIconGfx

```c
void hudBagIconGfx(int y);
```

No docblock yet.

### hudAmmoGfx

```c
void hudAmmoGfx(int *weapon, int unused, int x);
```

No docblock yet.

### hudMinesGfx

```c
void hudMinesGfx(HudProp *prop, int y);
```

No docblock yet.

### hudRadarGfx

```c
int hudRadarGfx(void);
```

No docblock yet.

### hudPainGfx

```c
void hudPainGfx(u32 colour);
```

No docblock yet.

### hudMeterGfx

```c
void hudMeterGfx(int x, int y, int w, int h, u32 col, float f1, float f2, int flash_arg);
```

No docblock yet.

### hudGfx

```c
void hudGfx(void);
```

No docblock yet.

### hudEnd

```c
void hudEnd(void);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
