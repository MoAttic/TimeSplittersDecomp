<!-- cakeunbake:generated, do not edit by hand -->

[Prev](printf_layout.md) | [Up](../Home.md) | [Next](prop_layout.md)

# prop

Source: `include/prop.h`

## Data

None.

## Functions

### propWallMaxStart

```c
static __inline__ float propWallMaxStart(void);
```

Start value of the wall maximum search.

Behavior:

- Reads propWallMax. The value sits 4 bytes past an 8 byte boundary, so it is defined as a scalar; the unsized declaration here keeps the original absolute load.

Returns: The value.

### propOriginalMaxStart

```c
static __inline__ float propOriginalMaxStart(void);
```

Start value of the model space maximum search.

Behavior:

- Reads propOriginalMax. The value sits 4 bytes past an 8 byte boundary, so it is defined as a scalar; the unsized declaration here keeps the original absolute load.

Returns: The value.

### propBoundsMaxStart

```c
static __inline__ float propBoundsMaxStart(void);
```

Start value of the bounds maximum search.

Behavior:

- Reads propBoundsMax. The value sits 4 bytes past an 8 byte boundary, so it is defined as a scalar; the unsized declaration here keeps the original absolute load.

Returns: The value.

### propLineFarStart

```c
static __inline__ float propLineFarStart(void);
```

Start value of the nearest line hit search.

Behavior:

- Reads propLineFar. The value sits 4 bytes past an 8 byte boundary, so it is defined as a scalar; the unsized declaration here keeps the original absolute load.

Returns: The value.

### propNoFloorHeight

```c
static __inline__ float propNoFloorHeight(void);
```

Floor height reported when no prop floor is found.

Behavior:

- Reads noPropFloor. The value sits 4 bytes past an 8 byte boundary, so it is defined as a scalar; the unsized declaration here keeps the original absolute load.

Returns: The value.

---

## Related

- Uses: [chr_layout](chr_layout.md), [gun_layout](gun_layout.md), [hud_layout](hud_layout.md), [player_layout](player_layout.md), [prop_layout](prop_layout.md)
- Used By: [.unpin_us_2_0_0_q547091904_prop](../src/prop/.unpin_us_2_0_0_q547091904_prop.md), [.unpin_us_2_0_0_q581263105_prop](../src/prop/.unpin_us_2_0_0_q581263105_prop.md), [.unpin_us_2_0_0_q709438002_prop](../src/prop/.unpin_us_2_0_0_q709438002_prop.md), [.unpin_us_2_0_0_q907171455_prop](../src/prop/.unpin_us_2_0_0_q907171455_prop.md), [src/prop/prop](../src/prop/prop.md)
- Related Blobs: none
