#ifndef PLAYER_LAYOUT_H
#define PLAYER_LAYOUT_H

/**
 * View of the active challenge definition exposing the character, start pad and start gun it forces on players.
 * @behavior Returned by challengeGetSetup and owned by the challenge tables; the player code only reads it when match
 * flag 0x20 is set.
 */
typedef struct {
    /**
     * Definition fields ahead of the character list, including the texts used by menus; not accessed through this type.
     */
    unsigned char pad0[48];
    /** Character model list of the challenge; entry 0 is preloaded for each local player. */
    int *chrs;
    /** External pad number where the player starts; a negative value or an unknown number picks a random spawn. */
    int padextref;
    /** Gun combo number given at spawn; only 1 to 32 have an effect. */
    int startgun;
} PlayerChallengeSetup;

/**
 * View of a character record exposing the selected gun combo and the owned combo slots set at spawn.
 * @behavior Reached from the player's prop. playerSetStartGun marks the start combo as owned, selects it and fills its
 * ammunition.
 */
typedef struct {
    /** Character fields ahead of the selected combo. */
    unsigned char pad0[260];
    /** Selected gun combo number; 0 means none. */
    int combo;
    /** Character fields between the selection and the owned slots, including ammunition clips. */
    unsigned char pad108[224];
    /** Owned flag per gun combo number, 1 when the player carries it. */
    int combos[33];
} PlayerStartGunChr;

/**
 * Player prop seen by the start gun code, which only needs its character record.
 * @behavior Borrowed through the player record while a spawn is being set up.
 */
typedef struct {
    /** Prop fields ahead of the character pointer. */
    unsigned char pad0[352];
    /** Character record that receives the start gun. */
    PlayerStartGunChr *chr;
} PlayerStartGunProp;

/**
 * Player record view through which playerSetStartGun finds the player's prop.
 * @behavior Cast from the player pointer at the end of playerSetStartPos.
 */
typedef struct {
    /** Player fields ahead of the prop pointer. */
    unsigned char pad0[384];
    /** The player's prop; MUST be non null when a start gun is given. */
    PlayerStartGunProp *prop;
} PlayerStartGun;

/**
 * View of one sign on profile entry in signonarray, used to read the player's chosen character.
 * @behavior Entries belong to the sign on module. The player code reads them at preload and restart, and stores a
 * pointer to the entry in the character record.
 * @invariant The size is 2936 bytes, the signonarray stride.
 */
typedef struct {
    /** Name and the leading profile settings; not accessed through this type. */
    unsigned char pad0[116];
    /** Chosen character model number (profile word 21 at byte 116). */
    int chr;
    /** Remainder of the profile entry. */
    unsigned char pad78[2936 - 120];
} PlayerSignon;

/**
 * View of a character record with the pad it stands nearest and its spawn effect, as used when a player is placed.
 * @behavior Reached from the player's prop. playerSetStartPos updates the pad, frees any previous spawn effect and
 * creates a new one outside story mode.
 */
typedef struct {
    /**
     * Character words; word 170 (padnum) receives the closest pad to the new position and the rest is not accessed
     * through this type.
     */
    int pad[170], padnum, pad2[958];
    /** Spawn effect handle from specialfxNewSpawn, or null; freed with specialfxFreeSpawn before being replaced. */
    void *fx;
} StartChr;

/**
 * View of a player prop with the position, heading and previous position that placement resets.
 * @behavior playerSetStartPos copies the player's new position and heading into it so the prop does not interpolate
 * from the old place.
 */
typedef struct {
    /** Prop words ahead of the position. */
    int pad[12];
    /**
     * World position; the declaration group also holds angle (heading in degrees at byte 76) and prev (previous
     * position at byte 112).
     */
    float pos[3], pad2[4], angle, pad3[8], prev[3];
    /** Prop words between the previous position and the character pointer. */
    int pad4[57];
    /** Character record of the player. */
    StartChr *chr;
} StartProp;

/**
 * View of a player record with everything playerSetStartPos resets when a player is put on a start pad.
 * @behavior Overlays one 1820 byte entry of players. Position, view angles, room tracking and camera are all
 * reinitialised; the record itself is owned by the player module.
 * @note Several names differ from their meaning: radius holds the body height, height the current eye height and limit
 * the collision radius.
 * @hazard On builds other than US 1.1 the words from byte 1792 hold the hit effect values here but the death camera
 * state in ViewPlayer.
 */
