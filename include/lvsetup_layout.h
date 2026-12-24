#ifndef LVSETUP_LAYOUT_H
#define LVSETUP_LAYOUT_H

/**
 * View of the game settings with the active team flags, used when preloading a tile set level.
 * @behavior lvTileSetLevelPreload casts curgameparms to this type to preload a team base prop only for teams taking
 * part.
 */
typedef struct {
    /** Settings not accessed through this view. */
    unsigned char pad00[72];
    /** Game type; the preload code reads it from curgameparms directly, not through this type. */
    int gametype;
    /** Settings not accessed through this view. */
    unsigned char pad4c[24];
    /** One flag per team 1 to 4, nonzero when the team takes part (GameGameParms.active). */
    unsigned char teams[4];
} LvTsParms;

/**
 * The level setup block as it is built at run time for a map maker level.
 * @behavior The block is setup_tileset. lvAllocTileSetSetup clears all 112 bytes, counts the items of the loaded tiles
 * and allocates the two arrays from the level heap; lvCreateTileSetSetup fills them. The same block is then read as
 * LvPreSetup, player StartLevel and SpawnLevel.
 */
typedef struct {
    /** Setup words before the pickup array; cleared. */
    unsigned char pad0[16];
    /** Pickup records of 48 bytes each (LvPreB), or null when there are none. */
    void *props;
    /** Number of pickup records. */
    int numprops;
    /** Setup words between the two arrays; cleared. */
    unsigned char pad18[8];
    /** Spawn point records of 16 bytes each (SpawnPad), or null. */
    void *extrefs;
    /** Number of spawn point records. */
    int numextrefs;
    /** Rest of the setup block; cleared. */
    unsigned char pad28[72];
} LvTileSetSetup;

/**
 * Header of a map maker tile's pad file, with its pad records following.
 * @behavior tilepaddata keeps the preloaded pad file of each tile type. lvCreateTileSetSetup finds an item's pad in it,
 * and padAddTilePads reads the same data to add the pads and links.
 * @hazard lvCreateTileSetSetup ends the program with exit(-1) when an item names a pad that the file does not have.
 */
typedef struct {
    /** Not accessed by the code that reads pad files. */
    int unknown;
    /** Number of pad records. */
    int count;
    /** Number of links that follow the pads. */
    int pad;
    /**
     * One 28-byte pad record of a tile pad file, seen for its reference number.
     * @behavior The position of the matching record in the array, added to the tile's first pad reference (from 1001),
     * gives the level pad reference of the item.
     */
    /** The pad records, 28 bytes each. */
    struct {
        /** Pad reference within the tile that map items name. */
        int id;
        /** Flags, room, position and heading, read by padAddTilePads through its pad type. */
        int rest[6];
    } pads[0];
} TilePads;

/**
 * View of a 400-byte gun definition with the pickup props and ammunition of the gun.
 * @behavior guns is a static table; level setup code reads it to turn a chosen weapon set slot into pickups. Nothing is
 * written through this view.
 */
typedef struct {
    /** Gun data not accessed through this view. */
    int pad00;
    /** Gun data not accessed through this view. */
    int pad04;
    /** Prop number of the weapon. */
    int prop;
    /** Prop number of its ammunition pickup. */
    int pickup;
    /**
     * ammo: Ammunition type index. pad14: Not accessed through this view. quantity: Rounds given by a pickup; doubled
     * when the other gun of the pair uses the same ammunition type.
     */
    int ammo, pad14, quantity;
    /** Rest of the record; keeps the stride at 400 bytes. */
    unsigned char pad1c[372];
} LvGun;

/**
 * One 24-byte character entry of a level setup, used as a Last Stand wave spawn.
 * @behavior lvGetRandomLastStandNPC collects the entries of one group and returns one whose pad no active character is
 * on; the enemy code reads it as StandNPC and PatrolInfo. The entry lives in the static level setup.
 */
typedef struct {
    /** Pad reference where the character appears. */
    int extref;
    /** Character type, flags and weapon words, read through StandNPC. */
    unsigned char pad04[16];
    /** Spawn group number. */
    int group;
} LastStandSpawn;

/**
 * View of a level setup with its character entry list.
 * @behavior Returned by lvGetLevelSetup; only lvGetRandomLastStandNPC uses this view. The list is the same one story
 * setups use for characters.
 */
