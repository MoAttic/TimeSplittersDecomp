<!-- cakeunbake:generated, do not edit by hand -->

[Prev](inflate.md) | [Up](../../Home.md) | [Next](../front/front.md)

# preload

Source: `src/file/preload.c`

## Data

### struct PreloadPass2

```c
struct PreloadPass2
```

One texture load queued for the second preload pass.

Behavior:

- preloadPass2Insert links the entries in ascending texture number order.

### struct PreloadX

```c
struct PreloadX
```

The head of a preload entry with its link held as an integer.

Behavior:

- preloadInsert casts Preload entries to this while sorting them.

## Functions

### preloadReset

```c
void preloadReset(void);
```

Empties the preload queues.

Behavior:

- Clears type, name, arg and loaded of all 500 entries, and resets both counts and list heads.

### preloadInsert

```c
void preloadInsert(Preload *e);
```

Links an entry into the preload list in ascending disc sector order.

Behavior:

- Updates preloadhead and the next links. An entry goes before others of the same sector.

Parameters:

- `e`: Entry to insert. Its next field MUST be null, which is kept when it starts the list.

### preloadAddFile

```c
void preloadAddFile(void *name, void *arg);
```

Original bug: Does not set the sector, so the entry is ordered by whatever the slot held before.

Pointer hazard: The 500 slot limit is not checked.

Queues a file load.

Behavior:

- Takes the next preload slot and links it with preloadInsert. Does nothing when the name is already queued as a file.

Parameters:

- `name`: File name. The pointer is kept, so it MUST stay valid until preloadExec.
- `arg`: Destination buffer, or null to allocate one in the level pool.

### preloadAddOb

```c
void preloadAddOb(void *name, void *arg);
```

Pointer hazard: The 500 slot limit is not checked.

Queues an object file load.

Behavior:

- Takes the next preload slot, records the disc sector of the file and links it in order. Does nothing when the name is already queued as an object.

Parameters:

- `name`: Object file name. MUST stay valid until preloadExec.
- `arg`: Destination buffer, or null to allocate one in the level pool.

### preloadAddTexName

```c
void preloadAddTexName(void *name, void *arg);
```

Pointer hazard: The 500 slot limit is not checked.

Queues a texture load by file name.

Behavior:

- Takes the next preload slot, records the disc sector of the file and links it in order. Does nothing when the name is already queued as a named texture.

Parameters:

- `name`: Texture file name. MUST stay valid while the queue is searched.
- `arg`: Texture option data passed to emLoadTextureName, or null.

### preloadAddTexNum

```c
void preloadAddTexNum(int num, void *arg);
```

Pointer hazard: The 500 slot limit is not checked.

Queues a texture load by number.

Behavior:

- Takes the next preload slot with sector 0 and links it in order. Does nothing when the number is already queued.

Parameters:

- `num`: Texture number.
- `arg`: Texture option bytes passed to emLoadTextureNum, which reads them when the texture is not yet loaded.

### preloadGetFile

```c
Preload *preloadGetFile(void *name);
```

Finds a queued file load by name.

Behavior:

- Searches the used preload slots. Has no side effects.

Parameters:

- `name`: File name.

Returns: The entry, or null.

### preloadGetOb

```c
Preload *preloadGetOb(void *name);
```

Finds a queued object load by name.

Behavior:

- Searches the used preload slots. Has no side effects.

Parameters:

- `name`: Object file name.

Returns: The entry, or null.

### preloadGetTexName

```c
Preload *preloadGetTexName(void *name);
```

Finds a queued texture load by name.

Behavior:

- Searches the used preload slots. Has no side effects.

Parameters:

- `name`: Texture file name.

Returns: The entry, or null. After preloadExec its loaded field holds the texture slot.

### preloadGetTexNum

```c
Preload *preloadGetTexNum(int num);
```

Finds a queued texture load by number.

Behavior:

- Searches the used preload slots. Has no side effects.

Parameters:

- `num`: Texture number.

Returns: The entry, or null.

### preloadExec

```c
void preloadExec(void);
```

Pointer hazard: A caller supplied buffer is passed as 32 MiB large, so a compressed file would be staged near dst plus 32 MiB.

Runs every queued load in sector order.

Behavior:

- Loads files and objects into their arg buffer, or allocates one in the level pool and stores it in arg. Objects then call obPreloadTextures, which feeds the second pass. Textures load through emLoadTextureName or emLoadTextureNum. Each result goes to the loaded field.

### preloadPass2Insert

```c
void preloadPass2Insert(PreloadPass2 *entry);
```

Links a second pass entry into its list in ascending texture number order.

Behavior:

- Updates preloadpass2head and the next links. An entry goes before others of the same number.

Parameters:

- `entry`: Entry to insert. Its next field MUST be null.

### preloadPass2AddTexNum

```c
void preloadPass2AddTexNum(int texnum, int param1, int param2);
```

Pointer hazard: The 1000 slot limit is not checked.

Queues a second pass texture load.

Behavior:

- Fills the next preloadpass2 slot and links it with preloadPass2Insert. Does not check for duplicates.

Parameters:

- `texnum`: Texture number.
- `param1`: Address of the texture option bytes passed to emLoadTextureNum.
- `param2`: Address of an int that receives the texture slot, or 0.

### preloadPass2Exec

```c
void preloadPass2Exec(void);
```

Runs every queued second pass texture load.

Behavior:

- Calls emLoadTextureNum for each entry in list order. The list is left in place.

---

## Related

- Uses: [mm_files](../../include/mm_files.md)
- Used By: none
- Related Blobs: none
