<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Bg) | [Up](Home) | [Next](Marker)

# Boss

Source: `src/boss/boss.c`

## Data

### struct DmaChan

```c
struct DmaChan
```

No docblock yet.

### struct BossSemaParam

```c
struct BossSemaParam
```

No docblock yet.

### struct BossChcr

```c
struct BossChcr
```

No docblock yet.

### struct BossTag

```c
struct BossTag
```

No docblock yet.

### struct BossProp

```c
struct BossProp
```

No docblock yet.

### struct BossPlayer

```c
struct BossPlayer
```

No docblock yet.

### struct BossDbInfo

```c
struct BossDbInfo
```

No docblock yet.

### struct BossParms

```c
struct BossParms
```

No docblock yet.

## Functions

### logevent

```c
void logevent(int event);
```

No docblock yet.

### bossCheckParm

```c
int bossCheckParm(const char *parm);
```

No docblock yet.

### bossIsNextParm

```c
int bossIsNextParm(void);
```

No docblock yet.

### bossGetNextParm

```c
char *bossGetNextParm(void);
```

No docblock yet.

### bossMakeAll

```c
void bossMakeAll(void);
```

No docblock yet.

### sjeGsSetDefDBuff

```c
void sjeGsSetDefDBuff(short psm, short w, short h, short ztest, short zpsm, short clear, int fill);
```

No docblock yet.

### sjeGsSetHalfOffset

```c
void sjeGsSetHalfOffset(int buf, int dy);
```

No docblock yet.

### sjeGsSwapDBuff

```c
void sjeGsSwapDBuff(int buf);
```

No docblock yet.

### bossMake

```c
void bossMake(void);
```

No docblock yet.

### bossDmaFromSpr

```c
void bossDmaFromSpr(unsigned int spraddr, void *addr, unsigned int size);
```

No docblock yet.

### bossTurtleCpu

```c
void bossTurtleCpu(void);
```

No docblock yet.

### bossTurtleGs

```c
void bossTurtleGs(void);
```

No docblock yet.

### bossMainLoop

```c
void bossMainLoop(void);
```

No docblock yet.

### bossScreenDump

```c
void bossScreenDump(void);
```

No docblock yet.

### cpuMain

```c
void cpuMain(void);
```

No docblock yet.

### lockupalarm

```c
void lockupalarm(int id, int time, int arg);
```

No docblock yet.

### gsMain

```c
void gsMain(void);
```

No docblock yet.

### vblIntHandler

```c
int vblIntHandler(void);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
