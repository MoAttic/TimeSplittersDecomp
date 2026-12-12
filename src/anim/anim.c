/* TimeSplitters (USA) v2.00, anim/anim.c. */

typedef struct {
    int unk0;
    int frameCount;
    int unk8;
    int prop;
} AnimEntry;

typedef struct {
    int unk0[3];
    int mode;
} AnimCurUnk58;

typedef struct {
    unsigned char pad0[88];
    AnimCurUnk58 *unk58;
    int pad5c;
    int slot1;
    unsigned char pad64[40];
    float speed;
    unsigned char pad90[8];
    int complete0;
    int unk9c;
    int flag;
    unsigned char padA4[52];
    int complete1;
} CurAnim;

typedef struct {
    int pad0[2];
    int unk8;
} AnimChrSub;

typedef struct {
    unsigned char pad0[32];
    CurAnim *cur;
    unsigned char pad24[308];
    int unk158;
    int unk15c;
    AnimChrSub *sub;
} AnimChr;

typedef struct {
    void *p0;
    void *p4;
    int flag;
    int idx;
    int arg;
} Skeleton;

extern void *animMTXarray;
extern int animMTX_stackpos;
extern int animMTX_offset;
extern float animMTX[][16];
extern AnimEntry *pAnimations[];
extern Skeleton skeletons[];

extern int *currentplayer;
void *memAlloc(int size, int align);
void anim_SetModelview(void *mtx, int mode);
void sceVu0UnitMatrix(float *m);

__asm__(".include \"asm/data/anim/anim.c.0/data.s\"");
__asm__(".include \"asm/data/anim/anim.c.0/rodata.s\"");
#ifdef VERSION_EU
__asm__(".include \"asm/data/anim/anim.c.0/lit4.0000_001c.s\"");
#else
__asm__(".include \"asm/data/anim/anim.c.0/lit4.0000_0014.s\"");
#endif
__asm__(".include \"asm/data/anim/anim.c.0/sdata.s\"");
__asm__(".include \"asm/data/anim/anim.c.0/sbss.s\"");
__asm__(".include \"asm/data/anim/anim.c.0/bss.s\"");

typedef struct {
    unsigned char pad0[8];
    int unk8;
} AnimUpdateChr;

typedef struct {
    int unk0;
    int id;
    int type;
    unsigned char padc[340];
    AnimUpdateChr *chr;
} AnimUpdateProp;

typedef struct {
    int unk0;
    int numparts;
} AnimUpdateModel;

typedef struct {
    AnimUpdateModel *model;
    float (*mtx)[16];
    unsigned char pad8[88];
    int unk60;
    unsigned char pad64[144];
    AnimUpdateProp *prop;
} AnimUpdateOb;

void calMatrices(AnimUpdateOb *ob);

void animUpdate(AnimUpdateOb *ob) {
    AnimUpdateProp *p;
    int type;
    int i;
    if (ob->model == 0 || currentplayer[441] == 0 || ob->model->numparts == 0) {
        return;
    }
    p = ob->prop;
    type = p->type;
    if ((type == 8 && p->chr->unk8 != 3) || (type == 16 && p->id < 80) ||
        (type == 4096 && p->id < 80)) {
        if (ob->mtx != 0) {
            calMatrices(ob);
            return;
        }
    }
    if (ob->unk60 == 1) {
        return;
    }
    for (i = 0; i < ob->model->numparts; i++) {
        sceVu0UnitMatrix(ob->mtx[i]);
    }
}
__asm__(".include \"asm/fn/calMatrices.s\"");
__asm__(".include \"asm/fn/calPropMatrices.s\"");
__asm__(".include \"asm/fn/loadAnimation.s\"");
void setAnimProp(int idx, int prop) {
    pAnimations[idx]->prop = prop;
}

AnimEntry *getAnimation(int idx) {
    return pAnimations[idx];
}
typedef struct {
    signed char type;
    signed char mtxidx;
    signed char pad2;
    signed char child;
    signed char next;
    signed char pad5[75];
} CalPart;

