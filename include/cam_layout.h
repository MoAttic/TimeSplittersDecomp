#ifndef CAM_LAYOUT_H
#define CAM_LAYOUT_H

#include "credits_layout.h"
#include "player_layout.h"
#include "prop_layout.h"

/**
 * Three-component float vector for camera positions and directions.
 * @behavior Value type used by the camera update for eye, target, up and look vectors and for line-test results. It
 * owns nothing.
 */
typedef struct {
    /** The x, y and z components; y is the vertical axis. */
    float x, y, z;
} CamVec;

/**
 * The camera's view of a player record: identity, body and view vectors, camera position and the matrix pointers.
 * @behavior camTick reads and writes it through currentplayer once per frame. It repoints the four matrix pointers to
 * the static buffer selected by the player index and the double-buffer flag mnum, so the matrices are not owned by the
 * record. Members that neither the camera nor the debug menu use follow PlayerRecord, which covers the same memory.
 */
typedef struct {
    /** Player number; indexes the per-player matrix buffers. */
    int index;
    /** x1: Left edge of the player's view in pixels. y1: Top edge. x2: Right edge. y2: Bottom edge. */
    int x1, y1, x2, y2;
    /** Player state bits: 0x1 crouching, 0x2 aiming, 0x20 cleared on ground death. */
    int flags;
    /** Profile control settings; null on levels 101 to 105. */
    PscConfig *prefs;
    /** Button mapping in effect for this player. */
    PscControls controls;
    /** height: Standing height. minHeight: Lowest height. eyeDrop: Eye drop below the top of the body. */
    float height, minHeight, eyeDrop;
    /** Current eye height above the feet; the debug and follow cameras aim at fractions of it above a prop. */
    float eyeHeight;
    /** restEyeHeight: Eye height when standing. bob: Head bob. bobPhase: Head bob phase. */
    float restEyeHeight, bob, bobPhase;
    /** Collision radius, passed to moveFindRoom when the camera position is placed in a room. */
    float radius;
    /** Movement speed. */
    float speed;
    /** Feet position. */
    float feet[3];
    /**
     * eye is the eye position, up the up vector, look the point looked at, and dir the view direction that the chase
     * camera steps back along.
     */
    CamVec eye, up, look, dir;
    /** The last two of the four player direction vectors. */
    CamVec otherDir[2];
    /** Movement angle relative to the view. */
    float moveAngle;
    /** The first six axis vector words. */
    float axis[6];
    /** tanY and tanX are the tangents of the half field of view, vertical and horizontal, recomputed every tick. */
    float tanY, tanX;
    /** Vertical field of view in degrees. */
    float fov;
    /** The remaining three field of view angles. */
    float otherFov[3];
    /** View angles; turn[0] heading, turn[2] pitch. */
    float turn[3];
    /** roll: Fourth view angle word. frameStep: Frame step stored by the last player tick. */
    int roll, frameStep;
    /** Movement state: 0 normal, 2 airborne, 4 dead, 7 turning on the spot. */
    int moveState;
    /** drift: Three words cleared at restart. scale: Scale triple. delta: Four deltas. */
    float drift[3], scale[3], delta[4];
    /** Frame step of the tick before last. */
    int prevFrameStep;
    /** prevFeet: Previous feet position. prevEye: Previous eye position. */
    float prevFeet[3], prevEye[3];
    /** Heading and pitch of the previous tick. */
    float prevTurn[2];
    /** speed3d: Distance the feet moved over the last tick. speedFlat: The same distance ignoring height. */
    float speed3d, speedFlat;
    /**
     * The player's own prop; its collision flag is cleared during the chase line test and it is the orbit subject of
     * camera mode 9.
     */
    Prop *prop;
    /** The player's own sky prop, or null. */
    Prop *sky;
    /** Four words cleared at restart. */
    int restartState[4];
    /** Left hand then right hand. */
    PlayerHand hands[2];
    /** Cleared at restart. */
    int restartFlags;
    /** Room the player is in; copied to cameraRoom by the first-person modes. */
    int room;
    /** Nonzero while the player aims with the crosshair. */
    int aiming;
    /** Four smoothed look values. */
    float lookDelta[4];
    /** Auto aim records for 108 characters. */
    AaTarget *targets;
    /** Cleared on placement and at restart. */
    int respawnPending;
    /** Seven sway values; all zero except entry 5, which starts at 1. */
    float sway[7];
    /** Velocity while airborne; only x and z are used. */
    float velocity[3];
    /** Words between the velocity and the spin angle. */
    unsigned char pad364[12];
    /** Zeroed on respawn. */
    float spinAngle;
    /** World position of the camera for this frame. */
    CamVec camera;
    /**
     * cameraRoom is the room holding the camera; previousRoom is the last value it had before this update (the chase
     * modes keep it only when non-zero).
     */
    int cameraRoom, previousRoom;
    /** Prop watched by the debug and follow cameras; cycled with propGetNext over class 8 props. May be null. */
    Prop *target;
    /** Previous camera target. */
    Prop *prevTarget;
    /** Visible room numbers for this player, rebuilt by bgGetRoomsTick (RoomPlayer.rooms). */
    int rooms[212];
    /** Pointers to this frame's projection, view, view-projection (combined) and inverse view matrices. */
    float *projection, *view, *combined, *inverse;
} CamPlayer;

extern Window window;

#endif
