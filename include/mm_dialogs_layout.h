#ifndef MM_DIALOGS_LAYOUT_H
#define MM_DIALOGS_LAYOUT_H

#include "mm_types.h"

/**
 * Player record seen for its two camera matrices, used to project pad markers to the screen.
 * @behavior The type of currentplayer in mm_dialogs.c; findHighlightPad reads it. The player system owns the record and
 * matrices.
 */
typedef struct {
    /** Player data not used here. */
    unsigned char pad[1760];
    /** Projection matrix, applied after view. */
    float (*projection)[4];
    /** World to camera matrix. */
    float (*view)[4];
} ZoomPlayer;

/**
 * Cursor image number of the map maker pointer.
 * @behavior The type of mmcursor and CursorPos::type; the value is passed to guiDrawImage, and mmDrawCursor offsets the
 * image by a hotspot chosen from it. Values other than the named one (0 to 9) also occur.
 */
typedef enum {
    /** The dialog arrow, image 16; set on every stack entry by mmResetCursorPos. */
    CursorDefault = 16
} CursorType;

/**
 * A saved pointer position and cursor image.
 * @behavior Elements of the 10 entry cursorstack. mmPushCursorPos and mmPopCursorPos save and restore the dialog
 * pointer between editing contexts.
 * @hazard A push can leave the stack position at 10, and a pop from there writes entry 10, one past the array.
 */
typedef struct {
    /** Cursor image of this context. */
    CursorType type;
    /** Pointer x, 16.16 fixed point. */
    int x;
    /** Pointer y, 16.16 fixed point. */
    int y;
} CursorPos;

/**
 * Built in map maker tile as the dialogs see it: footprint, level count, cell data and next rotation.
 * @behavior tileset1 is static data; mmLoadTiles fixes up the row pointers and allocates the rotated copies in the tile
 * arena. The dialogs use the size to frame previews and lay out buttons.
 */
typedef struct {
    /** w: Width in grid cells. h: Depth in grid cells. d: Number of levels. */
    int w, h, d;
    /** Per level arrays of w times h cell bytes; only the first d are meaningful. */
    unsigned char *rows[4];
    /** Number of entries used in doors. */
    int numdoors;
    /** Storage for 16 packed 5-byte TileDoor records (direction, x, z, level, width). */
    unsigned char doors[80];
    /** The next quarter turn of this tile, or null after the third. */
    void *rot;
} Tile;

/**
 * The sixteen light colours of the map maker, copied as one block.
 * @behavior lightpalette holds the defaults; mmDialogsMake and the reset button copy it over custompalette by casting
 * to this type.
 */
typedef struct {
    /** Packed colours, one per palette slot. */
    int c[16];
} MmPalette;

/**
 * Style shared by dialog text boxes: layout flags and colours.
 * @behavior Static globals such as nt_center and nt_liston; NtBox::info points at one and drawNeattext reads it. Never
 * allocated or freed.
 */
typedef struct {
    /** Bit 1 centres the text, bit 2 uses the big font, bit 4 draws it greyed out. */
    int flags;
    /** Text colour. */
    int col;
    /** Background fill colour; 0 for no fill. */
    int bgcol;
} NtInfo;

/**
 * A front end box as the map maker dialogs fill and draw it: rectangle, draw callback, text and style.
 * @behavior makebox initialises each one in the page's box array, which the front end owns; makedialog and
 * makecolourdialog rebuild them every tick. The same record is MenusBox, so text and info occupy its item and text
 * words.
 */
typedef struct {
    /**
     * x: Left edge relative to the window. y: Top edge relative to the window. w: Width in pixels. h: Height in pixels.
     */
    unsigned short x, y, w, h;
    /**
     * id: Box id; not read through this type. flags: Option halfword given to makebox; bit 0 excludes the box from
     * pointer focus.
     */
    unsigned short id, flags;
    /** Draw callback word; set by makebox and not accessed through this type. */
    void *draw;
    /** Caption string, or null. Not owned. */
    char *text;
    /** Style of the box; drawNeattext dereferences it without a check. */
    NtInfo *info;
} NtBox;

/**
 * Font record seen only for its line height.
 * @behavior The type of curfont in mm_dialogs.c, owned by the text system; drawNeattext uses it to centre text
 * vertically.
 */
