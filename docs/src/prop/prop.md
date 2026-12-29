<!-- cakeunbake:generated, do not edit by hand -->

[Prev](car.md) | [Up](../../Home.md) | [Next](special.md)

# prop

Source: `src/prop/prop.c`

## Data

None.

## Functions

### propControlPanelActivated

```c
int propControlPanelActivated(void);
```

Returns whether the level control panel has been used.

Behavior:

- Reads the flag that initDamagedProps clears and controlActivate sets.

Returns: Nonzero once activated.

### propRestartWallMem

```c
void propRestartWallMem(void);
```

Marks every wall memory block as empty without freeing it.

Behavior:

- Walks the block chain and sets the used byte count of each block to 0.

### propResetWallMem

```c
void propResetWallMem(void);
```

Cuts the wall memory chain back to its first block and empties it.

Behavior:

- Clears the next pointer of the first block, then calls propRestartWallMem. Later blocks are dropped, not freed.

### propAllocWallMem

```c
void *propAllocWallMem(int size);
```

Pointer hazard: The result of memAlloc for a new block is not checked.

Bump allocates wall memory from a chain of 4096 byte blocks.

Behavior:

- Takes the first block with room, appending a new block from memAlloc when none has.

Parameters:

- `size`: Bytes needed.

Returns: Pointer to the memory, or 0 when size is over 4096.

### propGetOriginalWalls

```c
void propGetOriginalWalls(int propNum, PropWall ***walls, int **parts);
```

Returns the model space wall list of a prop id and its part indexes.

Behavior:

- Reads both pointers from PropWallsFloors.

Parameters:

- `propNum`: Prop id, an index into proptable.
- `walls`: Receives the null terminated wall list.
- `parts`: Receives the matrix part index of each wall.

### propGetOriginalFloors

```c
void propGetOriginalFloors(int propNum, PropFloor ***floors, int **parts);
```

Returns the model space floor list of a prop id and its part indexes.

Behavior:

- Reads both pointers from PropWallsFloors.

Parameters:

- `propNum`: Prop id, an index into proptable.
- `floors`: Receives the null terminated floor list.
- `parts`: Receives the matrix part index of each floor.

### propDump

```c
void propDump(const Prop *props, int count);
```

Walks an array of props without doing anything with them.

Behavior:

- Steps a local pointer over the array. Nothing is read back, written or printed.

Parameters:

- `props`: First prop.
- `count`: Number of props.

Note: Quirk: every branch of the type test only advances, which keeps the compare the original emits.

### propRestart

```c
void propRestart(void);
```

Empties the prop tables and counters for a level restart.

Behavior:

- Zeroes the prop, door, car, turret, pickup and collision list counts, clears the pickup, corpse, head and per level pools, and marks wall memory empty.

### propReset

```c
void propReset(void);
```

Allocates the level prop tables and clears the cached model data when a level loads.

Behavior:

- Sets max_props (20 on level 102, else 300), allocates every pool, clears the model pointer and second relocation word of each proptable entry, the original walls and floors and the head relocation marks, then restarts.

### propEnd

```c
void propEnd(void);
```

Drops the level prop table pointers unless the level is restarting.

Behavior:

- When restart is 0, sets the eight pool pointers to 0. The memory itself is not freed here.

### propGetName

```c
char *propGetName(int type);
```

Pointer hazard: The index is not checked.

Returns the name of a prop id.

Behavior:

- Reads the name from proptable.

Parameters:

- `type`: Prop id, an index into proptable.

Returns: Name string.

### propSetOb

```c
void propSetOb(int type, void *ob);
```

Pointer hazard: The index is not checked.

Sets the loaded model of a prop id.

Behavior:

- Writes the model pointer of the proptable entry.

Parameters:

- `type`: Prop id, an index into proptable.
- `ob`: Model pointer, or 0.

### propSetHandler

```c
void propSetHandler(Prop *p, int idx, void *fn, void *data);
```

Pointer hazard: The slot index is not checked.

Fills one callback slot of a prop.

Behavior:

- Stores the data pointer and the function in the slot.

Parameters:

- `p`: Prop.
- `idx`: Slot from 0 to 9: 2 use, 3 damage, 5 per tick.
- `fn`: Handler function, or 0.
- `data`: Value handed back to the handler.

### getPropType

```c
int getPropType(int type);
```

Pointer hazard: The index is not checked.

Returns the kind bit of a prop id.

Behavior:

- Reads the type field of the proptable entry.

Parameters:

- `type`: Prop id, an index into proptable.

Returns: Kind bit, as copied into Prop.type.

### propAddPreLoad

```c
void propAddPreLoad(int type);
```

Queues the model of a prop id for preloading.

Behavior:

- Passes the object file number of the proptable entry to preloadAddOb.

Parameters:

- `type`: Prop id, an index into proptable.

### propGetAimProp

```c
Prop *propGetAimProp(void);
```

Finds a prop the current player is aiming at.

Behavior:

- Tests the aim ray against a box of side 1 centred on each prop slot.

Returns: The last matching prop in table order, or 0.

Note: Quirk: distance is not compared, so the result is not necessarily the nearest prop.

### propCalculateWalls

```c
void propCalculateWalls(Prop *p, int animated);
```

Rebuilds the world space walls of a prop from the model space walls of its id.

Behavior:

- Transforms each wall by the prop position and yaw, first by its part matrix when animated. Prop id 311 then has every wall stretched to the shared lowest and highest height. Does nothing without a wall list.

Parameters:

- `p`: Prop.
- `animated`: Nonzero applies the current part matrices.

Note: Quirk: pins registers with inline asm to match the original code.

### propCalculateFloors

```c
void propCalculateFloors(Prop *p, int animated);
```

Rebuilds the world space floors of a prop from the model space floors of its id.

Behavior:

