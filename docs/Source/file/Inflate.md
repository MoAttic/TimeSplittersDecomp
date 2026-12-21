<!-- cakeunbake:generated, do not edit by hand -->

[Prev](File) | [Up](Home) | [Next](Preload)

# Inflate

Source: `src/file/inflate.c`

## Data

### struct huft

```c
struct huft
```

No docblock yet.

## Functions

### AllocMem

```c
void *AllocMem(unsigned int size);
```

No docblock yet.

### AllocReset

```c
void AllocReset(void);
```

No docblock yet.

### huft_build

```c
int huft_build(unsigned int *b, unsigned int n, unsigned int s, unsigned short *d, unsigned short *e, struct huft **t, int *m);
```

No docblock yet.

### inflate_codes

```c
int inflate_codes(void *tlp, void *tdp, int bl, int bd);
```

No docblock yet.

### inflate_stored

```c
int inflate_stored(void);
```

No docblock yet.

### inflate_fixed

```c
int inflate_fixed(void);
```

No docblock yet.

### inflate_dynamic

```c
int inflate_dynamic(void);
```

No docblock yet.

### inflate_block

```c
int inflate_block(int *last);
```

No docblock yet.

### FlushOut

```c
void FlushOut(void);
```

No docblock yet.

### GetHeader

```c
void GetHeader(void);
```

No docblock yet.

### Inflate

```c
int Inflate(void);
```

No docblock yet.

### fileInflate

```c
int fileInflate(unsigned char *in, int len, unsigned char *out);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
