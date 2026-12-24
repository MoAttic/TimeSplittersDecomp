#ifndef SPECIAL_H
#define SPECIAL_H

#include "special_layout.h"

void specialPreload(void);
void specialRestart(void);
void specialReset(void);
void specialEnd(void);
SpecialProp *specialPropNew(int id, int arg, float x, float y, float z, float angle);
void specialPropDelete(SpecialProp *p);
SpecialProp *waterPropNew(int id, float x, float y, float z, float angle);
void waterPropTick(SpecialProp *p);
void specialPropTick(SpecialProp *p);

extern const SwingVector bannerDamageAngle;
extern int clockChimed;
extern int clockHours;
extern int clockMinutes;
extern float clockRadHours;
extern float clockRadMinutes;
extern float clockRadSeconds;
extern int clockSeconds;
extern int electricityOn[12];
extern float electricityTextureOffset[12];
extern float electricityTime[12];
extern float hologramAlpha;
extern void *levelspecials;
extern int numspecials;
extern const SwingVector swingAxisX;
extern const SwingVector swingAxisY;
extern const SwingVector swingAxisZ;
extern unsigned char tmpSpecialData[50][148];
extern int tmpSpecialDataUsed[50];
extern const WaterParameters waterMaxXTable;
extern const WaterParameters waterMaxZTable;
extern float *waterMemory[2];
extern const WaterParameters waterMinXTable;
extern const WaterParameters waterMinZTable;
extern float waterOffsets;
extern float waterOffsett;
extern const WaterParameters waterPeriodTable;
extern const WaterParameters waterReductionTable;
extern float wateramplitude;
extern float waterperiodx;
extern float waterperiodz;
extern float waterreduction;
extern float waterspeedx;
extern float waterspeedz;
extern WaterTextureInfo watertexinfo[16];
extern char *watertexnames[];

extern int curgameparms[];
extern const WaterParameters waterSpeedTable;
extern const WaterParameters waterAmplitudeTable;
extern HologramChr *chrinfo;
#endif
