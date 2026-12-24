#ifndef GUN_LAYOUT_H
#define GUN_LAYOUT_H

/**
 * The draw flags of an object instance, used by the gun code to show and hide muzzle flashes and other parts.
 * @behavior A view into an instance owned by a prop. The gun code only sets and clears bits.
 */
typedef struct {
    /** Not accessed through this view; keeps flags at byte 0x124. */
    unsigned char pad0[292];
    /**
     * Instance bits. Bit 0 shows the muzzle flash, bits 0 and 1 are cleared to turn it off, bits 1 to 8 show loaded
     * shells on the shotgun style gun, and 0x8000 marks a punch animation.
     */
    unsigned short flags;
} GunFlashOb;

/**
 * The gun model prop of a hand, reduced to its object instance pointer.
 * @behavior GunFlashChr.info points here. It is the prop created for the hand and deleted when the hand changes gun.
 */
typedef struct {
    /** Not accessed through this view; keeps ob at byte 0x20. */
    unsigned char pad0[32];
    /** Object instance of the prop, whose flags hold the muzzle flash bits. */
    GunFlashOb *ob;
} GunFlashInfo;

/**
 * One hand of an armed character: the gun it holds, its loaded rounds, its model prop, the shot timer and the muzzle
 * position.
 * @behavior Embedded twice in GunChr (left and right). Kept up by gunChrUpdate, gunCreatePlayerGun and the reload code;
 * read when the hand fires.
 * @note Other views of the same record are GcuHand, HandCaseRec, CaseHand and NtgShot.
 * @hazard info is null or stale when the hand holds no model, so it MUST be checked or known valid before the muzzle
 * flash is touched.
 */
typedef struct {
    /** Gun index into guns, or -1 for no gun. */
    int type;
    /** Rounds loaded, indexed by ammo type. */
    int clip[15];
    /** Prop of the hand's gun model. */
    GunFlashInfo *info;
    /** Frames since the hand last fired; reset to 0 by a shot. */
    int shotTimer;
    /** World position of the muzzle, set when the hand fires and used as the start of bullets and particles. */
    float muzzle[3];
    /** Holds the two barrel points of shell ejection, which fireCartridges writes through HandCaseRec. */
    unsigned char pad54[24];
} GunFlashChr;

/**
 * View of a player record that exposes the preference block used for automatic weapon switching.
 * @behavior Reached through the character's prop; computer characters have none. The record is only read.
 */
typedef struct {
    /** Not accessed through this view; keeps prefs at byte 0x18. */
    unsigned char pad0[24];
    /**
     * Preference words, or null. Word 22 is the automatic switch setting: 0 switch when allowed, 1 never, 2 only to a
     * gun of equal or better rank.
     */
    int *prefs;
} GunSwitchPlayer;

/**
 * View of a character prop that leads to its player record.
 * @behavior GunChr.prop is read through this type by the pickup rules; it does not own the player.
 */
typedef struct {
    /** Not accessed through this view; keeps player at byte 0x164. */
    unsigned char pad0[356];
    /** Player record controlling the prop, or null for a computer character. */
    GunSwitchPlayer *player;
} GunSwitchProp;

/**
 * Weapon state of a character: selected combo, both hands, owned combos, reserve ammo and placed remote mines.
 * @behavior A view of the 4624 byte character record owned by the character system. The gun code updates it on
 * switching, firing, reloading and pickups.
 * @note GunHand, GcuChr, FireActor and ChrShooter are other views of the same record.
 */
typedef struct {
    /** Not accessed by name; the player or character index is read from its first word. */
    unsigned char pad0[260];
    /** Selected entry of guncombos. */
    int combo;
    /** Combo whose guns are currently in the hands. It catches up with combo once the old gun has been put away. */
    int pendingCombo;
    /** Left hand. */
    GunFlashChr left;
    /** Right hand. */
    GunFlashChr right;
    /** Nonzero disables the left hand, and with game flag 0x800 the right hand as well (read as GunHand.x484). */
    int flags;
    /** One word per combo; nonzero when the character owns it. */
    int inventory[33];
    /** Reserve rounds indexed by ammo type, not counting those in the clips. */
    int ammo[34];
    /** Not accessed by name; keeps prop at byte 0xbcc. */
    unsigned char pad2f4[3020 - 756];
    /** Borrowed pointer to the character's world prop. */
    GunSwitchProp *prop;
    /**
     * Holds the shot clock, last bullet type and position and the aim vector, reached by raw offsets or other views.
     */
    unsigned char padbd0[4544 - 3024];
    /** Remote mine bullets placed by the character, or 0 for a free slot. */
    int mines[20];
} GunChr;

/**
 * View of a player record that receives the two field of view values of a gun.
 * @behavior Written by gunSetPlayerZoom from the gun table.
 */
typedef struct {
    /** Not accessed through this view; keeps fov1 at byte 0x10c. */
    unsigned char pad0[268];
    /** Copy of the gun's fov1, in degrees. */
    float fov1;
    /** Copy of the gun's fov2, in degrees. */
    float fov2;
} GunZoomPlayer;

/**
 * View of a character prop as the gun code needs it: its object instance and its character record.
 * @behavior Owned by the prop system. Reached through currentplayer and view records; used for the muzzle off and punch
 * checks and to find the shooter.
 */
typedef struct {
    /** Not accessed through this view; keeps ob at byte 0x20. */
    unsigned char pad0[32];
    /** Object instance of the prop, read for its flags. */
    GunFlashOb *ob;
    /** Not accessed through this view; keeps chr at byte 0x160. */
    unsigned char pad24[352 - 36];
    /** Character record of the prop. */
    GunChr *chr;
} GunProp;

/**
 * A mixed view used by the hand and combo queries: the owner index, selected combo and hand lock of a character, or the
 * hand pointer of a view record.
 * @behavior The combo and hand tests receive a character record cast to this type. gunGetBulletType instead receives a
 * 192 byte first person view record, as ob.c does.
 * @hazard gunIds is meaningful only when the pointer is a view record; type and x484 only when it is a character
 * record.
 */
typedef struct {
    /** Character index. gunIsPunching treats values below lvnumplayers as players. */
    int chr;
    /** Not accessed through this view; keeps gunIds at byte 0xac. */
    unsigned char pad4[168];
    /**
     * In a view record, the pointer to the hand (GunFlashChr); its first word is the gun index used to look up the
     * bullet type.
     */
    int *gunIds;
    /** Not accessed through this view; keeps type at byte 0x104. */
    unsigned char padb0[260 - 176];
    /** Selected combo, the same word as GunChr.combo. 0 is the empty hand. */
    int type;
    /** Not accessed through this view; keeps x484 at byte 0x1e4. */
    unsigned char pad108[484 - 264];
    /** Same word as GunChr.flags. Zero allows the left hand. */
    int x484;
} GunHand;

/**
 * View of one 1820 byte player record used to detect a punch in progress.
 * @behavior Elements of the players array, owned by the player system and only read here.
 */
