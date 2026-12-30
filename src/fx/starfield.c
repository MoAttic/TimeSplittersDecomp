#include "../../include/starfield_layout.h"
#include "../../include/starfield.h"
/* TimeSplitters (USA) v2.00, fx/starfield.c. */
#include "../../include/lv.h"
#include "../../include/rnd.h"
#include "../../include/preload.h"
#include "../../include/timer.h"
const float spacefirestart[3] = { -20.0f, -10.0f, 90.0f };

/**
 * Preloads the textures used by the star field.
 * @behavior Preloads the two textures on level 17 only.
 */
void starfieldPreload(void) {
	if (lvlevelnum == 17) {
		preloadAddTexName(starfield_tex1, 0);
		preloadAddTexName(starfield_tex2, 0);
	}
}

/**
 * Places a star at random in the field.
 *
 * @behavior Gives the star random signs for depth and drift and a random grey blue colour.
 * @param i Star index.
 */
void setStar(int i)
{
	unsigned int r, g, b;
	stars[i].z = (newrnd() & 1) ? 1.0f : -1.0f;
	stars[i].dx = (newrnd() & 1) ? 1.0f : -1.0f;
	r = newrnd();
	g = newrnd();
	b = newrnd();
	stars[i].col = ((r % 28 + 100) << 16) + ((g % 28 + 100) << 8) + (b % 28 + 100);
}


/**
 * Restarts the star field and places every star.
 * @behavior On level 17, looks up the textures and reseeds the 200 stars and 50 fire particles.
 */
void starfieldRestart(void)
{
	int i;
	if (lvlevelnum != 17)
		return;
	starfieldtexnum = preloadGetTexName(starfield_tex1)->loaded.texture;
	spacefiretexnum = preloadGetTexName(starfield_tex2)->loaded.texture;
	for (i = 0; i < 200; i++) {
		stars[i].x = newrnd() * 2.3283064e-10f * 0.9f + 0.1f;
		stars[i].y = newrnd() * 2.3283064e-10f * 0.9f + 0.1f;
		stars[i].dz = (1.0f - stars[i].x) * (1.0f - stars[i].y) * 0.01f;
		setStar(i);
		stars[i].dy = newrnd() * 2.3283064e-10f;
	}
	for (i = 0; i < 50; i++) {
		unsigned int r, g, b;
		spacefires[i].v[0] = spacefirestart[0] + newrnd() * 2.3283064e-10f * 4.0f;
		spacefires[i].v[1] = spacefirestart[1] + newrnd() * 2.3283064e-10f * 2.0f;
		spacefires[i].v[2] = spacefirestart[2];
		spacefires[i].v[4] = (newrnd() * 2.3283064e-10f + 0.1f) * 0.01f;
		r = newrnd();
		g = newrnd();
		b = newrnd();
		spacefires[i].data.col = ((r % 28 + 100) << 16) + ((g % 28 + 50) << 8) + (b % 28 + 50);
		spacefires[i].v[3] = newrnd() * 2.3283064e-10f;
	}
}

/**
 * Resets the star field for a new level.
 * @behavior Calls starfieldRestart.
 */
void starfieldReset(void) {
	starfieldRestart();
}

/**
 * Moves the stars each frame.
 * @behavior Does nothing; the stars move while they are drawn.
 */
void starfieldTick(void) {
}

void *memdbAlloc(int);

/**
 * Emits one star quad.
 *
 * @behavior Appends one textured quad packet to the display list.
 * @param w Texture width.
 * @param h Texture height.
 * @param col Colour list.
 * @param i Star index.
 * @param a First corner.
 * @param b Second corner.
 * @param c Third corner.
 * @param d Fourth corner.
 */
