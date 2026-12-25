<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../hittest/hittest.md) | [Up](../../Home.md) | [Next](../ilink/ilink.md)

# hud

Source: `src/hud/hud.c`

## Data

### struct HudVertex

```c
struct HudVertex
```

One vertex of a triangle strip passed to dlDrawTriangleStrip.

Behavior:

- The radar builds a strip of these on the stack for the frame it draws.

### struct RadarPair

```c
struct RadarPair
```

One segment of the radar ellipse: the centre vertex followed by a rim vertex.

Behavior:

- hudRadarGfx writes these into the triangle strip it draws.

## Functions

### hudGetBagIconFileName

```c
char *hudGetBagIconFileName(int index);
```

Pointer hazard: index is not range checked.

Builds the texture path of a bag icon.

Behavior:

- Formats bagiconfiles[index] with bagIconPathFormat through vafmt, overwriting its shared buffer.

Parameters:

- `index`: Index into the bag icon file table.

Returns: Path in the shared vafmt buffer, valid only until the next vafmt call.

### hudPreload

```c
void hudPreload(void);
```

Queues the HUD textures of the level: blood and spot overlays, weapon ammo icons and the bag icon.

Behavior:

- Sets ti2[1] and ti2[2], calls preloadAddTexName for each texture, clears txammo to -1 and txfilenames to 0, then records the ammo icons of the five combo slots (plus the challenge weapon when curgameparms[20] has 0x20). Sets bagicon from the game mode, level and arcade bag items, or -1.

Note: hudRestart later turns the queued names into texture ids.

### hudRestart

```c
void hudRestart(void);
```

Clears the state of all players' HUDs and resolves the queued textures.

Behavior:

- Zeroes hudparms, sets txblood, txspot and txbag (-1 without a bag icon), fills txammo for every recorded file name, resets bludangle, and copies txammo[6] into slots 7 to 9.

Invariants:

- hudPreload MUST have queued the textures first.

### hudReset

```c
void hudReset(void);
```

Resets the HUD by restarting it.

Behavior:

- Calls hudRestart, with all its side effects.

### hudMessage

```c
void hudMessage(int player, const char *msg);
```

Pointer hazard: In versions other than us-1.1, drawing an empty string calls exit (see hudMessageDraw).

Shows a text message on a player's HUD, or cancels the current one.

Behavior:

- A non null msg is copied into the player's message buffer and msgtimer is set to 1. A null msg sets msgtimer to 0.

Parameters:

- `player`: Player index, 0 to 3. Not checked.
- `msg`: Message text, or null to cancel.

Note: The text is cut to 63 characters: 64 bytes are copied and the last is then cleared.

### hudMessageTick

```c
void hudMessageTick(int player);
```

Ages a player's message and expires it when its display time is over.

Behavior:

- Adds updateframesi to a running msgtimer and sets it to 0 once it reaches 150 ticks (eu) or 180 (other versions).

Parameters:

- `player`: Player index, 0 to 3. Not checked.

### hudMessageDraw

```c
void hudMessageDraw(int player);
```

Pointer hazard: Except in us-1.1, calls exit(0) if the line offset is at or past the message length, which happens for an empty message.

Draws a player's HUD message centred near the bottom of the window, sliding in and out.

Behavior:

- Does nothing while msgtimer is 0. Draws each newline separated line with textOutline: it slides in from the right for the first slide ticks and out to the left after 5 slides. A leading ~ picks a second colour, a leading backquote adds half a line of space. Changes the font and dither matrix, then restores them; temporarily overwrites newlines in the message.

Parameters:

- `player`: Player index, 0 to 3. Not checked.

Note: The slide lasts 25 ticks in eu and 30 in the other versions.

### hudTick

```c
void hudTick(void);
```

Advances the HUD timers of the current player each frame.

Behavior:

- Player 0 also turns bludangle by 0.6 degrees, wrapped below 360. Holds painTimer at full (500 eu, 600 others) while deathState is 4, else counts it down; counts down flashTimer; advances the score popup and calls hudMessageTick.

### hudShowScore

```c
void hudShowScore(int player, int val);
```

Starts or extends the score popup of a player.

Behavior:

- Sets scoreval to val. An idle popup starts at scoretime 1. A popup in its last 32 ticks is mirrored (scoretime = val - scoretime) so it slides back in; otherwise it keeps running.

Parameters:

- `player`: Player index, 0 to 3. Not checked.
- `val`: Popup duration in frame ticks. The slide in and out each take 32 ticks.

### drawTitleBox

```c
void drawTitleBox(int num, int x, int y, int w, int h, u32 bg);
```

Draws a title bar with a centred caption and a shaded body below it.

Behavior:

