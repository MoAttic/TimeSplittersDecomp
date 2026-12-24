#ifndef WEATHER_LAYOUT_H
#define WEATHER_LAYOUT_H

#ifdef VERSION_US_1_1
/**
 * State of the level weather, which supplies the wind used by particle and prop effects; its members differ between US
 * 1.1 and the other builds.
 * @behavior A single static object in weather.c, zeroed by weatherRestart, configured by weatherSet and advanced by
 * weatherTick each frame. US 1.1 blends between random wind vectors; other builds evaluate sine based gusts from a
 * clock and a position.
 * @note weatherSet takes no arguments, so the weather type and intensity that lvsetup.c passes from the level setup are
 * ignored.
 * @bug In US 1.1 weatherCalcWindStrengthInDir ignores the position and direction and returns the z component of the
 * current wind.
 */
typedef struct {
	/** Cleared with the structure and otherwise not accessed. */
	int kind;
	/** Set to the defaultweather table by weatherSet; not read afterwards. Not owned. */
	void *def;
	/** Cleared with the structure and otherwise not accessed. */
	float intensity;
	/** US 1.1: x of the wind vector being blended from. Other builds: only cleared by weatherSet. */
	float prevX;
	/** US 1.1: y of the wind vector being blended from; unused in other builds. */
	float prevY;
	/** US 1.1: z of the wind vector being blended from; unused in other builds. */
	float prevZ;
	/** US 1.1 only: current wind vector, interpolated each tick and returned to callers. */
	float cur[3];
	/** US 1.1: x of the next wind vector, random within 0.3 either way. Other builds: only cleared by weatherSet. */
	float targetX;
	/** US 1.1: y of the next wind vector, always 0; unused in other builds. */
	float targetY;
	/** US 1.1: z of the next wind vector, random within 0.3 either way; unused in other builds. */
	float targetZ;
	/**
	 * US 1.1 only: seconds into the current blend; at 0.5 a new target is chosen. weatherSet starts it at 0.5 so the first
	 * tick picks one.
	 */
	float blendTime;
} Weather;
#else
/**
 * State of the level weather, which supplies the wind used by particle and prop effects; its members differ between US
 * 1.1 and the other builds.
 * @behavior A single static object in weather.c, zeroed by weatherRestart, configured by weatherSet and advanced by
 * weatherTick each frame. US 1.1 blends between random wind vectors; other builds evaluate sine based gusts from a
 * clock and a position.
 * @note weatherSet takes no arguments, so the weather type and intensity that lvsetup.c passes from the level setup are
 * ignored.
 * @bug In US 1.1 weatherCalcWindStrengthInDir ignores the position and direction and returns the z component of the
 * current wind.
 */
typedef struct {
	/** Cleared with the structure and otherwise not accessed. */
	int kind;
	/** Set to the defaultweather table by weatherSet; not read afterwards. Not owned. */
	void *def;
	/** Cleared with the structure and otherwise not accessed. */
	float intensity;
	/** US 1.1: x of the wind vector being blended from. Other builds: only cleared by weatherSet. */
	int prevX;
	/** US 1.1: y of the wind vector being blended from; unused in other builds. */
	float prevY;
	/** US 1.1: z of the wind vector being blended from; unused in other builds. */
	float prevZ;
	/** Not US 1.1: cleared by weatherSet and not read. */
	int state;
	/** Not US 1.1: not accessed. */
	float unk1c;
	/** Not US 1.1: not accessed. */
	float fade;
	/** US 1.1: x of the next wind vector, random within 0.3 either way. Other builds: only cleared by weatherSet. */
	int targetX;
	/** US 1.1: y of the next wind vector, always 0; unused in other builds. */
	float targetY;
	/** US 1.1: z of the next wind vector, random within 0.3 either way; unused in other builds. */
	float targetZ;
	/**
	 * Not US 1.1: divisor of position x in the gust time offset; recomputed each tick from the wind and kept at magnitude
	 * 9 or more.
	 */
	float xscale;
	/** Not US 1.1: divisor of position y in the time offset; at least 9. */
	float yscale;
	/** Not US 1.1: divisor of position z in the time offset; recomputed each tick and kept at magnitude 9 or more. */
	float zscale;
	/** Not US 1.1: weather clock in seconds, advanced by each tick and offset by position to sample the wind. */
	float time;
} Weather;
#endif

#endif