typedef struct {
    int numparts;
} CalModel;

typedef struct {
    CalModel *model;
} CalOb;

void sceVu0MulMatrix(float *dst, float *m1, float *m2);

void calGlobalMatrices(CalOb *ob, float (*mtx)[16], int idx, int parent) {
    CalModel *model = ob->model;
    CalPart *parts = (CalPart *)((unsigned char *)model - model->numparts * 80);
    CalPart *p = &parts[idx];
    int origparent = parent;
    if (p->type == 0) {
        if (parent >= 0) {
            CalPart *par = &parts[parent];
            sceVu0MulMatrix(mtx[p->mtxidx], mtx[par->mtxidx], mtx[p->mtxidx]);
        }
        parent = idx;
    }
    if (p->child >= 0 && p->type != 3) {
        calGlobalMatrices(ob, mtx, p->child, parent);
    }
    if (p->next >= 0) {
        calGlobalMatrices(ob, mtx, p->next, origparent);
    }
}
void sceVu0CopyMatrix(float *dst, float *src);
typedef struct {
    float (*mtx)[16];
} CalDoubleAlt;

typedef struct {
    CalModel *model;
    union {
        float (*mtx)[16];
        float *f;
    } u;
    unsigned char pad8[80];
    CalDoubleAlt *alt;
} CalDoubleOb;

void calInbetweenMatrix(float t, float *a, float *b, float *c, CalDoubleOb *ob);

void calDoubleFillets(CalDoubleOb *ob, int idx, float t) {
    CalPart *parts = (CalPart *)((unsigned char *)ob->model - ob->model->numparts * 80);
    CalPart *p = &parts[idx];
    if (p->type == 2) {
        CalPart *c = &parts[p->child];
        register int m asm("$8") = p->mtxidx;
        calInbetweenMatrix(t, ob->alt->mtx[c->mtxidx], ob->u.mtx[c->mtxidx], ob->u.mtx[m], ob);
    }
    if (p->child >= 0 && p->type != 3) {
        calDoubleFillets(ob, p->child, t);
    }
    if (p->next >= 0) {
        calDoubleFillets(ob, p->next, t);
    }
}

void calDoubleFilletTrans(CalDoubleOb *ob, int idx) {
    CalPart *parts = (CalPart *)((unsigned char *)ob->model - ob->model->numparts * 80);
    CalPart *p = &parts[idx];
    if (p->type == 2) {
        CalPart *c = &parts[p->child];
        ob->u.mtx[p->mtxidx][12] = ob->u.mtx[c->mtxidx][12];
        ob->u.mtx[p->mtxidx][13] = ob->u.mtx[c->mtxidx][13];
        ob->u.mtx[p->mtxidx][14] = ob->u.mtx[c->mtxidx][14];
    }
    if (p->child >= 0 && p->type != 3) {
        calDoubleFilletTrans(ob, p->child);
    }
    if (p->next >= 0) {
        calDoubleFilletTrans(ob, p->next);
    }
}
typedef struct {
    int unk0;
    int frameCount;
    int unk8;
    int prop;
    float endFrame;
    int *keys;
} AnimKeyEntry;

typedef struct {
    int anim;
    float frame;
} AnimKeyRef;

void getKeyFrames(int i, AnimKeyRef *r, int *k0, int *k1) {
    AnimKeyEntry *a = (AnimKeyEntry *)pAnimations[r->anim];
    float frame = r->frame;
    float end = a->endFrame;
    if (frame == 0.0f || a->frameCount == 1) {
        *k0 = *k1 = 0;
        return;
    }
    if (frame == end) {
        *k0 = *k1 = a->frameCount - 1;
        return;
    }
    *k0 = *k1 = 0;
    for (i = a->frameCount - 2; i >= 0; i--) {
        float t = a->keys[i] / 60.0f;
        if (t < r->frame) {
            *k0 = i;
            *k1 = i + 1;
            break;
        }
        if (frame == t) {
            *k0 = *k1 = i;
            break;
        }
    }
}
__asm__(".include \"asm/fn/setAnim.s\"");
typedef struct {
    int unk0;
    int type;
    int unk8;
    int n;
    int x16;
    float *data;
    int pad18[2];
} EadTrack;

