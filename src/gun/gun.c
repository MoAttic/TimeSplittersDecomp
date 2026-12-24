#include "../../include/gun_layout.h"
#include "../../include/gun.h"
/* TimeSplitters (USA) v2.00, gun/gun.c. */
#include "../../include/debugmenu.h"
#include "../../include/enemy.h"
#include "../../include/game.h"
#include "../../include/lv.h"
#include "../../include/timer.h"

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
 * Tops up the reserve ammo used by both guns of a combo.
 *
 * @behavior Sets the reserve of each gun's ammo type to `ammoinfo[].max`. Gun indexes outside 0 to
 *     29 are skipped.
 * @param chr character whose reserve is written.
 * @param combo index into `guncombos`. It MUST be valid.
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
        GunSoundInfo *info = &((GunSoundInfo *)guns)[id]; \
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
 * Queues the models and sounds of the guns a level can hand out, so they are loaded before play.
 *
 * @behavior Calls `propAddPreLoad` and `soundLoad` for the guns of the 5 combos from
 *     `lvGetGunComboNums`, plus the challenge combo (1 to 32) when `curgameparms[20]` has bit 0x20,
 *     then queues casing, projectile and mine prop models.
 * @note With the cheat in bit 0x20 of the cheat masks active, the alternate shot sounds are loaded
 *     instead of the normal ones.
 */
