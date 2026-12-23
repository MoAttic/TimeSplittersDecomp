#include "../../include/gun_layout.h"
/* TimeSplitters (USA) v2.00, gun/gun.c. */

typedef struct {
#ifdef VERSION_US_1_1
    int unk0;
    int left;
    int right;
    int unk6;
#else
    short unk0;
    short left;
    short right;
    short unk6;
#endif
} GunCombo;

typedef struct {
    int max;
    int pad4;
} AmmoInfo;

extern GunInfo guns[];
extern GunSoundInfo gunSoundInfo[] __asm__("guns");
extern AmmoInfo ammoinfo[];
extern int numactivechars;
extern GunCurrentPlayer *currentplayer;
extern GunChrEntry *chrinfo;

extern int lvnumplayers;
extern GunPlayer *players;
extern unsigned int curgameparms[];
extern unsigned int unlockedcheats;
extern unsigned int selectedcheats;
extern unsigned int allowedcheats;
extern int updateframesi;
extern GunCombo guncombos[];
extern int gunsinventory[33];
void gunRestart(void);
int getmostpowerfulcombo(GunHand *g);
int gunShouldKeepWithNoAmmo(GunChr *chr, int type);
int gunShouldSwitchTo(GunHand *g, int idx);
int gunLeftHandAble(GunHand *g);
int gunGetGunAmmo(GunChr *chr, int ammotype);
void enemyGunUpdate(void *gun);
void bulletExplodeRemoteMine(int mine);
int soundStart(int sfx, float *position);
int soundDelayStartEx(int sfx, float *pos, int volume, int delay);
void changeToComboWithAmmo(GunHand *g);

__asm__(".include \"asm/data/gun/gun.c.0/data.s\"");
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/gun/gun.c.0/rodata.0000_0370.s\"");
#else
__asm__(".include \"asm/data/gun/gun.c.0/rodata.0000_01c0.s\"");
#endif
__asm__(".include \"asm/data/gun/gun.c.0/sdata.s\"");
__asm__(".include \"asm/data/gun/gun.c.0/bss.s\"");

/**
 * Fills the reserve ammo for both guns of a combo to their limit.
 *
 * @param chr Character whose ammo is filled.
 * @param combo Gun combo index.
 */
void gunSetAmmoToMax(GunChr *chr, int combo) {
    if (guncombos[combo].left >= 0 && guncombos[combo].left < 30) {
        int ammotype = guns[guncombos[combo].left].ammotype;
        chr->ammo[ammotype] = ammoinfo[ammotype].max;
    }
    if (guncombos[combo].right >= 0 && guncombos[combo].right < 30) {
        int ammotype = guns[guncombos[combo].right].ammotype;
        chr->ammo[ammotype] = ammoinfo[ammotype].max;
    }
}
int *lvGetGunComboNums(void);
int *challengeGetSetup(void);
void propAddPreLoad(int model);
void soundLoad(int sound);

#define PRELOAD_GUN(slot) { \
    int id = (slot); \
    if (id >= 0) { \
        GunSoundInfo *info = &gunSoundInfo[id]; \
        propAddPreLoad(info->object); \
        propAddPreLoad(info->model); \
        if (allowedcheats & selectedcheats & unlockedcheats & 0x20) { \
            if (info->left.alternateShot >= 0) soundLoad(info->left.alternateShot); \
            if (info->right.alternateShot >= 0) soundLoad(info->right.alternateShot); \
        } else { \
            if (info->left.shot >= 0) soundLoad(info->left.shot); \
            if (info->right.shot >= 0) soundLoad(info->right.shot); \
        } \
    } \
}

/**
 * Queues the models and shot sounds of the guns the level may hand out, plus the shell casing and
 * fixed prop models. It also handles the gun of a challenge setup.
 *
 * @note Quirk: the sound choice follows the alternate shot cheat flags.
 */
void gunPreload(void) {
    int *list = lvGetGunComboNums();
    int i;
    if (curgameparms[20] & 0x20) {
        int id = challengeGetSetup()[14];
        if (id > 0 && id <= 32) {
            GunCombo *combo = &guncombos[id];
            PRELOAD_GUN(combo->left);
            PRELOAD_GUN(combo->right);
        }
    }
    for (i = 0; i < 5; i++) {
        GunCombo *combo = &guncombos[list[i]];
        PRELOAD_GUN(combo->left);
        PRELOAD_GUN(combo->right);
    }
    propAddPreLoad(218);
    propAddPreLoad(219);
    propAddPreLoad(220);
    propAddPreLoad(221);
    propAddPreLoad(222);
    propAddPreLoad(223);
    propAddPreLoad(224);
    propAddPreLoad(225);
    propAddPreLoad(230);
    propAddPreLoad(231);
    propAddPreLoad(226);
    propAddPreLoad(227);
    propAddPreLoad(228);
    propAddPreLoad(229);
    propAddPreLoad(232);
    propAddPreLoad(421);
    propAddPreLoad(424);
    propAddPreLoad(233);
}
#undef PRELOAD_GUN
/**
 * Restart hook for the gun module. It does nothing.
 */
void gunRestart(void) {
}

/**
 * Resets the gun module, the same as a restart.
 */
void gunReset(void) {
    gunRestart();
}

/**
 * Finds the next gun combo in the inventory order that the character may switch to. The search
 * wraps around.
 *
 * @param chr Character that owns the guns.
 * @return The next combo index, or the current combo when no other fits.
 */
int getnextcombo(GunChr *chr) {
    int lo = 0;
    int idx;
    int i;
    if (curgameparms[20] & 0x20) {
        if (curgameparms[17] == 0) {
            lo = chr->ammo[3] > 0;
        }
    }
    for (i = 0, idx = -1; i < 33; i++) {
        if (gunsinventory[i] == chr->combo) {
            idx = i;
        }
    }
    i = idx;
    idx++;
    if (idx >= 33) {
        idx = lo;
    }
    for (;;) {
        if (gunShouldSwitchTo((GunHand *)chr, gunsinventory[idx])) {
            break;
        }
        if (i == idx) {
            break;
        }
        idx++;
        if (idx >= 33) {
            idx = lo;
        }
    }
    return (i != idx) ? gunsinventory[idx] : chr->combo;
}
/**
 * Finds the usable combo with the lowest rank value, which is the strongest.
 *
 * @param g Gun owner data.
 * @return The combo index, or 0 when none is found.
 */
int getmostpowerfulcombo(GunHand *g) {
    int best = 0;
    int bestscore = 100;
    int i;
    for (i = 0; i < 33; i++) {
        if (guncombos[i].unk0 < bestscore && gunShouldSwitchTo(g, i)) {
            bestscore = guncombos[i].unk0;
            best = i;
        }
    }
    return best;
}
/**
 * Finds the previous gun combo in the inventory order that the character may switch to. The search
 * wraps around.
 *
 * @param chr Character that owns the guns.
 * @return The previous combo index, or the current combo when no other fits.
 */
int getprevcombo(GunChr *chr) {
    int lo = 0;
    int idx;
    int i;
    if (curgameparms[20] & 0x20) {
        if (curgameparms[17] == 0) {
            lo = chr->ammo[3] > 0;
        }
    }
    for (i = 0, idx = -1; i < 33; i++) {
        if (gunsinventory[i] == chr->combo) {
            idx = i;
        }
    }
    i = idx;
    idx--;
    if (idx < lo) {
        idx = 32;
    }
    for (;;) {
        if (gunShouldSwitchTo((GunHand *)chr, gunsinventory[idx])) {
            break;
        }
        if (i == idx) {
            break;
        }
        idx--;
        if (idx < lo) {
            idx = 32;
        }
    }
    return (i != idx) ? gunsinventory[idx] : chr->combo;
}
/**
 * Switches away from a combo that has run dry. It picks the strongest usable combo, or combo 0
 * when that is the current one.
 *
 * @param g Gun owner data.
 */
void changeToComboWithAmmo(GunHand *g) {
    if (!gunShouldKeepWithNoAmmo((GunChr *)g, g->type)) {
        if (getmostpowerfulcombo(g) != g->type) {
            g->type = getmostpowerfulcombo(g);
        } else {
            g->type = 0;
        }
    }
}
/**
 * Moves ammo from the reserve into the clip of one hand as far as the clip size and the reserve
 * allow.
 *
 * @param chr Character with the reserve ammo.
 * @param hand Hand whose clip is filled.
 * @param view Gun view data. Not used.
 * @return The number of rounds moved, or 0 when nothing could be loaded.
 */
int gunReloadCore(GunChr *chr, GunFlashChr *hand, void *view) {
    int ammotype = guns[hand->type].ammotype;
    int total = chr->ammo[ammotype];
    int clipsize;
    if (total == 0) {
        return 0;
    }
    clipsize = guns[hand->type].clipsize;
    if (clipsize <= 0) {
        return 0;
    } else {
        int cur = hand->clip[ammotype];
        int add = clipsize - cur;
        if (total < add) {
            add = total;
        }
        hand->clip[ammotype] = cur + add;
        chr->ammo[ammotype] -= add;
        return add;
    }
}
typedef struct {
    unsigned char pad0[12];
    int room;
    unsigned int flags;
    unsigned char pad14[12];
    void *ob;
    unsigned char pad24[12];
    float localPos[3], velocity[3];
    float rx, ry, pad50[2], rz;
    unsigned char pad5c[44];
    int unk88, unk8c;
#ifdef VERSION_US_1_1
    unsigned char pad90[548 - 144];
#else
    unsigned char pad90[564 - 144];
#endif
    float pos[3];
} GcuProp;

typedef struct {
    unsigned char pad0[7];
    signed char count;
    unsigned char pad8[64];
    float *verts;
    unsigned char pad4c[4];
} FuseSeg;

typedef struct {
    unsigned char pad0[32];
    int **segs;
    unsigned char pad24[12];
    float pos[3];
    unsigned char pad3c[12];
    float rx;
    float ry;
    unsigned char pad50[8];
    float rz;
} FuseOb;

typedef struct {
    int state, timer, pad8;
    FuseOb *model;
    int pad10[9], mode, empty, pad3c[5];
    float recoil, pad54, speed;
    int pad5c[8], flag;
    float kick;
    int pad84;
    float angle;
    GcuProp *first, *second;
    int tick, delay, unk9c, active, unka4;
    GunProp *prop;
    GunFlashChr *hand;
    int fired, player;
} ReloadView;

int gunBothHandsActive(GunHand *g);
void updateShotgunReload(ReloadView *view, GunFlashChr *hand);
GcuProp *propNew(int model, float x, float y, float z, float w);

/**
 * Starts a reload of a hand. It plays the reload sound and sets the view state. The shotgun style
 * gun also creates two shell props. When there is no ammo left and the reload was not manual, it
 * switches combo.
 *
 * @param chr Character that owns the guns.
 * @param hand Hand to reload.
 * @param view Gun view state.
 * @param manual Nonzero when the player asked for the reload.
 * @param left Nonzero when this is the left hand.
 */
void gunReload(GunChr *chr, GunFlashChr *hand, ReloadView *view, int manual, int left) {
    int ammo = guns[hand->type].ammotype;
    if (view->delay != -1 && view->delay <= guns[hand->type].delay) return;
    if (guns[hand->type].clipsize == -1) {
        if (view->active) {
            if (chr->ammo[ammo]) {
                view->state = 7;
                view->timer = 0;
                if (hand->type == 8) {
                    soundStart(215, 0);
                    return;
                }
                soundStart(138, 0);
                return;
            }
            if (!manual) {
                changeToComboWithAmmo((GunHand *)chr);
                return;
            }
        }
    } else if (guns[hand->type].clipsize) {
        if (!chr->ammo[ammo]) {
            int empty = 0;
            if (gunBothHandsActive((GunHand *)chr)) {
                empty = (left ? chr->right.clip[ammo] : chr->left.clip[ammo]) <= 0;
            }
            if (!manual && (!gunBothHandsActive((GunHand *)chr) || empty)) {
                changeToComboWithAmmo((GunHand *)chr);
                return;
            }
        } else if (gunReloadCore(chr, hand, view) && view) {
            if (hand->type == 24) {
                view->state = 9;
                view->first = propNew(222, 0.0f, 0.0f, 0.0f, 0.0f);
                view->first->unk88 = view->first->unk8c = 2;
                view->first->room = currentplayer->index + 201;
                view->first->flags |= 0x40000000;
                view->second = propNew(222, 0.0f, 0.0f, 0.0f, 0.0f);
                view->second->unk88 = view->second->unk8c = 2;
                view->second->room = currentplayer->index + 201;
                view->second->flags |= 0x40000000;
                updateShotgunReload(view, hand);
            } else {
                view->state = 7;
            }
            view->timer = 0;
            soundStart(138, 0);
        }
    }
}
/**
 * Plays the shot sound of a hand and its echo. Nothing plays while the game is paused. The
 * alternate shot sound is used when the matching cheat is on.
 *
 * @param hand Hand that fired.
 * @param right Nonzero to use the right gun data.
 * @param position Sound position, or null for a flat sound.
 */