- Copies type, vertex count and flags, then transforms each vertex by the prop position and yaw, first by its part matrix when animated. Does nothing without a floor list.

Parameters:

- `p`: Prop.
- `animated`: Nonzero applies the current part matrices.

Note: Quirk: the X store of each vertex goes through an inline addiu to match the original addressing.

### propCalculateWallsFloorsOriginal

```c
void propCalculateWallsFloorsOriginal(int type, int id);
```

Pointer hazard: The result of memAlloc is not checked, and the model of the id must already be loaded.

Builds the box shaped walls and floor of a prop id from its model vertices.

Behavior:

- Allocates the tables in PropWallsFloors and gives each box four walls and one floor: one box for kinds 1, 128 and 512 and id 311, one per part for doors (kind 4), two for id 310. Other kinds and ids of kind 256 get nothing.

Parameters:

- `type`: Prop kind bit.
- `id`: Prop id, an index into proptable.

### propCalculateCentrePos

```c
void propCalculateCentrePos(Prop *p);
```

Measures the model bounds of a prop and stores its centre and half sizes.

Behavior:

- Saves the unrotated centre in s_PropCentrePos by prop id, the yaw rotated centre in boundsCenter, and the half height and larger horizontal half extent. Id 310 gets twice the half width.

Parameters:

- `p`: Prop.

### propAllocateWallsFloors

```c
void propAllocateWallsFloors(Prop *p);
```

Pointer hazard: A 0 result from propAllocWallMem, for more than 4096 bytes, is not checked.

Gives a prop its own world space wall and floor lists.

Behavior:

- Sizes them from the original lists of the prop id and takes them from wall memory. Both lists are 0 when the id has no original data.

Parameters:

- `p`: Prop.

Note: Quirk: the floor list is filled through a char pointer; a PropFloor pointer store changes the original order.

### propNeedsWallsFloorsCalculating

```c
int propNeedsWallsFloorsCalculating(int type);
```

Tells whether a prop id needs walls and floors built.

Behavior:

- Masks the proptable flags with 6.

Parameters:

- `type`: Prop id, an index into proptable.

Returns: The masked flags, nonzero if so.

### propNeedsBoundsCalculating

```c
int propNeedsBoundsCalculating(int type);
```

Tells whether the model of a prop id needs bounds computed.

Behavior:

- Masks the proptable flags with 1.

Parameters:

- `type`: Prop id, an index into proptable.

Returns: The masked flag, nonzero if so.

### propDoCollisionsCanNotPush

```c
int propDoCollisionsCanNotPush(int type);
```

Tells whether a prop id belongs on the fixed collision list.

Behavior:

- Masks the proptable flags with 0x10.

Parameters:

- `type`: Prop id, an index into proptable.

Returns: The masked flag, nonzero if so.

### propDoCollisionsCanPush

```c
int propDoCollisionsCanPush(int type);
```

Tells whether a prop id belongs on the pushable collision list.

Behavior:

- Masks the proptable flags with 8.

Parameters:

- `type`: Prop id, an index into proptable.

Returns: The masked flag, nonzero if so.

### propPutPropInCollisionList

```c
void propPutPropInCollisionList(Prop *p);
```

Pointer hazard: Appending does not check the capacity of the list.

Adds a prop to the collision list its id asks for.

Behavior:

- Prefers the pushable list over the fixed one, fills a deleted slot when one is counted and appends otherwise.

Parameters:

- `p`: Prop.

### getfreehead

```c
PropHead *getfreehead(void);
```

Takes a free record from the pool of 15 flying heads.

Behavior:

- Marks the first unused slot of headused and returns its record.

Returns: The record, or 0 when all 15 are used.

### freehead

```c
void freehead(PropHead *head);
```

Returns a head record to the pool.

Behavior:

- Clears the used mark of the matching slot. A pointer outside the pool is ignored.

Parameters:

- `head`: Record to free.

### propNew

```c
Prop *propNew(int id, float x, float y, float z, float yaw);
```

Pointer hazard: num_props is not checked against max_props, and door, car and turret pools are not bounds checked.
Pointer hazard: A head prop keeps a 0 data pointer when getfreehead has no record left.

Creates a prop of one id at a position, reusing a deleted slot when one is free.

Behavior:

- Loads and measures the model on first use, resets the record, adds it to a collision list, gives it kind specific storage, walls, floors and rooms, marks character model parts and installs damage handlers.

Parameters:

- `id`: Prop id, an index into proptable.
- `x`: X position.
- `y`: Y position.
- `z`: Z position.
- `yaw`: Heading in degrees.

Returns: The new prop.

### initDamagedProps

```c
void initDamagedProps(Prop *p);
```

Installs the damage and use handlers that certain prop ids need.

Behavior:

- Drums, crates, targets 201 and 202, metal crates, the two mounted guns (which also create their gun prop) and control panel 287 each get their flags and handler. Other ids are left alone.

Parameters:

- `p`: Prop.

### getPropViewportDrawFlags

```c
int getPropViewportDrawFlags(void);
```

Builds the viewport draw mask for the current player count.

Behavior:

- Sets one bit from 0x01000000 upward per player.

Returns: The mask, or 0 when the count is not 1 to 4.

### writePropKeyFile

```c
void writePropKeyFile(void);
```

Pointer hazard: The 1000000 byte buffer from malloc is not checked.

Writes the prop name and id table that the editor files refer to.

Behavior:

- Formats all 713 entries into a heap buffer and saves it, copying an existing file to a backup first.

### propEditSave

```c
void propEditSave(void);
```

Pointer hazard: The buffer from malloc is not checked.

Saves the placed props of the current level to an editor file.

Behavior:

- Writes header lines and one entry per prop with an extref to a file named from the level number, backing up an existing file, then writes the key file.

### propGetNewExtref

```c
int propGetNewExtref(void);
```

Returns an unused external reference number.

