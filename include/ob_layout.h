#ifndef OB_LAYOUT_H
#define OB_LAYOUT_H

typedef struct {
    unsigned char pad[152];
} ObBgLight;

typedef struct {
    int (*packets)[4];
    float (*xyz)[3];
} ObGeometry;

typedef struct {
    int pad0[4];
    unsigned int flags;
} OgProp;

typedef struct {
    signed char kind;
    signed char matrix;
    signed char parent;
    signed char child;
    signed char next;
    unsigned char pad5;
    signed char numlights;
    unsigned char numpoints;
    int *chunks[2];
    ObBgLight *lights;
    ObGeometry geometry0;
    unsigned char pad1c[16];
    ObGeometry geometry1;
    unsigned char pad34[28];
} ObPart;

typedef struct {
    int offset;
    int pad[2];
    unsigned int flags;
} ObTexInfo;

typedef struct {
    int pad[3], id;
    unsigned char pad10[532];
    unsigned int explosion;
    float pos[3];
} ObLightOwner;

typedef struct {
    int kind;
    unsigned char pad4[20];
    int timer;
    int reserved1c;
} ObInstDel;

typedef struct {
    unsigned char pad0[12];
    void *texlist;
    unsigned char pad10[20];
    int loaded;
    int buf;
} ObTex;

typedef struct {
    unsigned char pad0[16];
    int *data;
} ObPreloadInfo;

typedef struct {
    unsigned char pad0[36];
    int preloaded;
} ObPreloadTail;

typedef struct {
    unsigned char pad[292];
    unsigned short flags;
} ObFlashState;

typedef struct {
    unsigned char pad[32];
    ObFlashState *state;
} ObFlash;

typedef struct {
    unsigned char pad[12];
    ObFlash *flash;
    float pos[3];
    unsigned char pad1c[164];
} ObHand;

typedef struct {
    unsigned char pad[228];
    float velocity[3];
    unsigned char padf0[168];
    ObHand hand[2];
    unsigned char pad318[980];
    float *viewMatrix;
    unsigned char pad6ec[44];
} ObPlayer;

typedef struct {
    int pad[3];
    float colour[3], pos[3];
} ObBullet;

typedef struct {
    int numparts;
    int numMatrices;
    int pad08;
    void *textures, *textureOverride;
    void *vifData[2];
    void *dmaData[2];
} ObModel;

typedef struct { unsigned char pad[244]; ObLightOwner *owner; unsigned char padF8[48]; int blendMode, ditherMatrix, zbMode, fixedRgba; float f312; int c1, c2, c3; } ObInst;

typedef struct { char pad[6]; short directional; char pad8[60]; float pos[3]; char pad50[48]; float dir[3]; unsigned int colour; int pad90; unsigned char intensity; } Light;

typedef struct { Light *light; float x, y, z, dist; int pad; } LightTest;

typedef struct { char pad[544]; short a, b; } Lighting;

typedef struct { char pad[244]; Lighting *lighting; char end[80]; } LitInst;

typedef struct {
    int pad[2], kind, id;
    char reserved[32];
    float pos[3], unused[4], yaw;

#ifdef VERSION_US_1_1
    char rest[480];
#else
    char rest[496];
#endif
    int preset;
} LightSource;

typedef struct {
    ObModel *model;
    float (*matrix)[16];
    int unused[4];
    float (*directions)[16], *colours;
    Light *previous[2];
    float position[2][3], rgb[2][3];
    char pad[156];
    LightSource *source;
} LightInstance;

typedef struct {
    int pad, firstPacket, pad8, firstVertex;
} ObChunkRange;

struct ObBounds { float min[3], max[3]; };

typedef struct {
    unsigned char count;
    short normal[3];
    unsigned char *indices;
} ObPolygon;

typedef struct {
    struct ObBounds bounds;
    void *mode;
    int index;
    ObPolygon *polys;
} ObChunkBounds;

typedef struct {
    int pass;
    char *first, *second;
    int size;
    void *output;
    int outputSize;
    int numPolys, numIndices;
} ObMerge;