typedef struct {
    /** Not accessed through this view; keeps prop at byte 0x264. */
    unsigned char pad0[612];
    /** The first person gun prop of the right hand (the sub pointer of the right view record). */
    GunProp *prop;
    /** Not accessed through this view. */
    unsigned char pad268[756 - 616];
    /** The shot issued word of the right view record; nonzero once the punch has been started. */
    int unk2f4;
    /** Not accessed through this view; completes the record stride. */
    unsigned char pad2f8[1820 - 760];
} GunPlayer;

/**
 * The gun code's view of the current player: index, aim state, field of view, prop and the two first person view
 * records.
 * @behavior The type of the currentplayer global in gun.h. The player record is owned by the game; other views such as
 * TickPlayer and CpgPlayer overlay it.
 */
typedef struct {
    /** Player number, used for the pad, viewport mask and private gun room (201 plus index). */
    int index;
    /** Not accessed through this view. */
    unsigned char pad4[16];
    /** Player state bits. Bit 1 (2) is the aiming mode that tightens spread and marks bullets. */
    int viewFlags;
    /** Not accessed through this view. */
    unsigned char pad18[236];
    /** Current vertical field of view in degrees. gunGfx draws no gun below 13.5. */
    float viewFov;
    /** Not accessed by name; keeps prop at byte 0x180. */
    unsigned char pad108[120];
    /** Borrowed pointer to the player's prop. */
    GunProp *prop;
    /** Not accessed through this view. */
    unsigned char pad184[20];
    /** First person view record of the left hand (ResetGun layout). */
    char leftView[192];
    /** First person view record of the right hand (ResetGun layout). */
    char rightView[192];
} GunCurrentPlayer;

/**
 * Entry of the chrinfo array seen only for the character's prop pointer.
 * @behavior chrgunTick walks the computer characters after the players and passes this pointer to enemyGunUpdate.
 */
typedef struct {
    /** Not accessed through this view. */
    unsigned char pad0[3020];
    /** The character's prop pointer (GunChr.prop), despite the name. */
    void *gun;
    /** Not accessed through this view; completes the 4624 byte stride. */
    unsigned char padbd0[4624 - 3024];
} GunChrEntry;

/**
 * The shot sounds of one fire mode inside a gun table entry.
 * @behavior Overlays one 136 byte fire mode of guns, read by gunFireSfx and gunPreload.
 */
typedef struct {
    /** Not accessed through this view; the fire mode parameters. */
    unsigned char pad0[44];
    /** Sound of a shot, or -1 for none. */
    int shot;
    /** Sound used instead of shot when the gun sounds cheat is active, or -1. */
    int alternateShot;
    /** Delayed second sound, or -1 for none. */
    int echo;
    /** Not accessed through this view; completes the fire mode stride. */
    unsigned char pad38[80];
} GunHandInfo;

/**
 * View of a gun table entry giving the models to preload and the sounds of both fire modes.
 * @behavior The guns table cast to this type; static data.
 */
typedef struct {
    /** object: Model number of the first person gun. model: Model number of the hand held gun. */
    int object, model;
    /** Not accessed through this view. */
    unsigned char pad8[44];
    /** Sounds of the primary fire mode. */
    GunHandInfo left;
    /** Sounds of the secondary fire mode. */
    GunHandInfo right;
    /** Not accessed through this view; completes the 400 byte entry. */
    unsigned char pad144[76];
} GunSoundInfo;

/**
 * Parameters of one fire mode as used when a shot is made: bullet type, speed, spread, view kick, shake and rumble.
 * @behavior Overlays GunInfo.modes[n] in the static gun table. FireMode, RemoteMode, EffectMode and PartsMode read the
 * same bytes for other purposes.
 */
typedef struct {
    /**
     * type: Bullet type. Type 4 makes a player fire six pellets and type 9 three. pad: Not accessed by name. Word 1 is
     * the shell casing type (-1 for none), words 2 and 3 the shot intervals and word 4 the effect damage.
     */
    int type, pad[6];
    /**
     * speed: Bullet speed, multiplied into the direction vector. spread: Half range of the random deviation added to
     * the direction.
     */
    float speed, spread;
    /** Not accessed by name; holds the ammo cost words. */
    int pad24[5];
    /**
     * offset: Backward kick placed on the model's Z offset when fired. scale: Factor that, with offset times -200, sets
     * the model's shift value after a shot. pad40: Not accessed through this view. recoil: Slide displacement applied
     * when fired. pad4c: Not accessed by name through this view. shake: Strength of the random shake impulse. pad64:
     * Not accessed by name through this view. duration: Rumble strength set on the view when fired.
     */
    float offset, scale, pad40[2], recoil, pad4c[5], shake, pad64[7], duration;
} ShotMode;

/**
 * Fire mode parameters read for shots by characters shown from another viewpoint: firing intervals, bullet speed and
 * spread.
 * @behavior Overlays GunInfo.modes[n] in the static gun table; used by gunRemoteFire.
 */
typedef struct {
    /**
     * pad: Not accessed through this view. delay: Minimum frames between shots: [0] for a first shot and [1] for a
     * repeated one. more: Not accessed through this view.
     */
    int pad[2], delay[2], more[3];
    /** speed: Bullet speed. spread: Half range of the random deviation, used only for turret shots. */
    float speed, spread;
    /** Not accessed through this view; completes the 136 byte mode. */
    int rest[25];
} RemoteMode;

/**
 * Fire mode parameters copied into each new bullet: its type and damage figures.
 * @behavior Overlays GunInfo.modes[n] in the static gun table; read by gunFire.
 */
typedef struct {
    /** type: Bullet type passed to bulletNew. pad: Not accessed through this view. */
    int type, pad[3];
    /**
     * radius: Effect radius copied to the bullet. damage: Damage copied to the bullet. force: Force value copied to the
     * bullet.
     */
    float radius, damage, force;
    /** Not accessed through this view; completes the 136 byte mode. */
    int rest[27];
} EffectMode;

/**
 * The 136 byte record of one fire mode, readable through the shot, remote or effect parameter views.
 * @behavior Two per GunInfo entry: primary and secondary. Static table data.
 */
typedef union {
    /** View used when a shot is set up. */
    ShotMode shot;
    /** View used for timing and aiming of remote shots. */
    RemoteMode remote;
    /** View used to initialise bullets. */
    EffectMode effect;
} GunMode;

/**
 * One 400 byte entry of the gun table: ammo type, clip size, zoom values, two fire modes and shot timing.
 * @behavior The static guns array, indexed by gun number. PartsInfo, GunSoundInfo, CpgInfo, ShotGun and GunCaseRec read
 * the same entry.
 */