typedef struct {
    /** Setup data not accessed through this view. */
    unsigned char pad00[40];
    /** Array of character entries. */
    LastStandSpawn *spawns;
    /** Number of entries; 0 gives no spawn. */
    int count;
} LastStandLevel;

/**
 * View of a 4624-byte character record with the pad it occupies.
 * @behavior The spawn pickers scan chrinfo through this type so that they do not place a character on an occupied pad.
 */
typedef struct {
    /** Character data not accessed through this view. */
    unsigned char pad00[680];
    /** Pad number the character is on. */
    int curpad;
    /** Character data not accessed through this view. */
    unsigned char pad2ac[2032];
    /** Nonzero while the record is in play; checked by the Last Stand picker. */
    int active;
    /** Rest of the record. */
    unsigned char padaa0[1904];
} LastStandCharacter;

/**
 * One spawn point of a level setup: when it exists and who may use it.
 * @behavior The entries live in the level setup table, or are generated for map maker levels. lvLevelSetPadNumbers
 * fills padnum before lvGetRandomPad reads them.
 */
typedef struct {
    /** Game type and difficulty create bits (lvCheckCreateFlags; 0x200 for challenges). */
    unsigned int flags;
    /** Pad reference of the point; read through LvSetupExtref, not through this type. */
    int unused;
    /** Who may spawn: bit 1 computer characters, bit 2 players, bits 4 to 32 teams 1 to 4. */
    int mask;
    /** Level pad number resolved from the reference. */
    int padnum;
} SpawnPad;

/**
 * View of a level setup with its spawn point list.
 * @behavior lvGetRandomPad gets it from lvGetLevelSetup; with no setup or an empty list any pad is chosen at random.
 */
typedef struct {
    /** Setup data not accessed through this view. */
    unsigned char pad0[32];
    /** Array of spawn points. */
    SpawnPad *pads;
    /** Number of spawn points. */
    int count;
} SpawnLevel;

/**
 * View of an 1820-byte player record with the position and view direction used to hide spawns.
 * @behavior lvGetPseudoRandomPadExtref reads the first or second player through it; nothing is written.
 */
typedef struct {
    /** Player data not accessed through this view. */
    unsigned char pad0[140];
    /** World position. */
    float pos[3];
    /** Player data not accessed through this view. */
    unsigned char pad98[36];
    /** View direction, dotted with the direction to a candidate pad. */
    float look[3];
    /** Rest of the record. */
    unsigned char padc8[1620];
} LvsetupPlayer;

/**
 * A placed object of a level setup as pad resolution and prop creation see it.
 * @behavior lvLevelSetPadNumbers walks the 48-byte pickup records with it to store pad numbers, and setupProp casts the
 * 28-byte simple object records (LvPreA) to it. Records are in the static or generated setup.
 * @note For a simple object record only the first 28 bytes exist, so pad1c and padnum MUST NOT be used on it.
 */
typedef struct {
    /** Create flags of the entry. */
    int kind;
    /** Prop number, or a negative placeholder resolved by lvGetPropNum. */
    int propid;
    /** World x of a simple object. */
    float x;
    /** World y of a simple object. */
    float y;
    /** World z of a simple object. */
    float z;
    /** Heading of a simple object. */
    float angle;
    /** Pad reference of the entry. */
    int extref;
    /** Pickup placement floats, read through LvPreB. */
    unsigned char pad1c[16];
    /** Pad number resolved from extref, set for pickup records. */
    int padnum;
} LvsetupLvSetupProp;

/**
 * A 16-byte setup entry that refers to a pad, used for spawn points.
 * @behavior lvCreateTileSetSetup generates them for spawn items of map maker tiles and lvLevelSetPadNumbers resolves
 * padnum. The same records are read as SpawnPad and as the player start list.
 */
typedef struct {
    /** Create flags; 63 for generated entries. */
    int kind;
    /** Pad reference. */
    int extref;
    /** Despite the name, the spawn class bits (SpawnPad.mask). */
    int count;
    /** Pad number resolved from extref. */
    int padnum;
} LvSetupExtref;

