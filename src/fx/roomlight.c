#include "../../include/roomlight_layout.h"
/* TimeSplitters (USA) v2.00, fx/roomlight.c. */
typedef struct {
	int mode;
	float speed;
	float phase;
	unsigned int mask;
	unsigned int col1;
	unsigned int col2;
	unsigned int cur;
} RoomLight;

typedef struct {
	int unk00;
	float unk04;
	float unk08;
	int unk0c;
	int unk10;
	int col;
} RoomLightInitial;

typedef struct {
	int unk00;
	int unk04;
	int unk08;
	int unk0c;
	int unk10;
	int unk14;
} Override;

extern int bgNumRooms;
extern RoomProp **roomprops;
extern int restart;

extern void *memAlloc(int size, int eter);

RoomLight *roomlights __attribute__((section(".sdata"))) = 0;
Override *overrides __attribute__((section(".sdata"))) = 0;
RoomLightInitial *roomlightinitial __attribute__((section(".sdata"))) = 0;

/**
 * Restarts the room light system and clears every light.
 */
void roomlightRestart(void)
{
	int i;
	register int j __asm__("$6");
	register int count __asm__("$14") = 0;
	int rooms;
	i = 0;
	if (bgNumRooms <= 0)
		return;
	do {
		register RoomLight *light __asm__("$5") = &roomlights[i + 1];
		RoomProp *rp;
		typedef struct {
			unsigned int *num;
			int pad[61];
			Override *list;
		} RoomData;
		register RoomData *data __asm__("$7");
		RoomProp **props;
		Override *base;
		RoomLightInitial *initial;
		__asm__("lw %0,%%gp_rel(roomprops)($28)" : "=r"(props));
		__asm__("lw %0,%%gp_rel(overrides)($28)" : "=r"(base));
		initial = roomlightinitial;
		rp = props[i + 1];
		if (initial) {
			RoomLightInitial *init = &initial[i];
			light->mode = init->unk00;
			light->speed = init->unk04;
			light->phase = init->unk08;
			light->mask = 0xf0f0f;
			light->col1 = init->unk0c;
			light->col2 = init->unk10;
		} else {
			light->mode = 0;
			light->speed = 0.0f;
			light->phase = 1.0f;
			light->mask = 0xf0f0f;
			light->col1 = 0xffffffff;
			light->col2 = 0xffffffff;
		}
		{
			register int stride __asm__("$3") = 48;
			data = (RoomData *)rp->unk20;
			data->list = (Override *)((char *)base + count * stride);
		}
		count += (int)*data->num;
		{
			register int limit __asm__("$3");
			j = 0;
			if ((int)*data->num * 2 > 0) {
				rooms = bgNumRooms;
				do {
					register Override *o __asm__("$2");
					register int size __asm__("$2") = 24;
					register Override *list __asm__("$5");
					register unsigned int *num __asm__("$4");
					__asm__("" : "+m"(data->num), "+m"(data->list));
					num = data->num;

					size = j * size;
					__asm__("" : "+r"(size));
					list = data->list;
					limit = (int)*num * 2;
					__asm__("" : "+r"(limit), "+r"(size));
					__asm__("addu %0,%1,%2" : "=r"(o) : "r"(size), "r"(list));
					__asm__("" : "+r"(o));
					o->unk00 = 0;
					o->unk04 = 0;
					o->unk08 = 0;
					o->unk0c = 0;
					o->unk10 = 0;
					o->unk14 = 0;
				} while (++j < limit);
			} else {
				rooms = bgNumRooms;
			}
		}
	} while (++i < rooms);
}

/**
 * Resets the room light system for a new level.
 */
void roomlightReset(void)
{
	int i;
	int count = 0;
	roomlights = memAlloc(((bgNumRooms + 1) * 28 + 15) & 0xfffffff0U, 1);
	for (i = 0; i < bgNumRooms; i++) {
		RoomProp *rp = roomprops[i + 1];
		count += *(int *)rp->unk20[0];
	}
	overrides = memAlloc(count * 48, 1);
	roomlightRestart();
}

/**
 * Ends the room light system.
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
 * @param src Source colours.
 * @param dst Destination colours.
 * @param count Number of colours.
 * @param col Tint colour.
 * @param fac Blend factor.
 */
void vtxlistcolour(unsigned *src, unsigned *dst, int count, unsigned col, unsigned fac)
{
    register unsigned colour __asm__("$3") = col;
    register unsigned scale __asm__("$2") = fac;
    register unsigned base __asm__("$8");
    register unsigned factors __asm__("$9");
    __asm__(".set push\n\t.set arch=r5900\n\t"
            "pextlb %0,$0,%2\n\tpextlb %0,$0,%0\n\t"
            "pextlb %1,$0,%3\n\tpextlb %1,$0,%1\n\t.set pop"
            : "=&r"(base), "=r"(factors) : "r"(colour), "r"(scale));
    for (;;) {
        register unsigned pixel __asm__("$7") = *src;
        register unsigned delta __asm__("$10");
        register unsigned result __asm__("$11");
        __asm__(".set push\n\t.set arch=r5900\n\t"
                "pextlb %0,$0,%0\n\tpextlb %0,$0,%0\n\t"
                "psubh %1,%0,%2\n\tpref 0,4(%3)\n\tpmulth %1,%1,%4\n\t.set pop"
                : "+r"(pixel), "=&r"(delta) : "r"(base), "r"(src), "r"(factors));
        __asm__("addi %0,%0,4\n\taddi %1,%1,4\n\taddi %2,%2,-1"
                : "+r"(src), "+r"(dst), "+r"(count));
        __asm__(".set push\n\t.set arch=r5900\n\t"
                "psrlh %0,%1,8\n\tpaddh %0,%2,%0\n\tpminh %0,%0,%3\n\t"
                "ppacb %0,$0,%0\n\tppacb %0,$0,%0\n\t.set pop"
                : "=&r"(result) : "r"(delta), "r"(base), "r"(pixel), "r"(count));
        __asm__("" : "+r"(result), "+r"(count));
        __asm__("" : "+r"(dst));
        dst[-1] = result;
        if (!count) return;
    }
}
typedef struct { int word[20]; } LightPart;
void obPrecalcDbufGfxData(LightInstance *inst);