void gunFireSfx(GunFlashChr *hand, int right, float *position) {
    GunHandInfo *info;
    int shot;
    int echo;

    if (right == 0) {
        info = &gunSoundInfo[hand->type].left;
    } else {
        info = &gunSoundInfo[hand->type].right;
    }
    shot = (allowedcheats & selectedcheats & unlockedcheats & 0x20)
        ? info->alternateShot : info->shot;
    echo = info->echo;
    if (updateframesi > 0) {
        if (shot >= 0) {
            soundStart(shot, position);
        }
        if (echo >= 0) {
            soundDelayStartEx(echo, position, 40, 0);
        }
    }
}
typedef struct { int pad[16]; FuseOb *prop; int pad44[4]; float a[3], b[3]; } CaseHand;
typedef struct { int pad[3]; FuseOb *prop; int pad10[3]; float a[3], b[3], pad34[4], offset[3]; int pad50[23]; CaseHand *hand; int padb0, player; } CaseView;
typedef struct { int pad[86]; int left, right; } CaseGun;
void *memset(void *, int, unsigned int);
void matrixTrans(float *, float, float, float);
void matrixTransRotY(float *m, float x, float y, float z, float ry);
void matrixTransRotZXY(float *m, float x, float y, float z, float rx, float ry, float rz);
void sceVu0MulMatrix(float *out, float *a, void *b);
void matrixVecRotAligned(float *, float *);
void matrixVecMul(float *, float *);
void addCartridge(int, int, int, CaseHand *, CaseView *, CaseGun *, GunChr *);

/**
 * Works out the barrel points of the first person view and hand models and spawns a shell casing
 * when the mode has one.
 *
 * @param v First person view data.
 * @param hand Hand model data. Its barrel points are updated.
 * @param gun Gun data with the vertex indexes.
 * @param mode Fire mode data. Index 1 is the casing type, or -1 for none.
 */
void fireCartridges(CaseView *v, CaseHand *hand, CaseGun *gun, int *mode) {
    float m[16], out[16], offset[3], pos[3], zero[3];
    GunChr *chr;
    float *p;
    FuseOb *prop;
    FuseSeg *seg;
    int *base;
    int stride;
    memset(zero, 0, sizeof(zero));
    if (!v || !v->hand || !v->hand->prop || !v->hand->prop->segs ||
        !v->hand->prop->segs[0] || !v->prop || !v->prop->segs) return;
    prop = hand->prop;
    chr = currentplayer->prop->chr;
    p = zero;
    pos[0] = prop->pos[0] + v->offset[0];
    pos[1] = prop->pos[1] + v->offset[1];
    pos[2] = prop->pos[2] + v->offset[2];
    matrixTransRotY(m, pos[0], pos[1], pos[2], prop->ry * 3.1415927f / 180.0f);
    stride = sizeof(FuseSeg);
    
    sceVu0MulMatrix(out, m, prop->segs[1]);
    matrixTrans(m, p[0], p[1], p[2]);
    sceVu0MulMatrix(out, out, m);
    hand->a[0] = out[12];
    hand->a[1] = out[13];
    hand->a[2] = out[14];
    matrixTransRotY(m, pos[0], pos[1], pos[2], prop->ry * 3.1415927f / 180.0f);
    sceVu0MulMatrix(out, m, prop->segs[1]);
    matrixTrans(m, p[0], p[1], p[2]);
    sceVu0MulMatrix(out, out, m);
    hand->b[0] = out[12];
    hand->b[1] = out[13];
    hand->b[2] = out[14];
    prop = v->prop;
    base = prop->segs[0];
    seg = (FuseSeg *)((char *)base - *base * stride);
    if (gun->left >= 0) p = seg->verts + gun->left * 3;
    offset[0] = p[0];
    offset[1] = p[1];
    offset[2] = p[2];
    matrixTransRotZXY(m, pos[0], pos[1], pos[2], prop->rx * 3.1415927f / 180.0f, prop->ry * 3.1415927f / 180.0f, prop->rz * 3.1415927f / 180.0f);
    matrixVecRotAligned(m, offset);
    v->a[0] = offset[0] + prop->pos[0];
    v->a[1] = offset[1] + prop->pos[1];
    v->a[2] = offset[2] + prop->pos[2];
    matrixVecMul(((float **)currentplayer)[443], v->a);
    if (gun->right >= 0) p = seg->verts + gun->right * 3;
    else p = zero;
    offset[0] = p[0];
    offset[1] = p[1];
    offset[2] = p[2];
    matrixTransRotZXY(m, pos[0], pos[1], pos[2], v->prop->rx * 3.1415927f / 180.0f, v->prop->ry * 3.1415927f / 180.0f, v->prop->rz * 3.1415927f / 180.0f);
    matrixVecRotAligned(m, offset);
    v->b[0] = offset[0] + prop->pos[0];
    v->b[1] = offset[1] + prop->pos[1];
    v->b[2] = offset[2] + prop->pos[2];
    matrixVecMul(((float **)currentplayer)[443], v->b);
    if (mode[1] != -1 && gun->left >= 0)
        addCartridge(v->player, 0, mode[1], hand, v, gun, chr);
}
/**
 * Turns on the muzzle flash object of a hand.
 *
 * @param c Hand that fired.
 */
void chrMuzzleFlash(GunFlashChr *c) {
    c->info->ob->flags |= 1;
}

typedef struct {
    int pad[85], muzzle, pad158[4], sparks, pivot, pad170[4], part, tail[3];
} ShotGun;
typedef struct {
    int state;
    float timer;
    int pad;
    FuseOb *model;
    float pos[3], pad1c[6];
    int mode, empty;
    float distance, pad40, offset[3], recoil, pad54[2], shake[3], impulse[3], shakeTime, flash;
    int pad7c[8], sent, active, unka4;
    GcuProp *prop;
    GunFlashChr *hand;
    int fired, player, count;
    float duration;
} ShotView;
typedef struct { float xyz[3]; } ShotVector;
unsigned int newrnd(void);
float sqrtf(float);
void matrixRotZXY(float *, float, float, float);
void matrixVecRot(float *, float *);
void matrixVecMulAligned(float *, float *);
int *particleNewGunSparks(int, float *, float *);
void particleSetViewmask(int *, int);
void StatsAdd(int, int, float);
void StatsAddGun(int, int, int, float);
void playerShot(GcuProp *, GunFlashChr *, ShotView *, int, float *, int, int, int) __asm__("gunFire");

/**
 * Fires the local player's shot. It spins the muzzle model, sets recoil, shake and flash, finds
 * the muzzle position, spawns sparks and fires one to six bullets with random spread. It then
 * ejects a casing, plays the sound and sets the follow up state.
 *
 * @param view Gun view state of the firing hand.
 * @note Quirk: the shot function is bound to the gun fire symbol by an asm name.
 */
void playerFireShots(ReloadView *view) {
    ShotView *v = (ShotView *)view;
    float vel[3], zero[3], point[3], rot[16], m[16], out[16], pos[3], offset[3];
    GunFlashChr *hand;
    FuseOb *prop, *model;
    GunChr *chr;
    ShotGun *gun;
    ShotMode *info;
    FuseSeg *seg;
    int *base;
    float *p;
    int type, count, i;
    memset(zero, 0, sizeof(zero));
    if (!v || !v->hand || !v->hand->info || !((FuseOb *)v->hand->info)->segs ||
        !((FuseOb *)v->hand->info)->segs[0] || !v->model || !v->model->segs) return;
    hand = v->hand;
    prop = (FuseOb *)hand->info;
    gun = (ShotGun *)&guns[hand->type];
    chr = currentplayer->prop->chr;
    base = prop->segs[0];
    info = (ShotMode *)((char *)gun + (!v->mode ? 52 : 188));
    seg = (FuseSeg *)base - *base;
    ((GunFlashOb *)v->model->segs)->flags |= 1;
    if (gun->pivot >= 0 && gun->part >= 0) {
        float tmp[16], *mat, *p;
        int *base;
        float angle = newrnd() * (1.0f / 4294967296.0f) * 360;
        if (v->hand->type == 1 || v->hand->type == 19)
            angle = newrnd() % 6 * 60.0f + (newrnd() * (1.0f / 4294967296.0f) - 0.5f) * 5;
        base = v->model->segs[0];
        p = ((FuseSeg *)base - *base)->verts + gun->pivot * 3;
        mat = (float *)v->model->segs[1] + gun->part * 16;
        matrixTrans(mat, p[0], p[1], p[2]);
        matrixRotZXY(tmp, 0, 0, angle * 3.1415927f / 180.0f);
        sceVu0MulMatrix(mat, mat, tmp);
        matrixTrans(tmp, -p[0], -p[1], -p[2]);
        sceVu0MulMatrix(mat, mat, tmp);
    }
    chrMuzzleFlash(hand);
    if (hand->type == 11 || hand->type == 13) {
        if (!v->count) ((GunFlashOb *)v->model->segs)->flags &= ~2;
        else ((GunFlashOb *)v->model->segs)->flags &= ~(2 << (8 - v->count));
    }
    v->count++;
    v->offset[0] = 0;
    v->offset[1] = 0;
    v->offset[2] = info->offset;
    v->distance = info->offset * -200 * info->scale;
    v->recoil = info->recoil;
    v->flash = 1;
    if (v->shakeTime < 0.05f) {
        v->shake[0] = 0;
        v->shake[1] = 0;
        v->shake[2] = 0;
        v->impulse[0] = (newrnd() * (1.0f / 4294967296.0f) - 0.5) * 2 * info->shake;
        v->impulse[1] = (newrnd() * (1.0f / 4294967296.0f) - 0.5) * 2 * info->shake;
        v->impulse[2] = newrnd() * (1.0f / 4294967296.0f) * 0.7f * info->shake;
        v->shakeTime = 1;
    }
    v->duration = info->duration;
    matrixRotZXY(rot, prop->rx * 3.1415927f / 180.0f, prop->ry * 3.1415927f / 180.0f, prop->rz * 3.1415927f / 180.0f);
    offset[0] = v->offset[0];
    offset[1] = v->offset[1];
    offset[2] = v->offset[2];
    matrixVecRot(rot, offset);
    pos[0] = prop->pos[0] + offset[0];
    pos[1] = prop->pos[1] + offset[1];
    pos[2] = prop->pos[2] + offset[2];
    p = zero;
    if (seg->count > 0) p = seg->verts;
    point[0] = p[0];
    point[1] = p[1];
    point[2] = p[2];
    matrixTransRotY(m, prop->pos[0], prop->pos[1], prop->pos[2], prop->ry * 3.1415927f / 180.0f);
    sceVu0MulMatrix(out, m, prop->segs[1]);
    matrixTrans(m, p[0], p[1], p[2]);
    sceVu0MulMatrix(out, out, m);
    ((float *)hand)[18] = out[12];
    ((float *)hand)[19] = out[13];
    ((float *)hand)[20] = out[14];
    model = v->model;
    base = model->segs[0];
    seg = (FuseSeg *)base - *base;
    if (gun->muzzle >= 0) p = seg->verts + gun->muzzle * 3;
    else p = zero;
    point[0] = p[0];
    point[1] = p[1];
    point[2] = p[2];
    matrixTransRotZXY(m, model->pos[0], model->pos[1], model->pos[2], model->rx * 3.1415927f / 180.0f, model->ry * 3.1415927f / 180.0f, model->rz * 3.1415927f / 180.0f);
    matrixVecMul(m, point);
    v->pos[0] = point[0];
    v->pos[1] = point[1];
    v->pos[2] = point[2];
    matrixVecMul(((float **)currentplayer)[443], v->pos);
    if (gun->sparks >= 0) {
        ShotVector delta;
        int *particle;
        delta = (ShotVector){{v->prop->localPos[0] - ((float *)v->prop)[28],
                              v->prop->localPos[1] - ((float *)v->prop)[29],
                              v->prop->localPos[2] - ((float *)v->prop)[30]}};
        p = seg->verts + gun->sparks * 3;
        point[0] = p[0];
        point[1] = p[1];
        point[2] = p[2];
        matrixTransRotZXY(m, pos[0], pos[1], pos[2], v->model->rx * 3.1415927f / 180.0f, v->model->ry * 3.1415927f / 180.0f, v->model->rz * 3.1415927f / 180.0f);
        matrixVecRotAligned(m, point);
        point[0] += model->pos[0];
        point[1] += model->pos[1];
        point[2] += model->pos[2];
        matrixVecMulAligned(((float **)currentplayer)[443], point);
        particle = particleNewGunSparks(0, point, delta.xyz);
        particleSetViewmask(particle, 1 << currentplayer->index);
    }
    type = info->type;
    if (type == 4) count = 6;
    else count = type == 9 ? 3 : 1;
    StatsAdd(8, v->player, count);
    StatsAddGun(0, v->player, chr->combo, count);
    for (i = 0; i < count; i++) {
        float x = (newrnd() * (1.0f / 4294967296.0f) * 2 - 1) * info->spread;
        float y = (newrnd() * (1.0f / 4294967296.0f) * 2 - 1) * info->spread;
        int full;
        if ((currentplayer->viewFlags & 2) && count == 1) {
            x *= 0.1f;
            y *= 0.1f;
        }
        if (((int *)currentplayer)[207]) {
            float inv;
            vel[0] = ((float *)currentplayer)[208] - v->pos[0];
            vel[1] = ((float *)currentplayer)[209] - v->pos[1];
            vel[2] = ((float *)currentplayer)[210] - v->pos[2];
            inv = 1.0f / sqrtf(vel[0] * vel[0] + vel[1] * vel[1] + vel[2] * vel[2]);
            vel[0] = (vel[0] * inv + x * ((float *)currentplayer)[60] + y * ((float *)currentplayer)[57]) * info->speed;
            vel[1] = (vel[1] * inv + x * ((float *)currentplayer)[61] + y * ((float *)currentplayer)[58]) * info->speed;
            vel[2] = (vel[2] * inv + x * ((float *)currentplayer)[62] + y * ((float *)currentplayer)[59]) * info->speed;
        } else {
            vel[0] = (((float *)chr)[744] + x * ((float *)currentplayer)[60] + y * ((float *)currentplayer)[57]) * info->speed;
            vel[1] = (((float *)chr)[745] + x * ((float *)currentplayer)[61] + y * ((float *)currentplayer)[58]) * info->speed;
            vel[2] = (((float *)chr)[746] + x * ((float *)currentplayer)[62] + y * ((float *)currentplayer)[59]) * info->speed;
        }
        full = 0;
        if (type != 4 || i < 2) full = 1;
        playerShot(v->prop, v->hand, v, v->mode, vel, v->fired, v->player, full);
    }
    if (hand->type != 20) fireCartridges((CaseView *)v, (CaseHand *)hand, (CaseGun *)gun, (int *)info);
    if (!(hand->type == 18 && v->state == 17 && !v->mode && v->timer > 1.7f))
        gunFireSfx(hand, v->mode, 0);
    v->sent = 1;
    ((int *)chr)[677] |= 16;
    ((int *)currentplayer)[198] = 60;
    if ((unsigned)(hand->type - 14) < 4 || hand->type == 25) {
        v->state = 5;
        v->timer = 0.4f;
    }
    if (hand->type == 18) {
        v->state = 18;
        v->timer = 0.4f;
    }
}

