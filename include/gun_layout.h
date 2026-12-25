#ifndef GUN_LAYOUT_H
#define GUN_LAYOUT_H

#include "prop_layout.h"
#include "player_layout.h"
#include "ob_layout.h"

struct Bullet;

/**
 * The parameters of one of a gun's two fire modes, 136 bytes.
 * @behavior Embedded twice in GunInfo. Read when the trigger is pulled, when a shot and its bullets are made, when its
 * sounds play and each frame by the view model animation. Static table data.
 */
typedef struct {
    /** Bullet type. Type 4 makes a player fire six pellets and type 9 three. */
    int type;
    /** Prop model number of the ejected casing, or -1 for none. */
    int casing;
    /** Minimum frames between remote shots: [0] for a first shot and [1] for a repeated one. */
    int delay[2];
    /**
     * ricochetChance: Ricochet chance copied to the bullet. damage: Damage copied to the bullet. glassDamage: Damage to
     * glass panes copied to the bullet.
     */
    float ricochetChance, damage, glassDamage;
    /** speed: Bullet speed. spread: Half range of the random deviation added to the direction. */
    float speed, spread;
    /** cost: Rounds taken by a normal shot. altCost: Rounds taken by the alternate form of the request. */
    int cost, altCost;
    /**
     * shot: Sound of a shot, or -1. alternateShot: Sound used while the gun sounds cheat is active, or -1. echo: Delayed
     * second sound, or -1.
     */
    int shot, alternateShot, echo;
    /**
     * offset: Backward kick placed on the model's Z offset when fired. scale: Factor that, with offset times -200, sets
     * the model's shift value after a shot.
     */
    float offset, scale;
    /** Not read by the gun code; the gun table holds values from 0 to 2 here. */
    float pad;
    /**
     * damp: Per frame factor on shift and offset. recoil: Slide displacement applied when fired, also the slide speed of
     * the delayed casing gun; 40 percent of it is applied on a dry pull. decay: Per frame base of the recoil decay.
     */
    float damp, recoil, decay;
    /**
     * spinSpeed: Spin velocity given to the rotating part of the model. spinDecay: Per frame factor on it. strength:
     * Amplitude scale of the idle wobble. wobbleDecay: Per frame factor on the wobble amplitude.
     */
    float spinSpeed, spinDecay, strength, wobbleDecay;
    /** shake: Strength of the random shake impulse of a shot. weightDecay: Per frame factor on the shake weight. */
    float shake, weightDecay;
    /**
     * kickSpeed: Degrees per frame of the first hinged part; the sign gives the direction. kickLimit: Angle at which the
     * first part stops, also the angle applied on a dry pull of guns 9 and 23. kickDecay: Base of its decay when not
     * kicking. returnSpeed: Degrees per frame of the second hinged part. returnLimit: Angle at which the second part
     * stops. returnDecay: Base of its decay.
     */
    float kickSpeed, kickLimit, kickDecay, returnSpeed, returnLimit, returnDecay;
    /** rumble: Rumble strength set on the view when fired. rumbleDecay: Per frame factor on rumble. */
    float rumble, rumbleDecay;
} GunMode;

/**
 * One 400 byte entry of the gun table: models, ammo, zoom values, two fire modes, model indices and shot timing.
 * @behavior The static guns array, indexed by gun number. Read only.
 */
