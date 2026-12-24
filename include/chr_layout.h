#ifndef CHR_LAYOUT_H
#define CHR_LAYOUT_H

#include "types.h"

typedef struct CnChr CnChr;

/**
 * One entry of the chrs table describing a character type: name, sounds, models and scale.
 * @behavior Static data indexed by character type. chrNew, chrPreload and chrGetScale read it. The front end views the
 * same entries as FrontMpgChrDef.
 */
typedef struct {
    /**
     * Short name text id as read by the front end; not read through this type. In US 1.1 it and name form the short
     * name pointer.
     */
    short bodyId;
    /** Text id of the character name, copied into the record outside US 1.1. */
    short name;
#ifdef VERSION_US_1_1
    /** Character name string (US 1.1 only). */
    char *text;
#endif
    /** Address of the sound list: 18 shorts then 6 shorts, each list ended early by 0. */
    int sounds;
    /** Prop number of the model. */
    int model;
    /** Prop number of the alternate model, used when chrNew is given alt. */
    int model2;
    /** Not accessed through this type; the front end reads a gender word at its start. */
    u8 pad[24];
    /** Model scale. */
    float scale;
} ChrDef;

/**
 * Character record viewed as team number and a row of kill counts against every character.
 * @behavior Overlays a 4624-byte chrinfo record; chrCountKills and chrCountLosses sum across the records.
 * @note The array is declared to the end of the record. Only the 108 entries of CnChr state belong to it, one per
 * character slot.
 */
typedef struct {
    /** Record fields before the team. */
    unsigned char pad0[24];
    /** Team number; chrCountKills counts only victims on other teams. */
    int team;
    /** Word at offset 0x1c, cleared on respawn and not read through this type. */
    int unk1c;
    /** Element i is the number of times this character has killed character i. */
    short losses[2296];
} ChrLossEntry;

/**
 * View of a flag prop's data giving the team the flag belongs to.
 * @behavior Reached through ChrFlagProp flag and only read by updateTeamFlags.
 */
typedef struct {
    /** Start of the flag data. */
    unsigned char pad0[16];
    /** Team number that owns the flag. */
    int homeTeam;
} ChrFlag;

/**
 * View of a character prop that leads to its character record for team flag updates.
 * @behavior updateTeamFlags reads the carrier's team through it.
 */
typedef struct {
    /** Prop fields before the record pointer. */
    unsigned char pad0[352];
    /** Character record of the prop. */
    ChrLossEntry *chr;
} ChrTeamProp;

/**
 * View of a flag prop that leads to its flag data.
 * @behavior Passed to updateTeamFlags when the flag is picked up or dropped.
 */
typedef struct {
    /** Prop fields before the data pointer. */
    unsigned char pad0[352];
    /** Flag data of the prop. */
    ChrFlag *flag;
} ChrFlagProp;

/**
 * View of a placed mine record giving the character that owns it.
 * @behavior chrClearGuns writes owner -1 on each mine listed by the character and forgets the pointer; the mine itself
 * stays.
 */
typedef struct {
    /** Mine fields before the owner. */
    unsigned char pad0[108];
    /** Owning character, -1 for none. */
    int owner;
} ChrMine;

/**
 * View of a character record covering held weapons, carried bag, ammunition and placed mines.
 * @behavior chrClearGuns drops the bag and both held props and empties the ammunition and mine list. It does nothing
 * for character modes 2 and 3.
 */
typedef struct {
    /** Record fields before mode. */
    unsigned char pad0[8];
    /** Character mode (0 to 3). */
    int mode;
    /** Record fields up to offset 0x104, not accessed through this type. */
    unsigned char padc[260 - 12];
    /** Zeroed by chrClearGuns. */
    int combo;
    /** Zeroed by chrClearGuns. */
    int clearTimer;
    /** Start of the left hand weapon data: weapon number, -1 for none. */
    int lefttype;
    /** Rest of the left hand data. */
    unsigned char pad110[332 - 272];
    /** Prop held in the left hand, or null. */
    void *leftprop;
    /** Data between the hands. */
    unsigned char pad150[376 - 336];
    /** Start of the right hand weapon data: weapon number, -1 for none. */
    int righttype;
    /** Rest of the right hand data. */
    unsigned char pad17c[440 - 380];
    /** Prop held in the right hand, or null. */
    void *rightprop;
    /** Data after the right hand prop. */
    unsigned char pad1bc[484 - 444];
    /** Carried bag or flag prop, or null. */
    void *bagprop;
    /** 33 words of ammunition state, all zeroed by chrClearGuns. */
    int clip[33];
    /** Record fields not accessed through this type. */
    unsigned char pad26c[2704 - 620];
    /** Bits 1 and 2 (mask 6) are cleared by chrClearGuns. */
    unsigned int flags;
    /** Record fields up to the prop pointer. */
    unsigned char pada94[3020 - 2708];
    /** Prop of the character. */
    void *prop;
    /** Record fields up to the mine list. */
    unsigned char padbd0[4544 - 3024];
    /** Up to 20 placed mines of this character; null when unused. */
    ChrMine *mines[20];
} ChrGunClear;

