#include "../../include/starfield_layout.h"
/* TimeSplitters (USA) v2.00, fx/starfield.c. */
extern int lvlevelnum;
extern unsigned int newrnd(void);
extern void preloadAddTexName(const char *name, void *arg);

typedef struct {
	float x;
	float y;
	float z;
	float dx;
	float dy;
	float dz;
	unsigned int col;
} Star;

const float spacefirestart[3] = { -20.0f, -10.0f, 90.0f };

extern Star stars[200];
extern const char starfield_tex1[];
extern const char starfield_tex2[];

/**
 * Preloads the textures used by the star field.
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

StarTexture *preloadGetTexName(const char *);
extern const float fireOrigin[3] __asm__("spacefirestart");
extern int starfieldtexnum, spacefiretexnum;

/**
 * Restarts the star field and places every star.
 */
void starfieldRestart(void)
{
	int i;
	register int offset __asm__("$21");
	register float *x __asm__("$20");
	register float *y __asm__("$19");
	register Fire *base __asm__("$22");
	register unsigned int divisor __asm__("$18");
	if (lvlevelnum != 17)
		return;
	starfieldtexnum = preloadGetTexName(starfield_tex1)->tex;
	spacefiretexnum = preloadGetTexName(starfield_tex2)->tex;
	for (i = 0; i < 200; i++) {
		stars[i].x = newrnd() * 2.3283064e-10f * 0.9f + 0.1f;
		stars[i].y = newrnd() * 2.3283064e-10f * 0.9f + 0.1f;
		stars[i].dz = (1.0f - stars[i].x) * (1.0f - stars[i].y) * 0.01f;
		setStar(i);
		stars[i].dy = newrnd() * 2.3283064e-10f;
	}
	{
		register const float *start __asm__("$23");
		register int h1 __asm__("$2");
		register int h2 __asm__("$3");
		/* Keep the two address loads interleaved as in the EE build. */
		__asm__("lui %0,%%hi(spacefires)\n\tlui %1,%%hi(spacefirestart)\n\taddiu %2,%0,%%lo(spacefires)"
				: "=r"(h1), "=r"(h2), "=r"(base));
		__asm__("addiu %0,%1,%%lo(spacefirestart)" : "=r"(start) : "r"(h2));
		divisor = 28;
		offset = 0;
		y = &base[0].v[1];
		x = &base[0].v[0];
		do {
			register unsigned int r __asm__("$17");
			register unsigned int g __asm__("$16");
			unsigned int b;
			*x = start[0] + newrnd() * 2.3283064e-10f * 4.0f;
			{
				unsigned int value = newrnd();
				register const float *origin __asm__("$5");
				register float *out __asm__("$4");
				register Fire *entry __asm__("$2");
				float yy, z;

				/* Leave the branch delay slot for the origin address. */
				__asm__("daddu %0,%1,$0" : "=r"(out) : "r"(y) : "$5");
				origin = fireOrigin;
				yy = origin[1] + value * 2.3283064e-10f * 2.0f;
				z = start[2];
				entry = (Fire *)((char *)base + offset);
				*out = yy;
				entry->v[2] = z;
			}
			{
				unsigned int val = newrnd();
				register float *out __asm__("$4") = &y[3];
				*out = (val * 2.3283064e-10f + 0.1f) * 0.01f;
			}
			__asm__("" : "=r"(base) : "0"(base));
			r = newrnd();
			g = newrnd();
			b = newrnd();
			{
				register Fire *entry __asm__("$6") = (Fire *)((char *)base + offset);
				entry->data.col =
					((r % divisor + 100) << 16) + ((g % divisor + 50) << 8) + (b % divisor + 50);
			}
			{
				unsigned int val = newrnd();
				register float *out __asm__("$4") = &y[2];
				*out = val * 2.3283064e-10f;
			}
			x += 6;
			offset += 24;
			y += 6;
			{
				register int more __asm__("$2") = (int)x < (int)(base + 50);
				if (!more)
					break;
			}
		} while (1);
	}
}

/**
 * Resets the star field for a new level.
 */
void starfieldReset(void) {
	starfieldRestart();
}

/**
 * Moves the stars each frame.
 */
void starfieldTick(void) {
}

typedef struct {
	unsigned short qwc;
	unsigned char pad, id;
	unsigned int next, rest[2];
} DmaTag;

