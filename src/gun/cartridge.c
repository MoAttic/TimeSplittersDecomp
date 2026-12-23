#include "../../include/cartridge_layout.h"


extern struct { int pad[96]; CartridgeProp *prop; } *currentplayer;
extern int updateframesi;
extern float updateframesf;
void obInstSetAnim(void *, int, float);
void matrixRotZXY(float *, float, float, float);
void sceVu0MulMatrix(float *, float *, float *);
typedef union { float f; void *p; } MatrixValue;
typedef enum { Stopped = 0, Moving = 1 } Motion;

extern void *memset(void *s, int c, unsigned int n);
extern void propDelete(void *prop);

CartridgeGroup cartridge_groups[1] __attribute__((section(".data"))) = {{0}};

/* The linker places the scale immediately after the four types.
 * The search probes its first word before rejecting a missing type. */
const int cartridge_types[4] __asm__("cartridge_table") __attribute__((section(".rodata"))) = {0xda, 0xdb, 0xdc, 0xdd};
static const double rodata_001 __attribute__((section(".rodata.p1"))) = 0.01;
extern const int cartridge_table[5];
static const double rodata_pad __attribute__((section(".rodata.p1"))) = 0.0;
/**
 * Clears the cartridge group.
 */
void cartridgesRestart(void)
{
	memset(cartridge_groups, 0, sizeof(CartridgeGroup));
}

/**
 * Resets the cartridge module, the same as a restart.
 */
void cartridgesReset(void)
{
	cartridgesRestart();
}

/**
 * Deletes the prop of every live cartridge.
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

typedef struct { int type; int pad[20]; float a[3], b[3]; } CaseHand;
typedef struct { int pad[3]; CartridgeProp *model; int more[3]; float a[3], b[3]; } CaseView;
typedef struct { int pad[81]; float spread[3], scale; } CaseGun;
typedef struct { int pad[755]; CartridgeProp *prop; } CaseChr;
CartridgeProp *propNew(int, float, float, float, float);
void matrixVecRotAligned(float *, float *);
unsigned int newrnd(void);
int getPropViewportDrawFlags(void);
/**
 * Spawns an ejected shell casing for a shot. It uses the first person view data for the local
 * player and the hand data for a remote one. When the ring of 10 is full the oldest casing is
 * dropped. The velocity comes from the barrel direction, a random scatter and the motion of the
 * shooter.
 *
 * @param player Player index. Selects the viewport draw flags.
 * @param remote Nonzero for a character seen by other players.
 * @param type Casing model type. Unknown types spawn nothing.
 * @param hand Hand data with the barrel points.
 * @param view First person view data.
 * @param gun Gun data with spread and scale.
 * @param chr Character data that holds the owner prop.
 * @note Quirk: register pins keep the original codegen. The type table is also read through a
 *     linked offset.
 */
void addCartridge(int player, int remote, int type, CaseHand *hand, CaseView *view, CaseGun *gun,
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
        __asm__("" : : "r"(chr));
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
 * Moves every live casing each frame. It applies gravity, bounces off the floor height, damps the
 * sideways speed, spins the model and removes casings older than 100 frames.
 *
 * @note Quirk: the EU build uses stronger gravity and a faster spin, and an asm macro loads the
 *     rest threshold from the type table.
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
