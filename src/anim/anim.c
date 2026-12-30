/* TimeSplitters (USA) v2.00, anim/anim.c. */
#include "../../include/chr_layout.h"
#include "../../include/chr.h"
#include "../../include/lv.h"
#include "../../include/timer.h"


#include "../../include/anim_layout.h"
#include "../../include/anim.h"
#include "../../include/anim_globals.h"
#include "../../include/anim_calls.h"


void *memAlloc(int size, int align);
void animSetModelview(void *mtx, int mode);
void sceVu0UnitMatrix(float *m);

/** Loaded skeletons; animMake fills slot 0 (male) and 1 (female), slot 2 stays empty. */
Skeleton skeletons[3] = {{0}};

/** Animation table filled by loadAnimation, indexed by animation slot. */
AnimEntry *pAnimations[715] = {0};

/** Fourth header word (the right foot tag) of the animation in each table slot, saved by loadAnimation. */
int animRightTag[715] = {0};

#ifdef VERSION_EU
#define FRAME_RATE 50.0f
/** Seconds a turn on the spot takes. */
#define TURN_TIME 0.6f
/** Seconds a zombie takes for the same turn. */
#define ZOMBIE_TURN_TIME 1.22f
#else
#define FRAME_RATE 60.0f
/** Seconds a turn on the spot takes. */
#define TURN_TIME 0.5f
/** Seconds a zombie takes for the same turn. */
#define ZOMBIE_TURN_TIME 1.0166667f
#endif

/** Depth of the modelview stack top inside animMTX. */
int animMTX_stackpos = 0;

/** 1 after a multiply without push, whose result sits one above the stack top; else 0. */
int animMTX_offset = 0;

/** Matrix array bound by animSetMatrixArray and read by animLoadMatrix. */
void *animMTXarray __attribute__((nocommon, section(".sbss")));

/** Modelview matrix stack. */
float animMTX[50][16] __attribute__((nocommon, section(".bss")));

void calMatrices(AnimUpdateOb *ob);

/**
 * Refreshes the part matrices of a prop model for one frame.
 *
 * @behavior Does nothing when the model is null, the current player's matrix pointer (word 441) is
 * null or the model has no parts. A type 8 prop whose chr kind is not 3, and a type 16 or 4096 prop
 * with an id below 80, goes to calMatrices if it has a matrix array. Any other model keeps its
 * matrices when its animation slot is 1, else every part matrix is set to identity.
 * @param ob Model instance with its matrix array and owning prop; ob->prop MUST be valid when the
 * model has parts.
 * @hazard A special prop with a null matrix array falls through to the identity loop, which writes
 * through that null pointer unless the slot is 1.
 */
void animUpdate(AnimUpdateOb *ob) {
    Prop *p;
    int type;
    int i;
    if (ob->model == 0 || currentplayer[441] == 0 || ob->model->numMatrices == 0) {
        return;
    }
    p = ob->prop;
    type = p->type;
    if ((type == 8 && ((EnemyChr *)p->door)->mode != 3) || (type == 16 && p->id < 80) ||
        (type == 4096 && p->id < 80)) {
        if (ob->u.mtx != 0) {
            calMatrices(ob);
            return;
        }
    }
    if (ob->a.anim == 1) {
        return;
    }
    for (i = 0; i < ob->model->numMatrices; i++) {
        sceVu0UnitMatrix(ob->u.mtx[i]);
    }
}


/**
 * The head of a loaded animation as the sampling and keyframe code reads it.
 *
 * @behavior Overlays an entry of pAnimations after loadAnimation has turned its offsets into
 * pointers. Read-only here.
 */
typedef struct {
    /** Length of the animation in 60ths of a second. Not read through this type. */
    int kind;
    /** Number of keyframes. */
    int frameCount;
    /** Number of tracks sampled per keyframe. */
    union {
        /** Read by calPropMatrices as its track count. */
        int count;
        /** Float view of the same word. Not used in the source. */
        float f;
    } tracks;
    /** Property flags: 1 loops, 2 tracks root motion. */
    int prop;
    /** End time in seconds. */
    float endFrame;
    /** Key times in 60ths of a second, frameCount entries. */
    int *keys;
} AnimKeyEntry;

/**
 * The head of an animation state: which animation plays and how far in it is.
 *
 * @behavior getKeyFrames reads it through the state of a prop.
 */
typedef struct {
    /** Index into pAnimations. */
    int anim;
    /** Current time in seconds. */
    float frame;
} AnimKeyRef;


void extractAnimData(void *, AnimEntry *, int, int, float *, float);
/* EE passes the blend in f12 independently of the three pointers. */
void quaternionSlerp(float *, float *, float, float *);
void quaternionToMatrix(float (*)[4], float *);
void getKeyFrames(int, AnimKeyRef *, float, int *, int *);
void calGlobalMatrices(CalOb *, float (*)[16], int, int);

/**
 * One part matrix of an instance, as sixteen floats or as rows.
 *
 * @behavior calMatrices writes the translation through it.
 */
typedef union {
    /** The elements in memory order; 12 to 14 are the translation. */
    float flat[16];
    /** The same elements by row. */
    float rows[4][4];
} PartMatrix;

float anglediff(float a, float b);
void matrixRotZXY(float m[4][4], float rx, float ry, float rz);
void matrixScaleSet(float m[4][4], float sx, float sy, float sz);
void sceVu0MulMatrix(float *dst, float *m1, float *m2);
void sceVu0CopyMatrix(float *dst, float *src);

/**
 * Poses the part matrices of an animated character or prop for one frame.
 *
 * @behavior Copies the prop's yawMax to its yaw, then advances slot a and, while a blend is
 * pending, slot b. Once the blend time is up it copies b over a, clears blend, weight, fraction and
 * b.anim and sets blendDone. Slerps the keyframe rotations into ob's part matrices, applies the
 * turn-on-the-spot heading, the hit reaction and the part tree, then the fillets, aim pitch, size
 * cheats and root movement. animUpdate is its caller in this unit.
 * @param ob Model instance with its matrix array and owning prop.
 * @bug A non-looping blend target that runs past its end is set to the end time of slot a's
 * animation, not its own.
 * @bug When a looping blend target wraps, its previous root position is moved by the first key minus
 * the first key, so it does not move; slot a uses first minus last.
 * @note Only parts of characters below lvnumplayers, of corpses and of props with a bit of 0xf000000 are all posed. Other
 * props get their first track alone.
 */