Behavior:

- Scans the extref of every prop slot.

Returns: One more than the highest used number, and at least 1001.

### propDelete

```c
void propDelete(Prop *p);
```

Deletes a prop and frees what it owns.

Behavior:

- Deletes the object instance, detaches the prop, marks the slot free, returns head storage to its pool and removes the prop from its collision list.

Parameters:

- `p`: Prop.

### propRemovePropFromCollisionList

```c
void propRemovePropFromCollisionList(Prop *p);
```

Removes a prop from the collision list its id uses.

Behavior:

- Clears the matching slot of the pushable or fixed list and counts it as free.

Parameters:

- `p`: Prop.

### remoteGetPivoteOffset

```c
int remoteGetPivoteOffset(Prop *p);
```

Returns the model space pivot of a turret.

Behavior:

- Uses the offset data of the first model part, skipping 12 bytes unless the id is 425 or the part kind is 1.

Parameters:

- `p`: Turret prop.

Returns: Address of the three floats, returned as an int.

### remoteGetPivotePos

```c
void remoteGetPivotePos(Prop *p, float *result);
```

Computes the world position of a turret pivot.

Behavior:

- Rotates the pivot offset by the prop yaw and adds the prop position.

Parameters:

- `p`: Turret prop.
- `result`: Receives the three coordinates.

### remotePropNew

```c
Prop *remotePropNew(int id, float *positionArg, float yaw, float *originArg, int flagsArg, float range, float yawMinArg, float yawMax, float angle, float velocity, int ownerArg, int teamArg);
```

Creates a turret prop with its sweep limits, watch range and team.

Behavior:

- Creates the prop, fills its turret record and finds its room. It sweeps on its own, or waits for a user when bit 32 of the flags is set, and stays inert when the first model part has no kind.

Parameters:

- `id`: Prop id.
- `positionArg`: Position.
- `yaw`: Heading of the base in degrees.
- `originArg`: Point giving the height of the watched spot.
- `flagsArg`: Turret flags; 32 makes it manned.
- `range`: Radius around the watched spot that triggers tracking.
- `yawMinArg`: Lowest sweep yaw.
- `yawMax`: Highest sweep yaw.
- `angle`: Starting yaw relative to the base.
- `velocity`: Sweep yaw speed per frame.
- `ownerArg`: Gun index of the turret, stored in the link and later given to gunSetPlayerZoom.
- `teamArg`: Team it spares, or 0 to target everyone.

Returns: The new prop.

Note: Quirk: pins registers with inline asm to match the original code.

### doorNewInVolume

```c
Prop *doorNewInVolume(int id, int volumeId, int direction);
```

Pointer hazard: The volume returned by bgGetVolume is not checked.

Creates a door placed and rotated from a level volume.

Behavior:

- Calls doorNew at the volume position, then takes pitch and yaw from the volume.

Parameters:

- `id`: Prop id of the door.
- `volumeId`: Volume id.
- `direction`: Door slot index passed to doorNew.

Returns: The door prop.

### doorActivate

```c
void doorActivate(Prop *p);
```

Use handler of a door.

Behavior:

- Raises the activated event bit, which doorPropTick turns into a toggle.

Parameters:

- `p`: Door prop.

### doorNew

```c
Prop *doorNew(int id, float x, float y, float z, int index);
```

Pointer hazard: The index is not checked against the size of doors.
Pointer hazard: Ids without a case leave travel unset.

Creates a door prop, closed and unlocked, with the movement and travel of its prop id.

Behavior:

- Creates the prop, poses its model, installs doorActivate and records the slot in doors when the index is not negative. Ids without a case get movement 0.

Parameters:

- `id`: Prop id of the door.
- `x`: X position.
- `y`: Y position.
- `z`: Z position.
- `index`: Door slot, or negative for none.

Returns: The door prop.

### gunNew

```c
Prop *gunNew(int id, float x, float y, float z, float yaw);
```

Creates a gun prop.

Behavior:

- Passes its arguments to propNew unchanged.

Parameters:

- `id`: Prop id.
- `x`: X position.
- `y`: Y position.
- `z`: Z position.
- `yaw`: Heading in degrees.

Returns: The new prop.

### propCalcRooms

```c
void propCalcRooms(Prop *p);
```

Finds the rooms a prop touches.

Behavior:

- Does nothing for props that keep their rooms. A room prop takes id minus 512. Doors and cars, and props whose centre is in no room, take every room their bounds cross; others take the room of their centre.

Parameters:

- `p`: Prop.

### propSetRoom

```c
void propSetRoom(Prop *p);
```

Chooses the main room of a prop from the rooms it touches.

Behavior:

- With several rooms, takes the visible one with the lowest non negative level and keeps the old room if none qualifies. Props that keep their rooms are left alone.

Parameters:

- `p`: Prop.

### propUpdate

```c
void propUpdate(Prop *p);
```

Refreshes the rooms of a moved prop and records its pose for the next frame.

Behavior:

- Recomputes rooms when position or yaw changed or none are known, adds the distance a character moved to stat 46, then copies position, angles and flags to the previous fields.

Parameters:

- `p`: Prop. Bit 0x40000000 of flags10 skips the room update but still records the pose.

### propUpdateRooms

```c
void propUpdateRooms(void);
```

Chooses the main room of every live prop again.

Behavior:

- Calls propSetRoom on each slot that is not free and does not keep its rooms.

### propChrCanPickupBag

```c
int propChrCanPickupBag(CnChr *chr, Prop *bag);
```

Tells whether a character can pick up a team bag.

Behavior:

- Refuses a blocked or already carrying character and a carried bag, and outside game mode 1 also the own team bag.

Parameters:

- `chr`: Character.
- `bag`: Bag prop.

Returns: 1 if allowed, else 0.

### lobsterPropTick

