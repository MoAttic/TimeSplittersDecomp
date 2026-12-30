<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../em/image.md) | [Up](../../Home.md) | [Next](../file/file.md)

# enemy

Source: `src/enemy/enemy.c`

## Data

None.

## Functions

### enemyRestart

```c
void enemyRestart(void);
```

Reset all enemy bookkeeping for a level restart.

Behavior:

- MUST clear the trigger pads, pickup tables, bases, escorts, explosion data and team flags, reset each character AI field and spawn point, and set the phase and attack timers to idle.

Note: Quirk: the active character count is 0 on levels 6 and 101 to 104 and comes from the game parameters otherwise.

### enemyReset

```c
void enemyReset(void);
```

Reset the enemy module.

Behavior:

- MUST do the same work as enemyRestart.

### enemyPreload

```c
void enemyPreload(void);
```

Preload the character models that the level will spawn.

Behavior:

- MUST load the eleven setup characters in modes 6 and 7. Otherwise MUST load each character of the game parameters, and level 25 MUST load model 79.

### enemySetup

```c
void enemySetup(void);
```

Spawn the level characters and run the per level setup.

Behavior:

- MUST build the characters from the setup list in mode 7 and from the game parameters in other modes, then set up teams, escorts, doors, routes and phases for the mode and level.

Note: Quirk: the game exits with status 1 for mode 6 on a level without phase data.

### aiTickBefore

```c
void aiTickBefore(void);
```

Run the AI work done before the characters tick.

Behavior:

- MUST run one level event handler, update pad positions and camping detection, test line of sight for one character, refresh room visibility and put unseen hunters to sleep.

Note: Quirk: the line test mask is 112 for sleep and player checks and 48 for other targets. A sleeping character is checked once per four frames.

### enemyTick

```c
void enemyTick(Enemy *e);
```

Run one frame of a character.

Behavior:

- MUST advance the character timers by the frame time, apply the animation flag rules and call the handler of the current state.

Parameters:

- `e`: Character to update.

Note: Quirk: the frame rate is 50 on EU and 60 elsewhere. State 0 writes the dead state name and clears the visibility flags.

### enemyEnd

```c
void enemyEnd(void);
```

End the enemy module.

Behavior:

- MUST do nothing.

### enemyCheckSpawnfx

```c
void enemyCheckSpawnfx(EnemyChr *c);
```

Free a finished spawn effect.

Behavior:

- MUST free the effect and clear the pointer when its state word is 2.

Parameters:

- `c`: Character record that holds the effect pointer.

### updatePos

```c
void updatePos(Enemy *e);
```

Move a character by its animation and speed for one frame.

Behavior:

- MUST apply fall or root motion, collide and slide, keep the floor height, update the room, turn the character and adjust its speed.

Parameters:

- `e`: Character to move.

Note: A character that lands while dead enters the dying state.

### rotateChr

```c
void rotateChr(Enemy *e);
```

Pointer hazard: State 4 with the stand flag reads before the drop table when the team has no drop.

Turn a character toward its move goal and aim at its target.

Behavior:

- MUST step the heading, body facing and aim pitch toward their goals at the turn rate and MUST NOT turn during falls and death animations.

Parameters:

- `e`: Character to turn.

### setAnimation

```c
void setAnimation(Enemy *e);
```

Pick the animation and playback speed of a character.

Behavior:

- MUST choose by mode and animation flags and MUST match the playback speed to the ground speed.

Parameters:

- `e`: Character to animate.

### setZombieAnimation

```c
void setZombieAnimation(Enemy *e);
```

Pick the animation of a zombie character.

Behavior:

- MUST handle the fall, get up, turn, idle and walk animations of mode 1.

Parameters:

- `e`: Zombie character.

### setTimeSplitterAnimation

```c
void setTimeSplitterAnimation(Enemy *e);
```

Pick the animation of a TimeSplitter character.

Behavior:

- MUST handle the turn, idle, walk, crouch and attack animations of mode 2 and MUST fire during the attack animation window.

Parameters:

- `e`: TimeSplitter character.

### findNextPad

