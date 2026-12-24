#include "../../include/cartridge_layout.h"
#include "../../include/timer.h"
#include "../../include/cartridge.h"


void obInstSetAnim(void *, int, float);
void matrixRotZXY(float *, float, float, float);
void sceVu0MulMatrix(float *, float *, float *);

#include "../../include/fx.h"
void propDelete(void *prop);

CartridgeGroup cartridge_groups[1] __attribute__((section(".data"))) = {{0}};

/* The linker places the scale immediately after the four types.
 * The search probes its first word before rejecting a missing type. */
const int cartridge_table[4] __attribute__((section(".rodata"))) = {0xda, 0xdb, 0xdc, 0xdd};
static const double rodata_001 __attribute__((section(".rodata.p1"))) = 0.01;

static const double rodata_pad __attribute__((section(".rodata.p1"))) = 0.0;
/**
 * Empties the shell casing ring for a fresh level.
 *
 * @behavior Zeroes the whole of `cartridge_groups`, which resets the count, the oldest index and
 *     all 10 slots.
 * @note It does not delete the props of live casings. Call `cartridgesEnd` first when those props
 *     still exist.
 */
void cartridgesRestart(void)
{
	memset(cartridge_groups, 0, sizeof(CartridgeGroup));
}

/**
 * Module reset entry for shell casings.
 *
 * @behavior Calls `cartridgesRestart` and does nothing else.
 */
void cartridgesReset(void)
{
	cartridgesRestart();
}

/**
 * Releases the props owned by shell casings at teardown.
 *
 * @behavior Calls `propDelete` on the prop of each of the 10 slots that has one and clears that
 *     pointer.
 * @hazard The ring count and oldest index are left unchanged, so `cartridgesRestart` MUST run
 *     before the next `cartridgesTick`, which would otherwise read a null prop.
 */
void cartridgesEnd(void)
{
	int i, j;
	for (i = 0; i < 1; i++) {
		for (j = 0; j < 10; j++) {
			Cartridge *c = &cartridge_groups[i].items[j];
			if (c->prop) {
				propDelete(c->prop);
				c->prop = 0;
			}
		}
	}
}

CartridgeProp *propNew(int, float, float, float, float);
void matrixVecRotAligned(float *, float *);
unsigned int newrnd(void);
int getPropViewportDrawFlags(void);
/**
 * Ejects a spent shell casing for one shot, launched along the barrel with random scatter plus the
 * shooter's own motion.
 *
 * @behavior Spawns a casing prop with `propNew` in the current player's room and stores it in the
 *     10 slot ring. A full ring first deletes the oldest casing. It builds the casing matrix from
 *     the source rotation and the current player's matrix, sets velocity, spin, floor height (the
 *     shooter's Y) and age 0, moves the prop one step, then sets the draw flags of the slot by
 *     `player` and `remote`.
 * @param player player index that selects the viewport draw flags. 0 to 3 name a player. Other
 *     values are described in the notes.
 * @param remote 0 takes the muzzle points and rotation from the first person view. Nonzero takes
 *     them from the hand and the character prop.
 * @param type prop model of the casing, one of 218 to 221. Any other value spawns nothing.
 * @param hand hand data. Its `type` is always read for a local shot and its barrel points `a` and
 *     `b` are used when `remote` is nonzero.
 * @param view first person view data with barrel points and model. Read only when `remote` is 0.
 * @param gun gun data that gives the base scatter and the scale from barrel vector to velocity.
 * @param chr shooting character. Its prop gives the floor height and the motion since last frame.
 * @note A local shot from gun 23 subtracts 0.03 from the X scatter.
 * @bug With `remote` 0 and `player` above 3, or `remote` nonzero and `player` equal to 4, the draw
 *     flags of the slot keep their previous value.
 * @hazard `currentplayer` MUST be set and `updateframesf` MUST be nonzero, because the shooter
 *     velocity divides by it. The result of `propNew` is not checked.
 */