```c
void lobsterPropTick(Prop *p);
```

Poses the claw and legs of the lobster pickup.

Behavior:

- Derives the three angles from the frame count and, when the prop is animated, rebuilds the part matrices.

Parameters:

- `p`: Lobster prop.

### pickupPropTick

```c
void pickupPropTick(Prop *p);
```

Runs one frame of a pickup and hands it to a character that touches it.

Behavior:

- Counts down fading, spins and bobs the model, then applies health, armour, weapon, ammunition or bag effects to the first character in reach, and takes a carried bag to a delivery point.

Parameters:

- `p`: Pickup prop.

### propDropBagOnDrop

```c
void propDropBagOnDrop(void *character, void *pad, Prop *p);
```

Handles a bag that reaches a delivery pad.

Behavior:

- Scores for the pad team or secures that team's own bag, shows messages, then hides the bag in game mode 5 and otherwise returns it home.

Parameters:

- `character`: Record of the character concerned.
- `pad`: Delivery pad prop.
- `p`: Bag prop.

### bagSecuredMessage

```c
void bagSecuredMessage(CnChr *character);
```

Announces that a bag was secured.

Behavior:

- Counts stat 38 for the character and messages it and the other players of its team.

Parameters:

- `character`: Character who secured the bag.

### headPropNew

```c
Prop *headPropNew(Prop *source, float *velocity);
```

Pointer hazard: Writes through the head record, which is 0 when the head pool is full.

Creates the flying head knocked off a character.

Behavior:

- Creates the head prop at the source, transforms its model once per head, stores the start velocity and marks the source headless.

Parameters:

- `source`: Character prop losing its head.
- `velocity`: Starting velocity.

Returns: The head prop, or 0 when the source is already headless or has no head id.

### headPropTick

```c
void headPropTick(Prop *p);
```

Original bug: On a bounce the speed is sqrt(x * x) + y * y + z * z, not the length of the move.

Flies, bounces and fades a knocked off head.

Behavior:

- Steps a state machine: attach to the owner, take over its pose, launch, then fall and bounce off geometry until the lifetime ends, fading in the last second before deletion.

Parameters:

- `p`: Head prop.

### doorPropTick

```c
void doorPropTick(Prop *p);
```

Runs one frame of a door.

Behavior:

- Toggles on the activated bit unless locked, moves the open amount by 0.02 per frame, closes after more than 180 frames fully open unless locked, and applies the movement kind to the model.

Parameters:

- `p`: Door prop.

### doorLock

```c
void doorLock(int idx);
```

Pointer hazard: The index is not checked and an unused slot of doors is not tested for null.

Locks a door.

Behavior:

- Sets the locked field, which blocks use toggles and automatic closing.

Parameters:

- `idx`: Door slot index.

### doorUnlock

```c
void doorUnlock(int idx);
```

Pointer hazard: The index is not checked and an unused slot of doors is not tested for null.

Unlocks a door.

Behavior:

- Clears the locked field.

Parameters:

- `idx`: Door slot index.

### doorOpen

```c
void doorOpen(int idx);
```

Pointer hazard: The index is not checked and an unused slot of doors is not tested for null.

Opens a door.

Behavior:

- Sets the open field, so the door moves open on later ticks.

Parameters:

- `idx`: Door slot index.

### doorClose

```c
void doorClose(int idx);
```

Pointer hazard: The index is not checked and an unused slot of doors is not tested for null.

Closes a door.

Behavior:

- Clears the open field, so the door moves closed on later ticks.

Parameters:

- `idx`: Door slot index.

### remoteGetStandPos

```c
void remoteGetStandPos(Prop *p, float yaw, float *position);
```

Computes where a player stands to use a turret.

Behavior:

- Places the player 0.75 behind the pivot along the given yaw, lowered by the pivot height.

Parameters:

- `p`: Turret prop.
- `yaw`: Facing of the user in degrees.
- `position`: Receives the position.

### remoteGetStandAngle

```c
float remoteGetStandAngle(Prop *p, const float *position);
```

Computes the heading from a position to a turret pivot.

Behavior:

- Takes the horizontal angle to the world position of the pivot.

Parameters:

- `p`: Turret prop.
- `position`: Point to look from.

Returns: Degrees from 0 up to 360.

### remotePropTick

```c
void remotePropTick(Prop *p);
```

Original bug: The sweep aim adds the X pivot offset, not the Y one, to the height of the prop.

Runs one frame of a turret, automatic or player controlled.

Behavior:

- States: sweep, track and fire at a seen target, return to the sweep, wait for a user, turn the user into place and follow the user's aim. Then poses the model, adds recoil and fires.

Parameters:

- `p`: Turret prop.

### chrPropTick

```c
void chrPropTick(Prop *p);
```

Runs one frame of a character prop.

Behavior:

- Draws the flashing colour overlay, keeps play time statistics, runs enemyTick for computer controlled characters and picks the upper body animation from the firing and movement state.

Parameters:

- `p`: Character prop.

Note: Quirk: reads the character record through fixed byte offsets.

### chrPropTickAfter

```c
void chrPropTickAfter(Prop *p);
```

Places the items that follow a character after its own tick.

Behavior:

- Positions the linked marker prop above the character and, for character state 2, runs the muzzle effect and glow of animation 553.

Parameters:

- `p`: Character prop.

### corpsePropTick

```c
void corpsePropTick(Prop *p);
```

Sets the visibility of a corpse.

Behavior:

- Visible while the prop is animated, hidden when bit 0x100 is set.

Parameters:

- `p`: Corpse prop.

### gunPropTick

```c
void gunPropTick(void);
```

Tick of gun props.

Behavior:

- Does nothing.

### droppingPickupPropTick

```c
void droppingPickupPropTick(Prop *p);
```

Moves a dropped pickup toward its pad and settles it.

Behavior:

- Advances position and spin while the flight timer runs, then snaps to the landing target, starts the fade of a thrown weapon and delivers a bag that landed on a delivery pad.

Parameters:

- `p`: Pickup prop.

### propDrop

```c
void propDrop(Prop *p, CnChr *chrArg, int *thrown);
```

Releases a held prop and sends it to a free pad nearby.

Behavior:

- When thrown, deletes the held prop and replaces it with a weapon pickup if ammunition remains; otherwise detaches it. Picks the nearest reachable pad and sets up the flight.

Parameters:

- `p`: Held prop.
- `chrArg`: Character record of the holder.
- `thrown`: Null for a forced drop, else points to the gun number used to look up the ammunition.

### propUnattach

```c
void propUnattach(Prop *p);
```

Detaches a prop from its holder.

Behavior:

- Clears the attachment fields and the keep rooms bit and resets every part matrix to identity.

Parameters:

- `p`: Prop.

### propTickBefore

```c
void propTickBefore(void);
```

Prepares and ticks every live prop before the rest of the frame.

Behavior:

- Allocates the frame matrix and light buffers, clears override pointers, then runs the tick of each prop kind, rebuilds walls and floors of moved props and updates each bounds centre.

### propUpdateObjectLighting

```c
static __inline__ void propUpdateObjectLighting(Prop *p, int attached);
```

Refreshes the lighting of a lit prop.

Behavior:

- Relights when a viewport shows it, it is animated and the player updates lights; otherwise zeroes the light values.

Parameters:

- `p`: Prop.
- `attached`: Not read.

### propTickAfter

```c
void propTickAfter(void);
```

Finishes every live prop after the frame logic.

Behavior:

- Handles free standing props first, then attached ones: per tick handler, lighting and propUpdate. Attached props also follow their holder, and detach when their event bit 4 is set.

### propTickPlayer

```c
void propTickPlayer(void);
```

Lets the current player use a nearby prop.

Behavior:

- When the action button is pressed, raises the activated bit of every usable prop within 2.5 and calls its use handler.

### propGfxRoomPreproc

```c
void propGfxRoomPreproc(void);
```

Pointer hazard: Room 213 passes the bound of 214 although p_roomprops has 213 rows and only 213 counts are cleared here.
Pointer hazard: US 1.1 has no room bound check.

Sorts the props into per room draw lists.

Behavior:

- Keeps up to 100 props per room and leaves out room props when viewbg is 0.

### propGfxRoom

```c
void propGfxRoom(int room, int renderPass);
```

Draws the props of a room.

Behavior:

- Draws each visible live prop of the room list, setting the window clip first for id 310.

Parameters:

- `room`: Room index.
- `renderPass`: Render pass handed to obInstGfx.

### propAttachUpdate

```c
void propAttachUpdate(Prop *p);
```

Pointer hazard: The grip matrix stays uninitialised for unlisted kinds and for kinds 16 and 32 without grip bit 1 or 2.

Moves an attached prop with its holder.

Behavior:

- Copies the holder matrix it grips, adds the grip offset for its kind and takes the holder pose and room. A hidden or unseen holder leaves it 0.75 above the holder. Some weapons also spin a barrel.

Parameters:

- `p`: Prop.

### propSetAttached

```c
void propSetAttached(Prop *p, Prop *parent, int param2, int param3);
```

Pointer hazard: Neither parent nor its owner is checked for null.

Attaches a prop to a holder.

Behavior:

- Makes the prop non collidable, keeps its rooms, switches to attached matrix mode and takes the holder room.

Parameters:

- `p`: Prop.
- `parent`: Object instance of the holder, typed as Prop.
- `param2`: Holder matrix number to follow.
- `param3`: Grip bits, 1 or 2.

### propSetMtxRoll

```c
void propSetMtxRoll(Prop *p, ObInstance *ob, const float pos[3], float roll, float yaw);
```

Pointer hazard: Sets the matrix count of the model, which props of the same id share.

Puts a prop into the rolled matrix mode.

Behavior:

- Stores the roll value, clears the roll angle, stores the position in fpos and cuts the model to one matrix.

Parameters:

- `p`: Prop.
- `ob`: Not read.
- `pos`: Position to store.
- `roll`: Roll value to store.
- `yaw`: Not read.

### propGetNext

```c
Prop *propGetNext(Prop *p, int type);
```

Finds the next prop of a kind after a given one, wrapping around the table.

Behavior:

- Type -1 matches any kind but room props. The search stops on returning to the start prop.

Parameters:

- `p`: Start prop, or 0.
- `type`: Kind bit, or -1.

Returns: The next match, or 0.

Note: Quirk: from 0 the search starts at the second slot and reaches the first after wrapping.

### propGetNum

```c
Prop *propGetNum(int id);
```

Finds the first prop of a prop id.

Behavior:

- Scans the table in order, including freed slots.

Parameters:

- `id`: Prop id.

Returns: The prop, or 0.

### propLineTestRoom

```c
Prop *propLineTestRoom(int room, float *start, float *dir, int mode, float *outPos, float *outNormal, int mask, int flags);
```

Finds the nearest prop hit by a line in one room.

Behavior:

- Tests the room prop, then every collidable prop of both collision lists in the room, using the character test for characters. Confirms the hit part of each new nearest hit.

Parameters:

- `room`: Room.
- `start`: Start point.
- `dir`: Direction and length.
- `mode`: 0 limits hits to the length of dir, else the far constant.
- `outPos`: Receives the hit point, or 0.
- `outNormal`: Receives the hit normal, or 0.
- `mask`: Kind bits to skip; the lists always also skip 0x70.
- `flags`: Bit 4 skips characters with bit 0x20 at record offset 2708.

Returns: The prop hit, or 0.

### propWallProduct

```c
static __inline__ float propWallProduct(float a, float b);
```

Multiplies two wall terms.