/**
 * Current and previous line segment of a moving floor, used to carry characters along it.
 * @behavior Reached through MovingFloor motion; chrAddFloorMoveToPos reads it for floor prop id 310.
 */
typedef struct {
    /** Data before the two pointers. */
    u8 pad0[16];
    /** Two xyz end points of the segment as they are now; x and z are used. */
    float *now;
    /** The same end points at the previous position. */
    float *prev;
} FloorMotion;

/**
 * View of a prop a character stands on, giving its movement since the previous update.
 * @behavior chrAddFloorMoveToPos applies the translation and turn to the character, or remaps the position along the
 * segment for prop id 310. The prop system owns it.
 */
typedef struct {
    /** kind: First word of the prop, not read through this type. id: Prop id; 310 selects the segment method. */
    int kind, id;
    /** Prop fields before the position. */
    u8 pad8[40];
    /** Current position. */
    float pos[3];
    /** Prop fields between position and yaw. */
    u8 pad3c[16];
    /** Current heading in degrees. */
    float yaw;
    /** Prop fields before the previous position. */
    u8 pad50[32];
    /** Previous position. */
    float prev[3];
    /** Word between previous position and previous heading; not read through this type. */
    int unk7c;
    /** Previous heading in degrees. */
    float prevYaw;
    /** Prop fields before the motion pointer. */
    u8 pad84[352 - 132];
    /** Segment data of the floor. */
    FloorMotion *motion;
    /** Prop fields before the stamp pointer. */
    u8 pad164[480 - 356];
    /** Points to a counter compared with the character's stored stamp to detect a new segment position. */
    int *stamp;
} MovingFloor;

/**
 * View of a character record holding the floor it stands on.
 * @behavior Overlays a chrinfo record in chrAddFloorMoveToPos; chrRespawn clears both fields.
 */
typedef struct {
    /** Record fields before the stamp. */
    u8 pad0[4508];
    /** Last seen floor counter value; 0 disables the segment method. */
    int stamp;
    /** Floor prop under the character, or null. */
    MovingFloor *floor;
    /** Rest of the record. */
    u8 pad11a4[108];
} FloorChr;

/**
 * Vertex data of a model part, as used by the bone fitting and hit test code.
 * @behavior Embedded in BbPart; the arrays belong to the loaded model and are read only.
 */
typedef struct {
    /**
     * Strip descriptors of 4 words each; word 0 holds the vertex count (low 15 bits), last-strip flag (bit 15) and
     * winding (bit 16).
     */
    int *strips;
    /** Vertex positions, 3 floats each. */
    float *verts;
    /** Two words not accessed through this type. */
    int pad8[2];
    /** 4 bytes per vertex; the first selects the matrix: 0 parent part, 1 child part, 2 this part. */
    unsigned char *flags;
} BbSub;

/**
 * 80-byte model part record with its geometry, as read by findBestBonePos and the character hit tests.
 * @behavior The records precede the model header in loaded model data and are read only.
 */
typedef struct {
    /** 0 means all vertices use this part's matrix; other values pick a matrix per vertex. */
    signed char type;
    /** Matrix index of the part. */
    signed char mtxidx;
    /** Parent part index, or negative. */
    signed char parent;
    /** Child part index, or negative. */
    signed char child;
    /** Bytes not accessed through this type; CalPart reads the sibling index from the first. */
    unsigned char pad4[4];
    /** List of vertex ranges ended by a negative end value, or null. */
    void *geom;
    /** Part data not accessed. */
    unsigned char padc[8];
    /** Vertex data of the part. */
    BbSub sub;
    /** Remainder of the 80 bytes. */
    unsigned char pad28[40];
} BbPart;