typedef struct {
    /** Not accessed by name; starts with the first person and hand held model numbers. */
    unsigned char pad0[16];
    /** Ammo type, indexing clips, reserves and ammoinfo. */
    int ammotype;
    /**
     * Rounds per clip. 0 means no reload, with shots taken from the reserve; -1 means a reload action that keeps the
     * ammo in the reserve.
     */
    int clipsize;
    /** Not read or written through this type. */
    unsigned char pad18[20];
    /** First zoom field of view in degrees, copied to the player. */
    float fov1;
    /** Second zoom field of view in degrees, copied to the player. */
    float fov2;
    /** Primary and secondary fire modes. */
    GunMode modes[2];
    /** Ejection scatter and strength and the model vertex indices of muzzle and barrel, read through other views. */
    unsigned char pad144[64];
    /**
     * shotDelay: Frames between the trigger and the shot. 0 or less fires at once. flag: Number of kick animation
     * stages; nonzero starts the kick animation on a fire request.
     */
    int shotDelay, flag;
    /** Frames after a fire request before a reload may start. */
    int delay;
} GunInfo;

/**
 * One selectable weapon setup: its strength rank and the guns held in each hand.
 * @behavior Entries of the static guncombos table, indexed by combo number; 0 is the empty hand. Field width is int in
 * the US 1.1 build and short otherwise.
 */
typedef struct {
#ifdef VERSION_US_1_1
    /** Strength order; a lower value is stronger. */
    int rank;
    /** Gun index of the left hand, or -1. */
    int left;
    /** Gun index of the right hand, or -1. */
    int right;
    /**
     * Display name: a string id, or a text pointer in the US 1.1 build. Menu and pickup code read it through their own
     * views.
     */
    int reserved6;
#else
    /** Strength order; a lower value is stronger. */
    short rank;
    /** Gun index of the left hand, or -1. */
    short left;
    /** Gun index of the right hand, or -1. */
    short right;
    /**
     * Display name: a string id, or a text pointer in the US 1.1 build. Menu and pickup code read it through their own
     * views.
     */
    short reserved6;
#endif
} ComboPair;

/**
 * Per ammo type limit on carried rounds.
 * @behavior Entries of the static ammoinfo table, indexed by ammo type.
 */
typedef struct {
    /** Most rounds that may be carried, clip and reserve together. */
    int max;
    /** Not used by the gun code; the HUD reads it as the ammo icon texture name. */
    int pad4;
} AmmoInfo;

/**
 * View of a small prop the gun code creates and moves: hand held guns, ejected shells and bullet models.
 * @behavior Created by propNew and freed with propDelete by whichever record holds the pointer.
 */
typedef struct {
    /** Not accessed through this view. */
    unsigned char pad0[12];
    /** Room number. Values 201 to 204 are the private gun view of players 0 to 3. */
    int room;
    /** Draw flags. Bit 0 shows the prop and 0x40000000 is set on the gun module's props. */
    unsigned int flags;
    /** Not accessed through this view. */
    unsigned char pad14[12];
    /** Object instance of the prop. */
    void *ob;
    /** Not accessed through this view. */
    unsigned char pad24[12];
    /** localPos: Position of the prop. velocity: Per frame movement, used for the ejected shells. */
    float localPos[3], velocity[3];
    /**
     * rx: Rotation about X in degrees. ry: Rotation about Y in degrees. pad50: Not accessed through this view. rz:
     * Rotation about Z in degrees.
     */
    float rx, ry, pad50[2], rz;
    /** Not accessed through this view. */
    unsigned char pad5c[44];
    /** meshMode: Mesh mode, set to 2 on gun module props. meshModeNext: Set together with meshMode. */
    int meshMode, meshModeNext;
#ifdef VERSION_US_1_1
    /** Not accessed through this view; its size differs in the US 1.1 build. */
    unsigned char pad90[548 - 144];
#else
    /** Not accessed through this view; its size differs in the US 1.1 build. */
    unsigned char pad90[564 - 144];
#endif
    /** Position of the owning character, copied into the prop when it is attached. */
    float pos[3];
} GcuProp;

/**
 * The 80 byte vertex record that precedes a model's segment list: a vertex count and the vertex array.
 * @behavior Found by stepping back from the first entry of the model data by the count stored there. Owned by the
 * loaded model.
 * @hazard Vertex indices from the gun table are not range checked against count.
 */
typedef struct {
    /** Not accessed through this view. */
    unsigned char pad0[7];
    /** Number of vertices, as a signed byte. */
    signed char count;
    /** Not accessed through this view. */
    unsigned char pad8[64];
    /** Array of 3 float vertex positions in model space. */
    float *verts;
    /** Not accessed through this view; completes the record. */
    unsigned char pad4c[4];
} FuseSeg;

/**
 * View of a gun model prop as the animation code needs it: instance data, position and rotation.
 * @behavior Borrowed pointer to a prop created by the gun module; the first person gun of a view record or a hand held
 * gun.
 */
typedef struct {
    /** Not accessed through this view. */
    unsigned char pad0[32];
    /**
     * The prop's object instance: entry 0 is the model data (vertex record and part count), entry 1 the array of 4x4
     * part matrices.
     */
    int **segs;
    /** Not accessed through this view. */
    unsigned char pad24[12];
    /** Position of the prop. */
    float pos[3];
    /** Not accessed through this view. */
    unsigned char pad3c[12];
    /** Rotation about X in degrees. */
    float rx;
    /** Rotation about Y in degrees. */
    float ry;
    /** Not accessed through this view. */
    unsigned char pad50[8];
    /** Rotation about Z in degrees. */
    float rz;
} FuseOb;

/**
 * First person view record of one hand, seen by the fire and reload code.
 * @behavior The 192 byte record embedded in the player (ResetGun layout), viewed by gunPlayerFire, gunReload and
 * updateShotgunReload. ShotState and PartsState overlay it too.
 * @hazard playerFireShots and gunUpdateParts read the same memory through other types, so offsets MUST stay aligned
 * across these views.
 */
typedef struct {
    /**
     * state: Animation state; see ResetGun.state. timer: Time in the current state, zeroed on a change. gunUpdate
     * treats it as float seconds. pad8: Not accessed through this view.
     */
    int state, timer, pad8;
    /** First person gun prop. */
    FuseOb *model;
    /**
     * pad10: Not accessed through this view. mode: Fire mode of the pending shot: 0 primary, 1 secondary. empty:
     * Nonzero for a dry trigger pull, or for the alternate ammo cost of the request. pad3c: Not accessed through this
     * view.
     */
    int pad10[9], mode, empty, pad3c[5];
    /**
     * recoil: Slide displacement of the model. pad54: Not accessed through this view. speed: Spin velocity of the
     * rotating part, taken from the fire mode on a shot.
     */
    float recoil, pad54, speed;
    /**
     * pad5c: Not accessed through this view. flag: Kick animation stage; set to 1 by a fire request on guns that have
     * stages.
     */
    int pad5c[8], flag;
    /** Kick angle of the first hinged part, preset on a dry pull of some guns. */
    float kick;
    /** Not accessed through this view. */
    int pad84;
    /** Barrel hinge angle in degrees of the shotgun style gun. */
    float angle;
    /** first: First loose shell prop during the shotgun reload, or null. second: Second loose shell prop, or null. */
    GcuProp *first, *second;
    /**
     * tick: Frames since the last shot or empty click; limits click and fire rate. delay: Frames since the fire
     * request, or -1 for a dry pull. unk9c: Shot issued flag: cleared by a fire request and set when the shot is made.
     * active: Set to 1 by a fire request; also tested before a reserve fed gun reloads. unka4: Set once the casing of a
     * delayed ejection gun has been thrown; cleared by a fire request.
     */
    int tick, delay, unk9c, active, unka4;
    /** Prop of the shooting player. */
    GunProp *prop;
    /** Hand that fires. */
    GunFlashChr *hand;
    /** fired: Shot source code handed to gunFire; 1 for the local player. player: Player index of the shooter. */
    int fired, player;
} ReloadState;