Behavior:

- Takes them as arguments to fix their evaluation order.

Parameters:

- `a`: Left factor.
- `b`: Right factor.

Returns: The product.

### moveTestPropWalls

```c
float moveTestPropWalls(int param0, Prop *p, float *box, float *pos, float radius, float height, float *dir, float *normal, float *out);
```

Pointer hazard: normal may be null only for props that are not pushable.

Tests a moving circle against the walls of one prop.

Behavior:

- For pushable props, a circle already inside is pushed out through the nearest wall when that spot is free. Other props go through moveTestWall.

Parameters:

- `param0`: Character number handed to moveTest.
- `p`: Prop.
- `box`: Bounds of the mover.
- `pos`: Position, may be moved.
- `radius`: Radius.
- `height`: Height.
- `dir`: Move.
- `normal`: Receives the hit normal.
- `out`: Receives the radius found, a tenth of it after a push.

Returns: Fraction of the move allowed, from 0 to 1.

### propMoveTestRoom

```c
int propMoveTestRoom(int chrnum, int room, float *box, float *pos, float radius, float height, float *dir, float *outFrac, float *outNormal, float *outRadius, float *outRadiusNormal, int canPush);
```

Pointer hazard: The normals are copied out uninitialised when nothing sets them.

Tests a character move against the props of a room.

Behavior:

- Checks characters as circles, prop id 425 by its pivot and others by their walls, keeping the smallest move fraction and the nearest obstacle radius. The character's linked prop is ignored.

Parameters:

- `chrnum`: Character number.
- `room`: Room.
- `box`: Bounds of the mover.
- `pos`: Position.
- `radius`: Radius.
- `height`: Height.
- `dir`: Move in X and Z.
- `outFrac`: Receives the fraction, or 0.
- `outNormal`: Receives the hit normal, or 0.
- `outRadius`: Receives the nearest radius, or 0.
- `outRadiusNormal`: Receives the normal toward the nearest obstacle, or 0.
- `canPush`: Nonzero tests the pushable list, else the fixed one.

Returns: Character number of the character hit, or -1 for another prop or no hit.

### propFindFloorHeightRoom

```c
float propFindFloorHeightRoom(int room, float *position, int *flags, void **floorProp);
```

Finds the highest prop floor under a position.

Behavior:

- Searches collidable props of the room, and every car, on both collision lists.

Parameters:

- `room`: Room.
- `position`: Position.
- `flags`: Receives the floor flags, or 0.
- `floorProp`: Receives the prop of that floor, or 0.

Returns: Floor height, or the noPropFloor value when none is found.

### propSwipeTest

```c
int propSwipeTest(Prop *p, float *pos, float *a, float *b, float *hitPos, float *hitNormal);
```

Pointer hazard: When the prop room is 0 the line test room stays 0.

Traces a swipe from a prop and breaks the glass it crosses.

Behavior:

- Walks portals from the prop room, runs the glass test in every room of the swipe bounds, then line tests from pos to b with the prop itself excluded.

Parameters:

- `p`: Prop.
- `pos`: First point of the swipe.
- `a`: Second point, used for the bounds and glass test.
- `b`: End point.
- `hitPos`: Receives the hit position, or 0.
- `hitNormal`: Receives the hit normal, or 0.

Returns: Nonzero on a line hit.

### propDamage

```c
void propDamage(Prop *p, float damage, Prop *source, const float *pos, int type, int hitType, const float *hitDir, int extra, int flags);
```

Pointer hazard: pos is read without a null check when the source is a character.

Applies damage to a prop and reacts to it.

Behavior:

- Characters get handicaps, body part multipliers, armour, statistics, sounds, HUD effects and death or hit handling. Other props add to their damage total and call their damage handler.

Parameters:

- `p`: Prop.
- `damage`: Damage.
- `source`: Prop that caused it, or 0.
- `pos`: Hit position.
- `type`: Bullet or damage kind, or -1; 1 to 7 look up the body part hit.
- `hitType`: Hit type passed on.
- `hitDir`: Hit direction, or 0.
- `extra`: 0, or the address of a record read at offset 156.
- `flags`: Bit 2 damages even without the damageable flag and ignores the flashing protection.

Note: Quirk: one inline asm barrier after the health ratio keeps the original branch placement. The death sound count loops with goto, which the compiler does not strength reduce.

### propKill

```c
void propKill(Prop *p);
```

Kills a character prop.

Behavior:

- Clears the damage state and applies a large damage with flag 2. Other kinds are ignored.

Parameters:

- `p`: Prop.

### propInPropList

```c
int propInPropList(Prop *p);
```

Tells whether a pointer is a slot of the prop table.

Behavior:

- Compares it with each used slot.

Parameters:

- `p`: Pointer to test.

Returns: 1 if it is one, else 0.

### propNewPickupOnPadExtref

```c
Prop *propNewPickupOnPadExtref(int id, int type, int quantity, int flags, int extref, int param5, int param6, int param7, float height, float fparam1, float fparam2, float fparam3, float fparam4);
```

Pointer hazard: Neither the pad lookup nor a 0 from propNewPickup is checked.

Creates a pickup on the pad with an external reference.

Behavior:

- Creates it at the pad position and records the pad as both current and home pad.

Parameters:

- `id`: Prop id.
- `type`: Pickup type.
- `quantity`: Weapon number or count.
- `flags`: Team or ammunition type.
- `extref`: Pad reference number.
- `param5`: Ammunition type given.
- `param6`: Ammunition count given.
- `param7`: Nonzero for a temporary pickup.
- `height`: Health or armour amount.
- `fparam1`: Pitch.
- `fparam2`: Yaw.
- `fparam3`: Roll.
- `fparam4`: Height offset.

Returns: The pickup prop.

### pickupposPreload

```c
void pickupposPreload(void);
```

