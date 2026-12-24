#ifndef PLAYER_LAYOUT_H
#define PLAYER_LAYOUT_H

#include "chr_layout.h"
#include "challenge_layout.h"
#include "hud_layout.h"
#include "lvsetup_layout.h"
#include "signon_layout.h"

/**
 * A player's complete button mapping as one copyable block.
 * @behavior Embedded in the profile settings (PscConfig) and in PlayerRecord. playerSetControls fills
 * the live copy from a preset or from the profile.
 */
typedef struct {
    /**
     * 19 words indexed by control number: 0 to 9 are button masks, 10 to 17 analog stick axis choices; the presets
     * leave word 18 untouched.
     */
    int values[19];
} PscControls;

/**
 * Control settings at the start of a player's profile settings block: preset number, option bits and custom mapping.
 * @behavior player prefs points at the block inside the sign on entry, or at the static demoplayer_prefs in a demo; the
 * block is larger than this view and is read further through int indices.
 */
typedef struct {
    /** 0 uses the custom mapping, 1 to 3 select a fixed layout; playerSetControls treats a missing block as 2. */
    unsigned short preset;
    /**
     * Option bits: 0x01 invert look, 0x02 aim mode, 0x04 crouch mode, 0x08 look ahead, 0x10 vibration, 0x60 vibration
     * mode, 0x80 auto aim.
     */
    unsigned short flags;
    /** Custom button mapping used when preset is 0. */
    PscControls controls;
} PscConfig;

/**
 * Auto aim result for one character as seen by one player.
 * @behavior Elements of a player's target buffer (108 entries, one per character), rewritten one pair at a time by
 * playerAutoAimTick.
 */
typedef struct {
    /** 1 when the line test to the aim point was clear. */
    int visible;
    /** Cosine of the angle between the view direction and the target; above 0.5 a line test is made. */
    float score;
    /** Distance to the aim point, despite the name. */
    float weight;
} AaTarget;

/**
 * State of one gun hand of a player.
 * @behavior Embedded twice in PlayerRecord, left hand first. playerClearGuns deletes the props with propDelete and
 * nulls the pointers; the player owns them while they are set.
 * @invariant The attached props of a hand are only deleted when that hand's gun prop is non null.
 */
typedef struct {
    /** state: Gun state. restartClear: Set to 0 at restart. restartNone: Set to -1 at restart. */
    int state, restartClear, restartNone;
    /** Gun prop, or null. */
    Prop *gun;
    /** Gun data between the gun prop and its attached props. */
    unsigned char pad10[124];
    /** First two are props attached to the gun, or null; all three are cleared at restart. */
    Prop *attached[3];
    /** Rest of the hand data. */
    unsigned char pad98[40];
} PlayerHand;

/**
 * The 1820-byte record of one local player.
 * @behavior players holds one per local player, allocated by playerReset with memAlloc and reinitialised in place by
 * playerRestart. prefs, prop, sky and targets are borrowed or allocated once by playerReset.
 * @invariant The size is 1820 bytes, enforced by the sizeCheck typedef.
 */
