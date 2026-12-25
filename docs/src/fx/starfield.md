<!-- cakeunbake:generated, do not edit by hand -->

[Prev](specialfx.md) | [Up](../../Home.md) | [Next](weather.md)

# starfield

Source: `src/fx/starfield.c`

## Data

None.

## Functions

### starfieldPreload

```c
void starfieldPreload(void);
```

Preloads the textures used by the star field.

Behavior:

- Preloads the two textures on level 17 only.

### setStar

```c
void setStar(int i);
```

Places a star at random in the field.

Behavior:

- Gives the star random signs for depth and drift and a random grey blue colour.

Parameters:

- `i`: Star index.

### starfieldRestart

```c
void starfieldRestart(void);
```

Restarts the star field and places every star.

Behavior:

- On level 17, looks up the textures and reseeds the 200 stars and 50 fire particles.

### starfieldReset

```c
void starfieldReset(void);
```

Resets the star field for a new level.

Behavior:

- Calls starfieldRestart.

### starfieldTick

```c
void starfieldTick(void);
```

Moves the stars each frame.

Behavior:

- Does nothing; the stars move while they are drawn.

### drawParticle

```c
static inline void drawParticle(int w, int h, unsigned int *col, int i, float *a, float *b, float *c, float *d);
```

Emits one star quad.

Behavior:

- Appends one textured quad packet to the display list.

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

Behavior:

- Projects each position, skips those outside the view volume and draws a quad sized by distance.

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

Behavior:

- On level 17, ages and draws the star sets of whichever of rooms 11, 47 and 16 are visible. Room 47 also draws the 50 space fires with their own texture.

---

## Related

- Uses: [starfield_layout](../../include/starfield_layout.md)
- Used By: none
- Related Blobs: none
