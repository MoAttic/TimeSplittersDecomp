#ifndef CAR_H
#define CAR_H

#include "car_layout.h"

CarObject *carPropNew(int param0, int param1, float *param2, int param3, int param4, int param5, int param6);
void carPropTick(CarObject *p);

extern const float copterDamagePi;
extern const float pathAbsPi;
extern const float pathAbsReversePi;
extern const float pathAbsTwoPi;
extern const float pathRelPi;
extern const float pathRelReversePi;
extern const float pathRelReverseTwoPi;
extern const float pathRelTwoPi;
extern const float pathRelWobblePhase;
extern const float pathRelWobbleRate;
extern const float pathRelWobbleScale;
extern const float taxiDamagePi;
extern const VehicleVector vehicleForward;

extern float carRot1 __asm__("rot.123");
extern float carRot2 __asm__("rot.124");
extern float carRot3 __asm__("rot.125");
extern float carRot4 __asm__("rot.126");
extern float carRot5 __asm__("rot.127");
extern float carRot6 __asm__("rot.128");
#endif