```c
int findNextPad(int *pad);
```

Pointer hazard: The record MUST be a full route record. An empty route inside one hall MAY read before the hall route.

Return the next pad on the route from the current pad to the destination.

Behavior:

- MUST build the hall route and the pad route when they are empty and reuse them otherwise.

Parameters:

- `pad`: Route record that starts with the current pad and the destination pad, followed by the route buffers.

Returns: The next pad, -1 at the destination or without one, -2 without a start pad or route.

### updatePlayerPadPos

```c
void updatePlayerPadPos(void);
```

Keep the current pad of each player up to date.

Behavior:

- MUST move each player to the closest of its pad and the linked pads, and MUST validate one player every seven frames.

### enemyCheckValidPad

```c
void enemyCheckValidPad(int idx);
```

Repair the current pad of a character that drifted away from it.

Behavior:

- MUST switch to the closest pad only when the distances differ by more than 2 units and the line to it is clear.

Parameters:

- `idx`: Character index. Indices below the player count are players.

### updateNPCPadPos

```c
void updateNPCPadPos(Enemy *e);
```

Move the current pad of a character to the closest linked pad.

Behavior:

- MUST clear the route counters when the pad changes.

Parameters:

- `e`: Character to update.

### checkProgress

```c
void checkProgress(Enemy *e);
```

Detect a character that stopped making progress.

Behavior:

- MUST compare the position every 0.75 seconds, set the stuck flag below 0.05 units of movement while not standing and count repeated stalls in state 512.

Parameters:

- `e`: Character to check.

### enemyGunUpdate

```c
void enemyGunUpdate(Enemy *e);
```

Update the guns of a character and fire bursts.

Behavior:

- MUST update both gun hands, detonate mines when allowed and fire while the character has a burst and aims within range.

Parameters:

- `e`: Character to update.

### enemyDetonateMines

```c
void enemyDetonateMines(Enemy *e);
```

Detonate the remote mines of a character.

Behavior:

- MUST explode each armed and resting mine that is more than 7 units away or older than 6 seconds.

Parameters:

- `e`: Owner of the mines.

Note: The arm time is 2 seconds on US 1.1 and 2.65 seconds elsewhere.

### trackTarget

```c
void trackTarget(Enemy *e);
```

Run the hunt state that walks to the target.

Behavior:

- MUST route to the target pad and switch to attack, target selection, no route or find bearings as the outcome requires.

Parameters:

- `e`: Character in state 8. It MUST have a target.

### enemyDefend

```c
void enemyDefend(Enemy *e);
```

Run the defend state.

Behavior:

- MUST choose a defend pad, walk to it, then stand and watch and attack a visible target.

Parameters:

- `e`: Character in state 4.

### enemyCycleThroughTargets

```c
Enemy *enemyCycleThroughTargets(Enemy *e);
```

Find the next living enemy after the current target.

Behavior:

- MUST search the character list once, wrapping at the end.

Parameters:

- `e`: Character that looks for a target.

Returns: The prop of the next character on another team, or 0 when there is none.

### enemyChooseDefendPad

```c
int enemyChooseDefendPad(Enemy *e);
```

Pointer hazard: A team without a drop reads before the drop table.

Choose a free pad next to the team drop base to defend from.

Behavior:

- MUST pick the unoccupied linked pad that lies closest to the facing of the base pad.

Parameters:

- `e`: Defending character.

Returns: The pad number, or -1 when none fits.

### enemyOnPad

```c
int enemyOnPad(Enemy *e, int pad);
```

Find another character that already heads for a pad.

Behavior:

- MUST compare the destination pad of each active character except the caller.

Parameters:

- `e`: Character that asks.
- `pad`: Pad number.

Returns: The index of the other character, or 0 when none is found.

Note: Quirk: index 0 cannot be told apart from no match.

### enemyReselectTarget

```c
int enemyReselectTarget(Enemy *e);
```

Decide whether a character must change its target.

Behavior:

- MUST apply the rules of the game mode and update the target or state when they ask for it.

Parameters:

- `e`: Character to check.

Returns: 1 when the target or state changed and the caller MUST stop, 0 otherwise.