void addCartridge(int player, int remote, int type, CaseHand *hand, CaseModelState *view, CaseGun *gun,
                  CaseChr *chr) {
    float velocity[4], scatter[4], delta[4];
    CartridgeGroup *group;
    Cartridge *item;
    register CartridgeProp *prop asm("$2");
    CartridgeProp *source;
    register int i asm("$18");
    int index;
    for (i = 0; cartridge_table[i] != type && i < 4; i++) {
    }
    if (i >= 4) return;
    group = cartridge_groups;
    if (group->num >= 10) {
        group->num--;
        {
            CartridgeProp *old = (group->items + group->next)->prop;
            if (old) {
                propDelete(old);
                (group->items + group->next)->prop = 0;
            }
        }
        if (++group->next >= 10) group->next = 0;
    }
    index = group->next + group->num++;
    if (index >= 10) index -= 10;
    item = &group->items[index];
    if (!remote) {
        float m[16];
        {
            register int offset asm("$2") = i * 4;
            register const int *table asm("$3") = cartridge_table;
            __asm__("" : : "r"(offset));
            prop =
                propNew(*(const int *)((const char *)table + offset), view->a[0], view->a[1], view->a[2], 0);
        }
        item->prop = prop;
        prop->rx = prop->rz = 0;
        source = view->model;
        ((int *)prop)[35] = 1;
        prop->flags = 0;
        prop->room = currentplayer->prop->room;
        matrixRotZXY(m, source->rx * 3.1415927f / 180.0f, source->ry * 3.1415927f / 180.0f,
                     source->rz * 3.1415927f / 180.0f);
        sceVu0MulMatrix(item->matrix, ((float **)currentplayer)[443], m);
        {
            register int special asm("$3") = 23;
            item->matrix[14] = item->matrix[13] = item->matrix[12] = 0;
            __asm__("" : : "m"(item->matrix[13]));
            velocity[0] = (view->b[0] - view->a[0]) * gun->scale;
            velocity[1] = (view->b[1] - view->a[1]) * gun->scale;
            velocity[2] = (view->b[2] - view->a[2]) * gun->scale;
            {
                float x = gun->spread[0];
                register float y asm("$f4") = gun->spread[1];
                register float z asm("$f6") = gun->spread[2];
                scatter[1] = y;
                scatter[2] = z;
                scatter[0] = x;
            }
            if (hand->type == special) scatter[0] -= 0.03f;
        }
        matrixVecRotAligned(item->matrix, scatter);
    } else {
        float m[16];
        {
            register int offset asm("$2") = i * 4;
            register const int *table asm("$3") = cartridge_table;
            __asm__("" : : "r"(offset));
            prop =
                propNew(*(const int *)((const char *)table + offset), hand->a[0], hand->a[1], hand->a[2], 0);
        }
        source = chr->prop;
        prop->rx = prop->rz = 0;
        ((int *)prop)[35] = 1;
        prop->flags = 0;
        prop->room = currentplayer->prop->room;
        item->prop = prop;
        matrixRotZXY(m, source->rx * 3.1415927f / 180.0f, (source->ry + 180.0f) * 3.1415927f / 180.0f,
                     source->rz * 3.1415927f / 180.0f);
        sceVu0MulMatrix(item->matrix, ((float **)currentplayer)[443], m);
        item->matrix[14] = item->matrix[13] = item->matrix[12] = 0;
        velocity[0] = (hand->b[0] - hand->a[0]) * gun->scale;
        velocity[1] = (hand->b[1] - hand->a[1]) * gun->scale;
        velocity[2] = (hand->b[2] - hand->a[2]) * gun->scale;
        scatter[0] = gun->spread[0];
        scatter[1] = gun->spread[1];
        scatter[2] = gun->spread[2];
        matrixVecRotAligned(item->matrix, scatter);
    }
    item->prop->vel[0] = velocity[0] + (newrnd() * (1.0f / 4294967296.0f) - 0.5f) * 2 * scatter[0];
    item->prop->vel[1] = velocity[1] + (newrnd() * (1.0f / 4294967296.0f) - 0.5f) * 2 * scatter[1];
    {
        register CartridgeProp *origin asm("$2");
        CartridgeProp *prop;
        item->prop->vel[2] = velocity[2] + (newrnd() * (1.0f / 4294967296.0f) - 0.5f) * 2 * scatter[2];
        prop = item->prop;
        origin = chr->prop;
        delta[0] = (origin->pos[0] - ((float *)origin)[28]) / updateframesf;
        delta[1] = (origin->pos[1] - ((float *)origin)[29]) / updateframesf;
        delta[2] = (origin->pos[2] - ((float *)origin)[30]) / updateframesf;
        prop->vel[0] += delta[0];
        prop->vel[1] += delta[1];
        prop->vel[2] += delta[2];
        prop->pos[0] += prop->vel[0] * updateframesf;
        prop->pos[1] += prop->vel[1] * updateframesf;
        prop->pos[2] += prop->vel[2] * updateframesf;
        item->spin[0] = prop->vel[0] * 1000;
        item->spin[1] = 0;
        item->spin[2] = prop->vel[2] * 1000;
        item->floor = origin->pos[1];
        item->age = 0;
    }
    if (!remote) {
        if ((unsigned)player < 4) switch (player) {
            case 0:
                item->flags = 0x1000001;
                break;
            case 1:
                item->flags = 0x2000001;
                break;
            case 2:
                item->flags = 0x4000001;
                break;
            case 3:
                item->flags = 0x8000001;
                break;
            }
    } else {
        if ((unsigned)player < 5) switch (player) {
            case 0:
                item->flags = (getPropViewportDrawFlags() & 0xe000000) | 1;
                break;
            case 1:
                item->flags = (getPropViewportDrawFlags() & 0xd000000) | 1;
                break;
            case 2:
                item->flags = (getPropViewportDrawFlags() & 0xb000000) | 1;
                break;
            case 3:
                item->flags = (getPropViewportDrawFlags() & 0x7000000) | 1;
                break;
            }
        else
            item->flags = (getPropViewportDrawFlags() & 0xf000000) | 1;
    }
}

