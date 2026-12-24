#ifndef DECAL_LAYOUT_H
#define DECAL_LAYOUT_H

#include "dmatag.h"

#include "types.h"

/**
 * Room view of a prop, used to choose which room's decal slots and draw list a mark on that prop belongs to.
 * @behavior decalTick casts the hit model's owner pointer to this type and passes it to decalGetRoomFromProp. The
 * memory belongs to the prop system; decal code only reads it. The layout lines up with the first four words of
 * DecalProp.
 */
typedef struct {
    /** Two leading words of the prop. Not read through this type; keeps type at offset 8. */
    int rooms[2];
    /**
     * Prop type code. The value 256 marks a moving prop, whose decals go to the pseudo room s_MovingPropRoom instead of
     * room.
     */
    int type;
    /** Room index of the prop, used when type is not 256. */
    int room;
} PropRoom;

typedef float Point[3];

/**
 * One convex polygon of a model chunk that a bullet mark can be clipped against: vertex count, face normal and vertex
 * index list.
 * @behavior Part of the loaded model data reached through DecalFace::polys; decal code only reads it and never frees
 * it. decalTick passes indices and count to decalAddNewDecal, and uses normal to reject neighbour polygons that do not
 * suit the mark. Indices are relative to the first vertex of the chunk (DecalRange::start).
 */
typedef struct {
    /** count: Number of entries in indices. pad: Alignment byte; not accessed. */
    u8 count, pad;
    /** Polygon normal as signed fixed point, 32767 representing 1.0. */
    short normal[3];
    /** count vertex indices into the chunk's vertex array. */
    u8 *indices;
} DecalPoly;

/**
 * Collision record of one model chunk: its bounding box, the choice between the part's two geometry sets, and its
 * polygons.
 * @behavior DecalPart::faces points to an array of these that runs parallel to the chunk list of the chosen geometry
 * set. The data belongs to the loaded model; decal code only reads it. decalTick compares min and max with the box of a
 * clipped edge to find chunks the mark may continue onto.
 */
typedef struct {
    /**
     * min: Lower corner of the chunk's bounding box, in part space. max: Upper corner of the chunk's bounding box, in
     * part space.
     */
    Point min, max;
    /**
     * alternate: Nonzero selects ranges[1] and mesh[1] of the owning part; zero selects index 0. count: Number of
     * entries in polys.
     */
    int alternate, count;
    /** Array of count polygons. */
    DecalPoly *polys;
} DecalFace;

/**
 * One chunk descriptor of a model part, read by decal code for the chunk's first vertex and the end-of-list test.
 * @behavior Elements of the arrays at DecalPart::ranges, part of the loaded model data. decalTick adds start to the
 * mesh vertex pointer to get the base that polygon indices refer to, and walks an array until end is negative.
 */
typedef struct {
    /**
     * pad: Three leading words; not accessed through this type. start: Index of the chunk's first vertex in
     * DecalMesh::vertices. unk: Not accessed through this type; keeps end at its offset. end: A negative value marks
     * the end of the chunk array.
     */
    int pad[3], start, unk, end;
} DecalRange;

/**
 * One of the two geometry sets of a model part, seen only for its vertex positions.
 * @behavior Embedded twice in DecalPart. The pointed-to vertices belong to the loaded model and are only read by decal
 * code.
 */
typedef struct {
    /** First pointer of the geometry block; not accessed through this type. */
    int pad;
    /** Array of 3-float vertex positions shared by the chunks of this set, in part space. */
    Point *vertices;
    /** Remaining four words of the geometry block; not accessed through this type. */
    int rest[4];
} DecalMesh;

/**
 * Byte view of the first word of a model part record, used to fetch the index of the matrix that places the part.
 * @behavior decal.c casts a DecalPart pointer to this type in decalNewDecalMain and decalTick. It aliases DecalPart::id
 * and owns nothing.
 */
typedef struct {
    /** First byte of the record; not read through this type. */
    signed char part;
    /** Index into DecalCreateTarget::matrices for this part; negative means the part has no matrix of its own. */
    signed char matrix;
    /** Third and fourth bytes of the record; not read through this type. */
    short numTris;
} DecalPartHeader;