/**
 * Vertex data of a model part, as used when computing part centres and character bounds.
 * @behavior Embedded in FpPart; read only and owned by the loaded model.
 */
typedef struct {
    /** Strip descriptors; not read through this type. */
    int *strips;
    /** Vertex positions, 3 floats each. */
    float *verts;
    /** Two words not accessed. */
    int pad8[2];
    /** 4 bytes per vertex; the first selects parent (0), child (1) or own (2) matrix. */
    unsigned char *flags;
} FpSub;

/**
 * 80-byte model part record as read by findPartCenterPos and initialiseChrBoundingBoxData.
 * @behavior Lies in the table just before the model header; read only.
 */
typedef struct {
    /** 0 gives a part bounded from its own bone to the next type 0 part; 1 to 3 join the parent and child bones. */
    signed char type;
    /** Matrix index of the part. */
    signed char mtxidx;
    /** Parent part index, or negative. */
    signed char parent;
    /** Child part index, or negative. */
    signed char child;
    /** Bytes not accessed through this type. */
    unsigned char pad4[4];
    /** Vertex ranges ended by a negative end value, or null. */
    void *geom;
    /** Part data not accessed. */
    unsigned char padc[8];
    /** Vertex data of the part. */
    FpSub sub;
    /** Remainder of the 80 bytes. */
    unsigned char pad28[40];
} FpPart;

/**
 * Model header view giving the part count used to locate the part table.
 * @behavior The part table lies numparts * 80 bytes before the header; bounds code only reads it.
 */
typedef struct {
    /** Number of parts. */
    int numparts;
} FpModel;

/**
 * View of a model instance giving its model and current part matrices.
 * @behavior Used to place part vertices in world space; the instance owns the matrix array.
 */
typedef struct {
    /** Model header. */
    FpModel *model;
    /** Array of 4 by 4 matrices indexed by part matrix index. */
    float (*mtx)[16];
} FpOb;

/**
 * Hit volume of one model part, a sphere or a cylinder stored in the space of one bone.
 * @behavior initialiseChrBoundingBoxData writes one per part into the character record; chrLineTestChr and
 * chrSwipeTestChr transform it by the bone matrix and test it.
 * @note bone, radiusSq and the points are filled only for parts that have geometry.
 */
typedef struct {
    /**
     * bone: Matrix index the points are relative to, chosen as the one most vertices use. kind: 1 for a sphere, 2 for a
     * cylinder.
     */
    signed char bone, kind;
    /** Alignment halfword. */
    short pad;
    /** radiusSq: Squared radius. a: Sphere centre or first cylinder end. b: Second cylinder end; unused for spheres. */
    float radiusSq, a[3], b[3];
} ChrHitShape;

/**
 * View of a character record used to build its hit shapes and overall bounds.
 * @behavior chrNew passes the new record to initialiseChrBoundingBoxData when a bounding box is requested; the model
 * must already be posed.
 */
typedef struct {
    /** Record fields before the prop pointer. */
    int pad[755];
    /**
     * View of the character's prop that reaches the model instance.
     * @behavior Read once by initialiseChrBoundingBoxData.
     */
    /** Prop of the character. */
    struct {
        /** Prop fields before the instance pointer. */
        int pad[8];
        /** Model instance of the prop. */
        FpOb *ob;
    } *prop;
    /** Words between the prop pointer and the bounds, not accessed here. */
    int reserved[3];
    /** min: Minimum corner of a cube around the model, padded by 0.1. max: Maximum corner of the same cube. */
    float min[3], max[3];
    /** Hit shapes indexed by part number. */
    ChrHitShape parts[0];
} ChrBounds;

/**
 * Model instance view used by the character hit tests.
 * @behavior Read by chrLineTestChr and chrSwipeTestChr; the pointed-to data belongs to the instance.
 */
typedef struct {
    /** Points to the model header's part count; the part table lies just below it. */
    int *count;
    /** Current part matrices. */
    float (*bones)[16];
} ChrHitOb;

/**
 * View of a character prop as the target of line and swipe hit tests.
 * @behavior The prop system passes its character props to chrLineTestChr and chrSwipeTestChr; nothing is written to the
 * prop.
 */
