#ifndef PROPSETUP_LAYOUT_H
#define PROPSETUP_LAYOUT_H

typedef struct PropsetupProp {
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
} PropsetupProp;

typedef struct PropData {
	char pad0[332];
	PropsetupProp *attach1;
	char pad1[104];
	PropsetupProp *attach2;
	char pad2[2532];
	float lineTestData[3];
} PropData;

typedef struct PropType {
	int type;
	int pad[6];
} PropType;

typedef struct PropsetupPlayer {
	char pad0[152];
	float org[3];
	char pad1[220];
	PropsetupProp *volatile prop_;
	char pad2[408];
	int hitmode;
	char pad3[28];
	int hit;
	float aimpos[3];
	float aimdir[3];
} PropsetupPlayer;

#endif