typedef struct {
    int pad[9], cost, altCost, pad2c[7];
    float recoil, pad4c, speed, pad54[6], kick;
    int pad70[6];
} FireMode;
void gunDetonateRemoteMines(GunChr *);

/**
 * Handles a fire request from the local player. It checks the clip and reserve, plays the empty
 * click, starts a reload when needed, takes the ammo cost and starts the shot. The mine trigger
 * mode detonates remote mines instead.
 *
 * @param hand Hand that fires.
 * @param view Gun view state.
 * @param mode Fire mode, 0 for primary or 1 for secondary.
 * @param alt Nonzero for the alternate cost.
 * @param left Nonzero when this is the left hand.
 */
void gunPlayerFire(GunFlashChr *hand, ReloadView *view, int mode, int alt, int left) {
    GunChr *chr = currentplayer->prop->chr;
    GunInfo *gun = &guns[hand->type];
    FireMode *info = (FireMode *)((char *)gun + (!mode ? 52 : 188));
    int ammo = gun->ammotype;
    int count;
    if (updateframesi <= 0) return;
    if (hand->type == 15 && mode == 1) {
        gunDetonateRemoteMines(chr);
        return;
    }
    view->delay = 0;
    view->active = 1;
    view->mode = mode;
    view->empty = alt;
    view->unka4 = 0;
    count = alt ? info->altCost : info->cost;
    if (hand->clip[ammo] < count && gun->clipsize > 0) {
        view->delay = -1;
        if (alt || chr->ammo[ammo] < count) {
            view->empty = 1;
            if (hand->type != 8 && hand->type != 11 && hand->type != 13) view->recoil = info->recoil * 0.4f;
            if (hand->type == 23 || hand->type == 9) view->kick = info->kick;
            if (view->tick >= 6) {
                soundStart(187, 0);
                view->tick = 0;
            }
        } else {
            gunReload(chr, hand, view, 1, left);
            return;
        }
    } else if (gun->clipsize <= 0 && chr->ammo[ammo] < count) {
        if (chr->ammo[ammo] <= 0) {
            view->active = 0;
            changeToComboWithAmmo((GunHand *)chr);
        } else {
            if (view->tick >= 6) {
                soundStart(187, 0);
                view->tick = 0;
            }
            view->active = 0;
        }
        return;
    } else {
        if (!(allowedcheats & selectedcheats & unlockedcheats & 8) && !(curgameparms[20] & 128)) {
            if (gun->clipsize > 0) hand->clip[ammo] -= count;
            else chr->ammo[ammo] -= count;
        }
        view->tick = 0;
        hand->unk44 = 0;
        view->fired = 1;
        view->prop = currentplayer->prop;
        view->speed = info->speed;
        view->player = currentplayer->index;
        view->unk9c = 0;
        view->hand = hand;
        if (hand->type == 18 && mode == 0) {
            view->state = 15;
            view->timer = 0;
        } else if (gun->shotDelay <= 0) {
            playerFireShots(view);
        }
    }
    if (gun->flag) view->flag = 1;
}

typedef struct ChrShotProp ChrShotProp;
typedef struct {
    int index, pad, kind, padc[694];
    ChrShotProp *target;
    int padae8[4];
    float origin[3], padb04[4], miss, padb18[31], spread, padb98[2], aim[3];
} ChrShooter;
typedef struct {
    int *base;
    float (*parts)[16];
    int pad[21], *bones;
} ChrShotModel;
struct ChrShotProp {
    int pad[2], kind, room, flags, pad14[3];
    ChrShotModel *model;
    int pad24[3];
    float pos[3], pad3c[4], ry, pad50[68];
    ChrShooter *chr;
    int pad164[38];
    float center[3];
};
extern int df, offscreenshots, propershots;
int curAnim(ChrShotProp *, int);
int moveFindRoom(float *, float, float);
double sqrt(double);
double shotSqrt(double) __asm__("sqrt");
double fptodp(float);
void propDamage(ChrShotProp *, ChrShotProp *, float *, int, int, int, int, int, float);
void chrShot(ChrShotProp *, GunFlashChr *, int, int, float *, int, int, int) __asm__("gunFire");
#define SHOT_LEN2(a) ((a)[0] * (a)[0] + (a)[1] * (a)[1] + (a)[2] * (a)[2])
#define SHOT_SCALE(a) \
    do { \
        register float inv asm("$f5"); \
        inv = 1.0 / sqrt(SHOT_LEN2(a)); \
        (a)[0] *= inv; \
        (a)[1] *= inv; \
        (a)[2] *= inv; \
    } while (0)
/* All three editions share the rounded upper half of %hi(guns).
 * Keep the load in the branch delay slot and relocate the low half below. */
#define GUN_TABLE_HIGH ((GunInfo *)0x360000)
#define SHOT_RAND (newrnd() * (1.0f / 4294967296.0f))

/**
 * Fires a gun for a computer character at its target. It builds the muzzle position from the
 * model, applies accuracy by difficulty and distance and sends the shots, or deals damage directly
 * when the target is far and off screen.
 *
 * @param prop Character prop that fires.
 * @param hand Hand that fires.
 * @param mode Fire mode, 0 or 1.
 * @note Quirk: several floats are pinned to registers and the gun table high half is a fixed
 *     constant to keep the original codegen.
 */