typedef struct {
    /** object: Model number of the first person gun. model: Model number of the hand held gun. */
    int object, model;
    /** prop: Prop number of the weapon pickup. pickup: Prop number of its ammunition pickup. */
    int prop, pickup;
    /** Ammo type, indexing clips, reserves and ammoinfo. */
    int ammotype;
    /**
     * Rounds per clip. 0 means no reload, with shots taken from the reserve; -1 means a reload action that keeps the
     * ammo in the reserve.
     */
    int clipsize;
    /** quantity: Rounds given by a pickup. flags: Weapon flags read by the AI and pickup code. */
    int quantity, flags;
    /**
     * Resting position of the first person model: X (negated for the left hand), Y and Z. gunUpdate adds the
     * player's sway, bob2 and recoilPitch to it each frame.
     */
    float viewPosition[3];
    /** fov1: First zoom field of view in degrees. fov2: Second zoom field of view in degrees. */
    float fov1, fov2;
    /** Primary and secondary fire modes. */
    GunMode modes[2];
    /**
     * spread: Casing ejection velocity in the casing's local frame, randomised per component. scale: Factor on the barrel
     * vector for the forward part of that velocity.
     */
    float spread[3], scale;
    /**
     * muzzle: Vertex index of the muzzle, or -1. caseVertexA: Vertex index of the first casing barrel point, or -1 for no
     * casing. caseVertexB: Vertex index of the second, or -1 to use the origin.
     */
    int muzzle, caseVertexA, caseVertexB;
    /**
     * Vertex indices of the rotation axes of the animated parts, -1 when absent. Entry 2 is also where sparks are
     * spawned and entry 3 the axis of the part spun on each shot.
     */
    int pivot[4];
    /** Part matrix indices: [0] the slide, [1] to [3] the parts turning about pivot [0] to [2]. */
    int matrix[4];
    /** Matrix index of the part spun to a random angle on each shot, or -1. */
    int spinPart;
    /**
     * shotDelay: Frames between the trigger and the shot; 0 or less fires at once. stages: Number of kick animation
     * stages; nonzero starts the kick animation on a fire request.
     */
    int shotDelay, stages;
    /** Frames after a fire request before a reload may start. */
    int reloadDelay;
} GunInfo;

/**
 * One hand of an armed character: gun, loaded rounds, model prop, shot timer, muzzle and casing points.
 * @behavior Embedded twice in GunChr. Kept up by gunChrUpdate, gunCreatePlayerGun and the reload code; read when the
 * hand fires. npcThrowGrenade builds a partial one on the stack.
 * @hazard prop is null or stale when the hand holds no model, so it MUST be checked or known valid before the muzzle
 * flash is touched.
 */
typedef struct {
    /** Gun index into guns, or -1 for no gun. */
    int type;
    /** Rounds loaded, indexed by ammo type. */
    int clip[15];
    /** Owned hand held gun prop, or null. */
    Prop *prop;
    /** Frames since the hand last fired; reset to 0 by a shot. */
    int shotTimer;
    /** World position of the muzzle, set when the hand fires and used as the start of bullets and particles. */
    float muzzle[3];
    /**
     * caseA: World position where a casing appears. caseB: Second point giving the ejection direction. fireCartridges
     * writes them and addCartridge reads them for a remote shooter.
     */
    float caseA[3], caseB[3];
} GunHandState;

typedef struct GunChr GunChr;

/**
 * First person view record of one hand: state machine, model prop, animation offsets and reload and fire bookkeeping.
 * @behavior Two are embedded in each player record at bytes 408 and 600. gunUpdate drives the state and
 * resetPlayerGun clears it.
 */