extern DmaTag *gfxtag;
void *memdbAlloc(int);

/**
 * Emits one star quad.
 *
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

typedef struct {
	int x0, x1, xc, w, hw, y0, y1, yc, h, hh;
} StarWindow;

extern StarWindow window;
extern StarPlayer *currentplayer;
void sceVu0MulMatrix(float *out, float *a, float *b);
void matrixVec3Mul4(float *m, float *in, float *out);

/**
 * Draws a list of special particles as quads.
 *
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

__asm__(
#ifdef VERSION_US_2_0
	".pushsection .rodata.p1,\"a\",@progbits\n"
	"\t.align 0\n"
	"\t.word 0x00000000\n"
#else
	".pushsection .rodata,\"a\",@progbits\n"
	"\t.p2align 3\n"
#endif
"starfield_tex1:\n"
	"\t.asciz \"host0:textures/misc/glow_128.qpm\"\n"
	"\t.space 7\n"
"starfield_tex2:\n"
	"\t.asciz \"host0:textures/misc/explo_02b.qpm\"\n"
	"\t.space 6\n"
	"starOrigin11:\n\t.float 0, 0, -100, 0\n"
	"starOrigin47:\n\t.float 0, 0, 40, 0\n"
	"starOrigin16:\n\t.float 35, 0, -150, 0, 0, 0\n"
	"\t.popsection\n"
);

typedef struct { float xyz[3]; } StarOrigin;
extern const StarOrigin starOrigin11, starOrigin47, starOrigin16;
extern float updateframesf;
extern Fire spacefires[50];
int isroomvisible(int room);
int dlSetZB(int mode);
void dlSelectTextureKick(int texture);
void dlSetBlend(int mode);

/* The EE issues the origin load between setup of the three position
   pointers. Defer compiler operations by name to share their operands. */
#define TAKE(op, args) ".macro " #op " " args "\n.purgem " #op "\n"
#define KEEP(op, name) TAKE(op, #name ":vararg") \
    ".macro " #name "\n.purgem " #name "\n" #op " \\" #name "\n.endm\n"
#define FOUR_ENDS ".endm\n.endm\n.endm\n.endm\n"

__asm__(TAKE(lui, "origin,originHi")
        TAKE(lui, "starsBase,starsHi")
        TAKE(addiu, "ptr,hi,originLo")
        TAKE(ldl, "pair,upper")
        TAKE(ldr, "pair2,lower")
        TAKE(lw, "last,tail")
        TAKE(sdl, "pair3,top")
        TAKE(sdr, "pair4,bottom")
        TAKE(sw, "last2,endSlot")
        TAKE(addiu, "base,src,starsLo")
        KEEP(li, visible)
        TAKE(li, "mask,bits")
        ".macro rgbHigh\n.purgem rgbHigh\nli $2,\\bits\n.endm\n"
        KEEP(li.s, one)
        KEEP(daddu, startIndex)
        KEEP(mtc1, zero)
        KEEP(addu, colourPtr)
        KEEP(li.s, radius)
        KEEP(addu, speedPtr)
        KEEP(li.s, distance)
        KEEP(daddu, starPtr)
        KEEP(sw, markVisible)
        KEEP(daddu, startOffset)
        KEEP(addu, yPtr)
        KEEP(addu, zPtr)
        TAKE(ori, "mask2,maskHi,low")
        ".macro rgbLow\n.purgem rgbLow\nori $2,$2,\\low\n.endm\n"
        "lui $2,\\starsHi\nlui $3,\\originHi\naddiu \\base,$2,\\starsLo\n"
        "distance\nvisible\nradius\nmarkVisible\nstartIndex\nzero\nyPtr\none\nzPtr\n"
        "addiu $2,$3,\\originLo\nldl $4,7($2)\nldr $4,0($2)\nlw $5,8($2)\n"
        "sdl $4,\\top\nsdr $4,\\bottom\nsw $5,\\endSlot\n"
        "colourPtr\nspeedPtr\nstarPtr\nstartOffset\n"
        "starPosition\n"
        FOUR_ENDS FOUR_ENDS FOUR_ENDS FOUR_ENDS FOUR_ENDS FOUR_ENDS ".endm\n");

/* The first room advances a byte offset and keeps a copy of the
   current star for the colour lookup. Use its base for the age field. */