void gunChrFire(ChrShotProp *prop, GunFlashChr *hand, int mode) {
    float vel[3], delta[3], pos[3], bone[16], m[16], out[16], zero[3];
    ChrShooter *chr;
    ChrShotProp *target, *model;
    register ChrShotProp *other asm("$5");
    GunInfo *tableHigh;
    ShotMode *info;
    register ShotMode *damage asm("$18");
    FuseSeg *seg;
    int *base;
    float *point;
    register float dx asm("$f1");
    register float dz asm("$f0");
    float dist;
    int count, i;
    point = zero;
    memset(point, 0, sizeof(zero));
    chr = prop->chr;
    df = 0;
    target = chr->target;
    other = target;
    if (!target || !prop->room || updateframesi <= 0) return;
    switch (target->kind) {
    case 8:
        {
            register float tx asm("$f0");
            if (target->chr->index >= lvnumplayers && ((target->flags & 128) || !(target->flags & 0xf000000))) {
                float scale;
                pos[0] = target->pos[0];
                pos[1] = target->pos[1] + 1.4f;
                pos[2] = target->pos[2];
                {
                    register int id asm("$2") = hand->type;
                    register GunInfo *g asm("$2") = &guns[id];
                    damage = (ShotMode *)((char *)g + (!mode ? 52 : 188));
                }
                if (damage->type == 4)
                    count = 6;
                else
                    count = damage->type == 9 ? 3 : 1;
                if (curgameparms[18] == 7) {
                    hand->unk44 = 0;
                    return;
                }
                switch (((unsigned char *)curgameparms)[49 + chr->index]) {
                case 0:
                    scale = 0.25f;
                    break;
                case 1:
                    scale = 0.75f;
                    break;
                case 2:
                    scale = 1.05f;
                    break;
                case 3:
                    scale = 1.75f;
                    break;
                default:
                    scale = 2.25f;
                    break;
                }
                for (i = 0; i < count; i++) {
                    propDamage(chr->target, prop, pos, -1, 0, 0, 0, 0,
                               ((float *)damage)[5] * scale * (1 - chr->miss));
                    offscreenshots++;
                }
                hand->unk44 = (int)curgameparms[27] / 40.0f * 8 * SHOT_RAND;
                return;
            }
            tx = target->pos[0];
            dx = prop->pos[0] - tx;
        }
        dz = prop->pos[2] - target->pos[2];
        dist = dx * dx + dz * dz;
        if ((hand->type == 8 || hand->type == 11 || hand->type == 13 || hand->type == 25 ||
             (unsigned)(hand->type - 14) < 5) &&
            target->pos[1] < prop->pos[1] - 0.1f && dist > 25) {
            pos[0] = other->pos[0];
            pos[1] = other->pos[1] + 0.4f;
            pos[2] = other->pos[2];
        } else {
            matrixTransRotY(m, target->pos[0], target->pos[1], target->pos[2],
                            target->ry * 3.1415927f / 180.0f);
            sceVu0MulMatrix(bone, m, chr->target->model->parts[chr->target->model->bones[5]]);
            pos[0] = bone[12];
            pos[1] = bone[13] - 0.2f;
            pos[2] = bone[14];
        }
        break;
    case 1:
        pos[0] = target->pos[0] + target->center[0];
        pos[1] = target->pos[1] + target->center[1];
        pos[2] = target->pos[2] + target->center[2];
        break;
    case 256:
        pos[0] = target->pos[0];
        pos[1] = target->pos[1] + 0.5f;
        pos[2] = target->pos[2];
        break;
    }
    if (chr->kind == 3) {
        model = prop;
        base = model->model->base;
        seg = (FuseSeg *)base - *base;
        tableHigh = GUN_TABLE_HIGH;
        if (++df >= seg->count) df = 0;
    } else if (chr->kind == 2) {
        if (prop->flags & 128) return;
        matrixTransRotY(m, prop->pos[0], prop->pos[1], prop->pos[2], prop->ry * 3.1415927f / 180.0f);
        sceVu0MulMatrix(bone, m, prop->model->parts[prop->model->bones[7]]);
        {
            float d0;
            float d1;
            float d2;
            float m0 = bone[12];
            float m1 = bone[13];
            float m2 = bone[14];
            d0 = pos[0] - m0;
            d1 = pos[1] - m1;
            d2 = pos[2] - m2;
            hand->muzzle[0] = m0;
            hand->muzzle[2] = m2;
            hand->muzzle[1] = m1;
            delta[0] = d0;
            delta[1] = d1;
            delta[2] = d2;
            fptodp(d0 * d0 + d1 * d1 + d2 * d2);
        }
        SHOT_SCALE(delta);
        chr->aim[0] = delta[0] + SHOT_RAND * 0.02f - 0.01f;
        chr->aim[1] = delta[1] + SHOT_RAND * 0.02f - 0.01f;
        chr->aim[2] = delta[2] + SHOT_RAND * 0.02f - 0.01f;
        chrShot(prop, hand, 0, 0, chr->aim, 2, chr->index, 1);
        gunFireSfx(hand, 0, prop->pos);
        return;
    } else {
        model = (ChrShotProp *)hand->info;
        tableHigh = GUN_TABLE_HIGH;
        base = model->model->base;
        seg = (FuseSeg *)base - *base;
    }
    hand->unk44 = 0;
    chrMuzzleFlash(hand);
    if (df < seg->count) point = ((float(*)[3])seg->verts)[df];
    if ((prop->flags & 0xf000000)
#ifndef VERSION_US_1_1
        && model->model->parts
#endif
    ) {
        matrixTransRotY(m, model->pos[0], model->pos[1], model->pos[2], model->ry * 3.1415927f / 180.0f);
        sceVu0MulMatrix(out, m, model->model->parts);
        matrixTrans(m, point[0], point[1], point[2]);
        sceVu0MulMatrix(out, out, m);
        hand->muzzle[0] = out[12];
        hand->muzzle[1] = out[13];
        hand->muzzle[2] = out[14];
        vel[0] = out[8];
        vel[1] = out[9];
        vel[2] = out[10];
    } else {
        prop->room = moveFindRoom(chr->origin, 1.8f, ((float *)currentplayer)[33]);
        if (!prop->room) return;
        hand->muzzle[0] = chr->origin[0];
        hand->muzzle[1] = chr->origin[1];
        hand->muzzle[2] = chr->origin[2];
        {
            float d0;
            float d1;
            float d2;
            ChrShotProp *aim = chr->target;
            register float tx asm("$f12") = aim->pos[0];
            float sx = prop->pos[0];
            d0 = tx - sx;
            vel[0] = d0;
            d1 = aim->pos[1] - prop->pos[1];
            vel[1] = d1;
            d2 = aim->pos[2] - prop->pos[2];
            vel[2] = d2;
            fptodp(d0 * d0 + d1 * d1 + d2 * d2);
        }
        {
            register float inv asm("$f5");
            inv = 1.0 / shotSqrt(SHOT_LEN2(vel));
            vel[0] *= inv;
            vel[1] *= inv;
            vel[2] *= inv;
        }
    }
    {
        register float d0 asm("$f12");
        register float m0 asm("$f0") = hand->muzzle[0];
        float p0 = pos[0];
        register float d1 asm("$f1");
        register float m1 asm("$f3") = hand->muzzle[1];
        register float p1 asm("$f1") = pos[1];
        register float d2 asm("$f2");
        float m2;
        register float xx asm("$f12");
        register float yy asm("$f1");
        register float zz asm("$f0");
        register float p2 asm("$f2") = pos[2];
        d0 = p0 - m0;
        d1 = p1 - m1;
        m2 = hand->muzzle[2];
        d2 = p2 - m2;
        delta[0] = d0;
        delta[1] = d1;
        delta[2] = d2;
        xx = d0 * d0;
        yy = d1 * d1;
        zz = d2 * d2;
        xx += yy;
        fptodp(xx + zz);
    }
    {
        register float inv asm("$f5");
        register float first asm("$f1");
        register float second asm("$f0");
        register float third asm("$f2");
        inv = 1.0 / shotSqrt(SHOT_LEN2(delta));
        first = delta[0] * inv;
        second = delta[1] * inv;
        third = delta[2] * inv;
        delta[0] = first;
        delta[1] = second;
        delta[2] = third;
    }
    {
        register float dx asm("$f0");
        {
            float x1 = prop->pos[0];
            float x2 = chr->target->pos[0];
            __asm__("sub.s %0,%1,%2" : "=&f"(dx) : "f"(x1), "f"(x2));
        }
        /* The original uses the X component for all three terms. */
        dist = sqrtf(dx * dx + dx * dx + dx * dx);
    }
#ifndef VERSION_US_1_1
    if (curAnim(prop, 449) || curAnim(prop, 477) || curAnim(prop, 478)) {
        chr->aim[0] = vel[0];
        chr->aim[1] = delta[1];
        chr->aim[2] = vel[2];
        if (chr->aim[1] < -0.05f && (curAnim(prop, 477) || curAnim(prop, 478))) chr->aim[1] = -0.05f;
    } else
#endif
    if (vel[0] * delta[0] + vel[1] * delta[1] + vel[2] * delta[2] > 0.98f || dist < 2.5f) {
        chr->aim[0] = delta[0];
        chr->aim[1] = delta[1];
        chr->aim[2] = delta[2];
    } else
        return;
    vel[0] = chr->aim[0];
    vel[1] = chr->aim[1];
    vel[2] = chr->aim[2];
    {
        register GunInfo *table asm("$4");
        register GunInfo *gun asm("$3");
        register int idx asm("$3") = hand->type;
        __asm__("addiu %0,%1,%%lo(guns)" : "=r"(table) : "r"(tableHigh));
        gun = (GunInfo *)(idx * sizeof(GunInfo) + (unsigned)table);
        info = &gun->modes[0].shot;
    }
    count = info->type == 4 ? 3 : 1;
    for (i = 0; i < count; i++) {
        float x = (SHOT_RAND * 2 - 1) * (info->spread + chr->spread);
        float y = (SHOT_RAND * 2 - 1) * (info->spread + chr->spread);
        register float inv asm("$f5");
        if (!i)
            inv = 1;
        else
            inv = 1.0f / sqrtf(SHOT_LEN2(vel));
        {
            register float v0 asm("$f2") = vel[0] * inv;
            register float v1 asm("$f1") = vel[1] * inv;
            register float v2 asm("$f3") = vel[2] * inv;
            register float speed asm("$f4") = info->speed;
            v0 = (v0 + x * v2) * speed;
            vel[0] = v0;
            vel[1] = (v1 + y) * speed;
            {
                register float prod asm("$f0") = v0 * inv;
                vel[2] = (v2 - x * prod) * speed;
            }
        }
        chrShot(prop, hand, 0, 0, vel, 2, chr->index, 1);
        propershots++;
    }
    gunFireSfx(hand, 0, prop->pos);
}
#undef SHOT_RAND
#undef GUN_TABLE_HIGH
#undef SHOT_SCALE
#undef SHOT_LEN2

typedef struct {
    int index;
    unsigned char pad[3];
    signed char count;
    int rest[16];
    float (*points)[3];
    int end;
} RemoteSegment;
typedef struct {
    RemoteSegment *segment;
    float (*matrix)[16];
    unsigned char pad[284];
    unsigned short flags;
} RemoteModel;
typedef struct {
    int pad[57];
    float up[3], side[3];
    int more[144];
    int tracking;
    float target[3];
} RemotePlayer;
typedef struct { int pad[89]; RemotePlayer *player; } RemoteOwner;
typedef struct {
    int pad[24];
    RemoteOwner *owner;
    int unused, part;
    int more[4];
    float pulse[2], spare, active;
} RemoteState;
typedef struct {
    int pad, type, unused[6];
    RemoteModel *model;
    int more[3];
    float pos[3], spare[4], angle;
    int tail[68];
    RemoteState *state;
} RemoteProp;
unsigned int newrnd(void);
float sqrtf(float);
void StatsAdd(int, int, float);
void remoteShot(RemoteProp *, GunFlashChr *, int, int, float *, int, int, int) __asm__("gunFire");

/**
 * Fires a gun for a character seen from another player's view. It builds the muzzle position from
 * the model and sends the shot.
 *
 * @param prop Character prop that fires.
 * @param hand Hand that fires.
 * @param right Nonzero for the right hand.
 * @param repeat Repeat count of the burst.
 * @param kind Fire kind.
 * @param player Player index of the shooter.
 */
void gunRemoteFire(RemoteProp *prop, GunFlashChr *hand, int right, int repeat, int kind, int player) {
    float vel[3], m[16], out[16], zero[3];
    RemoteModel *model;
    register RemoteModel *other asm("$11");
    RemoteSegment *seg;
    RemoteMode *info;
    RemoteState *state;
    GunInfo *gun;
    float *point;
    int part;
    memset(zero, 0, sizeof(zero));
    model = prop->model;
    gun = &guns[hand->type];
    {
        register RemoteSegment *s asm("$7") = model->segment;
        seg = s - s->index;
    }
    other = model;
    state = prop->state;
    hand->clip[gun->ammotype] = gun->clipsize ? gun->clipsize : 1;
    info = &gun->modes[1].remote;
    if (!right) info = &gun->modes[0].remote;
    if (updateframesi <= 0) return;
    {
        register int elapsed asm("$2") = hand->unk44;
        register int delay asm("$3") = repeat ? info->delay[1] : info->delay[0];
        if (elapsed < delay) return;
    }
    if (prop->type == 425) {
        part = 3;
        model->flags &= ~3;
        __asm__("" : "+r"(other));
        {
            register unsigned int flags asm("$7") = model->flags;
            register int value asm("$2");
            if (!state->part)
                value = flags | 2;
            else
                value = flags | 1;
            other->flags = value;
        }
        if (!state->part)
            state->pulse[0] = 0.8f;
        else
            state->pulse[1] = 0.8f;
        point = seg->points[state->part + 1];
        state->active = 1;
        if (++state->part >= 2) state->part = 0;
    } else {
        part = 1;
        model->flags |= 1;
        point = zero;
        if (seg->count > 0) point = seg->points[0];
    }
    __asm__("" : : "r"(hand));
    hand->unk44 = 0;
    matrixTransRotY(m, prop->pos[0], prop->pos[1], prop->pos[2], prop->angle * 3.1415927f / 180.0f);
    sceVu0MulMatrix(out, m, prop->model->matrix);
    sceVu0MulMatrix(out, out, prop->model->matrix[part]);
    matrixTrans(m, point[0], point[1], point[2]);
    sceVu0MulMatrix(out, out, m);
    ((float *)hand)[18] = out[12];
    ((float *)hand)[19] = out[13];
    ((float *)hand)[20] = out[14];
    if (prop->type == 425 && state->owner->player) {
        RemotePlayer *p = state->owner->player;
        float x = (newrnd() * (1.0f / 4294967296.0f) * 2 - 1) * info->spread;
        float y = (newrnd() * (1.0f / 4294967296.0f) * 2 - 1) * info->spread;
        float inv;
        if (p->tracking) {
            vel[0] = p->target[0] - ((float *)hand)[18];
            vel[1] = p->target[1] - ((float *)hand)[19];
            vel[2] = p->target[2] - ((float *)hand)[20];
        } else {
            vel[0] = out[8];
            vel[1] = out[9];
            vel[2] = out[10];
        }
        inv = 1.0f / sqrtf(vel[0] * vel[0] + vel[1] * vel[1] + vel[2] * vel[2]);
        vel[0] = (vel[0] * inv + x * p->side[0] + y * p->up[0]) * info->speed;
        vel[1] = (vel[1] * inv + x * p->side[1] + y * p->up[1]) * info->speed;
        vel[2] = (vel[2] * inv + x * p->side[2] + y * p->up[2]) * info->speed;
    } else {
        vel[0] = out[8];
        vel[1] = out[9];
        vel[2] = out[10];
    }
    if (prop->type == 425) {
        StatsAdd(8, player, 1.0f);
        StatsAdd(62, player, 1.0f);
    }
    remoteShot(prop, hand, 0, right, vel, kind, player, 1);
    gunFireSfx(hand, right, prop->pos);
}

typedef struct {
    int type;
    unsigned char pad4[68];
    float pos[3];
    unsigned char pad54[28];
} NtgShot;

typedef struct {
    unsigned char pad0[24];
    int part;
} NtgModel;

typedef struct {
    unsigned char pad0[4];
    unsigned char *mtx;
    unsigned char pad8[84];
    NtgModel *model;
} NtgOb;

typedef struct {
    int gun;
} NtgChr;

typedef struct {
    unsigned char pad0[12];
    int room;
    unsigned int flags;
    unsigned char pad14[12];
    NtgOb *ob;
    unsigned char pad24[12];
    float pos[3];
    unsigned char pad3c[16];
    float ry;
    unsigned char pad50[272];
    NtgChr *chr;
} NtgProp;

float sqrtf(float);
void gunFire(NtgProp *prop, NtgShot *shot, int a, int b, float *vel, int c, int gun, int d);

/**
 * Makes a computer character throw a grenade at a target. The throw speed is scaled by the
 * distance. Nothing is thrown when the character is not visible to anyone.
 *
 * @param prop Character prop that throws.
 * @param vel Throw direction. It is scaled in place.
 * @param target Target prop.
 */
void npcThrowGrenade(NtgProp *prop, float *vel, NtgProp *target) {
    NtgShot shot;
    float mtx[16];
    float rot[16];
    NtgChr *chr;
    float dx, dy, dz;
    float dist;
    float s;
    shot.type = 13;
    chr = prop->chr;
    if (!(prop->flags & 0x80) && (prop->flags & 0x0f000000)) {
        matrixTransRotY(rot, prop->pos[0], prop->pos[1], prop->pos[2], prop->ry * 3.1415927f / 180.0f);
        sceVu0MulMatrix(mtx, rot, prop->ob->mtx + prop->ob->model->part * 64);
        dx = target->pos[0] - mtx[12];
        dy = target->pos[1] - mtx[13];
        dz = target->pos[2] - mtx[14];
        shot.pos[0] = mtx[12];
        shot.pos[1] = mtx[13];
        shot.pos[2] = mtx[14];
        dist = sqrtf(dx * dx + dy * dy + dz * dz);
        s = (dist - 6.5f) / 62.0f + 0.2f;
        vel[0] *= s;
        vel[1] *= s;
        vel[2] *= s;
        gunFire(prop, &shot, 0, 0, vel, 2, chr->gun, 1);
    }
}
/**
 * Gets the bullet type of the first fire mode of a hand's gun.
 *
 * @param g Gun owner data.
 * @return The bullet type.
 */