### enemyGetTargetPad

```c
int enemyGetTargetPad(Enemy *e);
```

Pointer hazard: The target pointer is not checked for null.

Return the pad of the current target.

Behavior:

- MUST read the pad by target type and game mode.

Parameters:

- `e`: Character with a target.

Returns: The pad number, or -1 for a target without one.

### selectDrop

```c
int selectDrop(Enemy *e);
```

Head for the drop point of the own team.

Behavior:

- MUST set the carrying flag 0x80 and clear flag 0x40 when a drop is found.

Parameters:

- `e`: Character that carries the objective.

Returns: The pad of the team drop, or -1 when there is none.

### followTarget

```c
void followTarget(Enemy *e);
```

Run the follow state.

Behavior:

- MUST walk to the target pad, stand on arrival and enter find bearings when stuck.

Parameters:

- `e`: Character in state 0x800.

### enemyReactTime

```c
float enemyReactTime(Enemy *e);
```

Draw a random reaction delay for a character.

Behavior:

- MUST pick a range by difficulty, using the story difficulty in mode 7.

Parameters:

- `e`: Character that reacts.

Returns: The delay in seconds, or 0 for an unknown difficulty.

### attack

```c
void attack(Enemy *e);
```

Run the attack state against the target.

Behavior:

- MUST aim, move and fire through the attack sub states, and MUST hand other targets to enemyAttackObject.

Parameters:

- `e`: Character in state 2. It MUST have a target.

### enemyAttackObject

```c
void enemyAttackObject(Enemy *e);
```

Attack a target that is not a character.

Behavior:

- MUST approach, aim and fire through the attack sub states.

Parameters:

- `e`: Character with an object target.

### enemyTimeSplitterAttack

```c
void enemyTimeSplitterAttack(Enemy *e);
```

Run the attack sub states of a TimeSplitter.

Behavior:

- MUST move, crouch or close in and play the attack animations.

Parameters:

- `e`: TimeSplitter character with a target.

### deathVisible

```c
static inline int deathVisible(Enemy *e);
```

Test whether any player can see the room of a character.

Behavior:

- MUST compare the character room with every room list of every player. Only US 1.1 builds this function.

Parameters:

- `e`: Character to test.

Returns: 1 when visible and 0 otherwise.

### dying

```c
void dying(Enemy *e);
```

Run the dying state.

Behavior:

- MUST play death sounds and, once the body is out of sight or its effect ran, respawn or delete the character by game mode.

Parameters:

- `e`: Character in state 16.

### spawn

```c
void spawn(Enemy *e);
```

Place a character in the level and reset it for a new life.

Behavior:

- MUST free old effects, reset the record, choose the start state, target and pad, set the skill values and start the spawn effect. In mode 7 MAY delete a character that its setup rejects.

Parameters:

- `e`: Character to spawn.

### findweapon

```c
void findweapon(Enemy *e);
```

Run the weapon search state.

Behavior:

- MUST walk to a weapon pickup or to an object target and then select the next state.

Parameters:

- `e`: Character in state 64.

### selectWeaponPad

```c
Enemy *selectWeaponPad(Enemy *e);
```

Choose a weapon pickup from the list of the current pad.

Behavior:

- MUST prefer a random one of the available pickups on unwatched pads and then any remaining pickup.

Parameters:

- `e`: Character that looks for a weapon.

Returns: The pickup prop, or null when there is none.

### enemyCheckHealth

```c
int enemyCheckHealth(Enemy *e);
```

Choose a health pickup when the character is hurt.

Behavior:

- MUST score each available pickup by inverse distance and MUST set it as target.

Parameters:

- `e`: Character to check.

Returns: The pad of the chosen pickup, or -1 when healthy or not worth the walk.

Note: Quirk: the target can change even when the return is -1.

### selectTarget

```c
void selectTarget(Enemy *e);
```

Pointer hazard: The candidate list holds 108 entries.

Run the target selection state.

Behavior:

- MUST pick a new target by game mode and enter the hunt, weapon search or defend state, or stand when there is none.

Parameters:

- `e`: Character in state 128.

### suggestTarget

```c
Enemy *suggestTarget(Enemy *e, Enemy *target, int mode);
```

Pointer hazard: When every player is farther than the maximum distance the lookup reads before the character table.

Turn a proposed target into the target to use.

Behavior:

- In mode 7 with two or more players MUST replace the first player by a carrier or the nearest living player, unless `mode` is 1, 3 or 4.

Parameters:

- `e`: Character that looks for a target.
- `target`: Proposed target prop.
- `mode`: Reason code from 0 to 4.

Returns: The target prop.

### findbearings

```c
void findbearings(Enemy *e);
```

Recover a character that lost its route.

Behavior:

- MUST move an unseen character to its closest pad, or choose a reachable pad, and then enter find my pad.

Parameters:

- `e`: Character in state 0x100.

### findmypad

```c
void findmypad(Enemy *e);
```

Walk back to the current pad and resume.

Behavior:

- MUST enter the queued or a fitting state on arrival, attack a visible enemy and enter find bearings when stuck.

Parameters:

- `e`: Character in state 512.

### awareOfTarget

```c
int awareOfTarget(Enemy *e);
```

Pointer hazard: The target pointer is not checked for null.

Test whether a character notices its target.

Behavior:

- MUST check sight, then nearby gunfire, then distance. MUST return 0 while players are invisible.

Parameters:

- `e`: Character with a target.

Returns: 0 unaware, 1 seen, 2 heard, 3 within 2 units.

### checkInFront

```c
int checkInFront(Enemy *e, float *pos, float dot);
```

Test whether a point lies within a view cone of a character.

Behavior:

- MUST compare the direction to the point with the character facing.

Parameters:

- `e`: Viewer.
- `pos`: Point of 3 floats. SHOULD differ from the viewer position.
- `dot`: Cosine of the cone half angle, from -1 to 1.

Returns: 1 when inside the cone and 0 otherwise.

### checkInFrontOfPad

```c
int checkInFrontOfPad(int pad, float *pos, float dot);
```

Test whether a point lies within a view cone of a pad.

Behavior:

- MUST compare the direction from the pad with the pad heading.

Parameters:

- `pad`: Pad number.
- `pos`: Point of 3 floats. SHOULD differ from the pad position.
- `dot`: Cosine of the cone half angle, from -1 to 1.

Returns: 1 when inside the cone and 0 otherwise.

### checkInFrontOfDir

```c
float checkInFrontOfDir(float *a, float *b, float dot);
```

Compare two directions against a cosine limit.

Behavior:

- MUST return the dot product only when it exceeds the limit.

Parameters:

- `a`: Unit vector of 3 floats.
- `b`: Unit vector of 3 floats.
- `dot`: Cosine limit.

Returns: The dot product, or -1.0 when it does not exceed the limit.

### checkAimingFront

```c
int checkAimingFront(Enemy *a, Enemy *b, float dot);
```

Test whether a position lies within the facing cone of another character.

Behavior:

- MUST compare the direction from `b` to `a` with the facing of `b`.

Parameters:

- `a`: Character to look for.
- `b`: Character whose facing is used.
- `dot`: Cosine of the cone half angle.

Returns: 1 when inside the cone and 0 otherwise.

### checkSide

```c
int checkSide(Enemy *e, float *pos, float dot);
```

Test on which side of a character a point lies.

Behavior:

- MUST compare the offset to the point with the side axis of the character.

Parameters:

- `e`: Reference character.
- `pos`: Point of 3 floats.
- `dot`: Limit for the unnormalized projection.

Returns: 1 when the projection exceeds the limit and 0 otherwise.

### enemyDie

```c
void enemyDie(Enemy *e, Enemy *killer, int param2, int param3, int param4, int param5, int param6);
```

Kill a character.

Behavior:

- MUST record the kill and score, start the death animation, enter the dying state, drop ammunition, detonate remote mines and clear the guns.

Parameters:

- `e`: Victim.
- `killer`: Killing prop, or null.
- `param2`: Death animation argument passed to chrSelectDeathAnim.
- `param3`: Death animation argument passed to chrSelectDeathAnim.
- `param4`: Death animation argument passed to chrSelectDeathAnim.
- `param5`: Death animation argument passed to chrSelectDeathAnim.
- `param6`: Death animation argument passed to chrSelectDeathAnim.

### enemyInformHit

```c
void enemyInformHit(Enemy *e, Enemy *o);
```

React to a hit from another character.

Behavior:

- For a human character that is not the escort MUST turn an idle or hunting one against an attacker of another team and MUST inform the others.

Parameters:

- `e`: Character that was hit.
- `o`: Attacker.

### robotAI

```c
void robotAI(Enemy *e);
```

Run a hovering robot.

Behavior:

- MUST follow or circle the player by sub state, bob in height, turn, move with collision and update its room and pad.

Parameters:

- `e`: Robot character in state 0x400.

### drawLine

```c
void drawLine(float *a, float *b, unsigned int color, float unused);
```

Draw a debug line into the display list.

Behavior:

- MUST draw a thin quad from `a` to `b` when the current player has a view matrix.

Parameters:

- `a`: Start point of 3 floats.
- `b`: End point of 3 floats.
- `color`: Packed colour. Its bytes are reversed for the display list.
- `unused`: Ignored.

### enemyAddToWeaponList

```c
void enemyAddToWeaponList(void *prop, int pad);
```

Pointer hazard: The table holds 35 entries. A call past a full table writes out of bounds.

Record a weapon pickup.

Behavior:

- MUST store the prop and pad and advance the count up to 35.

Parameters:

- `prop`: Pickup prop.
- `pad`: Pad number.

### enemyAddToBagList

```c
void enemyAddToBagList(void *prop, int pad);
```

Pointer hazard: The table holds 6 entries. A call past a full table writes out of bounds.

Record a bag pickup.

Behavior:

- MUST store the prop and pad and advance the count up to 6.

Parameters:

- `prop`: Pickup prop.
- `pad`: Pad number.

### enemyAddToHealthList

```c
void enemyAddToHealthList(void *prop, int pad);
```

Pointer hazard: The table holds 25 entries. A call past a full table writes out of bounds.

Record a health pickup.

Behavior:

- MUST store the prop and pad and advance the count up to 25.

Parameters:

- `prop`: Pickup prop.
- `pad`: Pad number.

### enemyAddToDropList

```c
void enemyAddToDropList(void *prop, int pad);
```

Pointer hazard: The table holds 20 entries. A call past a full table writes out of bounds.

Record a drop point.

Behavior:

- MUST store the prop and pad and advance the count up to 20.

Parameters:

- `prop`: Drop prop.
- `pad`: Pad number.

### enemyAddToPropList

```c
void enemyAddToPropList(void *prop);
```

Pointer hazard: The table holds 10 entries. A call past a full table writes out of bounds.

Record a base prop.

Behavior:

- MUST store a prop of type 201 or 202 with its closest pad and advance the count up to 10.

Parameters:

- `prop`: Prop to inspect.

Note: The count is read once before the type test and again after closestpad. Matching needs both reads.

### enemyGetNumBases

```c
int enemyGetNumBases(void);
```

Return the number of bases.

Behavior:

- MUST return `numBases`.

Returns: The base count.

### enemyGetBase

```c
Prop *enemyGetBase(int idx);
```

Return the prop of a base.

Behavior:

- MUST read the base table without a range check.

Parameters:

- `idx`: Base index from 0 to numBases - 1.

Returns: The base prop.

### enemyAddToEscortList

```c
void enemyAddToEscortList(void *p);
```

Pointer hazard: The table holds 5 entries. A call past a full table writes out of bounds.

Record an escort prop.

Behavior:

- MUST store the prop and advance the count up to 5.

Parameters:

- `p`: Escort prop.

### enemySetRoom

```c
void enemySetRoom(Enemy *e, int reset);
```

Update the room and eye position of a character.

Behavior:

- MUST take the room of the current pad for unseen characters and follow portal crossings otherwise, with a floor based fallback.

Parameters:

- `e`: Character to update.
- `reset`: Nonzero restarts the room tracking from the current position.

### enemySetMoveMode

```c
void enemySetMoveMode(Enemy *e, int mode);
```

Change the movement flags of a character.

Behavior:

- MUST set and clear animation flags for the mode and ignore other values.

Parameters:

- `e`: Character to change.
- `mode`: 1 move, 4 crouch, 8 stand, 32 die, 128 back off, 512 one shot animation, 1024 patrol, 2048 flag 0x800.

### enemyPatrol

```c
void enemyPatrol(Enemy *e);
```

Run the patrol state.

Behavior:

- MUST walk the pad list of the patrol path in a loop. Outside mode 4 MUST attack a noticed target.

Parameters:

- `e`: Character in state 0x10000.

### enemyAmbushRight

```c
void enemyAmbushRight(Enemy *e);
```

Run the right side ambush state.

Behavior:

- MUST wait until triggered, play the ambush animation and then attack. MUST also attack when it notices its target.

Parameters:

- `e`: Character in state 0x4000.

### enemyAmbushLeft

```c
void enemyAmbushLeft(Enemy *e);
```

Run the left side ambush state.

Behavior:

- MUST wait until triggered, play the ambush animation and then attack. MUST also attack when it notices its target.

Parameters:

- `e`: Character in state 0x8000.

### enemyAmbushWallRight

```c
void enemyAmbushWallRight(Enemy *e);
```

Run the ambush from behind a wall on the right.

Behavior:

- MUST hide, step out to fire and step back through the sub states, and MUST attack openly when the target gets behind the wall.

Parameters:

- `e`: Character in state 0x200000 with a target.

### enemyAmbushWallLeft

```c
void enemyAmbushWallLeft(Enemy *e);
```

Run the ambush from behind a wall on the left.

Behavior:

- MUST hide, step out to fire and step back through the sub states, and MUST attack openly when the target gets behind the wall.

Parameters:

- `e`: Character in state 0x400000 with a target.

### enemyTriggered

```c
int enemyTriggered(Enemy *e);
```

Test whether a player set off the ambush of a character.

Behavior:

- MUST fire when a player stands on the trigger pad, and then target that player. Except on US 1.1 MUST also fire for a player within 4 units.

Parameters:

- `e`: Ambushing character.

Returns: 1 when triggered and 0 otherwise.

### enemyAmbushCrouch

```c
void enemyAmbushCrouch(Enemy *e);
```

Run the crouching ambush state.

Behavior:

- MUST cycle through duck, peek, fire, lean and grenade sub states and MUST leave the ambush when the target is close or outside the view cone.

Parameters:

- `e`: Character in state 0x80000 with a target.

Note: Versions differ in the distance test and in the timing and odds of the sub states.

### enemyPillarAlien

```c
void enemyPillarAlien(Enemy *e);
```

Run the alien that hides on a pillar.

Behavior:

- MUST wait until a player is within 10 units, play the drop animation and then hunt.

Parameters:

- `e`: Character in state 0x2000000.

### enemySnipe1

```c
void enemySnipe1(Enemy *e);
```

Run the sniper state.

Behavior:

- MUST alternate hiding, peeking and firing, and in mode 6 MUST switch to a base that is still standing.

Parameters:

- `e`: Character in state 0x100000.

### enemyWindow

```c
void enemyWindow(Enemy *e);
```

Run the window shooter state.

Behavior:

- MUST alternate ducking, peeking and firing, and MUST duck when fired at.

Parameters:

- `e`: Character in state 0x1000000.

### enemyNoRoute

```c
void enemyNoRoute(Enemy *e);
```

Run the state of a character that has no route to its target.

Behavior:

- MUST stand and fire at a visible target, and MUST look for another reachable target or objective.

Parameters:

- `e`: Character in state 0x4000000.

### enemySleep

```c
void enemySleep(Enemy *e);
```

Run the sleep state.

Behavior:

- MUST stand or crouch and wake when a player can see it.

Parameters:

- `e`: Character in state 0x2000.

### enemyFromSleepToAwake

```c
void enemyFromSleepToAwake(Enemy *e);
```