void calMatrices(AnimUpdateOb *ob) {
    static float heightoffset_rf = -0.708821f;
    float q[4], q0[4], q1[4], q2[4], q3[4], qa[4], qb[4];
    float a[7], b[7], c[7], d[7], last[7], first[7];
    float rot[4][4], out[4][4], size[4][4];
    float pos[3];
    int keyLo, keyHi, nextLo, nextHi;
    AnimSlot *s, *s2;
    AnimKeyEntry *anim, *anim2;
    EnemyChr *chr;
    float mix, start, stop, scale, end, end2, t, t2, turn, angle, aimPitch, aimYaw;
    int i, n, bone;

    if (ob->prop->type == 4096) {
        scale = ((CorpseData *)ob->prop->door)->scale;
    } else {
        scale = ((EnemyChr *)ob->prop->door)->scale;
    }
    ob->prop->yaw = ob->prop->yawMax;
    s = &ob->a;
    s2 = &ob->b;
    if (ob->blend > 0.0f) {
        ob->weight += updateframesf / FRAME_RATE;
        ob->fraction = ob->weight / ob->blend;
        if (ob->fraction >= 1.0f) {
            ob->blendDone = 1;
            ob->a.anim = ob->b.anim;
            ob->a.frame = ob->b.frame;
            ob->a.side = ob->b.side;
            ob->b.side = -1;
            ob->a.prev[0] = ob->b.prev[0];
            ob->a.prev[1] = ob->b.prev[1];
            ob->a.prev[2] = ob->b.prev[2];
            ob->a.pos[0] = ob->b.pos[0];
            ob->a.pos[1] = ob->b.pos[1];
            ob->a.pos[2] = ob->b.pos[2];
            ob->a.x = ob->b.x;
            ob->a.y = ob->b.y;
            ob->a.z = ob->b.z;
            ob->a.speed = ob->b.speed;
            ob->a.time = ob->b.time;
            ob->blend = 0.0f;
            ob->b.anim = 0;
            ob->a.done = ob->b.done;
            ob->fraction = 0.0f;
            ob->weight = 0.0f;
        }
    }
    anim = (AnimKeyEntry *)pAnimations[s->anim];
    end = anim->endFrame;
    if (end > 0.0f) {
        s->done = 0;
        s->frame += updateframesf * s->speed / FRAME_RATE;
        if (anim->prop & 1) {
            while (s->frame > end) {
                s->frame -= end;
                s->done = 1;
            }
        } else if (s->frame > end) {
            s->frame = end;
            s->done = 1;
        }
        while (s->frame < 0.0f) {
            s->frame += end;
            s->done = 1;
        }
        if (s->done && (anim->prop & 1)) {
            extractAnimData(ob, (AnimEntry *)anim, 0, anim->frameCount - 1, last, scale);
            extractAnimData(ob, (AnimEntry *)anim, 0, 0, first, scale);
            s->prev[0] = first[0] + s->prev[0] - last[0];
            s->prev[1] = first[1] + s->prev[1] - last[1];
            s->prev[2] = first[2] + s->prev[2] - last[2];
        }
    }
    getKeyFrames((int)ob, (AnimKeyRef *)s, end, &keyLo, &keyHi);
    if (ob->blend > 0.0f) {
        anim2 = (AnimKeyEntry *)pAnimations[s2->anim];
        end2 = anim2->endFrame;
        if (end2 > 0.0f) {
            s2->done = 0;
            s2->frame += updateframesf * s2->speed / FRAME_RATE;
            if (anim2->prop & 1) {
                while (s2->frame > end2) {
                    s2->frame -= end2;
                    s2->done = 1;
                }
            } else if (s2->frame > end2) {
                s2->frame = end;
                s2->done = 1;
            }
            while (s2->frame < 0.0f) {
                s2->frame += end2;
                s2->done = 1;
            }
            if (s2->done && (anim2->prop & 1)) {
                extractAnimData(ob, (AnimEntry *)anim2, 0, anim2->frameCount - 1, last, scale);
                extractAnimData(ob, (AnimEntry *)anim2, 0, 0, first, scale);
                s2->prev[0] = first[0] + s2->prev[0] - first[0];
                s2->prev[1] = first[1] + s2->prev[1] - first[1];
                s2->prev[2] = first[2] + s2->prev[2] - first[2];
            }
        }
        getKeyFrames((int)ob, (AnimKeyRef *)s2, end2, &nextLo, &nextHi);
    }
    if (ob->prop->type == 4096) {
        n = anim->tracks.count;
    } else if (((EnemyChr *)ob->prop->door)->chrnum < lvnumplayers || (ob->prop->flags10 & 0xf000000)) {
        n = anim->tracks.count;
    } else {
        n = 1;
    }
    if (ob->blend == 0.0f) {
        if (keyLo != keyHi) {
            start = anim->keys[keyLo] / 60.0f;
            stop = anim->keys[keyHi] / 60.0f;
            t = (s->frame - start) / (stop - start);
        } else {
            t = 0.0f;
        }
        for (i = 0; i < n; i++) {
            int part = ob->bones->matrixToPart[i];
            extractAnimData(ob, (AnimEntry *)anim, i, keyLo, a, scale);
            extractAnimData(ob, (AnimEntry *)anim, i, keyHi, b, scale);
            q0[0] = a[3];
            q0[1] = a[4];
            q0[2] = a[5];
            q0[3] = a[6];
            q1[0] = b[3];
            q1[1] = b[4];
            q1[2] = b[5];
            q1[3] = b[6];
            quaternionSlerp(q0, q1, t, q);
            quaternionToMatrix((float (*)[4])ob->u.mtx[part], q);
            if (i == 0) {
                if (anim->prop & 2) {
                    ob->a.pos[0] = a[0] + (b[0] - a[0]) * t;
                    ob->a.pos[1] = a[1] + (b[1] - a[1]) * t;
                    ob->a.pos[2] = a[2] + (b[2] - a[2]) * t;
                    ((PartMatrix *)ob->u.mtx)[0].flat[12] = 0.0f;
                    ((PartMatrix *)ob->u.mtx)[0].flat[13] = ob->a.pos[1];
                    ((PartMatrix *)ob->u.mtx)[0].flat[14] = 0.0f;
                } else {
                    ((PartMatrix *)ob->u.mtx)[0].flat[12] = 0.0f;
                    ((PartMatrix *)ob->u.mtx)[0].flat[13] = a[1] + (b[1] - a[1]) * t;
                    ((PartMatrix *)ob->u.mtx)[0].flat[14] = 0.0f;
                }
            } else {
                ((PartMatrix *)ob->u.mtx)[part].flat[12] = a[0];
                ((PartMatrix *)ob->u.mtx)[part].flat[13] = a[1];
                ((PartMatrix *)ob->u.mtx)[part].flat[14] = a[2];
            }
        }
    } else {
        mix = 0.0f;
        if (keyLo != keyHi) {
            start = anim->keys[keyLo] / 60.0f;
            stop = anim->keys[keyHi] / 60.0f;
            t = (s->frame - start) / (stop - start);
        } else {
            t = mix;
        }
        /*
         * The same statements as for the first pair of keys, on the same local. The retail code holds the
         * second reset: with one reset alone, combine or local-alloc folds the zero into the else arm, in
         * each of about 800 forms compared (inline helpers, macros and block locals among them).
         */
        mix = 0.0f;
        if (nextLo != nextHi) {
            start = anim2->keys[nextLo] / 60.0f;
            stop = anim2->keys[nextHi] / 60.0f;
            t2 = (s2->frame - start) / (stop - start);
        } else {
            t2 = mix;
        }
        for (i = 0; i < n; i++) {
            int part = ob->bones->matrixToPart[i];
            float x, y, z, x2, y2, z2;
            extractAnimData(ob, (AnimEntry *)anim, i, keyLo, a, scale);
            extractAnimData(ob, (AnimEntry *)anim, i, keyHi, b, scale);
            extractAnimData(ob, (AnimEntry *)anim2, i, nextLo, c, scale);
            extractAnimData(ob, (AnimEntry *)anim2, i, nextHi, d, scale);
            q0[0] = a[3];
            q0[1] = a[4];
            q0[2] = a[5];
            q0[3] = a[6];
            q1[0] = b[3];
            q1[1] = b[4];
            q1[2] = b[5];
            q1[3] = b[6];
            q2[0] = c[3];
            q2[1] = c[4];
            q2[2] = c[5];
            q2[3] = c[6];
            q3[0] = d[3];
            q3[1] = d[4];
            q3[2] = d[5];
            q3[3] = d[6];
            quaternionSlerp(q0, q1, t, qa);
            quaternionSlerp(q2, q3, t2, qb);
            mix = ob->fraction;
            quaternionSlerp(qa, qb, mix, q);
            quaternionToMatrix((float (*)[4])ob->u.mtx[part], q);
            if (i == 0) {
                if (anim->prop & 2) {
                    x = -(a[0] + (b[0] - a[0]) * t);
                    y = a[1] + (b[1] - a[1]) * t;
                    z = a[2] + (b[2] - a[2]) * t;
                    x2 = -(c[0] + (d[0] - c[0]) * t2);
                    y2 = c[1] + (d[1] - c[1]) * t2;
                    z2 = c[2] + (d[2] - c[2]) * t2;
                    ob->a.pos[0] = x;
                    ob->a.pos[1] = y + (y2 - y) * ob->fraction;
                    ob->a.pos[2] = z;
                    ob->b.pos[0] = x2;
                    ob->b.pos[1] = y2;
                    ob->b.pos[2] = z2;
                    ((PartMatrix *)ob->u.mtx)[0].flat[12] = 0.0f;
                    ((PartMatrix *)ob->u.mtx)[0].flat[13] = ob->a.pos[1];
                    ((PartMatrix *)ob->u.mtx)[0].flat[14] = 0.0f;
                } else {
                    y = a[1] + (b[1] - a[1]) * t;
                    y2 = c[1] + (d[1] - c[1]) * t2;
                    ((PartMatrix *)ob->u.mtx)[part].flat[12] = 0.0f;
                    ((PartMatrix *)ob->u.mtx)[part].flat[13] = y + (y2 - y) * ob->fraction;
                    ((PartMatrix *)ob->u.mtx)[part].flat[14] = 0.0f;
                }
            } else {
                x = a[0] + (b[0] - a[0]) * t;
                y = a[1] + (b[1] - a[1]) * t;
                z = a[2] + (b[2] - a[2]) * t;
                ((PartMatrix *)ob->u.mtx)[part].flat[12] = x;
                ((PartMatrix *)ob->u.mtx)[part].flat[13] = y;
                ((PartMatrix *)ob->u.mtx)[part].flat[14] = z;
            }
        }
    }
    if (ob->prop->type == 4096) {
        turn = TURN_TIME;
    } else if (((EnemyChr *)ob->prop->door)->mode == 1) {
        turn = ZOMBIE_TURN_TIME;
    } else {
        turn = TURN_TIME;
    }
    if (ob->a.side == 0 && ob->a.frame <= turn) {
        angle = ob->a.frame / turn * 90.0f;
        ob->prop->yawMax += anglediff(ob->a.time, angle);
        if (ob->prop->yawMax > 360.0f) {
            ob->prop->yawMax -= 360.0f;
        }
        ob->a.time = angle;
    }
    if (ob->b.side == 0 && ob->b.frame <= turn) {
        angle = ob->b.frame / turn * 90.0f;
        ob->prop->yawMax += anglediff(ob->b.time, angle);
        if (ob->prop->yawMax > 360.0f) {
            ob->prop->yawMax -= 360.0f;
        }
        ob->b.time = angle;
    }
    if (ob->a.side == 1 && ob->a.frame <= turn) {
        angle = ob->a.frame / turn * 90.0f;
        ob->prop->yawMax -= anglediff(ob->a.time, angle);
        if (ob->prop->yawMax < 0.0f) {
            ob->prop->yawMax += 360.0f;
        }
        ob->a.time = angle;
    }
    if (ob->b.side == 1 && ob->b.frame <= turn) {
        angle = ob->b.frame / turn * 90.0f;
        ob->prop->yawMax -= anglediff(ob->b.time, angle);
        if (ob->prop->yawMax < 0.0f) {
            ob->prop->yawMax += 360.0f;
        }
        ob->b.time = angle;
    }
    if (ob->prop->hitTimer > 0.0f) {
        animHitReactUpdate(ob->prop);
        if (ob->prop->parentIndex >= 0) {
            sceVu0MulMatrix(ob->u.mtx[ob->prop->parentIndex], ob->u.mtx[ob->prop->parentIndex], ob->prop->matrixA);
        }
        if (ob->prop->childIndex >= 0) {
            sceVu0MulMatrix(ob->u.mtx[ob->prop->childIndex], ob->u.mtx[ob->prop->childIndex], (float *)ob->prop->matrixB);
        }
    }
    calGlobalMatrices(ob, ob->u.mtx, 0, -1);
    chr = 0;
    calDoubleFillets(ob, 0, 0.5f);
    bone = ob->bones->boneMatrix[1];
    if (ob->prop->type == 4096) {
        aimPitch = ((CorpseData *)ob->prop->door)->aimPitch;
        aimYaw = ((CorpseData *)ob->prop->door)->aimYaw;
    } else {
        chr = (EnemyChr *)ob->prop->door;
        aimPitch = chr->aimPitch;
        aimYaw = chr->facing;
    }
    if (ob->prop->room >= 201 && ob->prop->room < lvnumplayers + 201) {
        CalModel *model = ob->model;
        int numparts = model->numparts;
        CalPart *parts = (CalPart *)((unsigned char *)model - numparts * 80);
        float pitch, d1, d2;
        pitch = -(aimPitch * 3.14159265f / 180.0f);
        d1 = anglediff(ob->prop->yaw, ob->prop->yawMin);
        d2 = anglediff(aimYaw, ob->prop->yawMin);
        matrixRotZXY(rot, pitch, d1 * 3.14159265f / 180.0f - d2 * 3.14159265f / 180.0f, 0.0f);
        for (i = 0; i < numparts; i++) {
            if (ob->bones->partToBone[i] >= 7 && ob->bones->partToBone[i] <= 10) {
                int m = parts[i].matrix;
                if (m >= 0 && m < ob->model->numMatrices) {
                    ((PartMatrix *)ob->u.mtx)[m].flat[13] -= 1.8f;
                    if (chr && chr->type == 24) {
                        ((PartMatrix *)ob->u.mtx)[m].flat[13] -= heightoffset_rf;
                    }
                    sceVu0MulMatrix((float *)out, (float *)rot, ob->u.mtx[m]);
                    out[3][1] += 1.8f;
                    if (chr && chr->type == 24) {
                        out[3][1] += heightoffset_rf;
                    }
                    sceVu0CopyMatrix(ob->u.mtx[m], (float *)out);
                }
            }
        }
    } else {
        float pitch, half;
        pos[0] = ((PartMatrix *)ob->u.mtx)[bone].flat[12];
        pos[1] = ((PartMatrix *)ob->u.mtx)[bone].flat[13];
        pos[2] = ((PartMatrix *)ob->u.mtx)[bone].flat[14];
        ((PartMatrix *)ob->u.mtx)[bone].flat[12] = 0.0f;
        ((PartMatrix *)ob->u.mtx)[bone].flat[13] = 0.0f;
        ((PartMatrix *)ob->u.mtx)[bone].flat[14] = 0.0f;
        pitch = aimPitch * 3.14159265f / 180.0f;
        half = pitch * -0.5f;
        pitch = -pitch;
        {
            float d1, d2;
            d1 = anglediff(ob->prop->yaw, ob->prop->yawMin);
            d2 = anglediff(aimYaw, ob->prop->yawMin);
            matrixRotZXY(rot, half, (d1 * 3.14159265f / 180.0f - d2 * 3.14159265f / 180.0f) * 0.5f, 0.0f);
        }
        sceVu0MulMatrix((float *)out, (float *)rot, ob->u.mtx[bone]);
        out[3][0] = pos[0];
        out[3][1] = pos[1];
        out[3][2] = pos[2];
        sceVu0CopyMatrix(ob->u.mtx[bone], (float *)out);
        {
            float d1, d2;
            d1 = anglediff(ob->prop->yaw, ob->prop->yawMin);
            d2 = anglediff(aimYaw, ob->prop->yawMin);
            matrixRotZXY(rot, pitch, d1 * 3.14159265f / 180.0f - d2 * 3.14159265f / 180.0f, 0.0f);
        }
        for (i = ob->bones->boneMatrix[2]; i <= ob->bones->boneMatrix[3]; i++) {
            ((PartMatrix *)ob->u.mtx)[i].flat[12] -= ((PartMatrix *)ob->u.mtx)[bone].flat[12];
            ((PartMatrix *)ob->u.mtx)[i].flat[13] -= ((PartMatrix *)ob->u.mtx)[bone].flat[13];
            ((PartMatrix *)ob->u.mtx)[i].flat[14] -= ((PartMatrix *)ob->u.mtx)[bone].flat[14];
            sceVu0MulMatrix((float *)out, (float *)rot, ob->u.mtx[i]);
            out[3][0] += ((PartMatrix *)ob->u.mtx)[bone].flat[12];
            out[3][1] += ((PartMatrix *)ob->u.mtx)[bone].flat[13];
            out[3][2] += ((PartMatrix *)ob->u.mtx)[bone].flat[14];
            sceVu0CopyMatrix(ob->u.mtx[i], (float *)out);
        }
    }
    if (allowedcheats & selectedcheats & unlockedcheats & 1) {
        matrixScaleSet(size, 2.0f, 2.0f, 2.0f);
        sceVu0MulMatrix(ob->u.mtx[ob->bones->boneMatrix[3]], ob->u.mtx[ob->bones->boneMatrix[3]], (float *)size);
    }
    if (allowedcheats & selectedcheats & unlockedcheats & 2) {
        matrixScaleSet(size, 0.5f, 0.5f, 0.5f);
        sceVu0MulMatrix(ob->u.mtx[ob->bones->boneMatrix[3]], ob->u.mtx[ob->bones->boneMatrix[3]], (float *)size);
    }
    if (allowedcheats & selectedcheats & unlockedcheats & 4) {
        matrixScaleSet(size, 2.0f, 2.0f, 2.0f);
        sceVu0MulMatrix(ob->u.mtx[ob->bones->boneMatrix[4]], ob->u.mtx[ob->bones->boneMatrix[4]], (float *)size);
        sceVu0MulMatrix(ob->u.mtx[ob->bones->boneMatrix[5]], ob->u.mtx[ob->bones->boneMatrix[5]], (float *)size);
    }
    if ((ob->prop->flags10 & 0x10000000) || (allowedcheats & selectedcheats & unlockedcheats & 0x2000)) {
        matrixScaleSet(size, 0.01f, 0.01f, 0.01f);
        sceVu0MulMatrix(ob->u.mtx[ob->bones->boneMatrix[3]], ob->u.mtx[ob->bones->boneMatrix[3]], (float *)size);
    }
    if (anim->prop & 2) {
        ob->a.x = ob->a.pos[0] - ob->a.prev[0];
        ob->a.y = ob->a.pos[1] - ob->a.prev[1];
        ob->a.z = ob->a.pos[2] - ob->a.prev[2];
        ob->a.prev[0] = ob->a.pos[0];
        ob->a.prev[1] = ob->a.pos[1];
        ob->a.prev[2] = ob->a.pos[2];
        ob->b.x = ob->b.pos[0] - ob->b.prev[0];
        ob->b.y = ob->b.pos[1] - ob->b.prev[1];
        ob->b.z = ob->b.pos[2] - ob->b.prev[2];
        ob->b.prev[0] = ob->b.pos[0];
        ob->b.prev[1] = ob->b.pos[1];
        ob->b.prev[2] = ob->b.pos[2];
        if (ob->blend > 0.0f) {
            ob->a.x = (1.0f - ob->fraction) * ob->a.x + ob->fraction * ob->b.x;
            ob->a.y = 0.0f;
            ob->a.z = (1.0f - ob->fraction) * ob->a.z + ob->fraction * ob->b.z;
        }
    } else {
        ob->a.x = 0.0f;
        ob->a.y = 0.0f;
        ob->a.z = 0.0f;
        ob->b.x = 0.0f;
        ob->b.y = 0.0f;
        ob->b.z = 0.0f;
    }
}