Queues the pickup marker texture for preloading.

Behavior:

- Passes its name to preloadAddTexName.

### pickupposRestart

```c
void pickupposRestart(void);
```

Pointer hazard: The texture lookup result is not checked.

Empties the pickup marker list.

Behavior:

- Zeroes the count and looks up the marker texture number.

### pickupposReset

```c
void pickupposReset(void);
```

Resets the pickup markers for a level.

Behavior:

- Calls pickupposRestart.

### pickupposAdd

```c
int pickupposAdd(float *pos);
```

Adds a ground marker quad under a pickup.

Behavior:

- Stores four corners 0.7 to each side and 0.1 above the point, with texture coordinates and colour.

Parameters:

- `pos`: Pickup position.

Returns: Index of the new marker, or 99 when the list of 100 is full.

### pickupposRef

```c
static __inline__ void pickupposRef(u32 next, int qwc);
```

Adds a DMA reference tag to the display list.

Behavior:

- Writes id 48, the address and the length at gfxtag, then steps gfxtag.

Parameters:

- `next`: Address of the referenced data.
- `qwc`: Length in quadwords.

### pickupposHead

```c
static __inline__ void pickupposHead(u32 *packet, u32 word);
```

Starts a one quadword VIF packet and adds its DMA reference tag.

Behavior:

- Writes the first word of the packet, then a tag of length 1 at gfxtag, then steps gfxtag.

Parameters:

- `packet`: Packet to start.
- `word`: First word of the packet.

### pickupposGfx

```c
void pickupposGfx(void);
```

Draws the pickup ground markers.

Behavior:

- Builds one DMA and VIF packet chain for every 16 markers, with depth and blend modes set and then restored.

### pickupGetExtraHeight

```c
static float pickupGetExtraHeight(int propNum, int pickupType);
```

Returns how far above its spawn point a pickup floats.

Behavior:

- Depends on the prop id, the pickup type and game mode 7. US 1.1 has no armour case.

Parameters:

- `propNum`: Prop id.
- `pickupType`: Pickup type.

Returns: Height to add.

### propNewPickup

```c
Prop *propNewPickup(int id, int type, float height, int quantity, int flags, float xArg, float y, float zArg, float pitch, float yaw, float roll, float yOffset, int a4, int a5, int temporary);
```

Original bug: When fewer than 3 slots are free the loop picks the same oldest pickup each pass, so only that one fades.

Creates a pickup prop, placed or temporary.

Behavior:

- Temporary ones use a pool of 20, deleting the oldest when full and fading the oldest when space runs low. Placed ones use the level pool. Fills the record and adds a ground marker where one applies.

Parameters:

- `id`: Prop id.
- `type`: Pickup type: 1 bag, 2 weapon, 4 health, 8 armour, 16 delivery, 32 ammunition.
- `height`: Health or armour amount.
- `quantity`: Weapon number or count.
- `flags`: Team or ammunition type.
- `xArg`: X position.
- `y`: Y position.
- `zArg`: Z position.
- `pitch`: Pitch.
- `yaw`: Yaw.
- `roll`: Roll, zeroed for marked pickups.
- `yOffset`: Height added to y.
- `a4`: Ammunition type given.
- `a5`: Ammunition count given.
- `temporary`: Nonzero takes a temporary slot.

Returns: The prop, or 0 when 120 placed pickups exist.

### pickupPropDelete

```c
void pickupPropDelete(Prop *p);
```

Deletes a pickup prop.

Behavior:

- Frees its temporary pool slot, then deletes the prop. 0 is ignored.

Parameters:

- `p`: Pickup prop, or 0.

### propNewCorpse

```c
Prop *propNewCorpse(Prop *old);
```

Creates a corpse that keeps the pose of a dead character.

Behavior:

- Creates a prop with the same id and position, copies pose, matrices and limb state, sets the corpse kind and takes one of 30 corpse records.

Parameters:

- `old`: Character prop.

Returns: The corpse, or 0 when no record is free.

Note: Quirk: copies prop fields through fixed byte offsets.

### propDeleteCorpse

```c
void propDeleteCorpse(Prop *p);
```

Deletes a corpse prop.

Behavior:

- Frees its corpse record, then deletes the prop. 0 is ignored.

Parameters:

- `p`: Corpse prop, or 0.

### propMakeVisible

```c
void propMakeVisible(Prop *p);
```

Shows a hidden pickup again.

Behavior:

- Sets the visible and second flag bits. A placed bag, weapon, health, armour or ammunition pickup also gets a spawn effect, outside US 1.1 only when a player can see the room.

Parameters:

- `p`: Pickup prop.

### animMtxTick

```c
void animMtxTick(void);
```

Builds the per viewport draw matrices of every prop.

Behavior:

- Characters and the first stage prop multiply their parts by each player view. Other unattached props build a model matrix from their mode first.

### propMovingPropInRange

```c
int propMovingPropInRange(const float origin[3], int room, float radius);
```

Tells whether a car or a living character is near a point and in sight of it.

Behavior:

- Checks slots from bgNumRooms upward and line tests each candidate within the radius.

Parameters:

- `origin`: Point to test from.
- `room`: Room of the point.
- `radius`: Search radius.

Returns: 1 if one is in range, else 0.

### allocateOverridePointers

```c
void allocateOverridePointers(Prop *p);
```

Pointer hazard: The pool is not bounds checked.

Gives a prop its vertex override pointer table.

Behavior:

- Takes two entries per model part from the level pool and clears them.

Parameters:

- `p`: Prop.

### nullOverridePointers

```c
void nullOverridePointers(Prop *p);
```

Clears the vertex override pointers of a prop.

Behavior:

- Zeroes all six pointers of two entries per model part.

Parameters:

- `p`: Prop.

### getOverrideChunk

```c
void *getOverrideChunk(Prop *p, int partIndex, int stream, int buffer, int *count);
```

