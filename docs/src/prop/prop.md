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

Returns whether a control panel has been activated.

Returns: Nonzero once activated.

### propRestartWallMem

```c
void propRestartWallMem(void);
```

Marks every wall memory block as empty without freeing it.

### propResetWallMem

```c
void propResetWallMem(void);
```

Clears the wall memory chain and then empties it.

### propAllocWallMem

```c
void *propAllocWallMem(int size);
```

Allocates wall memory from the 4096 byte blocks.

Parameters:

- `size`: Bytes needed.

Returns: Pointer to the memory, or 0 when size exceeds a block.

### propGetOriginalWalls

```c
void propGetOriginalWalls(int propNum, PropWall ***walls, int **parts);
```

Returns the original wall list and part counts for a prop type.

Parameters:

- `propNum`: Prop type.
- `walls`: Receives the wall list.
- `parts`: Receives the wall part counts.

### propGetOriginalFloors

```c
void propGetOriginalFloors(int propNum, PropFloor ***floors, int **parts);
```

Returns the original floor list and part counts for a prop type.

Parameters:

- `propNum`: Prop type.
- `floors`: Receives the floor list.
- `parts`: Receives the floor part counts.

### propDump

```c
void propDump(const Prop *props, int count);
```

Debug scan over an array of props. Only classifies each prop type.

Parameters:

- `props`: First prop.
- `count`: Number of props.

Note: Quirk: an asm barrier keeps the type check as in the original.

### propRestart

```c
void propRestart(void);
```

Clears the prop counters and collision lists for a level restart.

### propReset

```c
void propReset(void);
```

Allocates the level prop tables and initializes wall and floor data when a level loads.

Note: Quirk: pins registers to match the original.

### propEnd

```c
void propEnd(void);
```

Releases the level prop tables unless the level is restarting.

### propGetName

```c
char *propGetName(int type);
```

Returns the name of a prop type.

Parameters:

- `type`: Prop type.

Returns: Name string.

### propSetOb

```c
void propSetOb(int type, void *ob);
```

Sets the object used by a prop type.

Parameters:

- `type`: Prop type.
- `ob`: Object pointer.

### propSetHandler

```c
void propSetHandler(Prop *p, int idx, void *fn, void *data);
```

Sets a handler slot on a prop.

Parameters:

- `p`: Prop.
- `idx`: Handler slot.
- `fn`: Handler function.
- `data`: Handler data.

### getPropType

```c
int getPropType(int type);
```

Returns the kind of a prop type from the table.

Parameters:

- `type`: Prop type.

Returns: Kind value.

### propAddPreLoad

```c
void propAddPreLoad(int type);
```

Queues the object of a prop type for preloading.

Parameters:

- `type`: Prop type.

### propGetAimProp

```c
Prop *propGetAimProp(void);
```

Finds the prop the player is aiming at using a small box test around each prop.

Returns: The aimed prop, or 0.

### propCalculateWalls

```c
void propCalculateWalls(Prop *p, int animated);
```

Builds the world space walls of a prop from its original walls.

Parameters:

- `p`: Prop.
- `animated`: Nonzero when the prop moves.

Note: Quirk: uses pinned registers.

### propCalculateFloors

```c
void propCalculateFloors(Prop *p, int animated);
```

Builds the world space floors of a prop from its original floors.

Parameters:

- `p`: Prop.
- `animated`: Nonzero when the prop moves.

Note: Quirk: line number sensitive, so keep this file's line numbers.

### propCalculateWallsFloorsOriginal

```c
void propCalculateWallsFloorsOriginal(int type, int id);
```

Computes the original wall and floor data and bounds of a prop model.

Parameters:

- `type`: Prop type.
- `id`: Prop id.

### propCalculateCentrePos

```c
void propCalculateCentrePos(Prop *p);
```

Computes the centre position of a prop from its model part bounds.

Parameters:

- `p`: Prop.

### propAllocateWallsFloors

```c
void propAllocateWallsFloors(Prop *p);
```

Allocates the wall and floor lists of a prop from its original bounds.

Parameters:

- `p`: Prop.

### propNeedsWallsFloorsCalculating

```c
int propNeedsWallsFloorsCalculating(int type);
```

Tells whether a prop type needs walls or floors calculated.

Parameters:

- `type`: Prop type.

Returns: Nonzero if flags 6 are set.

### propNeedsBoundsCalculating

```c
int propNeedsBoundsCalculating(int type);
```

Tells whether a prop type needs bounds calculated.

Parameters:

- `type`: Prop type.

Returns: Nonzero if flag 1 is set.

### propDoCollisionsCanNotPush