typedef struct {
    int frames;
    int nkeys;
    int unk8;
    int tag;
    float endFrame;
    int keys;
    int pad18;
    int ntracks;
    EadTrack *tracks;
} EadAnim;

typedef struct {
    int pad0;
    float *bones;
    int pad8;
    int mode;
} EadSkel;

typedef struct {
    unsigned char pad0[88];
    EadSkel *skel;
    unsigned char pad5c[4];
    int anim;
} EadModel;

static inline void eadCopy(float *out, float *d) {
    out[0] = d[0];
    out[1] = d[1];
    out[2] = d[2];
    out[3] = d[3];
    out[4] = d[4];
    out[5] = d[5];
    out[6] = d[6];
}

void extractAnimData(void *object, AnimEntry *animation, int track, int frame, float *out, float scale) {
    EadModel *ob = object;
    EadTrack *t = &((EadAnim *)animation)->tracks[track];
    float *d;
    int k;
    switch (t->type) {
    case 0:
        eadCopy(out, t->data);
        break;
    case 2:
        d = t->data;
        out[0] = d[0];
        out[1] = d[1];
        out[2] = d[2];
        out[3] = d[frame * 4 + 3];
        out[4] = d[frame * 4 + 4];
        out[5] = d[frame * 4 + 5];
        out[6] = d[frame * 4 + 6];
        break;
    case 4:
        if (frame == 0) {
            eadCopy(out, t->data);
            break;
        }
        k = (frame - 1) * 3;
        out[0] = t->data[k + 7];
        out[1] = t->data[k + 8];
        out[2] = t->data[k + 9];
        out[3] = t->data[3];
        out[4] = t->data[4];
        out[5] = t->data[5];
        out[6] = t->data[6];
        break;
    case 8:
        k = frame * 7;
        eadCopy(out, &t->data[k]);
        break;
    }
#ifdef VERSION_US_1_1
    if (ob->skel != 0 && ob->skel->mode == 1) {
        if (ob->anim >= 566 && track > 0) {
            out[0] = ob->skel->bones[track * 7 + 0];
            out[1] = ob->skel->bones[track * 7 + 1];
            out[2] = ob->skel->bones[track * 7 + 2];
            out[0] *= scale;
            out[1] *= scale;
            out[2] *= scale;
            return;
        }
        scale *= 1.03999f;
    }
#else
    if (ob->skel != 0 && ob->skel->mode == 1 && (ob->anim < 566 || track <= 0)) {
        scale *= 1.03999f;
    }
#endif
    out[0] *= scale;
    out[1] *= scale;
    out[2] *= scale;
}
typedef struct {
    int unk0;
    int type;
    int unk8;
    int n;
    int x16;
    float *data;
    int pad18[2];
} EarTrack;

typedef struct {
    int frames;
    int nkeys;
    int unk8;
    int tag;
    float endFrame;
    int keys;
    int pad18;
    int ntracks;
    EarTrack *tracks;
} EarAnim;

typedef struct {
    unsigned char pad0[12];
    int mode;
} EarSkel;

typedef struct {
    unsigned char pad0[88];
    EarSkel *skel;
    unsigned char pad5c[4];
    int anim;
} EarModel;

typedef struct {
    unsigned char pad0[2840];
    float scale;
} EarChr;

typedef struct {
    unsigned char pad0[32];
    EarModel *model;
    unsigned char pad24[352 - 36];
    EarChr *chr;
} EarOb;