int gunGetBulletType(GunHand *g) {
    return guns[g->unkac[0]].modes[0].shot.type;
}
typedef struct FireEffect {
    int type, pad[2];
    float color[3], pos[3], last[3], velocity[3], spin[3];
    float age, damage, force, tint[3];
    GcuProp *model;
    int room, source, player, trail[2], flags, timer, pad128[3];
    GcuProp *extra1, *extra2;
    int unused;
    float radius;
    int field156, more[11], field204, field208, field212, active;
    NtgProp *owner;
    int field224, field228, tail[6], field256, field260;
    float scale;
    int flag, id;
} FireEffect;
typedef struct {
    int pad[728], clock, type;
    float pos[3];
    int more[403];
    FireEffect *mines[20];
} FireActor;
typedef struct { int pad[4]; float pos[3]; int more[31]; int tick; } FireView;
FireEffect *bulletNew(int type);
int particleNewTracer(int *, float *, float *, int);
int particleNewPulse(int *, int, float *, float *, int);
void propSetMtxRoll(GcuProp *, void *, float *, float);

/**
 * Creates the bullet for one shot and fills in its owner, direction and visuals. It also adds the
 * tracer and pulse particles and tracks mines on the shooter.
 *
 * @param prop Shooter prop.
 * @param hand Hand or shot data that names the gun.
 * @param viewAddr Address of the view data.
 * @param right Nonzero for the second fire mode.
 * @param velocity Shot velocity.
 * @param source Shot source code. Sources 3 and 4 do not update the shooter state.
 * @param player Player index.
 * @param id Shot id.
 */
void gunFire(NtgProp *prop, NtgShot *hand, int viewAddr, int right, float *velocity, int source, int player, int id) {
    FireActor *actor = (FireActor *)prop->chr;
    FireView *view = (FireView *)viewAddr;
    GunInfo *gun = &guns[hand->type];
    EffectMode *mode = &gun->modes[1].effect;
    int type;
    FireEffect *b;
    int active;
    if (!right) mode = &gun->modes[0].effect;
    type = mode->type;
    b = bulletNew(type);
    if (source != 3 && source != 4) {
        actor->clock = 0;
        actor->type = type;
        __asm__("" ::: "memory");
        actor->pos[0] = prop->pos[0];
        actor->pos[1] = prop->pos[1];
        actor->pos[2] = prop->pos[2];
    }
    active = 1;
    b->color[0] = 1;
    b->color[1] = 0;
    b->color[2] = 1;
    b->scale = 1;
    b->age = 0;
    b->tint[0] = 1;
    b->tint[1] = 1;
    b->tint[2] = 1;
    b->type = type;
    b->damage = mode->damage;
    b->player = player;
    b->force = mode->force;
    b->source = source;
    b->field156 = 0;
    b->radius = mode->radius;
    b->room = prop->room;
    b->velocity[0] = velocity[0];
    b->velocity[1] = velocity[1];
    b->velocity[2] = velocity[2];
    b->trail[0] = 0;
    b->trail[1] = 0;
    b->field204 = 0;
    b->field208 = 0;
    b->flags = 0;
    b->extra2 = 0;
    b->extra1 = 0;
    b->spin[0] = 0;
    b->field256 = -1;
    __asm__("" : : "m"(b->field256) : "memory");
    b->spin[1] = 0;
    b->id = id;
    b->spin[2] = 0;
    b->timer = 0;
    b->field212 = 0;
    b->active = 1;
    b->owner = prop;
    b->field224 = 0;
    __asm__("" : : "m"(b->field224));
    b->field228 = -1;
    b->field260 = 0;
    b->flag = 0;
    if (source == active) {
        if (currentplayer->viewFlags & 2) b->flag = 1;
        b->pos[0] = view->pos[0];
        b->pos[1] = view->pos[1];
        b->pos[2] = view->pos[2];
        if (hand->type == 18) {
            float limit = 1.0f;
            if (!right) limit = 1.7f;
#ifdef VERSION_EU
            b->age += view->tick / 50.0f - 0.4f;
#else
            b->age += view->tick / 60.0f - 0.4f;
#endif
            if (b->age >= limit) {
                b->velocity[0] = 0;
                b->velocity[1] = 0;
                b->velocity[2] = 0;
            }
        }
    } else {
        b->pos[0] = hand->pos[0];
        b->pos[1] = hand->pos[1];
        b->pos[2] = hand->pos[2];
    }
    b->last[0] = b->pos[0];
    b->last[1] = b->pos[1];
    b->last[2] = b->pos[2];
    switch (b->type) {
    case 2: case 3: case 4:
        b->color[0] = 0.5f;
        b->color[1] = 0.5f;
        b->color[2] = 0.2f;
        if (b->source == 1) b->trail[0] = particleNewTracer(&b->trail[0], hand->pos, b->velocity, 15 - (1 << currentplayer->index));
        else b->trail[0] = particleNewTracer(&b->trail[0], hand->pos, b->velocity, 15);
        if (b->source == 1) b->trail[1] = particleNewTracer(&b->trail[1], view->pos, b->velocity, 1 << currentplayer->index);
        break;
    case 5: case 6: case 7: {
        register int color asm("$17");
        if (b->type == 5) {
            color = 0;
            b->color[0] = 1;
            b->tint[0] = 1;
            b->color[1] = 0;
            b->color[2] = 0;
            b->tint[1] = 0;
            b->tint[2] = 0;
        } else if (b->type == 6) {
            color = 1;
            b->color[1] = 1;
            b->tint[1] = 1;
            b->color[0] = 0;
            b->color[2] = 0;
            b->tint[0] = 0;
            b->tint[2] = 0;
        } else {
            color = 2;
            b->color[0] = 0;
            b->tint[2] = 1;
            b->color[1] = 0;
            __asm__("" ::: "memory");
            b->color[2] = 1;
            b->tint[0] = 0;
            b->tint[1] = 0;
        }
        if (b->source == 1) b->trail[0] = particleNewPulse(&b->trail[0], color, hand->pos, b->velocity, 15 - (1 << currentplayer->index));
        else b->trail[0] = particleNewPulse(&b->trail[0], color, hand->pos, b->velocity, 15);
        if (b->source == 1) b->trail[1] = particleNewPulse(&b->trail[1], color, view->pos, b->velocity, 1 << currentplayer->index);
        break;
    }
    case 8: case 9:
        b->color[0] = 0.8f;
        b->color[1] = 0.8f;
        b->color[2] = 0.4f;
        b->model = propNew(223, hand->pos[0], hand->pos[1], hand->pos[2], prop->ry + 180);
        b->model->flags |= 0x40000000;
        break;
    case 10: case 11: case 12: case 13: {
        int model;
        switch (b->type) {
        case 10:
            b->color[0] = 0.1f;
            b->color[1] = 0.3f;
            b->color[2] = 0.5f;
            /* Fall through. */
        case 11:
            b->color[1] = 0.1f;
            b->color[2] = 0.1f;
            b->color[0] = 0.4f;
            break;
        case 12:
            b->color[0] = 0.1f;
            b->color[1] = 0.1f;
            b->color[2] = 0.4f;
            break;
        case 13:
            b->color[0] = 0.2f;
            b->color[1] = 0.2f;
            b->color[2] = 0.2f;
            break;
        }
        switch (b->type) {
        case 10: case 13: model = 224; break;
            /* Fall through. */
        case 11: case 12: model = 225; break;
        default: model = -1; break;
        }
        b->model = propNew(model, hand->pos[0], hand->pos[1], hand->pos[2], 0);
        propSetMtxRoll(b->model, b->model->ob, b->velocity, 35);
        b->model->flags |= 0x40000000;
        break;
    }
    case 17: case 18:
        b->color[0] = 0.3f;
        b->color[1] = 0.3f;
        b->color[2] = 0.1f;
        b->model = propNew(232, hand->pos[0], hand->pos[1], hand->pos[2], 0);
        b->model->unk8c = 2;
        b->model->flags &= ~32;
        b->spin[0] = (newrnd() * (1.0f / 4294967296.0f) - 0.5f) * 70;
        b->spin[1] = 0;
        b->spin[2] = (newrnd() * (1.0f / 4294967296.0f) - 0.5f) * 70;
        break;
    case 14: {
        int i, found, index;
        GcuProp *model;
        float max = 0;
        b->color[0] = 0.3f;
        b->color[2] = 0.3f;
        b->color[1] = 0.6f;

        model = propNew(230, hand->pos[0], hand->pos[1], hand->pos[2], 0);
        model->unk8c = 2;
        model->flags |= 0x40000000;
        b->model = model;
        index = -1;
        found = 0;
        for (i = 0; i < 20 && !found; i++) {
            FireEffect *old = actor->mines[i];
            if (old) {
                if (old->age > max) {
                    max = old->age;
                    index = i;
                }
            } else {
                actor->mines[i] = b;
                found = 1;
            }
        }
        if (!found && index >= 0) {
            actor->mines[index]->player = -1;
            actor->mines[index] = b;
        }
        break;
    }
    case 15:
        b->color[0] = 0.3f;
        b->color[1] = 0.3f;
        b->color[2] = 0.3f;
        b->model = propNew(231, hand->pos[0], hand->pos[1], hand->pos[2], 0);
        b->model->unk8c = 2;
        b->model->flags |= 0x40000000;
        break;
    case 16: {
        GcuProp *model;
        b->color[1] = 0.3f;
        b->color[2] = 0.3f;
        b->color[0] = 0.4f;
        model = propNew(227, hand->pos[0], hand->pos[1], hand->pos[2], 0);
        model->flags |= 0x40000000;
        model->unk8c = 2;
        b->model = model;
        b->extra2 = propNew(228, hand->pos[0], hand->pos[1], hand->pos[2], 0);
        b->extra2->flags |= 0x40000000;
        b->extra2->unk8c = 2;
        b->extra1 = propNew(229, hand->pos[0], hand->pos[1], hand->pos[2], 0);
        b->extra1->flags |= 0x40000000;
        b->extra1->unk8c = 2;
        break;
    }
    case 19:
        b->color[0] = 0;
        b->color[1] = 0;
        b->color[2] = 0;
        b->model = propNew(233, hand->pos[0], hand->pos[1], hand->pos[2], b->color[0]);
        b->model->unk8c = 2;
        b->model->flags |= 0x40000000;
        b->spin[0] = (newrnd() * (1.0f / 4294967296.0f) - 0.5f) * 70;
        b->spin[1] = 0;
        b->spin[2] = (newrnd() * (1.0f / 4294967296.0f) - 0.5f) * 70;
        if (!right) b->velocity[1] += 0.05f;
        else b->velocity[1] += 0.2f;
        break;
    }
}

#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/gun/gun.c.0/rodata.03b8_0410.s\"");
#else
__asm__(".include \"asm/data/gun/gun.c.0/rodata.0208_0260.s\"");
#endif
typedef struct {
    unsigned char pad0[32];
    GunFlashOb *ob;
    unsigned char pad24[36];
    int unk48;
    int unk4c;
    unsigned char pad50[8];
    int unk58;
} ResetGunSub;

typedef struct {
    int unk0;
    int unk4;
    unsigned char pad8[4];
    ResetGunSub *unkc;
    unsigned char pad10[44];
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    unsigned char pad68[12];
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    int unk8c;
    int unk90;
    int unk94;
    int unk98;
    int unk9c;
    int unka0;
    int unka4;
    unsigned char pada8[16];
    int unkb8;
    int unkbc;
} ResetGun;

typedef struct {
    unsigned char pad0[68];
    int unk44;
} ResetGunOwner;

/**
 * Clears the reload state of a gun view. The shotgun style guns also reset their shell display
 * from the clip count.
 *
 * @param g Gun view state.
 * @param c Hand whose clip is read.
 */
void resetPlayerGunReload(ResetGun *g, GunFlashChr *c) {
    int type = c->type;
    g->unk80 = 0;
    g->unk84 = 0;
    if (type == 11 || type == 13) {
        g->unk54 = 0;
        g->unk58 = 0;
    }
    g->unkb8 = 0;
    if (c->type == 11 || c->type == 13) {
        int clip = c->clip[guns[c->type].ammotype];
        int i;
        if (clip > 0) {
            g->unkc->ob->flags = 2;
        }
        for (i = 0; i < clip - 1; i++) {
            g->unkc->ob->flags |= (256 >> i);
        }
    }
    g->unka4 = 0;
    g->unk98 = -1;
    g->unka0 = 0;
}

/**
 * Clears the animation and state fields of a first person gun view.
 *
 * @param g Gun view state.
 * @param p Hand owner data.
 */
