<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../hittest/hittest.md) | [Up](../../Home.md) | [Next](../ilink/ilink.md)

# hud

Source: `src/hud/hud.c`

## Data

### struct HudWindow

```c
struct HudWindow
```

No docblock yet.

### struct HudTeamData

```c
struct HudTeamData
```

No docblock yet.

### struct HudTexBuf

```c
struct HudTexBuf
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

### struct HudVertex

```c
struct HudVertex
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

Builds the texture path of a bag icon.

Parameters:

- `index`: Index into the bag icon file table.

Returns: Formatted path in the shared format buffer.

Note: The result lives in the vafmt scratch buffer, so use it before the next format call.

### hudPreload

```c
void hudPreload(void);
```

Queues the HUD textures for loading, the blood and spot overlays, the bag icon and the weapon ammo icons.

Note: Clears the cached ammo texture slots to -1 so hudRestart can refill them.

### hudRestart

```c
void hudRestart(void);
```

Clears all per player HUD state and looks up the loaded textures.

### hudReset

```c
void hudReset(void);
```

Resets the HUD, which is the same work as a restart.

### hudMessage

```c
void hudMessage(int player, const char *msg);
```

Shows a text message on a player's HUD, or cancels it.

Parameters:

- `player`: Player index.
- `msg`: Message text, or null to cancel the current message.

Note: Text is truncated to 64 characters.

### hudMessageTick

```c
void hudMessageTick(int player);
```

Advances the message timer of a player and clears the message when its time is over.

Parameters:

- `player`: Player index.

Note: The display time is 150 frames in eu and 180 in the other versions, matching the 50 Hz and 60 Hz frame rates.

### hudMessageDraw

```c
void hudMessageDraw(int player);
```

Draws a player's HUD message with a slide in and out animation.

Parameters:

- `player`: Player index.

Note: The slide length is 25 in eu and 30 in the other versions.

### hudTick

```c
void hudTick(void);
```

Per frame HUD update for the current player, spinning the blood overlay and advancing score and message timers.

### hudShowScore

```c
void hudShowScore(int player, int val);
```

Starts or retargets the score popup of a player.

Parameters:

- `player`: Player index.
- `val`: Score value to show.

### drawTitleBox

```c
void drawTitleBox(int num, int x, int y, int w, int h, u32 bg);
```

Draws a shaded title bar with a body and a centered caption.

Parameters:

- `num`: Address of the caption string, passed as an int.
- `x`: Left edge in pixels.
- `y`: Top edge in pixels.
- `w`: Width in pixels, or -1 to fit the caption.
- `h`: Height in pixels.
- `bg`: Packed background color, its low byte is the alpha.

Note: The caption pointer comes in as an int for call compatibility with the original.

### hudBaseGfx

```c
void hudBaseGfx(void);
```

Draws the base HUD elements of the current player in the window corner, such as health, armor and the item bar.

### hudAmountBarGfx

```c
void hudAmountBarGfx(int x, int in_y, int w, int h, float amount);
```

Draws a horizontal bar filled to a fraction.

Parameters:

- `x`: Left edge in pixels.
- `in_y`: Top edge in pixels.
- `w`: Full width in pixels.
- `h`: Height in pixels.
- `amount`: Fill fraction from 0 to 1.

### drawValueBox

```c
void drawValueBox(int num, int str_arg, int x, int y, int w, int h, u32 bg, u32 fg, int flags);
```

Draws a titled box with a centered outlined value text.

Parameters:

- `num`: Address of the title string, passed as an int.
- `str_arg`: Address of the value string, passed as an int.
- `x`: Left edge in pixels.
- `y`: Top edge in pixels.
- `w`: Width in pixels.
- `h`: Height in pixels.
- `bg`: Packed background color.
- `fg`: Packed text color, its low byte is the outline alpha.
- `flags`: Non zero to draw the text with the shadow flag.

Note: Both strings come in as ints for call compatibility with the original.

### hudScoreWidth

```c
int hudScoreWidth(void);
```

Gets the width of the score box for the current game mode.

Returns: 100 for game mode 1 and 54 otherwise.

### hudScoreGfx

```c
void hudScoreGfx(int *input, int y, int xoff);
```

Draws the score box of the current player.

Parameters:

- `input`: Score data block of the player.
- `y`: Top edge in pixels.
- `xoff`: Horizontal offset added to the left margin.

### hudChallengeTimeLeftGfx

```c
void hudChallengeTimeLeftGfx(int y);
```

Draws the challenge time remaining as minutes and seconds.

Parameters:

- `y`: Top edge in pixels.

Note: The tick rate rounded up is 50 per second in eu and 60 in the other versions.

### hudChallengeScoreGfx

```c
int hudChallengeScoreGfx(int y);
```

Draws the challenge score box when a score exists.

Parameters:

- `y`: Top edge in pixels.

Returns: 1 when the box was drawn, else 0.

### hudLSScoreGfx

```c
void hudLSScoreGfx(int unused, int y, int xoff);
```

Draws the Last Stand score box in the color of the player.

Parameters:

- `unused`: Unused.
- `y`: Top edge in pixels.
- `xoff`: Horizontal offset added to the left margin.

### hudRankGfx

```c
void hudRankGfx(int *p, int y, int xoff);
```

Draws the rank of a player in the match as a first, second, third or numbered label.

Parameters:

- `p`: Score data block of the player.
- `y`: Top edge in pixels.
- `xoff`: Horizontal offset added to the left margin.

Note: The wording comes from a language table in the non english versions.

### hudBagIconGfx

```c
void hudBagIconGfx(int y);
```

Draws the icon of the bag the player holds, tinted with its team color in team games.

Parameters:

- `y`: Top edge in pixels.

### hudAmmoGfx

```c
void hudAmmoGfx(int *weapon, int unused, int x);
```

Draws the weapon icon and ammo count of a player.

Parameters:

- `weapon`: Weapon state block whose first word is the gun index.
- `unused`: Unused.
- `x`: Left edge in pixels.

### hudMinesGfx

```c
void hudMinesGfx(HudProp *prop, int y);
```

Draws the counters of the mines a player has attached.

Parameters:

- `prop`: Player prop whose mines are counted.
- `y`: Top edge in pixels.

Note: The layout shrinks with three or more local players.

### hudRadarGfx

```c
int hudRadarGfx(void);
```

Draws the radar of nearby targets around the current player, rotated by the heading.

Returns: Number of blips drawn.

### hudPainGfx

```c
void hudPainGfx(u32 colour);
```

Draws the pain flash around the screen edge as a vertex strip.

Parameters:

- `colour`: Packed color of the flash.

### hudMeterGfx

```c
void hudMeterGfx(int x, int y, int w, int h, u32 col, float startFrac, float endFrac, int flash_arg);
```

Draws a framed meter with a filled span and an optional flashing section.

Parameters:

- `x`: Left edge in pixels.
- `y`: Top edge in pixels.
- `w`: Width in pixels.
- `h`: Height in pixels.
- `col`: Packed fill color.
- `startFrac`: Start of the highlighted span as a fraction of the width.
- `endFrac`: End of the highlighted span as a fraction of the width.
- `flash_arg`: Flash intensity, only the low signed byte is used.

### hudGfx

```c
void hudGfx(void);
```

Draws the whole HUD of the current player for the frame.

Note: Does nothing on level 6 or outside game state 3.

### hudEnd

```c
void hudEnd(void);
```

Empty hook called when the level ends.

---

## Related

- Uses: [hud_layout](../../include/hud_layout.md)
- Used By: none
- Related Blobs: none
