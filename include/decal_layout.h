#ifndef DECAL_LAYOUT_H
#define DECAL_LAYOUT_H

typedef unsigned char u8;

typedef struct {
    int unk0[2];
    int type;
    int room;
} PropRoom;

typedef float Point[3];

typedef struct {
    u8 count, pad;
    short normal[3];
    u8 *indices;
} DecalPoly;

typedef struct {
    Point min, max;
    int alternate, count;
    DecalPoly *polys;
} DecalFace;

typedef struct {
    int pad[3], start, unk, end;
} DecalRange;

typedef struct {
    int pad;
    Point *vertices;
    int rest[4];
} DecalMesh;

typedef struct {
    signed char unk0;
    signed char matrix;
    short unk2;
} DecalPartHeader;

typedef struct {
    int id, pad;
    DecalRange *ranges[2];
    int unk;
    DecalMesh mesh[2];
    unsigned short mask;
    short pad46;
    int pad48;
    DecalFace *faces;
} DecalPart;

typedef struct {
    DecalPart *parts;
    float (*matrices)[16];
    unsigned char pad0[236];
    void *prop;
    u8 padf8[44];
    unsigned short mask;
} DecalCreateTarget;

#ifdef VERSION_US_1_1
typedef struct {
    int count;
    float point[8][3], uv[8][2], centre[3], normal[3];
    int room;
    int group;
    int part;
    void *prop;
    float alpha;
    unsigned int colour;
} Decal;
#else
typedef struct Decal {
    float point[8][4], uv[8][2];
    struct Decal *next;
    struct Decal *prev;
    int count;
    int room;
    int unkd0;
    int part;
    void *prop;
    float unkdc;
    float alpha;
    unsigned int colour;
    int pade8[2];
} Decal;
#endif

typedef struct {
    unsigned char pad0[20];
    int tex;
} DecalTexName;

typedef struct {
    int pad[2], type, room, flags;
    int pad14[3];
    DecalCreateTarget *model;
    int pad24[3];
    float pos[3], pad3c[3], pitch, yaw, pad50[2], roll;
    int pad5c[12], rotation;
} DecalProp;

typedef struct {
    int unk0;
    DecalCreateTarget *target;
    int part, face, index;
    float pos[3], normal[3];
} DecalCreateItem;

typedef struct {
    int id;
    float f;
    char *name;
} DecalTex;

typedef struct {
    int from, to;
} Edge;

typedef struct {
    int part, face, index;
    Point pos, normal;
} DecalHit;

typedef struct { unsigned short qwc; unsigned char pad, id; void *next; unsigned int rest[2]; } DmaTag;

typedef struct {
    unsigned char pad[884];
    float eye[3];
    unsigned char pad380[872];
    float *projection;
} DecalPlayer;

#endif