Finds the override data of one vertex stream of a part.

Behavior:

- Reports the vertex count of the stream and returns the buffer asked for.

Parameters:

- `p`: Prop.
- `partIndex`: Part of the model.
- `stream`: 0 for positions, 1 for attributes.
- `buffer`: Buffer to return: 1, 2 or 4.
- `count`: Receives the vertex count. Nothing is done when it is null.

Returns: The buffer, or 0.

### allocateOverrideChunk

```c
void allocateOverrideChunk(Prop *p, int partIndex, int stream, int buffers);
```

Pointer hazard: The results of memdbAlloc are not checked.

Allocates the override buffers of one vertex stream of a part.

Behavior:

- Takes frame memory for each requested buffer, sized by the vertex count, and stores it in the override table.

Parameters:

- `p`: Prop.
- `partIndex`: Part of the model.
- `stream`: 0 for positions, 1 for attributes.
- `buffers`: Bits 1, 2 and 4 select the buffers.

### drumDamage

```c
void drumDamage(Prop *p, float damage, Prop *source, const float *position, int hitPart, const float *direction, const float *normal);
```

Damage handler of drums.

Behavior:

- Above an accumulated damage of 1, blows the drum up once with effects and a sound.

Parameters:

- `p`: Drum prop.
- `damage`: Not read.
- `source`: Prop that caused the damage.
- `position`: Not read.
- `hitPart`: Kind passed to the explosion.
- `direction`: Hit direction.
- `normal`: Hit normal.

### crateDamage

```c
void crateDamage(Prop *p, float damage, Prop *source, const float *position, int hitPart, const float *direction, const float *normal);
```

Damage handler of crates.

Behavior:

- Breaks the crate in two stages, above damage 1 and above 2; the second also removes its collision.

Parameters:

- `p`: Crate prop.
- `damage`: Not read.
- `source`: Prop that caused the damage.
- `position`: Not read.
- `hitPart`: Kind passed to the explosion.
- `direction`: Hit direction.
- `normal`: Hit normal.

### metalcrateDamage

```c
void metalcrateDamage(void);
```

Damage handler of metal crates.

Behavior:

- Does nothing.

### baseDamage

```c
void baseDamage(Prop *p, float damage, Prop *source, const float *position, int hitPart, const float *direction, const float *normal);
```

Damage handler of prop ids 201 and 202.

Behavior:

- Caps damage at 1, removing collision, advances the model one damage stage per threshold and plays the effects of that id.

Parameters:

- `p`: Target prop.
- `damage`: Not read.
- `source`: Prop that caused the damage.
- `position`: Not read.
- `hitPart`: Kind passed to the explosion.
- `direction`: Hit direction.
- `normal`: Hit normal.

Note: Quirk: the two game mode reads are pinned to a register to match the original code.

### autogunDamage

```c
void autogunDamage(Prop *p, float damage, Prop *source, const float *position, int hitPart, const float *direction, const float *normal);
```

Pointer hazard: The linked gun pointer is not checked.

Damage handler of the autogun.

Behavior:

- Above damage 1, explodes and removes collision and visibility of the base, setting the same bits on the gun record.

Parameters:

- `p`: Autogun prop.
- `damage`: Not read.
- `source`: Prop that caused the damage.
- `position`: Not read.
- `hitPart`: Kind passed to the explosion.
- `direction`: Hit direction.
- `normal`: Hit normal.

### deergunDamage

```c
void deergunDamage(Prop *p, float damage, Prop *source, const float *position, int hitPart, const float *direction, const float *normal);
```

Pointer hazard: The linked gun pointer is not checked.

Damage handler of the second mounted gun, id 423.

Behavior:

- Above damage 1, explodes and removes collision and visibility of the base, setting the same bits on the gun record.

Parameters:

- `p`: Gun prop.
- `damage`: Not read.
- `source`: Prop that caused the damage.
- `position`: Not read.
- `hitPart`: Kind passed to the explosion.
- `direction`: Hit direction.
- `normal`: Hit normal.

### controlActivate

```c
void controlActivate(Prop *p);
```

Use handler of the control panel.

Behavior:

- The first use sets the activated flag, plays a sound and changes the model state.

Parameters:

- `p`: Panel prop.

### explosionDamage

```c
void explosionDamage(int unused, float *pos, int hitPart, int hitType, int unused2, Prop *source, float time);
```

Damages the props around an explosion for one frame of its life.

Behavior:

- Sets off mines once, then in three timed pulses damages collidable props in the radius that have line of sight, less with distance. US 2.0 also requires the damageable bit.

Parameters:

- `unused`: Not read.
- `pos`: Centre of the explosion.
- `hitPart`: Weapon or explosion kind, sets the radius.
- `hitType`: Hit type passed on to propDamage.
- `unused2`: Not read.
- `source`: Prop that caused it.
- `time`: Seconds since the explosion started.

### propNumBallelsNotBlownUp

```c
int propNumBallelsNotBlownUp(void);
```

Counts the props of id 202 that are not yet destroyed.

Behavior:

- Counts slots with that id and less than 1 accumulated damage.

Returns: The count.

### propAllBallelsBlownUp

```c
int propAllBallelsBlownUp(void);
```

Tells whether every prop of id 202 is destroyed.

Behavior:

- Checks that propNumBallelsNotBlownUp is 0.

Returns: 1 if so, else 0.

---

## Related

- Uses: [challenge_layout](../../include/challenge_layout.md), [chr_layout](../../include/chr_layout.md), [include/game](../../include/game.md), [ob_layout](../../include/ob_layout.md), [player_layout](../../include/player_layout.md), [include/prop](../../include/prop.md), [prop_layout](../../include/prop_layout.md), [specialfx_layout](../../include/specialfx_layout.md)
- Used By: none
- Related Blobs: none