typedef struct {
    /** Leading font data not used here. */
    int hdr[3];
    /** Line height in pixels; halved when fontflags bit 0 is set. */
    int h;
} NtFont;

/**
 * The global screen window as the map maker dialogs read it: bounds, centre and size in pixels.
 * @behavior The type mm_dialogs.h gives window, which window.c defines and fills. Used to place boxes and project pad
 * markers.
 */
typedef struct {
    /**
     * x0: Left edge. x1: Right edge. xc: Horizontal centre. w: Width. hw: Half width. y0: Top edge. y1: Bottom edge.
     * yc: Vertical centre. h: Height. hh: Half height.
     */
    int x0, x1, xc, w, hw, y0, y1, yc, h, hh;
} NtWindow;

/**
 * The focused front end box as the map maker cursor sees it, used to frame it.
 * @behavior mmDrawCursor, installed as the front end's cursor callback, receives it or null. The box belongs to the
 * front end.
 */
typedef struct {
    /**
     * x: Left edge in pixels. y: Top edge in pixels. w: Width in pixels. h: Height in pixels. id: Box id; not read
     * here. flags: Bit 0 suppresses the frame.
     */
    unsigned short x, y, w, h, id, flags;
    /** Draw callback of the box; the colour wheel and slider boxes get no frame. */
    void (*draw)(NtBox *);
} CursorBox;

/**
 * An item pad of the tile shown in the zoomed preview, with its marker prop and last preview position.
 * @behavior padinfo holds 64 entries, cleared by zoomtilePreload. mmMakepadinfo fills numpadinfo of them from the
 * tile's pad file, creating a marker prop once per slot; aimpadinfo points at the one under the pointer. padrec points
 * into the loaded file; the prop system owns prop.
 */
typedef struct {
    /**
     * The 7-word pad record: word 0 is the pad id that items use as slot, word 1 its flags (0x10 marks an item pad),
     * words 3 to 5 its float position.
     */
    int *padrec;
    /** Marker prop of this entry, reused across tiles. */
    void *prop;
    /** Set to 0 when the entry is filled; not read by mm_dialogs. */
    int state;
    /** Marker position in preview space, updated by zoomtileTick and projected to find the aimed pad. */
    float pos[3];
} PadInfo;

/**
 * Preload entry of a tile pad file, seen for the loaded data pointer.
 * @behavior zoomtileReset casts the result of preloadGetFile to this and caches data in tilepaddata. The preload system
 * owns both.
 * @hazard The lookup result is not checked for null; the file MUST have been queued by zoomtilePreload.
 */
typedef struct {
    /** Entry type, link, sector and name; not used here. */
    int hdr[4];
    /** Loaded file contents. */
    void *data;
} ZtPreload;

/**
 * Placed map item as the preview reads it: the pad it sits on and its type.
 * @behavior objFindItem returns a pointer into the items of a map object; the map maker owns it. Read only here.
 */
typedef struct {
    /** Id of the pad the item occupies; not read through this type. */
    unsigned short slot;
    /** Item type, 0 to 19: selects the marker model and the itemdefs name. */
    unsigned short type;
} SpiItem;

/**
 * Untextured vertex of a shaded triangle strip: colour and screen position.
 * @behavior drawColourslide builds four on the stack and passes them to dlDrawTriangleStrip.
 */
typedef struct {
    /** Vertex colour. */
    unsigned int col;
    /** x: Screen x in pixels. y: Screen y in pixels. */
    int x, y;
} GuiVtx;

/**
 * An open map maker dialog page as its tick function sees it: focused id and box array.
 * @behavior A view of the front end's page record, used by the main dialog and the colour picker ticks, which rebuild
 * the boxes and store the count. The front end owns the record and boxes.
 */
typedef struct {
    /** Page definition pointer; not used here. */
    void *def;
    /** id: Id of the focused box. selected: Selection halfword; not used here. */
    unsigned short id, selected;
    /** Box array filled by makedialog or makecolourdialog. */
    NtBox *boxes;
    /** Number of boxes written. */
    int count;
} ColourPage;

/**
 * Front end box seen for its rectangle and id by the tile and palette swatch draw callbacks.
 * @behavior Passed to drawSelectbrick and drawColourbox by the front end, which owns it.
 */