/**
 * Applies a room light to an object instance.
 *
 * @param object Object instance.
 * @param light Light to apply.
 */
void obInstLight(void *object, RoomLight *light)
{
    LightInstance *inst = object;
    register int size __asm__("$4") = 80;
    register int *model __asm__("$6") = inst->model;
    LightPart *parts = (LightPart *)((char *)model - model[0] * size);
    int i;
    if (!inst->data) {
        obPrecalcDbufGfxData(inst);
        model = inst->model;
    }
    inst->index = 1 - inst->index;
    i = 0;
    if (model[0] <= 0)
        return;
    do {
        LightPart *part = &parts[i];
        register int *start __asm__("$2") = (int *)part->word[2];
        register int *chunk __asm__("$5");
        chunk = start;
        if (start) {
            register LightBuffer *output __asm__("$9");
            unsigned *dst;
            int count;
            register unsigned cur __asm__("$8");
            register unsigned mask __asm__("$7");
            register int off __asm__("$2");
            register unsigned ***table __asm__("$4");
            if (chunk[5] >= 0) {
                while (chunk[11] >= 0)
                    chunk += 6;
            }
            off = inst->index * 8;
            table = &inst->colours[0][0];
            cur = light->cur;
            __asm__("" : "+r"(cur));
            count = chunk[3] + chunk[4];
            output = &inst->buffers[i];
            __asm__("" : "+r"(output));
            dst = (*(unsigned ***)((int)table + off))[i];
            mask = light->mask;
            __asm__("" : "+r"(mask), "+r"(cur));
            output->word[3] = (int)dst;
            vtxlistcolour((unsigned *)part->word[8], dst, count, mask, cur);
        }
        start = (int *)part->word[3];
        chunk = start;
        if (start) {
            register LightBuffer *output __asm__("$9");
            unsigned *dst;
            int count;
            register unsigned cur __asm__("$8");
            register unsigned mask __asm__("$7");
            register int off __asm__("$2");
            register unsigned ***table __asm__("$4");
            if (chunk[5] >= 0) {
                while (chunk[11] >= 0)
                    chunk += 6;
            }
            off = inst->index * 8;
            cur = light->cur;
            __asm__("" : "+r"(cur));
            count = chunk[3] + chunk[4];
            output = &inst->buffers[i];
            table = &inst->colours[0][1];
            __asm__("" : "+r"(output));
            dst = (*(unsigned ***)((int)table + off))[i];
            mask = light->mask;
            __asm__("" : "+r"(mask), "+r"(cur));
            output->word[9] = (int)dst;
            vtxlistcolour((unsigned *)part->word[14], dst, count, mask, cur);
        }
    } while (++i < inst->model[0]);
}

#ifdef VERSION_US_1_1
/* Taking the room light's address first gives the register choice of this version. */
/**
 * Gets the light colour and intensity of a room.
 *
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
extern int updateframesi;
extern float updateframesf;
unsigned int newrnd(void);
float sinf(float x);

/**
 * Ticks every room light each frame. Animates colours by mode and speed.
 */
void roomlightTick(void)
{
    int i;
    for (i = 0; i < bgNumRooms; i++) {
        RoomLight *light = &roomlights[i + 1];
        RoomProp *rp = roomprops[i + 1];
        float amount;
        register float prior __asm__("$f20");
        int r, g, a;
        register int b __asm__("$6");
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
            /* The flicker path keeps the value in f20 between frame updates. */
            __asm__("" : "=f"(prior));
            amount = prior;
            if (updateframesi)
                amount = newrnd() * (1.0f / 4294967296.0f) < light->phase ? 1.0f : 0.0f;
            break;
        default:
            amount = 1.0f;
            break;
        }
        r = (light->col1 >> 24) & 255;
        g = (light->col1 >> 16) & 255;
        b = (light->col1 >> 8) & 255;
        a = (light->col1 >> 0) & 255;
        {
            register float dr __asm__("$f2") = ((int)((light->col2 >> 24) & 255) - r);
            register float dg __asm__("$f3") = ((int)((light->col2 >> 16) & 255) - g);
            float db = ((int)((light->col2 >> 8) & 255) - b);
            float da = ((int)((light->col2 >> 0) & 255) - a);
            r += (int)(amount * dr);
            g += (int)(amount * dg);
            b += (int)(amount * db);
            a += (int)(amount * da);
        }
        light->cur = ((unsigned)r << 24) | (g << 16) | (b << 8) | a;
        if (light->cur != 0xffffffff)
            obInstLight(rp->unk20, light);
    }
}
#undef ROOMLIGHT_FPS

/**
 * Sets the light mode of a room.
 *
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