/**
 * View of a hand record giving its gun prop and the two barrel points of casing ejection.
 * @behavior A GunFlashChr cast to this type; fireCartridges writes the points and addCartridge reads them as CaseHand.
 */
typedef struct {
    /** Not accessed through this view; keeps prop at byte 0x40. */
    int pad[16];
    /** Hand held gun prop (GunFlashChr.info). */
    FuseOb *prop;
    /** Not accessed through this view; shot timer and muzzle position. */
    int pad44[4];
    /**
     * a: World position where a remote casing appears. b: Second point giving the ejection direction. fireCartridges
     * computes it the same way as a.
     */
    float a[3], b[3];
} HandCaseRec;

/**
 * First person view record as casing ejection uses it: the gun prop, barrel points, kick offset and owner.
 * @behavior The player's view record (ResetGun layout) cast to this type; passed on to addCartridge as CaseModelState.
 */
typedef struct {
    /** Not accessed through this view. */
    int pad[3];
    /** First person gun prop. */
    FuseOb *prop;
    /** Not accessed through this view. */
    int pad10[3];
    /**
     * a: World position of the ejection port, computed by fireCartridges. b: Second world point giving the ejection
     * direction. pad34: Not accessed through this view. offset: Kick offset of the gun model, added to the hand prop
     * position.
     */
    float a[3], b[3], pad34[4], offset[3];
    /** Not accessed through this view. */
    int pad50[23];
    /** Hand that fired. */
    HandCaseRec *hand;
    /** padb0: Not accessed through this view; the shot source code. player: Player index passed to addCartridge. */
    int padb0, player;
} CaseFireState;

/**
 * View of a gun table entry giving the model vertices that mark the ejection port and direction.
 * @behavior A guns entry cast to this type by playerFireShots and gunUpdateParts.
 */
typedef struct {
    /**
     * Not accessed through this view; the ejection scatter and strength read by addCartridge lie at bytes 0x144 to
     * 0x153.
     */
    int pad[86];
    /**
     * left: Vertex index of the first barrel point, or -1 for no casing. right: Vertex index of the second barrel
     * point, or -1 to use the origin.
     */
    int left, right;
} GunCaseRec;

/**
 * View of a gun table entry giving the model indices used for muzzle effects.
 * @behavior A guns entry cast to this type by playerFireShots. Indices are -1 when the gun lacks the feature.
 */
typedef struct {
    /**
     * pad: Not accessed through this view. muzzle: Vertex index of the muzzle. pad158: Not accessed through this view.
     * sparks: Vertex index where sparks are spawned, or -1. pivot: Vertex index of the axis of the part spun to a
     * random angle on each shot, or -1. pad170: Not accessed through this view. part: Matrix index of that spun part,
     * or -1. tail: Not accessed through this view; completes the 400 byte entry.
     */
    int pad[85], muzzle, pad158[4], sparks, pivot, pad170[4], part, tail[3];
} ShotGun;

/**
 * First person view record as a shot updates it: model offsets, recoil, shake, muzzle flash and shot count.
 * @behavior The same 192 byte record as ReloadState, cast by playerFireShots. PartsState animates the values it sets.
 */
typedef struct {
    /** Animation state; see ResetGun.state. */
    int state;
    /** Seconds in the current state. */
    float timer;
    /** Not accessed through this view. */
    int pad;
    /** First person gun prop. */
    FuseOb *model;
    /**
     * pos: World muzzle position of the shot, read by gunFire. pad1c: Holds the casing barrel points (see
     * CaseFireState).
     */
    float pos[3], pad1c[6];
    /** mode: Fire mode: 0 primary, 1 secondary. empty: Dry trigger flag, not used by playerFireShots. */
    int mode, empty;
    /**
     * distance: Shift value set to offset times -200 times scale when fired. pad40: Not accessed through this view.
     * offset: Position offset of the model; Z receives the fire mode kick. recoil: Slide displacement. pad54: Not
     * accessed through this view. shake: Shake displacement, zeroed when a new shake starts. impulse: Random shake
     * velocity given by a shot. shakeTime: Weight of the shake displacement; restarted at 1 once below 0.05. flash:
     * Amplitude of the idle wobble, set to 1 by a shot.
     */
    float distance, pad40, offset[3], recoil, pad54[2], shake[3], impulse[3], shakeTime, flash;
    /**
     * pad7c: Kick stage and angles used by the part animation. sent: Set to 1 when the shot has been made. active: Not
     * accessed through this view. unka4: Not accessed through this view.
     */
    int pad7c[8], sent, active, unka4;
    /** Prop of the shooting player. */
    GcuProp *prop;
    /** Hand that fired. */
    GunFlashChr *hand;
    /**
     * fired: Shot source code handed to gunFire. player: Player index, used for statistics. count: Shots fired since
     * the last reload reset; drives the shell display of the shotgun style gun.
     */
    int fired, player, count;
    /** Rumble strength of the shot. */
    float duration;
} ShotState;

/**
 * A three float vector wrapped in a struct so it can be initialised and copied as one value.
 * @behavior Local to playerFireShots, holding the shooter's movement for the muzzle sparks.
 */
typedef struct {
    /** X, Y and Z components: current prop position minus the floats at byte 0x70. */
    float xyz[3];
} ShotVector;

/**
 * Ammo cost and view reaction of a fire mode as read when the trigger is pulled.
 * @behavior Overlays GunInfo.modes[n] in the static gun table; used by gunPlayerFire.
 */
typedef struct {
    /**
     * pad: Not accessed through this view. cost: Rounds taken by a normal shot. altCost: Rounds taken by the alternate
     * form of the request. pad2c: Not accessed through this view.
     */
    int pad[9], cost, altCost, pad2c[7];
    /**
     * recoil: Slide displacement; 40 percent of it is applied on a dry pull. pad4c: Not accessed through this view.
     * speed: Spin velocity given to the rotating part of the model. pad54: Not accessed through this view. kick: Kick
     * angle applied on a dry pull of guns 9 and 23.
     */
    float recoil, pad4c, speed, pad54[6], kick;
    /** Not accessed through this view. */
    int pad70[6];
} FireMode;

typedef struct ChrShotProp ChrShotProp;

/**
 * Character record of a computer controlled shooter: its index, kind, target and aiming data.
 * @behavior Reached through the shooting prop in gunChrFire. Owned by the character system; gunChrFire writes the aim
 * vector.
 */
