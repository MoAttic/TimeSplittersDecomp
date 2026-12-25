#include "../../include/roomlight_layout.h"
#include "../../include/roomlight.h"
/* TimeSplitters (USA) v2.00, fx/roomlight.c. */
#include "../../include/bg.h"
#include "../../include/boss.h"
#include "../../include/mem.h"
#include "../../include/timer.h"

RoomLight *roomlights __attribute__((section(".sdata"))) = 0;
Override *overrides __attribute__((section(".sdata"))) = 0;
RoomLightInitial *roomlightinitial __attribute__((section(".sdata"))) = 0;

/**
 * Restarts the room light system and clears every light.
 * @behavior Sets each room light from roomlightinitial, or to constant full white without one, and clears each
 * room's slice of the override block.
 * @note A register pin, two barriers and one addu remain in the override clearing loop: they reload the model and the
 * table on every pass, which plain C hoists out of the loop.
 */
void roomlightRestart(void)
{
	int i;
	int j;
	int count = 0;
	int rooms;
	i = 0;
	if (bgNumRooms <= 0)
		return;
	do {
		RoomLight *light = &roomlights[i + 1];
		RoomProp *rp;
		register RoomLightData *data __asm__("$7");
		RoomProp **props = roomprops;
		RoomLightInitial *initial = roomlightinitial;
		Override *base = overrides;
		rp = props[i + 1];
		if (initial) {
			RoomLightInitial *init = &initial[i];
			light->mode = init->mode;
			light->speed = init->speed;
			light->phase = init->phase;
			light->mask = 0xf0f0f;
			light->col1 = init->col1;
			light->col2 = init->col2;
		} else {
			light->mode = 0;
			light->speed = 0.0f;
			light->phase = 1.0f;
			light->mask = 0xf0f0f;
			light->col1 = 0xffffffff;
			light->col2 = 0xffffffff;
		}
		data = (RoomLightData *)rp->ob;
		data->overridePtrs = base + count * 2;
		count += data->model->numparts;
		{
			int limit;
			j = 0;
			if (data->model->numparts * 2 > 0) {
				rooms = bgNumRooms;
				do {
					Override *o;
					int size = 24;
					Override *list;
					ObModel *model;
					__asm__("" : "+m"(data->model), "+m"(data->overridePtrs));
					model = data->model;

					size = j * size;
					__asm__("" : "+r"(size));
					list = data->overridePtrs;
					limit = model->numparts * 2;
					__asm__("" : "+r"(limit), "+r"(size));
					__asm__("addu %0,%1,%2" : "=r"(o) : "r"(size), "r"(list));
					o->mode = 0;
					o->speed = 0;
					o->phase = 0;
					o->col1 = 0;
					o->col2 = 0;
					o->col3 = 0;
				} while (++j < limit);
			} else {
				rooms = bgNumRooms;
			}
		}
	} while (++i < rooms);
}

/**
 * Resets the room light system for a new level.
 * @behavior Allocates roomlights and an override block sized for every room part, then calls roomlightRestart.
 */
void roomlightReset(void)
{
	int i;
	int count = 0;
	roomlights = memAlloc(((bgNumRooms + 1) * 28 + 15) & 0xfffffff0U, 1);
	for (i = 0; i < bgNumRooms; i++) {
		RoomProp *rp = roomprops[i + 1];
		count += ((RoomLightSet *)rp->ob)->model->numparts;
	}
	overrides = memAlloc(count * 48, 1);
	roomlightRestart();
}

/**
 * Ends the room light system.
 * @behavior Drops roomlights unless the level is restarting; the memory itself is not freed here.
 */
void roomlightEnd(void)
{
	if (!restart) {
		roomlights = 0;
	}
}

/**
 * Tints a vertex colour list by a colour and a factor.
 *
 * @behavior Writes, per 8 bit channel, col + (source - col) * fac / 256, limited to the source channel.
 * @param src Source colours.
 * @param dst Destination colours.
 * @param count Number of colours. MUST be above 0.
 * @param col Tint colour.
 * @param fac Blend factor.
 */
