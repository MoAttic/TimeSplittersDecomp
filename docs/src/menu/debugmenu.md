<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../mem/memdb.md) | [Up](../../Home.md) | [Next](ingame.md)

# debugmenu

Source: `src/menu/debugmenu.c`

## Data

### struct MenuItem

```c
struct MenuItem
```

No docblock yet.

### struct Menu

```c
struct Menu
```

No docblock yet.

## Functions

### startmoveview

```c
void startmoveview(void);
```

Debug menu action that switches the camera to free move view.

### getmoveview

```c
char *getmoveview(void);
```

Debug menu label for the free move view item.

Returns: On text when the camera is in move view, else off text.

### startgameview

```c
void startgameview(void);
```

Debug menu action that switches the camera back to the normal game view.

### getgameview

```c
char *getgameview(void);
```

Debug menu label for the game view item.

Returns: On text when the camera is in game view, else off text.

### startthirdpersonview

```c
void startthirdpersonview(void);
```

Debug menu action that switches the camera to third person view.

### getthirdpersonview

```c
char *getthirdpersonview(void);
```

Debug menu label for the third person view item.

Returns: On text when the camera is in third person mode, else off text.

Note: The action selects camera mode 1 while this label tests mode 2, so the label can stay off after the action.

### cyclepropview

```c
void cyclepropview(void);
```

Debug menu action that steps the camera through viewing the selected prop, then its matrix, then the normal view.

### getpropview

```c
char *getpropview(void);
```

Debug menu label for the prop view item.

Returns: Text naming the current prop view mode, or off text when no prop is viewed.

### toggledisplaypos

```c
void toggledisplaypos(void);
```

Debug menu action that toggles the on screen position readout.

### getdisplaypos

```c
char *getdisplaypos(void);
```

Debug menu label for the position readout.

Returns: On text or off text.

### exitlevel

```c
void exitlevel(void);
```

Debug menu action that leaves the level through a deferred reset.

Note: Targets mode 101 in game 1 and mode 102 otherwise.

### toggleinvincible

```c
void toggleinvincible(void);
```

Debug menu action that toggles invincibility and plays a confirmation sound.

### getinvincible

```c
char *getinvincible(void);
```

Debug menu label for invincibility.

Returns: On text or off text.

### toggleinvisible

```c
void toggleinvisible(void);
```

Debug menu action that toggles invisibility to enemies.

### getinvisible

```c
char *getinvisible(void);
```

Debug menu label for invisibility.

Returns: On text or off text.

### togglecollisions

```c
void togglecollisions(void);
```

Debug menu action that toggles collision checks.

### getcollisions

```c
char *getcollisions(void);
```

Debug menu label for collisions.

Returns: On text or off text.

### notdone

```c
void notdone(void);
```

Placeholder action of debug menu items that were never written.

### toggledisplayspeed

```c
void toggledisplayspeed(void);
```

Debug menu action that toggles the speed readout.

### toggledisplayperfstats

```c
void toggledisplayperfstats(void);
```

Debug menu action that toggles the performance statistics readout.

### toggledisplayrooms

```c
void toggledisplayrooms(void);
```

Debug menu action that toggles the room readout.

### getdisplayspeed

```c
char *getdisplayspeed(void);
```

Debug menu label for the speed readout.

Returns: On text or off text.

### getdisplayperfstats

```c
char *getdisplayperfstats(void);
```

Debug menu label for the performance statistics readout.

Returns: On text or off text.

### getdisplayrooms

```c
char *getdisplayrooms(void);
```

Debug menu label for the room readout.

Returns: On text or off text.

### toggleviewportals

```c
void toggleviewportals(void);
```

Debug menu action that toggles drawing of portals.

### getviewportals

```c
char *getviewportals(void);
```

Debug menu label for portal drawing.

Returns: On text or off text.

### toggleviewportalrects

```c
void toggleviewportalrects(void);
```

Debug menu action that toggles drawing of portal rectangles.

### getviewportalrects

```c
char *getviewportalrects(void);
```

Debug menu label for portal rectangle drawing.

Returns: On text or off text.

### toggleviewfloors

```c
void toggleviewfloors(void);
```

Debug menu action that toggles drawing of floors.

### getviewfloors

```c
char *getviewfloors(void);
```

Debug menu label for floor drawing.

Returns: On text or off text.

### toggleviewwalls

```c
void toggleviewwalls(void);
```

Debug menu action that toggles drawing of walls.

### getviewwalls

```c
char *getviewwalls(void);
```

Debug menu label for wall drawing.

Returns: On text or off text.

### toggleviewvolumes

```c
void toggleviewvolumes(void);
```

Debug menu action that toggles drawing of volumes.

### getviewvolumes

```c
char *getviewvolumes(void);
```

Debug menu label for volume drawing.

Returns: On text or off text.

### toggleviewguns

```c
void toggleviewguns(void);
```

Debug menu action that toggles drawing of the player gun.

### getviewguns

```c
char *getviewguns(void);
```

Debug menu label for gun drawing.

Returns: On text or off text.

### toggleviewbg

```c
void toggleviewbg(void);
```

Debug menu action that toggles drawing of the background.

### getviewbg

```c
char *getviewbg(void);
```

Debug menu label for background drawing.

Returns: On text or off text.

### togglepadlinkedit

```c
void togglepadlinkedit(void);
```

Debug menu action that toggles the pad and link editor and turns the prop editor off.

### getpadlinkedit

```c
char *getpadlinkedit(void);
```

Debug menu label for the pad and link editor.

Returns: On text or off text.

### togglepropedit

```c
void togglepropedit(void);
```

Debug menu action that toggles the prop editor and turns the pad and link editor off.

### getpropedit

```c
char *getpropedit(void);
```

Debug menu label for the prop editor.

Returns: On text or off text.

### getturtlecpu

```c
char *getturtlecpu(void);
```

Debug menu label for the CPU profiling hook.

Returns: On text or off text.

### getturtlegs

```c
char *getturtlegs(void);
```

Debug menu label for the GS profiling hook.

Returns: On text or off text.

### toggleturtlecpu

```c
void toggleturtlecpu(void);
```

Debug menu action that toggles the CPU profiling hook.

### toggleturtlegs

```c
void toggleturtlegs(void);
```

Debug menu action that toggles the GS profiling hook.

### debugmenuSetJoyMode

```c
void debugmenuSetJoyMode(int mode);
```

Sets who owns the controller while the debug menu is open.

Parameters:

- `mode`: Joy mode, 1 for the menu and 2 for free move control.

### debugmenuGetJoyMode

```c
int debugmenuGetJoyMode(void);
```

Gets who owns the controller while the debug menu is open.

Returns: Current joy mode.

### displayspeedGfx

```c
void displayspeedGfx(void);
```

Empty stub of the speed readout drawing.

### displayperfstatsGfx

```c
void displayperfstatsGfx(void);
```

Empty stub of the performance statistics drawing.

### displayposGfx

```c
void displayposGfx(void);
```

Empty stub of the position readout drawing.

### debugmenuStart

```c
void debugmenuStart(void);
```

Opens the debug menu and gives it the controller.

### debugmenuTick

```c
void debugmenuTick(void);
```

Runs the ticker of the pending debug message box, if any.

### debugmenuGfx

```c
void debugmenuGfx(void);
```

Draws the enabled debug readouts and the message box.

### debugmenuEnd

```c
void debugmenuEnd(void);
```

Leaves the debug menu and picks the joy mode to match the current camera view.

---

## Related

- Uses: [debugmenu_layout](../../include/debugmenu_layout.md)
- Used By: none
- Related Blobs: none
