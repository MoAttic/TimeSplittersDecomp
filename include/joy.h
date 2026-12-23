#ifndef JOY_H
#define JOY_H

#include "joy_layout.h"

void replayReset(int mode, int len, unsigned char *buf, int numplayers);
void replayTick(void);
int joyNum(void);
int joyUpdatePorts(void);
float joyFixVal(int val, float centre);
void controllerOpen(Controller *c);
#ifdef VERSION_US_1_1
void controllerClose(Controller *c);
#endif
void controllerTick(Controller *c);
void joyMtapTick(void);
int joyMtapGetSlots(int port);
void setCheat(int idx);
void cheat1(void);
void setcheat1(void);
void setcheat2(void);
void setcheat3(void);
void setcheat4(void);
void setcheat5(void);
void cheatTick(void);
void joyTick(void);
int joyBut(int player);
int joyNewBut(int player);
int joyReleaseBut(int player);
void joyClearButs(int player, int mask);
void joyClearAll(int player);
void joySetCentreZone(int player, float zone);
float joyGetAxis(int player, int axis);
void joySetShock(int player, int left, int right);
int joyGetShockLeft(int player);
int joyGetShockRight(int player);
int joyNewButLOCAL(int player);
int joyButLOCAL(int player);
float joyGetAxisLOCAL(int player, int axis);
void joyMake(void);
void buffAddu8(unsigned char **buf, unsigned char val);
void buffAddu16(unsigned char **buf, unsigned short val);
void buffAddu32(unsigned char **buf, unsigned int val);
void buffAddfloat(unsigned char **buf, float val);
unsigned char buffRemoveu8(unsigned char **buf);
unsigned short buffRemoveu16(unsigned char **buf);
unsigned int buffRemoveu32(unsigned char **buf);
float buffRemovefloat(unsigned char **buf);
void putControllerInBuff(int player, unsigned char *buf);
void getControllerFromBuff(int player, unsigned char *buf);
int getControllerNumber(int player);

extern int joy_justdisconnected;
extern unsigned char *replayptr;
extern int val1;

extern unsigned long long newrndseedval;

extern int joyGameframe __asm__("gameframe");
extern int joyTickframesi __asm__("tickframesi");

#endif