typedef struct {
    /**
     * index: Character index, also used to look up its difficulty value. pad: Not accessed through this view. kind:
     * Shooter class. 2 fires from a model bone, 3 fires from its own model, others from the held gun. padc: Not
     * accessed through this view.
     */
    int index, pad, kind, padc[694];
    /** Prop being shot at, or null. */
    ChrShotProp *target;
    /** Not accessed through this view. */
    int padae8[4];
    /**
     * origin: Fallback muzzle position used when the shooter is not visible. padb04: Not accessed through this view.
     * miss: Damage reduction factor for off screen hits: damage is multiplied by 1 minus this. padb18: Not accessed
     * through this view. spread: Extra spread added to the gun's own. padb98: Not accessed through this view. aim: Unit
     * direction of the shot. The local player's shot reads the same words through a raw offset.
     */
    float origin[3], padb04[4], miss, padb18[31], spread, padb98[2], aim[3];
} ChrShooter;

/**
 * Object instance of a character prop as aiming uses it: model data, part matrices and the bone index table.
 * @behavior Owned by the prop's instance and only read.
 */
typedef struct {
    /** Model data used to find the vertex record. */
    int *base;
    /** Array of 4x4 part matrices. */
    float (*parts)[16];
    /**
     * pad: Not accessed through this view. bones: Part indices by role. Entry 5 is aimed at and entry 7 is the muzzle
     * of bone firing shooters.
     */
    int pad[21], *bones;
} ChrShotModel;

/**
 * World prop as computer controlled firing sees it, either the shooter or its target.
 * @behavior Owned by the prop system. gunChrFire reads it and may update the shooter's room.
 * @bug When deciding whether the shooter is within 2.5 units of the target, gunChrFire uses the X difference for all
 * three axes, so Y and Z separation are ignored.
 */
struct ChrShotProp {
    /**
     * pad: Not accessed through this view. kind: Prop class of a target: 8 character, 1 object aimed at with center,
     * 256 aimed half a unit above its origin. room: Room number; 0 stops firing. flags: Draw flags. 0x80 suppresses
     * bone firing, and 0x0f000000 is set when some viewport draws the prop. pad14: Not accessed through this view.
     */
    int pad[2], kind, room, flags, pad14[3];
    /** Object instance of the prop. */
    ChrShotModel *model;
    /** Not accessed through this view. */
    int pad24[3];
    /**
     * pos: World position. pad3c: Not accessed through this view. ry: Heading in degrees. pad50: Not accessed through
     * this view.
     */
    float pos[3], pad3c[4], ry, pad50[68];
    /** Character record of the prop. */
    ChrShooter *chr;
    /** Not accessed through this view. */
    int pad164[38];
    /** Offset from pos to the aim point of kind 1 targets. */
    float center[3];
};

/**
 * Vertex record of a model used for remote shots, holding muzzle points.
 * @behavior Found by stepping back from the model's first segment by its index value. Owned by the loaded model.
 */
typedef struct {
    /** Number of records between the record list start and this pointer. */
    int index;
    /** Not accessed through this view. */
    unsigned char pad[3];
    /** Number of points. */
    signed char count;
    /** Not accessed through this view. */
    int rest[16];
    /** Array of 3 float points; muzzles of the model. */
    float (*points)[3];
    /** Not accessed through this view; completes the record. */
    int end;
} RemoteSegment;

/**
 * Object instance of a prop that fires a remote shot: segment data, part matrices and muzzle flash flags.
 * @behavior Owned by the prop's instance; gunRemoteFire sets the flash bits.
 */
typedef struct {
    /** First segment pointer of the model data. */
    RemoteSegment *segment;
    /** Array of 4x4 part matrices. */
    float (*matrix)[16];
    /** Not accessed through this view. */
    unsigned char pad[284];
    /** Muzzle flash bits 0 and 1, one per barrel on the two barrel turret. */
    unsigned short flags;
} RemoteModel;

/**
 * View of a player controlling a turret, giving the aim basis and locked target.
 * @behavior Reached from the turret state through its owner; only read.
 */
typedef struct {
    /** Not accessed through this view. */
    int pad[57];
    /** up: Camera up vector used for vertical spread. side: Camera side vector used for horizontal spread. */
    float up[3], side[3];
    /** Not accessed through this view. */
    int more[144];
    /** Nonzero when a target point is locked. */
    int tracking;
    /** World point aimed at while tracking. */
    float target[3];
} RemotePlayer;

/**
 * Prop that controls a turret, reduced to its player pointer.
 * @behavior Borrowed through RemoteState.owner.
 */
typedef struct {
    /** Not accessed through this view. */
    int pad[89];
    /** Controlling player record, or null when nobody is using the turret. */
    RemotePlayer *player;
} RemoteOwner;

/**
 * Per turret firing state: owner, next barrel and flash pulses.
 * @behavior Data block of a prop of type 425, read and updated by gunRemoteFire. Also reached, unused, for other remote
 * shooters.
 */
typedef struct {
    /** Not accessed through this view. */
    int pad[24];
    /** Prop of whoever operates the turret. */
    RemoteOwner *owner;
    /** unused: Not accessed by gunRemoteFire. part: Barrel to fire next, 0 or 1. */
    int unused, part;
    /** Not accessed through this view. */
    int more[4];
    /**
     * pulse: Set to 0.8 for the barrel that just fired. spare: Not accessed through this view. active: Set to 1 when a
     * barrel fires.
     */
    float pulse[2], spare, active;
} RemoteState;

/**
 * World prop firing a shot that is simulated for other viewpoints.
 * @behavior Passed to gunRemoteFire by prop logic; owned by the prop system.
 */
typedef struct {
    /**
     * pad: Not accessed through this view. type: Prop type; 425 is the two barrel turret. unused: Not accessed through
     * this view.
     */
    int pad, type, unused[6];
    /** Object instance of the prop. */
    RemoteModel *model;
    /** Not accessed through this view. */
    int more[3];
    /**
     * pos: World position, also the sound position. spare: Not accessed through this view. angle: Heading in degrees.
     */
    float pos[3], spare[4], angle;
    /** Not accessed through this view. */
    int tail[68];
    /** Turret firing state. */
    RemoteState *state;
} RemoteProp;

/**
 * The part of a hand record that bullet creation reads: gun index and launch position.
 * @behavior A GunFlashChr cast to this type by the fire functions; npcThrowGrenade builds one on the stack.
 */
typedef struct {
    /** Gun index. */
    int type;
    /** Not accessed through this view. */
    unsigned char pad4[68];
    /** World launch position (the hand muzzle). */
    float pos[3];
    /** Not accessed through this view. */
    unsigned char pad54[28];
} NtgShot;

/**
 * Bone index table of a thrower's model, reduced to the hand part.
 * @behavior Reached through NtgOb.model; read by npcThrowGrenade.
 */
typedef struct {
    /** Not accessed through this view. */
    unsigned char pad0[24];
    /** Index of the matrix the grenade leaves from. */
    int part;
} NtgModel;