void resetPlayerGun(ResetGun *g, ResetGunOwner *p) {
    ResetGunSub *sub;
    g->unk4 = 0;
    sub = g->unkc;
    g->unk44 = 0;
    g->unk48 = 0;
    g->unk4c = 0;
    g->unk3c = 0;
    g->unk40 = 0;
    sub->unk48 = 0;
    sub->unk4c = 0;
    sub->unk58 = 0;
    g->unk50 = 0;
    g->unk5c = 0;
    g->unk60 = 0;
    g->unk64 = 0;
    g->unk74 = 0;
    g->unk78 = 0;
    g->unk7c = 0;
    g->unk88 = 0;
    g->unk54 = 0;
    g->unk58 = 0;
    g->unk8c = 0;
    g->unk90 = 0;
    g->unkbc = 0;
    g->unk0 = 5;
    g->unk9c = 1;
    resetPlayerGunReload(g, (GunFlashChr *)p);
    g->unk94 = 1000;
    p->unk44 = 1000;
}

extern float updateframesf, g_SinTable[];
extern int gameframe;
void matrixRotZXY(float *, float, float, float);
void sceVu0UnitMatrix(float *);
void sceVu0CopyMatrix(float *, float *);
float powf(float, float);
int joyGetShockLeft(int);
int joyGetShockRight(int);
void joySetShock(int, int, int);

typedef struct {
    int pad[3];
    FuseOb *model;
    int pad10[9], mode, empty;
    float shift, pad40, offset[3], recoil, angle, spin;
    float drift[3], velocity[3], weight, shake;
    int phase;
    float kick, returnAngle;
    int pad88[4], tick, fired, pada0, ejected, pada8[5];
    float rumble;
} PartsView;

typedef struct {
    int pad[17];
    float damp, speed, decay, pad50, spinDecay, strength, shakeDecay, pad60, weightDecay;
    float kickSpeed, kickLimit, kickDecay, returnSpeed, returnLimit, returnDecay, pad80, rumbleDecay;
} PartsMode;
typedef struct {
    int pad[13];
    PartsMode modes[2];
    int pad144[7], pivot[4], matrix[4], pad180, delay, stages, pad18c;
} PartsInfo;
extern PartsInfo partInfo[] __asm__("guns");

#ifdef VERSION_EU
#define GUN_FRAME(x) ((float)((x) / 1.2))
#define GUN_DELTA(x) ((x) * updateframesf * 1.2f)
#elif defined(VERSION_US_1_1)
#define GUN_FRAME(x) (x)
#define GUN_DELTA(x) ((x) * updateframesf)
#else
#define GUN_FRAME(x) ((float)(x))
#define GUN_DELTA(x) ((x) * updateframesf)
#endif
#ifdef VERSION_US_1_1
#define RECOIL_DELTA(x) ((x) * updateframesi)
#else
#define RECOIL_DELTA(x) GUN_DELTA(x)
#endif
#ifdef VERSION_US_2_0
#define GUN_DAMP(x) ((x) * 0.9f)
#else
#define GUN_DAMP(x) (x)
#endif
#define PART_SIN(x) g_SinTable[(int)((x) * 325.94931f + 0.5f) & 2047]
#define PART_MATRIX(i) ((float *)v->model->segs[1] + (i) * 16)
#define PART_BASE(base) ((FuseSeg *)(base) - *(base))
#define PART_TURN(mat, tmp, p, z, xangle, yangle, zangle)                                               \
    {                                                                                                   \
        matrixTrans(mat, p[0], p[1], (z));                                                              \
        matrixRotZXY(tmp, xangle, yangle, zangle);                                                      \
        sceVu0MulMatrix(mat, mat, tmp);                                                                 \
        matrixTrans(tmp, -p[0], -p[1], -p[2]);                                                          \
        sceVu0MulMatrix(mat, mat, tmp);                                                                 \
    }
/**
 * Animates the moving parts of the first person gun model each frame. It resets the part matrices,
 * fires the shot when its delay is up and then applies sway, recoil and part motion for the gun
 * type.
 *
 * @param v Gun view state.
 * @param hand Hand that holds the gun.
 */
void gunUpdateParts(PartsView *v, GunFlashChr *hand)
{
    PartsInfo *info = &partInfo[hand->type];
    PartsMode *mode = &info->modes[1];
    float m[16], first[16], second[16];
    float t;
    int i;
    if (!v->mode)
        mode = &info->modes[0];
    for (i = 0; i < v->model->segs[0][1]; i++)
        sceVu0UnitMatrix(PART_MATRIX(i));
    if (v->tick != -1)
        v->tick += updateframesi;
    if (!v->fired && v->tick >= info->delay && hand->type != 18 && updateframesi > 0)
        playerFireShots((ReloadView *)v);
    t = (float)gameframe / 20;
    v->model->pos[0] +=
        v->offset[0] + PART_SIN(t * 1.1f) * mode->strength * v->shake + v->drift[0] * v->weight;
    v->model->pos[1] += v->offset[1] + PART_SIN(t) * mode->strength * v->shake + v->drift[1] * v->weight;
    v->model->pos[2] +=
        v->offset[2] + PART_SIN(t * 1.2f) * mode->strength * v->shake + v->drift[2] * v->weight;
    v->angle += v->spin * updateframesf;
    if (hand->type == 23 && v->tick >= 9)
        v->angle = 0;
    if (v->rumble > 0.1f && updateframesi &&
        ((((unsigned short **)currentplayer)[6][1] & 0x50) == 0x50)) {
        GunCurrentPlayer *player = currentplayer;
        int left = joyGetShockLeft(player->index);
        int right = joyGetShockRight(currentplayer->index);
        joySetShock(player->index, left, right + (int)(v->rumble * 128));
    }
    for (i = 0; i < updateframesi; i++) {
        v->shift *= GUN_DAMP(mode->damp);
        v->offset[0] *= GUN_DAMP(mode->damp);
        v->offset[1] *= GUN_DAMP(mode->damp);
        v->offset[2] *= GUN_DAMP(mode->damp);
        v->spin *= GUN_DAMP(mode->spinDecay);
        v->weight *= GUN_DAMP(mode->weightDecay);
        v->shake *= GUN_DAMP(mode->shakeDecay);
        v->rumble *= GUN_DAMP(mode->rumbleDecay);
    }
    if (hand->type != 20 && (v->tick != -1 || !v->empty))
        v->recoil *= powf(mode->decay, updateframesf);
    else if (v->tick >= GUN_FRAME(25) && v->tick < GUN_FRAME(33))
        v->recoil += RECOIL_DELTA(mode->speed);
    else if (v->tick > GUN_FRAME(33) && !v->ejected) {
        fireCartridges((CaseView *)v, (CaseHand *)hand, (CaseGun *)info, (int *)mode);
        v->ejected = 1;
    } else if (v->tick > GUN_FRAME(37) && v->tick < GUN_FRAME(50))
        v->recoil -= RECOIL_DELTA(mode->speed);
    v->drift[0] += GUN_DELTA(v->velocity[0]);
    v->drift[1] += GUN_DELTA(v->velocity[1]);
    v->drift[2] += GUN_DELTA(v->velocity[2]);
    if (v->phase == 1) {
        v->kick += GUN_DELTA(mode->kickSpeed);
        if (mode->kickSpeed < 0) {
            if (v->kick < mode->kickLimit) {
                v->kick = mode->kickLimit;
                v->phase = 2;
            }
        } else if (v->kick > mode->kickLimit) {
            v->kick = mode->kickLimit;
            v->phase = 2;
        }
        if (v->phase > info->stages)
            v->phase = 0;
        if ((hand->type == 23 || hand->type == 9) && v->empty && v->tick == -1)
            v->phase = 1;
    } else
        v->kick *= powf(mode->kickDecay, updateframesf);
    if (v->phase == 2) {
        v->returnAngle += mode->returnSpeed * updateframesf;
        if (mode->returnSpeed < 0) {
            if (v->returnAngle < mode->returnLimit) {
                v->returnAngle = mode->returnLimit;
                v->phase = 0;
            }
        } else if (v->returnAngle > mode->returnLimit) {
            v->returnAngle = mode->returnLimit;
            v->phase = 0;
        }
    } else if (v->phase != 1)
        v->returnAngle *= powf(mode->returnDecay, updateframesf);
    if (info->matrix[0] >= 0) {
        matrixTrans(PART_MATRIX(info->matrix[0]), 0, 0, v->recoil);
        if (hand->type == 5) {
            register int **segments __asm__("$4") = v->model->segs;
            FuseSeg *base = PART_BASE(segments[0]);
            float *mat = (float *)segments[1] + 80;
            float a = v->recoil * 90 * -12, b = v->recoil * -90 * -12;
            float *p = base->verts + 3;
            PART_TURN(mat, m, p, p[2] + v->recoil, 0, a * 3.14159274f / 180, 0)
            p = base->verts + 6;
            mat = PART_MATRIX(4);
            PART_TURN(mat, m, p, p[2] + v->recoil, 0, b * 3.14159274f / 180, 0)
        }
    }
    if (info->pivot[0] >= 0) {
        float *p = PART_BASE(v->model->segs[0])->verts + info->pivot[0] * 3;
        float *mat = PART_MATRIX(info->matrix[1]);
        PART_TURN(mat, m, p, p[2], 0, 0, v->angle * 3.14159274f / 180)
        if (hand->type == 11 || hand->type == 13)
            for (i = 2; i < 10; i++)
                sceVu0CopyMatrix(PART_MATRIX(i), mat);
    }
    if (info->pivot[1] >= 0) {
        float *p = PART_BASE(v->model->segs[0])->verts + info->pivot[1] * 3;
        float *mat = PART_MATRIX(info->matrix[2]);
        PART_TURN(mat, first, p, p[2], v->kick * 3.14159274f / 180, 0, 0)
    }
    if (info->pivot[2] >= 0) {
        float *p = PART_BASE(v->model->segs[0])->verts + info->pivot[2] * 3;
        float *mat = PART_MATRIX(info->matrix[3]);
        PART_TURN(mat, second, p, p[2], v->returnAngle * 3.14159274f / 180, 0, 0)
    }
    if (hand->type == 18)
        v->model->rz -= 50;
    if (hand->type == 25) {
        v->model->rz -= 50;
        v->model->rx -= 30;
    }
}
#undef PART_TURN
#undef PART_MATRIX
#undef PART_BASE
#undef PART_SIN
#undef GUN_FRAME
#undef RECOIL_DELTA
#undef GUN_DELTA
#undef GUN_DAMP

/**
 * Animates the shell loading of the shotgun style gun. It rotates the barrel hinge and moves the
 * two shell props along the reload states.
 *
 * @param v Gun view state.
 * @param hand Hand that holds the gun.
 */
void updateShotgunReload(ReloadView *v, GunFlashChr *hand) {
    float m[16], hinge[16], rot[16], offset[3], pivot[3];
    int *base = v->model->segs[0];
    float *mtx = (float *)v->model->segs[1] + 32;
    FuseSeg *seg = (FuseSeg *)base - *base;
    float *p = seg->verts + 9;
    FuseOb *ob;
    matrixTrans(mtx, p[0], p[1], p[2]);
    matrixRotZXY(m, v->angle * 3.1415927f / 180.0f, 0.0f, 0.0f);
    sceVu0MulMatrix(mtx, mtx, m);
    matrixTrans(m, -p[0], -p[1], -p[2]);
    sceVu0MulMatrix(mtx, mtx, m);
    if (v->first && v->second) {
        if (v->state == 11) {
            v->first->localPos[0] += v->first->velocity[0];
            v->first->localPos[1] += v->first->velocity[1];
            v->first->localPos[2] += v->first->velocity[2];
            v->second->localPos[0] += v->second->velocity[0];
            v->second->localPos[1] += v->second->velocity[1];
            v->second->localPos[2] += v->second->velocity[2];
        } else {
            ob = v->model;
            matrixRotZXY(hinge, v->angle * 3.1415927f / 180.0f, 0.0f, 0.0f);
            matrixRotZXY(rot, v->model->rx * 3.1415927f / 180.0f, v->model->ry * 3.1415927f / 180.0f, v->model->rz * 3.1415927f / 180.0f);
            p = seg->verts + 9;
            pivot[0] = p[0];
            pivot[1] = p[1];
            pivot[2] = p[2];
            p = seg->verts;
            offset[0] = p[0] - pivot[0];
            offset[1] = p[1] - pivot[1];
            offset[2] = p[2] - pivot[2];
            matrixVecRotAligned(hinge, offset);
            matrixVecRotAligned(rot, pivot);
            matrixVecRotAligned(rot, offset);
            v->first->localPos[0] = offset[0] + pivot[0] + ob->pos[0];
            v->first->localPos[1] = offset[1] + pivot[1] + ob->pos[1];
            v->first->localPos[2] = offset[2] + pivot[2] + ob->pos[2];
            v->first->rx = v->model->rx + v->angle;
            v->first->ry = v->model->ry;
            v->first->rz = v->model->rz;
            p = seg->verts + 9;
            pivot[0] = p[0];
            pivot[1] = p[1];
            pivot[2] = p[2];
            p = seg->verts + 3;
            offset[0] = p[0] - pivot[0];
            offset[1] = p[1] - pivot[1];
            offset[2] = p[2] - pivot[2];
            matrixVecRotAligned(hinge, offset);
            matrixVecRotAligned(rot, pivot);
            matrixVecRotAligned(rot, offset);
            v->second->localPos[0] = offset[0] + pivot[0] + ob->pos[0];
            v->second->localPos[1] = offset[1] + pivot[1] + ob->pos[1];
            v->second->localPos[2] = offset[2] + pivot[2] + ob->pos[2];
            v->second->rx = v->model->rx + v->angle;
            v->second->ry = v->model->ry;
            v->second->rz = v->model->rz;
        }
    }
}