/**
 * Advances the animation of a prop and poses its part matrices from the two nearest keyframes.
 *
 * @behavior Adds updateframesf * speed / 60 seconds (50 in EU) to the time, wrapping looping
 * animations (property bit 1) and clamping others at the end, and sets the complete flag. On a loop
 * it shifts the previous root position by the first minus last key. Slerps rotations, converts them
 * into the first matrix, chains the part tree with calGlobalMatrices, then sets the root delta
 * (property bit 2) or zeroes it.
 * @param ob Prop whose animation state is advanced and whose matrices are written; its animation
 * slot MUST be loaded.
 * @param scale Factor applied to sampled translations.
 * @note Outside US 1.1, returns after advancing the time when prop flag 0x100 is set or no bit of
 * 0xf000000 is set. US 1.1 takes translation from the lower key without interpolating.
 * @note Every track writes the same first matrix, so only the last track's pose remains there.
 */
void calPropMatrices(PropOb *ob, float scale) {
    float q[4], q0[4], q1[4], matrix[16], a[7], b[7], last[7], first[7];
    int keyLo, k1, i;
    AnimSlot *s = &ob->a;
    AnimKeyEntry *anim = (AnimKeyEntry *)pAnimations[s->anim];
    float end = anim->endFrame, t;
    if (end > 0.0f) {
        s->done = 0;
#ifdef VERSION_EU
        s->frame += updateframesf * s->speed / 50.0f;
#else
        s->frame += updateframesf * s->speed / 60.0f;
#endif
        if (anim->prop & 1) {
            while (s->frame > end) {
                s->frame -= end;
                s->done = 1;
            }
        } else if (s->frame > end) {
            s->frame = end;
            s->done = 1;
        }
        while (s->frame < 0.0f) {
            s->frame += end;
            s->done = 1;
        }
        if (s->done && (anim->prop & 1)) {
            extractAnimData(ob, (AnimEntry *)anim, 0, anim->frameCount - 1, last, scale);
            extractAnimData(ob, (AnimEntry *)anim, 0, 0, first, scale);
            s->prev[0] = first[0] + s->prev[0] - last[0];
            s->prev[1] = first[1] + s->prev[1] - last[1];
            s->prev[2] = first[2] + s->prev[2] - last[2];
        }
    }
#ifndef VERSION_US_1_1
    if ((ob->prop->flags10 & 0x100) || !(ob->prop->flags10 & 0xf000000)) return;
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
        quaternionSlerp(q0, q1, t, q);
        quaternionToMatrix(ob->u.rows, q);
#ifdef VERSION_US_1_1
        ob->u.rows[3][0] = a[0];
        ob->u.rows[3][1] = a[1];
        ob->u.rows[3][2] = a[2];
#else
        ob->u.rows[3][0] = a[0] + (b[0] - a[0]) * t;
        ob->u.rows[3][1] = a[1] + (b[1] - a[1]) * t;
        ob->u.rows[3][2] = a[2] + (b[2] - a[2]) * t;
#endif
    }
    calGlobalMatrices(ob, ob->u.mtx, 0, -1);
    if (anim->prop & 2) {
        ob->a.x = ob->a.pos[0] - ob->a.prev[0];
        ob->a.y = ob->a.pos[1] - ob->a.prev[1];
        ob->a.z = ob->a.pos[2] - ob->a.prev[2];
        ob->a.prev[0] = ob->a.pos[0];
        ob->a.prev[1] = ob->a.pos[1];
        ob->a.prev[2] = ob->a.pos[2];
    } else {
        ob->a.x = 0.0f; ob->a.y = 0.0f; ob->a.z = 0.0f;
    }
}


