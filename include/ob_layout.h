#ifndef OB_LAYOUT_H
#define OB_LAYOUT_H

#include "dmatag.h"
#include "em_layout.h"
#include "preload_layout.h"
#include "prop_layout.h"

/**
 * Lighting view of a light record: position, direction, colour and intensity.
 * @behavior bglights entries are cast to it by bglightGet and the lighting update. It aliases an ObBgLight in loaded
 * model data and is only read through this type. A light affects points within 20 units.
 */
typedef struct {
    /** Leading record bytes; not used here. */
    char pad[6];
    /** Nonzero restricts the light to the side that dir points to. */
    short directional;
    /** Five points that partTransform moves with the model. */
    float points[5][3];
    /** World position; also the first of a second group of five points that partTransform moves. */
    float pos[3];
    /** The other four points of the second group. */
    float morePoints[4][3];
    /** Facing direction of a directional light. */
    float dir[3];
    /** Colour packed with red in the top byte, then green and blue. */
    unsigned int colour;
    /** Not used here. */
    int pad90;
    /** Brightness, scaled by 1/256. */
    unsigned char intensity;
} Light;

/**
 * A light record as a model part stores it.
 * @behavior ObPart::lights points to numlights of them. bglightAdd collects pointers to them in bglights (at most 300);
 * partTransform moves positions inside them in place.
 */
typedef Light ObBgLight;

/**
 * Descriptor of one draw chunk of a model part.
 * @behavior Elements of the arrays at ObPart::chunks, loaded model data ended by a negative format. Used to build the
 * VIF and DMA lists.
 */
typedef struct {
    /**
     * texture: Index into the model's texture list, or negative for none. firstPacket: Index of the first packet
     * header. packets: Number of packet header quadwords. start: Index of the first vertex. vertices: Number of
     * vertices. format: Microprogram and layout selector; 3 and 4 carry normals for rigid and skinned parts. Negative
     * ends the array.
     */
    int texture, firstPacket, packets, start, vertices, format;
} ObVifChunk;

/**
 * The six vertex arrays of one geometry set of a model part.
 * @behavior Embedded twice in ObPart. The arrays are loaded model data relocated by obRelocate; ob.c reads them for
 * bounds, collision polygons, vertex transforms and DMA references, and rewrites positions, bind bytes and normals in
 * place when vertices are moved into bone space, so that must run only once per loaded model.
 */
typedef struct {
    /**
     * Array of 16-byte GIF packet headers; word 0 holds the strip's vertex count in its low 15 bits and 0x8000 marks
     * the last one.
     */
    int (*packets)[4];
    /** Vertex positions, three floats each. */
    float (*xyz)[3];
    /** Texture coordinates, 16 bytes per vertex. */
    int (*st)[4];
    /**
     * rgba: Vertex colours, one word per vertex. indices: Matrix bind bytes of skinned parts, one word per vertex; the
     * first byte is remapped from a matrix index to 0 (parent), 1 (child) or 2 (own).
     */
    int *rgba, *indices;
    /** Normals, 12 bytes per vertex, or null; used by lit chunk formats. */
    float (*normals)[3];
} ObGeometry;

/**
 * One part record of a loaded model: hierarchy links, chunk lists, lights and two geometry sets.
 * @behavior The numparts records precede the model header, so the first is found at header minus numparts. Loaded with
 * the model file; obRelocate fixes its pointers, and obCalcPartBounds stores a heap allocated ObChunkBounds array in
 * its last word. obRelocate views the same 80 bytes as RlPart.
 */
typedef struct {
    /**
     * Part kind: 0 parts are counted as bones; 1 to 3 are skinned parts, with 1 and 3 given no matrix by matrixAlign;
     * children of a kind 3 part are not traversed.
     */
    signed char kind;
    /** Index of the part's matrix in the instance matrix array. */
    signed char matrix;
    /** Index of the parent part, used to blend skinned vertices. */
    signed char parent;
    /** Index of the first child part, or negative for none. */
    signed char child;
    /** Index of the next sibling part, or negative for none. */
    signed char next;
    /** Not accessed. */
    unsigned char pad5;
    /** Number of records in lights. */
    signed char numlights;
    /** Number of extra points transformed with the second geometry set. */
    unsigned char numpoints;
    /** Chunk descriptor arrays of the two geometry sets (6 words per chunk, negative last word ends), or null. */
    ObVifChunk *chunks[2];
    /** Array of light records. */
    ObBgLight *lights;
    /** Vertex arrays of the two geometry sets. */
    ObGeometry geometry[2];
    /** Mask of the instance part bits that enable this part in line tests; 0 means always enabled. */
    unsigned int visibilityMask;
    /** Extra points transformed with the second geometry set, numpoints of them. */
    float (*points)[3];
    /** Heap array of collision records, one per chunk, set by obCalcPartBounds; null without chunks. */
    struct ObChunkBounds *bounds;
} ObPart;

