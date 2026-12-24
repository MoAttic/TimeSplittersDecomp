#ifndef CAM_LAYOUT_H
#define CAM_LAYOUT_H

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
 * View of a level prop as the camera sees it: class, flag word and world position.
 * @behavior Returned by propGetNext or held by the player record. The camera does not own it. The chase camera clears
 * flag bit 0x20 on the player's own prop for the duration of its line test and then restores the word.
 */
typedef struct {
    /**
     * First two words are not accessed; the third word (type) is the prop class, where 8 marks a character; the fourth
     * word is not accessed.
     */
    int pad[2], type, reserved;
    /** Prop flag word. Bit 0x20 is cleared while the chase camera line test runs. */
    unsigned int flags;
    /** Not accessed through this type; keeps pos at offset 48. */
    char pad14[28];
    /** World position of the prop, used as the orbit and follow target. */
    CamVec pos;
} CamProp;

/**
 * View of the current player record holding the camera angles, projection settings, camera position and matrix
 * pointers.
 * @behavior camTick reads and writes it through currentplayer once per frame. It repoints the four matrix pointers to
 * the static buffer selected by the player index and the double-buffer flag mnum, so the matrices are not owned by the
 * record.
 */
typedef struct {
    /** Player number; indexes the per-player matrix buffers. */
    int index;
    /** Not accessed through this type. */
    char pad04[112];
    /** Player height; the debug and follow cameras aim at fractions of it above a prop. */
    float height;
    /** Not accessed through this type. */
    char pad78[12];
    /** Radius passed to moveFindRoom when the camera position is placed in a room. */
    float radius;
    /** Not accessed through this type. */
    char pad88[16];
    /**
     * eye is the eye position, up the up vector, look the point looked at, and dir the view direction that the chase
     * camera steps back along.
     */
    CamVec eye, up, look, dir;
    /** Not accessed through this type. */
    char padc8[52];
    /**
     * tanY and tanX are the tangents of the half field of view, vertical and horizontal, recomputed every tick; fov is
     * the vertical field of view in degrees.
     */
    float tanY, tanX, fov;
    /** Not accessed through this type. */
    char pad108[120];
    /**
     * The player's own prop; its collision flag is cleared during the chase line test and it is the orbit subject of
     * camera mode 9.
     */
    CamProp *prop;
    /** Not accessed through this type. */
    char pad184[408];
    /** Room the player is in; copied to cameraRoom by the first-person modes. */
    int room;
    /** Not accessed through this type. */
    char pad320[84];
    /** World position of the camera for this frame. */
    CamVec camera;
    /**
     * cameraRoom is the room holding the camera; previousRoom is the last value it had before this update (the chase
     * modes keep it only when non-zero).
     */
    int cameraRoom, previousRoom;
    /** Prop watched by the debug and follow cameras; cycled with propGetNext over class 8 props. May be null. */
    CamProp *target;
    /** Not accessed through this type. */
    char pad38c[852];
    /** Pointers to this frame's projection, view, view-projection (combined) and inverse view matrices. */
    float *projection, *view, *combined, *inverse;
} CamPlayer;

/**
 * View of the global screen window that exposes only its pixel width and height.
 * @behavior The window module creates and updates the underlying record; camTick only reads width and height to derive
 * the aspect ratio of the projection.
 */
typedef struct {
    /**
     * The first three words are not read here (left, right and centre of the window); width is the window width in
     * pixels.
     */
    int pad[3], width;
    /** Four words not read here (half width, top, bottom, vertical centre); height is the window height in pixels. */
    int reserved[4], height;
    /** Not accessed through this type; covers the remainder of the window record. */
    int rest[15];
} CamWindow;

extern CamWindow window;

#endif
