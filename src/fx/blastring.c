#include "../../include/blastring_layout.h"
#include "../../include/blastring.h"
/* TimeSplitters (USA) v2.00, fx/blastring.c. */
#include "../../include/timer.h"
BlastRing br[5] __attribute__((section(".data"))) = {{0}};
int numrings __attribute__((section(".sdata"))) = 0;

/**
 * Resets the blast ring effect.
 *
 * @behavior Does nothing.
 */
void blastringReset(void)
{
}

/**
 * Starts a blast ring.
 *
 * @behavior Initialises br[0] with radii 1 and 2 about the X axis at 90 degrees and increments numrings.
 * @bug Always fills br[0]; further calls count slots that were never filled.
 */
void blastringNew(void)
{
	BlastRing *ring = br;
	ring->inner = 1.0f;
	numrings++;
	ring->outer = 2.0f;
	ring->growth = 1.0f;
	ring->age = 0.0f;
	ring->angle = 90.0f;
	ring->speed = 0.0f;
	ring->axis[0] = 1.0f;
	ring->axis[1] = 0.0f;
	ring->axis[2] = 0.0f;
}

void matrixroll(float *matrix, float *axis, float angle);
void matrixVecRotAligned(float *matrix, float *vector);
float sinf(float angle);
float cosf(float angle);
void *memdbAlloc(int bytes);
void dlSetClipTag(int id);

/**
 * Ages and draws the active blast rings around the first player.
 *
 * @behavior Spins and widens each ring and queues its 20 quads. All rings end once one is older than 1 second.
 * @bug Twenty segments of 22.5 degrees cover 450 degrees, so a quarter of each ring is drawn twice.
 */
void blastringGfx(void)
{
	float points[42][3], origin[4], inner[4], outer[4], matrix[16];
	int i, n, k;
	int j;
	int quad;
	origin[0] = players->eye[0];
	origin[1] = players->eye[1];
	origin[2] = players->eye[2];
	for (i = 0; i < numrings; i++) {
		float degrees;
		float step;
		unsigned int *p;
		int colour;
		matrixroll(matrix, br[i].axis, br[i].angle);
		br[i].angle += br[i].speed;
		while (br[i].angle > 360.0f)
			br[i].angle -= 360.0f;
#ifdef VERSION_EU
		br[i].age += updateframesf / 50.0f;
#else
		br[i].age += updateframesf / 60.0f;
#endif
		if (br[i].age > 1.0f)
			numrings = 0;
		br[i].inner = br[i].age * 3.0f;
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

/**
 * Ends the blast ring effect.
 *
 * @behavior Does nothing.
 */
void blastringEnd(void)
{
}