typedef struct {
    /** Player number; players numbered below numpads use a pad, others are lined up by number at the origin. */
    int index, pad[25];
    /**
     * Body height passed to the room search; the group also holds height (eye height above the feet), limit (collision
     * radius), pos and eye.
     */
    float radius, pad2[2], height, pad3[3], limit, pad4, pos[3], eye[3];
    /** Player words ahead of the view angles; the group also holds angle (heading in degrees) and pitch. */
    float pad5[28], angle, pad6, pitch;
    /** Third view angle, cleared on placement. */
    int roll;
    /**
     * Player words; the group also holds prev and prevEye, the previous feet and eye positions, set equal to the new
     * ones.
     */
    float pad7[13], prev[3], prevEye[3], pad8[4];
    /** The player's prop. */
    StartProp *prop;
    /** Player words; the group also holds room, the room found by moving through portals, and respawnPending. */
    int pad9[102], room, pad10[6], respawnPending, pad11[14];
    /** Camera position, set to the eye position. */
    float camera[3];
    /** Camera room; the group also holds the previous room, the camera target prop and hit effect fields. */
    int room2, room3, camRoomPrev, pad12[221], hitFlash, pad13[3], hitTimer, hitAngle;
    /** Reset to the death camera's minimum view dot on builds other than US 1.1. */
    float minimum;
} StartPlayer;

/**
 * A player's complete button mapping as one copyable block.
 * @behavior Embedded in the profile settings (PscConfig) and in the player record (PscPlayer). playerSetControls fills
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
 * Player record view holding the profile settings pointer and the live button mapping.
 * @behavior playerSetControls reads cfg and writes controls. The pointed settings are borrowed from the sign on module.
 */
typedef struct {
    /** Player fields ahead of the settings pointer. */
    unsigned char pad0[24];
    /** Profile control settings, or null to use preset 2. */
    PscConfig *cfg;
    /** Mapping in effect for this player. */
    PscControls controls;
} PscPlayer;

/**
 * View of a player record used when allocating the players and after forcibly repositioning them.
 * @behavior playerReset allocates a 1296 byte buffer per player through it; playerDirtyPosReset places every player
 * again and resets the movement frame steps.
 * @invariant The size is 1820 bytes, the players stride.
 */
typedef struct {
    /** Player fields ahead of byte 292. */
    unsigned char pad0[292];
    /** Despite the name, the frame step stored by the last player tick; set to 1 after a forced reposition. */
    int spawned;
    /** Player fields between the two frame steps. */
    unsigned char pad128[340 - 296];
    /** Despite the name, the frame step of the tick before last; set to 1 together with spawned. */
    int startPlaced;
    /** Player fields ahead of the buffer pointer. */
    unsigned char pad158[820 - 344];
    /** Buffer from memAlloc holding the 108 auto aim target records (RestartPlayer targets). */
    void *scratch;
    /** Remainder of the player record. */
    unsigned char pad338[1820 - 824];
} PlayerPos;

/**
 * Full layout of a player record as playerRestart initialises it for a level start.
 * @behavior players holds one per local player, allocated by playerReset with memAlloc and reinitialised in place by
 * playerRestart. prefs, prop and sky are borrowed pointers; targets was allocated once by playerReset.
 * @invariant The size is 1820 bytes, enforced by the sizeCheck typedef.
 * @note Most fields are declared in comma groups; each F line covers its whole group. Other views of the same record
 * use different names for the same bytes.
 */
typedef struct {
    /** Player number. */
    int index;
    /**
     * Screen rectangle (bytes 4 to 19, see PlayerWin) and the player state bits at byte 20: 0x1 crouching, 0x2 aiming.
     */
    unsigned char pad4[20];
    /** Profile control settings; null on levels 101 to 105. */
    PscConfig *prefs;
    /** Live button mapping (PscControls) at byte 28. */
    unsigned char pad28[76];
    /**
     * Body and movement sizes from the character definition: standing height, minimum, eye drop, eye height, rest
     * height, bob, bob phase, collision radius and speed.
     */
    float height, minimum, eye, offset, rest, bob, phase, radius, speed;
    /**
     * Feet position, followed by the eye position, the up vector and four direction vectors (dir[1] is the view
     * direction).
     */
    float origin[3], pos[3], up[3], dir[4][3];
    /**
     * One unnamed word, then axis vectors, four field of view angles in degrees (start 60) and the view angles (turn[0]
     * heading, turn[2] pitch).
     */
    float pad224, axis[8], fov[4], turn[4];
    /** Despite the name, the frame step stored by the last player tick. */
    int mode;
    /** drift[0] is the movement state (0 normal, 2 airborne, 4 dead); then a scale triple and four deltas. */
    float drift[4], scale[3], delta[4];
    /** Despite the name, the frame step of the tick before last. */
    int state;
    /** Previous feet and eye positions. */
    float motion[6];
    /** Previous view angles. */
    unsigned char pad368[16];
    /** Player prop made by chrNew; sky is the player's own sky prop or null. */
    struct RestartProp *prop, *sky;
    /**
     * Cleared group of eight words; right[0] (byte 408) is the first hand's gun state, right[2] is set to -1 and
     * right[3] is that hand's gun prop.
     */
    int state392[4], right[4];
    /** First hand gun fields between the gun prop and its attached props. */
    unsigned char pad424[124];
    /**
     * Despite the name, the first two words are the first hand's attached props (PlayerClear leftsub1 and leftsub2);
     * all three are cleared.
     */
    int clips[3];
    /** Gun fields between the two hands. */
    unsigned char pad560[40];
    /** Second hand block: left[0] gun state, left[2] set to -1, left[3] gun prop. */
    int left[4];
    /** Second hand gun fields between the gun prop and its attached props. */
    unsigned char pad616[124];
    /** Second hand attached props and one further word, all cleared. */
    int clips2[3];
    /** Gun fields after the second hand. */
    unsigned char pad752[40];
    /** Cleared at restart; followed by the current room and one unused word. */
    int flags, room, reserved800;
    /** Four smoothed look values, cleared. */
    float view[4];
    /** Auto aim records for 108 characters; restart clears each visible word. */
    int (*targets)[3];
    /** Cleared at restart. */
    int moving;
    /** Seven sway values; all zero except entry 5, which starts at 1. */
    float sway[7];
    /** Further motion values, including the angle at byte 880 that respawn clears. */
    unsigned char pad856[28];
    /** Camera position, initialised from pos. */
    float previous[3];
    /** Camera room and previous camera room (both the player's room), camera target prop and previous target. */
    int roomA, roomB, cam, camPrev;
    /** Player data not set field by field at restart. */
    unsigned char pad912[848];
    /** Cleared at restart. */
    float rotation[3];
    /** Not read or written through this type. */
    int reserved1772;
    /** tilt[0] and tilt[1] are the controller vibration values set by damage and landings; all four are cleared. */
    float tilt[4];
    /** Trailing words used by the death camera and hit effects. */
    unsigned char tail[28];
} RestartPlayer;