static inline void drawParticle(int w, int h, unsigned int *col, int i,
		float *a, float *b, float *c, float *d)
{
#ifdef VERSION_EU
	const int yOffset = 30720;
#else
	const int yOffset = 30976;
#endif
	unsigned int *p = memdbAlloc(176);
	gfxtag->id = 48;
	*p = 0x6c0a8000;
	gfxtag->next = (unsigned int)p;
	p++;
	gfxtag->qwc = 11;
	gfxtag++;
	*p++ = 0x8001;
	*p++ = 0x90ae4000;
	*p++ = 0xeeeeeeee;
	*p++ = 14;
	*p++ = col[i];
	*p++ = 0x3f800000;
	*p++ = 1;
	*p++ = 0;
	*p++ = 0;
	*p++ = 0;
	*p++ = 3;
	*p++ = 0;
	*p++ = ((((unsigned int)(int)a[0] << 4) + 27648) & 65535) |
		((((unsigned int)(int)a[1] << 4) + yOffset) << 16);
	*p++ = (int)a[2];
	*p++ = 5;
	*p++ = 0;
	/* The strip visits a, c, b, d. All four depths are equal. */
	*p++ = h << 20;
	*p++ = 0;
	*p++ = 3;
	*p++ = 0;
	*p++ = ((((unsigned int)(int)c[0] << 4) + 27648) & 65535) |
		((((unsigned int)(int)c[1] << 4) + yOffset) << 16);
	*p++ = (int)b[2];
	*p++ = 5;
	*p++ = 0;
	*p++ = w << 4;
	*p++ = 0;
	*p++ = 3;
	*p++ = 0;
	*p++ = ((((unsigned int)(int)b[0] << 4) + 27648) & 65535) |
		((((unsigned int)(int)b[1] << 4) + yOffset) << 16);
	*p++ = (int)c[2];
	*p++ = 5;
	*p++ = 0;
	*p++ = (w << 4) | (h << 20);
	*p++ = 0;
	*p++ = 3;
	*p++ = 0;
	*p++ = ((((unsigned int)(int)d[0] << 4) + 27648) & 65535) |
		((((unsigned int)(int)d[1] << 4) + yOffset) << 16);
	*p++ = (int)d[2];
	*p++ = 5;
	*p++ = 0;
	*p++ = 0x140007fc;
	*p++ = 0x11000000;
	*p++ = 0;
}

void sceVu0MulMatrix(float *out, float *a, float *b);
void matrixVec3Mul4(float *m, float *in, float *out);

/**
 * Draws a list of special particles as quads.
 *
 * @behavior Projects each position, skips those outside the view volume and draws a quad sized by distance.
 * @param pos Particle positions.
 * @param col Particle colours.
 * @param count Number of particles.
 * @param w Texture width.
 * @param h Texture height.
 */
void specialParticlesGfx(float pos[][3], unsigned int *col, int count, int w, int h)
{
	float m[16], screen[4], clip[4], a[4], b[4], c[4], d[4];
	float scale = 60.0f / currentplayer->fov;
	int i;
	sceVu0MulMatrix(m, currentplayer->projection, currentplayer->view);
	for (i = 0; i < count; i++) {
		float inv;
		int outside, size;
		matrixVec3Mul4(m, pos[i], clip);
		if (clip[0] < -clip[3] || clip[0] > clip[3] ||
			clip[1] < -clip[3] || clip[1] > clip[3] ||
			clip[2] < -clip[3] || clip[2] > clip[3])
			outside = 1;
		else
			outside = 0;
		size = scale * 500.0f / clip[2];
		inv = 1.0f / clip[3];
		clip[0] *= inv;
		clip[1] *= inv;
		clip[2] *= inv;
		screen[0] = window.xc + window.hw * clip[0];
		screen[1] = window.yc + -window.hh * clip[1];
		screen[2] = clip[2] * -32767.0f + 32768.0f;
		a[0] = screen[0] - size;
		a[1] = screen[1] - size / 2;
		a[2] = screen[2];
		b[0] = screen[0] + size;
		b[1] = screen[1] - size / 2;
		b[2] = screen[2];
		c[0] = screen[0] - size;
		c[1] = screen[1] + size / 2;
		c[2] = screen[2];
		d[0] = screen[0] + size;
		d[1] = screen[1] + size / 2;
		d[2] = screen[2];
		if (!outside)
			drawParticle(w, h, col, i, a, b, c, d);
	}
}

int isroomvisible(int room);
int dlSetZB(int mode);
void dlSelectTextureKick(int texture);
int dlSetBlend(int mode);

/**
 * Draws the star field.
 * @behavior On level 17, ages and draws the star sets of whichever of rooms 11, 47 and 16 are visible. Room 47
 * also draws the 50 space fires with their own texture.
 */