void vtxlistcolour(unsigned *src, unsigned *dst, int count, unsigned col, unsigned fac)
{
    /* EE parallel byte arithmetic has no C form. */
    __asm__ __volatile__(
        ".set push\n\t.set arch=r5900\n\t.set noreorder\n\t"
        "pextlb $8,$0,%3\n\tpextlb $8,$0,$8\n\t"
        "pextlb $9,$0,%4\n\tpextlb $9,$0,$9\n"
        "1:\n\t"
        "lw $7,0(%0)\n\t"
        "pextlb $7,$0,$7\n\tpextlb $7,$0,$7\n\t"
        "psubh $10,$7,$8\n\tpref 0,4(%0)\n\tpmulth $10,$10,$9\n\t"
        "addi %0,%0,4\n\taddi %1,%1,4\n\taddi %2,%2,-1\n\t"
        "psrlh $11,$10,8\n\tpaddh $11,$8,$11\n\tpminh $11,$11,$7\n\t"
        "ppacb $11,$0,$11\n\tppacb $11,$0,$11\n\t"
        "bnez %2,1b\n\t"
        "sw $11,-4(%1)\n\t"
        ".set pop"
        : "+r"(src), "+r"(dst), "+r"(count)
        : "r"(col), "r"(fac)
        : "$7", "$8", "$9", "$10", "$11", "memory");
}

void obPrecalcDbufGfxData(RoomLightSet *inst);

/* The double buffer state words of an instance, starting at active. */
#define BUFFER_STATE(inst) ((RoomLightBufferState *)&(inst)->active)

/**
 * Applies a room light to an object instance.
 *
 * @behavior Flips the instance's colour buffer, building the double buffers first if needed, and retints both
 * geometry chains of every part into it.
 * @param object Object instance, read as a RoomLightSet.
 * @param light Light to apply.
 */
void obInstLight(void *object, RoomLight *light)
{
    RoomLightSet *inst = object;
    int size = 80;
    ObModel *model = inst->model;
    LightPart *parts = (LightPart *)((char *)model - model->numparts * size);
    int i;
    if (!inst->dma[0][0]) {
        obPrecalcDbufGfxData(inst);
        model = inst->model;
    }
    BUFFER_STATE(inst)->index = 1 - BUFFER_STATE(inst)->index;
    i = 0;
    if (model->numparts <= 0)
        return;
    do {
        LightPart *part = &parts[i];
        register int *start __asm__("$2") = (int *)part->word[2];
        int *chunk;
        chunk = start;
        if (start) {
            LightBuffer *output;
            unsigned *dst;
            int count;
            register unsigned cur __asm__("$8");
            register unsigned mask __asm__("$7");
            int off;
            unsigned ***table;
            if (chunk[5] >= 0) {
                while (chunk[11] >= 0)
                    chunk += 6;
            }
            off = BUFFER_STATE(inst)->index * 8;
            table = (unsigned ***)&inst->data[0][0];
            cur = light->cur;
            count = chunk[3] + chunk[4];
            output = &((LightBuffer *)inst->overridePtrs)[i];
            dst = (*(unsigned ***)((int)table + off))[i];
            mask = light->mask;
            output->word[3] = (int)dst;
            vtxlistcolour((unsigned *)part->word[8], dst, count, mask, cur);
        }
        start = (int *)part->word[3];
        chunk = start;
        if (start) {
            LightBuffer *output;
            unsigned *dst;
            int count;
            register unsigned cur __asm__("$8");
            register unsigned mask __asm__("$7");
            int off;
            unsigned ***table;
            if (chunk[5] >= 0) {
                while (chunk[11] >= 0)
                    chunk += 6;
            }
            off = BUFFER_STATE(inst)->index * 8;
            cur = light->cur;
            count = chunk[3] + chunk[4];
            output = &((LightBuffer *)inst->overridePtrs)[i];
            table = (unsigned ***)&inst->data[0][1];
            dst = (*(unsigned ***)((int)table + off))[i];
            mask = light->mask;
            output->word[9] = (int)dst;
            vtxlistcolour((unsigned *)part->word[14], dst, count, mask, cur);
        }
    } while (++i < inst->model->numparts);
}
#undef BUFFER_STATE

#ifdef VERSION_US_1_1
/* Taking the room light's address first gives the register choice of this version. */
/**
 * Gets the light colour and intensity of a room.
 *
 * @behavior Returns the room's starting colour and the low byte of its current light; writes nothing on levels
 * without roomlightinitial.
 * @param room Room index.
 * @param col Receives the colour.
 * @param intensity Receives the intensity.
 * @return Nonzero when the room has a light.
 * @note Quirk: two build variants exist and share this name.
 */