/**
 * The header of an animation file as loadAnimation and extractAnimData see it.
 *
 * @behavior loadAnimation fills endFrame, keys and tracks in place inside the loaded file.
 */
typedef struct {
    /** Length of the animation in 60ths of a second. */
    int frames;
    /** Number of keyframes. */
    int nkeys;
    /** Number of tracks sampled per keyframe. Not read through this type. */
    int kind;
    /** Right foot tag in the file; setAnimProp later overwrites this word with property flags. */
    int tag;
    /** End time in seconds, (frames - 1) / 60. */
    float endFrame;
    /** Address of the key times, stored as an integer. */
    int keys;
    /** Word between keys and ntracks; not accessed. */
    int pad18;
    /** Number of track records. */
    int ntracks;
    /** Track records inside the file. */
    EadTrack *tracks;
} EadAnim;


void *fileGetMem(const char *name);

/**
 * Rounds an offset or address up to the next 16 byte boundary.
 *
 * @behavior Pure arithmetic with no side effects.
 * @param offset Offset or address in bytes.
 * @return offset rounded up to a multiple of 16.
 */
static inline unsigned int alignAnim(unsigned int offset) {
    return (offset + 15) & ~15;
}

/**
 * Loads an animation file, turns its layout into pointers and registers it in the animation table.
 *
 * @behavior Gets the file with fileGetMem, sets the track, key and track data pointers inside the
 * buffer, sets the end time to (frames - 1) / 60 seconds, stores the header tag in
 * animRightTag[index] and stores the header in pAnimations[index].
 * @param name Path of the animation file.
 * @param index Animation table slot to fill; not range checked.
 * @hazard The file pointer is not checked for null. The header is read at the 16 byte aligned
 * address while the other pointers are computed from the raw address, so the buffer MUST be 16 byte
 * aligned.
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
 * Sets the property flags of a loaded animation.
 *
 * @behavior Overwrites the prop word of pAnimations[idx]. Bits read in this file: 1 loops, 2 tracks
 * root motion, 8 cannot be interrupted until complete, 16 switches away without blending, 32 may
 * interrupt such an animation.
 * @param idx Animation table slot; MUST already be loaded.
 * @param prop New property flag word.
 * @hazard No range or null check on the slot.
 */
