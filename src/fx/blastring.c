/* TimeSplitters (USA) v2.00, fx/blastring.c. */
typedef struct {
	float inner, outer, unk08;
	union { float value; int bits; } age;
	float angle;
	union { float value; int bits; } speed;
	union { float v[3]; struct { float x; int y, z; } init; } axis;
} BlastRing;

BlastRing br[5] __attribute__((section(".data"))) = {{0}};
int numrings __attribute__((section(".sdata"))) = 0;

/**
 * Resets the blast ring effect. Nothing needs clearing, so the body is empty.
 */
void blastringReset(void)
{
}

/**
 * Starts a new set of blast rings. Fills the ring slots from the shared ring table.
 *
 * @note Quirk: the angle and two constants are pinned to float registers and a barrier keeps the
 *     compiler from moving them.
 */
void blastringNew(void)
{
	float one = 1.0f;
	int count;
	BlastRing *ring;
	register float angle __asm__("$f1");
	register float two __asm__("$f2");
	__asm__("" : : "f"(one));
	ring = br;
	count = numrings;
	__asm__("" : : "r"(count));
	two = 2.0f;
	angle = 90.0f;
	__asm__("" : : "f"(two), "f"(angle));
	ring->inner = one;
	numrings = count + 1;
	ring->outer = two;
	ring->unk08 = one;
	ring->age.bits = 0;
	ring->angle = angle;
	ring->speed.bits = 0;
	ring->axis.init.x = one;
	ring->axis.init.y = 0;
	ring->axis.init.z = 0;
}

typedef struct {
	unsigned short qwc;
	unsigned char pad, id;
	unsigned int *next;
	unsigned int rest[2];
} RingTag;

extern RingTag *gfxtag;
extern struct { char pad[152]; float pos[3]; } *players;
extern float updateframesf;
void matrixroll(float *matrix, float *axis, float angle);
void matrixVecRotAligned(float *matrix, float *vector);
float sinf(float angle);
float cosf(float angle);
void *memdbAlloc(int bytes);
void dlSetClipTag(int id);

/* The EE compiler assigns the same temporary pointers to different stack
   slots. Keep each load paired with its store in the original frame. */
#define SLOT(from, to) \
    ".ifc \\addr," #from "($sp)\n\\op \\reg," #to "($sp)\n" \
    "ringSlots \\op\n.exitm\n.endif\n"
#define RING_SLOTS(map) \
    __asm__(".macro ringSlots op\n" \
            ".macro \\op reg,addr\n.purgem \\op\n" map \
            "\\op \\reg,\\addr\nringSlots \\op\n.endm\n.endm\n" \
            "ringSlots sw\nringSlots lw")
#define END_RING_SLOTS __asm__(".purgem sw\n.purgem lw\n.purgem ringSlots")

RING_SLOTS(SLOT(632, 636) SLOT(636, 640) SLOT(640, 632));
/**
 * Draws every active blast ring around the first player. Builds each ring from inner and outer rim
 * points and queues the quads.
 */
void blastringGfx(void)
{
	float points[42][3], origin[4], inner[4], outer[4], matrix[16];
	int i, n, k;
	int j;
	int quad;
	origin[0] = players->pos[0];
	origin[1] = players->pos[1];
	origin[2] = players->pos[2];
	for (i = 0; i < numrings; i++) {
		float degrees;
		float step;
		unsigned int *p;
		int colour;
		matrixroll(matrix, br[i].axis.v, br[i].angle);
		br[i].angle += br[i].speed.value;
		while (br[i].angle > 360.0f)
			br[i].angle -= 360.0f;
#ifdef VERSION_EU
		br[i].age.value += updateframesf / 50.0f;
#else
		br[i].age.value += updateframesf / 60.0f;
#endif
		if (br[i].age.value > 1.0f)
			numrings = 0;
		br[i].inner = br[i].age.value * 3.0f;
		br[i].outer = br[i].inner + 1.0f;
		degrees = 0.0f;
		step = 22.5f;
		n = 0;
		for (j = 0; j < 20; j++) {
			float angle = degrees * 3.14159265f / 180.0f;
			float c, s;
			degrees += step;
			c = cosf(angle);
			s = sinf(angle);
			inner[0] = br[i].inner * c;
			inner[1] = 0;
			inner[2] = br[i].inner * s;
			outer[0] = br[i].outer * c;
			outer[1] = 0;
			outer[2] = br[i].outer * s;
			matrixVecRotAligned(matrix, inner);
			matrixVecRotAligned(matrix, outer);
			for (k = 0; k < 3; k++) {
				points[n][k] = origin[k] + inner[k];
				points[n+1][k] = origin[k] + outer[k];
			}
			n += 2;
		}
		for (k = 0; k < 3; k++) {
			points[n][k] = points[0][k];
			points[n+1][k] = points[1][k];
		}

		p = memdbAlloc(121 * 16);
		colour = 0x1e7f2824;
		dlSetClipTag(0);
		gfxtag->id = 48;
		*p = 0x6c148000;
		gfxtag->next = p;
		gfxtag->qwc = 121;
		gfxtag++;
		p++;
		for (quad = 0; quad < 20; quad++) {
			*p++ = quad == 19 ? 0x8004 : 4;
			*p++ = 0x30264000;
			*p++ = 1042;
			*p++ = 0;
		}
		*p++ = 0x6c508018;
		for (j = 0; j < 20; j++) {
			*(float *)p++ = points[j*2][0];
			*(float *)p++ = points[j*2][1];
			*(float *)p++ = points[j*2][2];
			*(float *)p++ = 1.0f;
			*(float *)p++ = points[j*2+1][0];
			*(float *)p++ = points[j*2+1][1];
			*(float *)p++ = points[j*2+1][2];
			*(float *)p++ = 1.0f;
			*(float *)p++ = points[j*2+2][0];
			*(float *)p++ = points[j*2+2][1];
			*(float *)p++ = points[j*2+2][2];
			*(float *)p++ = 1.0f;
			*(float *)p++ = points[j*2+3][0];
			*(float *)p++ = points[j*2+3][1];
			*(float *)p++ = points[j*2+3][2];
			*(float *)p++ = 1.0f;
		}
		*p++ = 0x6e50c058;
		for (quad = 0; quad < 20; quad++) {
			*p++ = colour;
			*p++ = colour;
			*p++ = colour;
			*p++ = colour;
		}
		*p = 0x14000000;
		dlSetClipTag(1);
	}
}
END_RING_SLOTS;
#undef SLOT
#undef RING_SLOTS
#undef END_RING_SLOTS

/**
 * Ends the blast ring effect. Nothing needs freeing, so the body is empty.
 */
void blastringEnd(void)
{
}

__asm__(".pushsection .data,\"aw\",@progbits\n\t.p2align 3\n\t.popsection");
