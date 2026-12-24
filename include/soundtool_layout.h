#ifndef SOUNDTOOL_LAYOUT_H
#define SOUNDTOOL_LAYOUT_H

/**
 * The sound tool's view of the current front end state: navigation bits, repeat amount and page depth.
 * @behavior Overlays the FrontDef that the front pointer selects; owned by the front end. soundtoolStart and the page
 * ticks reset and change it.
 */
typedef struct {
    /** Holds the front end player index, despite the name. */
    int curPage;
    /** Holds the page array pointer, despite the name; not accessed through this type. */
    int curItem;
    /** Holds the box array pointer, despite the name; not accessed through this type. */
    int curRow;
    /** Input bits: 0x4 up, 0x8 down, 0x10 left, 0x20 right. */
    int joyflags;
    /** Repeat amount of a held direction. */
    int joyhold;
    /** Page stack depth; decremented to close the top page, 0 closes the tool. */
    int numpages;
    /** Pending page and pointer position fields of the front end. */
    int pad18[4];
    /** Cleared by soundtoolStart; this offset is the FrontDef onDraw callback. */
    int closing;
} SoundtoolFrontState;

/**
 * Header of a sound tool menu: item count and layout origin, followed in memory by the items.
 * @behavior Static data (main_menu, soundselect_menu) read by menutick and by the shared stdMenumake; the items follow
 * at byte 16.
 */
typedef struct {
    /** Number of items. */
    int count;
    /** X origin of the layout. */
    u16 x;
    /** Y origin of the layout; also places the envelope box. */
    u16 y;
    /** Header word not accessed by the sound tool. */
    int selected;
    /** Header word not accessed by the sound tool. */
    int unk0c;
} SoundtoolMenu;

/**
 * One sound tool menu item: label, position, focus id, behaviour flags, linked data and navigation neighbours.
 * @behavior Static arrays following a SoundtoolMenu. The page ticks rewrite the text pointers that show sound names and
 * numbers.
 * @invariant id 0x8000 marks a back item.
 */
typedef struct {
    /** Label string, or a string table index; null hides the label. */
    char *text;
    /** X offset from the menu origin. */
    u16 x;
    /** Y offset, relative to the previous item when flag 0x20 is set. */
    u16 y;
    /** Focus id matched against the page's current box. */
    u16 id;
    /** 0x1 select opens a page, 0x4 edits the value in data, 0x20 laid out after the previous item, 0x40 disabled. */
    u16 flags;
    /** SoundtoolPageDef to open or SoundtoolGvVal to edit, according to flags. */
    void *data;
    /** Id focused when moving up; 0 means none. */
    u16 up;
    /** Id focused when moving down. */
    u16 down;
    /** Id focused when moving left. */
    u16 left;
    /** Id focused when moving right. */
    u16 right;
    /** Extra menu item word, not accessed by the sound tool. */
    int arg;
    /** Second extra word, not accessed by the sound tool. */
    int unk1c;
} SoundtoolMenuItem;

/**
 * A laid out clickable box of a sound tool page: screen rectangle, id and draw callback.
 * @behavior Rebuilt each frame by stdMenumake and makebox inside the front end box storage; only valid until the page's
 * next tick.
 */
typedef struct {
    /** Left edge in pixels. */
    u16 x;
    /** Top edge in pixels. */
    u16 y;
    /** Width in pixels. */
    u16 w;
    /** Height in pixels. */
    u16 h;
    /** Menu item id of the box. */
    u16 id;
    /** Box flags passed to makebox; not read by the sound tool. */
    u16 flags;
    /** Draw callback of the box (front end gfx). */
    int unk0c;
    /** Source menu item of the box; not read by the sound tool. */
    int item;
    /** Label of the box; not read by the sound tool. */
    int text;
} SoundtoolFrontBox;

/**
 * One open sound tool page: its definition, focused box and the boxes built this frame.
 * @behavior Overlays an entry of the front end page stack, which owns it; page tick and draw callbacks receive it.
 */