/**
 * View of a level setup with the two arrays whose pad numbers need resolving.
 * @behavior lvLevelSetPadNumbers gets it from lvGetLevelSetup and writes padnum into the records of both arrays.
 */
typedef struct {
    /** Setup data not accessed through this view. */
    unsigned char pad0[16];
    /** Pickup records. */
    LvsetupLvSetupProp *props;
    /** Number of pickup records. */
    int numprops;
    /** Setup data not accessed through this view. */
    unsigned char pad18[8];
    /** Spawn point records. */
    LvSetupExtref *extrefs;
    /** Number of spawn point records. */
    int numextrefs;
} LvsetupLvSetup;

/**
 * One special effect placed by a level setup.
 * @behavior lvLevelSetup passes each entry of the setup's effect array to specialfxNew; the entry itself stays in the
 * setup table.
 */
typedef struct {
    /** Special effect type. */
    int type;
    /** World position. */
    float pos[3];
    /** Room number of the effect. */
    int param;
} LvEffect;

/**
 * One simple object of a level setup, gated by create flags.
 * @behavior Listed by the a and f arrays of LvPreSetup. lvLevelSetupPreload queues its model and lvLevelSetup creates
 * it through setupProp, which reads it as LvsetupLvSetupProp.
 */
typedef struct {
    /** Create flags checked by lvCheckCreateFlags. */
    unsigned int flags;
    /** Prop number. */
    int prop;
    /** Position, heading and pad reference, read by setupProp. */
    unsigned char pad08[20];
} LvPreA;

/**
 * One pickup of a level setup: what it is, where it goes and how it lies.
 * @behavior 48-byte records from the static setup or generated for map maker levels. lvLevelSetup creates a pickup prop
 * on the pad and registers it with the enemy code's list for its type.
 * @note For slot ammunition placeholders lvLevelSetup overwrites options in the setup table itself.
 */
typedef struct {
    /** Create flags checked by lvCheckCreateFlags. */
    unsigned int flags;
    /**
     * Prop number; -1 to -5 is a weapon set slot, -6 to -9 a team base of team 1 to 4, -21 to -25 the ammunition of a
     * weapon set slot.
     */
    int prop;
    /** Pickup type: 1 bag, 2 weapon, 4 or 8 health list, 16 drop. */
    int type;
    /** Value stored with the pickup; generated health and armour entries use 0.5 or 1. */
    float height;
    /**
     * pad10: Not accessed. options: Pickup flags passed to the prop; the ammunition type for slot ammunition. extref:
     * Pad reference.
     */
    int pad10, options, extref;
    /**
     * x: Pitch passed to the pickup. y: Yaw passed to the pickup. z: Roll passed to the pickup. angle: Height offset
     * above the pad.
     */
    float x, y, z, angle;
    /** Pad number given to the enemy code's pickup lists. */
    int padnum;
} LvPreB;

/**
 * One door of a level setup, placed inside a background volume.
 * @behavior Entries of the c array; lvLevelSetup calls doorNewInVolume for those whose create flags match.
 */
typedef struct {
    /** Create flags checked by lvCheckCreateFlags; preloading ignores them. */
    int create;
    /** Door prop number. */
    int prop;
    /** volume: Id of the background volume that gives position and rotation. options: Door direction. */
    int volume, options;
} LvPreC;

/**
 * One vehicle of a level setup with the arguments of its constructor.
 * @behavior Entries of the d array, passed to carPropNew. The array is skipped on level 27 outside story mode.
 */
typedef struct {
    /** Create flags checked by lvCheckCreateFlags. */
    unsigned int flags;
    /** Vehicle prop number. */
    int prop;
    /** The six further carPropNew arguments; args[1] is used as a pointer to the start position and path data. */
    int args[6];
} LvPreD;

/**
 * One remote controlled prop of a level setup, such as a turret, with its aiming limits.
 * @behavior Entries of the e array; lvLevelSetup passes the fields to remotePropNew.
 */
typedef struct {
    /** Create flags checked by lvCheckCreateFlags; preloading ignores them. */
    int create;
    /** Prop number. */
    int prop;
    /**
     * flags: Remote behaviour flags; bit 32 changes the starting state. owner: Value stored as the owner of the
     * remote's link.
     */
    int flags, owner;
    /**
     * pos: World position. yaw: Heading of the prop. origin: Pivot reference point the pitch is measured from. range:
     * Range of the remote. min: Minimum yaw. max: Maximum yaw. angle: Starting aim yaw. velocity: Yaw turning speed.
     */
    float pos[3], yaw, origin[3], range, min, max, angle, velocity;
} LvPreE;