/* The assembler would append a private double to .rodata. The linked
 * threshold instead starts immediately after the model table. */
__asm__(".macro li.d dst, value\n"
        ".set push\n.set noat\n"
        "lui $1,%hi(cartridge_table+16)\n"
        "ld \\dst,%lo(cartridge_table+16)($1)\n"
        ".set pop\n.endm");

/**
 * Advances every live shell casing by one frame of falling, bouncing and spinning.
 *
 * @behavior For each casing from the oldest: hides it when its prop has no room, and at age 100 or
 *     more removes the oldest slot and deletes its prop. A new casing only starts its animation and
 *     takes the slot draw flags. Otherwise it integrates velocity, spin and gravity, damps
 *     horizontal speed by 0.97 per elapsed frame and bounces off the floor height, stopping once
 *     the bounce is slower than 0.01. It then rebuilds the model matrix and moves the prop to the
 *     current player's room.
 * @note Age counts `updateframesi`. The EU build uses stronger gravity and spins casings 1.2 times
 *     faster.
 */
void cartridgesTick(void) {
    int i, j, k;
    for (i = 0; i < 1; i++) {
        CartridgeGroup *group = cartridge_groups;
        int count = group->num;
        int index = group->next;
        for (j = 0; j < count; j++) {
            Cartridge *c = &group->items[index];
            CartridgeProp *p = c->prop;
            register CartridgeProp *obj asm("$18") = p;
            float m[16];
            if (++index >= 10) index = 0;
            if (!p->room) p->flags &= ~1;
            __asm__("" : "+r"(obj));
            if (c->age >= 100) {
                Cartridge *old = &group->items[group->next];
                group->num--;
                if (old->prop) {
                    propDelete(old->prop);
                    group->items[group->next].prop = 0;
                }
                if (++group->next >= 10) group->next = 0;
                continue;
            }
            if (!p->flags) {
                obInstSetAnim(p->ob, 1, 0.0f);
                p = c->prop;
                p->flags = c->flags | 0x40000000;
            } else {
                p->pos[0] += p->vel[0] * updateframesf;
                p->pos[1] += p->vel[1] * updateframesf;
                p->pos[2] += p->vel[2] * updateframesf;
#ifdef VERSION_EU
                p->rx += c->spin[0] * updateframesf * 1.2f;
                p->rz += c->spin[2] * updateframesf * 1.2f;
                p->vel[1] -= updateframesf * 0.0039200001f;
#else
                p->rx += c->spin[0] * updateframesf;
                p->rz += c->spin[2] * updateframesf;
                p->vel[1] -= updateframesf * 0.00272222236f;
#endif
                k = 0;
                if (updateframesi > 0) {
                    int more;
                    do {
                        more = ++k < updateframesi;
                        __asm__("" : "+m"(obj->pos[1]) : "r"(more), "r"(k));
                        obj->vel[0] *= 0.97f;
                        obj->vel[2] *= 0.97f;
                    } while (more);
                }
                if (obj->pos[1] <= c->floor) {
                    p->pos[1] = c->floor;
                    p->vel[1] *= -0.5f;
                    p->vel[0] *= 0.5f;
                    p->vel[2] *= 0.5f;
                    if (p->vel[1] < 0.01) {
                        ((Motion *)obj->vel)[2] = ((Motion *)obj->vel)[0] = ((Motion *)obj->vel)[1] = 0;
                        ((Motion *)c->spin)[2] = ((Motion *)c->spin)[1] = ((Motion *)c->spin)[0] = 0;
                    } else {
                        c->spin[0] = obj->vel[0] * 1000.0f;
                        c->spin[2] = obj->vel[2] * 1000.0f;
                    }
                }
            }
            c->age += updateframesi;
            matrixRotZXY(m, p->rx * 3.1415927f / 180.0f, 0.0f, p->rz * 3.1415927f / 180.0f);
            sceVu0MulMatrix(c->prop->ob->matrix, m, c->matrix);
            ((MatrixValue *)c->prop->ob->matrix)[12].f = 0;
            ((MatrixValue *)c->prop->ob->matrix)[13].f = 0;
            ((MatrixValue *)c->prop->ob->matrix)[14].f = 0;
            c->prop->room = currentplayer->prop->room;
        }
    }
}

__asm__(".purgem li.d");