Wake a sleeping character.

Behavior:

- MUST pick a target and enter the queued ambush state or the awake state.

Parameters:

- `e`: Sleeping character.

### enemyAwake

```c
void enemyAwake(Enemy *e);
```

Run the awake state.

Behavior:

- MUST watch the target and enter the queued state and inform the others once the target is noticed.

Parameters:

- `e`: Character in state 0x20000.

### enemyPlayActivationSound

```c
void enemyPlayActivationSound(Enemy *e);
```

Play the wake up sound of a character.

Behavior:

- MUST choose the sound by character type and stay silent while no frames pass.

Parameters:

- `e`: Character that wakes.

### enemySetIdleAnimation

```c
void enemySetIdleAnimation(Enemy *e);
```

Play a random idle animation.

Behavior:

- MUST do nothing for a crouching character and MUST use animation 3 in mode 7.

Parameters:

- `e`: Character to animate.

### enemyInformOthers

```c
void enemyInformOthers(Enemy *e);
```

Alert nearby sleeping characters.

Behavior:

- In mode 7 MUST wake each listening character that is within its hearing range or in the same room line, and give it the caller target.

Parameters:

- `e`: Character that raises the alarm.

### enemyStoryPlayerAtPad

```c
int enemyStoryPlayerAtPad(int extref);
```

Test whether a player stands on a pad.

Behavior:

- MUST compare the pad of every player with the pad of the reference.

Parameters:

- `extref`: External pad reference.

Returns: 1 when a player is there and 0 otherwise.

### enemyAIDefaultSpawnHandler1

```c
void enemyAIDefaultSpawnHandler1(void);
```

Pointer hazard: enemyCreateNPC returns -1 on failure, which passes the success test and writes before the character table.

Run the spawn points of the level setup.

Behavior:

- MUST activate spawn points whose conditions hold and create characters at their rate and limits.

### enemyAITombHandler1

```c
void enemyAITombHandler1(void);
```

Run the tomb level event.

Behavior:

- Once a player carries the objective MUST open the doors and links on difficulty 2.

### enemyAIChineseHandler1

```c
void enemyAIChineseHandler1(void);
```

Run the Chinese level event.

Behavior:

- Once a player carries the objective MUST open the portal and door of difficulty 0 or 1.

### enemyAIMansionHandler1

```c
void enemyAIMansionHandler1(void);
```

Run the mansion level event.

Behavior:

- On difficulty 1 or 2 MUST open door 14 once two spawned characters have appeared and fewer than two remain.

### enemyAIDocksHandler1

```c
void enemyAIDocksHandler1(void);
```

Run the docks level event.

Behavior:

- MUST do nothing.

### enemyAIScifiHandler1

```c
void enemyAIScifiHandler1(void);
```

Run the scifi level events.

Behavior:

- MUST change doors and links when the control panel is used and again when a player carries the objective.

### enemyAIVillageHandler1

```c
void enemyAIVillageHandler1(void);
```

Run the village level event.

Behavior:

- Once a player carries the objective MUST open door 1 and its portal and link.

### enemyAILaunchHandler1

```c
void enemyAILaunchHandler1(Enemy *e);
```

Run the launch level events.

Behavior:

- MUST open the next pair of doors and its link as a player reaches each of four pads in order.

Parameters:

- `e`: Unused.

### enemyFiredAt

```c
int enemyFiredAt(Enemy *e);
```

Test whether the target is shooting at a character.

Behavior:

- MUST report a target that fired within 10 ticks while aiming at the character. Except on US 1.1 it MUST also be more than 5 units away.

Parameters:

- `e`: Character to test.

Returns: 1 when fired at and 0 otherwise.

### enemyDeleteNPC

```c
void enemyDeleteNPC(Enemy *e);
```

Remove a computer character.

Behavior:

- MUST disable the character and its prop, clear its guns and release its spawn point count.

Parameters:

- `e`: Character to remove.

### enemyCreateNPC

```c
int enemyCreateNPC(int pad, int type, int head, int item, int flags, int state, int mode);
```

Create a computer character at run time.

