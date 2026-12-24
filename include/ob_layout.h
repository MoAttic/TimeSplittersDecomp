#ifndef OB_LAYOUT_H
#define OB_LAYOUT_H

#include "dmatag.h"
#include "em_layout.h"
#include "preload_layout.h"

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
    /** Record data not used here. */
    char pad8[60];
    /** World position. */
    float pos[3];
    /** Record data not used here. */
    char pad50[48];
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
 * Prop flag word as instance drawing reads it.
 * @behavior obInstGfx casts ObInst::owner to this; the prop system owns the object.
 */
typedef struct {
    /** Prop data not used here. */
    int pad0[4];
    /**
     * Bit 0x100 hides the instance; bit 0x1000000 shifted left by the player number makes it visible to that player.
     */
    unsigned int flags;
} OgProp;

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
 * rewrites offset, and a value of -1 ends the list.
 */
typedef struct {
    /**
     * On disk a texture number, or a file offset of embedded data; after loading, the value used to index the texture
     * buffer's records. -1 ends the list.
     */
    int offset;
    /** Not accessed by ob.c. */
    int pad[2];
    /** Bit 0x10000000, tested on the first entry for the whole list, marks textures embedded in the model file. */
    unsigned int flags;
} ObTexInfo;

/**
 * Prop fields that bullet and explosion lighting reads and caches: id and last explosion light.
 * @behavior bgBulletGetClosest reaches it through ObInst::owner. The prop system owns the object; builds other than US
 * 1.1 write the cache.
 */
typedef struct {
    /**
     * pad: Leading prop words; not used here. id: Prop id; 201 to 204 are the four players, whose muzzle flash is
     * checked first.
     */
    int pad[3], id;
    /** Prop data not used here. */
    unsigned char pad10[532];
    /** Cached explosion light colour as 0xRRGGBB00; 0xffffffff for none. */
    unsigned int explosion;
    /** Cached centre of that explosion. */
    float pos[3];
} ObLightOwner;

/**
 * The words of a model instance that are cleared to delete it.
 * @behavior obInstDelete writes through it and counts the freed slot in num_deleted_instances; obInstNew reuses a slot
 * whose first word is 0. The heap memory the instance used is not freed here.
 */
typedef struct {
    /** The instance's model pointer; 0 marks the slot free. */
    int kind;
    /** Not touched. */
    unsigned char pad4[20];
    /** The word holding the light direction output pointer; cleared. */
    int timer;
    /** The word holding the light colour output pointer; cleared. */
    int unk1c;
} ObInstDel;

/**
 * Instance of a muzzle flash prop, seen for its part mask.
 * @behavior Reached through ObFlash::state; read only by bgBulletGetClosest.
 */
typedef struct {
    /** Instance data not used here. */
    unsigned char pad[292];
    /** Part mask of the instance; bit 0 set means the flash is showing. */
    unsigned short flags;
} ObFlashState;

/**
 * Muzzle flash prop of a hand, seen for its instance pointer.
 * @behavior Reached through ObHand::flash; the prop system owns it.
 */
typedef struct {
    /** Prop data not used here. */
    unsigned char pad[32];
    /** The prop's model instance. */
    ObFlashState *state;
} ObFlash;

/**
 * One hand of a player as lighting reads it: flash prop and position.
 * @behavior Embedded in ObPlayer::hand; bgBulletGetClosest passes it to gunGetBulletType and uses pos as the light
 * position.
 */
typedef struct {
    /** Hand state not used here. */
    unsigned char pad[12];
    /** Muzzle flash prop, or null. */
    ObFlash *flash;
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
 * A light emitting bullet as instance lighting sees it: list links, colour and position.
 * @behavior bulletGetClosest returns pointers to the bullet system's records; MuzzleFlashBullet is a static one that
 * bgBulletGetClosest refills for muzzle flashes and explosions, so its contents last only until the next call.
 */
typedef struct {
    /** type: Bullet type. next: Next record in the bullet list. prev: Previous record. Not used by lighting. */
    int type, next, prev;
    /** colour: Light colour, three floats. pos: World position. */
    float colour[3], pos[3];
} ObBullet;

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
    /** Not accessed by ob.c. */
    int pad08;
    /**
     * textures: Texture list from the file. textureOverride: Heap copy of an embedded texture list, used instead of
     * textures when not null.
     */
    void *textures, *textureOverride;
    /** Per geometry set, a table with one VIF packet block pointer per part. */
    void *vifData[2];
    /** Per geometry set, a table with one DMA list pointer per part; null entries on level 102. */
    void *dmaData[2];
    /** Nonzero once the textures are loaded. */
    int loaded;
    /** Texture buffer 1 to 4 holding embedded textures; 0 for numbered textures, -1 before one is chosen. */
    int buf;
} ObModel;

/**
 * The model header as the texture loading code takes it.
 * @behavior obLoad, obLoadTextures, obFreeTextures and obSetTexList use textures, textureOverride, loaded and buf.
 */
typedef ObModel ObTex;