void starfieldGfx(void)
{
	float pos[200][3];
	unsigned int col[200];
	float firePos[50][3];
	unsigned int fireCol[50] __attribute__((aligned(16)));
	StarOrigin origin;
	int visible;
	int showFire;
	int i, zb;

	if (lvlevelnum != 17)
		return;
	visible = 0;
	showFire = 0;

	if (isroomvisible(11)) {
		float depth11 = 88;

		origin = starOrigin11;
		visible = 1;
		for (i = 0; i < 200; i++) {
			float age = stars[i].dy;
			pos[i][0] = 0.0f + stars[i].x * stars[i].z * 150 * age;
			pos[i][1] = 0.0f + stars[i].y * stars[i].dx * 150 * age;
			pos[i][2] = -100.0f + depth11 * age;
			col[i] = (stars[i].col & 0xffffff) | ((unsigned int)(int)(age * 127) << 24);
			stars[i].dy = age + updateframesf * stars[i].dz;
			if (stars[i].dy >= 1) {
				stars[i].dy -= 1;
				setStar(i);
			}
		}
	}

	if (isroomvisible(47)) {
		float depth47 = 100;

		origin = starOrigin47;
		visible = 1;
		for (i = 0; i < 200; i++) {
			float life = 1 - stars[i].dy;
			pos[i][0] = 0.0f + stars[i].x * stars[i].z * 150 * life;
			pos[i][1] = 0.0f + stars[i].y * stars[i].dx * 150 * life;
			pos[i][2] = 40.0f + depth47 * stars[i].dy;
			col[i] = (stars[i].col & 0xffffff) | ((unsigned int)(int)(life * 127) << 24);
			stars[i].dy += updateframesf * stars[i].dz;
			if (stars[i].dy >= 1) {
				stars[i].dy -= 1;
				setStar(i);
			}
		}
		showFire = 1;
		{
			float fireDepth = 130;

			for (i = 0; i < 50; i++) {
				int alpha;
				firePos[i][0] = spacefires[i].v[0] * (1.0f - spacefires[i].v[3]);
				firePos[i][1] = spacefires[i].v[1] * (1.0f - spacefires[i].v[3]);
				firePos[i][2] = spacefires[i].v[2] + (fireDepth - spacefires[i].v[2]) * spacefires[i].v[3];
				alpha = (1.0f - spacefires[i].v[3]) * 127;
				if (spacefires[i].v[3] < 0.05f)
					fireCol[i] = ((unsigned int)alpha << 24) | 0x3355ff;
				else
					fireCol[i] = (spacefires[i].data.col & 0xffffff) | ((unsigned int)alpha << 24);
				spacefires[i].v[3] += updateframesf * spacefires[i].v[4];
				if (spacefires[i].v[3] >= 1)
					spacefires[i].v[3] -= 1;
			}
		}
	}

	if (isroomvisible(16)) {
		float depth16 = 300;

		origin = starOrigin16;
		visible = 1;
		for (i = 0; i < 200; i++) {
			float fade = (stars[i].dy - 0.5f) * 2;
			if (fade < 0)
				fade = -fade;
			pos[i][0] = 35.0f + stars[i].x * 200;
			pos[i][1] = 0.0f + stars[i].y * 150;
			pos[i][2] = -150.0f + depth16 * stars[i].dy;
			col[i] = (stars[i].col & 0xffffff) |
				((unsigned int)(int)((1.2f - stars[i].x) * (1 - fade) * 127) << 24);
			stars[i].dy += updateframesf * stars[i].dz;
			if (stars[i].dy >= 1) {
				stars[i].dy -= 1;
				setStar(i);
			}
		}
	}

	if (visible) {
		zb = dlSetZB(2);
		dlSelectTextureKick(starfieldtexnum);
#ifdef VERSION_US_1_1
		dlSetBlend(3);
#else
		dlSetBlend(2);
#endif
		specialParticlesGfx(pos, col, 200, 128, 128);
		if (showFire) {
			dlSelectTextureKick(spacefiretexnum);
			specialParticlesGfx(firePos, fireCol, 50, 128, 64);
		}
		dlSetZB(zb);
	}
}

Star stars[200] = { { 0 } };
Fire spacefires[50] = { { { 0 } } };
#ifdef VERSION_US_1_1
static int starfield_data_pad[2] __attribute__((section(".data"))) = { 0 };
#endif

/** Loaded texture number of the star sprite. */
int starfieldtexnum __attribute__((section(".sdata"))) = 0;

/** Loaded texture number of the space fire sprite. */
int spacefiretexnum __attribute__((section(".sdata"))) = 0;

/** Texture of the star sprite. */
const char starfield_tex1[] = "host0:textures/misc/glow_128.qpm";

/** Texture of the space fire sprite. */
const char starfield_tex2[] = "host0:textures/misc/explo_02b.qpm";

/** Centre of the star volume of room 11. */
const StarOrigin starOrigin11 = { { 0.0f, 0.0f, -100.0f } };

/** Centre of the star volume of room 47. */
const StarOrigin starOrigin47 = { { 0.0f, 0.0f, 40.0f } };

/** Centre of the star volume of room 16. */
const StarOrigin starOrigin16 = { { 35.0f, 0.0f, -150.0f } };