/**
 * View of a prop as created for a player at restart: ids, flags, model instance, position and links to character and
 * player.
 * @behavior Returned by chrNew and propNew and owned by the prop system. playerRestart sets the back link to the player
 * and, in team games, creates a marker prop above it.
 */
typedef struct RestartProp {
    /**
     * Leading prop words; the group also holds id at byte 12, set to 1 for player props and to the player index plus
     * 205 for sky props.
     */
    int pad[3], id;
    /** Prop flag bits; bits 24 to 27 are one per player view, and 0x40000000 is set on sky and marker props. */
    unsigned int flags;
    /** Prop words ahead of the model instance. */
    int pad20[3];
    /** Model instance, given the start animation. */
    void *ob;
    /** Prop words ahead of the position. */
    int pad36[3];
    /** World position. */
    float pos[3];
    /** Prop words ahead of the character pointer. */
    int pad60[73];
    /** Character record of a player prop. */
    int *chr;
    /** Back pointer to the owning player record. */
    RestartPlayer *player;
    /** Prop words ahead of the scale. */
    int pad360[40];
    /** Model scale, set to 1. */
    float scale;
    /** Prop words ahead of the marker. */
    int pad524[3];
    /** Team marker prop (model 427 to 430) shown for this player in team games. */
    struct RestartProp *marker;
} RestartProp;

/**
 * View of a character definition exposing the body sizes and speed copied to a player at restart.
 * @behavior Elements of the static chrs table indexed by character model number; read only.
 */
typedef struct {
#ifdef VERSION_US_1_1
    /**
     * Definition words ahead of the sizes (6 words on US 1.1, 5 otherwise); the group after it holds height, minimum,
     * eye, radius and speed.
     */
    int pad[6];
#else
    /**
     * Definition words ahead of the sizes (6 words on US 1.1, 5 otherwise); the group after it holds height, minimum,
     * eye, radius and speed.
     */
    int pad[5];
#endif
    /** Standing height; declared with minimum (lowest height), eye (eye drop below the top), radius and speed. */
    float height, minimum, eye, radius, speed;
    /** Trailing definition word, not accessed; it sets the element stride. */
    int pad40;
} RestartDef;

/**
 * View of a character record with the selected combo and the loaded ammunition of both hands, cleared when a player's
 * guns are removed.
 * @behavior Reached from the player's prop by playerClearGuns.
 */
typedef struct {
    /** Character fields ahead of the selected combo. */
    unsigned char pad0[260];
    /** Selected gun combo number, set to 0. */
    int combo;
    /** Character fields ahead of the first clip array. */
    unsigned char pad108[8];
    /** Loaded ammunition words of the left hand, zeroed. */
    int leftclip[15];
    /** Character fields between the clip arrays. */
    unsigned char pad140[48];
    /** Loaded ammunition words of the right hand, zeroed. */
    int rightclip[15];
} PlayerClearChr;

/**
 * Player prop seen by playerClearGuns, used to reach the character record.
 * @behavior Borrowed through the player record.
 */
typedef struct {
    /** Prop fields ahead of the character pointer. */
    unsigned char pad0[352];
    /** Character record whose combo and clips are cleared. */
    PlayerClearChr *chr;
} PlayerClearProp;

