<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Game) | [Up](Home) | [Next](Stats)

# Signon

Source: `src/game/signon.c`

## Data

### struct GVDisp

```c
struct GVDisp
```

No docblock yet.

### struct GameVar

```c
struct GameVar
```

No docblock yet.

### struct GameParms

```c
struct GameParms
```

No docblock yet.

### struct PlayerPrefs

```c
struct PlayerPrefs
```

No docblock yet.

### struct Signon

```c
struct Signon
```

No docblock yet.

### struct SignonInfo

```c
struct SignonInfo
```

No docblock yet.

### struct StatsScoreCond

```c
struct StatsScoreCond
```

No docblock yet.

### struct StatsLevel

```c
struct StatsLevel
```

No docblock yet.

### struct StatsChallenge

```c
struct StatsChallenge
```

No docblock yet.

### struct StatsData

```c
struct StatsData
```

No docblock yet.

### struct StatsRow

```c
struct StatsRow
```

No docblock yet.

### struct NewStats

```c
struct NewStats
```

No docblock yet.

## Functions

### playerprefsNew

```c
void playerprefsNew(PlayerPrefs *prefs);
```

No docblock yet.

### statsCombine

```c
void statsCombine(int numplayers);
```

No docblock yet.

### statsGet

```c
int statsGet(void);
```

No docblock yet.

### statsGetPlayer

```c
int *statsGetPlayer(int idx);
```

No docblock yet.

### statsDebug

```c
void statsDebug(void);
```

No docblock yet.

### statsNew

```c
void statsNew(int *stats);
```

No docblock yet.

### settingsGet

```c
int *settingsGet(void);
```

No docblock yet.

### settingsNew

```c
void settingsNew(int *s);
```

No docblock yet.

### signonFileGetFree

```c
int signonFileGetFree(Signon *s);
```

No docblock yet.

### signonGetFree

```c
int signonGetFree(void);
```

No docblock yet.

### signonMakeFileId

```c
int signonMakeFileId(void);
```

No docblock yet.

### signonNew

```c
int signonNew(const char *name);
```

No docblock yet.

### signonFileGetName

```c
int signonFileGetName(Signon *s, const char *name);
```

No docblock yet.

### signonGetName

```c
int signonGetName(const char *name);
```

No docblock yet.

### signonCheckSlot

```c
void signonCheckSlot(int *file, int slot);
```

No docblock yet.

### signonAddFile

```c
void signonAddFile(int *header, int source);
```

No docblock yet.

### signonFileCount

```c
int signonFileCount(Signon *s);
```

No docblock yet.

### signonFileDelete

```c
void signonFileDelete(Signon *s, int idx);
```

No docblock yet.

### signonFileSize

```c
int signonFileSize(void);
```

No docblock yet.

### signonDelete

```c
void signonDelete(int idx);
```

No docblock yet.

### signonCount

```c
int signonCount(void);
```

No docblock yet.

### signonMemCount

```c
int signonMemCount(void);
```

No docblock yet.

### signonSet

```c
void signonSet(int idx, int val);
```

No docblock yet.

### signonMake

```c
void signonMake(void);
```

No docblock yet.

### debugsignon

```c
void debugsignon(void);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
