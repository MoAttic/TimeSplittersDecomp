<!-- cakeunbake:nav:begin -->
Prev | [Up](../Home.md) | [Next](MenuWallpaper.md)
<!-- cakeunbake:nav:end -->

# Menu text and frames

This page specifies fonts, colors, rows and frames of the original PlayStation 2 menus. [MenuWallpaper](MenuWallpaper.md) covers the backdrop, the logo, the units and the blend equations.

## Sources

- [text](../src/text/text.md): glyphs, kerning and outline.
- [menus](../src/front/menus.md): rows, values, sliders and layout.
- [front](../src/front/front.md): input, repeat and page draw order.
- [gui](../src/front/gui.md): focus pulse, gradients and message text.
- [zoombox](../src/front/zoombox.md): framed panel.
- [textbox](../src/front/textbox.md): name entry pad.
- [frontred](../src/front/frontred.md): a temporary level list, no part of the menu design.
- `src/front/front_mpg.c`: menu colors, fonts, focus band, title and message boxes.

## Fonts

The fonts are bitmap atlases on the disc, under `textures/misc/`.

| Index | Atlas | Height (lines) | Menu use |
|---|---|---|---|
| 0 | `font09` | 16 | None on menu rows |
| 1 | `font07` | 12 | Rows, values, prompts and messages |
| 2 | `newsfont` | 16 | Large rows |
| 3 | `squarefont` | 14 | Accent marks |
| 4 | `itckabelfont` | 17 | Page title |

### Placing a character

- One texel is one pixel across and one field line down.
- A glyph record holds its atlas rectangle and a vertical offset.
- The game samples one texel row fewer than the glyph height and stretches it over the full height.
- Advance = glyph width + bearing + pair kerning. There is no extra tracking.
- The kerning table of a font holds `col`, `row` and `offset` per character. `offset` is the bearing.
- Pair kerning is `grid[11 * row(left) + col(right)]`.
- Bearings run from -2 to +2 px. Pair kerning runs from -4 to +1 px.
- A space is 9 px in `font07` and 13 px in `newsfont` and `itckabelfont`.
- Drawing advances a space by its width alone. Measuring also applies kerning to it.
- A measured width is the sum of advances less 1.

Measured widths check an implementation: Music 52, Music volume 131, Sound volume 135 and Screen Adjust 127 px in `font07`. Audio/Video is 173 px in `itckabelfont`.

### Outline and codes

The game draws an outline and no drop shadow. Four passes use the outline color at x - 2, y - 1, x + 2 and y + 1. A fifth pass uses the text color.

| Code | Effect |
|---|---|
| `^1` to `^5` | Pad icon: circle, cross, triangle, square, SELECT |
| Leading `~` | The message line takes the title color |
| Leading backquote | Adds half a line above the message line |

- An icon draws at its texture width and half its texture height. In fonts taller than 12 it sits 2 lines lower.
- In `font07`, `$` draws a percent sign and `%` draws an exclamation mark.
- US 2.0 and PAL draw an accented letter as its base letter. Outside English they add an accent mark from `squarefont`.

## Text colors

| Use | Program color | On screen | Outline color | Outline on screen |
|---|---|---|---|---|
| Idle row and value | `0x64646480` | `#C7C7C7` | `0x14141480` | `#282828` |
| Label of the focused row | `0x40787880` to `0x80787880` | `#80EFEF` to `#FFEFEF` | `0x00005080` | `#00009F` |
| Page title | `0x40787880` | `#80EFEF` | `0x00005080` | `#00009F` |
| Disabled | `0x1E1E1E80` | `#3C3C3C` | `0x00000040` | Black at 50% |
| Chosen item of a list | `0x80802880` | `#FFFF50` | `0x20200A80` | `#404014` |

Only red moves in the focus pulse. `red = 64 + (phase < 64 ? phase : 128 - phase)`, where `phase` is the video field count mod 128. The period is 2.13 s on NTSC and 2.56 s on PAL.

## Rows and input

- A row advances by the font height less 1. A row below a slider skips one more font height.
- A value row counts at least 300 px wide.
- A value ends at the row x + 256, or 320 for a large row. A window 500 px or wider uses 384 and 448.
- A choice value shows between two arrows. The right arrow sits 16 px after the value edge.
- An idle arrow has color `0x00400030`. A focused arrow is `0x008000AA`, with alpha AA of `64 + red / 2`.
- A focused arrow turns `0x7F7F7F80` while its direction is held.
- The value beside a focused label keeps the idle color.
- The back row draws the triangle icon, then its label 32 px to the right.
- The left stick counts as a direction past half travel.
- A new direction press acts at once. A held direction repeats every 13 ticks.
- Cross chooses a row. Triangle follows the back row.

A slider is 40% of the window width and 3% of its height, 14 lines below its row. Its backing is `0x00000040`, 2 px wider and 1 line taller on each side. The filled part is `0x287F147F` and the rest `0x2840147F`. A disabled slider gets a `0x00000040` cover.

## Page furniture

Draw order is backdrop, logo, focus band, title band, title, then rows.

| Part | Position | Drawing |
|---|---|---|
| Focus band | Whole window width, from row top + 1, 9 lines tall, 13 for a large row | `#282850`, additive. Alpha 0 at both edges and 100% at the row middle |
| Title band | x 0 to 192, lines 8 to 29 | `#000A14`, alpha blend, 100% at the left and 0 at x = 192 |
| Title | x 32, line 10 | `itckabelfont`, title color |

The row middle is the row x plus half the row width.

## Framed panel

Messages and questions use one frame, the zoom box.

- The frame texture is `textures/misc/mm_edge`, 24 by 24 texels, cut into nine parts of 8 by 8.
- A corner draws at 8 px by 4 lines. The frame sits outside the content rectangle.
- Edge parts stretch along their length only.
- The fill is `#000028`, opaque. The frame color is `0x7F7F7F7F`.
- A message box is the text width + 32 px by the text height + 16 lines, centered.
- Text is `font07` in the idle color. Each line is centered, and the first starts 3 lines below the top.
- The box opens in 10 ticks. It grows from its center, from 10% to 100% of both axes.
- The text appears at full size. The box closes at once.
- Cross or Triangle answers a plain message. Sound 140 plays on the answer.

## Name entry pad

- The pad is a grid of 11 by 5 keys inside a zoom box.
- The box is 280 px wide and 92 lines tall, or 79 lines with three text rows or more.
- It starts 140 px left of and 46 lines above the window center.
- Keys are 24 px apart across and 12 lines apart down.
- The focused key has a red fill whose alpha follows the focus pulse.
- Sound 141 plays on a move or a case change, and 140 on a typed character.
- Sound 142 plays on a delete, refusal or cancel, and 143 on accept.

<!-- cakeunbake:related:begin -->
---

## Related

- Uses: [front](../src/front/front.md), [src/front/frontred](../src/front/frontred.md), [gui](../src/front/gui.md), [menus](../src/front/menus.md), [src/front/textbox](../src/front/textbox.md), [zoombox](../src/front/zoombox.md), [src/text/text](../src/text/text.md)
- Used By: [MenuWallpaper](MenuWallpaper.md)
- Related Blobs: none
<!-- cakeunbake:related:end -->