/**
 * Object instance of a grenade thrower: its part matrices and bone table.
 * @behavior Owned by the thrower's prop and only read.
 */
typedef struct {
    /** Not accessed through this view. */
    unsigned char pad0[4];
    /** Array of 64 byte part matrices. */
    unsigned char *mtx;
    /** Not accessed through this view. */
    unsigned char pad8[84];
    /** Bone index table. */
    NtgModel *model;
} NtgOb;

/**
 * First word of a thrower's character record, its character index.
 * @behavior Read by npcThrowGrenade to credit the grenade.
 */
typedef struct {
    /** Character index passed to gunFire as the shooter, despite the name. */
    int gun;
} NtgChr;

/**
 * Shooter or thrower prop as bullet creation reads it.
 * @behavior Owned by the prop system. FireEffect.owner keeps a borrowed pointer to it for the life of the bullet.
 */
typedef struct {
    /** Not accessed through this view. */
    unsigned char pad0[12];
    /** Room number given to the bullet. */
    int room;
    /** Draw flags. A grenade is thrown only when 0x80 is clear and a bit of 0x0f000000 is set. */
    unsigned int flags;
    /** Not accessed through this view. */
    unsigned char pad14[12];
    /** Object instance of the prop. */
    NtgOb *ob;
    /** Not accessed through this view. */
    unsigned char pad24[12];
    /** World position. */
    float pos[3];
    /** Not accessed through this view. */
    unsigned char pad3c[16];
    /** Heading in degrees. */
    float ry;
    /** Not accessed through this view. */
    unsigned char pad50[272];
    /** Character record of the prop. */
    NtgChr *chr;
} NtgProp;

/**
 * Bullet record as gunFire initialises it: visuals, motion, damage figures, model props, particles and ownership.
 * @behavior A slot of the bullet pool returned by bulletNew, simulated and freed by bullet.c, which declares it as
 * Bullet. Its props and particle handles are released there.
 * @note Several names differ from Bullet at the same offset, for example source is ownerKind, active is first and
 * targetSlot is the sound handle.
 */
typedef struct FireEffect {
    /** type: Bullet type. pad: Not accessed through this view; the pool list links. */
    int type, pad[2];
    /**
     * color: Red, green and blue of the bullet's effects, 0 to 1. pos: Current position. last: Previous position,
     * initially equal to pos. velocity: Movement per frame. spin: Tumble rate of thrown models; zero for others.
     */
    float color[3], pos[3], last[3], velocity[3], spin[3];
    /**
     * age: Time alive; preloaded for a charged grenade from the time it was held. damage: Damage from the fire mode.
     * force: Force value from the fire mode. tint: Secondary colour, set per bullet type for pulse weapons.
     */
    float age, damage, force, tint[3];
    /** Main prop of the projectile, created for physical projectiles. */
    GcuProp *model;
    /**
     * room: Room of the shooter at launch. source: Shot source code: 1 local player, 2 character, 3 remote view or
     * turret. player: Index of the shooter in the set named by source; -1 disowns a replaced mine. trail: Tracer or
     * pulse particle handles: [0] for other viewports, [1] for the shooter's own. flags: State counter, zeroed at
     * launch and advanced by bullet.c. timer: Zeroed at launch. pad128: Not accessed through this view; bullet.c keeps
     * a surface axis here.
     */
    int room, source, player, trail[2], flags, timer, pad128[3];
    /** extra1: Second prop of a three part mine, or null. extra2: Third prop of a three part mine, or null. */
    GcuProp *extra1, *extra2;
    /** Not written by gunFire; bullet.c stores a floor height at this offset. */
    int unused;
    /** Effect radius from the fire mode. */
    float radius;
    /**
     * hitCount: Zeroed at launch. more: Not accessed through this view; hit test data of bullet.c. trailEmitter:
     * Particle emitter, zeroed at launch. glowEmitter: Particle emitter, zeroed at launch. shotCount: Zeroed at launch.
     * active: Set to 1 so the first line test starts from the shooter.
     */
    int hitCount, more[11], trailEmitter, glowEmitter, shotCount, active;
    /** Borrowed pointer to the shooter prop. */
    NtgProp *owner;
    /**
     * sourceHitId: Prop the bullet is attached to, zeroed at launch. sourceHitSlot: Set to -1 at launch. tail: Not
     * accessed through this view. targetSlot: Sound handle, -1 when none. lockState: Zeroed at launch.
     */
    int sourceHitId, sourceHitSlot, tail[6], targetSlot, lockState;
    /** Set to 1. */
    float scale;
    /**
     * flag: 1 when the local player fired while aiming. id: Full effect marker passed by the caller; 0 for the later
     * pellets of a six pellet shot.
     */
    int flag, id;
} FireEffect;

/**
 * Character record of a shooter as bullet creation updates it: last shot data and placed mines.
 * @behavior NtgProp.chr cast to this type by gunFire. The record is owned by the character system.
 */
typedef struct {
    /**
     * pad: Not accessed through this view. clock: Seconds since the last shot, zeroed by gunFire and advanced for
     * players by gunTick. type: Bullet type of the last shot.
     */
    int pad[728], clock, type;
    /** Shooter position at the last shot. */
    float pos[3];
    /** Not accessed through this view. */
    int more[403];
    /** Remote mine bullets of this shooter. When all 20 slots are used the oldest is replaced. */
    FireEffect *mines[20];
} FireActor;

/**
 * View record of a local shot as bullet creation reads it: launch position and hold time.
 * @behavior The player's view record passed to gunFire by address; only meaningful when the source is 1.
 */
typedef struct {
    /** Not accessed through this view. */
    int pad[4];
    /** World muzzle position. */
    float pos[3];
    /** Not accessed through this view. */
    int more[31];
    /** Frames since the fire request, used to age a held grenade. */
    int tick;
} FireState;

/**
 * First person gun prop as the view reset touches it: its instance and rotation.
 * @behavior Created by gunCreatePlayerGun through gunNew and held in ResetGun.sub; deleted when the gun is put away.
 */
typedef struct {
    /** Not accessed through this view. */
    unsigned char pad0[32];
    /** Object instance, whose flags show the loaded shells. */
    GunFlashOb *ob;
    /** Not accessed through this view. */
    unsigned char pad24[36];
    /** Rotation about X of the prop, zeroed on reset. */
    int animFrame;
    /** Rotation about Y, zeroed on reset. */
    int animSpeed;
    /** Not accessed through this view. */
    unsigned char pad50[8];
    /** Rotation about Z, zeroed on reset. */
    int animBlend;
} ResetGunSub;

/**
 * First person view record of one hand: state machine, model prop, animation offsets and reload and fire bookkeeping.
 * @behavior Two are embedded in each player record. gunUpdate (assembly) drives the state; resetPlayerGun clears it.
 * ReloadState, ShotState and PartsState describe the same 192 bytes with truer types.
 * @note Many member names and int types here do not match use; several words hold floats or pointers.
 */
