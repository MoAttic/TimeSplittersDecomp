#ifndef CARTRIDGE_LAYOUT_H
#define CARTRIDGE_LAYOUT_H

/**
 * Partial view of a world prop as the shell casing code uses it: room, draw flags, model, position, velocity and
 * rotation.
 * @behavior A casing's prop is created by propNew in addCartridge and released with propDelete by cartridgesEnd, by the
 * ring overflow path and by age expiry in cartridgesTick. The same view is laid over the shooter's prop (position and
 * rotation) and over the first person view model prop (rotation).
 * @hazard The struct is shorter than the real prop. addCartridge also writes 1 to the word at byte 0x8c, and both spawn
 * paths read three floats at byte 0x70 of the owner prop as its previous position. Only pointers from the prop system
 * MUST be used as this type.
 */
typedef struct {
    /**
     * pad: Not accessed through this view; keeps room at byte 0x0c. room: Room number of the prop. A spawned casing
     * copies the current player's room, and cartridgesTick clears flag bit 0 when this is 0.
     */
    int pad[3], room;
    /**
     * Draw flags. Zero marks a casing not yet activated; the first tick then copies the Cartridge flags into it with
     * bit 30 (0x40000000) set.
     */
    unsigned int flags;
    /** Not accessed through this view; keeps ob at byte 0x20. */
    int pad14[3];
    /** Object instance of the prop, seen through its model and matrix pointers. */
    /**
     * The first two words of a casing prop's object instance: its model and the matrix array used to draw it.
     * @behavior Owned by the prop's object instance. cartridgesTick starts an animation on it at activation and
     * rewrites its first matrix every tick.
     */
    struct {
        /** Not read or written through this view; the whole ob pointer is passed to obInstSetAnim instead. */
        void *model;
        /**
         * 4x4 float matrix of the instance. Overwritten with the casing's tumble rotation times its base orientation,
         * with the translation words 12 to 14 cleared.
         */
        float *matrix;
    } *ob;
    /** Not accessed through this view; keeps pos at byte 0x30. */
    int pad24[3];
    /**
     * pos: World position. Advanced by vel times updateframesf each tick. vel: Velocity in world units per frame.
     * Gravity and damping are applied to it by cartridgesTick. rx: Rotation about X in degrees. Converted to radians
     * for matrixRotZXY. ry: Rotation about Y in degrees. Read from the source prop when a casing is spawned. pad50: Not
     * accessed through this view; keeps rz at byte 0x58. rz: Rotation about Z in degrees.
     */
    float pos[3], vel[3], rx, ry, pad50[2], rz;
} CartridgeProp;

/**
 * One ejected shell casing in flight, with the state needed to tumble it, bounce it on a floor and expire it.
 * @behavior Lives in a slot of CartridgeGroup.items. addCartridge fills the slot and creates its prop; the slot is
 * released once age reaches 100 frames, when the ring is full or when the level ends.
 * @invariant prop is non-null for each slot inside the live range of the ring.
 */
typedef struct {
    /**
     * Base orientation of the casing, built at spawn from the source rotation and the view matrix with translation
     * zeroed.
     */
    float matrix[16];
    /** Owned world prop of the casing, deleted with propDelete. Null in a free slot. */
    CartridgeProp *prop;
    /**
     * Tumble rate in degrees per frame. Components 0 and 2 drive rx and rz of the prop and are reset from velocity
     * times 1000 on each bounce; component 1 is set to 0 and not used in motion.
     */
    float spin[3];
    /** Frames since spawn, advanced by updateframesi. */
    int age;
    /** Height at which the casing bounces, taken from the shooter's Y position at spawn. */
    float floor;
    /**
     * flags: Prop flags applied at activation. Bit 0 is set, and bits 24 to 27 select the viewports of the four players
     * that draw the casing. pad: Not read or written; rounds the record size.
     */
    int flags, pad;
} Cartridge;

/**
 * Fixed ring buffer of ten shell casings shared by all shooters.
 * @behavior The only instance is cartridge_groups, cleared by cartridgesRestart. addCartridge appends at (next + num)
 * modulo 10 and drops the oldest entry when full; cartridgesTick expires entries from the front.
 * @invariant num is between 0 and 10 and next is between 0 and 9.
 * @hazard cartridgesRestart clears the ring without deleting props; cartridgesEnd MUST run first if the props are still
 * live.
 */
