/* TimeSplitters (USA) v2.00, ob/ob.c. */

typedef struct {
    int numparts;
    int numMatrices;
    unsigned char pad08[12];
    void *vifData[2];
    void *dmaData[2];
} ObModel;

typedef struct {
    unsigned char pad[152];
} ObBgLight;

typedef struct {
    signed char unk0;
    signed char matrix;
    unsigned char pad2;
    signed char child;
    signed char next;
    unsigned char pad5;
    signed char numlights;
    unsigned char pad7[9];
    ObBgLight *lights;
    unsigned char pad14[80 - 20];
} ObPart;

typedef struct {
    int offset;
    int pad[2];
    unsigned int flags;
} ObTexInfo;

typedef struct { unsigned char pad[296]; int s0, s1, s2, s3; float f312; int c1, c2, c3; } ObInst;

typedef struct {
    int unk0;
    unsigned char pad4[20];
    int unk18;
    int unk1c;
} ObInstDel;

typedef struct {
    unsigned char pad0[12];
    void *texlist;
    unsigned char pad10[20];
    int unk24;
    int buf;
} ObTex;

extern int lvlevelnum;
extern int max_instances;
extern void *obinstances;
extern int numbglights;
extern ObBgLight *bglights[];
extern int num_instances;
extern int num_deleted_instances;
extern int doclip;
typedef struct {
    unsigned char pad0[16];
    int *data;
} ObPreloadInfo;

typedef struct {
    unsigned char pad0[36];
    int preloaded;
} ObPreloadTail;

void *memAlloc(int size, int align);
ObPreloadInfo *preloadGetOb(int id);
void *fileGetMem(int id);
void *fileLoad(int id, int a1, int a2);
void obRelocate(ObModel *ob, int base);
void obPrecalcGfxData(ObModel *ob);
extern void obPrecalcGfxDataCall(ObModel *ob) __asm__("obPrecalcGfxData");
void obLoadTextures(void *ob);
void preloadPass2AddTexNum(int tex, int a1, int a2);
void *memset(void *dst, int c, unsigned int n);
extern void *tbuffers[];
extern void *s_pLastHitInst;
extern void *s_pPossibleLastHitInst;
#ifdef VERSION_EU
extern int s_LastHitPart__003c8d08;
extern int s_PossibleLastHitPart__003c8d0c;
#define ob_s_LastHitPart s_LastHitPart__003c8d08
#define ob_s_PossibleLastHitPart s_PossibleLastHitPart__003c8d0c
#elif defined(VERSION_US_1_1)
extern int s_LastHitPart__003a3118;
extern int s_PossibleLastHitPart__003a311c;
#define ob_s_LastHitPart s_LastHitPart__003a3118
#define ob_s_PossibleLastHitPart s_PossibleLastHitPart__003a311c
#else
extern int s_LastHitPart__003aeaa0;
extern int s_PossibleLastHitPart__003aeaa4;
#define ob_s_LastHitPart s_LastHitPart__003aeaa0
#define ob_s_PossibleLastHitPart s_PossibleLastHitPart__003aeaa4
#endif
extern int s_LastHitChunk;
extern int s_PossibleLastHitChunk;
extern int s_LastHitPoly;
extern int s_PossibleLastHitPoly;
void emResetTexBuffer(int idx);
extern void partSetTextureOffset2(ObTex *t, int off) __asm__("partSetTextureOffset");
void obCalcPartBounds(ObPart *p, void *bounds);

void bglightRestart(void);

__asm__(".include \"asm/data/ob/ob.c.0/data.s\"");
__asm__(".include \"asm/data/ob/ob.c.0/rodata.0000_0060.s\"");
__asm__(".include \"asm/data/ob/ob.c.0/lit4.s\"");
__asm__(".include \"asm/data/ob/ob.c.0/sdata.s\"");
__asm__(".include \"asm/data/ob/ob.c.0/bss.s\"");

float sqrtf(float value);

/* GNU as encodes the sqrt source in a different field from the EE assembler. */
__asm__(".macro sqrt.s destination, source\n"
        ".ifnc \\source,$f12\n"
        ".error \"unexpected sqrt.s source register\"\n"
        ".endif\n"
        ".ifc \\destination,$f3\n"
        ".word 0x460c00c4\n"
        ".else\n"
        ".ifnc \\destination,$f0\n"
        ".error \"unexpected sqrt.s destination register\"\n"
        ".endif\n"
        ".word 0x460c0004\n"
        ".endif\n"
        ".endm");