/**
 * One entry of a model's texture list.
 * @behavior Lives in the model file, or in a heap copy made by obLoadTextures for embedded textures. The loader
 * rewrites offset, and a value of -1 ends the list. emLoadTexture takes the four words as its option array.
 */
typedef struct {
    /**
     * On disk a texture number, or a file offset of embedded data; after loading, the value used to index the texture
     * buffer's records. -1 ends the list.
     */
    int offset;
    /** clampS: Nonzero clamps the S texture coordinate. clampT: Nonzero clamps the T texture coordinate. */
    int clampS, clampT;
    /**
     * Bit 0x10000000, tested on the first entry for the whole list, marks textures embedded in the model file. Bit
     * 0x20000000 selects nearest filtering. emLoadTextureNum saves the low byte as the flags of the texture's slot.
     */
    unsigned int flags;
} ObTexInfo;

/**
 * Prop fields that bullet and explosion lighting reads and caches: room and last explosion light.
 * @behavior bgBulletGetClosest reaches it through ObInst::prop. The prop system owns the object; builds other than US
 * 1.1 write the cache.
 */
typedef struct {
    /**
     * extref: Setup file reference number. id: Index into proptable. type: Prop kind. None of the three is read through
     * this type. room: Current room number; 201 to 204 are the four players, whose muzzle flash is checked first.
     */
    int extref, id, type, room;
    /** Prop data not used here. */
    unsigned char pad10[532];
    /** Cached explosion light colour as 0xRRGGBB00; 0xffffffff for none. */
    unsigned int explosion;
    /** Cached centre of that explosion. */
    float pos[3];
} ObLightOwner;

/**
 * One hand of a player as lighting reads it: flash prop and position.
 * @behavior Embedded in ObPlayer::hand; bgBulletGetClosest passes it to gunGetBulletType and uses pos as the light
 * position.
 */
typedef struct {
    /**
     * state: Gun state. restartClear: Set to 0 when the player restarts. restartNone: Set to -1 when the player
     * restarts. ob.c reads none of them.
     */
    int state, restartClear, restartNone;
    /** Muzzle flash prop, or null. */
    Prop *flash;
    /** World position of the hand's weapon. */
    float pos[3];
    /** Hand state not used here. */
    unsigned char pad1c[164];
} ObHand;

/**
 * Player record as object lighting sees it: velocity, both hands and the inverse view matrix.
 * @behavior players is an array of these owned by the player system; ob.c only reads it. The size matters because
 * players is indexed by player number.
 */
typedef struct {
    /** Player data not used through this type; lighting reads the eye position at offset 152 by float index. */
    unsigned char pad[228];
    /** World velocity; half of it is added to the muzzle flash light position. */
    float velocity[3];
    /** Player data not used here. */
    unsigned char padf0[168];
    /** Right (0) and left (1) hands. */
    ObHand hand[2];
    /** Player data not used here. */
    unsigned char pad318[980];
    /** Camera to world matrix, applied when lighting the player's own view space matrices. */
    float *viewMatrix;
    /** Trailing player data. */
    unsigned char pad6ec[44];
} ObPlayer;

/**
 * Header of a loaded model, located after its array of part records.
 * @behavior Loaded with the model file and relocated by obLoad. obPrecalcGfxData allocates the four per part pointer
 * tables. All instances of a model share it.
 */
typedef struct {
    /** Number of ObPart records preceding the header. */
    int numparts;
    /** Number of part matrices an instance needs; 0 for an unposed model. */
    int numMatrices;
    /** Nonzero when instances need lighting buffers; prop.c tests it, ob.c does not. */
    int lightCount;
    /**
     * textures: Texture list from the file. textureOverride: Heap copy of an embedded texture list, used instead of
     * textures when not null.
     */
    void *textures, *textureOverride;
    /** Per geometry set, a table with one VIF packet block pointer per part. */
    void *vifData[2];
    /** Per geometry set, a table with one DMA list pointer per part; null entries on level 102. */
    void *dmaData[2];
} ObModel;

