<!-- cakeunbake:generated, do not edit by hand -->

[Prev](roomlight.md) | [Up](../../Home.md) | [Next](starfield.md)

# specialfx

Source: `src/fx/specialfx.c`

## Data

### struct SpecialFxGroup

```c
struct SpecialFxGroup
```

No docblock yet.

### struct SpawnFxGroup

```c
struct SpawnFxGroup
```

No docblock yet.

### struct SpecialFxVector

```c
struct SpecialFxVector
```

No docblock yet.

## Functions

### specialfxPreload

```c
void specialfxPreload(void);
```

Preloads the textures used by special effects.

### specialfxRestart

```c
void specialfxRestart(void);
```

Restarts the special effect system and clears every slot.

### specialfxReset

```c
void specialfxReset(void);
```

Resets the special effect system for a new level.

### specialfxEnd

```c
void specialfxEnd(void);
```

Ends the special effect system.

### specialfxCreate

```c
void *specialfxCreate(int type, const float *pos, const float *dir, const float *vel, int room, int owner, void *arg, int group);
```

Creates a special effect of a type.

Parameters:

- `type`: Effect type.
- `pos`: Start position.
- `dir`: Facing direction.
- `vel`: Start velocity.
- `room`: Room index.
- `owner`: Owner of the effect.
- `arg`: Type specific argument.
- `group`: Group index.

Returns: The new effect, or null when none is free.

---

## Related

- Uses: [specialfx_layout](../../include/specialfx_layout.md)
- Used By: none
- Related Blobs: none