- Fills the bar, adds a vertical gradient body if h exceeds the line height, and draws the outlined caption in font 2. Restores the font, but clears bit 0 of fontflags.

Parameters:

- `num`: Address of the caption string, passed as an int.
- `x`: Left edge in pixels.
- `y`: Top edge in pixels.
- `w`: Width in pixels, or -1 to fit the caption plus 8.
- `h`: Total height in pixels.
- `bg`: Packed RGBA colour; the low byte is alpha and also the caption alpha.

Note: The caption pointer comes in as an int for call compatibility with the original.

### hudBaseGfx

```c
void hudBaseGfx(void);
```

Draws one labelled bar per enemy base down the top left of the window.

Behavior:

- For each base draws a title box in the player's colour and a bar 50 pixels wide scaled by 1 minus the health of the base prop, shading from green toward red. A bar at 40/128 or less blinks with tickframenum bit 16.

Note: us-1.1 uses hudBaseFormat with the base number only; other versions also pass a language table label.

### hudAmountBarGfx

```c
void hudAmountBarGfx(int x, int in_y, int w, int h, float amount);
```

Draws a horizontal bar filled to a fraction.

Behavior:

- Fills the first amount * w pixels with a colour shading from red (empty) to green (full) and the rest dark. At 40/128 or less the fill alternates with grey on tickframenum bit 16.

Parameters:

- `x`: Left edge in pixels.
- `in_y`: Top edge in pixels.
- `w`: Full width in pixels.
- `h`: Height in pixels.
- `amount`: Fill fraction, 0 to 1. Not clamped.

### drawValueBox

```c
void drawValueBox(int num, int str_arg, int x, int y, int w, int h, u32 bg, u32 fg, int flags);
```

Draws a title box with a value string centred in its body.

Behavior:

- Calls drawTitleBox, then draws the value with textOutline in font 3. Restores the font and clears the fontflags bit 2 it set for flags; bit 0 is left clear.

Parameters:

- `num`: Address of the title string, passed as an int.
- `str_arg`: Address of the value string, passed as an int.
- `x`: Left edge in pixels.
- `y`: Top edge in pixels.
- `w`: Width in pixels.
- `h`: Height in pixels.
- `bg`: Packed background colour.
- `fg`: Packed text colour; its low byte is also passed as the outline colour.
- `flags`: Nonzero sets fontflags bit 2 (value 2) while drawing the value.

Note: Both strings come in as ints for call compatibility with the original.

### hudScoreWidth

```c
int hudScoreWidth(void);
```

Gets the width of the score box for the current game mode.

Behavior:

- Reads curgameparms[18] only; no side effects.

Returns: 100 for game mode 1, else 54.

### hudScoreGfx

```c
void hudScoreGfx(int *input, int y, int xoff);
```

Draws the team score box of a player for the current game mode.

Behavior:

- Mode 1 draws the team's bag tag time; modes 2 to 7 draw its score, red text when negative. Other modes draw nothing. Alpha fades with how far the box has slid in. Uses drawValueBox.

Parameters:

- `input`: Player prop data; word 5 is the box colour and word 6 the team.
- `y`: Top edge in pixels.
- `xoff`: Offset from the left margin in pixels. The caller passes values from -(box width + 4) up to 0 while sliding.

### hudChallengeTimeLeftGfx

```c
void hudChallengeTimeLeftGfx(int y);
```

Draws the remaining challenge time as minutes and seconds.

Behavior:

- Rounds getChallengeTimeLeft up to seconds (50 ticks per second in eu, else 60), formats MM:SS with vafmt and draws it in a 112 pixel value box.

Parameters:

- `y`: Top edge in pixels.

### hudChallengeScoreGfx

```c
int hudChallengeScoreGfx(int y);
```

Pointer hazard: The value pointer is not initialized here, so a label returned without a value draws an indeterminate string.

Draws the challenge score box when the challenge has a score to show.

Behavior:

- Calls challengeGetDisplayScore; if it returns a label, draws label and value with drawValueBox under dither mode 2, then restores the dither mode.

Parameters:

- `y`: Top edge in pixels.

Returns: 1 when the box was drawn, else 0.

### hudLSScoreGfx

```c
void hudLSScoreGfx(int unused, int y, int xoff);
```

Draws the Last Stand score box in the current player's colour.

Behavior:

- Formats the score from the current player's prop data with vafmt and draws it with drawValueBox, 125 by 22 pixels.

Parameters:

- `unused`: Unused.
- `y`: Top edge in pixels.
- `xoff`: Horizontal offset added to the left margin.

### hudRankGfx

```c
void hudRankGfx(int *p, int y, int xoff);
```

Draws the team's rank in the match as a box with an ordinal label.