```c
int propDoCollisionsCanNotPush(int type);
```

Tells whether a prop type does collisions but cannot push.

Parameters:

- `type`: Prop type.

Returns: Nonzero if flag 0x10 is set.

### propDoCollisionsCanPush

```c
int propDoCollisionsCanPush(int type);
```

Tells whether a prop type does collisions and can push.

Parameters:

- `type`: Prop type.

Returns: Nonzero if flag 8 is set.

### propPutPropInCollisionList

```c
void propPutPropInCollisionList(Prop *p);
```

Adds a prop to the matching collision list, reusing a deleted slot when one exists.

Parameters:

- `p`: Prop.

### getfreehead

```c
PropHead *getfreehead(void);
```

Takes a free head slot from the head pool.

Returns: The head, or 0 if all 15 are used.

### freehead

```c
void freehead(PropHead *head);
```

Returns a head to the pool.

Parameters:

- `head`: Head to free.

### propNew

```c
Prop *propNew(int propId, float xArg, float yArg, float zArg, float yaw);
```

Creates a prop of a type at a position, reusing a deleted slot when possible.

Parameters:

- `propId`: Prop type.
- `xArg`: X position.
- `yArg`: Y position.
- `zArg`: Z position.
- `yaw`: Yaw angle.

Returns: The new prop.

Note: Quirk: pins registers.

### initDamagedProps

```c
void initDamagedProps(Prop *p);
```

Sets up damage handlers and gun links for a prop based on its object flags.

Parameters:

- `p`: Prop.

### getPropViewportDrawFlags

```c
int getPropViewportDrawFlags(void);
```

Builds the viewport draw mask for the current player count.

Returns: Mask with one bit per player.

### writePropKeyFile

```c
void writePropKeyFile(void);
```

Writes the prop key file for the editor into a large buffer, keeping a backup copy.

### propEditSave

```c
void propEditSave(void);
```

Saves the edited props of the current level to a file named from the level number.

### propGetNewExtref

```c
int propGetNewExtref(void);
```

Finds an unused external reference id.

Returns: One more than the highest used id, starting above 1000.

### propDelete

```c
void propDelete(Prop *p);
```

Deletes a prop, frees its object and head, and removes it from collision lists.

Parameters:

- `p`: Prop.

Note: Quirk: pins registers to keep store order.

### propRemovePropFromCollisionList

```c
void propRemovePropFromCollisionList(Prop *p);
```

Removes a prop from the push collision list and counts the freed slot.

Parameters:

- `p`: Prop.

### remoteGetPivoteOffset

```c
int remoteGetPivoteOffset(Prop *p);
```

Returns the pivot offset of a remote prop part.

Parameters:

- `p`: Remote prop.

Returns: Pointer to the offset, passed as an int.

### remoteGetPivotePos

```c
void remoteGetPivotePos(Prop *p, float *result);
```

Computes the world position of a remote pivot.

Parameters:

- `p`: Remote prop.
- `result`: Receives the position.

### remotePropNew

```c
Prop *remotePropNew(int id, float *positionArg, float yaw, float *originArg, int flagsArg, float range, float yawMinArg, float yawMax, float angle, float velocity, int ownerArg, int teamArg);
```

Creates a remote controlled prop such as a turret with its limits and owner.

Parameters:

- `id`: Prop type.
- `positionArg`: Position.
- `yaw`: Yaw angle.
- `originArg`: Origin.
- `flagsArg`: Flags.
- `range`: Range.
- `yawMinArg`: Minimum yaw.
- `yawMax`: Maximum yaw.
- `angle`: Angle.
- `velocity`: Velocity.
- `ownerArg`: Owner.
- `teamArg`: Team.

Returns: The new prop.

### doorNewInVolume

```c
Prop *doorNewInVolume(int id, int volumeId, int direction);
```

Creates a door placed and rotated from a level volume.

Parameters:

- `id`: Prop type.
- `volumeId`: Volume id.
- `direction`: Door direction.

Returns: The door prop.

### doorActivate

```c
void doorActivate(Prop *p);
```

Handler that flags a door as activated.

Parameters:

- `p`: Door prop.

### doorNew

```c
Prop *doorNew(int id, float x, float y, float z, int index);
```

Creates a door prop and sets its travel, origin and handler.

Parameters:

- `id`: Prop type.
- `x`: X position.
- `y`: Y position.
- `z`: Z position.
- `index`: Door direction.

Returns: The door prop.

### gunNew

```c
Prop *gunNew(int id, float x, float y, float z, float yaw);
```

Creates a gun prop.

Parameters:

- `id`: Prop type.
- `x`: X position.
- `y`: Y position.
- `z`: Z position.
- `yaw`: Yaw angle.

Returns: The new prop.

### propCalcRooms

```c
void propCalcRooms(Prop *p);
```

Finds the rooms a prop touches from its bounds.

Parameters:

- `p`: Prop.

### propSetRoom

```c
void propSetRoom(Prop *p);
```

Chooses the main room of a prop from its touched rooms.

Parameters:

- `p`: Prop.

### propUpdate

```c
void propUpdate(Prop *p);
```

Rebuilds the position and rotation of a prop and its walls and floors.

Parameters:

- `p`: Prop.

Note: Quirk: pins float registers.

### propUpdateRooms

```c
void propUpdateRooms(void);
```

Updates the room of every prop that is not attached.

### propChrCanPickupBag

```c
int propChrCanPickupBag(BagChr *chr, BagHolder *bag);
```

Tells whether a character can pick up a bag.

Parameters:

- `chr`: Character.
- `bag`: Bag prop.

Returns: 1 if allowed, else 0.

### lobsterPropTick

```c
void lobsterPropTick(Prop *p);
```

Animates a lobster prop claw and parts each frame.

Parameters:

- `p`: Lobster prop.

### pickupPropTick

```c
void pickupPropTick(Prop *p);
```

Runs one frame of a pickup prop, including fade out and respawn.

Parameters:

- `p`: Pickup prop.

### propDropBagOnDrop

```c
void propDropBagOnDrop(void *character, void *pad, Prop *p);
```

Drops a bag at a drop pad and handles securing it.

Parameters:

- `character`: Character dropping the bag.
- `pad`: Drop pad prop.
- `p`: Bag prop.

### bagSecuredMessage

```c
void bagSecuredMessage(BagChr *character);
```

Shows the bag secured message to the team.

Parameters:

- `character`: Character who secured the bag.

### headPropNew

```c
Prop *headPropNew(Prop *source, float *velocity);
```

Creates a flying head prop from a source prop.

Parameters:

- `source`: Source prop.
- `velocity`: Starting velocity.

Returns: The head prop.

### headPropTick

```c
void headPropTick(Prop *p);
```

Moves a head prop each frame with bounce and collision.

Parameters:

- `p`: Head prop.

### doorPropTick

```c
void doorPropTick(Prop *p);
```

Runs one frame of a door, moving it between open and closed.

Parameters:

- `p`: Door prop.

### doorLock

```c
void doorLock(int idx);
```

Locks a door.

Parameters:

- `idx`: Door index.

### doorUnlock

```c
void doorUnlock(int idx);
```

Unlocks a door.

Parameters:

- `idx`: Door index.

### doorOpen

```c
void doorOpen(int idx);
```

Opens a door.

Parameters:

- `idx`: Door index.

### doorClose

```c
void doorClose(int idx);
```

Closes a door.

Parameters:

- `idx`: Door index.

### remoteGetStandPos

```c
void remoteGetStandPos(Prop *p, float yaw, float *position);
```

Computes where a player stands to use a remote prop.

Parameters:

- `p`: Remote prop.
- `yaw`: Yaw angle.
- `position`: Receives the position.

### remoteGetStandAngle

```c
float remoteGetStandAngle(Prop *p, const float *position);
```

Computes the angle toward a remote prop from a position.

Parameters:

- `p`: Remote prop.
- `position`: Position.

Returns: The angle.

### remotePropTick

```c
void remotePropTick(Prop *p);
```

Runs one frame of a remote controlled prop.

Parameters:

- `p`: Remote prop.

### chrPropTick

```c
void chrPropTick(Prop *p);
```

Runs one frame of a character prop.

Parameters:

- `p`: Character prop.

Note: Quirk: reads fields through fixed byte offsets.

### chrPropTickAfter

```c
void chrPropTickAfter(Prop *p);
```

Runs the character prop work that follows the main tick, such as gun placement.

Parameters:

- `p`: Character prop.

### corpsePropTick

```c
void corpsePropTick(Prop *p);
```

Updates corpse flags each frame.

Parameters:

- `p`: Corpse prop.

### gunPropTick

```c
void gunPropTick(void);
```

Tick for gun props. Does nothing.

### droppingPickupPropTick

```c
void droppingPickupPropTick(Prop *p);
```

Runs one frame of a pickup that is being dropped.

Parameters:

- `p`: Pickup prop.

### propDrop

```c
void propDrop(Prop *p, PdChr *chrArg, int *thrown);
```

Drops a prop from a character and places it.

Parameters:

- `p`: Prop.
- `chrArg`: Character.
- `thrown`: Receives whether it was thrown.

