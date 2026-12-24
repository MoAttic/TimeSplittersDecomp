/* TimeSplitters (USA) v2.00, propsetup/propsetup.c. */
#include "../../include/sprintf.h"
#include "../../include/libm_math.h"
#include "../../include/lv.h"
#define PPROP(p) (*(PropsetupProp **)((char *)(p) + 384))

#include "../../include/propsetup_layout.h"
#include "../../include/propsetup.h"


#include "../../include/bg.h"
void propDelete(PropsetupProp *prop);
int propGetNewExtref(void);
PropsetupProp *propNew(int num, float x, float y, float z, float angle);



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
 * @behavior Formats lvlevelnum into the static propfileinname.
 * @return The shared name buffer, overwritten by the next call.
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
 * @behavior Has no side effects.
 * @return Always 1.
 */
int propEditable(void)
{
	return 1;
}

/**
 * Tells whether the editor may place a prop number.
 * @behavior Reads the proptable type. Has no side effects.
 * @param n Prop table index.
 * @return 1 when the type is 1 or 8, else 0.
 * @hazard n is not range checked.
 */
static int propEditValidPropnum(int n)
{
	int t = proptable[n].type;
	return t == 1 || t == 8;
}

/**
 * Deletes a prop from the editor.
 * @behavior Calls propDelete.
 * @param prop Prop to delete.
 */
static void propEditDelete(PropsetupProp *prop)
{
	propDelete(prop);
}

/**
 * Creates a prop at the aim point of the current player.
 * @behavior Calls propNew at the aim position, with the yaw of the aim direction in degrees (0 when
 *   its y is 1 or -1), and sets the external reference.
 * @param num Prop table index.
 * @param extref External reference for the prop, or -1 to take a new one from propGetNewExtref.
 * @return The new prop.
 * @hazard The propNew result is not checked for null.
 */
static PropsetupProp *propEditCreate(int num, int extref)
{
	struct {
		int unused;
		int num;
		float x, y, z, a;
	} s;
	PropsetupPlayer *p = currentplayer;
	PropsetupProp *prop;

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
 * Moves the held prop to where the current player aims.
 * @behavior Clears flag 0x20 on the prop, the player prop and its attachments, traces the aim line
 *   with bgLineTest into the player aim fields and hit, then sets flag 0x20 on all of them. Writes
 *   the prop position and yaw from the aim.
 * @param prop Prop being moved.
 * @note Flag 0x20 is set afterwards even where it was clear before.
 */
void propEditMove(PropsetupProp *prop)
{
	unsigned int flags = prop->flags & ~0x20;
	PropsetupPlayer *player = currentplayer;
	PropsetupProp *playerProp = player->prop_;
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
		PropsetupPlayer *active = currentplayer;
		PropsetupProp *attachment = data->attach1;
		PropsetupProp *activeProp = active->prop_;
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
 * Replaces a prop with the next placeable prop number in a direction.
 * @behavior Steps through prop numbers 0 to 713 with wrap, deletes the prop, creates one of the new
 *   number with the same external reference and stores the number in lasteditpropnum.
 * @param prop Prop being changed. It is deleted and the new prop is not returned.
 * @param dir Step, 1 or -1.
 * @bug The first candidate is tested before the wrap, so stepping down from 0 or up from 713 reads
 *   proptable out of range.
 */
void propEditChange(PropsetupProp *prop, int dir)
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
 * Draws the prop editor display.
 * @behavior Does nothing.
 */
void propEditGfx(void)
{
}
