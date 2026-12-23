/* TimeSplitters (USA) v2.00, propsetup/propsetup.c. */
extern int sprintf(char *buf, char *fmt, ...);
extern float atan2f(float y, float x);

#define PPROP(p) (*(Prop **)((char *)(p) + 384))

typedef struct Prop {
	int extref;
	int num;
	int pad0[2];
	unsigned int flags;
	int pad1[7];
	float pos[3];
	int pad2[4];
	float angle;
	int pad3[68];
	struct PropData *data;
} Prop;

typedef struct PropData {
	char pad0[332];
	Prop *attach1;
	char pad1[104];
	Prop *attach2;
	char pad2[2532];
	float lineTestData[3];
} PropData;

typedef struct PropType {
	int type;
	int pad[6];
} PropType;

typedef struct Player {
	char pad0[152];
	float org[3];
	char pad1[220];
	Prop *volatile prop_;
	char pad2[408];
	int hitmode;
	char pad3[28];
	int hit;
	float aimpos[3];
	float aimdir[3];
} Player;

extern Prop *propNew(int num, float x, float y, float z, float angle);
extern int propGetNewExtref(void);
extern void propDelete(Prop *prop);
#include "../../include/bg.h"

extern int lvlevelnum;
extern Player *currentplayer;
extern PropType proptable[];

static int lasteditpropnum __attribute__((section(".sdata"))) = 194;
static void *pbuffer __attribute__((section(".sdata"))) = 0;
int pemode __attribute__((section(".sdata"))) = 1;
int aimprop __attribute__((section(".sdata"))) = 0;
int lastprop __attribute__((section(".sdata"))) = 0;
int curprop __attribute__((section(".sdata"))) = 0;
#ifdef VERSION_US_2_0
static float lastpropy __attribute__((section(".sdata"))) = -3.40282347e38f;
#endif
static int psize;
static char propfileinname[64];

/**
 * Builds the prop setup file name of the current level.
 *
 * @return The shared name buffer.
 */
char *propFileInName(void)
{
	sprintf(propfileinname, "host0:propsetup/data/level%d.raw", lvlevelnum);
	return propfileinname;
}

#ifdef VERSION_US_2_0
const float propeditaxis[4] = {0, 1, 0, 0};
#endif

/**
 * Tells whether props may be edited.
 *
 * @return Always 1.
 */
int propEditable(void)
{
	return 1;
}

/**
 * Tells whether a prop number may be placed by the editor. Only prop types 1 and 8 qualify.
 *
 * @param n Prop table index.
 * @return Nonzero when valid.
 */
static int propEditValidPropnum(int n)
{
	int t = proptable[n].type;
	return t == 1 || t == 8;
}

/**
 * Deletes a prop from the world.
 *
 * @param prop Prop to delete.
 */
static void propEditDelete(Prop *prop)
{
	propDelete(prop);
}

/**
 * Creates a prop at the aim point of the current player.
 *
 * @param num Prop table index.
 * @param extref External reference value for the new prop.
 * @return The new prop.
 */
static Prop *propEditCreate(int num, int extref)
{
	struct {
		int unused;
		int num;
		float x, y, z, a;
	} s;
	Player *p = currentplayer;
	Prop *prop;

	s.num = num;
	s.x = p->aimpos[0];
	s.y = p->aimpos[1];
	s.z = p->aimpos[2];
	if (p->aimdir[1] == 1.0f || p->aimdir[1] == -1.0f)
		s.a = 0;
	else
		s.a = atan2f(p->aimdir[0], p->aimdir[2]) * 180.0f / 3.14159265f;
	prop = propNew(s.num, s.x, s.y, s.z, s.a);
	if (extref != -1)
		prop->extref = extref;
	else
		prop->extref = propGetNewExtref();
	return prop;
}

/**
 * Moves the held prop to the aim position of the current player.
 *
 * @param prop Prop being moved.
 */
void propEditMove(Prop *prop)
{
	unsigned int flags = prop->flags & ~0x20;
	Player *player = currentplayer;
	Prop *playerProp = player->prop_;
	PropData *data;
	int mode;
	int hit;
	float *aimPosition;
	float *aimDirection;

	prop->flags = flags;
	data = playerProp->data;
	playerProp->flags &= ~0x20;
	if (data->attach1)
		data->attach1->flags &= ~0x20;
	if (data->attach2)
		data->attach2->flags &= ~0x20;

	aimDirection = player->aimdir;
	aimPosition = player->aimpos;
	mode = player->hitmode;
	if (!mode)
		mode = 1;
	hit = bgLineTest(mode, player->org, PPROP(player)->data->lineTestData,
		1, aimPosition, aimDirection, 0, 0, 0, 0);
	{
		Player *active = currentplayer;
		Prop *attachment = data->attach1;
		Prop *activeProp = active->prop_;
		float angle;

		/* Keep the prop reload ahead of the hit result store. */
		__asm__ ("" : "+r" (active) : "r" (activeProp));
		active->hit = hit;
		activeProp->flags |= 0x20;
		if (attachment)
			attachment->flags |= 0x20;
		if (data->attach2)
			data->attach2->flags |= 0x20;

		prop->pos[0] = active->aimpos[0];
		prop->pos[1] = active->aimpos[1];
		prop->pos[2] = active->aimpos[2];
		angle = atan2f(active->aimdir[0], active->aimdir[2]) * 180.0f / 3.14159265f;
		prop->flags |= 0x20;
		prop->angle = angle;
	}
}

/**
 * Steps a prop to the next valid prop number in a direction. Wraps at both ends of the table,
 * whose last index is 713.
 *
 * @param prop Prop being changed.
 * @param dir Step of 1 or -1.
 */
void propEditChange(Prop *prop, int dir)
{
	int extref = prop->extref;
	int n = prop->num + dir;

	while (!propEditValidPropnum(n)) {
		n += dir;
		if (n < 0)
			n = 713;
		if (n > 713)
			n = 0;
	}
	propEditDelete(prop);
	propEditCreate(n, extref);
	lasteditpropnum = n;
}

/**
 * Draws the prop editor display. Does nothing.
 */
void propEditGfx(void)
{
}