void v3Normalize(float *dst, const float *src) {
    float length = sqrtf(src[0] * src[0] + src[1] * src[1] + src[2] * src[2]);
    dst[0] = src[0] / length;
    dst[1] = src[1] / length;
    dst[2] = src[2] / length;
}

void v3NormalizeFaster(float *dst, const float *src) {
    float inv = 1.0f / sqrtf(src[0] * src[0] + src[1] * src[1] + src[2] * src[2]);
    dst[0] = src[0] * inv;
    dst[1] = src[1] * inv;
    dst[2] = src[2] * inv;
}
__asm__(".purgem sqrt.s");
void bglightRestart(void) {
}

void bglightReset(void) {
    numbglights = 0;
    bglightRestart();
}
void bglightAdd(ObModel **ob) {
    ObModel *m = *ob;
    ObPart *p = (ObPart *)m - m->numparts;
    while (p < (ObPart *)m) {
        int i;
        for (i = 0; i < p->numlights; i++) {
            ObBgLight *light = &p->lights[i];
            if (numbglights < 300) {
                bglights[numbglights] = light;
                numbglights++;
            }
        }
        p++;
    }
}
__asm__(".include \"asm/fn/bglightGet.s\"");
__asm__(".include \"asm/fn/obinstCalcAmbientLight.s\"");
__asm__(".include \"asm/fn/bgBulletGetClosest.s\"");
__asm__(".include \"asm/fn/obInstLightUpdate.s\"");
void obRestart(void) {
    num_instances = 0;
    num_deleted_instances = 0;
}
void obRestart(void);

void obReset(void)
{
    register int size __asm__("$16") = 328;
    register int mask __asm__("$17") = -16;
    int n = lvlevelnum == 102 ? 20 : 300;
    int bytes = n * size;
    max_instances = n;
    obinstances = memAlloc(bytes, 1);
    memset(obinstances, 0, (max_instances * size + 15) & mask);
    obRestart();
}
__asm__(".include \"asm/fn/obMergePolys.s\"");
__asm__(".include \"asm/fn/obMergeChunkPolys.s\"");
__asm__(".include \"asm/fn/obCalcChunkBounds.s\"");
__asm__(".include \"asm/fn/obCalcPartBounds.s\"");
void obCalcBounds(ObModel *ob, void *bounds) {
    int n = ob->numparts;
    ObPart *p = (ObPart *)ob - n;
    int i = n - 1;
    if (n != 0) {
        do {
            obCalcPartBounds(p, bounds);
            p++;
        } while (--i != -1);
    }
}
typedef struct {
    char *w[20];
} RlPart;
#define RL(f) if (f) f += base
void obRelocate(ObModel *ob, int base)
{
    int i;
    RlPart *parts = (RlPart *)ob - ob->numparts;
    for (i = 0; i < ob->numparts; i++) {
        RL(parts[i].w[2]);
        RL(parts[i].w[5]);
        RL(parts[i].w[6]);
        RL(parts[i].w[7]);
        RL(parts[i].w[8]);
        RL(parts[i].w[9]);
        RL(parts[i].w[10]);
        RL(parts[i].w[3]);
        RL(parts[i].w[11]);
        RL(parts[i].w[12]);
        RL(parts[i].w[13]);
        RL(parts[i].w[14]);
        RL(parts[i].w[15]);
        RL(parts[i].w[16]);
        RL(parts[i].w[4]);
        RL(parts[i].w[18]);
        parts[i].w[19] = 0;
    }
}
#undef RL
void obPreloadTextures(int id) {
    ObPreloadInfo *p = preloadGetOb(id);
    if (p != 0) {
        int *base = p->data;
        ObTexInfo *tex = (ObTexInfo *)(base[0] + (unsigned int)base);
        ObPreloadTail *tail = (ObPreloadTail *)(base[1] + (unsigned int)base);
        if (!(tex->flags & 0x10000000)) {
            int i;
            for (i = 0; tex[i].offset != -1; i++) {
                preloadPass2AddTexNum(tex[i].offset, (int)&tex[i], 0);
            }
            tail->preloaded = 1;
        }
    }
}
void obLoadSetClip(int clip) {
    doclip = clip;
}
void texinfoRelocate(ObTexInfo *info, int base) {
    int i = 0;
    while (info[i].offset != -1) {
        if (info[i].flags & 0x10000000) {
            info[i].offset += base;
        }
        i++;
    }
}
void obResetTextures(void) {
    tbuffers[0] = 0;
    tbuffers[1] = 0;
    tbuffers[2] = 0;
    tbuffers[3] = 0;
    emResetTexBuffer(1);
    emResetTexBuffer(2);
    emResetTexBuffer(3);
    emResetTexBuffer(4);
}
__asm__(".include \"asm/fn/obLoadTextures.s\"");
void obFreeTextures(ObTex *tex) {
    tex->unk24 = 0;
    emResetTexBuffer(tex->buf);
    tbuffers[tex->buf - 1] = 0;
}
void *obLoad(int id) {
    ObPreloadInfo *pre = preloadGetOb(id);
    int *buf;
    ObTex *ob;
    if (pre != 0) {
        buf = pre->data;
    } else {
        buf = (int *)fileGetMem(id);
        if (buf == 0) {
            buf = (int *)fileLoad(id, 1, 0);
        }
    }
    ob = (ObTex *)(buf[1] + (int)buf);
    ob->texlist = (void *)(buf[0] + (int)buf);
    texinfoRelocate((ObTexInfo *)ob->texlist, (int)buf);
    obRelocate((ObModel *)ob, (int)buf);
    if (!(((ObTexInfo *)ob->texlist)->flags & 0x10000000)) {
        obLoadTextures(ob);
    }
    obPrecalcGfxDataCall((ObModel *)ob);
    return ob;
}
__asm__(".include \"asm/fn/partPrecalcVifData.s\"");
__asm__(".include \"asm/fn/partPrecalcDmaData.s\"");
void partPrecalcVifData(ObModel *ob, int part, int buffer);
void partPrecalcDmaData(ObModel *ob, int part, int buffer);

