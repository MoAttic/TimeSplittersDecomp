#ifndef BG_LAYOUT_H
#define BG_LAYOUT_H

struct BgLoadOb {
    int pad0[3];
    void *textures;
    int pad10[5];
    int unk24;
};

typedef struct {
    unsigned char pad0[12];
    int count;
    unsigned char items[1][40];
} BgGlassList;

typedef struct {
    int id;
    int room;
    unsigned char pad8[36];
} BgTileVolume;

typedef struct {
    int id;
    unsigned char pad4[4];
    float pos[3];
    float dir[3];
    unsigned char pad20[4];
    float ang;
    unsigned char pad28[4];
} BgVolume;

typedef struct {
    unsigned char pad0[292];
    unsigned short flags;
} BgRoomOb;

typedef struct {
    unsigned char pad0[12];
    int room;
    unsigned char pad10[16];
    BgRoomOb *ob;
    unsigned char pad24[100];
    int unk88;
    int unk8c;
} BgRoomProp;

typedef struct {
    float hp;
    unsigned char pad4[172];
    int marks[4];
} BgRoomGlassState;

typedef struct {
    unsigned char pad0[384];
    int *prop;
    unsigned char pad184[408];
    int fallback;
    unsigned char pad320[108];
    int count;
    int rooms[212];
    unsigned char pad6e0[60];
} RoomPlayer;

typedef struct {
    float min[3];
    float max[3];
    int pad[6];
} BgPortalBounds;

typedef struct {
    int pad[6];
    int left;
    int top;
    int right;
    int bottom;
    int needsClip;
    int unk2c;
} BgPortalClip;

typedef struct {
    int pad[10];
    int needsClip;
    int unk2c;
} BgPortalBackFaceState;

typedef float BgPortalMatrix[4][4];

typedef struct {
    unsigned char pad00[896];
    int viewRoom;
    int fallbackRoom;
    unsigned char pad388[856];
    BgPortalMatrix *viewMatrix;
    BgPortalMatrix *projectionMatrix;
} BgPortalPlayer;

typedef struct {
    int pad[8];
    void *packet;
    int flags;
} GlassTexture;

typedef struct {
    float position[3];
    unsigned char pad0c[28];
} BgSmashVertex;

typedef struct {
    float hp;
    int texture;
    int material;
    int pad0c;
    BgSmashVertex vertices[4];
    unsigned char padb0[16];
    unsigned int flags;
} BgSmashPane;

typedef struct {
    unsigned char pad00[8];
    int type;
    int room;
    unsigned int flags;
    unsigned char pad14[332];
    int *character;
} BgSwipeProp;

typedef struct {
    unsigned char pad00[32];
    int *hit;
} BgMoveDamage;

typedef struct {
    int *parts;
    unsigned char pad04[88];
    BgMoveDamage *damage;
} BgMoveChr;

typedef struct {
    unsigned char pad00[32];
    BgMoveChr *chr;
} BgMoveProp;

typedef struct {
    unsigned char pad0000[3020];
    BgMoveProp *prop;
    unsigned char pad0bd0[1600];
} BgMoveChrInfo;

typedef struct {
    unsigned char pad0[176];
    int decals[4];
} GlassPaneD;

typedef struct {
    unsigned char pad00[72];
    int gametype;
    int pad4c;
    unsigned int flags;
} BgGameParms;

typedef struct {
    float hp;
    int tex;
} BgGlass;

typedef struct {
    struct BgLoadOb *ob;
    int *portals;
    struct BgFloorList **floors;
    struct BgWall **walls;
    BgGlass **glass;
    float bbmin[3];
    float bbmax[3];
} BgRoom;

typedef struct BgFloorList {
    int count;
    unsigned short pad4;
    unsigned short flags;
    float verts[3][3];
} BgFloorList;

typedef struct BgWall {
    int flags;
    float vert1[3];
    float h1;
    float vert2[3];
    float h2;
} BgWall;

typedef struct {
    int r1;
    int r2;
    float normal[3];
    short numverts;
    unsigned short flags;
    float verts[1][3];
} BgPortal;

typedef struct {
    int r1;
    int r2;
} BgTilePortal;

typedef struct {
    int id; float x,y,z; int rot; unsigned short seal; int colour, gridx, gridz;
} BgTransformTile;

typedef struct {
    int level;
    int minx;
    int unk8;
    int maxx;
    int unk10;
} RoomData;

typedef struct {
    BgRoom *rooms;
    BgTilePortal **portals;
    int (*textures)[4];
    BgTileVolume *volumes;
    int numrooms;
    int numportals;
    int numtextures;
    int numvolumes;
    int roombase;
    int portalbase;
    int texbase;
    int x,z;
    unsigned short seal;
    int colour;
} BgTile;

typedef struct {
    int count;
    BgRoomProp *props[1];
} BgRoomProps;

typedef struct {
    float bbmin[3];
    float bbmax[3];
    float wallbbmin[3];
    float wallbbmax[3];
} BgRoomBB;

typedef struct Preload {
    int type;
    struct Preload *next;
    int sector;
    void *name;
    void *arg;
    int loaded;
} Preload;

typedef struct {
    int pad;
    float x;
    float y;
    float z;
    int rotation;
} BgRoomTransform;

typedef struct {
    int type;
    int size;
} BgChunk;

typedef struct {
    int mode;
    float speed, phase;
    unsigned int mask, base, colour;
} BgInitialLight;

typedef struct {
    float v[3];
} BgPoint;

typedef struct {
    int number;
    int data[3];
} BgTextureRef;

typedef struct {
    float x;
    float y;
    float z;
    float w;
    int code;
} BgClipVertex;

typedef struct {
    BgClipVertex *vertices[20];
    int count;
} BgClipPolygon;

typedef unsigned int GWord;

typedef struct {
    float position[3], st[3], colour[4];
} GlassVertex;

typedef struct {
    float hp;
    int texture, material, pad;
    GlassVertex v[4];
} GlassPanel;

typedef struct {
    unsigned short qwc;
    unsigned char pad, id;
    void *next;
    int reserved[2];
} GlassTag;

typedef struct {
    void *entries;
    GlassTexture *texs;
} GlassTextureBuffer;

typedef struct {
    float x, y, z;
} BgLineVector;

typedef struct {
    float position[3];
    float delta[3];
    float normal[3];
    int room;
    int index;
} BgGlassHit;

#endif