typedef struct {
    char *w[20];
} RlPart;

typedef struct {
    int (*packets)[4];
    float (*xyz)[3];
    int (*st)[4];
    int *rgba, *indices;
    float (*normals)[3];
} ObDmaGeometry;

typedef struct {
    int texture, firstPacket, packets, start, vertices, format;
} ObVifChunk;

typedef struct {
    unsigned char type;
    unsigned char pad[7];
    ObVifChunk *chunks[2];
    int pad10;
    ObDmaGeometry geometry[2];
    unsigned char pad44[12];
} ObVifPart;

typedef struct {
    unsigned short count;
    unsigned char pad, type;
    void *address;
    int extra[2];
} ObDmaTag;

typedef struct {
    int pad[8];
    void *commands;
    int pad24;
} ObTexture;

typedef struct {
    int pad;
    ObTexture *textures;
} ObTextureBuffer;

typedef struct {
    int pad[3], start, size, last;
} ObDmaEntry;

typedef struct {
    int pad[2];
    ObDmaEntry *entries[2];
    int pad10[4];
    int *data0;
    int pad24[5];
    int *data1;
    int pad3c[5];
} ObDmaPart;

typedef struct {
    ObModel *model;
    int pad[62];
    int **dma[2][2];
    int **data[2][2];
    int active;
} ObDoubleBuffer;

typedef struct {
    int offset;
    int pad4[4];
    int last;
} PsTexEntry;

typedef struct {
    signed char type;
    signed char matrix;
    unsigned char pad2;
    signed char child;
    signed char next;
    unsigned char pad5[3];
    PsTexEntry *tex0;
    PsTexEntry *tex1;
    unsigned char pad10[80 - 16];
} PsPart;

typedef struct {
    int *matrixToPart;
    int rootY;
    int boneMatrix[6];
    int *partToBone;
    void *matrices[2];
    int pad2c;
} ObBones;

typedef struct {
    unsigned char pad[16];
    void *model;
} ObSkeleton;

typedef struct {
    unsigned char pad04[4];
    ObModel *model;
    unsigned char pad08[8];
    int skeleton;
    ObBones *bones;
} ObSkeletalModel;

typedef struct {
    unsigned char pad[88];
    const ObSkeleton *skeleton;
    ObBones *bones;
} ObSkeletonInstance;

typedef struct {
    unsigned char pad0[96];
    int anim;
    int frame;
    int blendA[6];
    int blendB[3];
    float speed;
    unsigned char pad90[12];
    int reserved9c;
    unsigned char pada0[8];
    int reserveda8[5];
    int reservedbc;
    int reservedc0[3];
    unsigned char padcc[16];
    int reserveddc;
} ObInstAnim;

typedef struct {
    int pad0[10];
    int texbuf;
} OgModel;

typedef struct {
    float value[4][4];
} ObMatrix;

typedef struct {
    ObModel *model;
    ObMatrix *matrices;
    unsigned char pad08[84];
    ObBones *bones;
} ObMatrixAlignment;

typedef struct { float pos[3], rotation[4]; } Pose;

typedef struct { int pad; Pose *poses; int count, saved; } Rig;

typedef struct { int pad[2], count; } Animation;

typedef struct {
    int pad0[3];
    int start;
    unsigned int count;
    int last;
} ThEntry;

typedef struct {
    int pad0;
    float *verts;
    int pad8[2];
    unsigned char (*indices)[4];
    float *norms;
} ThGeom;

typedef struct {
    int pad0[2];
    ThEntry *list, *alternate;
    int pad10;
    ThGeom geom, alternateGeom;
} ThPart;

typedef struct {
    int pad[2], type;
    char pad12[36];
    float pos[3], pad60[3], rx, ry, pad80[2], rz;
    char pad92[48];
    int rotation;
} ObLineOwner;

typedef struct {
    ObModel *model;
    ObMatrix *matrices;
    char pad[236];
    ObLineOwner *owner;
    char pad248[44];
    unsigned short mask;
} ObLineInst;

#endif