typedef struct {
    /** Holds the page definition pointer of the front end page, despite the name. */
    int id;
    /** Id of the focused item; 0 means none. */
    u16 cur;
    /** Selection halfword of the front end page; not accessed by the sound tool. */
    u16 selected;
    /** Boxes of the page in the shared front end storage. */
    SoundtoolFrontBox *boxes;
    /** Number of boxes; the tick rebuilds the list and count. */
    int numboxes;
    /** Lies past the 16 byte front end page; not accessed. */
    int extra;
} SoundtoolPageInfo;

/**
 * Static definition of a sound tool page: callbacks and the item focused when it opens.
 * @behavior Passed to frontPageSet and read by the front end as its PageDef; static data.
 * @note The front end calls the member at offset 4 before drawing boxes and the one at offset 12 after them.
 */
typedef struct {
    /** Called each frame while the page is on the stack. */
    void (*tick)(SoundtoolPageInfo *);
    /** Called before the boxes are drawn; draws the page background. */
    void (*draw)(SoundtoolPageInfo *);
    /** Id of the box focused when the page opens. */
    int flags;
    /** Draw callback run after the boxes; 0 in the sound tool pages. */
    int unk0c;
} SoundtoolPageDef;

/**
 * Value label list of a sound tool variable, laid out as two value and string index pairs.
 * @behavior Static data referenced by SoundtoolGvVal disp and read by the shared menu drawing code as an array of
 * choices ending with a zero label.
 * @note The field names do not describe a range; see the field lines.
 */
typedef struct {
    /** Value of the first choice. */
    int min;
    /** String index of the first choice's label. */
    int max;
    /** Value of the second choice; 0 in the terminator. */
    int cur;
    /** Label of the second choice; 0 ends the list. */
    int step;
} DispVal;

/**
 * An editable value of the sound tool menu, such as the volume.
 * @behavior Static instance gv_volume. mainPageTick loads it from the current sound, the menu code adjusts it and the
 * result is written back to the sound.
 */
typedef struct {
    /** Current value. */
    int cur;
    /** Lowest allowed value. */
    int min;
    /** Highest allowed value. */
    int max;
    /** Despite the name, the variable flags: bit 0x1 clamps at the ends, bit 0x2 multiplies the step by 655. */
    int step;
    /** Choice labels for special values, or null. */
    DispVal *disp;
    /** Change callback slot of the shared menu variable; 0 here. */
    int flags;
    /** Suffix string slot; 0 here. */
    int label;
    /** Right edge slot of the value text; 0 selects the default. */
    int unk1c;
    /** Left arrow offset slot; 0 selects the default. */
    int fmt;
    /** Right arrow offset slot; 0 selects the default. */
    int unit;
} SoundtoolGvVal;

/**
 * The sound tool's view of an animated zoom box used by its message popup.
 * @behavior Overlays the zoomboxes array of the front end (ZoomboxState); startMessage sets entry 0 through zoomboxInit
 * and messagePageDraw reads it.
 * @note The first five names do not match the underlying fields.
 */
typedef struct {
    /** Target rectangle left edge. */
    int kind;
    /** Target rectangle top edge. */
    int flags;
    /** Target rectangle right edge. */
    int id;
    /** Target rectangle bottom edge. */
    int unk0c;
    /** Packed fill colour. */
    int cursor;
    /** Current left edge. */
    int x;
    /** Current top edge. */
    int y;
    /** Current width. */
    int w;
    /** Current height. */
    int h;
    /** Animation frames left; 0 once the box is fully open and the text may be drawn. */
    int state;
} SoundtoolZoomBox;

/**
 * View of the active screen window used to place sound tool drawing.
 * @behavior Overlays the static window record maintained by the window module; read only.
 */
typedef struct {
    /**
     * Left edge in pixels; declared with x1, centre, width, half width and the y values, of which x0, y0, xc and yc are
     * read.
     */
    int x0, x1, xc, w, hw, y0, y1, yc;
} StWindow;

#if defined(VERSION_US_1_1)
/**
 * The sound tool's current selection: sound number and its envelope values.
 * @behavior Static instance snd, set by setcursound and soundtoolStart.
 */
typedef struct {
    /** Index of the edited sound, 0 to 1214. */
    int cursound;
    /** Points at the adsr array of that sound in sounds, so edits change the table directly. */
    short *adsr;
} SndToolState;
#endif

#endif