typedef struct {
    /** Left edge in pixels. */
    unsigned short x;
    /** Top edge in pixels. */
    unsigned short y;
    /** Width in pixels. */
    unsigned short w;
    /** Height in pixels. */
    unsigned short h;
    /** 200 plus the tile index for a tile choice, or 64 plus the palette slot for a swatch. */
    unsigned short id;
} ColourBox;

/**
 * Stand-in map object used to draw a tile choice with the map's tile drawing code; only the level is set.
 * @behavior drawSelectbrick builds one on the stack and passes it to mmDrawTile, and saves and nulls mapobjects through
 * pointers of this type while doing so.
 * @note All words other than level are left uninitialised.
 */
typedef struct {
    /** Map object words before the level (kind, flags, cost, x, z); not set. */
    int prefix[5];
    /** Level of the object; set to editlevel so the current level is drawn. */
    int level;
    /** Remaining map object words; not set. */
    int tail[10];
} Brick;

#ifdef VERSION_US_1_1
/**
 * Entry of the map item definition table, seen for the item's name. The name is a pointer on US 1.1 and a string number
 * elsewhere.
 * @behavior itemdefs is static data; the dialog summary and the zoomed view read names from it. Other map maker units
 * view the same table with their own types.
 */
typedef struct {
    /** Item name string (US 1.1). */
    char *name;
    /** Item group word; not read through this type. */
    int group;
    /** Packed colour of the item's dot on the editor map; not read through this type. */
    int mapColour;
    /** Prop number of the item, negative for special codes; not read through this type. */
    int propNum;
} ZtItemDef;
#else
/**
 * Entry of the map item definition table, seen for the item's name. The name is a pointer on US 1.1 and a string number
 * elsewhere.
 * @behavior itemdefs is static data; the dialog summary and the zoomed view read names from it. Other map maker units
 * view the same table with their own types.
 */
typedef struct {
    /** Language string number of the item name (other builds). */
    short name_id;
    /** Upper half of the item's name word; not read, the string number is the low half. */
    short idHigh;
    /** Item group word; not read through this type. */
    int group;
    /** Packed colour of the item's dot on the editor map; not read through this type. */
    int mapColour;
    /** Prop number of the item, negative for special codes; not read through this type. */
    int propNum;
} ZtItemDef;
#endif

/**
 * One value and caption pair of the start weapon choice table.
 * @behavior disp_padactstart is static data; the item mode summary reads the captions of its first five entries.
 */
typedef struct {
    /** Setting value of the choice; not read through this type. */
    int value;
    /** Caption pointer, or outside US 1.1 a language string number below 1246. */
    char *text;
} StartLabel;

/**
 * The zoomed tile view's page record as its tick function sees it.
 * @behavior A view of the front end's 16-byte page record, passed to zoomtilePageTick and forwarded to padactPageTick.
 */
typedef struct ZPI {
    /** Page definition as halfwords; element 4, its initially focused id, is set to the current pad action on exit. */
    unsigned short *pageptr;
    /** Id of the focused box; not read through this type. */
    unsigned short cur;
    /** Selection halfword; not used through this type. */
    unsigned short selected;
    /** Box array word; not used through this type. */
    void *boxes;
    /** Box count word; not used through this type. */
    int numboxes;
} ZPage;

/**
 * A placed map tile object as the zoomed view needs it: rotation and tile shape.
 * @behavior mmStartZoomTileView receives the highlighted map object, keeps it in zoomtileobj and derives the preview
 * tile and starting angle. The map maker owns the object.
 */
typedef struct {
    /** Object kind word; not read through this type. */
    int type;
    /** Selection flag word; not read through this type. */
    int flags;
    /** Map cost of the tile without its items; not read through this type. */
    int cost;
    /** x: Map position on the first axis. z: Map position on the second axis. Neither is read through this type. */
    int x, z;
    /** Floor level of the tile; zoomtileGfx subtracts it from editlevel to pick the highlighted level. */
    int level;
    /** Quarter turn direction, an index into tilerotang. */
    int rot;
    /** lightType: Light type of the tile. lightPhase: Light phase. Neither is read through this type. */
    unsigned char lightType, lightPhase;
    /** Packed light colour; not read through this type. */
    int lightColour;
    /** Unrotated tile definition; its offset in tileset1 gives the tile number. */
    Tile *tile;
} ZtObj;

#endif
