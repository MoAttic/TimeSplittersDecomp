#ifndef WEATHER_LAYOUT_H
#define WEATHER_LAYOUT_H

#ifdef VERSION_US_1_1
typedef struct {
	int kind;
	void *def;
	float intensity;
	float unk0c;
	float prevY;
	float prevZ;
	float cur[3];
	float targetX;
	float targetY;
	float unk2c;
	float blendTime;
} Weather;
#else
typedef struct {
	int kind;
	void *def;
	float intensity;
	int unk0c;
	float prevY;
	float prevZ;
	int state;
	float unk1c;
	float fade;
	int targetX;
	float targetY;
	float unk2c;
	float xscale;
	float yscale;
	float zscale;
	float time;
} Weather;
#endif

#endif
