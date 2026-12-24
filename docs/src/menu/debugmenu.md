<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../mem/memdb.md) | [Up](../../Home.md) | [Next](ingame.md)

# debugmenu

Source: `src/menu/debugmenu.c`

## Data

None.

## Functions

### startmoveview

```c
void startmoveview(void);
```

Debug menu action that selects the free move camera.

Behavior:

- Calls camSetMode(3).

### getmoveview

```c
char *getmoveview(void);
```

Gets the debug menu value text of the free move view item.

Behavior:

- Tests whether the camera mode is 3. No side effects.

Returns: ontext when it is, else offtext.

### startgameview

```c
void startgameview(void);
```

Debug menu action that selects the normal game camera.

Behavior:

- Calls camSetMode(0).

### getgameview

```c
char *getgameview(void);
```

Gets the debug menu value text of the normal game view item.

Behavior:

- Tests whether the camera mode is 0. No side effects.

Returns: ontext when it is, else offtext.

### startthirdpersonview

```c
void startthirdpersonview(void);
```

Debug menu action that selects the third person camera.

Behavior:

- Calls camSetMode(1).

### getthirdpersonview

```c
char *getthirdpersonview(void);
```

Original bug: The action selects camera mode 1 but this tests mode 2, so the item can read off after it is chosen.

Gets the debug menu value text of the third person view item.

Behavior:

- Tests whether the camera mode is 2. No side effects.

Returns: ontext when it is, else offtext.

### cyclepropview

```c
void cyclepropview(void);
```

Debug menu action that switches between viewing the target prop and its matrix.

Behavior:

- Copies the view target to the viewed prop, then selects camera mode 9 from mode 4 or 5, and mode 4 from any other.

### getpropview

```c
char *getpropview(void);
```

Gets the debug menu value text of the prop view item.

Behavior:

- Copies the name of the camera mode into a static buffer.

Returns: offtext with no viewed prop, else "ViewProp" for modes 4 and 5, "Matrix" for mode 9 or "???".

### toggledisplaypos

```c
void toggledisplaypos(void);
```

Debug menu action that toggles the position readout.

Behavior:

- Flips the displaypos flag between 0 and 1.

### getdisplaypos

```c
char *getdisplaypos(void);
```

Gets the debug menu value text for the position readout.

Behavior:

- Reads the displaypos flag. No side effects.

Returns: ontext when it is set, else offtext.

### exitlevel

```c
void exitlevel(void);
```

Original bug: Only the level of the parameter block is set, so every other field is stale stack data.

Debug menu action that leaves the current level.

Behavior:

- Calls gameDeferedReset for level 101 when lvgamenum is 1, else 102.

### toggleinvincible

```c
void toggleinvincible(void);
```

Debug menu action that toggles invincibility.

Behavior:

- Flips invincible and plays sound 150 when it turns on, 151 when off.

### getinvincible

```c
char *getinvincible(void);
```

Gets the debug menu value text for invincibility.

Behavior:

- Reads the invincible flag. No side effects.

Returns: ontext when it is set, else offtext.

### toggleinvisible

```c
void toggleinvisible(void);
```

Debug menu action that toggles invisibility.

Behavior:

- Flips the invisible flag between 0 and 1.

### getinvisible

```c
char *getinvisible(void);
```

Gets the debug menu value text for invisibility.

Behavior:

- Reads the invisible flag. No side effects.

Returns: ontext when it is set, else offtext.

### togglecollisions

```c
void togglecollisions(void);
```

Debug menu action that toggles collisions.

Behavior:

- Flips the collisions flag between 0 and 1.

### getcollisions

```c
char *getcollisions(void);
```

Gets the debug menu value text for collisions.

Behavior:

- Reads the collisions flag. No side effects.

Returns: ontext when it is set, else offtext.

### notdone

```c
void notdone(void);
```

Serves as the action of debug menu items that have none.

Behavior:

- Does nothing.

### toggledisplayspeed

```c
void toggledisplayspeed(void);
```

Debug menu action that toggles the speed readout.

Behavior:

- Flips the displayspeed flag between 0 and 1.

### toggledisplayperfstats

```c
void toggledisplayperfstats(void);
```

Debug menu action that toggles the performance readout.

Behavior:

- Flips the displayperfstats flag between 0 and 1.

### toggledisplayrooms

```c
void toggledisplayrooms(void);
```

Debug menu action that toggles the drawn room readout.

Behavior:

- Flips the displayrooms flag between 0 and 1.

### getdisplayspeed

```c
char *getdisplayspeed(void);
```

Gets the debug menu value text for the speed readout.

Behavior:

- Reads the displayspeed flag. No side effects.

Returns: ontext when it is set, else offtext.

### getdisplayperfstats

```c
char *getdisplayperfstats(void);
```

Gets the debug menu value text for the performance readout.

Behavior:

- Reads the displayperfstats flag. No side effects.

Returns: ontext when it is set, else offtext.

### getdisplayrooms

```c
char *getdisplayrooms(void);
```

Gets the debug menu value text for the drawn room readout.

Behavior:

- Reads the displayrooms flag. No side effects.

Returns: ontext when it is set, else offtext.

### toggleviewportals

```c
void toggleviewportals(void);
```

Debug menu action that toggles portal viewing.

Behavior:

- Flips the viewportals flag between 0 and 1.

### getviewportals

```c
char *getviewportals(void);
```

Gets the debug menu value text for portal viewing.

Behavior:

- Reads the viewportals flag. No side effects.

Returns: ontext when it is set, else offtext.

### toggleviewportalrects

```c
void toggleviewportalrects(void);
```

Debug menu action that toggles portal rectangle viewing.

Behavior:

- Flips the viewportalrects flag between 0 and 1.

### getviewportalrects

```c
char *getviewportalrects(void);
```

Gets the debug menu value text for portal rectangle viewing.

Behavior:

- Reads the viewportalrects flag. No side effects.

Returns: ontext when it is set, else offtext.

### toggleviewfloors

```c
void toggleviewfloors(void);
```

Debug menu action that toggles floor viewing.

Behavior:

- Flips the viewfloors flag between 0 and 1.

### getviewfloors

```c
char *getviewfloors(void);
```

Gets the debug menu value text for floor viewing.

Behavior:

- Reads the viewfloors flag. No side effects.

Returns: ontext when it is set, else offtext.

### toggleviewwalls

```c
void toggleviewwalls(void);
```

Debug menu action that toggles wall viewing.

Behavior:

- Flips the viewwalls flag between 0 and 1.

### getviewwalls

```c
char *getviewwalls(void);
```

Gets the debug menu value text for wall viewing.

Behavior:

- Reads the viewwalls flag. No side effects.

Returns: ontext when it is set, else offtext.

### toggleviewvolumes

```c
void toggleviewvolumes(void);
```

Debug menu action that toggles volume viewing.

Behavior:

- Flips the viewvolumes flag between 0 and 1.

### getviewvolumes

```c
char *getviewvolumes(void);
```

Gets the debug menu value text for volume viewing.

Behavior:

- Reads the viewvolumes flag. No side effects.

Returns: ontext when it is set, else offtext.

### toggleviewguns

```c
void toggleviewguns(void);
```

Debug menu action that toggles gun viewing.

Behavior:

- Flips the viewguns flag between 0 and 1.

### getviewguns

```c
char *getviewguns(void);
```

Gets the debug menu value text for gun viewing.

Behavior:

- Reads the viewguns flag. No side effects.

Returns: ontext when it is set, else offtext.

### toggleviewbg

```c
void toggleviewbg(void);
```

Debug menu action that toggles background viewing.

Behavior:

- Flips the viewbg flag between 0 and 1.

### getviewbg

```c
char *getviewbg(void);
```

Gets the debug menu value text for background viewing.

Behavior:

- Reads the viewbg flag. No side effects.

Returns: ontext when it is set, else offtext.

### togglepadlinkedit

```c
void togglepadlinkedit(void);
```

Debug menu action that toggles the pad and link editor.

Behavior:

- Turns propedit off and flips padlinkedit.

### getpadlinkedit

```c
char *getpadlinkedit(void);
```

Gets the debug menu value text for the pad and link editor.

Behavior:

- Reads the padlinkedit flag. No side effects.

Returns: ontext when it is set, else offtext.

### togglepropedit

```c
void togglepropedit(void);
```

Debug menu action that toggles the prop editor.

Behavior:

- Turns padlinkedit off and flips propedit.

### getpropedit

```c
char *getpropedit(void);
```

Gets the debug menu value text for the prop editor.

Behavior:

- Reads the propedit flag. No side effects.

Returns: ontext when it is set, else offtext.

### getturtlecpu

```c
char *getturtlecpu(void);
```

Gets the debug menu value text for the Turtle CPU option.

Behavior:

- Reads the turtlecpu flag. No side effects.

Returns: ontext when it is set, else offtext.

### getturtlegs

```c
char *getturtlegs(void);
```

Gets the debug menu value text for the Turtle GS option.

Behavior:

- Reads the turtlegs flag. No side effects.

Returns: ontext when it is set, else offtext.

### toggleturtlecpu

```c
void toggleturtlecpu(void);
```

Debug menu action that toggles the Turtle CPU option.

Behavior:

- Flips the turtlecpu flag between 0 and 1.

### toggleturtlegs

```c
void toggleturtlegs(void);
```

Debug menu action that toggles the Turtle GS option.

Behavior:

- Flips the turtlegs flag between 0 and 1.

### debugmenuSetJoyMode

```c
void debugmenuSetJoyMode(int mode);
```

Sets who the controller serves while debugging.

Behavior:

- Stores debugmenujoymode.

Parameters:

- `mode`: 0 for the game, 1 for the debug menu, 2 for free move view.

### debugmenuGetJoyMode

```c
int debugmenuGetJoyMode(void);
```

Gets who the controller serves while debugging.

Behavior:

- Reads debugmenujoymode. No side effects.

Returns: The joy mode set last.

### displayspeedGfx

```c
void displayspeedGfx(void);
```

Holds the place of drawing the speed readout.

Behavior:

- Does nothing.

### displayperfstatsGfx

```c
void displayperfstatsGfx(void);
```

Holds the place of drawing the performance readout.

Behavior:

- Does nothing.

### displayposGfx

```c
void displayposGfx(void);
```

Holds the place of drawing the position readout.

Behavior:

- Does nothing.

### debugmenuStart

```c
void debugmenuStart(void);
```

Opens the debug menu.

Behavior:

- Sets the joy mode to 1 and calls menuStart on the root debug menu.

### debugmenuTick

```c
void debugmenuTick(void);
```

Runs the ticker of the message box.

Behavior:

- Calls in_message_ticker when a message is shown and it has one.

### debugmenuGfx

```c
void debugmenuGfx(void);
```

Draws the debug overlays.

Behavior:

- Calls the draw of each enabled readout and draws the message box when one is shown.

### debugmenuEnd

```c
void debugmenuEnd(void);
```

Hands the controller back when the debug menu closes.

Behavior:

- Sets joy mode 2 in camera mode 3, else 0.

---

## Related

- Uses: [debugmenu_layout](../../include/debugmenu_layout.md), [include/game](../../include/game.md)
- Used By: none
- Related Blobs: none