__asm__(".macro starPosition\n"
        TAKE(addu, "entry,base,offset")
        KEEP(l.s, readX)
        KEEP(l.s, readZ)
        TAKE(lui, "copy,ageHi")
        KEEP(l.s, readDX)
        TAKE(addiu, "ageBase,hi,ageLo")
        TAKE(l.s, "y,yslot")
        KEEP(mul.s, xSlope)
        TAKE(addu, "age,left,right")
        TAKE(li, "size,bytes")
        KEEP(mul.s, ySlope)
        KEEP(l.s, readAge)
        KEEP(mul.s, scaleX)
        TAKE(mult, "product,index,step")
        "addu \\entry,\\base,\\offset\nreadX\nreadZ\ndaddu \\copy,\\entry,$0\n"
        "l.s \\y,4(\\copy)\nli $5,\\bytes\nreadDX\nxSlope\n"
        "addu \\entry,\\base,16\nmult $5,\\index,$5\nySlope\n"
        "addu \\age,\\offset,\\entry\nscaleX\nreadAge\nstarColour\n"
        FOUR_ENDS FOUR_ENDS FOUR_ENDS ".endm\n.endm\n.endm\n");

/* Interleave the first room's projection, colour packing and age update. */
__asm__(".macro starColour\n"
        KEEP(mul.s, depth)
        KEEP(li.s, startZ)
        KEEP(mul.s, scaleY)
        KEEP(l.s, frames)
        KEEP(mul.s, growX)
        KEEP(li.s, peak)
        TAKE(addu, "px,stack,xstep")
        KEEP(add.s, projectZ)
        KEEP(mul.s, growY)
        TAKE(addu, "py,ybase,ystep")
        TAKE(add.s, "x,zeroX,xvalue")
        TAKE(addu, "pz,zbase,zstep")
        KEEP(mul.s, opacity)
        TAKE(lw, "rgb,slot")
        TAKE(add.s, "y,zeroY,yvalue")
        TAKE(s.s, "sx,xslot")
        TAKE(and, "colour,input,mask")
        TAKE(cvt.w.s, "integer,alpha")
        TAKE(mfc1, "bits,from")
        KEEP(s.s, storeY)
        TAKE(s.s, "z,zslot")
        TAKE(sll, "packed,val,shift")
        KEEP(l.s, speed)
        TAKE(or, "dest,channels,high")
        KEEP(sw, storeColour)
        KEEP(mul.s, advance)
        "startZ\nscaleY\npeak\ngrowX\nframes\ndepth\naddu $2,\\stack,$5\n"
        "growY\naddu \\py,\\ybase,$5\nadd.s \\x,\\xvalue,\\zeroX\naddu $5,\\zbase,$5\n"
        "projectZ\nlw \\rgb,24($3)\nadd.s \\y,\\yvalue,\\zeroY\ns.s \\sx,0($2)\n"
        "opacity\nrgbHigh\nstoreY\nrgbLow\ns.s \\z,0($5)\nand \\colour,\\input,$2\n"
        "cvt.w.s $f0,\\alpha\nmfc1 $3,$f0\nspeed\nadvance\nsll $3,$3,\\shift\n"
        "or \\dest,\\channels,$3\nstoreColour\nstarFire\n"
        FOUR_ENDS FOUR_ENDS FOUR_ENDS FOUR_ENDS FOUR_ENDS FOUR_ENDS ".endm\n.endm\n.endm\n");

/* Swap the two fire constants along with their uses. */
__asm__(".macro starFire\n"
        KEEP(li.s, fieldDepth)
        "fieldDepth\n"
        KEEP(li.s, fieldRadius)
        KEEP(addu, fieldY)
        KEEP(li.s, fieldOne)
        "fieldOne\nfieldY\nfieldRadius\n"
        KEEP(li.s, fieldStart)
        "fieldStart\n"
        KEEP(li.s, brightness)
        "brightness\n"
        TAKE(li.s, "unit,unitValue")
        TAKE(li.s, "limit,limitValue")
        "li.s \\unit,\\limitValue\nli.s \\limit,\\unitValue\n"
        TAKE(sub.s, "delta,top,z")
        "sub.s \\delta,\\unit,\\z\n"
        TAKE(sub.s, "fade,one,t")
        "sub.s \\fade,\\limit,\\t\n"
        FOUR_ENDS FOUR_ENDS ".endm\n.endm\n.endm\n");