/**
 * A model header with the two words that follow it in a loaded model file, which track its textures.
 * @behavior obLoad, obLoadTextures, obFreeTextures and the instance code use loaded and buf. ObModel stops before them
 * because the background module declares its own flag there after the same header.
 */
typedef struct {
    /** The model header. */
    ObModel model;
    /** Nonzero once the textures are loaded. */
    int loaded;
    /** Texture buffer 1 to 4 holding embedded textures; 0 for numbered textures, -1 before one is chosen. */
    int buf;
} ObTex;

/**
 * A 4x4 float matrix with translation in the last row.
 * @behavior Used by value for stack temporaries and as the element type of instance matrix arrays.
 */
typedef struct {
    /** Rows and columns; value[3][0] to [2] are the translation. */
    float value[4][4];
} ObMatrix;

/**
 * Bone to part matrix mapping of a skinned model, with two saved bone matrices.
 * @behavior obBindSkeleton allocates it and its arrays the first time a model is bound and caches it in the prop table
 * entry for later instances.
 */
typedef struct ObBones {
    /** Part matrix index for each animation bone. */
    int *matrixToPart;
    /** Y translation of the first matrix after posing, stored as a float in an int member. */
    int rootY;
    /**
     * Part matrix indices of bones 0, 1, 2, 11, 6 and 10, in that order. Entry 3 is the matrix whose height places the
     * overhead marker and which a lost head follows; entries 4 and 5 give the start and end of the special effect.
     */
    int boneMatrix[6];
    /** Bone number of each part; values 8 to 14 select how propNew marks character parts. */
    int *partToBone;
    /** Copies of the posed matrices of bones 11 and 2; the first moves a detached head model into its own space. */
    void *matrices[2];
    /** Not accessed. */
    int pad2c;
} ObBones;

/**
 * One entry of the skeletons table: working buffers and the file name of a character skeleton.
 * @behavior loadSkeleton fills slot 0 (male) and 1 (female) from animMake, allocating both buffers with memAlloc pool
 * 2. The object code binds instances to an entry and loads arg as animation slot 2 to pose them.
 */
typedef struct {
    /** Buffer of 1152 bytes used as a matrix array, the second input of fillet blending. */
    float (*matrices)[16];
    /** Buffer of 512 bytes holding one pose of 7 floats per track, filled by relocateParts. */
    float *pose;
    /** Set to 1 when the slot is loaded. */
    int flag;
    /** Slot number; 1 marks the female skeleton. relocateParts zeroes it while sampling and then restores it. */
    int idx;
    /** Address of the skeleton file name string, stored as an integer. */
    int arg;
} Skeleton;

/**
 * Playback state of one of the two animations of a character: id, time, sampled root motion, speed and turn progress.
 * @behavior ObInst holds slot a (current) and slot b (blending in). setAnim resets a slot when starting an
 * animation, calMatrices advances it and copies b over a when the blend ends.
 */
typedef struct {
    /** Index into pAnimations; 0 in slot b means no blend. setAnim ignores requests while slot a holds 1. */
    int anim;
    /**
     * frame: Playback time in seconds. pos: Root position sampled from the animation. prev: Root position of the
     * previous update. x: X component of the root movement since the previous update. y: Y component of the root
     * movement; setAnim sets it to the height difference and subtracts it from the prop's height. z: Z component of the
     * root movement. speed: Playback speed multiplier. pad: Not read or written by the animation code through this
     * slot. time: Turn angle in degrees already applied to the prop heading by a turning animation; setAnim resets it
     * to 0.
     */
    float frame, pos[3], prev[3], x, y, z, speed, pad, time;
    /**
     * done: Non-zero once the animation has reached its end or wrapped. side: Turn direction of a turn-on-the-spot
     * animation: 0 left, 1 right, -1 none.
     */
    int done, side;
} AnimSlot;

/**
 * One placed instance of a model, 328 bytes: matrices, lighting state, skeleton and animation, owner prop, double
 * buffered draw data and drawing overrides.
 * @behavior obReset allocates the pool obinstances (300 entries, 20 on level 102); obInstNew takes a slot and
 * obInstDelete frees it by clearing model. The lighting update reads the matrices and owner and writes directions and
 * colours, which obInstNew places in scratchpad memory, and keeps smoothed light positions and colours between frames.
 * The animation code plays slots a and b. obPrecalcDbufGfxData heap allocates the dma and data tables on first use.
 * @hazard obInstNew does not check the slot count against max_instances. The prop and matrices are not owned.
 */