typedef struct {
    unsigned char pad0[12];
    FuseOb *ob;
} FuseGun;

typedef struct {
    int index;
    unsigned char pad4[1768];
    float *mtx;
} FusePlayer;

extern int gameframe;
void matrixVecMulAligned(float *m, float *v);
int *particleNewGunSparks(int a, float *pos, float *vel);
void particleSetViewmask(int *p, int m);

/**
 * Places a sparking fuse point on the model by blending between its first two vertices. It spawns
 * sparks on two of every three frames.
 *
 * @param g Fuse gun data.
 * @param frac Position along the fuse from 0 to 1.
 */
void updateFuse(FuseGun *g, float frac) {
    float m[16];
    float a[3];
    float b[3];
    float d[3];
    float p[3];
    float z[3];
    FuseOb *ob = g->ob;
    int *base = *ob->segs;
    FuseSeg *seg;
    float *v;
    seg = (FuseSeg *)base - *base;
    matrixTransRotZXY(m, ob->pos[0], ob->pos[1], ob->pos[2],
                      ob->rx * 3.1415927f / 180.0f, ob->ry * 3.1415927f / 180.0f, ob->rz * 3.1415927f / 180.0f);
    v = seg->verts;
    a[0] = v[0];
    a[1] = v[1];
    a[2] = v[2];
    v += 3;
    b[0] = v[0];
    b[1] = v[1];
    b[2] = v[2];
    d[0] = b[0] - a[0];
    d[1] = b[1] - a[1];
    d[2] = b[2] - a[2];
    p[0] = a[0] + d[0] * frac;
    p[1] = a[1] + d[1] * frac;
    p[2] = a[2] + d[2] * frac;
    matrixVecMulAligned(m, p);
    matrixVecMulAligned(((FusePlayer *)currentplayer)->mtx, p);
    if (gameframe % 3) {
        memset(z, 0, 12);
        particleSetViewmask(particleNewGunSparks(0, p, z), 1 << ((FusePlayer *)currentplayer)->index);
    }
}
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/gun/gun.c.0/lit4.0100_0198.s\"");
#elif defined(VERSION_EU)
__asm__(".include \"asm/data/gun/gun.c.0/lit4.011c_01b4.s\"");
#else
__asm__(".include \"asm/data/gun/gun.c.0/lit4.0108_01a0.s\"");
#endif
/**
 * Copies the field of view values of a gun to the player.
 *
 * @param chr Player data that receives the values.
 * @param id Gun index.
 */
void gunSetPlayerZoom(GunZoomPlayer *chr, int id) {
    GunInfo *g = &guns[id];
    chr->fov1 = g->fov1;
    chr->fov2 = g->fov2;
}
__asm__(".include \"asm/fn/gunUpdate.s\"");

typedef struct {
    int type;
    int clip[15];
    GcuProp *prop;
} GcuHand;

typedef struct {
    unsigned char pad0[24];
    int left;
    int right;
} GcuSub;

typedef struct {
    unsigned char pad0[92];
    GcuSub *sub;
} GcuObj;

typedef struct {
    unsigned char pad0[48];
    float pos[3];
} GcuPos;

typedef struct {
    unsigned char pad0[260];
    int combo;
    int unk108;
    GcuHand left;
    unsigned char padl[108 - 68];
    GcuHand right;
    unsigned char padr[3020 - 376 - 68];
    GcuPos *prop;
} GcuChr;

typedef struct {
    unsigned char pad0[32];
    GcuObj *obj;
    unsigned char pad24[12];
    float x, y, z;
    unsigned char pad3c[352 - 60];
    GcuChr *chr;
} GcuOwner;

typedef struct {
    int unk0;
    int model;
    unsigned char pad8[392];
} GcuGun;

extern int viewguns;

void propDelete(GcuProp *p);
void propSetAttached(GcuProp *p, GcuObj *obj, int part, int mode);
typedef struct {
    unsigned char pad0[12];
    int room;
    unsigned int flags;
    unsigned char pad14[12];
    void *inst;
    unsigned char pad24[100];
    int unk88;
    int unk8c;
} CpgOb;

typedef struct {
    int index;
    unsigned char pad4[16];
    unsigned int flags;
    unsigned char pad18[240];
    float fov;
    float fov1;
    float fov2;
    unsigned char pad114[108];
    GcuOwner *prop;
} CpgPlayer;

typedef struct {
    int obj;
    int model;
    unsigned char pad8[36];
    float fov1;
    float fov2;
} CpgInfo;

CpgOb *gunNew(int obj, float x, float y, float z, float w);
void obInstSetAnim(void *inst, int anim, float t);

/**
 * Creates the first person gun and its hand prop for a hand. The old prop is deleted first. A left
 * hand is only created when the combo has a matching right gun. It then loads the clip and sets
 * the field of view.
 *
 * @param g Gun view state.
 * @param hand Hand data.
 * @param left Nonzero for the left hand.
 */
void gunCreatePlayerGun(ResetGun *g, GcuHand *hand, int left) {
    CpgInfo *info = (CpgInfo *)&guns[hand->type];
    GcuChr *chr = ((CpgPlayer *)currentplayer)->prop->chr;
    CpgOb *ob;
    GcuOwner *p;
    int i;
    float fov1;
    if (hand->prop) {
        propDelete(hand->prop);
        hand->prop = 0;
    }
    if (left) {
        if (chr->right.type != guncombos[chr->combo].right) {
            return;
        }
    }
    if (!left || gunLeftHandAble((GunHand *)chr)) {
        ob = gunNew(info->obj, 0.0f, -100.0f, 0.0f, 0.0f);
        ob->unk8c = 2;
        ob->unk88 = 2;
        ob->room = ((CpgPlayer *)currentplayer)->index + 201;
        ob->flags |= 0x40000000;
        g->unkc = (ResetGunSub *)ob;
        obInstSetAnim(ob->inst, 1, 0.0f);
        hand->prop = propNew(info->model, -8.6f, 1.0f, -9.3f, 0.0f);
        p = ((CpgPlayer *)currentplayer)->prop;
        propSetAttached(hand->prop, p->obj, left ? p->obj->sub->left : p->obj->sub->right, left ? 2 : 1);
        hand->prop->pos[0] = ((CpgPlayer *)currentplayer)->prop->x;
        hand->prop->pos[1] = ((CpgPlayer *)currentplayer)->prop->y;
        hand->prop->pos[2] = ((CpgPlayer *)currentplayer)->prop->z;
        resetPlayerGun(g, (ResetGunOwner *)hand);
        for (i = 14; i >= 0; i--) {
            hand->clip[i] = 0;
        }
        gunReloadCore((GunChr *)((CpgPlayer *)currentplayer)->prop->chr, (GunFlashChr *)hand, g);
        resetPlayerGunReload(g, (GunFlashChr *)hand);
        fov1 = info->fov1;
        ((CpgPlayer *)currentplayer)->fov1 = fov1;
        ((CpgPlayer *)currentplayer)->fov2 = info->fov2;
        if (((CpgPlayer *)currentplayer)->flags & 2) {
            ((CpgPlayer *)currentplayer)->fov = fov1;
        } else {
            ((CpgPlayer *)currentplayer)->fov1 = ((CpgPlayer *)currentplayer)->fov;
            ((CpgPlayer *)currentplayer)->fov = 60.0f;
        }
    } else {
        g->unk0 = 0;
    }
}
extern int padlinkedit, propedit, righthandprevammo;
extern float updateframesf;
float sinf(float x);
int joyNewBut(int player);
void StatsAdd(int stat, int player, float value);
void gunUpdate(ResetGun *gun, int left);
/**
 * Tests whether the left gun of the current player should show.
 *
 * @param hand Left hand data.
 * @return 1 when it is visible, otherwise 0.
 */
int gunIsLeftGunVisible(GunFlashChr *hand) {
    GunChr *chr = currentplayer->prop->chr;
    if (gunLeftHandAble((GunHand *)chr) && hand->type != 0 && chr->right.type == guncombos[chr->combo].right) {
        return 1;
    }
    return 0;
}

/**
 * Explodes all remote mines the character has placed. It plays a confirm sound and switches combo
 * when the mine ammo is gone.
 *
 * @param chr Character that owns the mines.
 */
void gunDetonateRemoteMines(GunChr *chr) {
    int i;
    int det = 0;
    for (i = 0; i < 20; i++) {
        if (chr->mines[i] != 0) {
            bulletExplodeRemoteMine(chr->mines[i]);
            chr->mines[i] = 0;
            det = 1;
        }
    }
    if (det) {
        soundStart(195, 0);
    }
    if (chr->ammo[11] <= 0) {
        changeToComboWithAmmo((GunHand *)chr);
    }
}
/**
 * Turns off the muzzle flash object of a hand.
 *
 * @param p Character prop.
 * @param hand Nonzero for the left hand, 0 for the right.
 */
void gunChrMuzzleOff(GunProp *p, int hand) {
    GunChr *chr = p->chr;
    GunFlashChr *gh = hand ? &chr->left : &chr->right;
    if (gh->info != 0) {
        gh->info->ob->flags &= ~3;
    }
}
int gunRightHandAble(GunHand *g);

/**
 * Updates the held gun of a computer character for one hand. It keeps the hand data in line with
 * the current combo.
 *
 * @param p Character owner data.
 * @param left Nonzero for the left hand.
 */
void gunChrUpdate(GcuOwner *p, int left) {
    GcuChr *chr = p->chr;
    int gun;
    GcuHand *h = left ? &chr->left : &chr->right;
    GunCombo *c = &guncombos[chr->combo];
    if (left) {
        gun = c->left;
    } else {
        gun = c->right;
    }
    if (left) {
        if (!gunLeftHandAble((GunHand *)chr)) {
            goto bad;
        }
    } else if (!gunRightHandAble((GunHand *)chr)) {
    bad:
        gun = -1;
    }
    if (h->type != gun) {
        if (h->prop) {
            propDelete(h->prop);
            h->prop = 0;
        }
        h->type = gun;
        if (gun != -1) {
            h->prop = propNew(((GcuGun *)guns)[gun].model, p->x, p->y, p->z, 0.0f);
            propSetAttached(h->prop, p->obj, left ? p->obj->sub->left : p->obj->sub->right, left ? 2 : 1);
            h->prop->pos[0] = chr->prop->pos[0];
            h->prop->pos[1] = chr->prop->pos[1];
            h->prop->pos[2] = chr->prop->pos[2];
        }
    }
    if (h->prop) {
        if (viewguns) {
            h->prop->flags |= 1;
        } else {
            h->prop->flags &= ~1;
        }
    }
}
typedef struct {
    int index;
    unsigned char pad4[56];
    int next, prev;
    unsigned char pad44[296 - 68];
    int state;
    unsigned char pad12c[40];
    int speed;
    unsigned char pad158[36];
    float stride;
    GunProp *prop;
    int unk184;
    float phase, sway, bob;
    float unk194;
    ResetGun left, right;
} TickPlayer;

/**
 * Runs the gun logic of the current player each frame. It handles the combo switch buttons,
 * advances the walk bob and updates both hands. It also creates a new first person gun when a hand
 * asks for one.
 *
 * @note Quirk: the bob timer uses a different divisor on the EU build.
 */