void setAnimProp(int idx, int prop) {
    pAnimations[idx]->prop = prop;
}

/**
 * Looks up an entry of the animation table.
 *
 * @behavior Reads pAnimations[idx] without side effects.
 * @param idx Animation table slot; not range checked.
 * @return The entry, or whatever the table holds for a slot that was never loaded.
 */
AnimEntry *getAnimation(int idx) {
    return pAnimations[idx];
}

void sceVu0MulMatrix(float *dst, float *m1, float *m2);

/**
 * Turns local part matrices into global ones by walking the part tree.
 *
 * @behavior For a part of type 0 with a parent, sets its matrix to parent times itself and makes it
 * the parent of its descendants. Recurses into the child (not for type 3) with that parent and into
 * the next sibling with the original parent.
 * @param ob Instance whose model has the 80 byte part records stored just before its header.
 * @param mtx Matrix array indexed by each part's matrix index, updated in place.
 * @param idx Part to start at.
 * @param parent Part index of the nearest type 0 ancestor, or negative for none.
 * @hazard Part and matrix indices are not checked.
 */
void calGlobalMatrices(CalOb *ob, float (*mtx)[16], int idx, int parent) {
    CalModel *model = ob->model;
    CalPart *parts = (CalPart *)((unsigned char *)model - model->numparts * 80);
    CalPart *p = &parts[idx];
    int origparent = parent;
    if (p->kind == 0) {
        if (parent >= 0) {
            CalPart *par = &parts[parent];
            sceVu0MulMatrix(mtx[p->matrix], mtx[par->matrix], mtx[p->matrix]);
        }
        parent = idx;
    }
    if (p->child >= 0 && p->kind != 3) {
        calGlobalMatrices(ob, mtx, p->child, parent);
    }
    if (p->next >= 0) {
        calGlobalMatrices(ob, mtx, p->next, origparent);
    }
}
void sceVu0CopyMatrix(float *dst, float *src);


void calInbetweenMatrix(float t, float *a, float *b, float *c, CalDoubleOb *ob, int part);

/**
 * Builds the matrices of the fillet parts, blending two poses.
 *
 * @behavior For each type 2 part calls calInbetweenMatrix with t, the child's matrix from the
 * alternate pose, the child's matrix, the part's own matrix, ob and the part's matrix index. Recurses into the child (not for
 * type 3) and the next sibling.
 * @param ob Instance holding the model, the current matrices and the alternate pose.
 * @param idx Part to start at.
 * @param t Blend weight handed to calInbetweenMatrix; the caller in ob.c passes 0.5.
 * @hazard A type 2 part is assumed to have a child.
 */
void calDoubleFillets(CalDoubleOb *ob, int idx, float t) {
    CalPart *parts = (CalPart *)((unsigned char *)ob->model - ob->model->numparts * 80);
    CalPart *p = &parts[idx];
    if (p->kind == 2) {
        CalPart *c = &parts[p->child];
        calInbetweenMatrix(t, ob->skeleton->matrices[c->matrix], ob->u.mtx[c->matrix], ob->u.mtx[p->matrix], ob, p->matrix);
    }
    if (p->child >= 0 && p->kind != 3) {
        calDoubleFillets(ob, p->child, t);
    }
    if (p->next >= 0) {
        calDoubleFillets(ob, p->next, t);
    }
}

/**
 * Moves each fillet part matrix to the position of its child.
 *
 * @behavior For each type 2 part copies elements 12 to 14 of the child's matrix into the part's
 * matrix. Recurses into the child (not for type 3) and the next sibling.
 * @param ob Instance holding the model and its matrices.
 * @param idx Part to start at.
 * @hazard A type 2 part is assumed to have a child.
 */
void calDoubleFilletTrans(CalDoubleOb *ob, int idx) {
    CalPart *parts = (CalPart *)((unsigned char *)ob->model - ob->model->numparts * 80);
    CalPart *p = &parts[idx];
    if (p->kind == 2) {
        CalPart *c = &parts[p->child];
        ob->u.mtx[p->matrix][12] = ob->u.mtx[c->matrix][12];
        ob->u.mtx[p->matrix][13] = ob->u.mtx[c->matrix][13];
        ob->u.mtx[p->matrix][14] = ob->u.mtx[c->matrix][14];
    }
    if (p->child >= 0 && p->kind != 3) {
        calDoubleFilletTrans(ob, p->child);
    }
    if (p->next >= 0) {
        calDoubleFilletTrans(ob, p->next);
    }
}
/**
 * Finds the keyframes that bracket the current animation time.
 *
 * @behavior Gives key 0 for both at time 0 or for a one key animation, and the last key for both at
 * the end time. Otherwise searches backwards for the last key before the time and returns it with
 * its successor, or returns an exactly matching key twice. Gives 0 for both when nothing matches.
 * Key times are stored in 60ths of a second.
 * @param i Ignored on entry; reused as the loop counter.
 * @param r Animation slot and time in seconds; the slot MUST be loaded.
 * @param endFrame Ignored; the end time is read from the animation.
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


int soundDelayStartEx(int, float *, int, int);

/* Places the root of an AnimObject part: the position and the previous position start at pos. */
#define ANIM_SET_ROOT(part, v)                              \
    do {                                                    \
        (part).pos[0] = (part).prev[0] = (v)[0];            \
        (part).pos[1] = (v)[1];                             \
        (part).pos[2] = (part).prev[2] = (v)[2];            \
    } while (0)

/**
 * Starts an animation on a character, either at once or blended from the current one.
 *
 * @behavior Does nothing when updateframesi is 0, the current slot is 1, or a non interruptible
 * animation (bit 8) is incomplete and n lacks bit 32. Maps n for the variant and female skeleton,
 * sets the turn side, plays a flinch sound for slots 444 to 446 and 460 to 464, resets turn for
 * slots 566 to 606, then writes the current (blend 0) or target animation and shifts p->pos[1] by
 * the root height change. Starting a blend also sets blendStarted.
 * @param p Character prop with its animation object and actor.
 * @param n Base animation slot.
 * @param blend Blend time; 0 switches immediately. Forced to 0 when the current animation has bit
 * 16.
 * @param speed Playback rate, 1.0 being normal.
 * @note Outside US 1.1 a blend to the slot already targeted does not first promote that target to
 * current.
 * @hazard An actor mode other than 0, 1 or 2 gives slot -1 and indexes pAnimations out of bounds.
 */