### propUnattach

```c
void propUnattach(Prop *p);
```

Detaches a prop from its owner and resets its matrices.

Parameters:

- `p`: Prop.

### propTickBefore

```c
void propTickBefore(void);
```

Runs the pre tick for every prop each frame.

### propUpdateObjectLighting

```c
static __inline__ void propUpdateObjectLighting(Prop *p, int attached);
```

Updates the object lighting of a prop.

Parameters:

- `p`: Prop.
- `attached`: Nonzero if attached.

### propTickAfter

```c
void propTickAfter(void);
```

Runs the post tick for every prop each frame.

Note: Quirk: pins registers.

### propTickPlayer

```c
void propTickPlayer(void);
```

Handles player use of props, such as pressing the action button near a prop.

### propGfxRoomPreproc

```c
void propGfxRoomPreproc(void);
```

Builds the per room prop lists before drawing.

### propGfxRoom

```c
void propGfxRoom(int room, int renderPass);
```

Draws the props of a room.

Parameters:

- `room`: Room index.
- `renderPass`: Render pass.

### propAttachUpdate

```c
void propAttachUpdate(Prop *p);
```

Updates the matrices of an attached prop from its owner.

Parameters:

- `p`: Prop.

### propSetAttached

```c
void propSetAttached(Prop *p, Prop *parent, int param2, int param3);
```

Attaches a prop to a parent.

Parameters:

- `p`: Prop.
- `parent`: Parent prop.
- `param2`: Attach value.
- `param3`: Attach value.

### propSetMtxRoll

```c
void propSetMtxRoll(Prop *p, ObInstance *ob, const float pos[3], float roll, float yaw);
```

Sets the roll and position used for a prop matrix.

Parameters:

- `p`: Prop.
- `ob`: Object.
- `pos`: Position.
- `roll`: Roll.
- `yaw`: Yaw.

### propGetNext

```c
Prop *propGetNext(Prop *p, int type);
```

Finds the next prop of a type after a given prop, wrapping the list.

Parameters:

- `p`: Start prop or 0.
- `type`: Prop type.

Returns: The next prop, or 0.

### propGetNum

```c
Prop *propGetNum(int id);
```

Finds a prop by id.

Parameters:

- `id`: Prop id.

Returns: The prop, or 0.

### propLineTestRoom

```c
Prop *propLineTestRoom(int room, float *start, float *dir, int mode, float *outPos, float *outNormal, int mask, int flags);
```

Tests a line against the props in a room.

Parameters:

- `room`: Room.
- `start`: Start.
- `dir`: Direction.
- `mode`: Mode.
- `outPos`: Hit position.
- `outNormal`: Hit normal.
- `mask`: Mask.
- `flags`: Flags.

Returns: The prop hit, or 0.

### moveTestPropWalls

```c
float moveTestPropWalls(int param0, Prop *p, float *box, float *pos, float radius, float height, float *dir, float *normal, float *out);
```

Tests a moving circle against prop walls.

Parameters:

- `param0`: Test mode.
- `p`: Prop.
- `box`: Bounds.
- `pos`: Position.
- `radius`: Radius.
- `height`: Height.
- `dir`: Direction.
- `normal`: Hit normal.
- `out`: Output.

Returns: Fraction of the move allowed.

### propMoveTestRoom

```c
int propMoveTestRoom(int chrnum, int room, float *box, float *pos, float radius, float height, float *dir, float *outFrac, float *outNormal, float *outRadius, float *outRadiusNormal, int canPush);
```

Tests a character move against the props in a room.

Parameters:

- `chrnum`: Character number.
- `room`: Room.
- `box`: Bounds.
- `pos`: Position.
- `radius`: Radius.
- `height`: Height.
- `dir`: Move.
- `outFrac`: Fraction allowed.
- `outNormal`: Hit normal.
- `outRadius`: Hit radius.
- `outRadiusNormal`: Radius normal.
- `canPush`: Nonzero if pushing is allowed.

Returns: Id of the prop hit, or -1.

### propFindFloorHeightRoom

```c
float propFindFloorHeightRoom(int room, float *position, int *flags, void **floorProp);
```

Finds the highest prop floor under a position in a room.

Parameters:

- `room`: Room.
- `position`: Position.
- `flags`: Receives floor flags.
- `floorProp`: Receives the floor prop.

Returns: Floor height.

### propSwipeTest

```c
int propSwipeTest(Prop *p, float *pos, float *a, float *b, float *hitPos, float *hitNormal);
```

Tests a swipe segment against a prop.

Parameters:

- `p`: Prop.
- `pos`: Position.
- `a`: Swipe start.
- `b`: Swipe end.
- `hitPos`: Receives the hit position.
- `hitNormal`: Receives the hit normal.

Returns: Nonzero on a hit.

### propDamage

```c
void propDamage(Prop *p, float damage, Prop *source, const float *pos, int type, int hitType, const float *hitDir, int extra, int flags);
```

Applies damage to a prop and calls its damage handler.

Parameters:

- `p`: Prop.
- `damage`: Damage.
- `source`: Source prop.
- `pos`: Hit position.
- `type`: Damage type.
- `hitType`: Hit type.
- `hitDir`: Hit direction.
- `extra`: Extra value.
- `flags`: Flags.

### propKill

```c
void propKill(Prop *p);
```

No docblock yet.

### propInPropList

```c
int propInPropList(Prop *p);
```

No docblock yet.

### propNewPickupOnPadExtref

```c
Prop *propNewPickupOnPadExtref(int id, int type, int quantity, int flags, int extref, int param5, int param6, int param7, float height, float fparam1, float fparam2, float fparam3, float fparam4);
```

No docblock yet.

### pickupposPreload

```c
void pickupposPreload(void);
```

No docblock yet.

### pickupposRestart

```c
void pickupposRestart(void);
```

No docblock yet.

### pickupposReset

```c
void pickupposReset(void);
```

No docblock yet.

### pickupposAdd

```c
int pickupposAdd(float *pos);
```

No docblock yet.

### pickupposGfx

```c
void pickupposGfx(void);
```

No docblock yet.

### pickupGetExtraHeight

```c
static float pickupGetExtraHeight(int propNum, int pickupType);
```

No docblock yet.

### propNewPickup

```c
Prop *propNewPickup(int id, int type, float height, int quantity, int flags, float xArg, float y, float zArg, float pitch, float yaw, float roll, float yOffset, int a4, int a5, int temporary);
```

No docblock yet.

### pickupPropDelete

```c
void pickupPropDelete(Prop *p);
```

No docblock yet.

### propNewCorpse

```c
Prop *propNewCorpse(Prop *old);
```

No docblock yet.

### propDeleteCorpse

```c
void propDeleteCorpse(Prop *p);
```

No docblock yet.

### propMakeVisible

```c
void propMakeVisible(Prop *p);
```

No docblock yet.

### animMtxTick

```c
void animMtxTick(void);
```

No docblock yet.

### propMovingPropInRange

```c
int propMovingPropInRange(const float origin[3], int room, float radius);
```

No docblock yet.

### allocateOverridePointers

```c
void allocateOverridePointers(Prop *p);
```

No docblock yet.

### nullOverridePointers

```c
void nullOverridePointers(Prop *p);
```

No docblock yet.

### getOverrideChunk

```c
void *getOverrideChunk(Prop *p, int partIndex, int stream, int buffer, int *count);
```

No docblock yet.

### allocateOverrideChunk

```c
void allocateOverrideChunk(Prop *p, int partIndex, int stream, int buffers);
```

No docblock yet.

### drumDamage

```c
void drumDamage(Prop *p, float damage, Prop *source, const float *position, int hitPart, const float *direction, const float *normal);
```

No docblock yet.

### crateDamage

```c
void crateDamage(Prop *p, float damage, Prop *source, const float *position, int hitPart, const float *direction, const float *normal);
```

No docblock yet.

### metalcrateDamage

```c
void metalcrateDamage(void);
```

No docblock yet.

### baseDamage

```c
void baseDamage(Prop *p, float damage, Prop *source, const float *position, int hitPart, const float *direction, const float *normal);
```

No docblock yet.

### autogunDamage

```c
void autogunDamage(Prop *p, float damage, Prop *source, const float *position, int hitPart, const float *direction, const float *normal);
```

No docblock yet.

### deergunDamage

```c
void deergunDamage(Prop *p, float damage, Prop *source, const float *position, int hitPart, const float *direction, const float *normal);
```

No docblock yet.

### controlActivate

```c
void controlActivate(Prop *p);
```

No docblock yet.

### explosionDamage

```c
void explosionDamage(int unused, float *pos, int hitPart, int hitType, int unused2, Prop *source, float time);
```

No docblock yet.

### propNumBallelsNotBlownUp

```c
int propNumBallelsNotBlownUp(void);
```

No docblock yet.

### propAllBallelsBlownUp

```c
int propAllBallelsBlownUp(void);
```

No docblock yet.

---

## Related

- Uses: [include/game](../../include/game.md), [prop_layout](../../include/prop_layout.md)
- Used By: none
- Related Blobs: none
