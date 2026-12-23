<!-- cakeunbake:generated, do not edit by hand -->

[Prev](inflate.md) | [Up](../../Home.md) | [Next](../front/front.md)

# preload

Source: `src/file/preload.c`

## Data

### struct Preload

```c
struct Preload
```

No docblock yet.

### struct PreloadPass2

```c
struct PreloadPass2
```

No docblock yet.

### struct PreloadX

```c
struct PreloadX
```

No docblock yet.

## Functions

### preloadReset

```c
void preloadReset(void);
```

Clears all 500 preload entries.

### preloadInsert

```c
void preloadInsert(Preload *e);
```

Inserts an entry into the list that is sorted by disc sector.

Parameters:

- `e`: Entry to insert.

### preloadAddFile

```c
void preloadAddFile(void *name, void *arg);
```

Queues a file load. Does nothing when the name is queued already.

Parameters:

- `name`: File name.
- `arg`: Destination buffer.

### preloadAddOb

```c
void preloadAddOb(void *name, void *arg);
```

Queues an object file load. Does nothing when the name is queued already.

Parameters:

- `name`: Object file name.
- `arg`: Destination for the object.

### preloadAddTexName

```c
void preloadAddTexName(void *name, void *arg);
```

Queues a texture load by name. Does nothing when the name is queued already.

Parameters:

- `name`: Texture file name.
- `arg`: Destination for the texture.

### preloadAddTexNum

```c
void preloadAddTexNum(int num, void *arg);
```

Queues a texture load by number. Does nothing when the number is queued already.

Parameters:

- `num`: Texture number.
- `arg`: Destination for the texture.

### preloadGetFile

```c
Preload *preloadGetFile(void *name);
```

Finds a queued file load by name.

Parameters:

- `name`: File name.

Returns: The entry, or null.

### preloadGetOb

```c
Preload *preloadGetOb(void *name);
```

Finds a queued object load by name.

Parameters:

- `name`: Object file name.

Returns: The entry, or null.

### preloadGetTexName

```c
Preload *preloadGetTexName(void *name);
```

Finds a queued texture load by name.

Parameters:

- `name`: Texture file name.

Returns: The entry, or null.

### preloadGetTexNum

```c
Preload *preloadGetTexNum(int num);
```

Finds a queued texture load by number.

Parameters:

- `num`: Texture number.

Returns: The entry, or null.

### preloadExec

```c
void preloadExec(void);
```

Runs every queued load in sector order.

### preloadPass2Insert

```c
void preloadPass2Insert(PreloadPass2 *entry);
```

Inserts a second pass entry into its sorted list.

Parameters:

- `entry`: Entry to insert.

### preloadPass2AddTexNum

```c
void preloadPass2AddTexNum(int texnum, int param1, int param2);
```

Queues a second pass texture load.

Parameters:

- `texnum`: Texture number.
- `param1`: Destination buffer.
- `param2`: Size output.

### preloadPass2Exec

```c
void preloadPass2Exec(void);
```

Runs every queued second pass texture load.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