/**
 * View of a player record with the gun props and gun state of both hands.
 * @behavior playerClearGuns deletes every non null prop with propDelete and nulls the pointer; the player owns these
 * gun props while they are set.
 * @invariant The attached props of a hand are only deleted when that hand's gun prop is non null.
 */
typedef struct {
    /** Player fields ahead of the player prop. */
    unsigned char pad0[384];
    /** The player's prop. */
    PlayerClearProp *prop;
    /** Player fields ahead of the left hand block. */
    unsigned char pad184[20];
    /** Left hand gun state, set to 0. */
    int leftstate;
    /** Left hand fields ahead of the gun prop. */
    unsigned char pad19c[8];
    /** Left gun prop, or null. */
    void *leftgun;
    /** Left hand fields ahead of the attached props. */
    unsigned char pad1a8[124];
    /** First prop attached to the left gun, or null. */
    void *leftsub1;
    /** Second prop attached to the left gun, or null. */
    void *leftsub2;
    /** Player fields between the hands. */
    unsigned char pad22c[44];
    /** Right hand gun state, set to 0. */
    int rightstate;
    /** Right hand fields ahead of the gun prop. */
    unsigned char pad25c[8];
    /** Right gun prop, or null. */
    void *rightgun;
    /** Right hand fields ahead of the attached props. */
    unsigned char pad268[124];
    /** First prop attached to the right gun, or null. */
    void *rightsub1;
    /** Second prop attached to the right gun, or null. */
    void *rightsub2;
} PlayerClear;

/**
 * Character definition view used by respawn to restore the eye drop of the character.
 * @behavior Read from the chrs table; its stride and field offset differ between US 1.1 and the other builds.
 */
typedef struct {
#ifdef VERSION_US_1_1
    /** (other builds, 28 bytes) definition fields ahead of the eye value, not accessed. */
    unsigned char pad0[32];
#else
    /** (other builds, 28 bytes) definition fields ahead of the eye value, not accessed. */
    unsigned char pad0[28];
#endif
    /** Eye drop below the top of the body, copied to the player. */
    float eyeheight;
#ifdef VERSION_US_1_1
    /** (US 1.1) rest of the definition; keeps the table stride. */
    unsigned char pad24[12];
#else
    /** (other builds) rest of the definition; keeps the table stride. */
    unsigned char pad20[12];
#endif
} PrChrDef;

/**
 * View of a model instance with the two positions and velocity that respawn resets.
 * @behavior Belongs to the player's prop; playerRespawn moves both positions to the new feet position and stops the
 * motion.
 */
typedef struct {
    /** Instance data ahead of the positions. */
    unsigned char pad0[104];
    /** First stored position. */
    float pos1[3];
    /** Second stored position. */
    float pos2[3];
    /** Velocity, zeroed on respawn. */
    float vel[3];
} PrOb;

/**
 * View of a player prop with the flags, model instance and height touched by respawn.
 * @behavior Borrowed through the player record.
 * @note playerRespawn also reads the character pointer at byte 352 of this prop through a word index.
 */
typedef struct {
    /** Prop fields ahead of the flags. */
    unsigned char pad0[16];
    /** Prop flag bits; respawn sets 0x121. */
    unsigned int flags;
    /** Prop fields ahead of the instance pointer. */
    unsigned char pad14[12];
    /** Model instance of the prop. */
    PrOb *ob;
    /** Prop fields ahead of the height. */
    unsigned char pad24[16];
    /** World height; saved across the animation reset. */
    float y;
} PrProp;

/**
 * View of a character record with the definition number and a timer that respawn resets.
 * @behavior Obtained from the respawning player's prop.
 */
typedef struct {
    /** Leading character fields. */
    unsigned char pad0[4];
    /** Index of the character in the chrs definition table. */
    short def;
    /** Character fields ahead of the timer. */
    unsigned char pad6[2894];
    /** Countdown in seconds that drives a pulsing highlight in chrPropTick; respawn zeroes it in story mode. */
    float unkb54;
} PrChr;

/**
 * Auto aim record of one character, seen by respawn which only drops its visibility.
 * @behavior Elements of the player's target buffer; the stride matches AaTarget.
 */
typedef struct {
    /** Nonzero when the character can be auto aimed at; cleared on respawn. */
    int visible;
    /** Score and distance words, left as they are. */
    unsigned char pad4[8];
} PrTarget;

/**
 * View of a player record with the values playerRespawn restores after a death.
 * @behavior Applied to currentplayer only; the record is owned by the player module.
 */