typedef struct {
    /** Casing slots. */
    Cartridge items[10];
    /** Index of the oldest live casing. */
    int next;
    /** Number of live casings. */
    int num;
    /** Not read or written; cleared with the rest of the ring. */
    int pad[2];
} CartridgeGroup;

/**
 * A matrix word readable as a float or as a pointer.
 * @behavior Used by cartridgesTick to zero the translation words of the casing's draw matrix, only through the float
 * member.
 */
typedef union {
    /** The word as a float. Set to 0 for matrix elements 12 to 14. */
    float f;
    /** The word as a pointer. Not used by any code. */
    void *p;
} MatrixValue;

/**
 * Integer overlay used to zero a casing's velocity and spin words when it comes to rest.
 * @behavior cartridgesTick casts the float arrays vel and spin to this type and stores Stopped, which writes the bit
 * pattern of 0.0f.
 */
typedef enum {
    /** Value 0, stored into each velocity and spin component when the bounce speed drops below 0.01. */
    Stopped = 0,
    /** Value 1. Not used by any code. */
    Moving = 1
} Motion;

/**
 * Hand data of a shooting character as addCartridge reads it: a type code and the two barrel points.
 * @behavior View over gun module hand data, passed by the caller (gun.c passes it as HandCaseRec). Not owned by the
 * casing code. The points are used when the shooter is remote; the type is checked on the local path.
 */
typedef struct {
    /** Type code of the hand. The value 23 lowers the sideways ejection scatter by 0.03 for a local shooter. */
    int type;
    /** Not accessed through this view; keeps a at byte 0x54. */
    int pad[20];
    /**
     * a: Barrel start point. A remote shooter's casing spawns here. b: Barrel end point. b minus a, times
     * CaseGun.scale, gives the initial velocity.
     */
    float a[3], b[3];
} CaseHand;

/**
 * First person view data of the firing gun: the view model prop and the two barrel points.
 * @behavior View over the gun module's firing state (gun.c passes CaseFireState). Used by addCartridge only for a local
 * shooter.
 */
typedef struct {
    /** Not accessed through this view. */
    int pad[3];
    /** View model prop; its rx, ry and rz orient the casing. */
    CartridgeProp *model;
    /** Not accessed through this view. */
    int more[3];
    /**
     * a: Barrel start point, where a local casing spawns. b: Barrel end point. b minus a, times CaseGun.scale, gives
     * the initial velocity.
     */
    float a[3], b[3];
} CaseModelState;

/**
 * Per-gun casing ejection parameters.
 * @behavior View over gun module data (gun.c passes GunCaseRec), read by addCartridge and not modified.
 */
typedef struct {
    /** Not accessed through this view; keeps spread at byte 0x144. */
    int pad[81];
    /**
     * spread: Ejection velocity vector in the casing's local frame. It is rotated by the casing matrix, then each
     * component is randomised by up to plus or minus its rotated value. scale: Factor applied to the barrel vector to
     * form the forward part of the initial velocity.
     */
    float spread[3], scale;
} CaseGun;

/**
 * View of the shooting character used to find the prop that owns the gun.
 * @behavior Passed to addCartridge as the shooter (gun.c passes a GunChr). The casing inherits this prop's frame
 * movement and takes its Y position as the floor height.
 */
typedef struct {
    /** Not accessed through this view; keeps prop at byte 0xbcc. */
    int pad[755];
    /** Borrowed pointer to the shooter's world prop. Its position, previous position and rotation are read. */
    CartridgeProp *prop;
} CaseChr;

/**
 * View of the current player record that exposes the player's world prop to the casing code.
 * @behavior The type of the currentplayer global as declared by cartridge.h. The player record is owned by the game;
 * this module only reads it, including a matrix pointer at byte 0x6ec through a raw cast.
 */
typedef struct {
    /** Not accessed by name; keeps prop at byte 0x180. */
    int pad[96];
    /** Borrowed pointer to the player's prop, whose room is given to each casing. */
    CartridgeProp *prop;
} CartridgePlayer;

#endif