typedef struct {
    /** Prop fields before the instance pointer. */
    int pad[8];
    /** Model instance. */
    ChrHitOb *ob;
    /** Words between the instance and position, not read. */
    int more[3];
    /**
     * pos: World position; the bounds are relative to it. unused: Prop fields before the heading, not read. yaw:
     * Heading in degrees, applied to move the test into model space.
     */
    float pos[3], unused[4], yaw;
    /** Prop fields up to the record pointer, not read. */
    int rest[68];
    /**
     * Part of a character record holding its bounds and per-part hit shapes.
     * @behavior Filled by initialiseChrBoundingBoxData and read by the hit tests.
     */
    /** Character record holding bounds and hit shapes. */
    struct {
        /** Record fields before the bounds. */
        int pad[759];
        /**
         * min: Minimum corner of the bounds relative to the prop position. max: Maximum corner relative to the prop
         * position.
         */
        float min[3], max[3];
        /** Hit shapes indexed by part number. */
        ChrHitShape parts[0];
    } *chr;
} ChrHitProp;

/**
 * View of a new character's object instance giving its flag halfword.
 * @behavior chrNew sets bits 0xc000 on it straight after creating the prop.
 */
typedef struct {
    /** Instance fields before the flags. */
    unsigned char pad0[292];
    /** Instance flags; bits 0xc000 are set for characters. */
    unsigned short flags;
} CnObj;

/**
 * Level pad record viewed as a spawn position and facing.
 * @behavior levelpads is level data; chrNew reads an entry when given a non-negative pad number.
 */
typedef struct {
    /** Start of the pad record. */
    unsigned char pad0[12];
    /** Spawn x; y and z declared alongside complete the position. */
    float x;
    /** Spawn height. */
    float y;
    /** Spawn z. */
    float z;
    /** Facing angle. */
    float angle;
} CnPad;

/**
 * View of a prop while chrNew turns it into a character.
 * @behavior propNew creates it; chrNew sets its flag word, links it both ways with a chrinfo record and returns it. The
 * prop system owns it.
 */
typedef struct {
    /** Prop fields before the flag word. */
    unsigned char pad0[16];
    /** Written with 289; the offset is that of Prop flags10. */
    int type;
    /** Prop fields before the instance pointer. */
    unsigned char pad14[12];
    /** Object instance of the prop. */
    CnObj *obj;
    /** Prop fields before the heading. */
    unsigned char pad24[40];
    /** Heading of the prop (Prop yaw). */
    float unk4c;
    /** Second heading at offset 0x50, initialised from unk4c. */
    float lastTime;
    /** Prop fields up to the record pointer. */
    unsigned char pad54[268];
    /** Character record of this prop. */
    CnChr *chr;
} CnProp;

/**
 * A 4624-byte character record as initialised by chrNew.
 * @behavior chrReset allocates the chrinfo array (4 records in level 102, otherwise 108) and chrRestart zeroes it.
 * chrNew fills a slot and links it to its prop; chrRespawn resets its transient state.
 */
struct CnChr {
    /** Slot number in chrinfo. */
    int chrnum;
    /** Character type, an index into chrs. */
    short type;
    /** Head number. */
    short head;
    /** 0 normal; 1, 2 and 3 are special families chosen from the head number and game settings. */
    int mode;
    /** Cleared by chrRespawn, then passed to closestpad. */
    int padc;
    /** Character name string. */
    char *name;
    /** Team or player colour. */
    int colour;
    /** Team number: 5 or 1 under team play, otherwise chrnum plus 1. */
    int team;
    /** Cleared by chrRespawn. */
    int pad1c;
    /** 216 bytes zeroed by chrNew; read as 108 shorts of kill counts per victim. */
    unsigned char state[216];
    /** Score of the character; zeroed by chrNew. */
    int unkf8;
    /** Record fields not accessed through this type. */
    unsigned char padfc[80];
    /** Left hand prop pointer (ChrGunClear leftprop); zeroed by chrNew. */
    int unk14c;
    /** Right hand weapon data and neighbouring fields. */
    unsigned char pad150[104];
    /** Right hand prop pointer (ChrGunClear rightprop); zeroed by chrNew. */
    int unk1b8;
    /** Record fields not accessed through this type. */
    unsigned char pad1bc[40];
    /** Carried bag or flag prop (ChrGunClear bagprop); zeroed by chrNew. */
    int dropTarget;
    /** AI, weapon and timer state accessed by raw offset. */
    unsigned char pad1e8[2352];
    /** Model scale copied from the character type. */
    float scale;
    /** Record fields before the prop pointer. */
    unsigned char padb1c[176];
    /** Prop of this character. */
    CnProp *prop;
    /** Head prop, bounds, hit shapes, mines and other state accessed through other views. */
    unsigned char padbd0[1600];
};