void extractAnimRoot(EarOb *ob, float *outx, float *outz, float *frames, int mode) {
    EarModel *model = ob->model;
    EarAnim *a = (EarAnim *)pAnimations[model->anim];
    float scale = ob->chr->scale;
    EarTrack *tr;
    int k;
    switch (mode) {
    case 0:
        k = 0;
        break;
    case 1:
        k = 1;
        break;
    case 2:
        k = 2;
        break;
    default:
        k = -1;
        break;
    }
    *frames = a->frames;
    tr = a->tracks;
    switch (tr->type) {
    case 0:
    case 2:
        *outx = *outz = tr->data[k];
        break;
    case 4:
        {
            int k4 = k * 4;
            float *d = tr->data;
            *outx = *(float *)(k4 + (unsigned int)d);
            *outz = ((float *)((char *)d + a->nkeys * 12 + k4))[1];
        }
        break;
    case 8:
        *outx = tr->data[k];
        *outz = ((float *)((char *)tr->data + a->nkeys * 28))[k - 7];
        break;
    }
    if (ob->model->skel->mode == 1) {
        scale *= 1.03998995f;
    }
    *outx *= scale;
    *outz *= scale;
}
void extractAnimRootData(EarOb *ob, int anim, float *outx, float *outz, float *frames, int mode) {
    EarAnim *a = (EarAnim *)pAnimations[anim];
    float scale = ob->chr->scale;
    EarTrack *tr;
    int k;
    switch (mode) {
    case 0:
        k = 0;
        break;
    case 1:
        k = 1;
        break;
    case 2:
        k = 2;
        break;
    default:
        k = -1;
        break;
    }
    *frames = a->frames;
    tr = a->tracks;
    switch (tr->type) {
    case 0:
    case 2:
        *outx = *outz = tr->data[k];
        break;
    case 4:
        {
            int k4 = k * 4;
            float *d = tr->data;
            *outx = *(float *)(k4 + (unsigned int)d);
            *outz = ((float *)((char *)d + a->nkeys * 12 + k4))[1];
        }
        break;
    case 8:
        *outx = tr->data[k];
        *outz = ((float *)((char *)tr->data + a->nkeys * 28))[k - 7];
        break;
    }
    if (ob->model->skel->mode == 1) {
        scale *= 1.03998995f;
    }
    *outx *= scale;
    *outz *= scale;
}
void anim_LoadMatrix(int idx) {
    anim_SetModelview((char *)animMTXarray + (idx << 6), 2);
}

void anim_SetMatrixArray(void *arr) {
    animMTXarray = arr;
}

void anim_SetModelview(void *mtx, int mode) {
    int pos = animMTX_stackpos;
    if (mode & 2) {
        if (mode & 1) {
            sceVu0MulMatrix(animMTX[pos + 1], animMTX[pos], (float *)mtx);
            animMTX_offset = 0;
            animMTX_stackpos++;
        } else {
            sceVu0MulMatrix(animMTX[pos + 1], animMTX[pos], (float *)mtx);
            animMTX_offset = 1;
        }
    } else {
        if (mode & 1) {
            sceVu0CopyMatrix(animMTX[pos + 1], (float *)mtx);
            animMTX_offset = 0;
            animMTX_stackpos++;
        } else {
            sceVu0CopyMatrix(animMTX[pos], (float *)mtx);
        }
    }
}
void anim_PopModelview(void) {
    animMTX_stackpos--;
    animMTX_offset = 0;
}