/**
 * One part record of a hit model as decal code sees it: geometry sets, chunk lists, hit mask and collision faces.
 * @behavior Records are stored in an array that ends where the model header begins (DecalCreateTarget::parts), so the
 * first is found by stepping back by the part count. The header itself is also accessed through this type, only to read
 * that count from id. The data belongs to the loaded model and is read only here.
 * @hazard A pointer of this type to the model header is not a part record; only its id field is meaningful.
 */
typedef struct {
    /**
     * id: Through the header pointer: number of parts in the model. In a part record the same word holds the bytes
     * described by DecalPartHeader. pad: Second word of the record; not accessed.
     */
    int id, pad;
    /**
     * Chunk descriptor arrays for the two geometry sets, chosen by DecalFace::alternate. A null array makes decalTick
     * skip the part as a neighbour.
     */
    DecalRange *ranges[2];
    /** Not accessed through this type; keeps mesh at its offset. */
    int unk;
    /** The two geometry sets, chosen by DecalFace::alternate. */
    DecalMesh mesh[2];
    /**
     * Part visibility bits. When nonzero, the part is considered only if it shares a bit with DecalCreateTarget::mask.
     */
    unsigned short mask;
    /** Not accessed; alignment after mask. */
    short pad46;
    /** Not accessed through this type; keeps faces at its offset. */
    int pad48;
    /** Collision records, one per chunk; null when the part cannot be marked. */
    DecalFace *faces;
} DecalPart;

/**
 * The model instance that a bullet hit, as recorded by the last line test, with what is needed to mark it.
 * @behavior obGetLastHitInst returns the instance; decal code holds it in the pending queue (DecalCreateItem::target)
 * and never allocates or frees it. decalRemoveDecalsFromProp clears queued entries whose prop is going away.
 * DecalProp::model uses the same type to reach the part matrices at draw time.
 * @hazard The pointer in a queued request is only safe while the instance lives; code that destroys a prop MUST call
 * decalRemoveDecalsFromProp.
 */
typedef struct {
    /** Pointer to the model header, which sits just after the part array; the header's first word is the part count. */
    DecalPart *parts;
    /** Array of 4x4 part matrices, indexed by DecalPartHeader::matrix; may be null. */
    float (*matrices)[16];
    /** Instance data not used by decal code. */
    unsigned char pad0[236];
    /**
     * Owning prop object, readable as PropRoom or DecalProp; stored in each mark so that it can follow and be removed
     * with the prop.
     */
    void *prop;
    /** Instance data not used by decal code. */
    u8 padf8[44];
    /** Bit set of enabled parts, tested against DecalPart::mask. */
    unsigned short mask;
} DecalCreateTarget;

#ifdef VERSION_US_1_1
/**
 * One slot of the bullet mark pool: a clipped textured polygon on the world or on a prop. The field set differs between
 * US 1.1 and the other builds.
 * @behavior decalReset allocates the pool s_Decals with memAlloc (500 slots on US 1.1; 500, 400, 265 or 200 by player
 * count elsewhere) and decalEnd drops the pointer. Slots are grouped by 8 rooms and each group is reused as a ring by
 * decalAddNewDecal. A slot is free when room is -1. Outside US 1.1, used slots are also linked into one draw list per
 * room.
 * @invariant count is at least 3 for a stored mark. In the builds with next and prev, a slot is unlinked from its room
 * list before it is reused.
 * @hazard A slot index is not a stable handle: the ring overwrites old slots, while bg.c keeps indices for glass panes
 * and later fades or removes whatever then occupies them.
 */