typedef struct {
    /**
     * 0 no gun, 1 ready, 2 lower, 3 put away, 4 awaiting creation, 5 post shot or draw wait, 6 raise, 7 and 8 reload, 9
     * to 14 shotgun reload, 15 to 17 fuse grenade, 18 and 19 after the throw.
     */
    int state;
    /** Seconds spent in the current state. */
    float timer;
    int pad;
    /** First person gun prop, or null. */
    Prop *model;
    /** World muzzle position of the shot, read by gunFire. */
    float pos[3];
    /**
     * caseA: World position of the ejection port, computed by fireCartridges. caseB: Second world point giving the
     * ejection direction.
     */
    float caseA[3], caseB[3];
    /** mode: Fire mode of the pending shot: 0 primary, 1 secondary. empty: Nonzero for a dry or alternate pull. */
    int mode, empty;
    /** Shift value set to offset times -200 times scale when fired and damped each frame. */
    float shift;
    /** Roll amplitude of the walking sway, rerolled by gunUpdate once per wave; zeroed on a view reset. */
    float recoilStep;
    /** Position offset added to the model; Z receives the fire mode kick. */
    float offset[3];
    /** recoil: Slide displacement along the model's Z axis. angle: Rotation in degrees of the first animated part. */
    float recoil, angle;
    /** Degrees per frame added to angle. */
    float spin;
    /** shake: Shake displacement. shakeVelocity: Shake velocity given by a shot. */
    float shake[3], shakeVelocity[3];
    /** shakeWeight: Factor on shake when placing the model. wobble: Amplitude of the idle wobble. */
    float shakeWeight, wobble;
    /** Kick stage: 0 idle, 1 kicking, 2 returning. */
    int kickStage;
    /** kick: Angle of the first hinged part, in degrees. returnAngle: Angle of the second hinged part, in degrees. */
    float kick, returnAngle;
    /** Barrel hinge angle in degrees of the shotgun style gun. */
    float barrelAngle;
    /** firstShell: Loose shell prop during the shotgun reload, or null. secondShell: The other one, or null. */
    Prop *firstShell, *secondShell;
    /**
     * tick: Frames since the last shot or empty click. delay: Frames since the fire request, or -1. shotIssued: Cleared
     * by a fire request and set when the shot is made. active: Set to 1 by a fire request. casingDone: Set once the
     * delayed casing has been thrown.
     */
    int tick, delay, shotIssued, active, casingDone;
    /** Prop of the shooting player. */
    Prop *prop;
    /** Hand that fires. */
    GunHandState *hand;
    /**
     * source: Shot source code handed to gunFire; 1 for the local player. player: Player index of the shooter. count:
     * Shots fired since the reload reset; drives the shell display of the shotgun style gun.
     */
    int source, player, count;
    /** Rumble strength; above 0.1 it is sent to the pad and decays. */
    float rumble;
} GunViewState;

/**
 * One 1820 byte player record as the gun, casing, bullet and turret code use it.
 * @behavior Allocated by the player module and owned by the game. currentplayer points into the players array. Other
 * modules declare their own views of the same bytes.
 */