void setAnim(AnimProp *p, int n, float blend, float speed) {
    float pos[8];
    EnemyChr *actor = (EnemyChr *)p->door;
    float scale = actor->scale;
    int anim;
    float y, z;
    if (!updateframesi || ((AnimObject *)p->ob)->a.anim == 1) return;
    if ((pAnimations[((AnimObject *)p->ob)->a.anim]->prop & 8) && !((AnimObject *)p->ob)->a.done && !(pAnimations[n]->prop & 32)) return;
    if (pAnimations[((AnimObject *)p->ob)->a.anim]->prop & 16) blend = 0.0f;
    if ((n >= 460 && n <= 464) || (n >= 444 && n <= 446))
        soundDelayStartEx(flinchsfx[actor->type], p->pos, 20, 0);
    if (n >= 443 && n <= 474 && ((AnimObject *)p->ob)->skeleton->idx == 1) n += 38;
    switch (((EnemyChr *)p->door)->mode) {
    case 0:
        if ((n >= 3 && n <= 13) || (n >= 113 && n <= 123)) anim = p->timer * 11 + n;
        else anim = n;
        if (blend == 0.0f) {
            if (n == 12 || n == 122) ((AnimObject *)p->ob)->a.side = 0;
            else if (n == 13 || n == 123) ((AnimObject *)p->ob)->a.side = 1;
            else ((AnimObject *)p->ob)->a.side = -1;
        } else {
            if (n == 12 || n == 122) ((AnimObject *)p->ob)->b.side = 0;
            else if (n == 13 || n == 123) ((AnimObject *)p->ob)->b.side = 1;
            else ((AnimObject *)p->ob)->b.side = -1;
        }
        break;
    case 1:
        if (blend == 0.0f) {
            if (n == 520 || n == 522) ((AnimObject *)p->ob)->a.side = 0;
            else if (n == 521 || n == 523) ((AnimObject *)p->ob)->a.side = 1;
            else ((AnimObject *)p->ob)->a.side = -1;
        } else {
            if (n == 520 || n == 522) ((AnimObject *)p->ob)->b.side = 0;
            else if (n == 521 || n == 523) ((AnimObject *)p->ob)->b.side = 1;
            else ((AnimObject *)p->ob)->b.side = -1;
        }
        anim = n;
        break;
    case 2:
        if (blend == 0.0f) {
            if (n == 560) ((AnimObject *)p->ob)->a.side = 0;
            else if (n == 561) ((AnimObject *)p->ob)->a.side = 1;
            else ((AnimObject *)p->ob)->a.side = -1;
        } else {
            if (n == 560) ((AnimObject *)p->ob)->b.side = 0;
            else if (n == 561) ((AnimObject *)p->ob)->b.side = 1;
            else ((AnimObject *)p->ob)->b.side = -1;
        }
        anim = n;
        break;
    default:
        anim = -1;
        break;
    }
    if (n >= 566 && n <= 606) {
        ((EnemyChr *)p->door)->aimPitch = 0;
        ((EnemyChr *)p->door)->facing = p->yawMin;
    }
    if (blend == 0.0f) {
        ((AnimObject *)p->ob)->blend = blend;
        ((AnimObject *)p->ob)->a.speed = speed;
        ((AnimObject *)p->ob)->weight = 0;
        ((AnimObject *)p->ob)->a.anim = anim;
        ((AnimObject *)p->ob)->a.frame = 0.0f;
        ((AnimObject *)p->ob)->a.done = 0;
        ((AnimObject *)p->ob)->a.time = 0;
        extractAnimData((AnimObject *)p->ob, pAnimations[anim], 0, 0, pos, scale);
        ((AnimObject *)p->ob)->b.anim = 0;
        ((AnimObject *)p->ob)->a.y = pos[1] - ((AnimObject *)p->ob)->a.prev[1];
        ((AnimObject *)p->ob)->a.pos[0] = ((AnimObject *)p->ob)->a.prev[0] = pos[0];
        y = pos[1];
        ((AnimObject *)p->ob)->a.pos[1] = y;
        z = pos[2];
        ((AnimObject *)p->ob)->a.prev[1] = y;
        ((AnimObject *)p->ob)->a.pos[2] = ((AnimObject *)p->ob)->a.prev[2] = z;
    } else {
        ((AnimObject *)p->ob)->blendStarted = 1;
#ifdef VERSION_US_1_1
        if (((AnimObject *)p->ob)->b.anim) ((AnimObject *)p->ob)->a = ((AnimObject *)p->ob)->b;
#else
        if (((AnimObject *)p->ob)->b.anim && ((AnimObject *)p->ob)->b.anim != anim) ((AnimObject *)p->ob)->a = ((AnimObject *)p->ob)->b;
#endif
        ((AnimObject *)p->ob)->b.anim = anim;
        ((AnimObject *)p->ob)->blend = blend;
        ((AnimObject *)p->ob)->b.speed = speed;
        ((AnimObject *)p->ob)->weight = 0;
        ((AnimObject *)p->ob)->b.frame = 0;
        ((AnimObject *)p->ob)->b.time = 0;
        ((AnimObject *)p->ob)->b.done = 0;
        extractAnimData((AnimObject *)p->ob, pAnimations[anim], 0, 0, pos, scale);
        ((AnimObject *)p->ob)->a.y = 0;
        ANIM_SET_ROOT(((AnimObject *)p->ob)->b, pos);
    }
    p->pos[1] -= ((AnimObject *)p->ob)->a.y;
    ((AnimObject *)p->ob)->a.prev[0] = ((AnimObject *)p->ob)->a.pos[0];
    ((AnimObject *)p->ob)->a.prev[1] = ((AnimObject *)p->ob)->a.pos[1];
    ((AnimObject *)p->ob)->a.prev[2] = ((AnimObject *)p->ob)->a.pos[2];
    ((AnimObject *)p->ob)->b.prev[0] = ((AnimObject *)p->ob)->b.pos[0];
    ((AnimObject *)p->ob)->b.prev[1] = ((AnimObject *)p->ob)->b.pos[1];
    ((AnimObject *)p->ob)->b.prev[2] = ((AnimObject *)p->ob)->b.pos[2];
}


/**
 * Copies one seven float animation sample.
 *
 * @behavior Copies d[0] to d[6] into out: translation in 0 to 2 and rotation quaternion in 3 to 6.
 * @param out Destination of seven floats.
 * @param d Source of seven floats.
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
 * Samples one track of an animation at a key and scales its translation.
 *
 * @behavior Reads by track type: 0 one static sample; 2 static translation with a rotation per key;
 * 4 a full first sample, then translation per key with the first rotation; 8 a full sample per key.
 * Female skeletons (mode 1) scale by a further 1.03999, except death slots 566 and up on tracks
 * above 0.
 * @param object Animation object giving the skeleton and current slot.
 * @param animation Loaded animation holding the tracks.
 * @param track Track index; not range checked.
 * @param frame Key index; not range checked.
 * @param out Receives seven floats: translation then quaternion.
 * @param scale Translation scale.
 * @note In US 1.1 those death tracks instead take their translation from the skeleton's bone
 * offsets, times scale.
 * @hazard Any other track type leaves out unset and still scales its first three floats.
 */
void extractAnimData(void *object, AnimEntry *animation, int track, int frame, float *out, float scale) {
    AnimObject *ob = object;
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
    if (ob->skeleton != 0 && ob->skeleton->idx == 1) {
        if (ob->a.anim >= 566 && track > 0) {
            out[0] = ob->skeleton->pose[track * 7 + 0];
            out[1] = ob->skeleton->pose[track * 7 + 1];
            out[2] = ob->skeleton->pose[track * 7 + 2];
            out[0] *= scale;
            out[1] *= scale;
            out[2] *= scale;
            return;
        }
        scale *= 1.03999f;
    }
#else
    if (ob->skeleton != 0 && ob->skeleton->idx == 1 && (ob->a.anim < 566 || track <= 0)) {
        scale *= 1.03999f;
    }
#endif
    out[0] *= scale;
    out[1] *= scale;
    out[2] *= scale;
}