/**
 * One placed instance of a model: owner prop and drawing overrides.
 * @behavior obReset allocates the pool obinstances (300 entries of 328 bytes, 20 on level 102); obInstNew takes a slot
 * and obInstDelete frees it. The model pointer is the first word, and other views name the remaining offsets
 * (LightInstance, ObSkeletonInstance, ObInstAnim, ObLineInst).
 * @hazard obInstNew does not check the slot count against max_instances.
 */
typedef struct {
    /** Model pointer, matrix pointers, skeleton, animation and light state. */
    unsigned char pad[244];
    /** Prop that owns the instance. Not owned by the instance. */
    ObLightOwner *owner;
    /** Drawing data not named here, including the double buffer tables. */
    unsigned char padF8[48];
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
 * Prop fields that cache the two nearest lights of its instance.
 * @behavior Reached through LitInst::lighting. bglightGet rewrites the cache about once every eight frames per
 * instance, or when a cached light is 20 units or more away.
 */
typedef struct {
    /** Prop data not used here. */
    char pad[544];
    /**
     * a: Index into bglights of the nearest light, or -1. b: Index into bglights of the second nearest light, or -1.
     */
    short a, b;
} Lighting;

/**
 * Instance view used by the light search to reach the owner's light cache.
 * @behavior bglightGet receives instances as this type and derives the slot number from their position in obinstances,
 * so its size must equal the instance size.
 */
typedef struct {
    /** Instance data not used here. */
    char pad[244];
    /** The owner prop, seen as its light cache. */
    Lighting *lighting;
    /** Rest of the instance; keeps the stride at 328 bytes. */
    char end[80];
} LitInst;

/**
 * Prop fields that instance lighting reads: kind, id, position, yaw and light preset.
 * @behavior Reached through LightInstance::source; the prop system owns the object and ob.c only reads it.
 */
typedef struct {
    /**
     * pad: Leading prop words. kind: Prop kind code; 8, 4096 and (outside US 1.1) 2048 light from one unit higher, and
     * 2048 adds the first matrix translation to pos. id: Prop id; 201 to 204 are players, lit from their eye position.
     */
    int pad[2], kind, id;
    /** Prop data not used here. */
    char reserved[32];
    /** pos: World position. unused: Prop data not used here. yaw: Rotation about Y in degrees. */
    float pos[3], unused[4], yaw;

#ifdef VERSION_US_1_1
    /** Prop data not used here; its length differs on US 1.1. */
    char rest[480];
#else
    /** Prop data not used here; its length differs on US 1.1. */
    char rest[496];
#endif
    /** Row of the theta and phi tables used on level 102, or -1 to leave the lighting unchanged. */
    int preset;
} LightSource;

/**
 * Instance view used to compute and store its per frame lighting.
 * @behavior obInstLightUpdate reads the model, matrices and source and writes the direction and colour outputs, which
 * obInstNew places in scratchpad memory. It keeps smoothed light positions and colours in the instance between frames.
 */
typedef struct {
    /** Model header, read for numMatrices. */
    ObModel *model;
    /** Array of part matrices, or null. */
    float (*matrix)[16];
    /** Four further matrix output pointers; not used by the lighting update. */
    int unused[4];
    /**
     * directions: Per matrix output of 16 floats holding the three light directions in part space. colours: Output of
     * 16 floats: two light colours, the bullet light colour and the ambient colour.
     */
    float (*directions)[16], *colours;
    /** Lights used last update for the two slots, or null. */
    Light *previous[2];
    /** position: Smoothed position of each of the two lights. rgb: Smoothed colour of each of the two lights. */
    float position[2][3], rgb[2][3];
    /** Instance data not used here. */
    char pad[156];
    /** Owner prop. */
    LightSource *source;
} LightInstance;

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
 * Instance view holding per frame DMA lists and vertex colour buffers, so that colours can change while the last frame
 * draws.
 * @behavior obPrecalcDbufGfxData, called from room lighting on first use, heap allocates the tables, lists and buffers;
 * index 0 or 1 in each table is the frame.
 */
typedef struct {
    /** Model header. */
    ObModel *model;
    /** Instance data not used here. */
    int pad[62];
    /** Per frame and geometry set, a table of per part DMA lists. */
    int **dma[2][2];
    /** Per frame and geometry set, a table of per part colour buffers. */
    int **data[2][2];
    /** Set to 1; assembled drawing code tests it to use these lists. */
    int active;
} ObDoubleBuffer;

/**
 * Bone to part matrix mapping of a skinned model, with two saved bone matrices.
 * @behavior obBindSkeleton allocates it and its arrays the first time a model is bound and caches it in the prop table
 * entry for later instances.
 */
typedef struct {
    /** Part matrix index for each animation bone. */
    int *matrixToPart;
    /** Y translation of the first matrix after posing, stored as a float in an int member. */
    int rootY;
    /** Part matrix indices of bones 0, 1, 2, 11, 6 and 10, in that order. */
    int boneMatrix[6];
    /** Bone number of each part. */
    int *partToBone;
    /** Copies of the posed matrices of bones 11 and 2. */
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
 * A skeleton slot as the object code takes it.
 * @behavior relocateParts fills the pose buffer from the rest animation named by arg, zeroing idx while it samples.
 */
typedef Skeleton ObSkeleton;

/**
 * Prop table entry as instance creation reads it: model, skeleton number and cached bones.
 * @behavior obInstNew receives it from the prop system; obBindSkeleton stores the bone mapping in it.
 */
typedef struct {
    /** Entry word before the model. */
    unsigned char pad04[4];
    /** Loaded model header. */
    ObModel *model;
    /** Name words; not used here. */
    unsigned char pad08[8];
    /** Index into skeletons; only 0 and 1 are bound, -1 means none. */
    int skeleton;
    /** Cached mapping, or null until first bound. */
    ObBones *bones;
} ObSkeletalModel;

/**
 * Instance view of the skeleton and bone mapping pointers.
 * @behavior obBindSkeleton sets both; obInstNew clears them for unskinned instances. Neither pointed object is owned by
 * the instance.
 */
typedef struct {
    /** Instance data not used here. */
    unsigned char pad[88];
    /** Skeleton slot, or null. */
    const ObSkeleton *skeleton;
    /** Shared bone mapping of the model, or null. */
    ObBones *bones;
} ObSkeletonInstance;

/**
 * Animation state of an instance as reset when a new animation is set.
 * @behavior obInstSetAnim writes it. The words are the two animation slots that anim.c reads as AnimSlot a and b.
 */
typedef struct {
    /** Instance data not used here. */
    unsigned char pad0[96];
    /** Animation number of the primary slot. */
    int anim;
    /** Current frame word of the primary slot; reset to 0. */
    int frame;
    /** Position and previous position of the primary slot; reset to 0. */
    int blendA[6];
    /** Further motion values x, y and z of the primary slot; reset to 0. */
    int blendB[3];
    /** Playback speed of the primary slot; anim.c treats it as a float. */
    float speed;
    /** Time and done words; not reset here. */
    unsigned char pad90[12];
    /** Side of the primary slot; reset to -1. */
    int unk9c;
    /** Animation number and frame of the second slot; not reset here. */
    unsigned char pada0[8];
    /** Position and first two previous position words of the second slot; reset to 0. */
    int unka8[5];
    /** Last previous position word of the second slot; reset to 0. */
    int unkbc;
    /** The x, y and z motion values of the second slot; reset to 0. */
    int unkc0[3];
    /** Speed, time and done words of the second slot; not reset here. */
    unsigned char padcc[16];
    /** Side of the second slot; reset to -1. */
    int unkdc;
} ObInstAnim;

/**
 * A 4x4 float matrix with translation in the last row.
 * @behavior Used by value for stack temporaries and as the element type of instance matrix arrays.
 */
typedef struct {
    /** Rows and columns; value[3][0] to [2] are the translation. */
    float value[4][4];
} ObMatrix;

/**
 * Instance view used to copy posed bone matrices to part matrices.
 * @behavior matrixAlign walks the model's parts through it and records the bone mapping.
 */
typedef struct {
    /** Model header. */
    ObModel *model;
    /** Destination array indexed by ObPart::matrix. */
    ObMatrix *matrices;
    /** Instance data not used here. */
    unsigned char pad08[84];
    /** Mapping whose matrixToPart is filled. */
    ObBones *bones;
} ObMatrixAlignment;

/**
 * Position and rotation of one bone.
 * @behavior extractAnimData fills one on relocateParts' stack; it is stored in the skeleton and turned into a
 * scratchpad matrix.
 */
typedef struct {
    /** pos: Translation. rotation: Rotation quaternion. */
    float pos[3], rotation[4];
} Pose;

/**
 * Prop fields a line test needs to bring the line into model space.
 * @behavior Reached through ObLineInst::owner; the prop system owns it.
 */
typedef struct {
    /** pad: Leading prop words. type: Prop type; 2 means the model is already in world space. */
    int pad[2], type;
    /** Prop data not used here. */
    char pad12[36];
    /**
     * pos: World position. pad60: Prop data not used here. rx: Rotation about X in degrees, used when rotation is 2.
     * ry: Rotation about Y in degrees. pad80: Prop data not used here. rz: Rotation about Z in degrees, used when
     * rotation is 2.
     */
    float pos[3], pad60[3], rx, ry, pad80[2], rz;
    /** Prop data not used here. */
    char pad92[48];
    /** 2 selects a ZXY rotation; otherwise only ry applies. */
    int rotation;
} ObLineOwner;

/**
 * Instance fields used to test a line against a model's collision polygons.
 * @behavior obInstLineTest reads it and records the instance as the possible last hit; callers must keep it alive while
 * that record is used.
 */
typedef struct {
    /** Model header; parts precede it. */
    ObModel *model;
    /** Part matrices indexed by ObPart::matrix. */
    ObMatrix *matrices;
    /** Instance data not used here. */
    char pad[236];
    /** Prop that places the instance. */
    ObLineOwner *owner;
    /** Instance data not used here. */
    char pad248[44];
    /** Enabled part bits; a part with a nonzero mask is tested only if it shares a bit. */
    unsigned short mask;
} ObLineInst;

#endif