typedef struct {
    /** Number of vertices in use in point and uv, after clipping. */
    int count;
    /**
     * point: Polygon vertices; only x, y and z are used. Part space for a mark on a prop with a part matrix, prop space
     * for part -1 on US 1.1, otherwise as given by the creator. uv: Texture coordinates of each vertex, clamped to 0..1
     * by the clipper. centre: Impact position (US 1.1 only); decalDraw measures the distance to the eye from it to size
     * the normal offset. normal: Surface normal at the impact (US 1.1 only); decalDraw shifts the vertices along it to
     * lift the mark off the surface.
     */
    float point[8][3], uv[8][2], centre[3], normal[3];
    /** Texture number of the mark, despite the name; -1 marks a free slot. */
    int room;
    /** Room index the mark is drawn in (US 1.1 only). */
    int group;
    /** Index of the prop part matrix that places the mark, or -1. */
    int part;
    /** Prop object the mark sticks to, or null for a mark without one. Not owned. */
    void *prop;
    /**
     * On US 1.1, the opacity factor set by decalSetAlphaScale. Elsewhere, the age fade written by decalAddToDrawList (0
     * to 1 over the slots next due for reuse) and passed to decalDraw.
     */
    float alpha;
    /** 24-bit tint in GS order (red in the low byte); decalDraw puts alpha in the top byte. */
    unsigned int colour;
} Decal;
#else
/**
 * One slot of the bullet mark pool: a clipped textured polygon on the world or on a prop. The field set differs between
 * US 1.1 and the other builds.
 * @behavior decalReset allocates the pool s_Decals with memAlloc (500 slots on US 1.1; 500, 400, 265 or 200 by player
 * count elsewhere) and decalEnd drops the pointer. Slots are grouped by 8 rooms and each group is reused as a ring by
 * decalAddNewDecal. A slot is free when room is -1. Outside US 1.1, used slots are also linked into one draw list per
 * room.
 * @invariant count is at least 3 for a stored mark. In the builds with next and prev, a slot is unlinked from its room
 * list before it is reused.
 * @hazard A slot index is not a stable handle: the ring overwrites old slots, while bg.c keeps indices for glass panes
 * and later fades or removes whatever then occupies them.
 */
typedef struct Decal {
    /**
     * point: Polygon vertices; only x, y and z are used. Part space for a mark on a prop with a part matrix, prop space
     * for part -1 on US 1.1, otherwise as given by the creator. uv: Texture coordinates of each vertex, clamped to 0..1
     * by the clipper.
     */
    float point[8][4], uv[8][2];
    /** Next mark in the room's draw list, or null. */
    struct Decal *next;
    /** Previous mark in the room's draw list, or null at the head. */
    struct Decal *prev;
    /** Number of vertices in use in point and uv, after clipping. */
    int count;
    /** Texture number of the mark, despite the name; -1 marks a free slot. */
    int room;
    /** Index of the s_pDecalDrawList list holding the mark; set to 0 when unlinked. */
    int drawRoom;
    /** Index of the prop part matrix that places the mark, or -1. */
    int part;
    /** Prop object the mark sticks to, or null for a mark without one. Not owned. */
    void *prop;
    /** Opacity factor set by decalSetAlphaScale (1 at creation); multiplied into the vertex alpha. */
    float alphaScale;
    /**
     * On US 1.1, the opacity factor set by decalSetAlphaScale. Elsewhere, the age fade written by decalAddToDrawList (0
     * to 1 over the slots next due for reuse) and passed to decalDraw.
     */
    float alpha;
    /** 24-bit tint in GS order (red in the low byte); decalDraw puts alpha in the top byte. */
    unsigned int colour;
    /** Not accessed; trailing padding of the slot. */
    int pade8[2];
} Decal;
#endif

/**
 * View of a texture preload entry that exposes the texture number assigned to a named decal texture.
 * @behavior decalRestart casts the result of preloadGetTexName to this type and copies tex into s_DecalTextures. The
 * entry belongs to the preload list.
 * @hazard The lookup result is used without a null check; the name MUST have been queued by decalPreload first.
 */
typedef struct {
    /** Preload entry data not used here. */
    unsigned char pad0[20];
    /** Texture number of the loaded texture. */
    int tex;
} DecalTexName;

/**
 * Prop object fields that decal code reads to accept a hit, convert it into prop space and draw marks that follow the
 * prop.
 * @behavior An overlay on the prop system's object: bgLineTest hits and Decal::prop are cast to it. Decal code never
 * writes, allocates or frees it.
 * @hazard Marks keep a pointer to the prop; its owner MUST call decalRemoveDecalsFromProp before the prop is freed or
 * reused.
 */