typedef struct {
    /** Model header, preceded by the part table; null marks the slot free. */
    ObModel *model;
    /**
     * The matrix array of the instance, one 4 by 4 matrix per model matrix.
     * @behavior All members are the same pointer: rows writes the rotation and translation of the first matrix, mtx and
     * matrices index by matrix number.
     */
    union {
        /** Matrices indexed by matrix number, 16 floats each. */
        float (*mtx)[16];
        /** Rows of the first matrix; row 3 receives the translation. */
        float (*rows)[4];
        /** Matrices as ObMatrix values. */
        ObMatrix *matrices;
    } u;
    /** Per viewport matrix array pointers, placed in scratchpad memory by obInstNew. */
    float (*viewMtx[4])[16];
    /** Per matrix output of 16 floats holding the three light directions in part space. */
    float (*directions)[16];
    /** Output of 16 floats: two light colours, the bullet light colour and the ambient colour. */
    float *colours;
    /** Lights used by the last lighting update for the two slots, or null. */
    Light *previous[2];
    /** position: Smoothed position of each of the two lights. rgb: Smoothed colour of each of the two lights. */
    float position[2][3], rgb[2][3];
    /** Skeleton slot of the instance, or null. */
    Skeleton *skeleton;
    /** Shared bone mapping of the model, or null. */
    ObBones *bones;
    /** a: Current animation. b: Animation being blended in. */
    AnimSlot a, b;
    /**
     * blend: Blend duration in seconds; 0 for an immediate switch. fraction: Blend fraction, elapsed time divided by
     * blend, written and used by calMatrices. weight: Time elapsed in the current blend, in seconds.
     */
    float blend, fraction, weight;
    /** Set to 1 when setAnim starts a blend and cleared by obInstNew. No read of it was found. */
    int blendStarted;
    /** Set to 1 when calMatrices completes a blend and cleared by obInstNew. No read of it was found. */
    int blendDone;
    /** Prop that owns the instance. */
    Prop *prop;
    /** Array of prop texture override entries, or null. */
    void *overridePtrs;
    /** Per frame and geometry set, a table of per part DMA lists. */
    int **dma[2][2];
    /** Per frame and geometry set, a table of per part colour buffers. */
    int **data[2][2];
    /** Set to 1 once the double buffer tables exist; assembled drawing code tests it to use them. */
    int active;
    /**
     * First index into dma that partGfx draws from while active is set. obInstNew clears it; no code that stores
     * another value was found.
     */
    int dmaFrame;
    /**
     * Part bits: a model part with a nonzero mask is line tested only if it shares a bit, and bit 0 of a muzzle flash
     * instance means the flash is showing.
     */
    unsigned short mask;
    /**
     * blendMode: Blend mode override; -1 (0 on US 1.1) for none. ditherMatrix: Dither matrix override; -1 for none.
     * zbMode: Depth buffer mode override; -1 for none. fixedRgba: Fixed alpha value set together with a blend override.
     */
    int blendMode, ditherMatrix, zbMode, fixedRgba;
    /** Override colour parameter stored by obInstSetOverrideCol; reset to 0 and not read by the C code. */
    float f312;
    /**
     * c1: First override colour component; stored and reset, not read by the C code. c2: Second override colour
     * component; stored and reset, not read by the C code. c3: Third override colour component; stored and reset, not
     * read by the C code.
     */
    int c1, c2, c3;
} ObInst;

/**
 * A model instance as the gun code takes it, for the bone mapping.
 * @behavior gun.c casts a prop's object instance to it and reads bones to find the matrices that hold weapons.
 */
typedef ObInst ObSkeletonInstance;

/**
 * A candidate light for one point with its offset and squared distance.
 * @behavior The three statics test1 to test3 are rotated by bglightGet to keep the two nearest; the returned pointers
 * are valid until the next call.
 */
typedef struct {
    /** The light, or null when the slot is unused. */
    Light *light;
    /**
     * x: Point x minus light x. y: Point y minus light y. z: Point z minus light z. dist: Squared distance; the largest
     * float when behind a directional light.
     */
    float x, y, z, dist;
    /** Not accessed. */
    int pad;
} LightTest;