void gunPreload(void) {
    int *list = lvGetGunComboNums();
    int i;
    if (curgameparms[20] & 0x20) {
        int id = challengeGetSetup()[14];
        if (id > 0 && id <= 32) {
            ComboPair *combo = &guncombos[id];
            PRELOAD_GUN(combo->left);
            PRELOAD_GUN(combo->right);
        }
    }
    for (i = 0; i < 5; i++) {
        ComboPair *combo = &guncombos[list[i]];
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
 * Level restart hook of the gun module.
 *
 * @behavior Does nothing.
 */
void gunRestart(void) {
}

/**
 * Module reset entry for guns.
 *
 * @behavior Calls `gunRestart`, which does nothing.
 */
void gunReset(void) {
    gunRestart();
}

/**
 * Chooses the combo that a next weapon press selects.
 *
 * @behavior Walks `gunsinventory` forward from the current combo, wrapping, until
 *     `gunShouldSwitchTo` accepts an entry.
 * @param chr character holding the guns.
 * @return the accepted combo index, or `chr->combo` when the walk returns to its start.
 * @note With `curgameparms[20]` bit 0x20, `curgameparms[17]` 0 and reserve ammo of type 3,
 *     inventory slot 0 is skipped.
 * @hazard The walk never ends when nothing is accepted and it cannot return to its start: the
 *     current combo is not listed, or it sits in the skipped slot.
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
 * Picks the best ranked combo that the character could switch to now.
 *
 * @behavior Scans all 33 combos and keeps the lowest `rank` below 100 that `gunShouldSwitchTo`
 *     accepts.
 * @param g gun owner.
 * @return the combo index, or 0 when none qualifies.
 */
int getmostpowerfulcombo(GunHand *g) {
    int best = 0;
    int bestscore = 100;
    int i;
    for (i = 0; i < 33; i++) {
        if (guncombos[i].rank < bestscore && gunShouldSwitchTo(g, i)) {
            bestscore = guncombos[i].rank;
            best = i;
        }
    }
    return best;
}
/**
 * Chooses the combo that a previous weapon press selects.
 *
 * @behavior Walks `gunsinventory` backward from the current combo, wrapping, until
 *     `gunShouldSwitchTo` accepts an entry.
 * @param chr character holding the guns.
 * @return the accepted combo index, or `chr->combo` when the walk returns to its start.
 * @note With `curgameparms[20]` bit 0x20, `curgameparms[17]` 0 and reserve ammo of type 3,
 *     inventory slot 0 is skipped.
 * @hazard The walk never ends when nothing is accepted and it cannot return to its start: the
 *     current combo is not listed, or it sits in the skipped slot.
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
 * Moves the character off a combo that has run dry.
 *
 * @behavior Unless the combo may be kept with no ammo, sets the combo to `getmostpowerfulcombo`, or
 *     to 0 when that is the current one.
 * @param g gun owner whose combo is rewritten.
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
 * Transfers rounds from the reserve into one hand's clip.
 *
 * @behavior Moves as many rounds as the clip has room for and the reserve holds.
 * @param chr owner of the reserve ammo.
 * @param hand hand whose clip is filled. Its gun picks the ammo type and clip size.
 * @param view unused.
 * @return rounds moved. 0 when the reserve is empty or the gun has no positive clip size.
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

int gunBothHandsActive(GunHand *g);
void updateShotgunReload(ReloadState *view, GunFlashChr *hand);
GcuProp *propNew(int model, float x, float y, float z, float w);

/**
 * Begins a reload of one hand, or switches weapon when there is nothing to reload with.
 *
 * @behavior Ignored while the current shot delay runs. A gun with clip size -1 restarts its ready
 *     state from the reserve. A clip gun loads its clip, plays the reload sound and sets the view
 *     state. Gun 24 also creates two shell props for its reload animation. With no reserve it may
 *     call `changeToComboWithAmmo`.
 * @param chr character that owns the guns.
 * @param hand hand to reload.
 * @param view first person view state of that hand. It MUST NOT be null.
 * @param manual nonzero when the player asked, which suppresses the automatic weapon switch.
 * @param left nonzero for the left hand. With two guns held, the switch then waits until the other
 *     clip is also empty.
 */
void gunReload(GunChr *chr, GunFlashChr *hand, ReloadState *view, int manual, int left) {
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
                view->first->meshMode = view->first->meshModeNext = 2;
                view->first->room = currentplayer->index + 201;
                view->first->flags |= 0x40000000;
                view->second = propNew(222, 0.0f, 0.0f, 0.0f, 0.0f);
                view->second->meshMode = view->second->meshModeNext = 2;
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
 * Sounds a shot and its echo.
 *
 * @behavior Plays the shot sound and queues the echo at volume 40. Does nothing while
 *     `updateframesi` is not positive. The cheat in bit 0x20 swaps in the alternate shot sound.
 * @param hand hand that fired, which selects the gun.
 * @param right 0 takes the `left` sound record of the gun, nonzero the `right` one.
 * @param position sound position of three floats, or null for a flat sound.
 */
void gunFireSfx(GunFlashChr *hand, int right, float *position) {
    GunHandInfo *info;
    int shot;
    int echo;

    if (right == 0) {
        info = &((GunSoundInfo *)guns)[hand->type].left;
    } else {
        info = &((GunSoundInfo *)guns)[hand->type].right;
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

void *memset(void *, int, unsigned int);
void matrixTrans(float *, float, float, float);
void matrixTransRotY(float *m, float x, float y, float z, float ry);
void matrixTransRotZXY(float *m, float x, float y, float z, float rx, float ry, float rz);
void sceVu0MulMatrix(float *out, float *a, void *b);
void matrixVecRotAligned(float *, float *);
void matrixVecMul(float *, float *);
void addCartridge(int, int, int, HandCaseRec *, CaseFireState *, GunCaseRec *, GunChr *);

/**
 * Locates the ejection points of the first person gun and throws out a casing.
 *
 * @behavior Computes the barrel points of the hand model and of the view model, the latter in world
 *     space, then calls `addCartridge` when the fire mode names a casing and the gun has an
 *     ejection vertex. Returns early when a model is missing.
 * @param v first person view state. It MAY be null.
 * @param hand hand data whose barrel points are written.
 * @param gun gun record with the two ejection vertex indexes, -1 for none.
 * @param mode fire mode record. Entry 1 is the casing prop model, -1 for none.
 */
void fireCartridges(CaseFireState *v, HandCaseRec *hand, GunCaseRec *gun, int *mode) {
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
 * Shows the muzzle flash on the gun held in a hand.
 *
 * @behavior Sets flag bit 0 of the gun object.
 * @param c hand that fired. Its `info` and object MUST exist.
 */
void chrMuzzleFlash(GunFlashChr *c) {
    c->info->ob->flags |= 1;
}

unsigned int newrnd(void);
float sqrtf(float);
void matrixRotZXY(float *, float, float, float);
void matrixVecRot(float *, float *);
void matrixVecMulAligned(float *, float *);
int *particleNewGunSparks(int, float *, float *);
void particleSetViewmask(int *, int);
void statsAdd(int, int, float);
void statsAddGun(int, int, int, float);
void gunFire(NtgProp *prop, NtgShot *shot, int a, int b, float *vel, int c, int gun, int d);

/**
 * Releases the shot of one first person gun, with its recoil, effects, projectiles and sound.
 *
 * @behavior Spins barrel parts, flashes the muzzle, sets recoil and shake, spawns sparks and calls
 *     `gunFire` for 1 bullet (6 for bullet type 4, 3 for type 9) with random spread along the aim.
 *     It records shot statistics, ejects a casing, sounds the shot, marks the view as fired and
 *     starts the follow up state of guns 14 to 18 and 25.
 * @param view view state of the firing hand. It does nothing when the view, hand or models are
 *     missing.
 * @note View flag 2 cuts the spread of a single bullet to a tenth.
 */
void playerFireShots(ReloadState *view) {
    ShotState *v = (ShotState *)view;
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
    statsAdd(8, v->player, count);
    statsAddGun(0, v->player, chr->combo, count);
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
        gunFire((NtgProp *)v->prop, (NtgShot *)v->hand, (int)v,v->mode, vel, v->fired, v->player, full);
    }
    if (hand->type != 20) fireCartridges((CaseFireState *)v, (HandCaseRec *)hand, (GunCaseRec *)gun, (int *)info);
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

void gunDetonateRemoteMines(GunChr *);

/**
 * Handles one trigger pull of the local player, from ammo check to the shot.
 *
 * @behavior Does nothing while paused. Secondary fire of gun 15 detonates the placed mines instead.
 *     An empty clip reloads or clicks and an empty reserve clicks or switches weapon. Otherwise it
 *     takes the ammo cost, fills the view state and fires at once unless the gun delays its shot.
 * @param hand hand that fires.
 * @param view view state of that hand.
 * @param mode 0 for primary, 1 for secondary fire.
 * @param alt nonzero to charge the alternate cost.
 * @param left nonzero for the left hand.
 * @note The infinite ammo cheat (bit 8) and `curgameparms[20]` bit 128 skip the ammo cost.
 */
void gunPlayerFire(GunFlashChr *hand, ReloadState *view, int mode, int alt, int left) {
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
        hand->shotTimer = 0;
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


int curAnim(ChrShotProp *, int);
int moveFindRoom(float *, float, float);
double sqrt(double);
double shotSqrt(double) __asm__("sqrt");
double fptodp(float);
void propDamage(ChrShotProp *, ChrShotProp *, float *, int, int, int, int, int, float);
#define SHOT_LEN2(a) ((a)[0] * (a)[0] + (a)[1] * (a)[1] + (a)[2] * (a)[2])
#define SHOT_SCALE(a) \
    do { \
        register float inv asm("$f5"); \
        inv = 1.0 / sqrt(SHOT_LEN2(a)); \
        (a)[0] *= inv; \
        (a)[1] *= inv; \
        (a)[2] *= inv; \
    } while (0)
/* All three editions share the rounded upper half of %hi(gunGuns).
 * Keep the load in the branch delay slot and relocate the low half below. */
enum { GUN_TABLE_HIGH_HALF = 0x360000 };
#define GUN_TABLE_HIGH ((GunInfo *)GUN_TABLE_HIGH_HALF)
#define SHOT_RAND (newrnd() * (1.0f / 4294967296.0f))

/**
 * Fires a computer character's gun at its current target.
 *
 * @behavior Aims by target kind and places the muzzle from the model, then calls `gunFire` with
 *     spread and sounds the shot. A computer character target that is off screen is damaged
 *     directly with `propDamage`, scaled by the difficulty of the shooter and its miss factor. Does
 *     nothing without a target, a room or elapsed time.
 * @param prop shooter. Its room MAY be rewritten when it is not drawn.
 * @param hand hand that fires.
 * @param mode fire mode 0 or 1. It only affects the direct damage path, as projectiles always use
 *     mode 0.
 * @note The muzzle flash and shot timer are updated even when the aim is too far off and no bullet
 *     leaves. Bullet type 4 fires 3 pellets here, not the 6 of a player.
 * @bug The distance to the target uses the X offset for all three terms.
 * @hazard Target kinds other than 1, 8 and 256 leave the aim point unset.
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
                    hand->shotTimer = 0;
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
                hand->shotTimer = (int)curgameparms[27] / 40.0f * 8 * SHOT_RAND;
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
        gunFire((NtgProp *)prop, (NtgShot *)hand,0, 0, chr->aim, 2, chr->index, 1);
        gunFireSfx(hand, 0, prop->pos);
        return;
    } else {
        model = (ChrShotProp *)hand->info;
        tableHigh = GUN_TABLE_HIGH;
        base = model->model->base;
        seg = (FuseSeg *)base - *base;
    }
    hand->shotTimer = 0;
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
        gunFire((NtgProp *)prop, (NtgShot *)hand,0, 0, vel, 2, chr->index, 1);
        propershots++;
    }
    gunFireSfx(hand, 0, prop->pos);
}
#undef SHOT_RAND
#undef GUN_TABLE_HIGH
#undef SHOT_SCALE
#undef SHOT_LEN2

unsigned int newrnd(void);
float sqrtf(float);
void statsAdd(int, int, float);

/**
 * Fires the gun of a remotely operated prop.
 *
 * @behavior Refills the clip, then once the gun delay has passed flashes the muzzle, takes the
 *     muzzle point and direction from the model, calls `gunFire` and sounds the shot. Prop 425
 *     alternates two barrels, aims with its owner's aim and spread when it has one and records
 *     statistics 8 and 62.
 * @param prop operated prop.
 * @param hand gun hand data of the prop.
 * @param right 0 for fire mode 0, nonzero for fire mode 1.
 * @param repeat picks the second of the two shot delays when nonzero.
 * @param kind shot source code passed to `gunFire`.
 * @param player player index credited with the shot.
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
        register RemoteSegment *s = model->segment;
        seg = s - s->index;
    }
    other = model;
    state = prop->state;
    hand->clip[gun->ammotype] = gun->clipsize ? gun->clipsize : 1;
    info = &gun->modes[1].remote;
    if (!right) info = &gun->modes[0].remote;
    if (updateframesi <= 0) return;
    {
        register int elapsed asm("$2") = hand->shotTimer;
        register int delay = repeat ? info->delay[1] : info->delay[0];
        if (elapsed < delay) return;
    }
    if (prop->type == 425) {
        part = 3;
        model->flags &= ~3;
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
    hand->shotTimer = 0;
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
        statsAdd(8, player, 1.0f);
        statsAdd(62, player, 1.0f);
    }
    gunFire((NtgProp *)prop, (NtgShot *)hand,0, right, vel, kind, player, 1);
    gunFireSfx(hand, right, prop->pos);
}

float sqrtf(float);

/**
 * Has a computer character lob a grenade from its hand toward a target.
 *
 * @behavior Only for a character that is drawn and lacks flag 0x80: scales `vel` by the distance to
 *     the target and calls `gunFire` with gun 13.
 * @param prop thrower.
 * @param[in,out] vel throw direction, three floats. It is scaled in place.
 * @param target prop being thrown at.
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
 * Reports what a hand's gun shoots in primary fire.
 *
 * @behavior Reads the gun table through `g->gunIds`.
 * @param g gun owner.
 * @return the bullet type of fire mode 0.
 */
int gunGetBulletType(GunHand *g) {
    return guns[g->gunIds[0]].modes[0].shot.type;
}

FireEffect *bulletNew(int type);
int particleNewTracer(int *, float *, float *, int);
int particleNewPulse(int *, int, float *, float *, int);
void propSetMtxRoll(GcuProp *, void *, float *, float);

/**
 * Spawns one bullet for a shot and sets up its flight, visuals and ownership.
 *
 * @behavior Takes a slot from `bulletNew`, copies damage, force and radius from the fire mode, adds
 *     tracer, pulse or model props by bullet type, and records remote mines on the shooter,
 *     dropping the oldest of 20. Sources other than 3 and 4 also record the shot on the shooter.
 * @param prop shooter.
 * @param hand shot data naming the gun and muzzle position.
 * @param viewAddr address of the first person view state. Read only when `source` is 1, otherwise
 *     it MAY be 0.
 * @param right 0 for fire mode 0, nonzero for fire mode 1.
 * @param velocity bullet velocity, three floats.
 * @param source 1 for the local player's view, 2 for a computer character. 3 and 4 leave the
 *     shooter record alone.
 * @param player player or character index credited with the bullet.
 * @param id value stored in the bullet, 0 for the extra pellets of a shotgun blast.
 * @note A held gun 18 shot ages by its charge time and loses its velocity past 1.7 s (1.0 s in mode
 *     1).
 * @bug Bullet type 10 falls through into the type 11 colour, so both look the same.
 */
void gunFire(NtgProp *prop, NtgShot *hand, int viewAddr, int right, float *velocity, int source, int player, int id) {
    FireActor *actor = (FireActor *)prop->chr;
    FireState *view = (FireState *)viewAddr;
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
    b->hitCount = 0;
    b->radius = mode->radius;
    b->room = prop->room;
    b->velocity[0] = velocity[0];
    b->velocity[1] = velocity[1];
    b->velocity[2] = velocity[2];
    b->trail[0] = 0;
    b->trail[1] = 0;
    b->trailEmitter = 0;
    b->glowEmitter = 0;
    b->flags = 0;
    b->extra2 = 0;
    b->extra1 = 0;
    b->spin[0] = 0;
    b->targetSlot = -1;
    __asm__("" : : "m"(b->targetSlot) : "memory");
    b->spin[1] = 0;
    b->id = id;
    b->spin[2] = 0;
    b->timer = 0;
    b->shotCount = 0;
    b->active = 1;
    b->owner = prop;
    b->sourceHitId = 0;
    __asm__("" : : "m"(b->sourceHitId));
    b->sourceHitSlot = -1;
    b->lockState = 0;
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
        b->model->meshModeNext = 2;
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
        model->meshModeNext = 2;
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
        b->model->meshModeNext = 2;
        b->model->flags |= 0x40000000;
        break;
    case 16: {
        GcuProp *model;
        b->color[1] = 0.3f;
        b->color[2] = 0.3f;
        b->color[0] = 0.4f;
        model = propNew(227, hand->pos[0], hand->pos[1], hand->pos[2], 0);
        model->flags |= 0x40000000;
        model->meshModeNext = 2;
        b->model = model;
        b->extra2 = propNew(228, hand->pos[0], hand->pos[1], hand->pos[2], 0);
        b->extra2->flags |= 0x40000000;
        b->extra2->meshModeNext = 2;
        b->extra1 = propNew(229, hand->pos[0], hand->pos[1], hand->pos[2], 0);
        b->extra1->flags |= 0x40000000;
        b->extra1->meshModeNext = 2;
        break;
    }
    case 19:
        b->color[0] = 0;
        b->color[1] = 0;
        b->color[2] = 0;
        b->model = propNew(233, hand->pos[0], hand->pos[1], hand->pos[2], b->color[0]);
        b->model->meshModeNext = 2;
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

/**
 * Returns a view's reload animation to idle.
 *
 * @behavior Clears the reload fields. For guns 11 and 13 it also rebuilds the visible rounds from
 *     the clip count.
 * @param g view state.
 * @param c hand that names the gun and clip.
 */
void resetPlayerGunReload(ResetGun *g, GunFlashChr *c) {
    int type = c->type;
    g->reloadTimer = 0;
    g->reloadPhase = 0;
    if (type == 11 || type == 13) {
        g->shellA = 0;
        g->shellB = 0;
    }
    g->shellsLoaded = 0;
    if (c->type == 11 || c->type == 13) {
        int clip = c->clip[guns[c->type].ammotype];
        int i;
        if (clip > 0) {
            g->sub->ob->flags = 2;
        }
        for (i = 0; i < clip - 1; i++) {
            g->sub->ob->flags |= (256 >> i);
        }
    }
    g->reloadDone = 0;
    g->reloadAnim = -1;
    g->reloadStage = 0;
}

/**
 * Puts a first person view into its freshly drawn state.
 *
 * @behavior Clears the animation, sway, recoil and kick fields, sets state 5 and ready to fire,
 *     resets the reload and sets both idle timers to 1000.
 * @param g view state. Its model object MUST exist.
 * @param p hand data of that view.
 */
void resetPlayerGun(ResetGun *g, ResetGunOwner *p) {
    ResetGunSub *sub;
    g->animId = 0;
    sub = g->sub;
    g->swayX = 0;
    g->swayY = 0;
    g->swayZ = 0;
    g->recoilTimer = 0;
    g->recoilStep = 0;
    sub->animFrame = 0;
    sub->animSpeed = 0;
    sub->animBlend = 0;
    g->swayVel = 0;
    g->kickTimer = 0;
    g->kickVel = 0;
    g->kickOffset = 0;
    g->bobTimer = 0;
    g->bobPhase = 0;
    g->bobAmount = 0;
    g->aimTimer = 0;
    g->shellA = 0;
    g->shellB = 0;
    g->aimPhase = 0;
    g->idleTimer = 0;
    g->ejectTimer = 0;
    g->state = 5;
    g->fireReady = 1;
    resetPlayerGunReload(g, (GunFlashChr *)p);
    g->idleDelay = 1000;
    p->shotTimer = 1000;
}


void matrixRotZXY(float *, float, float, float);
void sceVu0UnitMatrix(float *);
void sceVu0CopyMatrix(float *, float *);
float powf(float, float);
int joyGetShockLeft(int);
int joyGetShockRight(int);
void joySetShock(int, int, int);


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
 * Animates the moving parts of the first person gun each frame.
 *
 * @behavior Resets the part matrices, fires a delayed shot once due, applies sway, recoil and spin
 *     to the model, may rumble the pad, and poses slide, barrel and lever parts by the fire mode
 *     data. Gun 20 ejects its casing from here.
 * @param v view state.
 * @param hand hand holding the gun.
 * @note Timing and damping constants differ between the three builds.
 */
void gunUpdateParts(PartsState *v, GunFlashChr *hand)
{
    PartsInfo *info = &((PartsInfo *)guns)[hand->type];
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
        playerFireShots((ReloadState *)v);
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
        fireCartridges((CaseFireState *)v, (HandCaseRec *)hand, (GunCaseRec *)info, (int *)mode);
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
 * Animates the break barrel reload and its two shells.
 *
 * @behavior Poses the barrel hinge by `v->angle`. The two shell props ride the barrel, or in state
 *     11 fly on by their velocity once per call.
 * @param v view state with the shell props.
 * @param hand unused.
 */
void updateShotgunReload(ReloadState *v, GunFlashChr *hand) {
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


void matrixVecMulAligned(float *m, float *v);
int *particleNewGunSparks(int a, float *pos, float *vel);
void particleSetViewmask(int *p, int m);

/**
 * Draws the burning fuse of a held explosive.
 *
 * @behavior Interpolates between the first two model vertices and spawns sparks there on two frames
 *     of every three, visible only to the current player.
 * @param g fuse gun data with its object.
 * @param frac position along the fuse, 0 at the first vertex to 1 at the second.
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
 * Gives a player the zoom levels of a gun.
 *
 * @behavior Copies the two field of view values from the gun table.
 * @param chr player record to write.
 * @param id gun index.
 */
void gunSetPlayerZoom(GunZoomPlayer *chr, int id) {
    GunInfo *g = &guns[id];
    chr->fov1 = g->fov1;
    chr->fov2 = g->fov2;
}
__asm__(".include \"asm/fn/gunUpdate.s\"");



void propDelete(GcuProp *p);
void propSetAttached(GcuProp *p, GcuObj *obj, int part, int mode);

CpgOb *gunNew(int obj, float x, float y, float z, float w);
void obInstSetAnim(void *inst, int anim, float t);

/**
 * Builds the first person view model and world prop for the gun now in a hand.
 *
 * @behavior Deletes the old hand prop, then creates the view model and hand prop, attaches it,
 *     resets the view, refills the clip from the reserve and sets the field of view. A left hand
 *     the character may not use only gets `state` 0.
 * @param g view state of the hand.
 * @param hand hand data naming the gun.
 * @param left nonzero for the left hand. Nothing more happens unless the right hand's gun matches
 *     the combo's right gun.
 * @note Every clip entry is zeroed before reloading, and this function does not return the old
 *     rounds to the reserve.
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
        ob->meshModeNext = 2;
        ob->meshMode = 2;
        ob->room = ((CpgPlayer *)currentplayer)->index + 201;
        ob->flags |= 0x40000000;
        g->sub = (ResetGunSub *)ob;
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
        g->state = 0;
    }
}


float sinf(float x);
int joyNewBut(int player);
void statsAdd(int stat, int player, float value);
void gunUpdate(ResetGun *gun, int left);
/**
 * Decides whether the current player's left gun should be drawn.
 *
 * @behavior Checks that the left hand is usable, holds a gun and that the right hand matches the
 *     combo.
 * @param hand left hand data.
 * @return 1 when visible, otherwise 0.
 */
int gunIsLeftGunVisible(GunFlashChr *hand) {
    GunChr *chr = currentplayer->prop->chr;
    if (gunLeftHandAble((GunHand *)chr) && hand->type != 0 && chr->right.type == guncombos[chr->combo].right) {
        return 1;
    }
    return 0;
}

/**
 * Fires the player's detonator.
 *
 * @behavior Explodes and forgets all recorded mines and plays sound 195 if there were any. Switches
 *     weapon when the reserve of ammo type 11 is empty.
 * @param chr owner of the mines.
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
 * Hides a character's muzzle flash.
 *
 * @behavior Clears flag bits 0 and 1 of the gun object, if the hand has one.
 * @param p character prop.
 * @param hand nonzero for the left hand, 0 for the right.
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
 * Keeps a character's held gun prop matching its combo.
 *
 * @behavior When the wanted gun changes, deletes the old prop and attaches a new one. An unusable
 *     hand holds nothing. It then sets flag bit 0 of the prop when `viewguns` is set and clears it
 *     otherwise.
 * @param p character prop.
 * @param left nonzero for the left hand.
 */
void gunChrUpdate(GcuOwner *p, int left) {
    GcuChr *chr = p->chr;
    int gun;
    GcuHand *h = left ? &chr->left : &chr->right;
    ComboPair *c = &guncombos[chr->combo];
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

/**
 * Runs the current player's weapon logic for one frame.
 *
 * @behavior Handles the weapon switch buttons, advances the walk bob, updates both views and builds
 *     a new gun for a hand in state 4. Records the right clip count in `righthandprevammo` and
 *     clears some character fields after 0.6 s.
 * @note Editing links or props forces combo 0. The EU build counts 50 frames per second.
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
            statsAdd(60, *(int *)chr, 1.0f);
            chr->combo = getnextcombo(chr);
        }
        if (joyNewBut(currentplayer->index) & ((TickPlayer *)currentplayer)->prev) {
            statsAdd(60, *(int *)chr, 1.0f);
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
    ((TickPlayer *)currentplayer)->recoilPitch = 0.0f;
    if (chr->right.type != -1) {
        righthandprevammo = chr->right.clip[guns[chr->right.type].ammotype];
    }
    gunUpdate(&((TickPlayer *)currentplayer)->right, 0);
    gunUpdate(&((TickPlayer *)currentplayer)->left, 1);
    if (((TickPlayer *)currentplayer)->right.state == 4) {
        gunCreatePlayerGun(&((TickPlayer *)currentplayer)->right, (GcuHand *)&chr->right, 0);
    }
    if (((TickPlayer *)currentplayer)->left.state == 4) {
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
 * Updates the weapons of every active computer character.
 *
 * @behavior Calls `enemyGunUpdate` for the `numactivechars` entries after the players in `chrinfo`.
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
 * Draws the current player's first person guns over the scene.
 *
 * @behavior Draws the player's gun room in three passes with different depth and blend modes, then
 *     restores the depth and dither modes. Draws nothing when the field of view is below 13.5.
 * @note The blend mode numbers differ on US 1.1. The blend mode is not restored.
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
 * Teardown hook of the gun module.
 *
 * @behavior Does nothing.
 */
void gunEnd(void) {
}

/**
 * Gives a character ammo without exceeding the carry limit.
 *
 * @behavior Adds to the reserve, then trims it so reserve plus loaded rounds is at most
 *     `ammoinfo[].max`.
 * @param chr owner.
 * @param ammotype ammo type.
 * @param amount rounds to add.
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
 * Counts the rounds of one ammo type already loaded in the held guns.
 *
 * @behavior Sums the clips of the hands of `chr->pendingCombo` whose gun uses the type.
 * @param chr owner of the guns.
 * @param ammotype ammo type.
 * @return loaded round count.
 */
int gunGetGunAmmo(GunChr *chr, int ammotype) {
    int left = 0, leftType = 0, right = 0, rightType = 0;
    int total = 0;

    if (guncombos[chr->pendingCombo].right != -1) {
        GunFlashChr *hand = &chr->right;
        char *view = currentplayer->rightView;
        if (view && hand) {
            int ammo = guns[guncombos[chr->pendingCombo].right].ammotype;
            right = hand->clip[ammo];
            rightType = ammo;
        }
    }
    if (guncombos[chr->pendingCombo].left != -1) {
        GunFlashChr *hand = &chr->left;
        char *view = currentplayer->leftView;
        if (view && hand) {
            int ammo = guns[guncombos[chr->pendingCombo].left].ammotype;
            left = hand->clip[ammo];
            leftType = ammo;
        }
    }
    if (rightType == ammotype) total += right;
    if (leftType == ammotype) total += left;
    return total;
}

/**
 * Decides whether a combo is a legal choice for a character right now.
 *
 * @behavior Requires ownership, and ammo counting reserve and loaded rounds for each gun unless the
 *     combo may be kept empty. A character without a usable left hand may not pick a combo with the
 *     current right gun.
 * @param g gun owner.
 * @param idx combo index. 0 is always allowed.
 * @return 1 when allowed, otherwise 0.
 */
int gunShouldSwitchTo(GunHand *g, int idx) {
    GunChr *chr = (GunChr *)g;
    int rightAmmo, leftAmmo, left, leftType, right, rightType;

    if (idx == 0) return 1;
    if (chr->inventory[idx]) {
        rightAmmo = 1;
        leftAmmo = 1;
        rightType = right = leftType = left = 0;

        if (guncombos[chr->pendingCombo].right != -1) {
            GunFlashChr *hand = &chr->right;
            char *view = currentplayer->rightView;
            if (view && hand) {
                int ammo = guns[guncombos[chr->pendingCombo].right].ammotype;
                right = hand->clip[ammo];
                rightType = ammo;
            }
        }
        if (guncombos[chr->pendingCombo].left != -1) {
            GunFlashChr *hand = &chr->left;
            char *view = currentplayer->leftView;
            if (view && hand) {
                int ammo = guns[guncombos[chr->pendingCombo].left].ammotype;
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
 * Switches to a gun that new ammo has made usable again, if the player's preference allows.
 *
 * @behavior Scans owned combos using the ammo type whose clip is empty and selects each whose rank
 *     is no worse than the combo then selected.
 * @param chr character that took the ammo. Non players are ignored.
 * @param ammotype ammo type taken.
 * @param flag nonzero to suppress the switch.
 * @note Only auto switch preferences 0 and 2 switch.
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
                if (!(guncombos[chr->combo].rank < guncombos[i].rank)) {
                    chr->combo = i;
                }
            }
        }
    }
}
/**
 * Decides whether a newly collected weapon should be drawn at once.
 *
 * @behavior Computer characters take any combo of equal or better rank. Players follow their auto
 *     switch preference: 0 any legal combo, 1 never, 2 only a legal one of equal or better rank.
 * @param chr character that picked up the weapon.
 * @param combo combo index picked up.
 * @return 1 to switch, otherwise 0.
 */
int gunShouldSwitchToOnPickup(GunChr *chr, int combo) {
    GunSwitchPlayer *player = chr->prop->player;
    int autoswitch = 0;
    if (player == 0) {
        return guncombos[combo].rank <= guncombos[chr->combo].rank;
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
            if (guncombos[chr->combo].rank < guncombos[combo].rank) {
                return 0;
            }
            return gunShouldSwitchTo((GunHand *)chr, combo);
        }
    }
    return 0;
}
/**
 * Debug hook for gun statistics.
 *
 * @behavior Does nothing.
 */
void gunDebugPrintStats(void) {
}

/**
 * Keeps the detonator selectable while its mines are still out.
 *
 * @behavior Checks the 20 mine entries for combo 19.
 * @param chr owner.
 * @param type combo index.
 * @return 1 when the combo is 19 and a mine is recorded, otherwise 0.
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
 * Tells whether the detonator has anything to set off.
 *
 * @behavior Checks the 20 mine entries.
 * @param chr owner of the mines.
 * @return 1 when one is recorded, otherwise 0.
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
 * Tells whether the character can use its left hand.
 *
 * @behavior Reads `g->x484`.
 * @param g gun owner.
 * @return 1 when `x484` is 0, otherwise 0.
 */
int gunLeftHandAble(GunHand *g) {
    return g->x484 == 0;
}

int gunRightHandAble(GunHand *g);
int gunLeftHandActive(GunHand *g);
int gunRightHandActive(GunHand *g);

/**
 * Tells whether the character can use its right hand.
 *
 * @behavior Reads `g->x484` and the game option bits.
 * @param g gun owner.
 * @return 0 when `x484` is set and `curgameparms[20]` has bit 0x800, otherwise 1.
 */
int gunRightHandAble(GunHand *g) {
    if (g->x484 != 0 && (curgameparms[20] & 0x800)) {
        return 0;
    }
    return 1;
}

/**
 * Tells whether the left hand is wielding a gun.
 *
 * @behavior Combines `gunLeftHandAble` with the combo's left gun.
 * @param g gun owner.
 * @return 1 when usable and armed, otherwise 0.
 */
int gunLeftHandActive(GunHand *g) {
    if (gunLeftHandAble(g) && guncombos[g->type].left != -1) {
        return 1;
    }
    return 0;
}
/**
 * Tells whether the right hand is wielding a gun.
 *
 * @behavior Combines `gunRightHandAble` with the combo's right gun.
 * @param g gun owner.
 * @return 1 when usable and armed, otherwise 0.
 */
int gunRightHandActive(GunHand *g) {
    if (gunRightHandAble(g) && guncombos[g->type].right != -1) {
        return 1;
    }
    return 0;
}

/**
 * Tells whether the character is dual wielding.
 *
 * @behavior Tests both hands.
 * @param g gun owner.
 * @return 1 when both are active, otherwise 0.
 */
int gunBothHandsActive(GunHand *g) {
    int left = gunLeftHandActive(g);
    int right = gunRightHandActive(g);
    return left && right;
}

/**
 * Detects a player in the middle of an unarmed punch.
 *
 * @behavior Checks for combo 0 with the punch field set and object flag 0x8000.
 * @param g gun owner. It MAY be null. Non players never punch.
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
 * Tells whether auto aim applies to the weapon held.
 *
 * @behavior Excludes combos 6 and 17.
 * @param g gun owner. It MAY be null.
 * @return 0 for combos 6 and 17, otherwise 1.
 */
int gunDoesAutoAim(GunHand *g) {
    if (g != 0 && (g->type == 6 || g->type == 17)) {
        return 0;
    }
    return 1;
}
