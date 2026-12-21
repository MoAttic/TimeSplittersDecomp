<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Ilink) | [Up](Home) | [Next](Lv)

# Joy

Source: `src/joy/joy.c`

## Data

### struct Controller

```c
struct Controller
```

No docblock yet.

### struct CheatDef

```c
struct CheatDef
```

No docblock yet.

### struct CheatDefH

```c
struct CheatDefH
```

No docblock yet.

## Functions

### replayReset

```c
void replayReset(int mode, int len, unsigned char *buf, int numplayers);
```

No docblock yet.

### replayTick

```c
void replayTick(void);
```

No docblock yet.

### joyNum

```c
int joyNum(void);
```

No docblock yet.

### joyUpdatePorts

```c
int joyUpdatePorts(void);
```

No docblock yet.

### joyFixVal

```c
float joyFixVal(int val, float centre);
```

No docblock yet.

### controllerOpen

```c
void controllerOpen(Controller *c);
```

No docblock yet.

### controllerClose

```c
void controllerClose(Controller *c);
```

No docblock yet.

### controllerTick

```c
void controllerTick(Controller *c);
```

No docblock yet.

### joyMtapTick

```c
void joyMtapTick(void);
```

No docblock yet.

### joyMtapGetSlots

```c
int joyMtapGetSlots(int port);
```

No docblock yet.

### set_cheat

```c
void set_cheat(int idx);
```

No docblock yet.

### cheat1

```c
void cheat1(void);
```

No docblock yet.

### setcheat1

```c
void setcheat1(void);
```

No docblock yet.

### setcheat2

```c
void setcheat2(void);
```

No docblock yet.

### setcheat3

```c
void setcheat3(void);
```

No docblock yet.

### setcheat4

```c
void setcheat4(void);
```

No docblock yet.

### setcheat5

```c
void setcheat5(void);
```

No docblock yet.

### cheatTick

```c
void cheatTick(void);
```

No docblock yet.

### joyTick

```c
void joyTick(void);
```

No docblock yet.

### joyBut

```c
int joyBut(int player);
```

No docblock yet.

### joyNewBut

```c
int joyNewBut(int player);
```

No docblock yet.

### joyReleaseBut

```c
int joyReleaseBut(int player);
```

No docblock yet.

### joyClearButs

```c
void joyClearButs(int player, int mask);
```

No docblock yet.

### joyClearAll

```c
void joyClearAll(int player);
```

No docblock yet.

### joySetCentreZone

```c
void joySetCentreZone(int player, float zone);
```

No docblock yet.

### joyGetAxis

```c
float joyGetAxis(int player, int axis);
```

No docblock yet.

### joySetShock

```c
void joySetShock(int player, int left, int right);
```

No docblock yet.

### joyGetShockLeft

```c
int joyGetShockLeft(int player);
```

No docblock yet.

### joyGetShockRight

```c
int joyGetShockRight(int player);
```

No docblock yet.

### joyNewButLOCAL

```c
int joyNewButLOCAL(int player);
```

No docblock yet.

### joyButLOCAL

```c
int joyButLOCAL(int player);
```

No docblock yet.

### joyGetAxisLOCAL

```c
float joyGetAxisLOCAL(int player, int axis);
```

No docblock yet.

### joyMake

```c
void joyMake(void);
```

No docblock yet.

### BuffAddu8

```c
void BuffAddu8(unsigned char **buf, unsigned char val);
```

No docblock yet.

### BuffAddu16

```c
void BuffAddu16(unsigned char **buf, unsigned short val);
```

No docblock yet.

### BuffAddu32

```c
void BuffAddu32(unsigned char **buf, unsigned int val);
```

No docblock yet.

### BuffAddfloat

```c
void BuffAddfloat(unsigned char **buf, float val);
```

No docblock yet.

### BuffRemoveu8

```c
unsigned char BuffRemoveu8(unsigned char **buf);
```

No docblock yet.

### BuffRemoveu16

```c
unsigned short BuffRemoveu16(unsigned char **buf);
```

No docblock yet.

### BuffRemoveu32

```c
unsigned int BuffRemoveu32(unsigned char **buf);
```

No docblock yet.

### BuffRemovefloat

```c
float BuffRemovefloat(unsigned char **buf);
```

No docblock yet.

### PutControllerInBuff

```c
void PutControllerInBuff(int player, unsigned char *buf);
```

No docblock yet.

### GetControllerFromBuff

```c
void GetControllerFromBuff(int player, unsigned char *buf);
```

No docblock yet.

### GetControllerNumber

```c
int GetControllerNumber(int player);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