int roomlightGetRoomColourIntensity(int room, unsigned int *col, unsigned int *intensity)
{
	if (roomlightinitial) {
		RoomLight *rl = &roomlights[room];
		*col = roomlightinitial[room - 1].col & 0xffffff00U;
		*intensity = rl->cur & 0xff;
		return 1;
	}
	return 0;
}
#else
/**
 * Gets the light colour and intensity of a room.
 *
 * @behavior Returns the room's starting colour and the low byte of its current light; writes nothing on levels
 * without roomlightinitial.
 * @param room Room index.
 * @param col Receives the colour.
 * @param intensity Receives the intensity.
 * @return Nonzero when the room has a light.
 * @note Quirk: two build variants exist and share this name.
 */
int roomlightGetRoomColourIntensity(int room, unsigned int *col, unsigned int *intensity)
{
	if (roomlightinitial) {
		*col = roomlightinitial[room - 1].col & 0xffffff00U;
		*intensity = roomlights[room].cur & 0xff;
		return 1;
	}
	return 0;
}
#endif

#ifdef VERSION_EU
#define ROOMLIGHT_FPS 50.0f
#else
#define ROOMLIGHT_FPS 60.0f
#endif

/* One 8 bit channel of the light colour, amount of the way from col1 to col2. */
#define ROOMLIGHT_LERP(shift) \
    (((light->col1 >> (shift)) & 255) + \
     (int)(amount * (int)(((light->col2 >> (shift)) & 255) - ((light->col1 >> (shift)) & 255))))

unsigned int newrnd(void);
float sinf(float x);

/**
 * Ticks every room light each frame. Animates colours by mode and speed.
 *
 * @behavior Updates cur of each light and retints the room unless the result is all ones.
 * @bug A flicker light (mode 3) sets no amount on a frame with updateframesi 0, so it uses whatever amount the
 * previous room of the loop left, or an undefined value for the first.
 */
void roomlightTick(void)
{
    int i;
    for (i = 0; i < bgNumRooms; i++) {
        RoomLight *light = &roomlights[i + 1];
        RoomProp *rp = roomprops[i + 1];
        float amount;
        int r, g, b, a;
        switch (light->mode) {
        case 0:
            amount = light->phase;
            break;
        case 1:
            light->phase += updateframesf * light->speed / ROOMLIGHT_FPS;
            if (light->phase >= 1.0f)
                light->phase -= 1.0f;
            amount = sinf(light->phase * 6.28318548f) * 0.5f + 0.5f;
            break;
        case 2:
            light->phase += updateframesf * light->speed / ROOMLIGHT_FPS;
            if (light->phase >= 1.0f)
                light->phase -= 1.0f;
            amount = light->phase >= 0.5f ? 1.0f : 0.0f;
            break;
        case 3:
            if (updateframesi)
                amount = newrnd() * (1.0f / 4294967296.0f) < light->phase ? 1.0f : 0.0f;
            break;
        default:
            amount = 1.0f;
            break;
        }
        r = ROOMLIGHT_LERP(24);
        g = ROOMLIGHT_LERP(16);
        b = ROOMLIGHT_LERP(8);
        a = ROOMLIGHT_LERP(0);
        light->cur = ((unsigned)r << 24) | (g << 16) | (b << 8) | a;
        if (light->cur != 0xffffffff)
            obInstLight(rp->ob, light);
    }
}
#undef ROOMLIGHT_FPS
#undef ROOMLIGHT_LERP

/**
 * Sets the light mode of a room.
 *
 * @behavior Overwrites the settings of the live light; mask and cur are left as they are.
 * @param room Room index.
 * @param mode Light mode.
 * @param col1 First colour.
 * @param col2 Second colour.
 * @param speed Animation speed.
 * @param phase Animation phase.
 */
void roomlightSet(int room, int mode, int col1, int col2, float speed, float phase)
{
	RoomLight *rl = &roomlights[room];
	rl->mode = mode;
	rl->speed = speed;
	rl->phase = phase;
	rl->col1 = col1;
	rl->col2 = col2;
}
