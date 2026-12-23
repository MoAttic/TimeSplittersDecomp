<!-- cakeunbake:generated, do not edit by hand -->

[Prev](specialfx.md) | [Up](../../Home.md) | [Next](weather.md)

# starfield

Source: `src/fx/starfield.c`

## Data

### struct Star

```c
struct Star
```

No docblock yet.

### struct DmaTag

```c
struct DmaTag
```

No docblock yet.

### struct StarWindow

```c
struct StarWindow
```

No docblock yet.

### struct StarOrigin

```c
struct StarOrigin
```

No docblock yet.

## Functions

### starfieldPreload

```c
void starfieldPreload(void);
```

Preloads the textures used by the star field.

### setStar

```c
void setStar(int i);
```

Places a star at random in the field.

Parameters:

- `i`: Star index.

### starfieldRestart

```c
void starfieldRestart(void);
```

Restarts the star field and places every star.

### starfieldReset

```c
void starfieldReset(void);
```

Resets the star field for a new level.

### starfieldTick

```c
void starfieldTick(void);
```

Moves the stars each frame.

### drawParticle

```c
static inline void drawParticle(int w, int h, unsigned int *col, int i, float *a, float *b, float *c, float *d);
```

Emits one star quad.

Parameters:

- `w`: Texture width.
- `h`: Texture height.
- `col`: Colour list.
- `i`: Star index.
- `a`: First corner.
- `b`: Second corner.
- `c`: Third corner.
- `d`: Fourth corner.

### specialParticlesGfx

```c
void specialParticlesGfx(float pos[][3], unsigned int *col, int count, int w, int h);
```

Draws a list of special particles as quads.

Parameters:

- `pos`: Particle positions.
- `col`: Particle colours.
- `count`: Number of particles.
- `w`: Texture width.
- `h`: Texture height.

### starfieldGfx

```c
void starfieldGfx(void);
```

Draws the star field.

---

## Related

- Uses: [starfield_layout](../../include/starfield_layout.md)
- Used By: none
- Related Blobs: none
