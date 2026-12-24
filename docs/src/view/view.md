<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../util/trig.md) | [Up](../../Home.md) | [Next](../window/window.md)

# view

Source: `src/view/view.c`

## Data

### struct Vec3

```c
struct Vec3
```

No docblock yet.

## Functions

### viewTick

```c
void viewTick(void);
```

Updates the free fly debug view from local pad 0.

Behavior:

- Turns view_angx and view_angy with the pad axes, rebuilds view_camdir, moves view_campos forward on x and z and, with buttons 0x40 and 0x10, up and down on y. Allocates viewmatrix with memdbAlloc and fills it with a look at matrix using the world up vector.

Note: Pitch is not clamped. The viewmatrix pointer is only valid while its scratch buffer lasts.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