Behavior:

- MUST reuse the last dead slot or add one up to 100 characters and set its gun, start state and animation.

Parameters:

- `pad`: External pad reference.
- `type`: Character type.
- `head`: Head model.
- `item`: Gun id, or -1 for none.
- `flags`: Queued start state.
- `state`: Sub state, used for ambush style states.
- `mode`: State flags, or -1 to keep them. Used for ambush style states.

Returns: The character index, or -1 when no slot is free.

### debugPrintStateInfo

```c
void debugPrintStateInfo(void);
```

Print the AI state of every active character.

Behavior:

- MUST print one row per character that is not dead or asleep. US 1.1 also draws a sight line for character 10.

### enemyAIFutureLastStandHandler

```c
void enemyAIFutureLastStandHandler(void);
```

Run the waves of the last stand mode.

Behavior:

- In mode 6 MUST spawn attack waves and snipers on their timers, award the bonus after each phase and advance the phase.

### aiEndTick

```c
void aiEndTick(void);
```

Run the AI work done after the characters tick.

Behavior:

- MUST do nothing.

### enemyPreCalcEnemyRoutes

```c
void enemyPreCalcEnemyRoutes(void);
```

Rank the weapon pickups that each pad leads to.

Behavior:

- MUST store per pad up to five pickups ordered by weapon value and route cost.

### enemyCheckAllRoutes

```c
void enemyCheckAllRoutes(void);
```

Check all enemy routes.

Behavior:

- MUST do nothing.

### enemyAddToExplosionList

```c
void enemyAddToExplosionList(void);
```

Record an explosion.

Behavior:

- MUST do nothing.

### enemyRemoveFromExplosionList

```c
void enemyRemoveFromExplosionList(void);
```

Forget an explosion.

Behavior:

- MUST do nothing.

### enemyExplosionNearby

```c
int enemyExplosionNearby(Enemy *e);
```

Original bug: The distance starts at -1 and no squared distance is lower, so no explosion is ever found.

Test for an explosion near a character.

Behavior:

- MUST write the character position into every explosion entry and MUST return -1.

Parameters:

- `e`: Character to test.

Returns: Always -1.

### playerCampingDetection

```c
void playerCampingDetection(void);
```

Update the camping record of each player.

Behavior:

- MUST clear the camping timer and move the camp point when the player is more than 6 units away from it.

Note: The timer is cleared on every call, not only when the player moves.

### campingPad

```c
int campingPad(int pad);
```

Test whether a pad is in view of a camping player.

Behavior:

- MUST check the rooms of each player whose camping timer exceeds 4.

Parameters:

- `pad`: Pad number.

Returns: 1 when watched and 0 otherwise.

### enemyRoomDrawn

```c
int enemyRoomDrawn(int room);
```

Test whether a room is drawn for any player.

Behavior:

- MUST search the room list of every player.

Parameters:

- `room`: Room number.

Returns: 1 when listed and 0 otherwise.

### enemyGetPadProp

```c
EnemySpawn *enemyGetPadProp(int pad);
```

Find the drop point on a pad.

Behavior:

- MUST search the drop table.

Parameters:

- `pad`: Pad number.

Returns: The table entry, or null when there is none.

### checkCoopTarget

```c
Enemy *checkCoopTarget(Enemy *e);
```

Switch a story target to the other player when it is out of sight.

Behavior:

- In mode 7, or mode 6 on level 8, MUST return the other living player for an unseen character target and keep the target otherwise.

Parameters:

- `e`: Character with a target.

Returns: The target prop to use.

---

## Related

- Uses: [bullet_layout](../../include/bullet_layout.md), [car_layout](../../include/car_layout.md), [chr_layout](../../include/chr_layout.md), [include/enemy](../../include/enemy.md), [enemy_layout](../../include/enemy_layout.md), [game_layout](../../include/game_layout.md), [gun_layout](../../include/gun_layout.md), [include/pad](../../include/pad.md), [player_layout](../../include/player_layout.md), [specialfx_layout](../../include/specialfx_layout.md)
- Used By: none
- Related Blobs: none