Behavior:

- Takes gameGetRankTeam plus 1, formats it, and draws it with drawValueBox in the current player's colour.

Parameters:

- `p`: Player prop data; word 6 is the team.
- `y`: Top edge in pixels.
- `xoff`: Horizontal offset added to the left margin.

Note: us-1.1 uses fixed english strings: first, second, third, else a numbered format.

### hudBagIconGfx

```c
void hudBagIconGfx(int y);
```

Draws the icon of the bag the current player carries.

Behavior:

- Draws nothing without a carried bag or bag texture. Otherwise draws txbag at half height, tinted by the bag's team colour when curgameparms[20] bit 0 is set, else grey, with flashalpha as alpha. Sets dither mode 2 and restores it.

Parameters:

- `y`: Top edge in pixels.

### hudAmmoGfx

```c
void hudAmmoGfx(int *weapon, int unused, int x);
```

Pointer hazard: The gun index and ammo type are not range checked.

Draws the ammo icon and ammo counts of one hand's weapon.

Behavior:

- Draws the icon if txammo has one, the reserve count from the player prop data to its right and, for guns with a capacity, the loaded count to its left, near the window bottom. Changes font and dither mode and restores both.

Parameters:

- `weapon`: Weapon state of the hand: word 0 is the gun index, words from 1 are loaded counts indexed by ammo type.
- `unused`: Unused.
- `x`: Horizontal anchor in pixels.

### hudMinesGfx

```c
void hudMinesGfx(HudProp *prop, int y);
```

Pointer hazard: The three txammo slots are not checked for -1 before indexing the texture table.

Draws a pulsing icon for each kind of mine a prop has attached.

Behavior:

- Calls bulletGetMinesAttachedToProp and draws up to three icons (txammo 13, 11 and 12) stacked down the right side, pulsing with gameframe. Icons are narrower with three or more local players.

Parameters:

- `prop`: Player prop whose mines are counted.
- `y`: Top edge of the first icon in pixels.

### hudRadarGfx

```c
int hudRadarGfx(void);
```

Pointer hazard: spots is indexed by character and target count with no bounds check.

Draws the radar in the top right corner with blips placed relative to the current player's heading.

Behavior:

- Fills spots for other active characters, pickup bags (modes 1 and 5) and the escort (mode 4), then draws a 16 segment ellipse, a centre dot and the blips. Blips at 50 units or more are clamped to the rim and greyed.

Returns: Radar height in pixels: 40 when window.xwide, else 50.

### hudPainGfx

```c
void hudPainGfx(u32 colour);
```

Draws the pain flash as a textured ring from the window centre out past the edges.

Behavior:

- Builds 38 vertices for two ellipses, transparent inside and colour outside, with texture coordinates turned by bludangle. Draws them as a triangle strip with txblood under dither mode 2, then restores the dither mode.

Parameters:

- `colour`: Packed RGBA colour of the outer ring; the inner ring uses alpha 0.

### hudMeterGfx

```c
void hudMeterGfx(int x, int y, int w, int h, u32 col, float startFrac, float endFrac, int flash_arg);
```

Draws a framed meter with a filled span and an optional flashing section.

Behavior:

- Draws the frame, fills up to startFrac with col, then, if flash is positive and endFrac lies further, fills that section in a grey of the flash level. Fills the remainder dark.

Parameters:

- `x`: Left edge in pixels.
- `y`: Top edge in pixels.
- `w`: Width in pixels.
- `h`: Height in pixels.
- `col`: Packed fill colour.
- `startFrac`: Filled fraction of the width. Not clamped.
- `endFrac`: End of the flash section as a fraction of the width. Not clamped.
- `flash_arg`: Flash level; only the low byte is used, as signed, and values of 0 or less disable the section.

### hudGfx

```c
void hudGfx(void);
```

Draws the whole HUD of the current player for the frame.

Behavior:

- Does nothing on level 6 or outside game state 3. Draws the pain flash while front[5] is 0. With flag 0x2000 it only adds the blinking pause text (player 0); otherwise, while front[5] is 0, it draws timers, scores, bag, messages, meters, radar, ammo, mines and mode extras. Updates the pain fields of hudparms and flashcount. Restores font and depth mode, not blend.

### hudEnd

```c
void hudEnd(void);
```

Ends the HUD of a level; there is nothing to release.

Behavior:

- Does nothing.

---

## Related

- Uses: [chr_layout](../../include/chr_layout.md), [include/enemy](../../include/enemy.md), [gun_layout](../../include/gun_layout.md), [include/hud](../../include/hud.md), [hud_layout](../../include/hud_layout.md), [player_layout](../../include/player_layout.md)
- Used By: none
- Related Blobs: none
