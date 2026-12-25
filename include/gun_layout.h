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
typedef struct GunInfo {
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
 * The character record as the gun and bullet code name it; chr_layout.h declares the fields.
 * @behavior Allocated by the character system. The gun code updates it on switching, firing, reloading and pickups, and
 * computer shooters aim through it.
 */
typedef CnChr GunChr;

/**
 * The player record as the gun, casing, bullet and turret code name it; player_layout.h declares the fields.
 * @behavior Allocated by the player module and owned by the game. currentplayer points into the players array.
 */
typedef PlayerRecord GunPlayer;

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