/**
 * The header of a loaded animation as the root motion functions see it.
 *
 * @behavior The same layout as EadAnim with the track records typed as EadTrack. Read-only.
 */
typedef struct {
    /** Length of the animation in 60ths of a second; reported as its duration. */
    int frames;
    /** Number of keyframes; locates the last key inside the track data. */
    int nkeys;
    /** Number of tracks sampled per keyframe. Not read through this type. */
    int kind;
    /** Property flags. Not read through this type. */
    int tag;
    /** End time in seconds. Not read through this type. */
    float endFrame;
    /** Address of the key times. Not read through this type. */
    int keys;
    /** Word between keys and ntracks; not accessed. */
    int pad18;
    /** Number of track records. Not read through this type. */
    int ntracks;
    /** Track records; the root functions use only the first. */
    EadTrack *tracks;
} EarAnim;


/**
 * Gets where the root of the character's current animation starts and ends on one axis.
 *
 * @behavior Stores the animation's duration, then reads the first and last key translation of track
 * 0 on the chosen axis and scales both by the character scale, times 1.03999 for a female skeleton.
 * @param ob Character prop with its animation object and actor scale.
 * @param outx Receives the value at the first key.
 * @param outz Receives the value at the last key (equal to the first for track types 0 and 2).
 * @param frames Receives the duration in 60ths of a second.
 * @param mode Axis: 0 x, 1 y, 2 z.
 * @hazard A mode outside 0 to 2 indexes the track data with -1. A track type other than 0, 2, 4 or
 * 8 leaves both values unset and still scales them.
 */
void extractAnimRoot(EarOb *ob, float *outx, float *outz, float *frames, int mode) {
    AnimObject *model = (AnimObject *)ob->ob;
    EarAnim *a = (EarAnim *)pAnimations[model->a.anim];
    float scale = ((EnemyChr *)ob->door)->scale;
    EadTrack *tr;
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
    if (((AnimObject *)ob->ob)->skeleton->idx == 1) {
        scale *= 1.03998995f;
    }
    *outx *= scale;
    *outz *= scale;
}
/**
 * Gets where the root of a given animation slot starts and ends on one axis.
 *
 * @behavior Stores the animation's duration, then reads the first and last key translation of track
 * 0 on the chosen axis and scales both by the character scale, times 1.03999 for a female skeleton.
 * Like extractAnimRoot but for any slot.
 * @param ob Character prop giving the skeleton mode and scale.
 * @param anim Animation table slot; MUST be loaded.
 * @param outx Receives the value at the first key.
 * @param outz Receives the value at the last key (equal to the first for track types 0 and 2).
 * @param frames Receives the duration in 60ths of a second.
 * @param mode Axis: 0 x, 1 y, 2 z.
 * @hazard A mode outside 0 to 2 indexes the track data with -1. A track type other than 0, 2, 4 or
 * 8 leaves both values unset and still scales them.
 */
void extractAnimRootData(EarOb *ob, int anim, float *outx, float *outz, float *frames, int mode) {
    EarAnim *a = (EarAnim *)pAnimations[anim];
    float scale = ((EnemyChr *)ob->door)->scale;
    EadTrack *tr;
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
    if (((AnimObject *)ob->ob)->skeleton->idx == 1) {
        scale *= 1.03998995f;
    }
    *outx *= scale;
    *outz *= scale;
}
/**
 * Multiplies a matrix from the bound array onto the modelview.
 *
 * @behavior Calls animSetModelview in multiply mode on element idx of animMTXarray, so the product
 * becomes current without pushing a stack level.
 * @param idx Index of a 64 byte matrix in the array; not range checked.
 */
void animLoadMatrix(int idx) {
    animSetModelview((char *)animMTXarray + (idx << 6), 2);
}

/**
 * Binds the matrix array that animLoadMatrix reads.
 *
 * @behavior Writes arr to animMTXarray.
 * @param arr Array of 4 by 4 float matrices, kept by pointer.
 */
void animSetMatrixArray(void *arr) {
    animMTXarray = arr;
}

/**
 * Loads or multiplies a matrix on the modelview stack, optionally pushing a level.
 *
 * @behavior With mode bit value 2 writes top times mtx above the top, else copies mtx. With value 1
 * the result becomes a new stack level. A multiply without push leaves the result one above the top
 * and sets animMTX_offset to 1. Updates animMTX, animMTX_stackpos and animMTX_offset.
 * @param mtx Matrix of 16 floats.
 * @param mode 0 load, 1 push and load, 2 multiply, 3 push and multiply.
 * @note Mode 0 overwrites the top without clearing animMTX_offset.
 * @hazard The stack depth is not checked.
 */
