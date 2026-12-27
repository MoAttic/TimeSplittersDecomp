#include "../../include/weather_layout.h"
#include "../../include/weather.h"
/* TimeSplitters (USA) v2.00, fx/weather.c. */
#include "../../include/fx.h"
#include "../../include/rnd.h"
#include "../../include/timer.h"
#include "../../include/trig.h"

float defaultweather[15] __attribute__((section(".data"))) = {
	0.0f, 0.0f, 0.0f, 0.0f,
	0.3f, 0.3f, 0.3f, 0.3f,
	1.0f, 50.0f, 50.0f, 50.0f,
	0.7f, 0.7f, 0.2f
};

Weather weather __attribute__((section(".data"))) = {0};

/**
 * Preloads the textures used by weather.
 *
 * @behavior Does nothing.
 */
void weatherPreload(void)
{
}

/**
 * Restarts the weather system.
 *
 * @behavior Zeroes the whole weather state.
 */
void weatherRestart(void)
{
	memset(&weather, 0, sizeof(weather));
}

/**
 * Resets the weather system for a new level.
 *
 * @behavior Zeroes the whole weather state through weatherRestart.
 */
void weatherReset(void)
{
	weatherRestart();
}

#ifdef VERSION_US_1_1
/**
 * Sets the weather for the level.
 *
 * @behavior Selects the default weather settings and resets the starting wind values.
 * @note Quirk: two build variants exist and share this name.
 */
void weatherSet(void)
{
	weather.def = defaultweather;
	weather.prevX = 0;
	weather.cur[0] = 0.0f;
	weather.targetX = 0;
	weather.blendTime = 0.5f;
}

/**
 * Gets the wind vector at a position.
 *
 * @param pos Position to sample.
 * @param unused Unused argument.
 * @param out Receives the wind vector.
 * @behavior Writes the wind vector in effect to out.
 * @note Quirk: two build variants exist and share this name.
 */
void weatherGetWindAtPosition(float *pos, int unused, float *out)
{
	out[0] = weather.cur[0];
	out[1] = weather.cur[1];
	out[2] = weather.cur[2];
}

/**
 * Gets how strongly the wind blows along a direction.
 *
 * @param pos Position to sample.
 * @param unused Unused argument.
 * @param dir Direction to measure along.
 * @return The wind strength along dir.
 * @behavior Returns a wind strength for the caller. The US 1.1 build returns the third wind component and ignores dir.
 * @note Quirk: two build variants exist and share this name.
 */
float weatherCalcWindStrengthInDir(float *pos, int unused, float *dir)
{
	return weather.cur[2];
}

/**
 * Ticks the weather each frame.
 *
 * @behavior Advances the wind by one frame.
 * @note Quirk: two build variants exist and share this name.
 */
void weatherTick(void)
{
	float diff[3];
	float t;
	if (weather.blendTime >= 0.5f) {
		weather.prevX = weather.targetX;
		weather.prevY = weather.targetY;
		weather.prevZ = weather.targetZ;
		weather.blendTime = 0.0f;
		weather.targetX = (((float)(unsigned int)newrnd() * 2.3283064e-10f) - 0.5f) * 2.0f * 0.3f;
		weather.targetY = 0.0f;
		weather.targetZ = (((float)(unsigned int)newrnd() * 2.3283064e-10f) - 0.5f) * 2.0f * 0.3f;
	}
	t = weather.blendTime * 2.0f;
	diff[0] = weather.targetX - weather.prevX;
	diff[1] = weather.targetY - weather.prevY;
	diff[2] = weather.targetZ - weather.prevZ;
	weather.cur[0] = weather.prevX + t * diff[0];
	weather.cur[1] = weather.prevY + t * diff[1];
	weather.cur[2] = weather.prevZ + t * diff[2];
	weather.blendTime += updateframesf / 60.0f;
}
#else
/**
 * Sets the weather for the level.
 *
 * @note Quirk: two build variants exist and share this name.
 */
void weatherSet(void)
{
	weather.def = defaultweather;
	weather.time = 0.0f;
	weather.prevX = 0;
	weather.cur[0] = 0;
	weather.targetX = 0;
	weather.xscale = 9.0f;
	weather.yscale = 9.0f;
	weather.zscale = 9.0f;
}

/**
 * Gets the wind clock offset for a position so gusts reach places at different times.
 *
 * @param pos Position to sample.
 * @return The time offset.
 * @behavior Sums each position axis divided by the gust scale of that axis.
 */
float weatherCalcPositionalTime(float *pos)
{
	return pos[0] / weather.xscale + pos[1] / weather.yscale + pos[2] / weather.zscale;
}