/**
 * Axis aligned bounding box in part space.
 * @behavior The first member of ObChunkBounds, filled by obCalcChunkBounds and tested by obInstLineTest.
 */
struct ObBounds {
    /** min: Lowest x, y and z. max: Highest x, y and z. */
    float min[3], max[3];
};

/**
 * A convex collision polygon: vertex count, normal and vertex index list.
 * @behavior Built from the triangle strips and merged by obMergeChunkPolys; the final polygons and their indices share
 * one output block with the other chunks of a part. obInstLineTest reads them.
 */
typedef struct {
    /** Number of indices; a merge sets it to 0 on the two polygons it consumed. */
    unsigned char count;
    /** Normal as signed fixed point, 32767 representing 1.0. */
    short normal[3];
    /** Vertex numbers relative to the chunk's first vertex. */
    unsigned char *indices;
} ObPolygon;

/**
 * Collision record of one model chunk: bounding box and merged polygons.
 * @behavior obCalcPartBounds allocates one array per part and stores it in the part record; decal code reads the same
 * records as DecalFace.
 */
typedef struct {
    /** Box of the chunk's vertices. */
    struct ObBounds bounds;
    /** Nonzero when built from the second geometry set. */
    void *mode;
    /** Number of polygons. */
    int index;
    /** The polygons. */
    ObPolygon *polys;
} ObChunkBounds;

/**
 * Working state of the three pass polygon merge over the chunks of one part.
 * @behavior obCalcPartBounds keeps it on its stack. Pass 0 finds the scratch size, pass 1 sizes the output, pass 2
 * writes it. The two scratch buffers are one allocation freed afterwards; the output block stays with the part.
 */
typedef struct {
    /** Current pass, 0 to 2. */
    int pass;
    /** first: First scratch buffer. second: Second scratch buffer, following the first. */
    char *first, *second;
    /** Bytes needed per scratch buffer. */
    int size;
    /** Output block for the final polygons. */
    void *output;
    /** Bytes counted or written in output so far. */
    int outputSize;
    /** numPolys: Polygons in the current step. numIndices: Indices in the current step. */
    int numPolys, numIndices;
} ObMerge;

/**
 * Model part record as twenty pointer sized words for relocation.
 * @behavior obRelocate adds the file load address to every nonzero pointer word and clears the chunk bounds word.
 */
typedef struct {
    /** The record's words; 2 to 16 and 18 are relocated, 19 is zeroed, 0, 1 and 17 are left alone. */
    char *w[20];
} RlPart;

/**
 * Source chain DMA tag that references a block of quadwords.
 * @behavior ob.c types gfxtag as a pointer to this while building per part lists and advances it after each tag. The
 * list memory is heap allocated by partPrecalcDmaData.
 */
typedef DmaTagPtr ObDmaTag;

/**
 * The current texture buffer, whose texs table of EmImage records holds each texture's selection packet.
 * @behavior The type ob.h gives thistexbuf; partPrecalcDmaData references the commands of a record from the part's DMA
 * list. The texture system owns it.
 */
typedef TexCache ObTextureBuffer;

/**
 * A skeleton slot as the object code takes it.
 * @behavior relocateParts fills the pose buffer from the rest animation named by arg, zeroing idx while it samples.
 */
typedef Skeleton ObSkeleton;

/**
 * Prop table entry as instance creation reads it: model, skeleton number and cached bones.
 * @behavior obInstNew receives it from the prop system; obBindSkeleton stores the bone mapping in it.
 */
typedef struct {
    /** Prop kind bit (PropDef type). */
    int type;
    /** Loaded model header. */
    ObModel *model;
    /** Name string of the prop (PropDef name). */
    char *name;
    /** Object file number (PropDef obnum). */
    int obnum;
    /** Index into skeletons; only 0 and 1 are bound, -1 means none. */
    int skeleton;
    /** Cached mapping, or null until first bound. */
    ObBones *bones;
} ObSkeletalModel;

/**
 * Position and rotation of one bone.
 * @behavior extractAnimData fills one on relocateParts' stack; it is stored in the skeleton and turned into a
 * scratchpad matrix.
 */
typedef struct {
    /** pos: Translation. rotation: Rotation quaternion. */
    float pos[3], rotation[4];
} Pose;

#endif