typedef struct {
    /** Player number, also the index of the player's HUD entry. */
    int index;
    /** Screen rectangle words. */
    unsigned char pad4[16];
    /** Player state bits; respawn clears 0x1 (crouch) and 0x2 (aim). */
    int flags;
    /** Player fields ahead of the eye value. */
    unsigned char pad18[88];
    /** Eye drop, restored from the character definition. */
    float eyeheight;
    /** Player fields ahead of the bob value. */
    unsigned char pad74[12];
    /** Head bob phase, zeroed. */
    float bob;
    /** Player fields ahead of the position. */
    unsigned char pad84[8];
    /** Feet position, copied to the prop instance and to lastPos. */
    float pos[3];
    /** Player fields ahead of the field of view values. */
    unsigned char pad98[108];
    /** First field of view value, reset to 60 degrees. */
    float fov0;
    /** Second field of view value, reset to 60 degrees. */
    float fov1;
    /** Third field of view value, reset to 60 degrees. */
    float fov2;
    /** Fourth field of view value, reset to 60 degrees. */
    float fov3;
    /** Player fields ahead of the movement state. */
    unsigned char pad114[20];
    /** Movement state; respawn sets 0 (alive and normal). */
    int deathState;
    /** Player fields ahead of the prop. */
    unsigned char pad12c[84];
    /** The player's prop. */
    PrProp *prop;
    /** Player fields ahead of the look values. */
    unsigned char pad184[416];
    /** Four smoothed look values, zeroed. */
    float lookDelta[4];
    /** Auto aim records; the visible flag of each active character is cleared. */
    PrTarget *targets;
    /** Player fields ahead of the angle. */
    unsigned char pad338[56];
    /** Zeroed on respawn; no other use in the C sources. */
    float spinAngle;
    /** Camera position, set to the new position. */
    float lastPos[3];
    /** Player fields ahead of the vibration values. */
    unsigned char pad380[880];
    /** Controller vibration values set by damage and landings, zeroed on respawn. */
    float unk6f0[2];
} PrPlayer;

/**
 * HUD entry view with the damage flash and message timer that respawn clears.
 * @behavior Overlays one entry of hudparms, indexed by player number.
 * @note hitFlash does not hold the flash: byte 268 is the damage flash and byte 272 is PlayerHud messageTimer.
 */
typedef struct {
    /** HUD data ahead of the flash, including the message text. */
    unsigned char pad0[268];
    /** Damage flash amount, raised by damage in prop.c and zeroed here. */
    int unk10c;
    /** Message timer, zeroed to drop any message. */
    int hitFlash;
    /** Rest of the HUD entry. */
    unsigned char pad114[76];
} PrHud;

typedef struct PlayerDieProp PlayerDieProp;

/**
 * View of a character record with the identity, killer and death bookkeeping used when a player dies.
 * @behavior Reached from the player's prop. The killer prop and spawn effect are referenced, the effect being freed and
 * nulled on death.
 */
typedef struct {
    /** Character number, which is the player number for players. */
    int index;
    /** Character words ahead of the name. */
    unsigned char pad4[12];
    /** Pointer to the display name, used in the kill message. */
    const char *name;
    /** Character fields ahead of the killer. */
    unsigned char pad14[236];
    /** Prop credited with the death, or null. */
    PlayerDieProp *killer;
    /** Character fields ahead of the death flags. */
    unsigned char pad104[2708 - 260];
    /** Set to 0x20 (dead) when the ground death starts. */
    int deathFlags;
    /** Character fields ahead of the effect pointer. */
    unsigned char pada98[4520 - 2712];
    /** Effect attached to the character, freed with specialfxFreePtr on death; null when none. */
    void *spawnfx;
} PlayerDieChr;

/**
 * View of a prop taking part in a player death, either the victim or whatever killed it.
 * @behavior Borrowed from the prop system.
 */
struct PlayerDieProp {
    /** Leading prop fields. */
    unsigned char pad0[8];
    /** Prop type; 8 is a character, the only case with a killer record. */
    int type;
    /** Prop fields ahead of the instance. */
    unsigned char padc[20];
    /** Model instance, whose animation override is reset at death. */
    void *object;
    /** Prop fields ahead of the character pointer. */
    unsigned char pad24[316];
    /** Character record when type is 8. */
    PlayerDieChr *chr;
};

/**
 * Player record view driven by playerDie and playerOnGroundDie.
 * @behavior The player record is passed in by the damage code; nothing is owned.
 */
typedef struct {
    /** Player number. */
    int index;
    /** Screen rectangle words. */
    unsigned char pad4[16];
    /** Player state bits; bit 0x20 is cleared when the ground death starts. */
    int flags;
    /** Player fields ahead of the movement state. */
    unsigned char pad18[272];
    /** Movement state; 2 (airborne) delays the ground death, 4 is dead on the ground. */
    int deathState;
    /** Player fields ahead of the prop. */
    unsigned char pad12c[84];
    /** The player's prop. */
    PlayerDieProp *prop;
} PlayerDie;

