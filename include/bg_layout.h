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
} BgPortalView;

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

#endif