typedef struct {
    /** Player number; bit 0 and bit 1 choose the screen half or quarter. */
    int index;
    /** x1: Left edge in pixels. y1: Top edge. x2: Right edge. y2: Bottom edge. */
    int x1, y1, x2, y2;
    /** Player state bits: 0x1 crouching, 0x2 aiming, 0x20 cleared on ground death. */
    int flags;
    /** Profile control settings; null on levels 101 to 105. */
    PscConfig *prefs;
    /** Button mapping in effect for this player. */
    PscControls controls;
    /**
     * height: Standing height. minHeight: Lowest height. eyeDrop: Eye drop below the top of the body. eyeHeight:
     * Current eye height above the feet. restEyeHeight: Eye height when standing. bob: Head bob. bobPhase: Head bob
     * phase. radius: Collision radius. speed: Movement speed.
     */
    float height, minHeight, eyeDrop, eyeHeight, restEyeHeight, bob, bobPhase, radius, speed;
    /** feet: Feet position. eye: Eye position. up: Up vector. dir: Four direction vectors; dir[1] is the view. */
    float feet[3], eye[3], up[3], dir[4][3];
    /** Movement angle relative to the view. */
    float moveAngle;
    /**
     * axis: Axis vectors. fov: Field of view angles in degrees, 60 at start. turn: View angles; turn[0] heading,
     * turn[2] pitch.
     */
    float axis[8], fov[4], turn[3];
    /** Fourth view angle word, cleared on placement and at restart. */
    int roll;
    /** Frame step stored by the last player tick. */
    int frameStep;
    /** Movement state: 0 normal, 2 airborne, 4 dead, 7 turning on the spot. */
    int moveState;
    /** drift: Three words cleared at restart. scale: Scale triple. delta: Four deltas. */
    float drift[3], scale[3], delta[4];
    /** Frame step of the tick before last. */
    int prevFrameStep;
    /** prevFeet: Previous feet position. prevEye: Previous eye position. */
    float prevFeet[3], prevEye[3];
    /** Previous view angles. */
    unsigned char pad170[16];
    /** prop: Player prop made by chrNew. sky: The player's own sky prop, or null. */
    Prop *prop, *sky;
    /** Four words cleared at restart. */
    int state392[4];
    /** Left hand then right hand. */
    PlayerHand hands[2];
    /** Cleared at restart. */
    int restartFlags;
    /** Room number found by moving through portals. */
    int room;
    /** Word after the room; not written field by field. */
    int pad320;
    /** Four smoothed look values. */
    float lookDelta[4];
    /** Auto aim records for 108 characters. */
    AaTarget *targets;
    /** Cleared on placement and at restart. */
    int respawnPending;
    /** Seven sway values; all zero except entry 5, which starts at 1. */
    float sway[7];
    /** Words between the sway values and the spin angle. */
    unsigned char pad358[24];
    /** Zeroed on respawn. */
    float spinAngle;
    /** Camera position. */
    float camera[3];
    /**
     * camRoom: Camera room. prevCamRoom: Previous camera room. camProp: Camera target prop. prevCamProp: Previous
     * camera target.
     */
    int camRoom, prevCamRoom, camProp, prevCamProp;
    /** Player data not set field by field at restart. */
    unsigned char pad390[848];
    /** Cleared at restart. */
    float rotation[3];
    /** Word before the vibration values. */
    int pad6ec;
    /** vibration[0] and vibration[1] are the controller vibration values; all four are cleared at restart. */
    float vibration[4];
    /**
     * Death camera state: frames since the last scan; during a scan on builds other than US 1.1 the scan step from 0 to
     * 7.
     */
    int deathTimer;
#ifdef VERSION_US_1_1
    /**
     * deathGoal: (US 1.1) direction the camera turns toward. deathDir: Current camera direction, eased toward the
     * followed prop.
     */
    float deathGoal[3], deathDir[3];
#else
    /** Current death camera direction, eased toward the followed prop. */
    float deathDir[3];
    /** (not US 1.1) nonzero while a scan spread over eight frames is running; cleared on placement. */
    int scanning;
    /** (not US 1.1) best candidate prop found so far by the scan; cleared on placement. */
    Prop *scanBest;
    /** (not US 1.1) best cosine found so far; placement and each scan start reset it to the minimum view value. */
    float scanDot;
#endif
} PlayerRecord;

typedef char sizeCheck[sizeof(PlayerRecord)==1820 ? 1 : -1];

/** Player record names used by the player module interface. */
typedef PlayerRecord PscPlayer, PlayerDie, AaPlayer;

/** Character record names used by the player module interface. */
typedef CnChr AaChr;

/** Prop name used by the death functions. */
typedef Prop PlayerDieProp;

/** Sign on profile entry; prefs.values[20] holds the chosen character model number. */
typedef Signon PlayerSignon;

/** Level pad as a player start. */
typedef LevelPad StartPad;

/** Character definition as respawn and restart read it. */
typedef ChrDef PrChrDef;

/** HUD entry; hdr is the message, painTimer the damage flash and flashTimer the message time left. */
typedef HudParms PlayerHud;

/**
 * Start of a player record: player number and screen rectangle.
 * @behavior playerSetWindow fills the rectangle for split screen from the number of local players; playerMessage uses
 * only the number.
 */
typedef struct {
    /** Player number; bit 0 and bit 1 choose the screen half or quarter. */
    int index;
    /** Left edge in pixels. */
    int x1;
    /** Top edge in pixels. */
    int y1;
    /** Right edge in pixels. */
    int x2;
    /** Bottom edge in pixels. */
    int y2;
} PlayerWin;

/**
 * Byte level view of the match setup used to assign characters and teams at restart.
 * @behavior Cast from curgameparms; read only.
 */
typedef struct {
    /**
     * Leading bytes; the group also holds chr (character for challenges at byte 21) and teams (team per player at byte
     * 35).
     */
    unsigned char header[21], chr[14], teams[4], more[33];
    /**
     * Game type that selects how teams are assigned; declared with difficulty and the match flags (0x1 teams, 0x20
     * challenge, 0x2000 demo).
     */
    int mode, field, flags;
} RestartParms;

#endif
