<!-- cakeunbake:generated, do not edit by hand -->

[Prev](mmfile_layout.md) | [Up](../Home.md) | [Next](mprec.md)

# move_layout

Source: `include/move_layout.h`

## Data

### struct SlideChr

```c
struct SlideChr
```

Movement code's view of a character record, holding the cached floor and collision results of its last move.

Behavior:

- The chrinfo array is indexed by character number with this 4624 byte stride. moveTest and moveTestDoSlide read and update these members; the array is owned by the character code.

Note: The member room does not hold a room number: moveTest stores the value returned by the floor search, which is the pointer to the floor polygon found.

### struct FloorVert

```c
struct FloorVert
```

One corner of a floor polygon in world space.

Behavior:

- Stored inline at the end of a Floor. The floor tests read x and z for the point in polygon test and y for the height.

### struct Floor

```c
struct Floor
```

Pointer hazard: verts is declared with one element but holds nverts; sizeof(Floor) MUST NOT be used to size or step over one.

A walkable floor polygon with a layer mask and a variable number of corners.

Behavior:

- Floors come as null terminated pointer lists from a room (bgGetFloors) or a prop; movement code only reads them.

Invariants:

- A sloped floor needs at least three vertices, because the height is taken from the plane of the first three.

## Functions

None.

---

## Related

- Uses: [dmatag](dmatag.md), [prop_layout](prop_layout.md)
- Used By: [move](../src/move/move.md)
- Related Blobs: none
