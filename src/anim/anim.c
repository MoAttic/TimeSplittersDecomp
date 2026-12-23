/* TimeSplitters (USA) v2.00, anim/anim.c. */

#include "../../include/anim.h"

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

typedef struct AnimChr {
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

/**
 * Advances the animation state of a model for one frame and refreshes its matrices. Returns early
 * when the model has no parts or the current player is not set up.
 *
 * @param ob Update record holding the model and its owning prop.
 */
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
typedef struct {
    int numparts;
} CalModel;

typedef struct {
    CalModel *model;
} CalOb;

typedef struct {
    int unk0;
    int frameCount;
    union { int count; float f; } tracks;
    int prop;
    float endFrame;
    int *keys;
} AnimKeyEntry;

typedef struct {
    int anim;
    float frame;
} AnimKeyRef;

typedef struct {
    int anim;
    float frame;
    float pos[3], prev[3], delta[3], speed;
    int pad[2], complete;
} PropState;
typedef struct {
    void *model;
    union { float (*mtx)[4]; float (*parts)[16]; } u;
    unsigned char pad8[88];
    PropState state;
    unsigned char pad9c[88];
    struct { int pad[4]; unsigned int flags; } *prop;
} PropOb;
extern float updateframesf;
void extractAnimData(void *, AnimEntry *, int, int, float *, float);
/* EE passes the blend in f12 independently of the three pointers. */
void propSlerp(float *, float *, float, float *) __asm__("quaternionSlerp");
void quaternionToMatrix(float (*)[4], float *);
void getKeyFrames(int, AnimKeyRef *, float, int *, int *);
void calGlobalMatrices(CalOb *, float (*)[16], int, int);

/**
 * Samples a prop animation at its current frame and builds the part matrices. Blends the two
 * nearest keyframes and clamps at the end frame.
 *
 * @param ob Prop whose animation state is sampled.
 * @param scale Scale applied to the translation channels.
 */
void calPropMatrices(PropOb *ob, float scale) {
    float q[4], q0[4], q1[4], matrix[16], a[7], b[7], last[7], first[7];
    int keyLo, k1, i;
    PropState *s = &ob->state;
    AnimKeyEntry *anim = (AnimKeyEntry *)pAnimations[s->anim];
    float end = anim->endFrame, t;
    if (end > 0.0f) {
        s->complete = 0;
#ifdef VERSION_EU
        s->frame += updateframesf * s->speed / 50.0f;
#else
        s->frame += updateframesf * s->speed / 60.0f;
#endif
        if (anim->prop & 1) {
            while (s->frame > end) {
                s->frame -= end;
                s->complete = 1;
            }
        } else if (s->frame > end) {
            s->frame = end;
            s->complete = 1;
        }
        while (s->frame < 0.0f) {
            s->frame += end;
            s->complete = 1;
        }
        if (s->complete && (anim->prop & 1)) {
            extractAnimData(ob, (AnimEntry *)anim, 0, anim->frameCount - 1, last, scale);
            extractAnimData(ob, (AnimEntry *)anim, 0, 0, first, scale);
            s->prev[0] = first[0] + s->prev[0] - last[0];
            s->prev[1] = first[1] + s->prev[1] - last[1];
            s->prev[2] = first[2] + s->prev[2] - last[2];
        }
    }
#ifndef VERSION_US_1_1
    if ((ob->prop->flags & 0x100) || !(ob->prop->flags & 0xf000000)) return;
#endif
    getKeyFrames((int)ob, (AnimKeyRef *)s, end, &keyLo, &k1);
    if (keyLo != k1) {
        float start = anim->keys[keyLo] / 60.0f;
        float stop = anim->keys[k1] / 60.0f;
        t = (s->frame - start) / (stop - start);
    } else {
        t = 0.0f;
    }
    for (i = 0; i < anim->tracks.count; i++) {
        extractAnimData(ob, (AnimEntry *)anim, i, keyLo, a, scale);
        extractAnimData(ob, (AnimEntry *)anim, i, k1, b, scale);
        q0[0] = a[3];
        q0[1] = a[4];
        q0[2] = a[5];
        q0[3] = a[6];
        q1[0] = b[3];
        q1[1] = b[4];
        q1[2] = b[5];
        q1[3] = b[6];
        propSlerp(q0, q1, t, q);
        quaternionToMatrix(ob->u.mtx, q);
#ifdef VERSION_US_1_1
        ob->u.mtx[3][0] = a[0];
        ob->u.mtx[3][1] = a[1];
        ob->u.mtx[3][2] = a[2];
#else
        ob->u.mtx[3][0] = a[0] + (b[0] - a[0]) * t;
        ob->u.mtx[3][1] = a[1] + (b[1] - a[1]) * t;
        ob->u.mtx[3][2] = a[2] + (b[2] - a[2]) * t;
#endif
    }
    calGlobalMatrices((CalOb *)ob, ob->u.parts, 0, -1);
    if (anim->prop & 2) {
        ob->state.delta[0] = ob->state.pos[0] - ob->state.prev[0];
        ob->state.delta[1] = ob->state.pos[1] - ob->state.prev[1];
        ob->state.delta[2] = ob->state.pos[2] - ob->state.prev[2];
        ob->state.prev[0] = ob->state.pos[0];
        ob->state.prev[1] = ob->state.pos[1];
        ob->state.prev[2] = ob->state.pos[2];
    } else {
        ob->state.delta[0] = 0.0f; ob->state.delta[1] = 0.0f; ob->state.delta[2] = 0.0f;
    }
}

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

extern int animRightTag[];
void *fileGetMem(const char *name);

/**
 * Rounds an offset up to the next 16 byte boundary.
 *
 * @param offset Offset in bytes.
 * @return The offset aligned up to 16.
 */
static inline unsigned int alignAnim(unsigned int offset) {
    return (offset + 15) & ~15;
}

/**
 * Loads an animation file, fixes up its track and key pointers in place and registers it in the
 * animation table.
 *
 * @param name Path of the animation file.
 * @param index Slot of the animation table to fill.
 */
void loadAnimation(const char *name, int index) {
    EadAnim *anim = fileGetMem(name);
    unsigned int base = (unsigned int)anim;
    char *data;
    int i;
    int count;

    anim = (EadAnim *)alignAnim(base);
    anim->tracks = (EadTrack *)alignAnim(base + 48 + anim->nkeys * 4);
    animRightTag[index] = anim->tag;
    anim->keys = alignAnim(base + sizeof(EadAnim));
    pAnimations[index] = (AnimEntry *)anim;
    anim->endFrame = (anim->frames - 1.0f) / 60.0f;
    count = anim->ntracks;
    data = (char *)(base + sizeof(EadAnim) + alignAnim(anim->nkeys * 4) + count * sizeof(EadTrack));
    data = (char *)alignAnim((unsigned int)data);

    for (i = 0; i < count; i++) {
        EadTrack *track = &anim->tracks[i];
        track->data = (float *)data;
        switch (track->type) {
        case 0:
            data += 28;
            break;
        case 2:
            data += ((unsigned int)track->n * 16 | 12);
            break;
        case 4:
            data += 28 + (track->n - 1) * 12;
            break;
        case 8:
            data += track->n * 28;
            break;
        }
        data = (char *)alignAnim((unsigned int)data);
        track->x16 = anim->keys;
    }
}
/**
 * Stores the property flags of an animation table entry.
 *
 * @param idx Animation table slot.
 * @param prop New property flag word.
 */
void setAnimProp(int idx, int prop) {
    pAnimations[idx]->prop = prop;
}

/**
 * Looks up an animation table entry.
 *
 * @param idx Animation table slot.
 * @return The animation entry.
 */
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

void sceVu0MulMatrix(float *dst, float *m1, float *m2);

/**
 * Walks the part tree and multiplies each local matrix by its parent to get global matrices.
 * Recurses over children and siblings.
 *
 * @param ob Model being posed.
 * @param mtx Matrix array indexed by part matrix index.
 * @param idx Part to start at.
 * @param parent Parent part, or negative for the root.
 */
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

/**
 * Blends the matrices of fillet parts between two animation poses. Recurses down the part tree.
 *
 * @param ob Model holding both poses.
 * @param idx Part to start at.
 * @param t Blend weight from 0 to 1.
 */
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

/**
 * Copies the translation of each fillet part child into the fillet matrix. Recurses down the part
 * tree.
 *
 * @param ob Model holding the pose.
 * @param idx Part to start at.
 */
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
/**
 * Finds the keyframes that bracket a frame. A frame of zero or a single frame animation gives key
 * 0 for both.
 *
 * @param i Track index.
 * @param r Animation and frame reference.
 * @param endFrame Last frame of the animation.
 * @param keyLo Receives the lower keyframe index.
 * @param keyHi Receives the upper keyframe index.
 */
void getKeyFrames(int i, AnimKeyRef *r, float endFrame, int *keyLo, int *keyHi) {
    AnimKeyEntry *a = (AnimKeyEntry *)pAnimations[r->anim];
    float frame = r->frame;
    float end = a->endFrame;
    if (frame == 0.0f || a->frameCount == 1) {
        *keyLo = *keyHi = 0;
        return;
    }
    if (frame == end) {
        *keyLo = *keyHi = a->frameCount - 1;
        return;
    }
    *keyLo = *keyHi = 0;
    for (i = a->frameCount - 2; i >= 0; i--) {
        float t = a->keys[i] / 60.0f;
        if (t < r->frame) {
            *keyLo = i;
            *keyHi = i + 1;
            break;
        }
        if (frame == t) {
            *keyLo = *keyHi = i;
            break;
        }
    }
}
typedef struct {
    int anim;
    float frame, pos[3], prev[3], x, y, z, speed, pad, time;
    int done, side;
} AnimSlot;
typedef struct {
    unsigned char pad[88];
    AnimCurUnk58 *model;
    int pad92;
    AnimSlot a, b;
    float blend, unk228, weight;
    int flag;
} AnimObject;
typedef struct {
    int id;
    short type, head;
    int mode;
    unsigned char pad[2828];
    float scale;
    unsigned char pad2[124];
    float turn;
    float angle;
} AnimActor;
typedef struct {
    int pad[8];
    AnimObject *ob;
    int pad2[3];
    float pos[3], pad3[5], angle;
    int pad4[65], variant, pad5;
    AnimActor *actor;
} AnimProp;
extern int updateframesi;
extern int flinchsfx[];
int soundDelayStartEx(int, float *, int, int);

/**
 * Switches a prop to another animation with a blend. Does nothing while frames are not updating or
 * while a non interruptible animation is still playing. A prop flagged 16 skips the blend.
 *
 * @param p Animated prop.
 * @param n Animation table slot to play.
 * @param blend Blend time from the old animation.
 * @param speed Playback speed.
 */
void setAnim(AnimProp *p, int n, float blend, float speed) {
    float pos[8];
    AnimActor *actor = p->actor;
    float scale = actor->scale;
    int anim;
    float y, z;
    if (!updateframesi || p->ob->a.anim == 1) return;
    if ((pAnimations[p->ob->a.anim]->prop & 8) && !p->ob->a.done && !(pAnimations[n]->prop & 32)) return;
    if (pAnimations[p->ob->a.anim]->prop & 16) blend = 0.0f;
    if ((n >= 460 && n <= 464) || (n >= 444 && n <= 446))
        soundDelayStartEx(flinchsfx[actor->type], p->pos, 20, 0);
    if (n >= 443 && n <= 474 && p->ob->model->mode == 1) n += 38;
    switch (p->actor->mode) {
    case 0:
        if ((n >= 3 && n <= 13) || (n >= 113 && n <= 123)) anim = p->variant * 11 + n;
        else anim = n;
        if (blend == 0.0f) {
            if (n == 12 || n == 122) p->ob->a.side = 0;
            else if (n == 13 || n == 123) p->ob->a.side = 1;
            else p->ob->a.side = -1;
        } else {
            if (n == 12 || n == 122) p->ob->b.side = 0;
            else if (n == 13 || n == 123) p->ob->b.side = 1;
            else p->ob->b.side = -1;
        }
        break;
    case 1:
        if (blend == 0.0f) {
            if (n == 520 || n == 522) p->ob->a.side = 0;
            else if (n == 521 || n == 523) p->ob->a.side = 1;
            else p->ob->a.side = -1;
        } else {
            if (n == 520 || n == 522) p->ob->b.side = 0;
            else if (n == 521 || n == 523) p->ob->b.side = 1;
            else p->ob->b.side = -1;
        }
        anim = n;
        break;
    case 2:
        if (blend == 0.0f) {
            if (n == 560) p->ob->a.side = 0;
            else if (n == 561) p->ob->a.side = 1;
            else p->ob->a.side = -1;
        } else {
            if (n == 560) p->ob->b.side = 0;
            else if (n == 561) p->ob->b.side = 1;
            else p->ob->b.side = -1;
        }
        anim = n;
        break;
    default:
        anim = -1;
        break;
    }
    if (n >= 566 && n <= 606) {
        p->actor->turn = 0;
        p->actor->angle = p->angle;
    }
    __asm__("" : : : "$7");
    if (blend == 0.0f) {
        p->ob->a.anim = anim;
        p->ob->blend = blend;
        p->ob->a.speed = speed;
        p->ob->weight = 0;
        p->ob->a.frame = 0;
        p->ob->a.time = 0;
        p->ob->a.done = 0;
        extractAnimData(p->ob, pAnimations[anim], 0, 0, pos, scale);
        p->ob->b.anim = 0;
        p->ob->a.y = pos[1] - p->ob->a.prev[1];
        p->ob->a.pos[0] = p->ob->a.prev[0] = pos[0];
        y = pos[1];
        p->ob->a.pos[1] = y;
        z = pos[2];
        p->ob->a.prev[1] = y;
        p->ob->a.pos[2] = p->ob->a.prev[2] = z;
    } else {
        p->ob->flag = 1;
#ifdef VERSION_US_1_1
        if (p->ob->b.anim) p->ob->a = p->ob->b;
#else
        if (p->ob->b.anim && p->ob->b.anim != anim) p->ob->a = p->ob->b;
#endif
        p->ob->b.anim = anim;
        p->ob->blend = blend;
        p->ob->b.speed = speed;
        p->ob->weight = 0;
        p->ob->b.frame = 0;
        p->ob->b.time = 0;
        p->ob->b.done = 0;
        extractAnimData(p->ob, pAnimations[anim], 0, 0, pos, scale);
        p->ob->a.y = 0;
        p->ob->b.pos[0] = p->ob->b.prev[0] = pos[0];
        p->ob->b.pos[1] = pos[1];
        p->ob->b.pos[2] = p->ob->b.prev[2] = pos[2];
        __asm__(".p2align 3");
    }
    p->pos[1] -= p->ob->a.y;
    p->ob->a.prev[0] = p->ob->a.pos[0];
    p->ob->a.prev[1] = p->ob->a.pos[1];
    p->ob->a.prev[2] = p->ob->a.pos[2];
    p->ob->b.prev[0] = p->ob->b.pos[0];
    p->ob->b.prev[1] = p->ob->b.pos[1];
    p->ob->b.prev[2] = p->ob->b.pos[2];
}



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

/**
 * Copies the seven channel floats of one animation sample.
 *
 * @param out Destination sample.
 * @param d Source sample.
 */
static inline void eadCopy(float *out, float *d) {
    out[0] = d[0];
    out[1] = d[1];
    out[2] = d[2];
    out[3] = d[3];
    out[4] = d[4];
    out[5] = d[5];
    out[6] = d[6];
}

/**
 * Reads the channels of one track at a frame into a sample, by track type. Scales the translation
 * by the given factor.
 *
 * @param object Animation model the track belongs to.
 * @param animation Animation holding the tracks.
 * @param track Track index.
 * @param frame Frame to read.
 * @param out Receives the seven channel sample.
 * @param scale Translation scale.
 */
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

/**
 * Computes the root motion offset of the model animation over a frame range. The mode picks the
 * start and end frames.
 *
 * @param ob Character holding the model.
 * @param outx Receives the x offset.
 * @param outz Receives the z offset.
 * @param frames Frame range, updated by the call.
 * @param mode Range selection mode.
 */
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
/**
 * Computes the root motion offset of a named animation slot over a frame range. Like
 * extractAnimRoot but for any slot.
 *
 * @param ob Character whose scale is used.
 * @param anim Animation table slot.
 * @param outx Receives the x offset.
 * @param outz Receives the z offset.
 * @param frames Frame range, updated by the call.
 * @param mode Range selection mode.
 */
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
/**
 * Loads a matrix from the matrix array as the modelview.
 *
 * @param idx Index into the matrix array, 64 bytes each.
 */
void anim_LoadMatrix(int idx) {
    anim_SetModelview((char *)animMTXarray + (idx << 6), 2);
}

/**
 * Sets the matrix array that anim_LoadMatrix reads.
 *
 * @param arr Array of 4 by 4 matrices.
 */
void anim_SetMatrixArray(void *arr) {
    animMTXarray = arr;
}

/**
 * Pushes or replaces the modelview matrix. Bit 1 of the mode pushes a new stack level and bit 2
 * multiplies by the current top.
 *
 * @param mtx Matrix to apply.
 * @param mode Combination of the push and multiply bits.
 */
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
/**
 * Pops one level of the modelview stack and clears the offset.
 */
void anim_PopModelview(void) {
    animMTX_stackpos--;
    animMTX_offset = 0;
}

/**
 * Gets the matrix at the top of the modelview stack.
 *
 * @return The current modelview matrix.
 */
float *anim_GetModelview(void) {
    return animMTX[animMTX_stackpos + animMTX_offset];
}
/**
 * Maps an animation slot to the one that plays for this character. Applies the variant offset for
 * the swapped slot ranges and the alternate range for mode 1.
 *
 * @param a Character animation state.
 * @param slot Base animation slot.
 * @return The resolved animation slot.
 */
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
/**
 * Tests whether the current animation is a variant of the given base slot. Compares modulo the 11
 * slot variant stride.
 *
 * @param a Character animation state.
 * @param slot Base animation slot.
 * @return Nonzero when the current animation belongs to the slot.
 */
int curAnimBases(AnimChr *a, int slot) {
    int s;
    int slotRel;
    int s113;
    if (a->sub != 0 && a->sub->unk8 == 0 && ((unsigned int)(slotRel = slot - 3) < 11 || (unsigned int)(s113 = slot - 113) < 11)) {
        s113 = slot - 113;
        if (slot >= 113 && (unsigned int)(a->cur->slot1 - 113) < 330) {
            return (a->cur->slot1 - 113) % 11 == s113;
        }
        if (slot < 14 && a->cur->slot1 >= 3 && a->cur->slot1 < 333) {
            return (a->cur->slot1 - 3) % 11 == slotRel;
        }
        if (slot >= 113 && (unsigned int)(a->cur->flag - 113) < 330) {
            return (a->cur->flag - 113) % 11 == s113;
        }
        if (slot < 14 && a->cur->flag >= 3 && a->cur->flag < 333) {
            return (a->cur->flag - 3) % 11 == slotRel;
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
/**
 * Tests the first animation slot of the character against a base slot after the variant mapping.
 *
 * @param a Character animation state.
 * @param slot Base animation slot.
 * @return Nonzero when the first slot matches.
 */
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

/**
 * Tests the second animation slot of the character against a base slot after the variant mapping.
 *
 * @param a Character animation state.
 * @param slot Base animation slot.
 * @return Nonzero when the second slot matches.
 */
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
/**
 * Tells whether the current animation has finished. Reads the completion flag of whichever slot is
 * active.
 *
 * @param a Current animation record.
 * @return Nonzero when the animation is complete.
 */
int curAnimComplete(CurAnim *a) {
    if (!a->flag) {
        return a->complete0;
    }
    return a->complete1;
}
/**
 * Sets the playback speed of the current animation. Quirk: a negative stored speed is cleared
 * first, then overwritten by the argument anyway.
 *
 * @param a Current animation record.
 * @param speed New speed.
 */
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

/**
 * Starts the hit reaction for 0.3 time units.
 *
 * @param anim Animation state of the hit character.
 */
void animHitReact(AnimHitReact *anim) {
    anim->hitReactTime = 0.3f;
}
typedef struct {
    unsigned char pad0[16];
    int unk10;
    int unk14;
} AhuSub;

typedef struct {
    unsigned char pad0[92];
    AhuSub *sub;
} AhuCur;

typedef struct {
    unsigned char pad0[32];
    AhuCur *cur;
    unsigned char pad24[164];
    float time;
    unsigned char padcc[4];
    float mtx0[4][4];
    float mtx1[4][4];
    int bone0;
    int bone1;
} AhuOb;

extern float updateframesf;
void matrixRotZ(float m[4][4], float ang);

/**
 * Counts the hit reaction timer down by the frame time and clamps it at zero. Uses 50 Hz in the EU
 * build and 60 Hz otherwise.
 *
 * @param a Animation state of the hit character.
 */
void animHitReactUpdate(AhuOb *a) {
    float f;
#ifdef VERSION_EU
    a->time -= updateframesf / 50.0f;
#else
    a->time -= updateframesf / 60.0f;
#endif
    if (a->time < 0.0f) {
        a->time = 0.0f;
        a->bone0 = -1;
        a->bone1 = -1;
    }
    a->bone0 = a->cur->sub->unk10;
    f = a->time / 0.3f;
    matrixRotZ(a->mtx0, f * 0.34906587f);
    if (a->time > 0.18f) {
        a->bone1 = a->cur->sub->unk14;
        f = (a->time - 0.18f) / 0.120000005f;
        if (f > 0.5f) {
            matrixRotZ(a->mtx1, (f * 2.0f - 1.0f) * 0.296706f);
        } else {
            matrixRotZ(a->mtx1, (0.5f - f) * 2.0f * -0.296706f);
        }
    } else {
        f = a->time / 0.18f;
        a->bone1 = a->cur->sub->unk14;
        matrixRotZ(a->mtx1, f * -0.296706f * f * f);
    }
}
/**
 * Allocates the buffers of a skeleton slot and marks it in use.
 *
 * @param idx Skeleton slot.
 * @param arg Skeleton file name pointer stored for later loading.
 */
void loadSkeleton(int idx, int arg) {
    Skeleton *s = &skeletons[idx];
    s->p0 = memAlloc(1152, 2);
    s->p4 = memAlloc(512, 2);
    s->flag = 1;
    s->idx = idx;
    s->arg = arg;
}
/**
 * Restarts the animation module. Does nothing.
 */
void animRestart(void) {
}

extern int lvlevelnum;
void packfileLoad(const char *, int, int);

/**
 * Loads the front end animations when the level is the front end level 102. Does nothing for other
 * levels.
 */
void animReset(void) {
    if (lvlevelnum != 102) return;
    loadAnimation("host0:anim/data/spb_m0.raw", 617);
    loadAnimation("host0:anim/data/fem/spb_f0.raw", 618);
    loadAnimation("host0:anim/data/fe/chinesecookact_m0.raw", 620);
    loadAnimation("host0:anim/data/fe/duckmanact_m0.raw", 622);
    loadAnimation("host0:anim/data/fe/ezraalienact_m0.raw", 623);
    loadAnimation("host0:anim/data/fe/genericswatact_m0.raw", 624);
    loadAnimation("host0:anim/data/fe/hoodrejectact_m0.raw", 625);
    loadAnimation("host0:anim/data/fe/insectmonsteract_m0.raw", 626);
    loadAnimation("host0:anim/data/fe/malecopact_m0.raw", 627);
    loadAnimation("host0:anim/data/fe/maleperiodact_m0.raw", 629);
    loadAnimation("host0:anim/data/fe/maleresdogact_m0.raw", 631);
    loadAnimation("host0:anim/data/fe/malespacemarineact_m0.raw", 633);
    loadAnimation("host0:anim/data/fe/maleteenact_m0.raw", 634);
    loadAnimation("host0:anim/data/fe/maleteenstand_m0.raw", 654);
    loadAnimation("host0:anim/data/fe/mrbigact_m0.raw", 635);
    loadAnimation("host0:anim/data/fe/overallsmutant_m0.raw", 636);
    loadAnimation("host0:anim/data/fe/robofishact_m0.raw", 637);
    loadAnimation("host0:anim/data/fe/skinnyswatact_m0.raw", 638);
    loadAnimation("host0:anim/data/fe/skinnyswatact_prop.raw", 639);
    loadAnimation("host0:anim/data/fe/swampthingact_m0.raw", 640);
    loadAnimation("host0:anim/data/fe/zombieact_z0.raw", 642);
    loadAnimation("host0:anim/data/fe/bouncystand_m0.raw", 644);
    loadAnimation("host0:anim/data/fe/chinesecookstand_m0.raw", 621);
    loadAnimation("host0:anim/data/fe/duckmanstand_m0.raw", 645);
    loadAnimation("host0:anim/data/fe/ezraalienstand_m0.raw", 646);
    loadAnimation("host0:anim/data/fe/genericswatstand_m0.raw", 647);
    loadAnimation("host0:anim/data/fe/insectmonsterstand_m0.raw", 648);
    loadAnimation("host0:anim/data/fe/malecopstand_m0.raw", 649);
    loadAnimation("host0:anim/data/fe/malehoodstand_m0.raw", 650);
    loadAnimation("host0:anim/data/fe/maleperiodstand_m0.raw", 651);
    loadAnimation("host0:anim/data/fe/maleresdogstand_m0.raw", 652);
    loadAnimation("host0:anim/data/fe/malespacemarinestand_m0.raw", 653);
    loadAnimation("host0:anim/data/fe/mrbigstand_m0.raw", 655);
    loadAnimation("host0:anim/data/fe/mrbigend_m0.raw", 656);
    loadAnimation("host0:anim/data/fe/robofishstand_m0.raw", 657);
    loadAnimation("host0:anim/data/fe/robotstand_m0.raw", 658);
    loadAnimation("host0:anim/data/fe/swampthingstand_m0.raw", 659);
    loadAnimation("host0:anim/data/fe/duckmanend_m0.raw", 661);
    loadAnimation("host0:anim/data/fe/ezraalienend_m0.raw", 662);
    loadAnimation("host0:anim/data/fe/maleperiodend_m0.raw", 663);
    loadAnimation("host0:anim/data/fe/malerobotend_m0.raw", 665);
    loadAnimation("host0:anim/data/fe/malerobotact_m0.raw", 666);
    loadAnimation("host0:anim/data/fe/2gunsact_m0.raw", 667);
    loadAnimation("host0:anim/data/fe/blowkissact_f0.raw", 668);
    loadAnimation("host0:anim/data/fe/femalefuturecopact_f0.raw", 669);
    loadAnimation("host0:anim/data/fe/femalehoodact_m0.raw", 670);
    loadAnimation("host0:anim/data/fe/femalerobotact_f0.raw", 672);
    loadAnimation("host0:anim/data/fe/preistessact_f0.raw", 674);
    loadAnimation("host0:anim/data/fe/2gunsstand_m0.raw", 675);
    loadAnimation("host0:anim/data/fe/femalefuturecopstand_f0.raw", 676);
    loadAnimation("host0:anim/data/fe/femalehoodstand_m0.raw", 677);
    loadAnimation("host0:anim/data/fe/femalerobotstand_m0.raw", 679);
    loadAnimation("host0:anim/data/fe/preistessstand_f0.raw", 681);
    loadAnimation("host0:anim/data/fe/2gunsend_m0.raw", 682);
    loadAnimation("host0:anim/data/fe/blowkissend_m0_m0.raw", 683);
    loadAnimation("host0:anim/data/fe/femalefuturecopend_f0.raw", 684);
    loadAnimation("host0:anim/data/fe/femalerobotend_m0.raw", 685);
    loadAnimation("host0:anim/data/fe/preistessend_m0.raw", 687);
    loadAnimation("host0:anim/data/fe/impersonatoract_m0.raw", 688);
    loadAnimation("host0:anim/data/fe/impersonatorend_m0.raw", 689);
    loadAnimation("host0:anim/data/fe/impersonatorstand_m0.raw", 690);
    loadAnimation("host0:anim/data/fe/femalecopact_f0.raw", 691);
    loadAnimation("host0:anim/data/fe/femalecopend_f0.raw", 692);
    loadAnimation("host0:anim/data/fe/femalecopstand2_f0.raw", 693);
    loadAnimation("host0:anim/data/fe/femaleperiodact_f0.raw", 695);
    loadAnimation("host0:anim/data/fe/femaleperiodend_f0.raw", 696);
    loadAnimation("host0:anim/data/fe/femaleperiodstand_f0.raw", 697);
    loadAnimation("host0:anim/data/fe/femalescientistact_f0.raw", 698);
    loadAnimation("host0:anim/data/fe/femalescientistend_f0.raw", 699);
    loadAnimation("host0:anim/data/fe/femalescientiststand_f0.raw", 700);
    loadAnimation("host0:anim/data/fe/malefutureact_m0.raw", 701);
    loadAnimation("host0:anim/data/fe/malefutureend_m0.raw", 702);
    loadAnimation("host0:anim/data/fe/malefuturestand_m0.raw", 703);
    loadAnimation("host0:anim/data/fe/malescientistact_m0.raw", 704);
    loadAnimation("host0:anim/data/fe/malescientistend_m0.raw", 705);
    loadAnimation("host0:anim/data/fe/malescientiststand_m0.raw", 706);
    loadAnimation("host0:anim/data/fe/cheerleaderstand_m0.raw", 707);
    loadAnimation("host0:anim/data/fe/cheerleaderend_f0.raw", 708);
    loadAnimation("host0:anim/data/fe/kissstand_m0.raw", 709);
    loadAnimation("host0:anim/data/fe/femalespacemarinestand_f0.raw", 710);
    loadAnimation("host0:anim/data/fe/femalefuturecopact_prop2.raw", 694);
    loadAnimation("host0:anim/data/fe/femalefuturecopend_prop2.raw", 711);
    loadAnimation("host0:anim/data/fe/femalehoodact_prop.raw", 671);
    loadAnimation("host0:anim/data/fe/femalehoodstand_prop.raw", 678);
    loadAnimation("host0:anim/data/fe/femalerobotact_prop.raw", 673);
    loadAnimation("host0:anim/data/fe/femalerobotend_prop.raw", 686);
    loadAnimation("host0:anim/data/fe/femalerobotstand_prop.raw", 680);
    loadAnimation("host0:anim/data/fe/femalespacemarineact_prop.raw", 712);
    loadAnimation("host0:anim/data/fe/malecopact_prop.raw", 628);
    loadAnimation("host0:anim/data/fe/maleperiodact_prop.raw", 630);
    loadAnimation("host0:anim/data/fe/maleperiodend_prop.raw", 664);
    loadAnimation("host0:anim/data/fe/maleresdogact_prop.raw", 632);
    loadAnimation("host0:anim/data/fe/swampthingact_prop.raw", 641);
    loadAnimation("host0:anim/data/fe/swampthingstand_prop.raw", 660);
    loadAnimation("host0:anim/data/fe/femalespacemarineact_f0.raw", 713);
    loadAnimation("host0:anim/data/fe/cheerleaderact_f0.raw", 714);
    setAnimProp(617, 3);
    setAnimProp(618, 3);
    setAnimProp(620, 2);
    setAnimProp(622, 2);
    setAnimProp(623, 2);
    setAnimProp(624, 2);
    setAnimProp(625, 2);
    setAnimProp(626, 2);
    setAnimProp(627, 2);
    setAnimProp(628, 6);
    setAnimProp(629, 2);
    setAnimProp(630, 2);
    setAnimProp(631, 2);
    setAnimProp(632, 2);
    setAnimProp(633, 2);
    setAnimProp(634, 2);
    setAnimProp(635, 2);
    setAnimProp(636, 2);
    setAnimProp(637, 2);
    setAnimProp(638, 2);
    setAnimProp(639, 2);
    setAnimProp(640, 2);
    setAnimProp(642, 2);
    setAnimProp(644, 3);
    setAnimProp(621, 3);
    setAnimProp(645, 3);
    setAnimProp(646, 3);
    setAnimProp(647, 3);
    setAnimProp(648, 3);
    setAnimProp(649, 3);
    setAnimProp(650, 3);
    setAnimProp(651, 3);
    setAnimProp(652, 3);
    setAnimProp(653, 3);
    setAnimProp(654, 3);
    setAnimProp(655, 3);
    setAnimProp(657, 3);
    setAnimProp(658, 3);
    setAnimProp(659, 3);
    setAnimProp(661, 3);
    setAnimProp(662, 3);
    setAnimProp(663, 3);
    setAnimProp(664, 3);
    setAnimProp(665, 3);
    setAnimProp(666, 2);
    setAnimProp(667, 2);
    setAnimProp(668, 2);
    setAnimProp(669, 2);
    setAnimProp(670, 2);
    setAnimProp(671, 2);
    setAnimProp(672, 2);
    setAnimProp(673, 2);
    setAnimProp(674, 2);
    setAnimProp(675, 3);
    setAnimProp(676, 3);
    setAnimProp(677, 3);
    setAnimProp(678, 3);
    setAnimProp(680, 3);
    setAnimProp(681, 3);
    setAnimProp(682, 3);
    setAnimProp(683, 3);
    setAnimProp(684, 3);
    setAnimProp(687, 3);
    setAnimProp(688, 2);
    setAnimProp(689, 3);
    setAnimProp(690, 3);
    setAnimProp(691, 2);
    setAnimProp(692, 2);
    setAnimProp(693, 3);
    setAnimProp(695, 2);
    setAnimProp(696, 3);
    setAnimProp(697, 3);
    setAnimProp(698, 2);
    setAnimProp(699, 3);
    setAnimProp(700, 3);
    setAnimProp(701, 2);
    setAnimProp(702, 3);
    setAnimProp(703, 3);
    setAnimProp(704, 2);
    setAnimProp(705, 3);
    setAnimProp(706, 3);
    setAnimProp(707, 3);
    setAnimProp(709, 3);
    setAnimProp(710, 3);
    setAnimProp(679, 3);
    setAnimProp(685, 3);
    setAnimProp(694, 2);
    setAnimProp(711, 3);
    setAnimProp(671, 2);
    setAnimProp(678, 3);
    setAnimProp(673, 2);
    setAnimProp(686, 3);
    setAnimProp(680, 3);
    setAnimProp(712, 2);
    setAnimProp(628, 2);
    setAnimProp(630, 2);
    setAnimProp(664, 3);
    setAnimProp(632, 2);
    setAnimProp(641, 2);
    setAnimProp(660, 3);
    setAnimProp(713, 2);
    setAnimProp(656, 3);
    setAnimProp(714, 2);
    setAnimProp(708, 3);
}

/**
 * Loads the animation pack, both skeletons and every game animation file into the animation table.
 */
void animMake(void) {
    int i;
    packfileLoad("cdrom0:\\PAK\\ANIM.PAK;1", 1, 2);
    loadSkeleton(0, (int)"host0:anim/data/male_skeleton.raw");
    loadSkeleton(1, (int)"host0:anim/data/newanims/fskel.raw");
    loadAnimation("host0:anim/data/rf_m0.raw", 4);
    loadAnimation("host0:anim/data/rf_m1.raw", 15);
    loadAnimation("host0:anim/data/rf_m1a.raw", 26);
    loadAnimation("host0:anim/data/rf_m2.raw", 48);
    loadAnimation("host0:anim/data/rf_m2a.raw", 37);
    loadAnimation("host0:anim/data/rf_m1b.raw", 59);
    loadAnimation("host0:anim/data/rf_m2b.raw", 70);
    loadAnimation("host0:anim/data/rf_m0f.raw", 81);
    loadAnimation("host0:anim/data/rf_m1f.raw", 92);
    loadAnimation("host0:anim/data/rf_m2f.raw", 103);
    loadAnimation("host0:anim/data/rb_m0.raw", 5);
    loadAnimation("host0:anim/data/rb_m1.raw", 16);
    loadAnimation("host0:anim/data/rb_m1a.raw", 27);
    loadAnimation("host0:anim/data/rb_m2.raw", 49);
    loadAnimation("host0:anim/data/rb_m2a.raw", 38);
    loadAnimation("host0:anim/data/rb_m1b.raw", 60);
    loadAnimation("host0:anim/data/rb_m2b.raw", 71);
    loadAnimation("host0:anim/data/rb_m0f.raw", 82);
    loadAnimation("host0:anim/data/rb_m1f.raw", 93);
    loadAnimation("host0:anim/data/rb_m2f.raw", 104);
    loadAnimation("host0:anim/data/sf_m0.raw", 8);
    loadAnimation("host0:anim/data/sf_m1.raw", 19);
    loadAnimation("host0:anim/data/sf_m1a.raw", 30);
    loadAnimation("host0:anim/data/sf_m2.raw", 52);
    loadAnimation("host0:anim/data/sf_m2a.raw", 41);
    loadAnimation("host0:anim/data/sf_m1b.raw", 63);
    loadAnimation("host0:anim/data/sf_m2b.raw", 74);
    loadAnimation("host0:anim/data/sf_m0f.raw", 85);
    loadAnimation("host0:anim/data/sf_m1f.raw", 96);
    loadAnimation("host0:anim/data/sf_m2f.raw", 107);
    loadAnimation("host0:anim/data/sb_m0.raw", 9);
    loadAnimation("host0:anim/data/sb_m1.raw", 20);
    loadAnimation("host0:anim/data/sb_m1a.raw", 31);
    loadAnimation("host0:anim/data/sb_m2.raw", 53);
    loadAnimation("host0:anim/data/sb_m2a.raw", 42);
    loadAnimation("host0:anim/data/sb_m1b.raw", 64);
    loadAnimation("host0:anim/data/sb_m2b.raw", 75);
    loadAnimation("host0:anim/data/sb_m0f.raw", 86);
    loadAnimation("host0:anim/data/sb_m1f.raw", 97);
    loadAnimation("host0:anim/data/sb_m2f.raw", 108);
    loadAnimation("host0:anim/data/rr_m0.raw", 6);
    loadAnimation("host0:anim/data/rr_m1.raw", 17);
    loadAnimation("host0:anim/data/rr_m1a.raw", 28);
    loadAnimation("host0:anim/data/rr_m2.raw", 50);
    loadAnimation("host0:anim/data/rr_m2a.raw", 39);
    loadAnimation("host0:anim/data/rr_m1b.raw", 61);
    loadAnimation("host0:anim/data/rr_m2b.raw", 72);
    loadAnimation("host0:anim/data/rr_m0f.raw", 83);
    loadAnimation("host0:anim/data/rr_m1f.raw", 94);
    loadAnimation("host0:anim/data/rr_m2f.raw", 105);
    loadAnimation("host0:anim/data/cr_m0.raw", 117);
    loadAnimation("host0:anim/data/cr_m1.raw", 128);
    loadAnimation("host0:anim/data/cr_m1a.raw", 139);
    loadAnimation("host0:anim/data/cr_m2.raw", 161);
    loadAnimation("host0:anim/data/cr_m2a.raw", 150);
    loadAnimation("host0:anim/data/cr_m1b.raw", 172);
    loadAnimation("host0:anim/data/cr_m2b.raw", 183);
    loadAnimation("host0:anim/data/cr_m0f.raw", 194);
    loadAnimation("host0:anim/data/cr_m1f.raw", 205);
    loadAnimation("host0:anim/data/cr_m2f.raw", 216);
    loadAnimation("host0:anim/data/rl_m0.raw", 7);
    loadAnimation("host0:anim/data/rl_m1.raw", 18);
    loadAnimation("host0:anim/data/rl_m1a.raw", 29);
    loadAnimation("host0:anim/data/rl_m2.raw", 51);
    loadAnimation("host0:anim/data/rl_m2a.raw", 40);
    loadAnimation("host0:anim/data/rl_m1b.raw", 62);
    loadAnimation("host0:anim/data/rl_m2b.raw", 73);
    loadAnimation("host0:anim/data/rl_m0f.raw", 84);
    loadAnimation("host0:anim/data/rl_m1f.raw", 95);
    loadAnimation("host0:anim/data/rl_m2f.raw", 106);
    loadAnimation("host0:anim/data/sr_m0.raw", 10);
    loadAnimation("host0:anim/data/sr_m1.raw", 21);
    loadAnimation("host0:anim/data/sr_m1a.raw", 32);
    loadAnimation("host0:anim/data/sr_m2.raw", 54);
    loadAnimation("host0:anim/data/sr_m2a.raw", 43);
    loadAnimation("host0:anim/data/sr_m1b.raw", 65);
    loadAnimation("host0:anim/data/sr_m2b.raw", 76);
    loadAnimation("host0:anim/data/sr_m0f.raw", 87);
    loadAnimation("host0:anim/data/sr_m1f.raw", 98);
    loadAnimation("host0:anim/data/sr_m2f.raw", 109);
    loadAnimation("host0:anim/data/sl_m0.raw", 11);
    loadAnimation("host0:anim/data/sl_m1.raw", 22);
    loadAnimation("host0:anim/data/sl_m1a.raw", 33);
    loadAnimation("host0:anim/data/sl_m2.raw", 55);
    loadAnimation("host0:anim/data/sl_m2a.raw", 44);
    loadAnimation("host0:anim/data/sl_m1b.raw", 66);
    loadAnimation("host0:anim/data/sl_m2b.raw", 77);
    loadAnimation("host0:anim/data/sl_m0f.raw", 88);
    loadAnimation("host0:anim/data/sl_m1f.raw", 99);
    loadAnimation("host0:anim/data/sl_m2f.raw", 110);
    loadAnimation("host0:anim/data/spb_m0.raw", 3);
    loadAnimation("host0:anim/data/spb_m1.raw", 14);
    loadAnimation("host0:anim/data/spb_m1a.raw", 25);
    loadAnimation("host0:anim/data/spb_m2.raw", 47);
    loadAnimation("host0:anim/data/spb_m2a.raw", 36);
    loadAnimation("host0:anim/data/spb_m1b.raw", 58);
    loadAnimation("host0:anim/data/spb_m2b.raw", 69);
    loadAnimation("host0:anim/data/spb_m0f.raw", 80);
    loadAnimation("host0:anim/data/spb_m1f.raw", 91);
    loadAnimation("host0:anim/data/spb_m2f.raw", 102);
    loadAnimation("host0:anim/data/cspb_m0.raw", 113);
    loadAnimation("host0:anim/data/cspb_m1.raw", 124);
    loadAnimation("host0:anim/data/cspb_m1a.raw", 135);
    loadAnimation("host0:anim/data/cspb_m2.raw", 157);
    loadAnimation("host0:anim/data/cspb_m2a.raw", 146);
    loadAnimation("host0:anim/data/cspb_m1b.raw", 168);
    loadAnimation("host0:anim/data/cspb_m2b.raw", 179);
    loadAnimation("host0:anim/data/cspb_m0f.raw", 190);
    loadAnimation("host0:anim/data/cspb_m1f.raw", 201);
    loadAnimation("host0:anim/data/cspb_m2f.raw", 212);
    loadAnimation("host0:anim/data/cff_m0.raw", 114);
    loadAnimation("host0:anim/data/cff_m1.raw", 125);
    loadAnimation("host0:anim/data/cff_m1a.raw", 136);
    loadAnimation("host0:anim/data/cff_m2.raw", 158);
    loadAnimation("host0:anim/data/cff_m2a.raw", 147);
    loadAnimation("host0:anim/data/cff_m1b.raw", 169);
    loadAnimation("host0:anim/data/cff_m2b.raw", 180);
    loadAnimation("host0:anim/data/cff_m0f.raw", 191);
    loadAnimation("host0:anim/data/cff_m1f.raw", 202);
    loadAnimation("host0:anim/data/cff_m2f.raw", 213);
    loadAnimation("host0:anim/data/cfb_m0.raw", 115);
    loadAnimation("host0:anim/data/cfb_m1.raw", 126);
    loadAnimation("host0:anim/data/cfb_m1a.raw", 137);
    loadAnimation("host0:anim/data/cfb_m2.raw", 159);
    loadAnimation("host0:anim/data/cfb_m2a.raw", 148);
    loadAnimation("host0:anim/data/cfb_m1b.raw", 170);
    loadAnimation("host0:anim/data/cfb_m2b.raw", 181);
    loadAnimation("host0:anim/data/cfb_m0f.raw", 192);
    loadAnimation("host0:anim/data/cfb_m1f.raw", 203);
    loadAnimation("host0:anim/data/cfb_m2f.raw", 214);
    loadAnimation("host0:anim/data/cfl_m0.raw", 118);
    loadAnimation("host0:anim/data/cfl_m1.raw", 129);
    loadAnimation("host0:anim/data/cfl_m1a.raw", 140);
    loadAnimation("host0:anim/data/cfl_m2.raw", 162);
    loadAnimation("host0:anim/data/cfl_m2a.raw", 151);
    loadAnimation("host0:anim/data/cfl_m1b.raw", 173);
    loadAnimation("host0:anim/data/cfl_m2b.raw", 184);
    loadAnimation("host0:anim/data/cfl_m0f.raw", 195);
    loadAnimation("host0:anim/data/cfl_m1f.raw", 206);
    loadAnimation("host0:anim/data/cfl_m2f.raw", 217);
    loadAnimation("host0:anim/data/cfr_m0.raw", 119);
    loadAnimation("host0:anim/data/cfr_m1.raw", 130);
    loadAnimation("host0:anim/data/cfr_m1a.raw", 141);
    loadAnimation("host0:anim/data/cfr_m2.raw", 163);
    loadAnimation("host0:anim/data/cfr_m2a.raw", 152);
    loadAnimation("host0:anim/data/cfr_m1b.raw", 174);
    loadAnimation("host0:anim/data/cfr_m2b.raw", 185);
    loadAnimation("host0:anim/data/cfr_m0f.raw", 196);
    loadAnimation("host0:anim/data/cfr_m1f.raw", 207);
    loadAnimation("host0:anim/data/cfr_m2f.raw", 218);
    loadAnimation("host0:anim/data/cf_m0.raw", 120);
    loadAnimation("host0:anim/data/cf_m1.raw", 131);
    loadAnimation("host0:anim/data/cf_m1a.raw", 142);
    loadAnimation("host0:anim/data/cf_m2.raw", 164);
    loadAnimation("host0:anim/data/cf_m2a.raw", 153);
    loadAnimation("host0:anim/data/cf_m1b.raw", 175);
    loadAnimation("host0:anim/data/cf_m2b.raw", 186);
    loadAnimation("host0:anim/data/cf_m0f.raw", 197);
    loadAnimation("host0:anim/data/cf_m1f.raw", 208);
    loadAnimation("host0:anim/data/cf_m2f.raw", 219);
    loadAnimation("host0:anim/data/cb_m0.raw", 121);
    loadAnimation("host0:anim/data/cb_m1.raw", 132);
    loadAnimation("host0:anim/data/cb_m1a.raw", 143);
    loadAnimation("host0:anim/data/cb_m2.raw", 165);
    loadAnimation("host0:anim/data/cb_m2a.raw", 154);
    loadAnimation("host0:anim/data/cb_m1b.raw", 176);
    loadAnimation("host0:anim/data/cb_m2b.raw", 187);
    loadAnimation("host0:anim/data/cb_m0f.raw", 198);
    loadAnimation("host0:anim/data/cb_m1f.raw", 209);
    loadAnimation("host0:anim/data/cb_m2f.raw", 220);
    loadAnimation("host0:anim/data/cl_m0.raw", 116);
    loadAnimation("host0:anim/data/cl_m1.raw", 127);
    loadAnimation("host0:anim/data/cl_m1a.raw", 138);
    loadAnimation("host0:anim/data/cl_m2.raw", 160);
    loadAnimation("host0:anim/data/cl_m2a.raw", 149);
    loadAnimation("host0:anim/data/cl_m1b.raw", 171);
    loadAnimation("host0:anim/data/cl_m2b.raw", 182);
    loadAnimation("host0:anim/data/cl_m0f.raw", 193);
    loadAnimation("host0:anim/data/cl_m1f.raw", 204);
    loadAnimation("host0:anim/data/cl_m2f.raw", 215);
    loadAnimation("host0:anim/data/tl_m0.raw", 12);
    loadAnimation("host0:anim/data/tl_m1.raw", 23);
    loadAnimation("host0:anim/data/tl_m1a.raw", 34);
    loadAnimation("host0:anim/data/tl_m2.raw", 56);
    loadAnimation("host0:anim/data/tl_m2a.raw", 45);
    loadAnimation("host0:anim/data/tl_m1b.raw", 67);
    loadAnimation("host0:anim/data/tl_m2b.raw", 78);
    loadAnimation("host0:anim/data/tl_m0f.raw", 89);
    loadAnimation("host0:anim/data/tl_m1f.raw", 100);
    loadAnimation("host0:anim/data/tl_m2f.raw", 111);
    loadAnimation("host0:anim/data/ctl_m0.raw", 122);
    loadAnimation("host0:anim/data/ctl_m1.raw", 133);
    loadAnimation("host0:anim/data/ctl_m1a.raw", 144);
    loadAnimation("host0:anim/data/ctl_m2.raw", 166);
    loadAnimation("host0:anim/data/ctl_m2a.raw", 155);
    loadAnimation("host0:anim/data/ctl_m1b.raw", 177);
    loadAnimation("host0:anim/data/ctl_m2b.raw", 188);
    loadAnimation("host0:anim/data/ctl_m0f.raw", 199);
    loadAnimation("host0:anim/data/ctl_m1f.raw", 210);
    loadAnimation("host0:anim/data/ctl_m2f.raw", 221);
    loadAnimation("host0:anim/data/tr_m0.raw", 13);
    loadAnimation("host0:anim/data/tr_m1.raw", 24);
    loadAnimation("host0:anim/data/tr_m1a.raw", 35);
    loadAnimation("host0:anim/data/tr_m2.raw", 57);
    loadAnimation("host0:anim/data/tr_m2a.raw", 46);
    loadAnimation("host0:anim/data/tr_m1b.raw", 68);
    loadAnimation("host0:anim/data/tr_m2b.raw", 79);
    loadAnimation("host0:anim/data/tr_m0f.raw", 90);
    loadAnimation("host0:anim/data/tr_m1f.raw", 101);
    loadAnimation("host0:anim/data/tr_m0f.raw", 112);
    loadAnimation("host0:anim/data/ctr_m0.raw", 123);
    loadAnimation("host0:anim/data/ctr_m1.raw", 134);
    loadAnimation("host0:anim/data/ctr_m1a.raw", 145);
    loadAnimation("host0:anim/data/ctr_m2.raw", 167);
    loadAnimation("host0:anim/data/ctr_m2a.raw", 156);
    loadAnimation("host0:anim/data/ctr_m1b.raw", 178);
    loadAnimation("host0:anim/data/ctr_m2b.raw", 189);
    loadAnimation("host0:anim/data/ctr_m0f.raw", 200);
    loadAnimation("host0:anim/data/ctr_m1f.raw", 211);
    loadAnimation("host0:anim/data/ctr_m0f.raw", 222);
    loadAnimation("host0:anim/data/fem/rf_f0.raw", 224);
    loadAnimation("host0:anim/data/fem/rf_f1.raw", 235);
    loadAnimation("host0:anim/data/fem/rf_f1a.raw", 246);
    loadAnimation("host0:anim/data/fem/rf_f2.raw", 268);
    loadAnimation("host0:anim/data/fem/rf_f2a.raw", 257);
    loadAnimation("host0:anim/data/fem/rf_f1b.raw", 279);
    loadAnimation("host0:anim/data/fem/rf_f2b.raw", 290);
    loadAnimation("host0:anim/data/fem/rf_f0f.raw", 301);
    loadAnimation("host0:anim/data/fem/rf_f1f.raw", 312);
    loadAnimation("host0:anim/data/fem/rf_f2f.raw", 323);
    loadAnimation("host0:anim/data/fem/rb_f0.raw", 225);
    loadAnimation("host0:anim/data/fem/rb_f1.raw", 236);
    loadAnimation("host0:anim/data/fem/rb_f1a.raw", 247);
    loadAnimation("host0:anim/data/fem/rb_f2.raw", 269);
    loadAnimation("host0:anim/data/fem/rb_f2a.raw", 258);
    loadAnimation("host0:anim/data/fem/rb_f1b.raw", 280);
    loadAnimation("host0:anim/data/fem/rb_f2b.raw", 291);
    loadAnimation("host0:anim/data/fem/rb_f0f.raw", 302);
    loadAnimation("host0:anim/data/fem/rb_f1f.raw", 313);
    loadAnimation("host0:anim/data/fem/rb_f2f.raw", 324);
    loadAnimation("host0:anim/data/fem/sf_f0.raw", 228);
    loadAnimation("host0:anim/data/fem/sf_f1.raw", 239);
    loadAnimation("host0:anim/data/fem/sf_f1a.raw", 250);
    loadAnimation("host0:anim/data/fem/sf_f2.raw", 272);
    loadAnimation("host0:anim/data/fem/sf_f2a.raw", 261);
    loadAnimation("host0:anim/data/fem/sf_f1b.raw", 283);
    loadAnimation("host0:anim/data/fem/sf_f2b.raw", 294);
    loadAnimation("host0:anim/data/fem/sf_f0f.raw", 305);
    loadAnimation("host0:anim/data/fem/sf_f1f.raw", 316);
    loadAnimation("host0:anim/data/fem/sf_f2f.raw", 327);
    loadAnimation("host0:anim/data/fem/sb_f0.raw", 229);
    loadAnimation("host0:anim/data/fem/sb_f1.raw", 240);
    loadAnimation("host0:anim/data/fem/sb_f1a.raw", 251);
    loadAnimation("host0:anim/data/fem/sb_f2.raw", 273);
    loadAnimation("host0:anim/data/fem/sb_f2a.raw", 262);
    loadAnimation("host0:anim/data/fem/sb_f1b.raw", 284);
    loadAnimation("host0:anim/data/fem/sb_f2b.raw", 295);
    loadAnimation("host0:anim/data/fem/sb_f0f.raw", 306);
    loadAnimation("host0:anim/data/fem/sb_f1f.raw", 317);
    loadAnimation("host0:anim/data/fem/sb_f2f.raw", 328);
    loadAnimation("host0:anim/data/fem/rr_f0.raw", 226);
    loadAnimation("host0:anim/data/fem/rr_f1.raw", 237);
    loadAnimation("host0:anim/data/fem/rr_f1a.raw", 248);
    loadAnimation("host0:anim/data/fem/rr_f2.raw", 270);
    loadAnimation("host0:anim/data/fem/rr_f2a.raw", 259);
    loadAnimation("host0:anim/data/fem/rr_f1b.raw", 281);
    loadAnimation("host0:anim/data/fem/rr_f2b.raw", 292);
    loadAnimation("host0:anim/data/fem/rr_f0f.raw", 303);
    loadAnimation("host0:anim/data/fem/rr_f1f.raw", 314);
    loadAnimation("host0:anim/data/fem/rr_f2f.raw", 325);
    loadAnimation("host0:anim/data/fem/cr_f0.raw", 337);
    loadAnimation("host0:anim/data/fem/cr_f1.raw", 348);
    loadAnimation("host0:anim/data/fem/cr_f1a.raw", 359);
    loadAnimation("host0:anim/data/fem/cr_f2.raw", 381);
    loadAnimation("host0:anim/data/fem/cr_f2a.raw", 370);
    loadAnimation("host0:anim/data/fem/cr_f1b.raw", 392);
    loadAnimation("host0:anim/data/fem/cr_f2b.raw", 403);
    loadAnimation("host0:anim/data/fem/cr_f0f.raw", 414);
    loadAnimation("host0:anim/data/fem/cr_f1f.raw", 425);
    loadAnimation("host0:anim/data/fem/cr_f2f.raw", 436);
    loadAnimation("host0:anim/data/fem/rl_f0.raw", 227);
    loadAnimation("host0:anim/data/fem/rl_f1.raw", 238);
    loadAnimation("host0:anim/data/fem/rl_f1a.raw", 249);
    loadAnimation("host0:anim/data/fem/rl_f2.raw", 271);
    loadAnimation("host0:anim/data/fem/rl_f2a.raw", 260);
    loadAnimation("host0:anim/data/fem/rl_f1b.raw", 282);
    loadAnimation("host0:anim/data/fem/rl_f2b.raw", 293);
    loadAnimation("host0:anim/data/fem/rl_f0f.raw", 304);
    loadAnimation("host0:anim/data/fem/rl_f1f.raw", 315);
    loadAnimation("host0:anim/data/fem/rl_f2f.raw", 326);
    loadAnimation("host0:anim/data/fem/sr_f0.raw", 230);
    loadAnimation("host0:anim/data/fem/sr_f1.raw", 241);
    loadAnimation("host0:anim/data/fem/sr_f1a.raw", 252);
    loadAnimation("host0:anim/data/fem/sr_f2.raw", 274);
    loadAnimation("host0:anim/data/fem/sr_f2a.raw", 263);
    loadAnimation("host0:anim/data/fem/sr_f1b.raw", 285);
    loadAnimation("host0:anim/data/fem/sr_f2b.raw", 296);
    loadAnimation("host0:anim/data/fem/sr_f0f.raw", 307);
    loadAnimation("host0:anim/data/fem/sr_f1f.raw", 318);
    loadAnimation("host0:anim/data/fem/sr_f2f.raw", 329);
    loadAnimation("host0:anim/data/fem/sl_f0.raw", 231);
    loadAnimation("host0:anim/data/fem/sl_f1.raw", 242);
    loadAnimation("host0:anim/data/fem/sl_f1a.raw", 253);
    loadAnimation("host0:anim/data/fem/sl_f2.raw", 275);
    loadAnimation("host0:anim/data/fem/sl_f2a.raw", 264);
    loadAnimation("host0:anim/data/fem/sl_f1b.raw", 286);
    loadAnimation("host0:anim/data/fem/sl_f2b.raw", 297);
    loadAnimation("host0:anim/data/fem/sl_f0f.raw", 308);
    loadAnimation("host0:anim/data/fem/sl_f1f.raw", 319);
    loadAnimation("host0:anim/data/fem/sl_f2f.raw", 330);
    loadAnimation("host0:anim/data/fem/spb_f0.raw", 223);
    loadAnimation("host0:anim/data/fem/spb_f1.raw", 234);
    loadAnimation("host0:anim/data/fem/spb_f1a.raw", 245);
    loadAnimation("host0:anim/data/fem/spb_f2.raw", 267);
    loadAnimation("host0:anim/data/fem/spb_f2a.raw", 256);
    loadAnimation("host0:anim/data/fem/spb_f1b.raw", 278);
    loadAnimation("host0:anim/data/fem/spb_f2b.raw", 289);
    loadAnimation("host0:anim/data/fem/spb_f0f.raw", 300);
    loadAnimation("host0:anim/data/fem/spb_f1f.raw", 311);
    loadAnimation("host0:anim/data/fem/spb_f2f.raw", 322);
    loadAnimation("host0:anim/data/fem/cspb_f0.raw", 333);
    loadAnimation("host0:anim/data/fem/cspb_f1.raw", 344);
    loadAnimation("host0:anim/data/fem/cspb_f1a.raw", 355);
    loadAnimation("host0:anim/data/fem/cspb_f2.raw", 377);
    loadAnimation("host0:anim/data/fem/cspb_f2a.raw", 366);
    loadAnimation("host0:anim/data/fem/cspb_f1b.raw", 388);
    loadAnimation("host0:anim/data/fem/cspb_f2b.raw", 399);
    loadAnimation("host0:anim/data/fem/cspb_f0f.raw", 410);
    loadAnimation("host0:anim/data/fem/cspb_f1f.raw", 421);
    loadAnimation("host0:anim/data/fem/cspb_f2f.raw", 432);
    loadAnimation("host0:anim/data/fem/cff_f0.raw", 334);
    loadAnimation("host0:anim/data/fem/cff_f1.raw", 345);
    loadAnimation("host0:anim/data/fem/cff_f1a.raw", 356);
    loadAnimation("host0:anim/data/fem/cff_f2.raw", 378);
    loadAnimation("host0:anim/data/fem/cff_f2a.raw", 367);
    loadAnimation("host0:anim/data/fem/cff_f1b.raw", 389);
    loadAnimation("host0:anim/data/fem/cff_f2b.raw", 400);
    loadAnimation("host0:anim/data/fem/cff_f0f.raw", 411);
    loadAnimation("host0:anim/data/fem/cff_f1f.raw", 422);
    loadAnimation("host0:anim/data/fem/cff_f2f.raw", 433);
    loadAnimation("host0:anim/data/fem/cfb_f0.raw", 335);
    loadAnimation("host0:anim/data/fem/cfb_f1.raw", 346);
    loadAnimation("host0:anim/data/fem/cfb_f1a.raw", 357);
    loadAnimation("host0:anim/data/fem/cfb_f2.raw", 379);
    loadAnimation("host0:anim/data/fem/cfb_f2a.raw", 368);
    loadAnimation("host0:anim/data/fem/cfb_f1b.raw", 390);
    loadAnimation("host0:anim/data/fem/cfb_f2b.raw", 401);
    loadAnimation("host0:anim/data/fem/cfb_f0f.raw", 412);
    loadAnimation("host0:anim/data/fem/cfb_f1f.raw", 423);
    loadAnimation("host0:anim/data/fem/cfb_f2f.raw", 434);
    loadAnimation("host0:anim/data/fem/cfl_f0.raw", 338);
    loadAnimation("host0:anim/data/fem/cfl_f1.raw", 349);
    loadAnimation("host0:anim/data/fem/cfl_f1a.raw", 360);
    loadAnimation("host0:anim/data/fem/cfl_f2.raw", 382);
    loadAnimation("host0:anim/data/fem/cfl_f2a.raw", 371);
    loadAnimation("host0:anim/data/fem/cfl_f1b.raw", 393);
    loadAnimation("host0:anim/data/fem/cfl_f2b.raw", 404);
    loadAnimation("host0:anim/data/fem/cfl_f0f.raw", 415);
    loadAnimation("host0:anim/data/fem/cfl_f1f.raw", 426);
    loadAnimation("host0:anim/data/fem/cfl_f2f.raw", 437);
    loadAnimation("host0:anim/data/fem/cfr_f0.raw", 339);
    loadAnimation("host0:anim/data/fem/cfr_f1.raw", 350);
    loadAnimation("host0:anim/data/fem/cfr_f1a.raw", 361);
    loadAnimation("host0:anim/data/fem/cfr_f2.raw", 383);
    loadAnimation("host0:anim/data/fem/cfr_f2a.raw", 372);
    loadAnimation("host0:anim/data/fem/cfr_f1b.raw", 394);
    loadAnimation("host0:anim/data/fem/cfr_f2b.raw", 405);
    loadAnimation("host0:anim/data/fem/cfr_f0f.raw", 416);
    loadAnimation("host0:anim/data/fem/cfr_f1f.raw", 427);
    loadAnimation("host0:anim/data/fem/cfr_f2f.raw", 438);
    loadAnimation("host0:anim/data/fem/cf_f0.raw", 340);
    loadAnimation("host0:anim/data/fem/cf_f1.raw", 351);
    loadAnimation("host0:anim/data/fem/cf_f1a.raw", 362);
    loadAnimation("host0:anim/data/fem/cf_f2.raw", 384);
    loadAnimation("host0:anim/data/fem/cf_f2a.raw", 373);
    loadAnimation("host0:anim/data/fem/cf_f1b.raw", 395);
    loadAnimation("host0:anim/data/fem/cf_f2b.raw", 406);
    loadAnimation("host0:anim/data/fem/cf_f0f.raw", 417);
    loadAnimation("host0:anim/data/fem/cf_f1f.raw", 428);
    loadAnimation("host0:anim/data/fem/cf_f2f.raw", 439);
    loadAnimation("host0:anim/data/fem/cb_f0.raw", 341);
    loadAnimation("host0:anim/data/fem/cb_f1.raw", 352);
    loadAnimation("host0:anim/data/fem/cb_f1a.raw", 363);
    loadAnimation("host0:anim/data/fem/cb_f2.raw", 385);
    loadAnimation("host0:anim/data/fem/cb_f2a.raw", 374);
    loadAnimation("host0:anim/data/fem/cb_f1b.raw", 396);
    loadAnimation("host0:anim/data/fem/cb_f2b.raw", 407);
    loadAnimation("host0:anim/data/fem/cb_f0f.raw", 418);
    loadAnimation("host0:anim/data/fem/cb_f1f.raw", 429);
    loadAnimation("host0:anim/data/fem/cb_f2f.raw", 440);
    loadAnimation("host0:anim/data/fem/cl_f0.raw", 336);
    loadAnimation("host0:anim/data/fem/cl_f1.raw", 347);
    loadAnimation("host0:anim/data/fem/cl_f1a.raw", 358);
    loadAnimation("host0:anim/data/fem/cl_f2.raw", 380);
    loadAnimation("host0:anim/data/fem/cl_f2a.raw", 369);
    loadAnimation("host0:anim/data/fem/cl_f1b.raw", 391);
    loadAnimation("host0:anim/data/fem/cl_f2b.raw", 402);
    loadAnimation("host0:anim/data/fem/cl_f0f.raw", 413);
    loadAnimation("host0:anim/data/fem/cl_f1f.raw", 424);
    loadAnimation("host0:anim/data/fem/cl_f2f.raw", 435);
    loadAnimation("host0:anim/data/fem/tl_f0.raw", 232);
    loadAnimation("host0:anim/data/fem/tl_f1.raw", 243);
    loadAnimation("host0:anim/data/fem/tl_f1a.raw", 254);
    loadAnimation("host0:anim/data/fem/tl_f2.raw", 276);
    loadAnimation("host0:anim/data/fem/tl_f2a.raw", 265);
    loadAnimation("host0:anim/data/fem/tl_f1b.raw", 287);
    loadAnimation("host0:anim/data/fem/tl_f2b.raw", 298);
    loadAnimation("host0:anim/data/fem/tl_f0f.raw", 309);
    loadAnimation("host0:anim/data/fem/tl_f1f.raw", 320);
    loadAnimation("host0:anim/data/fem/tl_f2f.raw", 331);
    loadAnimation("host0:anim/data/fem/ctl_f0.raw", 342);
    loadAnimation("host0:anim/data/fem/ctl_f1.raw", 353);
    loadAnimation("host0:anim/data/fem/ctl_f1a.raw", 364);
    loadAnimation("host0:anim/data/fem/ctl_f2.raw", 386);
    loadAnimation("host0:anim/data/fem/ctl_f2a.raw", 375);
    loadAnimation("host0:anim/data/fem/ctl_f1b.raw", 397);
    loadAnimation("host0:anim/data/fem/ctl_f2b.raw", 408);
    loadAnimation("host0:anim/data/fem/ctl_f0f.raw", 419);
    loadAnimation("host0:anim/data/fem/ctl_f1f.raw", 430);
    loadAnimation("host0:anim/data/fem/ctl_f2f.raw", 441);
    loadAnimation("host0:anim/data/fem/tr_f0.raw", 233);
    loadAnimation("host0:anim/data/fem/tr_f1.raw", 244);
    loadAnimation("host0:anim/data/fem/tr_f1a.raw", 255);
    loadAnimation("host0:anim/data/fem/tr_f2.raw", 277);
    loadAnimation("host0:anim/data/fem/tr_f2a.raw", 266);
    loadAnimation("host0:anim/data/fem/tr_f1b.raw", 288);
    loadAnimation("host0:anim/data/fem/tr_f2b.raw", 299);
    loadAnimation("host0:anim/data/fem/tr_f0f.raw", 310);
    loadAnimation("host0:anim/data/fem/tr_f1f.raw", 321);
    loadAnimation("host0:anim/data/fem/tr_f2f.raw", 332);
    loadAnimation("host0:anim/data/fem/ctr_f0.raw", 343);
    loadAnimation("host0:anim/data/fem/ctr_f1.raw", 354);
    loadAnimation("host0:anim/data/fem/ctr_f1a.raw", 365);
    loadAnimation("host0:anim/data/fem/ctr_f2.raw", 387);
    loadAnimation("host0:anim/data/fem/ctr_f2a.raw", 376);
    loadAnimation("host0:anim/data/fem/ctr_f1b.raw", 398);
    loadAnimation("host0:anim/data/fem/ctr_f2b.raw", 409);
    loadAnimation("host0:anim/data/fem/ctr_f0f.raw", 420);
    loadAnimation("host0:anim/data/fem/ctr_f1f.raw", 431);
    loadAnimation("host0:anim/data/fem/ctr_f2f.raw", 442);
    loadAnimation("host0:anim/data/zombies/z_gu1_z0.raw", 524);
    loadAnimation("host0:anim/data/zombies/z_gu2_z0.raw", 525);
    loadAnimation("host0:anim/data/zombies/z_w2_z0.raw", 513);
    loadAnimation("host0:anim/data/zombies/z_w3_z0.raw", 514);
    loadAnimation("host0:anim/data/zombies/z_w4_z0.raw", 515);
    loadAnimation("host0:anim/data/zombies/z_sgw_z0.raw", 516);
    loadAnimation("host0:anim/data/zombies/z_sgw2_z0.raw", 517);
    loadAnimation("host0:anim/data/zombies/z_sp_z0.raw", 518);
    loadAnimation("host0:anim/data/zombies/z_sgsp_z0.raw", 519);
    loadAnimation("host0:anim/data/zombies/z_tl_z0.raw", 520);
    loadAnimation("host0:anim/data/zombies/z_tr_z0.raw", 521);
    loadAnimation("host0:anim/data/zombies/z_sgtl_z0.raw", 522);
    loadAnimation("host0:anim/data/zombies/z_sgtr_z0.raw", 523);
    loadAnimation("host0:anim/data/zombies/z_s1_z0.raw", 526);
    loadAnimation("host0:anim/data/zombies/z_s2_z0.raw", 527);
    loadAnimation("host0:anim/data/zombies/z_s3_z0.raw", 528);
    loadAnimation("host0:anim/data/zombies/z_s4_z0.raw", 529);
    setAnimProp(524, 66);
    setAnimProp(525, 66);
    setAnimProp(513, 67);
    setAnimProp(514, 67);
    setAnimProp(515, 67);
    setAnimProp(516, 67);
    setAnimProp(517, 67);
    setAnimProp(518, 67);
    setAnimProp(519, 67);
    setAnimProp(520, 2);
    setAnimProp(521, 2);
    setAnimProp(522, 2);
    setAnimProp(523, 2);
    setAnimProp(526, 66);
    setAnimProp(527, 66);
    setAnimProp(528, 66);
    setAnimProp(529, 66);
    for (i = 3; i < 223; i++) {
        int group = (i - 3) / 11;
        if (group == 2 || group == 4 || group == 8 || group == 9 ||
            group == 12 || group == 14 || group == 18 || group == 19)
            setAnimProp(i, 67);
        else if (group == 5 || group == 6 || group == 15 || group == 16)
            setAnimProp(i, 195);
        else
            setAnimProp(i, 3);
    }
    for (i = 223; i < 443; i++) {
        int group = (i - 223) / 11;
        if (group == 2 || group == 4 || group == 8 || group == 9 ||
            group == 12 || group == 14 || group == 18 || group == 19)
            setAnimProp(i, 67);
        else if (group == 5 || group == 6 || group == 15 || group == 16)
            setAnimProp(i, 195);
        else
            setAnimProp(i, 3);
    }
    setAnimProp(12, 2);
    setAnimProp(23, 2);
    setAnimProp(34, 66);
    setAnimProp(56, 66);
    setAnimProp(45, 2);
    setAnimProp(67, 66);
    setAnimProp(78, 66);
    setAnimProp(89, 2);
    setAnimProp(100, 66);
    setAnimProp(111, 66);
    setAnimProp(13, 2);
    setAnimProp(24, 2);
    setAnimProp(35, 66);
    setAnimProp(57, 66);
    setAnimProp(46, 2);
    setAnimProp(68, 66);
    setAnimProp(79, 66);
    setAnimProp(90, 2);
    setAnimProp(101, 66);
    setAnimProp(112, 66);
    setAnimProp(122, 2);
    setAnimProp(133, 2);
    setAnimProp(144, 66);
    setAnimProp(166, 66);
    setAnimProp(155, 2);
    setAnimProp(177, 66);
    setAnimProp(188, 66);
    setAnimProp(199, 2);
    setAnimProp(210, 66);
    setAnimProp(221, 66);
    setAnimProp(123, 2);
    setAnimProp(134, 2);
    setAnimProp(145, 66);
    setAnimProp(167, 66);
    setAnimProp(156, 2);
    setAnimProp(178, 66);
    setAnimProp(189, 66);
    setAnimProp(200, 2);
    setAnimProp(211, 66);
    setAnimProp(222, 66);
    setAnimProp(232, 2);
    setAnimProp(243, 2);
    setAnimProp(254, 66);
    setAnimProp(276, 66);
    setAnimProp(265, 2);
    setAnimProp(287, 66);
    setAnimProp(298, 66);
    setAnimProp(309, 2);
    setAnimProp(320, 66);
    setAnimProp(331, 66);
    setAnimProp(233, 2);
    setAnimProp(244, 2);
    setAnimProp(255, 66);
    setAnimProp(277, 66);
    setAnimProp(266, 2);
    setAnimProp(288, 66);
    setAnimProp(299, 66);
    setAnimProp(310, 2);
    setAnimProp(321, 66);
    setAnimProp(332, 66);
    setAnimProp(342, 2);
    setAnimProp(353, 2);
    setAnimProp(364, 66);
    setAnimProp(386, 66);
    setAnimProp(375, 2);
    setAnimProp(397, 66);
    setAnimProp(408, 66);
    setAnimProp(419, 2);
    setAnimProp(430, 66);
    setAnimProp(441, 66);
    setAnimProp(343, 2);
    setAnimProp(354, 2);
    setAnimProp(365, 66);
    setAnimProp(387, 66);
    setAnimProp(376, 2);
    setAnimProp(398, 66);
    setAnimProp(409, 66);
    setAnimProp(420, 2);
    setAnimProp(431, 66);
    setAnimProp(442, 66);
    loadAnimation("host0:anim/data/deaths/back_head2_m0.raw", 566);
    loadAnimation("host0:anim/data/deaths/backshot_m0.raw", 567);
    loadAnimation("host0:anim/data/deaths/blindshooting_m0.raw", 568);
    loadAnimation("host0:anim/data/deaths/gutwrithe_f0_m0.raw", 569);
    loadAnimation("host0:anim/data/deaths/db1_m0.raw", 570);
    loadAnimation("host0:anim/data/deaths/db2_m0.raw", 571);
    loadAnimation("host0:anim/data/deaths/de1_m0.raw", 572);
    loadAnimation("host0:anim/data/deaths/de2_m0.raw", 573);
    loadAnimation("host0:anim/data/deaths/de3_m0.raw", 574);
    loadAnimation("host0:anim/data/deaths/de4_m0.raw", 575);
    loadAnimation("host0:anim/data/deaths/dh1_m0.raw", 576);
    loadAnimation("host0:anim/data/deaths/dh2_m0.raw", 577);
    loadAnimation("host0:anim/data/deaths/dh3_m0.raw", 578);
    loadAnimation("host0:anim/data/deaths/dh4_m0.raw", 579);
    loadAnimation("host0:anim/data/deaths/dr1_m0.raw", 580);
    loadAnimation("host0:anim/data/deaths/ds1_m0.raw", 581);
    loadAnimation("host0:anim/data/deaths/leftarm_m0.raw", 582);
    loadAnimation("host0:anim/data/deaths/leftleg_m0.raw", 583);
    loadAnimation("host0:anim/data/deaths/rightarm_m0.raw", 584);
    loadAnimation("host0:anim/data/deaths/rightleg_m0.raw", 585);
    loadAnimation("host0:anim/data/fem/backhead2_f0.raw", 587);
    loadAnimation("host0:anim/data/fem/backshot_f0.raw", 588);
    loadAnimation("host0:anim/data/fem/blindshooting_f0.raw", 589);
    loadAnimation("host0:anim/data/fem/gutwrithe_f0.raw", 590);
    loadAnimation("host0:anim/data/fem/sholdershot_f0.raw", 591);
    loadAnimation("host0:anim/data/fem/ouch_f0.raw", 592);
    loadAnimation("host0:anim/data/fem/shootingdeath_f0.raw", 593);
    loadAnimation("host0:anim/data/fem/blownup1_f0.raw", 594);
    loadAnimation("host0:anim/data/fem/blownup2_f0.raw", 595);
    loadAnimation("host0:anim/data/fem/rockettoum_f0.raw", 596);
    loadAnimation("host0:anim/data/fem/rockettogroin_f0.raw", 597);
    loadAnimation("host0:anim/data/fem/neckshot_f0.raw", 598);
    loadAnimation("host0:anim/data/fem/sh_f0.raw", 599);
    loadAnimation("host0:anim/data/fem/sitdown_f0.raw", 600);
    loadAnimation("host0:anim/data/fem/deathrun_f0.raw", 601);
    loadAnimation("host0:anim/data/fem/shotshoulder_f0.raw", 602);
    loadAnimation("host0:anim/data/fem/leftarm_f0.raw", 603);
    loadAnimation("host0:anim/data/fem/leftleg_f0.raw", 604);
    loadAnimation("host0:anim/data/fem/rightarm_f0.raw", 605);
    loadAnimation("host0:anim/data/fem/rightleg_f0.raw", 606);
    loadAnimation("host0:anim/data/jl_m0.raw", 608);
    loadAnimation("host0:anim/data/jl_m1a.raw", 609);
    loadAnimation("host0:anim/data/jl_m1f.raw", 610);
    loadAnimation("host0:anim/data/rlr_m0.raw", 443);
    loadAnimation("host0:anim/data/sw_m0.raw", 460);
    loadAnimation("host0:anim/data/sw_m1.raw", 461);
    loadAnimation("host0:anim/data/sw_m1a.raw", 462);
    loadAnimation("host0:anim/data/sw_m1f.raw", 463);
    loadAnimation("host0:anim/data/sw_m2.raw", 464);
    loadAnimation("host0:anim/data/rw_m0.raw", 444);
    loadAnimation("host0:anim/data/rw_m1.raw", 445);
    loadAnimation("host0:anim/data/rw_m1a.raw", 446);
    loadAnimation("host0:anim/data/roll1_m0.raw", 447);
    loadAnimation("host0:anim/data/roll2_m0.raw", 448);
    loadAnimation("host0:anim/data/pistolholup_m0.raw", 473);
    loadAnimation("host0:anim/data/pistolholup_sp_m0.raw", 474);
    loadAnimation("host0:anim/data/hts_m0.raw", 470);
    loadAnimation("host0:anim/data/restani4_m0.raw", 450);
    loadAnimation("host0:anim/data/restani5_m0.raw", 451);
    loadAnimation("host0:anim/data/patrol_m0.raw", 452);
    loadAnimation("host0:anim/data/patrol_m1.raw", 453);
    loadAnimation("host0:anim/data/patrol_m2.raw", 454);
    loadAnimation("host0:anim/data/sa_m0.raw", 449);
    loadAnimation("host0:anim/data/wal_m1.raw", 455);
    loadAnimation("host0:anim/data/walr_m1.raw", 456);
    loadAnimation("host0:anim/data/war_m1.raw", 457);
    loadAnimation("host0:anim/data/warr_m1.raw", 458);
    loadAnimation("host0:anim/data/borgslash1_m0.raw", 479);
    loadAnimation("host0:anim/data/borgslash2_m0.raw", 480);
    loadAnimation("host0:anim/data/grenadethrow_m0.raw", 459);
    loadAnimation("host0:anim/data/fixedgun_rotateleft_m0.raw", 466);
    loadAnimation("host0:anim/data/fixedgun_rotateright_m0.raw", 467);
    loadAnimation("host0:anim/data/fixedgun_standpose_m0.raw", 468);
    loadAnimation("host0:anim/data/pillaralien_change_m0.raw", 475);
    loadAnimation("host0:anim/data/pillaralien_standpose_m0.raw", 476);
    loadAnimation("host0:anim/data/splatback_m0.raw", 471);
    loadAnimation("host0:anim/data/splatfront_m0.raw", 472);
    loadAnimation("host0:anim/data/swipe_m0.raw", 465);
    loadAnimation("host0:anim/data/fall_m0.raw", 469);
    loadAnimation("host0:anim/data/crateshoot_1handgun.raw", 477);
    loadAnimation("host0:anim/data/crateshoot_2handgun_m0.raw", 478);
    setAnimProp(566, 34);
    setAnimProp(567, 34);
    setAnimProp(568, 98);
    setAnimProp(569, 34);
    setAnimProp(570, 34);
    setAnimProp(571, 34);
    setAnimProp(572, 98);
    setAnimProp(573, 34);
    setAnimProp(574, 34);
    setAnimProp(575, 34);
    setAnimProp(576, 34);
    setAnimProp(577, 34);
    setAnimProp(578, 34);
    setAnimProp(579, 34);
    setAnimProp(580, 34);
    setAnimProp(581, 34);
    setAnimProp(582, 34);
    setAnimProp(583, 34);
    setAnimProp(584, 34);
    setAnimProp(585, 34);
    setAnimProp(587, 34);
    setAnimProp(588, 34);
    setAnimProp(589, 98);
    setAnimProp(590, 34);
    setAnimProp(591, 34);
    setAnimProp(592, 34);
    setAnimProp(593, 98);
    setAnimProp(594, 34);
    setAnimProp(595, 34);
    setAnimProp(596, 34);
    setAnimProp(597, 34);
    setAnimProp(598, 34);
    setAnimProp(599, 34);
    setAnimProp(600, 34);
    setAnimProp(601, 34);
    setAnimProp(602, 34);
    setAnimProp(603, 34);
    setAnimProp(604, 34);
    setAnimProp(605, 34);
    setAnimProp(606, 34);
    setAnimProp(608, 30);
    setAnimProp(609, 94);
    setAnimProp(610, 94);
    setAnimProp(443, 2);
    setAnimProp(460, 7);
    setAnimProp(461, 7);
    setAnimProp(462, 71);
    setAnimProp(463, 71);
    setAnimProp(464, 71);
    setAnimProp(444, 7);
    setAnimProp(445, 7);
    setAnimProp(446, 71);
    setAnimProp(447, 94);
    setAnimProp(448, 94);
    setAnimProp(473, 66);
    setAnimProp(474, 67);
    setAnimProp(470, 2);
    setAnimProp(450, 2);
    setAnimProp(451, 2);
    setAnimProp(452, 3);
    setAnimProp(453, 3);
    setAnimProp(454, 3);
    setAnimProp(449, 67);
    setAnimProp(455, 66);
    setAnimProp(456, 2);
    setAnimProp(457, 66);
    setAnimProp(458, 2);
    setAnimProp(479, 6);
    setAnimProp(480, 6);
    setAnimProp(459, 14);
    setAnimProp(469, 6);
    setAnimProp(466, 6);
    setAnimProp(467, 6);
    setAnimProp(468, 6);
    setAnimProp(475, 6);
    setAnimProp(476, 6);
    setAnimProp(471, 38);
    setAnimProp(472, 38);
    setAnimProp(465, 6);
    setAnimProp(477, 70);
    setAnimProp(478, 70);
    loadAnimation("host0:anim/data/fem/grenadethrow_f0.raw", 497);
    loadAnimation("host0:anim/data/fem/idle3_f0.raw", 488);
    loadAnimation("host0:anim/data/fem/idle4_f0.raw", 489);
    loadAnimation("host0:anim/data/fem/jumpleft_0_f0.raw", 611);
    loadAnimation("host0:anim/data/fem/jumpleft_flag_f1f.raw", 613);
    loadAnimation("host0:anim/data/fem/jumpleft_gun_f0.raw", 612);
    loadAnimation("host0:anim/data/fem/patrol_0_f0.raw", 490);
    loadAnimation("host0:anim/data/fem/patrol_2hndgun2_f0.raw", 492);
    loadAnimation("host0:anim/data/fem/patrol_2hndgun_f0.raw", 491);
    loadAnimation("host0:anim/data/fem/roll2handedgun_f0.raw", 485);
    loadAnimation("host0:anim/data/fem/rollpistol_f0.raw", 486);
    loadAnimation("host0:anim/data/fem/runlookrun_f0.raw", 481);
    loadAnimation("host0:anim/data/fem/sprayfire_f0.raw", 487);
    loadAnimation("host0:anim/data/fem/wallambush1_f0.raw", 493);
    loadAnimation("host0:anim/data/fem/wallambush2_f0.raw", 494);
    loadAnimation("host0:anim/data/fem/war_f0.raw", 495);
    loadAnimation("host0:anim/data/fem/warr_f0.raw", 496);
    loadAnimation("host0:anim/data/fem/wincingrun_0_f0.raw", 482);
    loadAnimation("host0:anim/data/fem/wincingrun_1handgunthink_f0.raw", 484);
    loadAnimation("host0:anim/data/fem/wincingrun_gun_f0.raw", 483);
    loadAnimation("host0:anim/data/fem/standingwince0_f0.raw", 498);
    loadAnimation("host0:anim/data/fem/standingwince2hndgun_f0.raw", 501);
    loadAnimation("host0:anim/data/fem/standingwincebag_f0.raw", 500);
    loadAnimation("host0:anim/data/fem/standingwinceshooting_f0.raw", 499);
    loadAnimation("host0:anim/data/fem/standingwince1_f1.raw", 502);
    loadAnimation("host0:anim/data/fem/swipe_f0.raw", 503);
    loadAnimation("host0:anim/data/fem/fixedgunrotateleft_f0.raw", 504);
    loadAnimation("host0:anim/data/fem/fixedgunrotateright_f0.raw", 505);
    loadAnimation("host0:anim/data/fem/fixedgun_standpose_f0.raw", 506);
    loadAnimation("host0:anim/data/fem/fall_f0.raw", 507);
    loadAnimation("host0:anim/data/fem/hts_f0.raw", 508);
    loadAnimation("host0:anim/data/fem/splatback_f0.raw", 509);
    loadAnimation("host0:anim/data/fem/splatfront_f0.raw", 510);
    loadAnimation("host0:anim/data/fem/pistolholdup_f0.raw", 511);
    loadAnimation("host0:anim/data/fem/pistolholdup_standpose_f0.raw", 512);
    setAnimProp(611, 30);
    setAnimProp(612, 94);
    setAnimProp(613, 94);
    setAnimProp(481, 2);
    setAnimProp(498, 7);
    setAnimProp(502, 7);
    setAnimProp(499, 71);
    setAnimProp(500, 71);
    setAnimProp(501, 71);
    setAnimProp(482, 7);
    setAnimProp(483, 7);
    setAnimProp(484, 71);
    setAnimProp(485, 94);
    setAnimProp(486, 94);
    setAnimProp(511, 66);
    setAnimProp(512, 66);
    setAnimProp(488, 2);
    setAnimProp(489, 2);
    setAnimProp(490, 3);
    setAnimProp(491, 3);
    setAnimProp(492, 3);
    setAnimProp(487, 67);
    setAnimProp(493, 66);
    setAnimProp(494, 2);
    setAnimProp(495, 66);
    setAnimProp(496, 2);
    setAnimProp(497, 14);
    setAnimProp(503, 6);
    setAnimProp(507, 6);
    setAnimProp(508, 2);
    setAnimProp(509, 38);
    setAnimProp(510, 38);
    setAnimProp(504, 6);
    setAnimProp(505, 6);
    setAnimProp(506, 6);
    loadAnimation("host0:anim/data/timesplitters/rf_b0.raw", 530);
    loadAnimation("host0:anim/data/timesplitters/rf_b1.raw", 531);
    loadAnimation("host0:anim/data/timesplitters/rf_b2.raw", 532);
    loadAnimation("host0:anim/data/timesplitters/rlf_b0.raw", 533);
    loadAnimation("host0:anim/data/timesplitters/rbf_b0.raw", 534);
    loadAnimation("host0:anim/data/timesplitters/sb_b0.raw", 535);
    loadAnimation("host0:anim/data/timesplitters/sb_b1.raw", 536);
    loadAnimation("host0:anim/data/timesplitters/sb_b2.raw", 537);
    loadAnimation("host0:anim/data/timesplitters/sf_b0.raw", 538);
    loadAnimation("host0:anim/data/timesplitters/sf_b1.raw", 539);
    loadAnimation("host0:anim/data/timesplitters/sf_b2.raw", 540);
    loadAnimation("host0:anim/data/timesplitters/sl_b0.raw", 541);
    loadAnimation("host0:anim/data/timesplitters/sl_b1.raw", 542);
    loadAnimation("host0:anim/data/timesplitters/sl_b2.raw", 543);
    loadAnimation("host0:anim/data/timesplitters/sr_b0.raw", 544);
    loadAnimation("host0:anim/data/timesplitters/sr_b1.raw", 545);
    loadAnimation("host0:anim/data/timesplitters/sr_b2.raw", 546);
    loadAnimation("host0:anim/data/timesplitters/sfsr_b0.raw", 547);
    loadAnimation("host0:anim/data/timesplitters/sfsl_b0.raw", 548);
    loadAnimation("host0:anim/data/timesplitters/cts_b0.raw", 549);
    loadAnimation("host0:anim/data/timesplitters/csp_b0.raw", 550);
    loadAnimation("host0:anim/data/timesplitters/ls_b0.raw", 551);
    loadAnimation("host0:anim/data/timesplitters/rs_b0.raw", 552);
    loadAnimation("host0:anim/data/timesplitters/scream1_b0.raw", 553);
    loadAnimation("host0:anim/data/timesplitters/scream2_b0.raw", 554);
    loadAnimation("host0:anim/data/timesplitters/shoot_b0.raw", 555);
    loadAnimation("host0:anim/data/timesplitters/sp_b0.raw", 556);
    loadAnimation("host0:anim/data/timesplitters/sp_b1.raw", 557);
    loadAnimation("host0:anim/data/timesplitters/sp_b2.raw", 558);
    loadAnimation("host0:anim/data/timesplitters/stc_b0.raw", 559);
    loadAnimation("host0:anim/data/timesplitters/tl_b0.raw", 560);
    loadAnimation("host0:anim/data/timesplitters/tr_b0.raw", 561);
    loadAnimation("host0:anim/data/timesplitters/sroar_b0.raw", 564);
    setAnimProp(530, 3);
    setAnimProp(531, 3);
    setAnimProp(532, 3);
    setAnimProp(533, 3);
    setAnimProp(534, 3);
    setAnimProp(535, 3);
    setAnimProp(536, 3);
    setAnimProp(537, 3);
    setAnimProp(538, 3);
    setAnimProp(539, 3);
    setAnimProp(540, 3);
    setAnimProp(541, 3);
    setAnimProp(542, 3);
    setAnimProp(543, 3);
    setAnimProp(544, 3);
    setAnimProp(545, 3);
    setAnimProp(546, 3);
    setAnimProp(547, 3);
    setAnimProp(548, 3);
    setAnimProp(549, 2);
    setAnimProp(550, 3);
    setAnimProp(551, 3);
    setAnimProp(552, 3);
    setAnimProp(553, 3);
    setAnimProp(554, 3);
    setAnimProp(555, 10);
    setAnimProp(556, 3);
    setAnimProp(557, 3);
    setAnimProp(558, 3);
    setAnimProp(559, 2);
    setAnimProp(560, 14);
    setAnimProp(561, 14);
    setAnimProp(564, 3);
    animRestart();
}
void extractAnimData(void *object, AnimEntry *animation, int firstFrame,
                     int lastFrame, float *output, float fraction);

/**
 * Walks the animation table and samples every animation as a check. Skips a few unused slots.
 *
 * @param object Animation model sampled against.
 */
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
