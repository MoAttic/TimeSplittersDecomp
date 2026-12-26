<!-- cakeunbake:nav:begin -->
[Prev](MenuText.md) | [Up](../Home.md) | Next
<!-- cakeunbake:nav:end -->

# Menu wallpaper and logo

This page specifies how the original PlayStation 2 game draws and animates its menu backdrop and logo. [MenuText](MenuText.md) covers text and frames.

## Sources

- [frontfx](../src/front/frontfx.md): backdrop, logo and their clocks.
- `src/front/front_mpg.c`: which menu page draws them.

## Units and colors

- The screen is 640 pixels across and shows at 4:3.
- NTSC draws 224 field lines. PAL draws 256.
- Positions give x in pixels and y in lines.
- Program colors are `0xRRGGBBAA`. Alpha 128 is 100%.
- A textured draw multiplies each texel by color / 128. Color `0x64` on a white texel shows as 199.
- A plain fill uses the color bytes as they stand.
- Blend mode numbers differ between releases. These pages name the equation instead.

| Name | Equation |
|---|---|
| Alpha blend | `out = src * a + dst * (1 - a)` |
| Additive | `out = src * a + dst` |

## Backdrop

Two warped cloud layers scroll over black. Both use alpha blend, and layer 2 lies on layer 1.

| | Layer 1 | Layer 2 |
|---|---|---|
| Texture | `textures/misc/clouds` | `textures/misc/back1` |
| Vertex color | `0x1515256F` | `0x1F1F2F5F` |
| White texel shows as | `#2A2A4A` at 87% | `#3E3E5E` at 74% |
| Cells per texture repeat, across and down | 9, 4 | 16, 8 |
| Warp size `ax`, `ay` | 7 px, 5 lines | 4 px, 2 lines |
| Space factors `a, b, c, d` | 0.10, 0.15, 0.12, 0.07 | 0.15, 0.07, 0.08, 0.12 |
| Time factors `ta, tb, tc, td` | 1.0, 0.7, 1.5, 0.9 | 1.0, 0.7, 1.5, 0.9 |
| Offset across | 0.2, fixed | 0, fixed |
| Offset down, per second | 0.048 | 0.021 |

Both textures are 256 by 256 texels, white with varying alpha.

### Mesh

Each layer is a mesh of 15 by 7 cells. It overhangs the screen, so the warp shows no edge. `H` is 224 on NTSC and 256 on PAL.

```text
stepX = (640 + 4*ax) / 15          stepY = (H + 4*ay) / 7
x0 = j*stepX - 2*ax                y0 = i*stepY - 2*ay          (j 0..15, i 0..7)
x  = x0 + ax * ( sin(a*x0 + ta*t) + sin(c*y0 + tc*t) )
y  = y0 + ay * ( sin(b*x0 + tb*t) + sin(d*y0 + td*t) )
```

Texture coordinates belong to cells, not to vertices. Cell `(col, row)` has these edges, in texture widths and heights.

```text
uLeft   = (col mod across) / across + offsetAcross
uRight  = ((col mod across) + 1) / across + offsetAcross - 1/16 texel
vTop    = (row mod down) / down + offsetDown
vBottom = ((row mod down) + 1) / down + offsetDown - 1/16 texel
```

- `t` is in seconds. The space factors are radians per pixel or per line.
- The sine comes from a table of 2048 entries per turn.
- US 2.0 and PAL add half a texel to every texture coordinate. US 1.10 adds none.
- Dithering is on while the layers draw.
- The texture wraps. The `clouds` texture does not tile cleanly, so a soft vertical seam shows near x = 310.

### Clock

The game adds a fixed step on each menu tick.

| Release | Step in `t` | Layer 1 down per tick | Layer 2 down per tick |
|---|---|---|---|
| NTSC | 1/60 s | 0.0008 | 0.00035 |
| PAL | 1/50 s | 0.00096 | 0.00042 |

Both releases reach 0.048 and 0.021 per second at one tick per field. Each offset wraps at 1.

The clock and offsets reset when the front end loads. A page change leaves them running.

### Which pages draw it

| Page kind | Backdrop | Logo |
|---|---|---|
| Ordinary menu page | Yes | Small |
| Character selection | No | No |
| Goodies | Yes | Small, with a sweep over it |

## Small logo

Ordinary pages show the logo at the top right. It is centered at x = 500, line 19, and never moves between pages.

It scales a 640 by 112 layer by 0.5 across and 0.2 down. Draw order is:

1. The keyframed streaks, alpha blended.
2. `logoglow`, additive, color `0x3F3F3F46`, 320 px by 22.4 lines.
3. `logotop1` on the left and `logotop2` on the right, alpha blended, black with alpha 69. Together they cover 256 px by 22.4 lines.

### Streaks

Twenty streaks run on a 3 second loop. Size and color move in a straight line from start to end of each one.

A streak at scale 1 covers 320 px by 22.4 lines, centered on the logo. Alpha is the value written into the color, so 100% means 127 of 128.

| Texture | Count | Starts at (s) | Lasts (s) | Scale across | Scale down | Color | Alpha |
|---|---|---|---|---|---|---|---|
| `logoback` | 10 | 0, then every 0.3 | 1.5 | 0 to 2 | 0 to 1.2 | White. The 2nd and 7th are `#0080FF` | 48% to 0 |
| `logoback` | 2 | 0, 1.5 | 3.0 | 0 to 2 | 0 to 1.5 | `#80B2FF` to `#FFB280` | 48% to 0 |
| `logo10` | 2 | 0.5, 2.0 | 3.0, 3.5 | 0 to 2 | 0.3 | `#99BFFF` | 12% to 0 |
| `logo10` | 3 | 0.25, 1.25, 2.25 | 3.0 | 0.55 to 1 | 0 to 2 | `#80B2FF` to white | 19.5% to 0 |
| `logo10` | 3 | 0.75, 1.75, 2.75 | 3.0 | 0.65 | 0 to 2.5 | `#80B2FF` to white | 19.5% to 0 |

A streak that ends at or after 3 seconds carries on into the next loop. The 3.5 second streak overlaps itself. Its old tail shows until 2.5 s, then the new run appears already 0.5 s old.

The title screen draws the same layers larger, with a flare intro. `frontfxTick` holds that timeline.

<!-- cakeunbake:related:begin -->
---

## Related

- Uses: [frontfx](../src/front/frontfx.md)
- Used By: [MenuText](MenuText.md)
- Related Blobs: none
<!-- cakeunbake:related:end -->