typedef struct {
    /**
     * pad: Two leading words; not accessed through this type. type: Prop type code. Only 1, 2, 4, 128, 256 and 512 take
     * marks; 2 keeps the hit in the given coordinates and is stored without a prop; 256 is a moving prop. room: Room
     * passed to the background line test that confirms a new request. flags: Bit 0x400 refuses all marks on the prop.
     */
    int pad[2], type, room, flags;
    /** Prop data not used by decal code. */
    int pad14[3];
    /** Model instance of the prop; supplies part matrices and serves the corner tests of obInstLineTest. */
    DecalCreateTarget *model;
    /** Prop data not used by decal code. */
    int pad24[3];
    /**
     * pos: World position of the prop. pad3c: Prop data not used by decal code. pitch: Rotation about X in degrees;
     * used only when rotation is 2. yaw: Rotation about Y in degrees. pad50: Prop data not used by decal code. roll:
     * Rotation about Z in degrees; used only when rotation is 2.
     */
    float pos[3], pad3c[3], pitch, yaw, pad50[2], roll;
    /**
     * pad5c: Prop data not used by decal code. rotation: Rotation mode: 2 builds a ZXY matrix from pitch, yaw and roll;
     * any other value uses yaw alone.
     */
    int pad5c[12], rotation;
} DecalProp;

/**
 * A queued request to create a bullet mark on a model, captured at impact time and processed on a later tick.
 * @behavior s_DecalCreateList is a ring of 15 entries. decalNewDecalMain fills the entry at the write index and commits
 * it only if the background line test succeeds; decalTick consumes one entry per call. A null target cancels an entry.
 * @note When the ring is full the oldest request is dropped before the new one is confirmed, so a rejected hit can
 * still discard a pending mark.
 */
typedef struct {
    /** Bullet type, passed to decalGetBulletTexScaleCol to pick texture, scale and colour. */
    int kind;
    /** Hit model instance, or null once consumed or cancelled. Not owned. */
    DecalCreateTarget *target;
    /**
     * part: Index of the hit part, from obGetLastHitInst. face: Index of the hit chunk within the part. index: Index of
     * the hit polygon within the chunk.
     */
    int part, face, index;
    /**
     * pos: Impact position; converted to prop and part space unless the prop type is 2. normal: Surface normal in the
     * same space as pos; renormalised after conversion.
     */
    float pos[3], normal[3];
} DecalCreateItem;

/**
 * Table entry for one of the twelve bullet mark textures: file name, loaded texture number and base size.
 * @behavior s_DecalTextures is static data. decalPreload queues each name and decalRestart fills in id. Indices 0 to 4
 * serve ordinary bullet hits, 5 to 9 glass cracks, and 10 and 11 the coloured marks of the cheat in
 * decalGetBulletTexScaleCol.
 */
typedef struct {
    /** Texture number, written by decalRestart and copied into Decal::room. */
    int id;
    /** Distance from the impact point to each corner of the unclipped square at scale 1. */
    float f;
    /** Texture file name. */
    char *name;
} DecalTex;

/**
 * A polygon edge that cut a mark while it was clipped, recorded so the mark can be continued on the adjacent surface.
 * @behavior decalTick provides an array of 8 on its stack; decalClipToPoly fills it, at most one entry per polygon
 * edge, and ends a shorter list with from equal to -1.
 */
typedef struct {
    /**
     * from: Position in the polygon's index list where the edge starts, or -1 to end the list. to: Position in the
     * polygon's index list where the edge ends.
     */
    int from, to;
} Edge;

/**
 * One surface polygon that the mark being built has to be drawn on, with the projection point and normal to use for it.
 * @behavior decalTick keeps up to 10 on its stack as a work list: the first is the polygon that was hit and the rest
 * are neighbours found across clipped edges. The list also prevents a polygon from being marked twice.
 */
typedef struct {
    /** part: Part index within the model. face: Chunk index within the part. index: Polygon index within the chunk. */
    int part, face, index;
    /**
     * pos: Centre of the mark, projected onto this polygon's plane when the surfaces are not parallel. normal: Unit
     * normal used to build the mark on this polygon.
     */
    Point pos, normal;
} DecalHit;

/**
 * Player object fields that mark drawing needs: the camera position and the world to clip matrix.
 * @behavior The type of currentplayer inside decal.c, an overlay on the player record owned by the player system. Read
 * only, by decalDraw.
 */
typedef struct {
    /** Player data not used here. */
    unsigned char pad[884];
    /** Camera position in world space; read only by the US 1.1 build to size the normal offset. */
    float eye[3];
    /** Player data not used here. */
    unsigned char pad380[872];
    /** The player's combined view and projection matrix, taking world space to clip space. */
    float *projection;
} DecalPlayer;

#endif