typedef struct {
    /**
     * 0 no gun, 1 ready, 2 lower, 3 put away, 4 awaiting creation, 5 post shot or draw wait, 6 raise, 7 and 8 reload, 9
     * to 14 shotgun reload, 15 to 17 fuse grenade, 18 and 19 after the throw.
     */
    int state;
    /** Float seconds spent in the current state. */
    int animId;
    /** Not accessed. */
    unsigned char pad8[4];
    /** First person gun prop, or null. */
    ResetGunSub *sub;
    /** Holds the fire mode and dry fire words (see ReloadState). */
    unsigned char pad10[44];
    /** Float shift value set by a shot. */
    int recoilTimer;
    /** Not used apart from being zeroed. */
    int recoilStep;
    /** Float X offset of the model. */
    int swayX;
    /** Float Y offset of the model. */
    int swayY;
    /** Float Z offset, which receives the shot kick. */
    int swayZ;
    /** Float slide recoil displacement. */
    int swayVel;
    /** Float angle of the rotating part. */
    int shellA;
    /** Float spin velocity of that part. */
    int shellB;
    /** Float X of the shake displacement. */
    int kickTimer;
    /** Float Y of the shake displacement. */
    int kickVel;
    /** Float Z of the shake displacement. */
    int kickOffset;
    /** Shake velocity vector. */
    unsigned char pad68[12];
    /** Float weight of the shake displacement. */
    int bobTimer;
    /** Float amplitude of the idle wobble. */
    int bobPhase;
    /** Kick animation stage. */
    int bobAmount;
    /** Float angle of the first hinged part. */
    int reloadTimer;
    /** Float angle of the second hinged part. */
    int reloadPhase;
    /** Float barrel hinge angle of the shotgun reload. */
    int aimTimer;
    /** First loose shell prop of the shotgun reload. */
    int aimPhase;
    /** Second loose shell prop. */
    int idleTimer;
    /** Frames since the last shot or click. */
    int idleDelay;
    /** Frames since the fire request, or -1. */
    int reloadAnim;
    /** 1 when no shot is pending; 0 from a fire request until the shot. */
    int fireReady;
    /** Trigger pulled flag, zeroed by the reload reset. */
    int reloadStage;
    /** Delayed casing already ejected. */
    int reloadDone;
    /** Shooter prop, hand, shot source and player of the pending shot. */
    unsigned char pada8[16];
    /** Shots fired since the reload reset. */
    int shellsLoaded;
    /** Float rumble strength. */
    int ejectTimer;
} ResetGun;

/**
 * Hand record seen only for its shot timer during a view reset.
 * @behavior A hand cast to this type by resetPlayerGun.
 */
typedef struct {
    /** Not accessed through this view. */
    unsigned char pad0[68];
    /** Frames since the last shot; set to 1000 so the gun may fire at once. */
    int shotTimer;
} ResetGunOwner;

/**
 * First person view record as the part animation integrates it: offsets, recoil, spin, shake, kick angles and rumble.
 * @behavior The same record as ResetGun and ShotState, updated each frame by gunUpdateParts.
 */
typedef struct {
    /** State, state time and an unused word. */
    int pad[3];
    /** First person gun prop. */
    FuseOb *model;
    /** pad10: Not accessed through this view. mode: Fire mode whose PartsMode values apply. empty: Dry trigger flag. */
    int pad10[9], mode, empty;
    /**
     * shift: Value damped each frame; set by a shot. pad40: Not accessed through this view. offset: Position offset
     * added to the model. recoil: Slide displacement along the model's Z axis. angle: Rotation in degrees of the first
     * animated part. spin: Degrees per frame added to angle.
     */
    float shift, pad40, offset[3], recoil, angle, spin;
    /**
     * drift: Shake displacement. velocity: Shake velocity. weight: Factor on drift when placing the model. shake: Idle
     * wobble amplitude.
     */
    float drift[3], velocity[3], weight, shake;
    /** Kick stage: 0 idle, 1 kicking, 2 returning. */
    int phase;
    /** kick: Angle of the first hinged part, in degrees. returnAngle: Angle of the second hinged part, in degrees. */
    float kick, returnAngle;
    /**
     * pad88: Not accessed through this view. tick: Frames since the fire request, or -1; the shot is made once it
     * reaches the gun's delay. fired: Nonzero once the pending shot has been made. pada0: Not accessed through this
     * view. ejected: Set once the delayed casing has been thrown. pada8: Not accessed through this view.
     */
    int pad88[4], tick, fired, pada0, ejected, pada8[5];
    /** Rumble strength; above 0.1 it is sent to the pad and decays. */
    float rumble;
} PartsState;

/**
 * Damping and kick animation constants of one fire mode.
 * @behavior Overlays GunInfo.modes[n] in the static gun table; read by gunUpdateParts.
 */
typedef struct {
    /** Not accessed through this view. */
    int pad[17];
    /**
     * damp: Per frame factor on shift and offset. speed: Slide speed of the delayed casing gun; the same word as the
     * shot recoil. decay: Per frame base of the recoil decay. pad50: Not accessed through this view. spinDecay: Per
     * frame factor on spin. strength: Amplitude scale of the idle wobble. shakeDecay: Per frame factor on the wobble
     * amplitude. pad60: Not accessed through this view. weightDecay: Per frame factor on the shake weight.
     */
    float damp, speed, decay, pad50, spinDecay, strength, shakeDecay, pad60, weightDecay;
    /**
     * kickSpeed: Degrees per frame of the first hinged part; the sign gives the direction. kickLimit: Angle at which
     * the first part stops. kickDecay: Base of its decay when not kicking. returnSpeed: Degrees per frame of the second
     * hinged part. returnLimit: Angle at which the second part stops. returnDecay: Base of its decay. pad80: Not
     * accessed through this view. rumbleDecay: Per frame factor on rumble.
     */
    float kickSpeed, kickLimit, kickDecay, returnSpeed, returnLimit, returnDecay, pad80, rumbleDecay;
} PartsMode;

/**
 * View of a gun table entry giving the animation constants, the animated parts and the shot timing.
 * @behavior The guns table cast to this type by gunUpdateParts. Indices are -1 when a part is absent.
 */
typedef struct {
    /** Not accessed through this view. */
    int pad[13];
    /** Animation constants of the two fire modes. */
    PartsMode modes[2];
    /**
     * pad144: Casing scatter, strength and vertex indices, read through other views. pivot: Vertex indices of the
     * rotation axes of the parts. matrix: Part matrix indices: [0] the slide, [1] to [3] the parts turning about pivot
     * [0] to [2]. pad180: Matrix index of the part spun on each shot (ShotGun.part). delay: Frames from the fire
     * request to the shot (GunInfo.shotDelay). stages: Number of kick stages (GunInfo.flag). pad18c: Reload delay word,
     * not used by the animation.
     */
    int pad144[7], pivot[4], matrix[4], pad180, delay, stages, pad18c;
} PartsInfo;

/**
 * View record reduced to the first person gun prop, for placing fuse sparks.
 * @behavior Passed to updateFuse by the grenade states of gunUpdate.
 */