/**
 * One player's HUD entry holding the on screen message and how long it remains.
 * @behavior hudparms is indexed by player number; playerMessage copies the text in, so the caller's string need not
 * persist.
 * @invariant message is terminated within its 256 bytes after playerMessage.
 */
typedef struct {
    /** Message text, cut to 255 characters. */
    char message[256];
    /** HUD words ahead of the timer, including the damage flash at byte 268. */
    unsigned char pad100[16];
    /** Remaining display time in frames (150 on EU, 180 otherwise); 0 hides the message. */
    int messageTimer;
    /** Rest of the HUD entry. */
    unsigned char pad114[76];
} PlayerHud;

/**
 * View of a model definition giving the joint that auto aim targets.
 * @behavior Static model data reached from a character's prop instance; read only.
 */
typedef struct {
    /** Model fields ahead of the joint number. */
    unsigned char pad0[20];
    /** Index of the matrix in the instance joint array used as the aim point. */
    int jointIndex;
} AaModel;

/**
 * View of a model instance with its joint matrices and model, used to locate the aim point.
 * @behavior Owned by the target character's prop.
 */
typedef struct {
    /** Leading instance fields. */
    unsigned char pad0[4];
    /** Array of 4x4 joint matrices. */
    float (*mtx)[16];
    /** Instance fields ahead of the model pointer. */
    unsigned char pad8[84];
    /** Model definition of the instance. */
    AaModel *model;
} AaObj;

/**
 * Character record of an aiming player's prop, seen only for its team.
 * @behavior Borrowed from the character system.
 */
typedef struct {
    /** Leading character fields. */
    unsigned char pad0[24];
    /** Team number; characters on the same team are not tested. */
    int team;
} AaPChr;

/**
 * View of a prop as auto aim and the death camera need it: flags, instance, position, heading and character.
 * @behavior Borrowed from the prop system for player and character props.
 */
typedef struct {
    /** Leading prop fields. */
    unsigned char pad0[16];
    /** Prop flags; a non player target is skipped with 0x80 or 0x100 set or with none of bits 24 to 27. */
    unsigned int flags;
    /** Prop fields ahead of the instance. */
    unsigned char pad14[12];
    /** Model instance. */
    AaObj *obj;
    /** Prop fields ahead of the position. */
    unsigned char pad24[12];
    /** World x. */
    float x;
    /** World height. */
    float y;
    /** World z. */
    float z;
    /** Prop fields ahead of the heading. */
    unsigned char pad3c[16];
    /** Heading in degrees. */
    float angle;
    /** Prop fields ahead of the character pointer. */
    unsigned char pad50[272];
    /** Character record of the prop. */
    AaPChr *chr;
} AaProp;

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
 * View of a player record as the auto aim test uses it: eye position, view direction, room and result buffer.
 * @behavior The global players pointer is typed with this view; entries are allocated by playerReset.
 * @invariant The size is 1820 bytes, so players can be indexed directly.
 */
typedef struct {
    /** Player fields ahead of the eye position. */
    unsigned char pad0[152];
    /** Eye position. */
    float pos[3];
    /** Player fields ahead of the view direction. */
    unsigned char pada4[24];
    /** View direction vector. */
    float aim[3];
    /** Player fields ahead of the prop. */
    unsigned char padc8[184];
    /** The player's prop. */
    AaProp *prop;
    /** Player fields ahead of the room. */
    unsigned char pad184[408];
    /** Room number of the player, start of the line test. */
    int room;
    /** Player fields ahead of the target buffer pointer. */
    unsigned char pad320[20];
    /** Per character auto aim results. */
    AaTarget *targets;
    /** Remainder of the player record. */
    unsigned char pad338[996];
} AaPlayer;

/**
 * View of a character record with the fields auto aim tests and updates.
 * @behavior chrinfo entries, one per player and active character; owned by the character system.
 * @invariant The size is 4624 bytes.
 */
typedef struct {
    /** Leading character fields. */
    unsigned char pad0[24];
    /** Team number. */
    int team;
    /** Character fields ahead of the flags. */
    unsigned char pad1c[2676];
    /** Bit 8 is set when the last test found the character out of view or blocked. */
    int flags;
    /** Character fields ahead of the behaviour. */
    unsigned char pada94[8];
    /** Behaviour code; 0 (and 8192 on builds other than US 1.1) makes a non player untargetable. */
    int behavior;
    /** Character fields ahead of the target. */
    unsigned char padaa0[56];
    /** Index of the player that has a clear view of this character, or -1. */
    int target;
    /** Character fields ahead of the prop. */
    unsigned char padadc[240];
    /** The character's prop. */
    AaProp *prop;
    /** Remainder of the character record. */
    unsigned char padbd0[1600];
} AaChr;

/**
 * Head of a line test hit, read to tell what blocked the auto aim ray.
 * @behavior Returned by bgLineTest; only valid for immediate inspection.
 */