float *anim_GetModelview(void) {
    return animMTX[animMTX_stackpos + animMTX_offset];
}
int curAnim(AnimChr *a, int slot) {
    if (a->sub != 0 && a->sub->unk8 == 0) {
        if ((unsigned int)(slot - 3) < 11 || (unsigned int)(slot - 113) < 11) {
            slot += a->unk158 * 11;
        }
    }
    if ((unsigned int)(slot - 443) < 32) {
        if (a->cur->unk58->mode == 1) {
            slot += 38;
        }
    }
    if (a->cur->slot1 == slot || a->cur->flag == slot) {
        return 1;
    }
    return 0;
}
#ifndef VERSION_US_1_1
int curAnimBases(AnimChr *a, int slot) {
    int s;
    int s3;
    int s113;
    if (a->sub != 0 && a->sub->unk8 == 0 && ((unsigned int)(s3 = slot - 3) < 11 || (unsigned int)(s113 = slot - 113) < 11)) {
        s113 = slot - 113;
        if (slot >= 113 && (unsigned int)(a->cur->slot1 - 113) < 330) {
            return (a->cur->slot1 - 113) % 11 == s113;
        }
        if (slot < 14 && a->cur->slot1 >= 3 && a->cur->slot1 < 333) {
            return (a->cur->slot1 - 3) % 11 == s3;
        }
        if (slot >= 113 && (unsigned int)(a->cur->flag - 113) < 330) {
            return (a->cur->flag - 113) % 11 == s113;
        }
        if (slot < 14 && a->cur->flag >= 3 && a->cur->flag < 333) {
            return (a->cur->flag - 3) % 11 == s3;
        }
    } else {
        s = slot;
    }
    if ((unsigned int)(s - 443) < 32) {
        if (a->cur->unk58->mode == 1) {
            s += 38;
        }
    }
    if (a->cur->slot1 == s || a->cur->flag == s) {
        return 1;
    }
    return 0;
}
#endif
int curAnimSlot1(AnimChr *a, int slot) {
    if (a->sub->unk8 == 0) {
        if ((unsigned int)(slot - 3) < 11 || (unsigned int)(slot - 113) < 11) {
            slot += a->unk158 * 11;
        }
    }
    if ((unsigned int)(slot - 443) < 32) {
        if (a->cur->unk58->mode == 1) {
            slot += 38;
        }
    }
    return a->cur->slot1 == slot;
}

int curAnimSlot2(AnimChr *a, int slot) {
    if (a->sub->unk8 == 0) {
        if ((unsigned int)(slot - 3) < 11 || (unsigned int)(slot - 113) < 11) {
            slot += a->unk158 * 11;
        }
    }
    if ((unsigned int)(slot - 443) < 32) {
        if (a->cur->unk58->mode == 1) {
            slot += 38;
        }
    }
    return a->cur->flag == slot;
}
int curAnimComplete(CurAnim *a) {
    if (!a->flag) {
        return a->complete0;
    }
    return a->complete1;
}
void curAnimSpeed(CurAnim *a, float speed) {
    if (a->speed < 0.0f) {
        a->speed = 0.0f;
    }
    a->speed = speed;
}
typedef struct {
    unsigned char pad[200];
    float hitReactTime;
} AnimHitReact;

void animHitReact(AnimHitReact *anim) {
    anim->hitReactTime = 0.3f;
}
#ifdef VERSION_EU
__asm__(".include \"asm/data/anim/anim.c.0/lit4.002c_0048.s\"");
#else
__asm__(".include \"asm/data/anim/anim.c.0/lit4.0024_0040.s\"");
#endif
__asm__(".include \"asm/fn/animHitReactUpdate.s\"");
void loadSkeleton(int idx, int arg) {
    Skeleton *s = &skeletons[idx];
    s->p0 = memAlloc(1152, 2);
    s->p4 = memAlloc(512, 2);
    s->flag = 1;
    s->idx = idx;
    s->arg = arg;
}
void animRestart(void) {
}

__asm__(".include \"asm/fn/animReset.s\"");
__asm__(".include \"asm/fn/animMake.s\"");
void extractAnimData(void *object, AnimEntry *animation, int firstFrame,
                     int lastFrame, float *output, float fraction);

void animTest(void *object) {
    float output[7];
    int index;

    for (index = 3; index < 715; index++) {
        AnimEntry *animation = pAnimations[index];
        if (index == 565 || index == 586 || index == 607 || (unsigned int)(index - 498) < 15) {
            continue;
        }
        extractAnimData(object, animation, 0, animation->frameCount - 1, output, 1.0f);
    }
}