#undef FOUR_ENDS
#undef KEEP
#undef TAKE

/**
 * Draws the star field.
 */
void starfieldGfx(void)
{
	float pos[200][3];
	unsigned int col[200];
	float firePos[50][3];
	unsigned int fireCol[50] __attribute__((aligned(16)));
	StarOrigin origin;
	int visible;
	register int showFire __asm__("$30");
	int i, zb;

	if (lvlevelnum != 17)
		return;
	visible = 0;
	showFire = 0;

	if (isroomvisible(11)) {
		register Star *base __asm__("$18") = stars;
		register float one __asm__("$f20") = 1;
		register float zero __asm__("$f21") = 0;
		register float radius __asm__("$f22") = 150;
		register float distance __asm__("$f23") = 88;
		register int idx __asm__("$16") = 0;
		register unsigned int *tint __asm__("$19") = col;
		register char *speed __asm__("$23") = (char *)&base->dz;
		register Star *position __asm__("$22") = base;
		register int offset __asm__("$17") = 0;

		origin = starOrigin11;
		visible = 1;
		for (; idx < 200; idx++, tint++, speed += sizeof(Star), position++, offset += sizeof(Star)) {
			register Star *star __asm__("$3") = (Star *)(offset + (char *)base);
			register float *ages __asm__("$2") = &base->dy;
			float *dy = (float *)(offset + (char *)ages);
			register float age __asm__("$f4") = *dy;
			register float zbase __asm__("$f6") = -100.0f;
			register float opacity __asm__("$f3") = 127;
			register float x __asm__("$f1") = zero + position->x * star->z * radius * age;
			register float y __asm__("$f0") = zero + star->y * star->dx * radius * age;
			register float z __asm__("$f2") = zbase + distance * age;
			register unsigned int rgb __asm__("$4") = star->col;
			pos[idx][0] = x;
			pos[idx][1] = y;
			pos[idx][2] = z;
			*tint = (rgb & 0xffffff) | ((unsigned int)(int)(age * opacity) << 24);
			*dy = age + updateframesf * *(float *)speed;
			if (*dy >= one) {
				*dy -= one;
				setStar(idx);
			}
		}
	}

	if (isroomvisible(47)) {
		register float depth47 __asm__("$f24") = 100;

		origin = starOrigin47;
		visible = 1;
		for (i = 0; i < 200; i++) {
			pos[i][0] = 0.0f + stars[i].x * stars[i].z * 150 * (1 - stars[i].dy);
			pos[i][1] = 0.0f + stars[i].y * stars[i].dx * 150 * (1 - stars[i].dy);
			pos[i][2] = 40.0f + depth47 * stars[i].dy;
			col[i] = (stars[i].col & 0xffffff) | ((unsigned int)(int)((1 - stars[i].dy) * 127) << 24);
			stars[i].dy += updateframesf * stars[i].dz;
			if (stars[i].dy >= 1) {
				stars[i].dy -= 1;
				setStar(i);
			}
		}
		showFire = 1;
		for (i = 0; i < 50; i++) {
			int alpha;
			firePos[i][0] = spacefires[i].v[0] * (1.0f - spacefires[i].v[3]);
			firePos[i][1] = spacefires[i].v[1] * (1.0f - spacefires[i].v[3]);
			firePos[i][2] = spacefires[i].v[2] + (130 - spacefires[i].v[2]) * spacefires[i].v[3];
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

	if (isroomvisible(16)) {
		register float depth16 __asm__("$f21") = 300;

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

	__asm__("" : : "m"(origin));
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

__asm__(".p2align 3\n.purgem starPosition\n.purgem starColour\n.purgem starFire\n");

Star stars[200] = { { 0 } };
Fire spacefires[50] = { { { 0 } } };
#ifdef VERSION_US_1_1
static int starfield_data_pad[2] __attribute__((section(".data"))) = { 0 };
#endif

__asm__(
	".pushsection .sdata,\"aw\",@progbits\n"
	"\t.align 0\n"
	"\t.globl starfieldtexnum\n"
	"starfieldtexnum:\n"
	"\t.word 0x00000000\n"
	"\t.globl spacefiretexnum\n"
	"spacefiretexnum:\n"
	"\t.word 0x00000000\n"
	"\t.popsection\n"
);