typedef struct {
    /** Leading hit words. */
    unsigned char pad0[8];
    /** Kind of thing hit; 2 marks the target as not visible and sets its flag. */
    int kind;
} AaHit;

/**
 * Current player view used to check whether that player is dead during auto aim.
 * @behavior Overlays currentplayer.
 */
typedef struct {
    /** Player fields ahead of the movement state. */
    unsigned char pad0[296];
    /** Movement state; 4 (dead) prevents recording a character target. */
    int state;
} AaCur;

/**
 * View of a character record used by the death camera to choose something to look at.
 * @behavior chrinfo entries, read only.
 * @invariant The size is 4624 bytes.
 */
typedef struct {
    /** Character fields ahead of the flags. */
    unsigned char pad[2708];
    /**
     * Bit 32 means dead; the group also holds an unused word and state (behaviour code; 0 or bits 0x2010 are not
     * candidates).
     */
    int flags, unknown, state;
    /** Character fields ahead of the prop. */
    unsigned char pad2720[300];
    /** The character's prop. */
    AaProp *prop;
    /** Remainder of the character record. */
    unsigned char pad3024[1600];
} ViewChr;

/**
 * Character record of the dead player, seen for the prop the death camera follows.
 * @behavior Reached from the dead player's prop; the camera may replace the followed prop with a better one.
 */
typedef struct {
    /** Character fields ahead of the followed prop. */
    unsigned char pad[256];
    /** Prop to look at, initially the killer; equal to the player's own prop after a suicide, or null. */
    AaProp *focus;
} ViewActor;

/**
 * View of a player record as the death camera drives it: eye drop, position, view direction and scan state.
 * @behavior playerDeathView applies it to currentplayer each tick while the player is dead. On US 1.1 the words after
 * timer are a goal direction and the camera direction instead of the scan fields.
 * @hazard The bytes from 1792 are shared with other views, including hit effect fields reset on placement.
 */
typedef struct {
    /** Player number; its blur effect is turned off. */
    int index;
    /** Player fields ahead of the sizes. */
    unsigned char pad4[100];
    /** Standing height; the group also holds minimum, eye (drop, eased toward height), offset (eye height) and bob. */
    float height, minimum, eye, offset, pad120, bob;
    /** Player fields ahead of the position. */
    unsigned char pad128[12];
    /**
     * Feet position; the group also holds pos (eye position) and aim (view direction written from the camera
     * direction).
     */
    float origin[3], pos[3], pad164[6], aim[3];
    /** Player fields ahead of the prop. */
    unsigned char pad200[184];
    /** The player's own prop. */
    AaProp *prop;
    /** Player fields ahead of the room. */
    unsigned char pad388[408];
    /** Room used for line of sight tests. */
    int room;
    /** Player fields ahead of the camera state. */
    unsigned char pad800[992];
    /** Frames since the last scan; during a scan on builds other than US 1.1 the scan step from 0 to 7. */
    int timer;
#ifdef VERSION_US_1_1
    /**
     * goal: (US 1.1) direction the camera turns toward; declared with the current camera direction dir. dir: Current
     * camera direction, eased toward the followed prop.
     */
    float goal[3], dir[3];
#else
    /** Current camera direction, eased toward the followed prop. */
    float dir[3];
    /** (not US 1.1) nonzero while a scan spread over eight frames is running. */
    int scanning;
    /** (not US 1.1) best candidate prop found so far by the scan. */
    AaProp *best;
    /** (not US 1.1) best cosine found so far; starts at the minimum view value. */
    float dot;
#endif
} ViewPlayer;

/**
 * View of a player prop's animation heading words, used by the testanims debug routine and animation calls.
 * @behavior Borrowed prop; no caller of testanims exists in the sources.
 */
typedef struct {
    /** Leading prop fields. */
    unsigned char pad0[80];
    /** Body heading in degrees, forced to the player's heading. */
    float x;
    /** Movement direction in degrees, forced to the same value. */
    float y;
    /** Prop fields ahead of the slot. */
    unsigned char pad58[344 - 88];
    /** Counter cycled from 0 to 9 by a button press. */
    int animslot;
} TestProp;

/**
 * Player record view used by the testanims debug routine to step through animations.
 * @behavior Overlays currentplayer; no caller of testanims exists in the sources.
 */
typedef struct {
    /** Player number for pad input. */
    int playernum;
    /** Player words ahead of the button masks. */
    unsigned char pad4[32];
    /** Button mask (control mapping word 2) that advances the test animation. */
    int but1;
    /** Button mask (control mapping word 3) that advances the slot counter. */
    int but2;
    /** Player words ahead of the heading. */
    unsigned char pad2c[276 - 44];
    /** Player heading in degrees. */
    float val;
    /** Player words ahead of the prop. */
    unsigned char pad118[384 - 280];
    /** The player's prop. */
    TestProp *prop;
} TestPlayer;