#ifdef VERSION_EU
/* The EU unit table assigns the wind literal pool to the end of zbtest. */
__asm__(".macro li.d dest, value\n"
        ".ifc \\value,5.00000000000000000000e-1\n"
        "dli \\dest,0x3fe0000000000000\n"
        ".exitm\n"
        ".endif\n"
        ".ifc \\value,2.50000000000000000000e-1\n"
        "dli \\dest,0x3fd0000000000000\n"
        ".exitm\n"
        ".endif\n"
        ".set windOffset,-1\n"
        ".ifc \\value,3.14159265358979311600e0\n.set windOffset,0\n.endif\n"
        ".ifc \\value,2.50000003725290298462e-2\n.set windOffset,8\n.endif\n"
        ".ifc \\value,3.25949310302734375000e2\n.set windOffset,16\n.endif\n"
        ".ifc \\value,4.00000005960464477539e-1\n.set windOffset,24\n.endif\n"
        ".ifc \\value,3.00000011920928955078e-1\n.set windOffset,32\n.endif\n"
        ".ifc \\value,3.49999994039535522461e-1\n.set windOffset,40\n.endif\n"
        ".iflt windOffset\n.error \"unexpected wind constant\"\n.endif\n"
        ".set push\n.set noat\n"
        "lui $1,%hi(weatherWindConstants+windOffset)\n"
        "ld \\dest,%lo(weatherWindConstants+windOffset)($1)\n"
        ".set pop\n.endm");
#endif

/**
 * Calculates the wind vector for a time.
 *
 * @param out Receives the wind vector.
 * @param time Time to sample.
 * @behavior Writes the gust vector for time to out, with a vertical part of zero.
 */
void weatherCalcWindAtTime(float *out, float time)
{
    float a[4], b[4];
    out[0] = g_SinTable[((int)(time * 3.141592653589793 * 2.0 * 0.025f * 325.94931f + 0.5)) & 2047] * 0.6f;
    out[1] = 0.0f;
    out[2] = g_SinTable[((int)(time * 3.141592653589793 * 2.0 * 0.025f * 325.94931f + 0.5) + 512) & 2047] * 0.6f;
    a[0] = g_SinTable[((int)(time * 3.141592653589793 * 2.0 * 0.4f * 325.94931f + 0.5)) & 2047];
    a[1] = 0.0f;
    a[2] = g_SinTable[((int)(time * 3.141592653589793 * 2.0 * 0.25f * 325.94931f + 0.5) + 512) & 2047];
    b[0] = g_SinTable[((int)(time * 3.141592653589793 * 2.0 * 0.3f * 325.94931f + 0.5)) & 2047];
    b[1] = 0.0f;
    b[2] = g_SinTable[((int)(time * 3.141592653589793 * 2.0 * 0.35f * 325.94931f + 0.5) + 512) & 2047];
    out[0] *= a[0] > 0.0f ? a[0] : 0.0f;
    out[0] *= b[0] > 0.0f ? b[0] : 0.0f;
    out[2] *= a[2] > 0.0f ? a[2] : 0.0f;
    out[2] *= b[2] > 0.0f ? b[2] : 0.0f;
}
#ifdef VERSION_EU
__asm__(".purgem li.d");
#endif

/**
 * Gets the wind vector at a position.
 *
 * @param pos Position to sample.
 * @param unused Unused argument.
 * @param out Receives the wind vector.
 * @note Quirk: two build variants exist and share this name.
 */
void weatherGetWindAtPosition(float *pos, int unused, float *out)
{
	weatherCalcWindAtTime(out, weather.time + weatherCalcPositionalTime(pos));
}

/**
 * Gets how strongly the wind blows along a direction.
 *
 * @param pos Position to sample.
 * @param unused Unused argument.
 * @param dir Direction to measure along.
 * @return The wind strength along dir.
 * @note Quirk: two build variants exist and share this name.
 */
float weatherCalcWindStrengthInDir(float *pos, int unused, float *dir)
{
	float wind[3];
	weatherCalcWindAtTime(wind, weather.time + weatherCalcPositionalTime(pos));
	return wind[0] * dir[0] + wind[1] * dir[1] + wind[2] * dir[2];
}

#ifdef VERSION_EU
#define WEATHER_TICK (1.0f / 50.0f)
#else
#define WEATHER_TICK (1.0f / 60.0f)
#endif
/**
 * Ticks the weather each frame.
 *
 * @note Quirk: two build variants exist and share this name.
 */
void weatherTick(void)
{
	weather.time += updateframesf * WEATHER_TICK;
	weatherCalcWindAtTime(&weather.xscale, weather.time);
	weather.xscale *= 14.0f;
	weather.zscale *= 14.0f;
	if (weather.xscale >= 0.0f) {
		weather.xscale = weather.xscale < 9.0f ? 9.0f : weather.xscale;
	} else {
		weather.xscale = -9.0f < weather.xscale ? -9.0f : weather.xscale;
	}
	weather.yscale = weather.yscale < 9.0f ? 9.0f : weather.yscale;
	if (weather.xscale >= 0.0f) {
		weather.zscale = weather.zscale < 9.0f ? 9.0f : weather.zscale;
	} else {
		weather.zscale = -9.0f < weather.zscale ? -9.0f : weather.zscale;
	}
}
#endif

/**
 * Draws the weather effect.
 *
 * @behavior Does nothing.
 */
void weatherGfx(void)
{
}