typedef struct {
    /** Player number, used for the pad, viewport mask and private gun room (201 plus index). */
    int index;
    /** Screen rectangle of the player's view. */
    int screenRect[4];
    /** Player state bits. Bit 1 (2) is the aiming mode that tightens spread and marks bullets. */
    int viewFlags;
    /** Profile control settings, or null. Gun code also reads word 22, the automatic weapon switch setting. */
    PscConfig *prefs;
    /** Live button mapping; values 8 and 9 select the next and previous weapon. */
    PscControls controls;
    /**
     * height: Standing height. minimum: Lowest eye drop. eye: Eye drop. eyeHeight: Eye height. rest: Rest height. bob:
     * View bob. bobPhase: Bob phase. radius: Collision radius, passed to the room search. speed: Move speed.
     */
    float height, minimum, eye, eyeHeight, rest, bob, bobPhase, radius, speed;
    /** origin: Feet position. eyePos: Eye position. up: Up vector. dir: Four direction vectors. */
    float origin[3], eyePos[3], up[3], dir[4][3];
    int pad;
    /** camUp: Camera up vector, used for spread. camSide: Camera side vector. */
    float camUp[3], camSide[3];
    int pad2[2];
    /**
     * fov: Field of view angles in degrees: [0] current vertical, gunGfx draws no gun below 13.5; [1] the target; [2]
     * and [3] the two zooms of the held gun. turn: View angles; [0] is the heading and [2] the pitch.
     */
    float fov[4], turn[4];
    /** Frame step stored by the last player tick. */
    int frameStep;
    /** Movement state: 0 normal, 2 airborne, 4 dead. 4, 6 and 7 block weapon switching. */
    int moveState;
    /** drift: Rest of the movement values. scale: Scale triple. delta: Four movement deltas. */
    float drift[3], scale[3], delta[4];
    /** Frame step of the tick before last, the divisor of the bob rate and size. */
    int previousFrameStep;
    /** motion: Previous feet and eye positions. previousTurn: Previous view angles. */
    float motion[6], previousTurn[3];
    /** Walking amount that drives the gun bob. */
    float stride;
    /** prop: The player's prop. sky: The player's sky prop, or null. */
    Prop *prop, *sky;
    /**
     * bobCycle: Bob cycle position, one unit per turn. sway: Side to side bob. bob2: Second bob component at twice the
     * rate. recoilPitch: Cleared every frame by gunTick.
     */
    float bobCycle, sway, bob2, recoilPitch;
    /** left: Left hand view record. right: Right hand view record. */
    GunViewState left, right;
    /** Player flags, cleared at restart; a shot stores 60. */
    int flags;
    /** Current room. */
    int room;
    int pad3;
    /** Four smoothed look values. */
    float look[4];
    /** Auto aim records for 108 characters. */
    int (*targets)[3];
    /** Cleared at restart. */
    int moving;
    /** Nonzero while a target point is locked. */
    int aimLocked;
    /** World point aimed at while locked. */
    float aimTarget[3];
    int pad4[10];
    /** Previous camera position. */
    float previousCamera[3];
    /** camRoom: Camera room. previousCamRoom: Previous one. camTarget: Camera target prop. previousCamTarget: Its last. */
    int camRoom, previousCamRoom, camTarget, previousCamTarget;
    int pad5[212];
    /** Cleared at restart. */
    float rotation[3];
    /** Matrix that transforms view model points to world space. */
    float *viewMtx;
    /** Controller vibration values set by damage and landings. */
    float vibration[4];
    int pad6[7];
} GunPlayer;

/**
 * One 4624 byte character record, player or computer, as the gun code and bullet code use it.
 * @behavior Allocated by the character system. The gun code updates it on switching, firing, reloading and pickups, and
 * computer shooters aim through it.
 */
struct GunChr {
    /** Character index, also the player number for players. */
    int index;
    /** type: Character type. head: Head number. */
    short type, head;
    /** Shooter class: 2 fires from a model bone, 3 fires from its own model, others from the held gun. */
    int kind;
    /** Passed to closestpad on respawn. */
    int closestPad;
    /** Character name string. */
    char *name;
    /** colour: Team or player colour. team: Team number. */
    int colour, team;
    int pad;
    /** Kill counts per victim. */
    short kills[108];
    /** Score. */
    int score;
    int pad2[2];
    /** Selected entry of guncombos; 0 is the empty hand. */
    int combo;
    /** Combo whose guns are currently in the hands. It catches up with combo once the old gun has been put away. */
    int pendingCombo;
    /** left: Left hand. right: Right hand. */
    GunHandState left, right;
    /** Nonzero disables the left hand, and with game flag 0x800 the right hand as well. */
    int flags;
    /** One word per combo; nonzero when the character owns it. */
    int inventory[33];
    /** Reserve rounds indexed by ammo type, not counting those in the clips. */
    int ammo[15];
    /** curPad: Navigation pad the character is at, or -1. nextPad: Destination pad of the route, or -1. */
    int curPad, nextPad;
    /** Room route used as a stack of link indices. */
    int route[250];
    /** Entries left on route. */
    int routeSteps;
    /** Hall route used as a stack of link indices. */
    int hallRoute[250];
    /** Entries left on hallRoute. */
    int hallSteps;
    /** Ambush or trigger pad. */
    int ambushPad;
    /** Dot product limit of the view cone. */
    float viewConeDot;
    /** AI state flags. */
    unsigned int stateFlags;
    /** animFlags: Movement and animation bits; 0x10 is weapon raised. previousAnimFlags: Those of the last update. */
    int animFlags, previousAnimFlags;
    /** behavior: AI state bits. prevBehavior: State before the last change. queuedBehavior: State after sleeping. */
    int behavior, prevBehavior, queuedBehavior;
    /** stateId: Step within the current state. stateTime: State counter. */
    int stateId, stateTime;
    /** Debug name of the current state. */
    char stateName[52];
    /** Prop being fought or shot at, or null. */
    Prop *target;
    int pad3[4];
    /** Fallback muzzle position used when the shooter is not visible; also the trace start of its bullets. */
    float origin[3];
    int pad4[4];
    /** Damage reduction factor for off screen hits: damage is multiplied by 1 minus this. */
    float miss;
    int pad5[18];
    /** Seconds since the last shot, zeroed by gunFire and advanced for players by gunTick. */
    float shotClock;
    /** Bullet type of the last shot. */
    int shotType;
    /** Shooter position at the last shot. */
    float shotPos[3];
    /** Position of the last type 10 to 13 or 17 to 19 bullet, stored by bulletTick; zeroed once shotClock passes 0.6. */
    float clearedAfterShot[3];
    /** Bullet type bulletTick stores with that position. */
    int bulletType;
    int pad6[4];
    /** Extra spread added to the gun's own. */
    float spread;
    /** aimPitch: Aim pitch in degrees. facing: Copy of the prop's heading in degrees. */
    float aimPitch, facing;
    /** Unit direction of the shot. The local player's shot reads it too. */
    float aim[3];
    int pad7[8];
    /** The character's own prop. */
    Prop *prop;
    int pad8[380];
    /** Remote mine bullets placed by the character, or 0 for a free slot. */
    struct Bullet *mines[20];
};