void gunTick(void) {
    GunChr *chr = currentplayer->prop->chr;
    float angle, amount, bobAngle;
    TickPlayer *p;
    if (padlinkedit || propedit) {
        chr->combo = 0;
    } else if (((TickPlayer *)currentplayer)->state != 4 &&
               ((TickPlayer *)currentplayer)->state != 6 &&
               ((TickPlayer *)currentplayer)->state != 7) {
        if (joyNewBut(currentplayer->index) & ((TickPlayer *)currentplayer)->next) {
            StatsAdd(60, *(int *)chr, 1.0f);
            chr->combo = getnextcombo(chr);
        }
        if (joyNewBut(currentplayer->index) & ((TickPlayer *)currentplayer)->prev) {
            StatsAdd(60, *(int *)chr, 1.0f);
            chr->combo = getprevcombo(chr);
        }
    }
    p = (TickPlayer *)currentplayer;
    if (p->speed > 0) {
        p->phase += p->stride * 0.15f / p->speed * updateframesf;
    }
    angle = p->phase * 360.0f;
    bobAngle = (angle * 2.0f + 45.0f) * 3.14159265f / 180.0f;
    angle = angle * 3.14159265f / 180.0f;
    amount = ((TickPlayer *)currentplayer)->stride * 0.1f / ((TickPlayer *)currentplayer)->speed;
    p->sway = amount * sinf(angle);
    ((TickPlayer *)currentplayer)->bob = amount * sinf(bobAngle);
    righthandprevammo = 0;
    ((TickPlayer *)currentplayer)->unk194 = 0.0f;
    if (chr->right.type != -1) {
        righthandprevammo = chr->right.clip[guns[chr->right.type].ammotype];
    }
    gunUpdate(&((TickPlayer *)currentplayer)->right, 0);
    gunUpdate(&((TickPlayer *)currentplayer)->left, 1);
    if (((TickPlayer *)currentplayer)->right.unk0 == 4) {
        gunCreatePlayerGun(&((TickPlayer *)currentplayer)->right, (GcuHand *)&chr->right, 0);
    }
    if (((TickPlayer *)currentplayer)->left.unk0 == 4) {
        gunCreatePlayerGun(&((TickPlayer *)currentplayer)->left, (GcuHand *)&chr->left, 1);
    }
#ifdef VERSION_EU
    ((float *)chr)[728] += updateframesf / 50.0f;
#else
    ((float *)chr)[728] += updateframesf / 60.0f;
#endif
    if (((float *)chr)[728] > 0.6f) {
        ((int *)chr)[733] = 0;
        ((int *)chr)[734] = 0;
        ((int *)chr)[735] = 0;
    }
}

/**
 * Updates the guns of all active computer characters.
 */
void chrgunTick(void) {
    int i;
    for (i = lvnumplayers; i < lvnumplayers + numactivechars; i++) {
        enemyGunUpdate(chrinfo[i].gun);
    }
}
int dlSetBlend(int mode);
int dlSetZB(int mode);
int dlSetDitherMatrix(int mode);
void propGfxRoom(int room, int pass);

/**
 * Draws the first person guns of the current player in three passes with different depth and blend
 * modes. It restores the previous depth and dither modes after. Nothing draws when the field of
 * view is very narrow.
 *
 * @note Quirk: the blend mode numbers differ on the 1.1 build.
 */
void gunGfx(void) {
    int depthMode;
    int dither;

    if (currentplayer->viewFov < 13.5f) {
        return;
    }
#ifdef VERSION_US_1_1
    dlSetBlend(1);
#else
    dlSetBlend(0);
#endif
    depthMode = dlSetZB(1);
    dither = dlSetDitherMatrix(1);
    propGfxRoom(currentplayer->index + 201, 0);
    dlSetZB(3);
    propGfxRoom(currentplayer->index + 201, 0);
#ifdef VERSION_US_1_1
    dlSetBlend(2);
#else
    dlSetBlend(1);
#endif
    dlSetZB(2);
    dlSetDitherMatrix(2);
    propGfxRoom(currentplayer->index + 201, 1);
    dlSetZB(depthMode);
    dlSetDitherMatrix(dither);
}
/**
 * End hook for the gun module. It does nothing.
 */
void gunEnd(void) {
}

/**
 * Adds reserve ammo and trims it so the reserve plus the loaded rounds stays under the limit.
 *
 * @param chr Character that owns the ammo.
 * @param ammotype Ammo type.
 * @param amount Rounds to add.
 */
void gunAddAmmo(GunChr *chr, int ammotype, int amount) {
    int in_gun = gunGetGunAmmo(chr, ammotype);
    int max_ammo;
    chr->ammo[ammotype] += amount;
    max_ammo = ammoinfo[ammotype].max;
    if (chr->ammo[ammotype] + in_gun > max_ammo) {
        chr->ammo[ammotype] = max_ammo - in_gun;
    }
}
/**
 * Counts the rounds of an ammo type that are loaded in the guns of the current combo.
 *
 * @param chr Character that owns the guns.
 * @param ammotype Ammo type.
 * @return The loaded round count.
 */
int gunGetGunAmmo(GunChr *chr, int ammotype) {
    int left = 0, leftType = 0, right = 0, rightType = 0;
    int total = 0;

    if (guncombos[chr->unk108].right != -1) {
        GunFlashChr *hand = &chr->right;
        char *view = currentplayer->rightView;
        if (view && hand) {
            int ammo = guns[guncombos[chr->unk108].right].ammotype;
            right = hand->clip[ammo];
            rightType = ammo;
        }
    }
    if (guncombos[chr->unk108].left != -1) {
        GunFlashChr *hand = &chr->left;
        char *view = currentplayer->leftView;
        if (view && hand) {
            int ammo = guns[guncombos[chr->unk108].left].ammotype;
            left = hand->clip[ammo];
            leftType = ammo;
        }
    }
    if (rightType == ammotype) total += right;
    if (leftType == ammotype) total += left;
    return total;
}

/**
 * Tests whether a character may switch to a combo. The character must own the combo and have ammo
 * for it, unless the combo is kept with no ammo. A single hand must not duplicate the current
 * right gun.
 *
 * @param g Gun owner data.
 * @param idx Combo index.
 * @return 1 when the switch is allowed, otherwise 0.
 */
int gunShouldSwitchTo(GunHand *g, int idx) {
    GunChr *chr = (GunChr *)g;
    int rightAmmo, leftAmmo, left, leftType, right, rightType;

    if (idx == 0) return 1;
    if (chr->inventory[idx]) {
        rightAmmo = 1;
        leftAmmo = 1;
        rightType = right = leftType = left = 0;

        if (guncombos[chr->unk108].right != -1) {
            GunFlashChr *hand = &chr->right;
            char *view = currentplayer->rightView;
            if (view && hand) {
                int ammo = guns[guncombos[chr->unk108].right].ammotype;
                right = hand->clip[ammo];
                rightType = ammo;
            }
        }
        if (guncombos[chr->unk108].left != -1) {
            GunFlashChr *hand = &chr->left;
            char *view = currentplayer->leftView;
            if (view && hand) {
                int ammo = guns[guncombos[chr->unk108].left].ammotype;
                left = hand->clip[ammo];
                leftType = ammo;
            }
        }
        if (guncombos[idx].right != -1) {
            int type = guns[guncombos[idx].right].ammotype;
            rightAmmo = chr->ammo[type];
            if (type == rightType) rightAmmo += right;
            if (type == leftType) rightAmmo += left;
        }
        if (guncombos[idx].left != -1) {
            int type = guns[guncombos[idx].left].ammotype;
            leftAmmo = chr->ammo[type];
            if (type == rightType) leftAmmo += right;
            if (type == leftType) leftAmmo += left;
        }
        if ((!rightAmmo || !leftAmmo) && !gunShouldKeepWithNoAmmo(chr, idx)) return 0;
        if (!gunLeftHandAble(g) && guncombos[chr->combo].right == guncombos[idx].right) return 0;
        return 1;
    }
    return 0;
}

/**
 * Switches to a better combo after ammo is picked up when the player's auto switch preference
 * allows it and the combo was empty.
 *
 * @param chr Character that picked up the ammo.
 * @param ammotype Ammo type picked up.
 * @param flag Nonzero to skip the switch.
 */
void gunPickedUpAmmo(GunChr *chr, int ammotype, int flag) {
    int *prefs;
    int pref;
    int i;
    if (chr->prop->player == 0) {
        return;
    }
    if (flag != 0) {
        return;
    }
    prefs = chr->prop->player->prefs;
    if (prefs == 0) {
        return;
    }
    pref = prefs[22];
    if (pref != 0 && pref != 2) {
        return;
    }
    for (i = 1; i < 33; i++) {
        if (((int *)chr)[122 + i] != 0) {
            int has = 0;
            int n = 0;
            if (guncombos[i].left != -1) {
                GunInfo *g = &guns[guncombos[i].left];
                if (g->ammotype == ammotype) {
                    n = chr->left.clip[ammotype];
                    has = 1;
                }
            }
            if (guncombos[i].right != -1) {
                GunInfo *g = &guns[guncombos[i].right];
                if (g->ammotype == ammotype) {
                    n = chr->right.clip[ammotype];
                    has = 1;
                }
            }
            if (has && n == 0) {
                if (!(guncombos[chr->combo].unk0 < guncombos[i].unk0)) {
                    chr->combo = i;
                }
            }
        }
    }
}
/**
 * Tests whether a picked up combo should be selected right away. It follows the player's auto
 * switch preference. Computer characters take any combo of equal or better rank.
 *
 * @param chr Character that picked up the gun.
 * @param combo Combo index picked up.
 * @return 1 to switch, otherwise 0.
 */
int gunShouldSwitchToOnPickup(GunChr *chr, int combo) {
    GunSwitchPlayer *player = chr->prop->player;
    int autoswitch = 0;
    if (player == 0) {
        return guncombos[combo].unk0 <= guncombos[chr->combo].unk0;
    } else {
        if (player->prefs != 0) {
            autoswitch = player->prefs[22];
        }
        switch (autoswitch) {
        case 0:
            return gunShouldSwitchTo((GunHand *)chr, combo);
        case 1:
            return 0;
        case 2:
            if (guncombos[chr->combo].unk0 < guncombos[combo].unk0) {
                return 0;
            }
            return gunShouldSwitchTo((GunHand *)chr, combo);
        }
    }
    return 0;
}
/**
 * Debug hook that once printed gun stats. It does nothing.
 */
void gunDebugPrintStats(void) {
}

/**
 * Tests whether a combo may stay selected with no ammo. This is true for the mine combo while
 * mines are still placed.
 *
 * @param chr Character that owns the guns.
 * @param type Combo index.
 * @return 1 to keep it, otherwise 0.
 */
int gunShouldKeepWithNoAmmo(GunChr *chr, int type) {
    int i;
    if (type == 19) {
        for (i = 0; i < 20; i++) {
            if (chr->mines[i] != 0) {
                return 1;
            }
        }
    }
    return 0;
}

/**
 * Tests whether the character has any placed mines.
 *
 * @param chr Character that owns the mines.
 * @return 1 when a mine exists, otherwise 0.
 */
int gunCanDetonateMines(GunChr *chr) {
    int i;
    for (i = 0; i < 20; i++) {
        if (chr->mines[i] != 0) {
            return 1;
        }
    }
    return 0;
}

/**
 * Tests whether the left hand may be used.
 *
 * @param g Gun owner data.
 * @return 1 when it can be used.
 */
int gunLeftHandAble(GunHand *g) {
    return g->x484 == 0;
}

int gunRightHandAble(GunHand *g);
int gunLeftHandActive(GunHand *g);
int gunRightHandActive(GunHand *g);

/**
 * Tests whether the right hand may be used. A game option can disable it while the hand state is
 * set.
 *
 * @param g Gun owner data.
 * @return 1 when it can be used, otherwise 0.
 */
int gunRightHandAble(GunHand *g) {
    if (g->x484 != 0 && (curgameparms[20] & 0x800)) {
        return 0;
    }
    return 1;
}

/**
 * Tests whether the left hand is usable and the combo has a left gun.
 *
 * @param g Gun owner data.
 * @return 1 when active, otherwise 0.
 */
int gunLeftHandActive(GunHand *g) {
    if (gunLeftHandAble(g) && guncombos[g->type].left != -1) {
        return 1;
    }
    return 0;
}
/**
 * Tests whether the right hand is usable and the combo has a right gun.
 *
 * @param g Gun owner data.
 * @return 1 when active, otherwise 0.
 */
int gunRightHandActive(GunHand *g) {
    if (gunRightHandAble(g) && guncombos[g->type].right != -1) {
        return 1;
    }
    return 0;
}

/**
 * Tests whether both hands have a gun in use.
 *
 * @param g Gun owner data.
 * @return 1 when both are active, otherwise 0.
 */
int gunBothHandsActive(GunHand *g) {
    int left = gunLeftHandActive(g);
    int right = gunRightHandActive(g);
    return left && right;
}

/**
 * Tests whether a player is mid punch with the empty hand combo.
 *
 * @param g Gun owner data. May be null.
 * @return 1 while punching, otherwise 0.
 */
int gunIsPunching(GunHand *g) {
    if (g != 0 && g->chr < lvnumplayers) {
        GunPlayer *p = &players[g->chr];
        if (g->type == 0 && p->prop != 0 && p->unk2f4 != 0 && (p->prop->ob->flags & 0x8000)) {
            return 1;
        }
    }
    return 0;
}

/**
 * Tests whether the current gun uses auto aim. Gun types 6 and 17 do not.
 *
 * @param g Gun owner data. May be null.
 * @return 1 when auto aim applies, otherwise 0.
 */
int gunDoesAutoAim(GunHand *g) {
    if (g != 0 && (g->type == 6 || g->type == 17)) {
        return 0;
    }
    return 1;
}

__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");