typedef struct {
    /** Not accessed through this view. */
    unsigned char pad0[12];
    /** First person gun prop whose first two vertices mark the fuse ends. */
    FuseOb *ob;
} FuseGun;

/**
 * View of the current player giving its index and view matrix.
 * @behavior The currentplayer record cast to this type by updateFuse.
 */
typedef struct {
    /** Player number, used to limit the sparks to that viewport. */
    int index;
    /** Not accessed through this view. */
    unsigned char pad4[1768];
    /** Matrix that transforms view model points to world space. */
    float *mtx;
} FusePlayer;

/**
 * Hand record as model setup uses it: gun index, clips and hand held prop.
 * @behavior The same memory as GunFlashChr. gunChrUpdate and gunCreatePlayerGun delete and recreate the prop when the
 * gun changes.
 */
typedef struct {
    /** Gun index, or -1. */
    int type;
    /** Loaded rounds by ammo type, zeroed when a player's gun is created. */
    int clip[15];
    /** Owned hand held gun prop, or null. */
    GcuProp *prop;
} GcuHand;

/**
 * Attachment points of a character model for the two hands.
 * @behavior Reached through the owner's object instance.
 */
typedef struct {
    /** Not accessed through this view. */
    unsigned char pad0[24];
    /** Part index the left gun is attached to. */
    int left;
    /** Part index the right gun is attached to. */
    int right;
} GcuSub;

/**
 * Object instance of a character, reduced to its attachment table.
 * @behavior Passed to propSetAttached when a gun prop is fixed to a hand.
 */
typedef struct {
    /** Not accessed through this view. */
    unsigned char pad0[92];
    /** Part index table of the model. */
    GcuSub *sub;
} GcuObj;

/**
 * Character prop reduced to its position.
 * @behavior Borrowed through GcuChr.prop and copied into new gun props.
 */
typedef struct {
    /** Not accessed through this view. */
    unsigned char pad0[48];
    /** World position of the prop. */
    float pos[3];
} GcuPos;

/**
 * Character record as model setup uses it: selected combo, both hands and the world prop.
 * @behavior A view of the same record as GunChr.
 */
typedef struct {
    /** Not accessed through this view. */
    unsigned char pad0[260];
    /** Selected combo, which decides the gun models of both hands. */
    int combo;
    /** Not accessed through this view. */
    int pendingCombo;
    /** Left hand. */
    GcuHand left;
    /** Rest of the left hand record. */
    unsigned char padl[108 - 68];
    /** Right hand. */
    GcuHand right;
    /** Not accessed through this view. */
    unsigned char padr[3020 - 376 - 68];
    /** Character's world prop. */
    GcuPos *prop;
} GcuChr;

/**
 * Character prop that carries gun models.
 * @behavior Passed to gunChrUpdate and read through CpgPlayer.prop; owned by the prop system.
 */
typedef struct {
    /** Not accessed through this view. */
    unsigned char pad0[32];
    /** Object instance the guns are attached to. */
    GcuObj *obj;
    /** Not accessed through this view. */
    unsigned char pad24[12];
    /** x: World X position. y: World Y position. z: World Z position. */
    float x, y, z;
    /** Not accessed through this view. */
    unsigned char pad3c[352 - 60];
    /** Character record of the prop. */
    GcuChr *chr;
} GcuOwner;

/**
 * Gun table entry reduced to its model numbers, with the 400 byte stride.
 * @behavior The guns table cast to this type by gunChrUpdate.
 */
typedef struct {
    /** First person model number, despite the name; not read through this view. */
    int state;
    /** Hand held model number given to propNew. */
    int model;
    /** Not accessed through this view. */
    unsigned char pad8[392];
} GcuGun;

/**
 * First person gun prop as it is set up after creation.
 * @behavior Returned by gunNew in gunCreatePlayerGun and stored in the view record.
 */
typedef struct {
    /** Not accessed through this view. */
    unsigned char pad0[12];
    /** Private view room, 201 plus the player index. */
    int room;
    /** Draw flags; 0x40000000 is set on creation. */
    unsigned int flags;
    /** Not accessed through this view. */
    unsigned char pad14[12];
    /** Object instance, started on animation 1. */
    void *inst;
    /** Not accessed through this view. */
    unsigned char pad24[100];
    /** Set to 2. */
    int meshMode;
    /** Set to 2. */
    int meshModeNext;
} CpgOb;

/**
 * Current player view used to create a first person gun and set the field of view.
 * @behavior The currentplayer record cast to this type by gunCreatePlayerGun.
 */
typedef struct {
    /** Player number. */
    int index;
    /** Not accessed through this view. */
    unsigned char pad4[16];
    /** Player state bits; bit 1 (2) is the aiming mode. */
    unsigned int flags;
    /** Not accessed through this view. */
    unsigned char pad18[240];
    /** The word at byte 0x108: set to the gun's fov1 while aiming, otherwise to 60. */
    float fov;
    /** Set to the gun's fov1, then replaced by the previous fov word when not aiming. */
    float fov1;
    /** Set to the gun's fov2. */
    float fov2;
    /** Not accessed through this view. */
    unsigned char pad114[108];
    /** Player's character prop. */
    GcuOwner *prop;
} CpgPlayer;

/**
 * Gun table entry as gun creation reads it: both model numbers and the zoom values.
 * @behavior A guns entry cast to this type by gunCreatePlayerGun.
 */
typedef struct {
    /** First person model number given to gunNew. */
    int obj;
    /** Hand held model number given to propNew. */
    int model;
    /** Not accessed through this view. */
    unsigned char pad8[36];
    /** First zoom field of view in degrees. */
    float fov1;
    /** Second zoom field of view in degrees. */
    float fov2;
} CpgInfo;

/**
 * Current player view used by gunTick for weapon switching, walk bob and the two view records.
 * @behavior The currentplayer record cast to this type each frame; owned by the player system.
 */
typedef struct {
    /** Player number, used to read the pad. */
    int index;
    /** Not accessed through this view. */
    unsigned char pad4[56];
    /** next: Button mask that selects the next weapon. prev: Button mask that selects the previous weapon. */
    int next, prev;
    /** Not accessed through this view. */
    unsigned char pad44[296 - 68];
    /** Player state; 4, 6 and 7 block weapon switching. */
    int state;
    /** Not accessed through this view. */
    unsigned char pad12c[40];
    /** Divisor of the bob rate and size; the phase advances only when positive. */
    int speed;
    /** Not accessed through this view. */
    unsigned char pad158[36];
    /** Walking amount that drives the bob. */
    float stride;
    /** Player's prop. */
    GunProp *prop;
    /** Not accessed through this view. */
    int reserved184;
    /**
     * phase: Bob cycle position, one unit per full turn. sway: Side to side bob, from the sine of the phase. bob:
     * Second bob component at twice the phase rate.
     */
    float phase, sway, bob;
    /** Cleared to 0 every frame by gunTick. */
    float recoilPitch;
    /** left: Left hand view record. right: Right hand view record. */
    ResetGun left, right;
} TickPlayer;

#endif