/** The gun headers name of a hand record. */
typedef GunHandState GunFlashChr;
/** The character whose weapon state is queried; in gunGetBulletType it is instead a view record. */
typedef GunChr GunHand;
/** Entry of the chrinfo array walked by chrgunTick. */
typedef GunChr GunChrEntry;
/** Player record the zoom values are written into. */
typedef GunPlayer GunZoomPlayer;
/** The player record behind the currentplayer global. */
typedef GunPlayer GunCurrentPlayer;
/** A character prop. */
typedef Prop GunProp;
/** The character prop that carries gun models. */
typedef Prop GcuOwner;
/** A computer controlled shooter or its target. */
typedef Prop ChrShotProp;
/** A remotely operated prop that fires. */
typedef Prop RemoteProp;
/** A shooter or grenade thrower prop. */
typedef Prop NtgProp;

/**
 * One selectable weapon setup: its strength rank and the guns held in each hand.
 * @behavior Entries of the static guncombos table, indexed by combo number; 0 is the empty hand. Field width is int in
 * the US 1.1 build and short otherwise.
 */
typedef struct {
#ifdef VERSION_US_1_1
    /** rank: Strength order; a lower value is stronger. left: Gun index of the left hand, or -1. */
    int rank, left;
    /** right: Gun index of the right hand, or -1. name: Text pointer of the display name, read by menu and pickup code. */
    int right, name;
#else
    /** rank: Strength order; a lower value is stronger. left: Gun index of the left hand, or -1. */
    short rank, left;
    /** right: Gun index of the right hand, or -1. name: String id of the display name, read by menu and pickup code. */
    short right, name;
#endif
} ComboPair;

/**
 * Per ammo type limit on carried rounds.
 * @behavior Entries of the static ammoinfo table, indexed by ammo type.
 */
typedef struct {
    /** Most rounds that may be carried, clip and reserve together. */
    int max;
    /** Ammo icon texture name word, used by the HUD and not by the gun code. */
    int icon;
} AmmoInfo;

/**
 * A three float vector wrapped in a struct so it can be initialised and copied as one value.
 * @behavior Local to playerFireShots, holding the shooter's movement for the muzzle sparks.
 */
typedef struct {
    /** X, Y and Z components: current prop position minus previousPos. */
    float xyz[3];
} ShotVector;

#endif