void obPrecalcGfxData(ObModel *ob) {
    int part = 0;
    int mask;
    __asm__("lui %0,0xffff\n\tori %0,%0,0xfff0" : "=r"(mask));
    ob->vifData[0] = memAlloc((ob->numparts * 4 + 15) & mask, 1);
    ob->vifData[1] = memAlloc((ob->numparts * 4 + 15) & mask, 1);
    ob->dmaData[0] = memAlloc((ob->numparts * 4 + 15) & mask, 1);
    ob->dmaData[1] = memAlloc((ob->numparts * 4 + 15) & mask, 1);
    for (; part < ob->numparts;) {
        partPrecalcVifData(ob, part, 0);
        partPrecalcVifData(ob, part, 1);
        partPrecalcDmaData(ob, part, 0);
        partPrecalcDmaData(ob, part++, 1);
    }
}
__asm__(".include \"asm/fn/obPrecalcDbufGfxData.s\"");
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
void partSetTextureOffset(ObModel *ob, int idx, int off)
{
    PsPart *part = (PsPart *)ob - ob->numparts + idx;
    PsTexEntry *t0, *t1;
    if (part->tex0) {
        t0 = part->tex0;
        for (; t0->last >= 0; t0++) {
            if (t0->offset >= 0) {
                t0->offset += off;
            }
        }
    }
    if (part->tex1) {
        t1 = part->tex1;
        for (; t1->last >= 0; t1++) {
            if (t1->offset >= 0) {
                t1->offset += off;
            }
        }
    }
    if (part->child >= 0 && part->type != 3) {
        partSetTextureOffset(ob, part->child, off);
    }
    if (part->next >= 0) {
        partSetTextureOffset(ob, part->next, off);
    }
}
void obSetTexList(ObTex *tex, void *list) {
    partSetTextureOffset2(tex, 0);
    tex->texlist = list;
}
void partTransform(void *a, int b, int c, void *d);
void partColour(void *a, int b, int c, void *d);

