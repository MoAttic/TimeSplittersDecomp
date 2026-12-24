#ifndef MM_TYPES_H
#define MM_TYPES_H

#include "types.h"

/**
 * A doorway of a map maker tile: its side, cell position, level and width.
 * @behavior Stored in the tile shape tables. mmMakeSeals looks for a matching doorway on the neighbouring tile with
 * mmFindPlug.
 */
typedef struct { u8 dir, x, z, level, width; /**< dir: Side the door faces, 1 to 4; values of equal parity lie on the same axis. x: Cell column within the tile. z: Cell row within the tile. level: Floor within the tile. width: Door width; a plug must match it. */ } TileDoor;

/**
 * Position of one item type on a map maker tile.
 * @behavior Part of the static PadBlock of a tile; read when drawing items and when writing the map.
 */
typedef struct { int type, pad[2]; /**< type: Item type the position applies to. pad: Two words not read. */ float xyz[3]; /**< Position relative to the tile before rotation. */ int other; /**< Word not read by the map maker code. */ } TilePad;

/**
 * The item positions of one tile shape.
 * @behavior Static data reached through tilepaddata, indexed by tile number.
 * @hazard The lookup loops read pads[i].type before testing i against count, and use pads[count] when no type matches.
 */
typedef struct { int unused, count, extra; /**< unused: First word, not read. count: Number of entries in pads. extra: Word not read. */ TilePad pads[0]; /**< The entries, following the header. */ } PadBlock;

#ifdef VERSION_US_1_1
/**
 * One selectable light type of the map maker: its display name and type code.
 * @behavior Static lighttypes table used by the light dialog and the light readout.
 */
typedef struct { char *name; /**< Name of the light type: a string pointer in US 1.1, a string table index otherwise. */ u8 type, pad[3]; /**< type: Light type code stored on placed lights. pad: Alignment filler, not accessed. */ } LightType;
#else
/**
 * One selectable light type of the map maker: its display name and type code.
 * @behavior Static lighttypes table used by the light dialog and the light readout.
 */
typedef struct { short name; /**< Name of the light type: a string pointer in US 1.1, a string table index otherwise. */ u8 type, pad; /**< type: Light type code stored on placed lights. pad: Alignment filler, not accessed. */ } LightType;
#endif

#endif