/**
 * View of a character record with the values the movement animation selector blends and reads.
 * @behavior Reached from the player's prop inside playerselectanim.
 */
typedef struct {
    /** Character words ahead of the blend weight. */
    int pad[740];
    /** Smoothed exertion from 0 to 1 that speeds up idle animations; declared with one unused word. */
    float weight, padb94;
    /** Cleared when the player is dead. */
    int turning;
    /** Heading in degrees; the group also holds padding and floor, the floor height used to detect falling. */
    float yaw, padba0[382], floor;
} ChrMotion;

/**
 * View of a player prop with the animation instance and the headings the animation selector sets.
 * @behavior Borrowed through the player record.
 */
typedef struct {
    /** Prop words; the group also holds model, the animation instance, at byte 32. */
    int pad[8], *model, pad24[10];
    /** Heading of the prop in degrees; the group also holds body and direction (facing and movement headings). */
    float heading, body, direction, pad58[66];
    /** Character record of the prop. */
    ChrMotion *chr;
} PropMotion;

/**
 * Player record view from which playerselectanim picks the movement animation.
 * @behavior Overlays currentplayer while the player tick runs.
 */
typedef struct {
    /** Player words ahead of the flags; the group also holds flags at byte 20 (bit 1 selects crouch animations). */
    int pad[5], flags, pad18[30];
    /**
     * World height of the feet; the group also holds offset (movement angle relative to the view) and yaw (heading).
     */
    float height, pad94[19], offset, pade4[12], yaw;
    /** Player words; the group also holds state (2 airborne, 4 dead, 7 turning on the spot). */
    int pad118[4], state, pad12c[21];
    /** The player's prop. */
    PropMotion *prop;
} AnimPlayer;

/**
 * Prop flags view used by the debug hit test to toggle one flag.
 * @behavior Borrowed player prop.
 */
typedef struct {
    /** Leading prop fields. */
    unsigned char pad0[16];
    /** Bit 0x20 is cleared around the line test and then set again. */
    unsigned int flags;
} DbgChr;

/**
 * View spanning the first two player records, used by the debugtesthits routine to test a shot from player 0 to player
 * 1.
 * @behavior Overlays the start of players; no caller of debugtesthits exists in the sources.
 * @hazard tx, ty, tz and target lie past the 1820 byte record, in the second player's entry. With one local player they
 * are outside the allocation.
 */
typedef struct {
    /** Player 0 fields ahead of the position. */
    unsigned char pad0[140];
    /** Player 0 feet x. */
    float x;
    /** Player 0 feet height; the ray starts 1.5 above it. */
    float y;
    /** Player 0 feet z. */
    float z;
    /** Player 0 fields ahead of the prop. */
    unsigned char pad98[384 - 152];
    /** Player 0 prop, despite the name. */
    DbgChr *chr;
    /** Player 0 fields ahead of the room. */
    unsigned char pad184[796 - 388];
    /** Player 0 room. */
    int room;
    /** Rest of player 0 and the start of player 1. */
    unsigned char pad320[1960 - 800];
    /** Player 1 feet x. */
    float tx;
    /** Player 1 feet height. */
    float ty;
    /** Player 1 feet z. */
    float tz;
    /** Player 1 fields ahead of its prop. */
    unsigned char pad7ac[2204 - 1972];
    /** Player 1 prop, compared with the line test result. */
    int target;
} DbgPlayer;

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
 * One story mode start position entry: creation filter and pad number.
 * @behavior Part of the static level setup; read while choosing a player's start pad.
 */
typedef struct {
    /**
     * Creation flags tested by lvCheckCreateFlags; the group also holds two unused words and the pad number at byte 12.
     */
    int flags, pad[2], index;
} StartRef;

/**
 * View of a level setup exposing its list of player start references.
 * @behavior Returned by lvGetLevelSetup; read only.
 */
typedef struct {
    /** Setup words ahead of the list. */
    int pad[8];
    /** Start references; the player takes the one matching its number among those passing the creation test. */
    StartRef *refs;
    /** Number of entries in refs. */
    int count;
} StartLevel;

/**
 * Level pad as a player start: position and heading.
 * @behavior Elements of the level pad array loaded with the level; read only.
 */
typedef struct {
    /** Pad words ahead of the position. */
    int pad[3];
    /** World position; declared with angle, the heading in degrees. */
    float pos[3], angle;
} StartPad;

typedef char sizeCheck[sizeof(RestartPlayer)==1820 ? 1 : -1];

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

/**
 * View of a HUD entry used to zero the damage flash and message timer at restart.
 * @behavior Overlays one hudparms entry per player.
 */
typedef struct {
    /** HUD words ahead of the flash. */
    int pad[67];
    /** Damage flash amount at byte 268; declared with b, the message timer. Both are zeroed. */
    int a,b;
    /** Rest of the HUD entry; keeps the stride. */
    int tail[19];
} RestartHud;

#endif