/**
 * The 112-byte level setup table: the object arrays of a level and its effects.
 * @behavior lvGetLevelSetup returns a static table per level and mode, or setup_tileset for map maker levels.
 * lvLevelSetupPreload queues the models it names and lvLevelSetup creates everything from it.
 * @note lvLevelSetup passes weather and intensity to weatherSet, which takes no arguments and ignores them.
 */
typedef struct {
    /** Two header words; the second selects the level's weapon set preset. */
    unsigned char pad00[8];
    /** Simple object array. */
    LvPreA *a;
    /** Number of entries in a. */
    int numa;
    /** Pickup array. */
    LvPreB *b;
    /** Number of entries in b. */
    int numb;
    /** Door array. */
    LvPreC *c;
    /** Number of entries in c. */
    int numc;
    /** Spawn point list and other data read through other setup views. */
    unsigned char pad20[40];
    /** Vehicle array. */
    LvPreD *d;
    /** Number of entries in d. */
    int numd;
    /** Remote prop array. */
    LvPreE *e;
    /** Number of entries in e. */
    int nume;
    /** Second simple object array, handled like a. */
    LvPreA *f;
    /** Number of entries in f. */
    int numf;
    /** Special effect array. */
    LvEffect *fx;
    /**
     * numfx: Number of effects. intensity: Weather intensity value of the level. weather: Weather kind of the level.
     */
    int numfx, intensity, weather;
} LvPreSetup;

/**
 * View of the game settings with the active team flags, used for team base placeholders.
 * @behavior lvLevelSetupPreload casts curgameparms to this type to preload a base model only for teams taking part.
 */
typedef struct {
    /** Settings not accessed through this view. */
    unsigned char pad00[100];
    /** One flag per team 1 to 4, nonzero when the team takes part. */
    unsigned char teams[4];
} LvPreParms;

/**
 * Definition of one placeable map maker item, as level setup sees it.
 * @behavior itemdefs is a static table indexed by item type; only the prop number is read through this view.
 */
typedef struct {
    /** Item name, a pointer or a text id depending on the version; read through the map maker's item types. */
    int name;
    /** Item group used by the map maker to count items. */
    int group;
    /** Colour of the item on the map maker's plan, read by raw offset in mm_draw. */
    int pad8;
    /** Prop number of the item; may be a negative placeholder resolved by lvGetPropNum. */
    int prop;
} LvItemDef;
/**
 * One weapon set choice: the gun it gives and the gun paired with it.
 * @behavior guncombos is a static table indexed by the combo numbers of the current weapon set. The fields are ints on
 * the US 1.1 version and halfwords elsewhere.
 */
typedef struct {
#ifdef VERSION_US_1_1
    /** Not accessed through this view. */
    int pad00;
    /** Second gun of the pair, compared for shared ammunition. */
    int other;
    /** Main gun index into guns; -1 means no weapon. */
    int gun;
    /** Not accessed; keeps the US 1.1 record at 16 bytes. */
    int pad0c;
#else
    /**
     * pad00: Not accessed through this view. other: Second gun of the pair, compared for shared ammunition. gun: Main
     * gun index into guns; -1 means no weapon. pad06: Not accessed; keeps the record at 8 bytes.
     */
    short pad00, other, gun, pad06;
#endif
} LvGunCombo;
/**
 * A level pad as spawn selection sees it: its reference, flags and position.
 * @behavior levelpads holds the pads, loaded from the level or assembled from map maker tiles by padAddTilePads. These
 * functions only read them.
 */
typedef struct {
    /** Pad reference number returned by the pickers. */
    int extref;
    /** Pad flag bits; bit 0x10 marks the pads eligible for distance picks on map maker levels. */
    unsigned int flags;
    /** Room group number of the pad; not read through this type. */
    int pad8;
    /** World position. */
    float pos[3];
    /** Heading in degrees; not read through this type. */
    int pad18;
} LvPad;

#endif
