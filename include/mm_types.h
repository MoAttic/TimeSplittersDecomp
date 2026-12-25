#ifndef MM_TYPES_H
#define MM_TYPES_H

#include "types.h"

/**
 * A doorway of a map maker tile: its side, cell position, level and width.
 * @behavior Stored in the tile shape tables. mmMakeSeals looks for a matching doorway on the neighbouring tile with
 * mmFindPlug.
 */
typedef struct {
    /**
     * dir: Side the door faces, 1 to 4; values of equal parity lie on the same axis. x: Cell column within the tile. z:
     * Cell row within the tile. level: Floor within the tile. width: Door width; a plug must match it.
     */
    u8 dir, x, z, level, width;
} TileDoor;

/**
 * Position of one item type on a map maker tile.
 * @behavior Part of the static PadBlock of a tile; read when drawing items and when writing the map.
 */
typedef struct {
    /**
     * extref: The pad's reference number, which items match by their item type. flags: Pad flag bits; bit 0x10 marks an
     * item pad. hall: Room group number of the pad.
     */
    int extref, flags, hall;
    /** Position relative to the tile before rotation. */
    float xyz[3];
    /** Heading of the pad in degrees; not read by the map maker code. */
    float heading;
} TilePad;

/**
 * The item positions of one tile shape.
 * @behavior Static data reached through tilepaddata, indexed by tile number. The pad and link records are also read by
 * padAddTilePads through the same file layout.
 * @hazard The lookup loops read records[i].extref before testing i against count, and use records[count] when no
 * number matches.
 */
typedef struct {
    /** First word of the pad file; no code reads it, and its meaning is unknown. */
    int pad0;
    /** count: Number of entries in records. linkCount: Number of links that follow the pads; not read here. */
    int count, linkCount;
    /** The entries, following the header. */
    TilePad records[0];
} PadBlock;

#ifdef VERSION_US_1_1
/**
 * One selectable light type of the map maker: its display name and type code.
 * @behavior Static lighttypes table used by the light dialog and the light readout.
 */
typedef struct {
    /** Name of the light type: a string pointer in US 1.1, a string table index otherwise. */
    char *name;
    /** Light type code stored on placed lights. */
    u8 type;
} LightType;
#else
/**
 * One selectable light type of the map maker: its display name and type code.
 * @behavior Static lighttypes table used by the light dialog and the light readout.
 */
typedef struct {
    /** Name of the light type: a string pointer in US 1.1, a string table index otherwise. */
    short name;
    /** Light type code stored on placed lights. */
    u8 type;
} LightType;
#endif

#endif