/**
 * View of a character's prop with the fields chrRespawn resets or reads.
 * @behavior chrRespawn restores visibility flags and opacity and uses the position and heading to reseed the record.
 */
typedef struct {
    /** Prop fields before the flags. */
    int pad[4];
    /** Prop flags10; bits 0x40000031 are set and 0x30000000 cleared on respawn. */
    unsigned flags;
    /** Words before the instance pointer. */
    int pad2[3];
    /** Object instance; words 26 to 31 and 42 to 47 are zeroed. */
    struct RespawnObject *obj;
    /** Words before the position. */
    int pad3[3];
    /**
     * pos: Prop position. pad4: Prop fields before the angle. angle: Heading at offset 0x50, copied to the record's aim
     * yaw. pad5: Prop fields before the opacity. alpha: Set to 1.
     */
    float pos[3], pad4[5], angle, pad5[109], alpha;
} RespawnProp;

/**
 * View of a character record used to assign its team and colour.
 * @behavior Enemy setup passes character records to chrSelectTeam after chrNew.
 */
typedef struct {
    /** Character slot number. */
    int idx;
    /** Record fields before the colour. */
    int pad4[4];
    /** Colour written. */
    unsigned int col;
    /** Team number written. */
    int team;
} ChrSelect;

/**
 * Level pad record viewed for its flags when choosing a death animation.
 * @behavior chrSelectDeathAnim reads the pad the character is at; level data, read only.
 */
typedef struct {
    /** First word of the pad record, not read through this type. */
    int index;
    /** Bit 1 (value 2) selects the death animations starting at id 570. */
    int flags;
    /** Rest of the 28-byte record. */
    unsigned char pad8[20];
} SdPad;

/**
 * View of a skeleton record giving its slot number for death animation selection.
 * @behavior Overlays a Skeleton entry and is only read.
 */
typedef struct {
    /** Skeleton buffers and in-use word. */
    unsigned char pad0[12];
    /** Skeleton slot; 1 (female) adds 21 to the chosen death animation id. */
    int mode;
} SdSkel;

/**
 * View of a model instance that reaches its skeleton.
 * @behavior Read by chrSelectDeathAnim.
 */
typedef struct {
    /** Instance fields before the skeleton pointer. */
    unsigned char pad0[88];
    /** Skeleton of the instance. */
    SdSkel *skel;
} SdModel;

/**
 * Character record fields that decide which death animation plays.
 * @behavior Read by chrSelectDeathAnim; the values are maintained by respawn and enemy code.
 */
typedef struct {
    /** Record fields before the mode. */
    unsigned char pad0[8];
    /** Character mode; 1 uses only animation 577 or 579. */
    int mode;
    /** Record fields before the pad number. */
    unsigned char padc[668];
    /** Level pad the character is at. */
    int curpad;
    /** Record fields before the flags. */
    unsigned char pad2ac[2024];
    /** Behaviour flags; chrRespawn sets 1, and the value 1 exactly permits animation 580. */
    int flags;
    /** Record fields before the speed threshold. */
    unsigned char pada98[148];
    /** Per-character speed threshold set on respawn. */
    float f2860;
    /** Fields between the two floats. */
    unsigned char padb30[12];
    /** Current movement speed; above f2860 it allows animation 580 one time in five. */
    float f2876;
} SdChr;

/**
 * View of a character prop as passed to death animation selection.
 * @behavior chrSelectDeathAnim reads it and starts the chosen animation with setAnim.
 */
typedef struct {
    /** Prop header fields. */
    unsigned char pad0[32];
    /** Object instance. */
    SdModel *model;
    /** Prop fields up to the record pointer. */
    unsigned char pad24[316];
    /** Character record. */
    SdChr *chr;
    /** Non-zero prevents animations 568, 579 and 580 from being chosen for a frontal weapon death. */
    int animBusy;
} SdProp;

/**
 * Character record viewed as team and score.
 * @behavior Overlays chrinfo records in teamGetScore and chrGetScore.
 */
typedef struct {
    /** Record fields before the team. */
    unsigned char pad0[24];
    /** Team number. */
    int team;
    /** Cleared word and kill counts. */
    unsigned char pad1C[220];
    /** Score used by every game type except type 3, which counts kills. */
    int score;
    /** Rest of the 4624-byte record. */
    unsigned char padFC[4372];
} ChrScoreEntry;

#endif
