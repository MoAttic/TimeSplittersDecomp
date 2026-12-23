#ifndef WEATHER_LAYOUT_H
#define WEATHER_LAYOUT_H

#ifdef VERSION_US_1_1
typedef struct {
	int unk00;
	void *def;
	float unk08;
	float unk0c;
	float unk10;
	float unk14;
	float cur[3];
	float unk24;
	float unk28;
	float unk2c;
	float unk30;
} Weather;
#else
typedef struct {
	int unk00;
	void *def;
	float unk08;
	int unk0c;
	float unk10;
	float unk14;
	int unk18;
	float unk1c;
	float unk20;
	int unk24;
	float unk28;
	float unk2c;
	float xscale;
	float yscale;
	float zscale;
	float time;
} Weather;
#endif

#endif