void animSetModelview(void *mtx, int mode) {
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
 * Pops one level of the modelview stack.
 *
 * @behavior Decrements animMTX_stackpos and clears animMTX_offset.
 * @hazard Underflow is not checked.
 */
void animPopModelview(void) {
    animMTX_stackpos--;
    animMTX_offset = 0;
}

/**
 * Gets the current modelview matrix.
 *
 * @behavior Reads animMTX at animMTX_stackpos plus animMTX_offset.
 * @return Pointer to the current 16 float matrix inside animMTX.
 */
float *animGetModelview(void) {
    return animMTX[animMTX_stackpos + animMTX_offset];
}
/**
 * Tests whether a character is playing, or blending to, a base animation slot.
 *
 * @behavior Adds 11 per variant for slots 3 to 13 and 113 to 123 when the actor exists with mode 0,
 * and adds 38 to slots 443 to 474 for a female skeleton, then compares with the current and target
 * slots.
 * @param a Character prop with its animation object and actor.
 * @param slot Base animation slot.
 * @return 1 when either slot matches, else 0.
 */
int curAnim(AnimChr *a, int slot) {
    if (a->prop.door != 0 && ((EnemyChr *)a->prop.door)->mode == 0) {
        if ((unsigned int)(slot - 3) < 11 || (unsigned int)(slot - 113) < 11) {
            slot += a->prop.timer * 11;
        }
    }
    if ((unsigned int)(slot - 443) < 32) {
        if (((AnimObject *)a->prop.ob)->skeleton->idx == 1) {
            slot += 38;
        }
    }
    if (((AnimObject *)a->prop.ob)->a.anim == slot || ((AnimObject *)a->prop.ob)->b.anim == slot) {
        return 1;
    }
    return 0;
}
#ifndef VERSION_US_1_1
/**
 * Tests whether a character plays any variant of a base animation slot.
 *
 * @behavior For a mode 0 actor and slots 3 to 13 or 113 to 123, compares modulo the 11 slot stride,
 * using the current slot if it is in the variant range, else the target slot. Other requests
 * compare both slots, adding 38 to slots 443 to 474 for a female skeleton.
 * @param a Character prop with its animation object and actor.
 * @param slot Base animation slot.
 * @return 1 when it matches, else 0.
 * @bug When a variant slot is asked for and neither playing slot is in a variant range, the
 * fallback compares an uninitialized local.
 */
int curAnimBases(AnimChr *a, int slot) {
    int s;
    int slotRel;
    int s113;
    if (a->prop.door != 0 && ((EnemyChr *)a->prop.door)->mode == 0 && ((unsigned int)(slotRel = slot - 3) < 11 || (unsigned int)(s113 = slot - 113) < 11)) {
        s113 = slot - 113;
        if (slot >= 113 && (unsigned int)(((AnimObject *)a->prop.ob)->a.anim - 113) < 330) {
            return (((AnimObject *)a->prop.ob)->a.anim - 113) % 11 == s113;
        }
        if (slot < 14 && ((AnimObject *)a->prop.ob)->a.anim >= 3 && ((AnimObject *)a->prop.ob)->a.anim < 333) {
            return (((AnimObject *)a->prop.ob)->a.anim - 3) % 11 == slotRel;
        }
        if (slot >= 113 && (unsigned int)(((AnimObject *)a->prop.ob)->b.anim - 113) < 330) {
            return (((AnimObject *)a->prop.ob)->b.anim - 113) % 11 == s113;
        }
        if (slot < 14 && ((AnimObject *)a->prop.ob)->b.anim >= 3 && ((AnimObject *)a->prop.ob)->b.anim < 333) {
            return (((AnimObject *)a->prop.ob)->b.anim - 3) % 11 == slotRel;
        }
    } else {
        s = slot;
    }
    if ((unsigned int)(s - 443) < 32) {
        if (((AnimObject *)a->prop.ob)->skeleton->idx == 1) {
            s += 38;
        }
    }
    if (((AnimObject *)a->prop.ob)->a.anim == s || ((AnimObject *)a->prop.ob)->b.anim == s) {
        return 1;
    }
    return 0;
}
#endif
/**
 * Tests whether the current animation of a character is a base slot.
 *
 * @behavior Adds 11 per variant for slots 3 to 13 and 113 to 123 when the actor mode is 0, and adds
 * 38 to slots 443 to 474 for a female skeleton, then compares with the current slot.
 * @param a Character prop with its animation object and actor.
 * @param slot Base animation slot.
 * @return 1 when the current slot matches, else 0.
 * @hazard Unlike curAnim, the actor pointer is not checked for null.
 */
int curAnimSlot1(AnimChr *a, int slot) {
    if (((EnemyChr *)a->prop.door)->mode == 0) {
        if ((unsigned int)(slot - 3) < 11 || (unsigned int)(slot - 113) < 11) {
            slot += a->prop.timer * 11;
        }
    }
    if ((unsigned int)(slot - 443) < 32) {
        if (((AnimObject *)a->prop.ob)->skeleton->idx == 1) {
            slot += 38;
        }
    }
    return ((AnimObject *)a->prop.ob)->a.anim == slot;
}

/**
 * Tests whether the blend target animation of a character is a base slot.
 *
 * @behavior Adds 11 per variant for slots 3 to 13 and 113 to 123 when the actor mode is 0, and adds
 * 38 to slots 443 to 474 for a female skeleton, then compares with the target slot.
 * @param a Character prop with its animation object and actor.
 * @param slot Base animation slot.
 * @return 1 when the target slot matches, else 0.
 * @hazard Unlike curAnim, the actor pointer is not checked for null.
 */
int curAnimSlot2(AnimChr *a, int slot) {
    if (((EnemyChr *)a->prop.door)->mode == 0) {
        if ((unsigned int)(slot - 3) < 11 || (unsigned int)(slot - 113) < 11) {
            slot += a->prop.timer * 11;
        }
    }
    if ((unsigned int)(slot - 443) < 32) {
        if (((AnimObject *)a->prop.ob)->skeleton->idx == 1) {
            slot += 38;
        }
    }
    return ((AnimObject *)a->prop.ob)->b.anim == slot;
}
/**
 * Tells whether the animation now in charge has finished.
 *
 * @behavior Reads the complete flag of the blend target when one is set, else of the current
 * animation.
 * @param a Animation object of a character.
 * @return The stored complete flag, nonzero once the animation has reached its end or wrapped.
 */
int curAnimComplete(CurAnim *a) {
    if (!a->b.anim) {
        return a->a.done;
    }
    return a->b.done;
}
/**
 * Sets the playback rate of the current animation.
 *
 * @behavior Writes speed to the current animation; the blend target's rate is not changed.
 * @param a Animation object of a character.
 * @param speed New rate, 1.0 being normal.
 * @note A negative stored rate is first cleared, then overwritten by speed anyway.
 */
void curAnimSpeed(CurAnim *a, float speed) {
    if (a->a.speed < 0.0f) {
        a->a.speed = 0.0f;
    }
    a->a.speed = speed;
}

/**
 * Starts the hit reaction of a prop.
 *
 * @behavior Sets hitTimer to 0.3 seconds and writes nothing else.
 * @param anim Prop that was hit.
 */
void animHitReact(Prop *anim) {
    anim->hitTimer = 0.3f;
}


void matrixRotZ(float m[4][4], float ang);

/**
 * Advances the hit reaction and builds its two bone rotations.
 *
 * @behavior Counts hitTimer down by updateframesf / 60 seconds (50 in EU), clamped at 0, picks the
 * two reaction matrix numbers from the model's bones and builds Z rotations in matrixA and matrixB
 * with matrixRotZ. The first angle falls linearly from 20 degrees; the second swings from 17 to -17
 * degrees above 0.18 s, then eases to 0 with a cubic. calMatrices runs it while hitTimer is positive
 * and multiplies the two rotations into the pose at parentIndex and childIndex. The first rotation is
 * built in the matrixA slot (matrixA, instanceOwner and matrixATail).
 * @param a Character prop; its ob supplies the skeleton.
 * @note The -1 written to parentIndex and childIndex at expiry is overwritten in the same call.
 */
void animHitReactUpdate(Prop *a) {
    float f;
#ifdef VERSION_EU
    a->hitTimer -= updateframesf / 50.0f;
#else
    a->hitTimer -= updateframesf / 60.0f;
#endif
    if (a->hitTimer < 0.0f) {
        a->hitTimer = 0.0f;
        a->parentIndex = -1;
        a->childIndex = -1;
    }
    a->parentIndex = a->ob->bones->boneMatrix[2];
    f = a->hitTimer / 0.3f;
    matrixRotZ((float (*)[4])a->matrixA, f * 0.34906587f);
    if (a->hitTimer > 0.18f) {
        a->childIndex = a->ob->bones->boneMatrix[3];
        f = (a->hitTimer - 0.18f) / 0.120000005f;
        if (f > 0.5f) {
            matrixRotZ(a->matrixB, (f * 2.0f - 1.0f) * 0.296706f);
        } else {
            matrixRotZ(a->matrixB, (0.5f - f) * 2.0f * -0.296706f);
        }
    } else {
        f = a->hitTimer / 0.18f;
        a->childIndex = a->ob->bones->boneMatrix[3];
        matrixRotZ(a->matrixB, f * -0.296706f * f * f);
    }
}
/**
 * Prepares a skeleton table slot.
 *
 * @behavior Allocates 1152 and 512 byte buffers with memAlloc, marks skeletons[idx] in use and
 * records its index and file name.
 * @param idx Skeleton slot; 0 is male and 1 female as set by animMake. Not range checked.
 * @param arg Skeleton file name pointer, passed as an int and stored.
 */
void loadSkeleton(int idx, int arg) {
    Skeleton *s = &skeletons[idx];
    s->matrices = memAlloc(1152, 2);
    s->pose = memAlloc(512, 2);
    s->flag = 1;
    s->idx = idx;
    s->arg = arg;
}
/**
 * Restart hook of the animation module.
 *
 * @behavior Does nothing.
 */
void animRestart(void) {
}


void packfileLoad(const char *, int, int);

/**
 * Loads the extra animations that only the front end needs.
 *
 * @behavior When lvlevelnum is 102, loads front end files into slots from 617 to 714 with
 * loadAnimation and sets their property flags with setAnimProp. Does nothing on other levels.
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
 * Loads all game animation data at start up.
 *
 * @behavior Loads ANIM.PAK with packfileLoad, sets up the male and female skeletons, fills the game
 * animation slots with loadAnimation, sets their property flags with setAnimProp, then calls
 * animRestart.
 * @bug Slots 112 and 222 load tr_m0f and ctr_m0f again, where the pattern of their neighbours calls
 * for the m2f files.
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
 * Debug sweep that samples the last key of every animation.
 *
 * @behavior Calls extractAnimData on track 0 for slots 3 to 714, skipping 498 to 512, 565, 586 and
 * 607; the results are discarded.
 * @param object Animation object sampled against.
 * @hazard Entries are not checked for null, and the range includes slots animMake never loads, such
 * as the front end ones.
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
