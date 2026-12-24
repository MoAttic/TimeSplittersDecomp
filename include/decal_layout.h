#ifndef DECAL_LAYOUT_H
#define DECAL_LAYOUT_H

#include "dmatag.h"
#include "ob_layout.h"
#include "prop_layout.h"

#include "types.h"

typedef float Point[3];

/**
 * One convex polygon of a model chunk that a bullet mark can be clipped against: vertex count, face normal and vertex
 * index list.
 * @behavior Part of the loaded model data reached through DecalFace::polys; decal code only reads it and never frees
 * it. decalTick passes indices and count to decalAddNewDecal, and uses normal to reject neighbour polygons that do not
 * suit the mark. Indices are relative to the first vertex of the chunk (ObVifChunk::start).
 */
typedef struct {
    /** Number of entries in indices. */
    u8 count;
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
 * One of the two geometry sets of a model part: the packet headers and the vertex arrays they draw.
 * @behavior Embedded twice in DecalPart. The arrays are loaded model data; decal code reads only the positions.
 */
typedef struct {
    /** Array of 16 byte GIF packet headers. */
    int (*packets)[4];
    /** Array of 3-float vertex positions shared by the chunks of this set, in part space. */
    Point *vertices;
    /** Texture coordinate array of the set. */
    void *texCoords;
    /** Vertex colour array of the set. */
    void *colours;
    /** Four matrix bind bytes per vertex, used by skinned parts. */
    unsigned char (*bindBytes)[4];
    /** Normals, three floats per vertex, or null. */
    float *normals;
} DecalMesh;

/**
 * One 80 byte part record of a hit model as decal code sees it: hierarchy bytes, chunk lists, geometry sets, hit mask
 * and collision faces.
 * @behavior The records form an array that ends where the model header (PropObModel) begins, so the first is found by
 * stepping back by the header's part count. The data belongs to the loaded model and is read only here.
 */
typedef struct {
    /** Part kind; not read by decal code. */
    signed char kind;
    /** Index into ObInstance::mtx for this part; negative means the part has no matrix of its own. */
    signed char matrix;
    /** Index of the parent part; not read by decal code. */
    signed char parent;
    /** Index of the first child part; not read by decal code. */
    signed char child;
    /** Index of the next sibling part; not read by decal code. */
    signed char next;
    /** Not accessed. */
    u8 pad5;
    /** Number of records in lights. */
    signed char numlights;
    /** Number of extra points in points. */
    u8 numpoints;
    /**
     * Chunk descriptor arrays for the two geometry sets, chosen by DecalFace::alternate; a negative format ends each.
     * A null array makes decalTick skip the part as a neighbour.
     */
    ObVifChunk *chunks[2];
    /** Light records of the part; not read by decal code. */
    ObBgLight *lights;
    /** The two geometry sets, chosen by DecalFace::alternate. */
    DecalMesh mesh[2];
    /** Part visibility bits. When nonzero, the part is considered only if it shares a bit with the instance flags. */
    unsigned short mask;
    /** Extra points transformed with the second geometry set; not read by decal code. */
    Point *points;
    /** Collision records, one per chunk; null when the part cannot be marked. */
    DecalFace *faces;
} DecalPart;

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
 * room. The slot is quadword aligned for the vector unit, which rounds it to 240 bytes outside US 1.1.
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
} __attribute__((aligned(16))) Decal;
#endif

/** The prop record under the name decal.h uses for marked props; decal code only reads it. */
typedef Prop DecalProp;

/**
 * A queued request to create a bullet mark on a model, captured at impact time and processed on a later tick.
 * @behavior s_DecalCreateList is a ring of 15 entries. decalNewDecalMain fills the entry at the write index and commits
 * it only if the background line test succeeds; decalTick consumes one entry per call. A null target cancels an entry.
 * @note When the ring is full the oldest request is dropped before the new one is confirmed, so a rejected hit can
 * still discard a pending mark.
 * @hazard The target pointer is only safe while the instance lives; code that destroys a prop MUST call
 * decalRemoveDecalsFromProp.
 */
typedef struct {
    /** Bullet type, passed to decalGetBulletTexScaleCol to pick texture, scale and colour. */
    int kind;
    /** Hit model instance, or null once consumed or cancelled. Not owned. */
    ObInstance *target;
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
 * only, by decalDraw. eye is at the offset of CamPlayer::camera and projection at that of CamPlayer::combined;
 * cam_layout.h declares its own window object, so decal.c cannot include it.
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
