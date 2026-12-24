<!-- cakeunbake:generated, do not edit by hand -->

[Prev](loading_layout.md) | [Up](../Home.md) | [Next](lvsetup_layout.md)

# lv_layout

Source: `include/lv_layout.h`

## Data

### struct MmFileInfo

```c
struct MmFileInfo
```

Pointer hazard: mmfileGetInfo returns null for a buffer that is not a valid map, and lvGetTuneNum does not check for it.

Start of the header chunk of a loaded user map, read for the map's music choice.

Behavior:

- lvGetTuneNum gets it from mmfileGetInfo on mmtempbuffer when level 100 is loaded; it points into that buffer and owns nothing. The same bytes are written by the map maker through MapHeader.

Note: The member names are shifted against MapHeader: tune lies on the tileset and lock on the chosen tune number.

### struct LvPlayer

```c
struct LvPlayer
```

Player object as the level loop sees it: screen window, state, prop and view matrix.

Behavior:

- The type of currentplayer in lv.c, an overlay on the player record owned by the player system. lv.c reads it each frame to set up and draw that player's view.

### struct LvAttachment

```c
struct LvAttachment
```

Prop attached to a character, such as a held item, seen only for its flag word.

Behavior:

- lvGfx clears bit 0 on the player's own attachments while the world is drawn so that they do not appear in first person, then sets it again. The objects belong to the prop system.

### struct LvCharacter

```c
struct LvCharacter
```

Character record seen only for the three props attached to it.

Behavior:

- Reached through LvProp::character; lvGfx reads the pointers to hide the player's own items. Owned by the character system.

Note: lvGfx restores the right and left flag words it saved, but afterwards sets bit 0 of extra unconditionally, whatever its earlier value was.

### struct LvProp

```c
struct LvProp
```

Player prop seen only for its link to the character record.

Behavior:

- LvPlayer::prop points at it; lvGfx passes it to bulletMakeAttachedMinesInvisible and follows character. Not owned by the level code.

### struct LvTag

```c
struct LvTag
```

DMA tag written at gfxtag to chain a packet into the frame's display list.

Behavior:

- lv.c types gfxtag as a pointer to this; it fills the current tag, then advances the pointer. The display list buffer belongs to the display system.

### struct LvTexture

```c
struct LvTexture
```

Pointer hazard: The lookup result is not checked for null.

Texture preload entry seen for the assigned texture number (US 1.1 only).

Behavior:

- lvGfx casts the result of preloadGetTexName to it for the three loading screen images. The entry belongs to the preload list.

### struct LvWindow

```c
struct LvWindow
```

View of the global screen window used to lay out the US 1.1 loading screen text.

Behavior:

- The type lv_globals.h gives the global window, which window.c defines and fills. Read only.

### struct LvSoundPosition

```c
struct LvSoundPosition
```

World position of a looping ambient sound of a level.

Behavior:

- The level11Ambient, level21Ambient and level17Ambient objects are constants of this type; lv.c copies one to the stack and passes it to soundStartLoopRange.

## Functions

None.

---

## Related

- Uses: none
- Used By: [lv](../src/lv/lv.md)
- Related Blobs: none