__asm__(".include \"asm/fn/partTransform.s\"");
void obTransform(void *a, void *b) {
    partTransform(a, 0, 0, b);
    partTransform(a, 0, 1, b);
}
__asm__(".include \"asm/fn/partColour.s\"");
void obColour(void *a, void *b) {
    partColour(a, 0, 0, b);
    partColour(a, 0, 1, b);
}
__asm__(".include \"asm/fn/obInstNew.s\"");
void obInstResetOverride(ObInst *o) {
#ifdef VERSION_US_1_1
    o->s0 = 0;
#else
    o->s0 = -1;
#endif
    o->s1 = -1;
    o->s2 = -1;
    o->s3 = 0;
    o->f312 = 0.0f;
    o->c1 = 0;
    o->c2 = 0;
    o->c3 = 0;
}
typedef struct {
    int *matrixToPart;
    int pad04;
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

extern ObSkeleton skeletons[];
void relocateParts(ObSkeletonInstance *inst, void *model, int first);
extern void getBoneMatrixNumCall(ObModel *model, ObBones *bones) __asm__("getBoneMatrixNum");

void obBindSkeleton(ObSkeletonInstance *inst, ObSkeletalModel *model, int secondary) {
    ObBones *bones = model->bones;
    const ObSkeleton *skeleton;
    if (!bones) {
        ObBones *allocated = memAlloc(sizeof(ObBones), 1);
        ObModel *geometry;
        void *lastMatrix;
        int mask;
        int alignment;
        __asm__("lui %0,0xffff" : "=r"(mask));
        geometry = model->model;
        __asm__("ori %0,%0,0xfff0" : "+r"(mask) : "r"(geometry));
        model->bones = allocated;
        __asm__("li %0,1" : "=r"(alignment) : "r"(mask), "m"(model->bones));
        __asm__ volatile("" : : : "memory");
        model->bones->matrixToPart = memAlloc((geometry->numMatrices * 4 + 15) & mask, alignment);
        model->bones->partToBone = memAlloc((model->model->numparts * 4 + 15) & mask, 1);
        model->bones->matrices[0] = memAlloc(64, 1);
        lastMatrix = memAlloc(64, 1);
        bones = model->bones;
        bones->matrices[1] = lastMatrix;
    }
    skeleton = model->skeleton == -1 ? 0 : &skeletons[model->skeleton];
    inst->skeleton = skeleton;
    inst->bones = bones;
    relocateParts(inst, skeleton->model, secondary == 0);
    getBoneMatrixNumCall(model->model, model->bones);
}
void obInstDelete(ObInstDel *inst) {
    inst->unk1c = 0;
    inst->unk0 = 0;
    num_deleted_instances++;
    inst->unk18 = 0;
}
typedef struct {
    unsigned char pad0[96];
    int unk60;
    int unk64;
    int unk68[6];
    int unk80[3];
    float speed;
    unsigned char pad90[12];
    int unk9c;
    unsigned char pada0[8];
    int unka8[5];
    int unkbc;
    int unkc0[3];
    unsigned char padcc[16];
    int unkdc;
} ObInstAnim;

void obInstSetAnim(ObInst *o, int anim, float speed) {
    ObInstAnim *a = (ObInstAnim *)o;
    a->unk60 = anim;
    a->speed = speed;
    a->unk64 = 0;
    a->unk9c = -1;
    a->unkdc = -1;
    a->unk80[0] = 0;
    a->unk80[1] = 0;
    a->unk80[2] = 0;
    a->unk68[0] = 0;
    a->unk68[1] = 0;
    a->unk68[2] = 0;
    a->unk68[3] = 0;
    a->unk68[4] = 0;
    a->unk68[5] = 0;
    a->unkc0[0] = 0;
    a->unkc0[1] = 0;
    a->unkc0[2] = 0;
    a->unka8[0] = 0;
    a->unka8[1] = 0;
    a->unka8[2] = 0;
    a->unka8[3] = 0;
    a->unka8[4] = 0;
    a->unkbc = 0;
}
__asm__(".include \"asm/fn/partGfx.s\"");
typedef struct {
    int pad0[10];
    int texbuf;
} OgModel;
typedef struct {
    int pad0[4];
    unsigned int flags;
} OgProp;
extern int *ogCurPlayer __asm__("currentplayer");
void emSelectTexBuffer(int buf);
void dlSetFixedRGBA(int col);
int dlSetBlend(int mode);
int dlSetDitherMatrix(int mode);
int dlSetZB(int mode);
void partGfx(ObInst *inst, int part, int flag);
void obInstGfx(ObInst *inst, int flag)
{
    OgModel *model = *(OgModel **)inst;
    unsigned int flags = (*(OgProp **)((char *)inst + 244))->flags;
    int blend, dither, zb;
    if (!((0x1000000 << *ogCurPlayer) & flags)) {
        return;
    }
    if (flags & 0x100) {
        return;
    }
    blend = -1;
    dither = -1;
    zb = -1;
    if (model->texbuf) {
        emSelectTexBuffer(model->texbuf);
    }
#ifdef VERSION_US_1_1
    if (inst->s0 != 0) {
#else
    if (inst->s0 != -1) {
#endif
        dlSetFixedRGBA(inst->s3);
        blend = dlSetBlend(inst->s0);
    }
    if (inst->s1 != -1) {
        dither = dlSetDitherMatrix(inst->s1);
    }
    if (inst->s2 != -1) {
        zb = dlSetZB(inst->s2);
    }
#ifdef VERSION_US_1_1
    if (inst->s0 != 0 && inst->s0 != 1 && flag) {
#else
    if (inst->s0 != -1 && inst->s0 != 0 && flag) {
#endif
        partGfx(inst, 0, 0);
        partGfx(inst, 0, 1);
    } else {
        partGfx(inst, 0, flag);
    }
    if (blend != -1) {
        dlSetBlend(blend);
    }
    if (dither != -1) {
        dlSetDitherMatrix(dither);
    }
    if (zb != -1) {
        dlSetZB(zb);
    }
    if (!(*(OgModel **)inst)->texbuf) {
        return;
    }
    emSelectTexBuffer(0);
}
void getBoneMatrixNum(ObModel *model, ObBones *bones) {
    register int bone __asm__("$8") = 0;
    int i = 0;
    ObPart *parts = (ObPart *)model - model->numparts;
    int *mapping;
    if (model->numparts <= 0) {
        return;
    }
    __asm__("" : : "r"(bone), "r"(i));
    mapping = bones->partToBone;
    do {
        ObPart *part = &parts[i];
        switch (bone) {
        case 6:
            bones->boneMatrix[4] = part->matrix;
            break;
        case 10:
            bones->boneMatrix[5] = part->matrix;
            break;
        case 0:
            bones->boneMatrix[0] = part->matrix;
            break;
        case 2:
            bones->boneMatrix[2] = part->matrix;
            break;
        case 1:
            bones->boneMatrix[1] = part->matrix;
            break;
        case 11:
            bones->boneMatrix[3] = part->matrix;
            break;
        }
        mapping[i] = bone;
        if (part->unk0 == 0) {
            bone++;
        }
        i++;
    } while (i < model->numparts);
}
__asm__(".include \"asm/data/ob/ob.c.0/rodata.0090_00b0.s\"");
__asm__(".include \"asm/fn/relocateParts.s\"");
typedef struct {
    float value[4][4];
} ObMatrix;

typedef struct {
    ObModel *model;
    ObMatrix *matrices;
    unsigned char pad08[84];
    ObBones *bones;
} ObMatrixAlignment;

void sceVu0CopyMatrix(ObMatrix *destination, const ObMatrix *source);

void matrixAlign(ObMatrixAlignment *inst, const ObMatrix *matrices, int part, int *index) {
    ObModel *model;
    ObPart *entry;
loop:
    model = inst->model;
    entry = (ObPart *)model - model->numparts + part;
    if (entry->unk0 != 1 && entry->unk0 != 3) {
        sceVu0CopyMatrix(&inst->matrices[entry->matrix], &matrices[*index]);
        if (entry->unk0 == 0) {
            inst->bones->matrixToPart[*index] = entry->matrix;
            (*index)++;
        }
    }
    if (entry->child >= 0 && entry->unk0 != 3) {
        matrixAlign(inst, matrices, entry->child, index);
    }
    if (entry->next >= 0) {
        part = entry->next;
        goto loop;
    }
}
void transformPart(ObModel **ob, ObPart *p, int flag);

void partRelocate(ObModel **ob, int part) {
    ObModel *m;
    ObPart *p;
loop:
    m = *ob;
    p = (ObPart *)m - m->numparts + part;
    transformPart(ob, p, 0);
    transformPart(ob, p, 1);
    if (p->child >= 0 && p->unk0 != 3) {
        partRelocate(ob, p->child);
    }
    if (p->next >= 0) {
        part = p->next;
        goto loop;
    }
}
__asm__(".include \"asm/fn/transformPart.s\"");
typedef struct {
    int pad0[3];
    int start;
    unsigned int count;
    int last;
} ThEntry;
typedef struct {
    int pad0;
    float *verts;
    int pad8[3];
    float *norms;
} ThGeom;
typedef struct {
    int pad0[2];
    ThEntry *list;
    int pad0c[2];
    ThGeom geom;
} ThPart;
void sceVu0TransposeMatrix(float *dst, float *src);
void matrixVecRotAligned(float *m, float *v);
void matrixVecRot(float *m, float *v);
void transformHead(void *ob, ThPart *part, float *mtx)
{
    float tmp[16] __attribute__((aligned(16)));
    float vec[4] __attribute__((aligned(16)));
    if (part->list) {
        ThEntry *e = part->list;
        ThGeom *g = &part->geom;
        for (; e->last >= 0; e++) {
            float *v = g->verts + e->start * 3;
            float *n = 0;
            unsigned int j;
            if (g->norms) {
                n = g->norms + e->start * 3;
            }
            for (j = 0; j < e->count; j++) {
                sceVu0TransposeMatrix(tmp, mtx);
                vec[0] = v[0] - mtx[12];
                vec[1] = v[1] - mtx[13];
                vec[2] = v[2] - mtx[14];
                matrixVecRotAligned(tmp, vec);
                v[0] = vec[0];
                v[1] = vec[1];
                v[2] = vec[2];
                v += 3;
                if (n) {
                    matrixVecRot(tmp, n);
                    n += 3;
                }
            }
        }
    }
}
extern void normalizeDirection(float *dst, const float *src) __asm__("v3NormalizeFaster");

float LinePointDistanceSquared(const float *start, const float *direction, const float *point) {
    float distance[3], norm[3], nearest[3], dot, result;

    normalizeDirection(norm, direction);
    dot = (point[0] - start[0]) * norm[0];
    dot += (point[1] - start[1]) * norm[1];
    dot += (point[2] - start[2]) * norm[2];
    nearest[0] = norm[0] * dot + start[0];
    nearest[1] = norm[1] * dot + start[1];
    nearest[2] = norm[2] * dot + start[2];
    distance[0] = point[0] - nearest[0];
    distance[1] = point[1] - nearest[1];
    distance[2] = point[2] - nearest[2];
    result = distance[0] * distance[0] + distance[1] * distance[1] + distance[2] * distance[2];
    return result;
}
void obConfirmLastHitInst(void) {
    s_pLastHitInst = s_pPossibleLastHitInst;
    ob_s_LastHitPart = ob_s_PossibleLastHitPart;
    s_LastHitChunk = s_PossibleLastHitChunk;
    s_LastHitPoly = s_PossibleLastHitPoly;
}
void obSetLastHitInst(void *inst, int part, int chunk, int poly) {
    s_pLastHitInst = inst;
    ob_s_LastHitPart = part;
    s_LastHitChunk = chunk;
    s_LastHitPoly = poly;
}
void *obGetLastHitInst(int *part, int *chunk, int *poly) {
    void *inst = s_pLastHitInst;
    if (inst != 0) {
        if (part != 0) {
            *part = ob_s_LastHitPart;
        }
        if (chunk != 0) {
            *chunk = s_LastHitChunk;
        }
        if (poly != 0) {
            *poly = s_LastHitPoly;
        }
    }
    return inst;
}
__asm__(".include \"asm/fn/obInstLineTest.s\"");
void obInstSetOverrideStates(ObInst *o, int a, int b, int c, unsigned char d) {
    o->s0 = a;
    o->s1 = b;
    o->s2 = c;
    o->s3 = d;
}

void obInstSetOverrideCol(ObInst *o, float f, int a, int b, int c) {
    o->f312 = f;
    o->c1 = a;
    o->c2 = b;
    o->c3 = c;
}

void testspecialfillets(int **p) {
    int n = **p;
    if (n > 0) {
        do {
            n--;
        } while (n != 0);
    }
}

__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");
