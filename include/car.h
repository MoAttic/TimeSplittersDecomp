#ifndef CAR_H
#define CAR_H

#include "car_layout.h"

CarObject *carPropNew(int param0, int param1, float *param2, int param3, int param4, int param5, int param6);
void carPropTick(CarObject *p);

extern const float copterDamagePi;
extern const float taxiDamagePi;
extern const VehicleVector vehicleForward;

#endif
