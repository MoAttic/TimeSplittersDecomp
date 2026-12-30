#include "../../include/pad.h" /* TimeSplitters (USA) v2.00, pad/pad.c. */
#include "../../include/pad_globals.h"
#include "../../include/types.h"
#include "../../include/boss.h"
#include "../../include/lv.h"

#include "../../include/pad_layout.h"
#include "../../include/player_layout.h"

/**
 * A navigation point placed in a level.
 * @behavior One record of the levelpads table, as loaded from a pad file or built from map tiles.
 */
typedef struct {
    /** Number other data uses to refer to the pad; -1 when it has none. */
    int extref;
    /** Bit 0: the slot is in use. The other bits mark doorway sides and editor settings. */
    int flags;
    /** Hall the pad belongs to. */
    short hall;
    /** Room found at the position by padSetRoomNums. */
    short room;
    /** World position. */
    float pos[3];
    /** Facing direction in degrees. */
    float heading;
} Pad;

/**
 * A connection between two pads.
 * @behavior One record of the levellinks table, read by both route searches.
 * @invariant from and to index levelpads.
 */
typedef struct {
    /** Bit 0: the link is in use. Bit 1: it can be travelled only from `from` to `to`. */
    int flags;
    /** Pad index at the start. */
    int from;
    /** Pad index at the end. */
    int to;
    /** Cost of a tile link as its file gives it, zero for other links. Only the pad file writer reads it. */
    float fileCost;
    /** Cost read by the route searches for a one link route. */
    float cost;
} Link;

/**
 * One node of the A* route searches.
 * @behavior Nodes sit on an open, closed or free list; hr_routes and r_routes hold the two pools.
 */
typedef struct {
    /** Next node on the same list, or -1. */
    short next;
    /** Node it was reached from, or -1. */
    short parent;
    /** Pad this node reaches. */
    short navPad;
    /** Link index used to reach that pad. */
    short dest;
    /** Cost from the start. */
    float g;
    /** Estimated total cost; the open list is sorted by it. */
    float f;
} Route;





int sprintf(char *s, const char *fmt, ...);
void *memAlloc(int size, int align);
void *memset(void *dst, int val, unsigned int size);
void preloadAddFile(const char *name, int flag);
float hrCalcestcost(int from, int to);
float rCalcestcost(int from, int to);
float sqrtf(float x);
void generatepad(Pad *p);
void printpadinfo(Pad *p);

/* The first lit4 word, pi, is the constant generatepad loads; the compiler emits it there and the rest follows it. */

int pad_rev __attribute__((section(".sdata"))) = 1;
Pad *levelpads __attribute__((section(".sdata"))) = 0;
Link *levellinks __attribute__((section(".sdata"))) = 0;
void *levelpadsextra __attribute__((section(".sdata"))) = 0;
float lastroutecost __attribute__((section(".sdata"))) = 0;
float lasthallroutecost __attribute__((section(".sdata"))) = 0;
int plmode __attribute__((section(".sdata"))) = 1;
int linkmode __attribute__((section(".sdata"))) = 0;
int padflagmode __attribute__((section(".sdata"))) = 0;
int aimpad __attribute__((section(".sdata"))) = 0;
int lastpad __attribute__((section(".sdata"))) = 0;
int curpad __attribute__((section(".sdata"))) = 0;
int curpadnum __attribute__((section(".sdata"))) = -1;
int lastpadnum __attribute__((section(".sdata"))) = -1;
int curhall __attribute__((section(".sdata"))) = 0;
char padFlagOneFmt[] __attribute__((section(".sdata"))) = "1";
char padFlagZeroFmt[] __attribute__((section(".sdata"))) = "0";
float padTwinMaxDist __attribute__((section(".sdata"))) = 3.40282347e38f;
char padBackupFmt[] __attribute__((section(".sdata"))) = "%s.bak";
float padClosestMaxDist __attribute__((section(".sdata"))) = 3.40282347e38f;
float padListMaxDist __attribute__((section(".sdata"))) = 3.40282347e38f;
int numpads __attribute__((section(".sdata"))) = 0;
int numlinks __attribute__((section(".sdata"))) = 0;
/**
 * The links belonging to one hall.
 * @behavior halls[n] points at one variable length record used to expand a route node.
 * @hazard indices is declared with one element but holds pads + external + internal entries.
 */
typedef struct {
    /** pads: number of pad indexes. external: number of links leaving the hall. internal: number of links inside it. */
    int pads, external, internal;
    /** Pad indexes, then external link indexes, then internal link indexes. */
    int indices[1];
} Hall;

Hall **halls __attribute__((section(".sdata"))) = 0;
int numhalls __attribute__((section(".sdata"))) = 0;

int numactivepads __attribute__((section(".sbss")));
int numactiveintlinks __attribute__((section(".sbss")));
int numactivehalllinks __attribute__((section(".sbss")));
static int pad_sbss_pad0 __attribute__((section(".sbss")));
int hr_openlist __attribute__((section(".sbss")));
static int pad_sbss_pad1 __attribute__((section(".sbss")));
int hr_closedlist __attribute__((section(".sbss")));
static int pad_sbss_pad2 __attribute__((section(".sbss")));
int hr_freelist __attribute__((section(".sbss")));
int hr_destpadnum __attribute__((section(".sbss")));
int hr_desthallnum __attribute__((section(".sbss")));
static int pad_sbss_pad3 __attribute__((section(".sbss")));
int r_openlist __attribute__((section(".sbss")));
static int pad_sbss_pad4 __attribute__((section(".sbss")));
int r_closedlist __attribute__((section(".sbss")));
static int pad_sbss_pad5 __attribute__((section(".sbss")));
int r_freelist __attribute__((section(".sbss")));
int r_destpadnum __attribute__((section(".sbss")));

char padfileinname[64] __attribute__((section(".bss")));
char padfileoutname[64] __attribute__((section(".bss")));
Route hr_routes[1000] __attribute__((section(".bss")));
Route r_routes[1000] __attribute__((section(".bss")));

/**
 * Names the pad file that the current level loads.
 *
 * @behavior Writes `host0:pad/data/level<n>.raw` to padfileinname; level 27 with game type 1, 2,
 *   3, 5 or 6 uses the `_reduced` file instead.
 * @return padfileinname, overwritten by the next call
 */
char *padFileInName(void) {
    if (lvlevelnum == 27 && (
            curgameparms.gametype == 1 || curgameparms.gametype == 2 || curgameparms.gametype == 3 ||
            curgameparms.gametype == 5 || curgameparms.gametype == 6)) {
        sprintf(padfileinname, "host0:pad/data/level%d_reduced.raw", lvlevelnum);
    } else {
        sprintf(padfileinname, "host0:pad/data/level%d.raw", lvlevelnum);
    }
    return padfileinname;
}

/**
 * Names the text pad file that the pad editor saves.
 *
 * @behavior Writes `host0:pad/data/level<n>.dsm` to padfileoutname.
 * @return padfileoutname, overwritten by the next call
 */
char *padFileOutName(void) {
    sprintf(padfileoutname, "host0:pad/data/level%d.dsm", lvlevelnum);
    return padfileoutname;
}

/**
 * Empty module creation hook of the pad system.
 *
 * @behavior Does nothing and has no side effects.
 */
void padMake(void) {
}

/**
 * Allocates the pad and link tables for a new level.
 *
 * @behavior Allocates and zeroes room for 2400 pads, 4400 links and an extra pad-sized area. On
 *   level 100 it zeroes all counts; on other levels it queues the pad file for preload.
 */
void padPreload(void) {
    levelpads = (Pad *)memAlloc(0x10680, 1);
    memset(levelpads, 0, 0x10680);
    levellinks = (Link *)memAlloc(0x157c0, 1);
    memset(levellinks, 0, 0x157c0);
    levelpadsextra = memAlloc(0x10680, 1);
    memset(levelpadsextra, 0, 0x10680);
    if (lvlevelnum == 100) {
        numpads = 0;
        numlinks = 0;
        numactivepads = 0;
        numactiveintlinks = 0;
        numactivehalllinks = 0;
        numhalls = 0;
    } else {
        preloadAddFile(padFileInName(), 0);
    }
}

/**
 * Clears the per-pad restart flag.
 *
 * @behavior Clears flag 0x10000 on every pad below numpads.
 */
void padRestart(void) {
    int i;
    for (i = 0; i < numpads; i++) {
        levelpads[i].flags &= ~0x10000;
    }
}

void exit(int status);
void padLinkTileSetPads(void);
void padLoad(char *name);
void padCheckLinks(void);
void padSetRoomNums(void);

/**
 * Loads the level's pad graph and builds the per-hall tables used by routing.
 *
 * @behavior Loads the pad file (level 100 links its tile pads instead), checks the links,
 *   allocates halls with each hall's pads, external links and internal links, then sets pad rooms
 *   and clears restart flags.
 * @note Stops early when there are no pads. Only links enabled at this time enter the hall tables.
 * @hazard More than 2400 pads or 4400 links calls exit(-1), after the tables have already been
 *   filled.
 */
void padReset(void) {
    int i, j, size;
    Hall *h;
    if (lvlevelnum == 100) padLinkTileSetPads();
    else padLoad(padFileInName());
    if (numpads <= 0) return;
    if (numpads > 2400 || numlinks > 4400) exit(-1);
    padCheckLinks();
    numhalls = 0;
    for (i = 0; i < numpads; i++) {
        if (levelpads[i].hall >= numhalls) numhalls = levelpads[i].hall + 1;
    }
    size = numhalls * 16 + numactivepads * 4 + numactivehalllinks * 8 + numactiveintlinks * 4;
    halls = memAlloc((size + 15) & 0xfffffff0U, 1);
    h = (Hall *)(halls + numhalls);
    for (i = 0; i < numhalls; i++) {
        h->pads = 0;
        h->external = 0;
        h->internal = 0;
        halls[i] = h;
        for (j = 0; j < numpads; j++) {
            if ((levelpads[j].flags & 1) && levelpads[j].hall == i)
                h->indices[h->pads++] = j;
        }
        for (j = 0; j < numlinks; j++) {
            Link *l = &levellinks[j];
            if (l->flags & 1) {
                int from = levelpads[l->from].hall, to = levelpads[l->to].hall;
                if (from != to && (from == i || to == i))
                    h->indices[h->pads + h->external++] = j;
            }
        }
        for (j = 0; j < numlinks; j++) {
            Link *l = &levellinks[j];
            if (l->flags & 1) {
                int from = levelpads[l->from].hall, to = levelpads[l->to].hall;
                if (from == i && i == to)
                    h->indices[h->pads + h->external + h->internal++] = j;
            }
        }
        h = (Hall *)&h->indices[h->pads + h->external + h->internal];
    }
    padSetRoomNums();
    padRestart();
}

/**
 * Forgets the pad and link tables when the level ends.
 *
 * @behavior Nulls levelpads and levellinks unless the level is restarting; no memory is freed
 *   here.
 */
void padEnd(void) {
    if (!restart) {
        levelpads = 0;
        levellinks = 0;
    }
}

/**
 * Empty retail stub for drawing one pad label.
 *
 * @behavior Does nothing and has no side effects.
 */
void padOnePadLabelGfx(void) {
}

/**
 * Empty retail stub for drawing a pad's external reference label.
 *
 * @behavior Does nothing and has no side effects.
 */
void padOnePadLabelExtrefGfx(void) {
}

/**
 * Empty retail stub for drawing pad external references.
 *
 * @behavior Does nothing and has no side effects.
 */
void padPadExtrefGfx(void) {
}

/**
 * Empty retail stub for drawing one pad.
 *
 * @behavior Does nothing and has no side effects.
 */
void padOnePadGfx(void) {
}

/**
 * Empty retail stub for drawing a pad editor line.
 *
 * @behavior Does nothing and has no side effects.
 */
void padDrawLineGfx(void) {
}

/**
 * Empty retail stub for drawing one pad link.
 *
 * @behavior Does nothing and has no side effects.
 */
void padOneLinkGfx(void) {
}

/**
 * Empty retail stub for printing a pad's details.
 *
 * @behavior Does nothing and has no side effects.
 * @param p pad that would be printed; ignored
 */
void printpadinfo(Pad *p) {
}

float atan2f(float y, float x);
/**
 * Initialises a pad from where the current player stands and faces.
 *
 * @behavior Sets external reference -1, flags 1, hall curhall, the player's position and the yaw
 *   of the player's direction in degrees, 0 when looking straight up or down. The room is not set.
 * @note The position is the three words from the aim point and the direction from the aim hit vector.
 * @param p pad to overwrite
 */
void generatepad(Pad *p) {
    PlayerRecord *pl = currentplayer;
    p->extref = -1;
    p->flags = 1;
    p->hall = curhall;
    p->pos[0] = pl->aim.aimPoint[0];
    p->pos[1] = pl->aim.aimPoint[1];
    p->pos[2] = pl->aim.aimPoint[2];
    if (pl->aim.aimHit[1] == 1.0f) {
        p->heading = 0;
    } else if (pl->aim.aimHit[1] == -1.0f) {
        p->heading = 0;
    } else {
        p->heading = atan2f(pl->aim.aimHit[0], pl->aim.aimHit[2]) * 180.0f / 3.1415927f;
    }
}
/**
 * Appends a new editor pad at the current player.
 *
 * @behavior Fills the next slot with generatepad, numbers it one above the previous pad (1001 for
 *   the first) and counts it as active.
 * @hazard The 2400 pad capacity is not checked.
 */
void createpad(void) {
    int idx = numpads++;
    Pad *p = &levelpads[idx];
    generatepad(p);
    if (numpads == 1) {
        p->extref = 1001;
    } else {
        p->extref = levelpads[numpads - 2].extref + 1;
    }
    numactivepads++;
    printpadinfo(p);
}
/**
 * Disables a link and removes it from the link totals.
 *
 * @behavior Clears the enabled flag and decrements the internal or between-hall count. The hall
 *   tables are not rebuilt.
 * @param l enabled link; a disabled one is counted out twice
 */
void deletelink(Link *l) {
    int h1 = levelpads[l->from].hall;
    int h2 = levelpads[l->to].hall;
    l->flags &= ~1U;
    if (h1 == h2) {
        numactiveintlinks--;
    } else {
        numactivehalllinks--;
    }
}
/**
 * Disables a pad together with all of its links.
 *
 * @behavior Deletes every enabled link that starts or ends at the pad, clears the pad's in-use
 *   flag and decrements numactivepads.
 * @param p pad in levelpads that is in use
 */
void deletepad(Pad *p) {
    int idx = p - levelpads;
    int i;
    for (i = 0; i < numlinks; i++) {
        Link *l = &levellinks[i];
        if ((l->flags & 1) && (l->from == idx || l->to == idx)) {
            deletelink(l);
        }
    }
    p->flags &= ~1U;
    numactivepads--;
}
/**
 * Obtains a link slot for a new link.
 *
 * @behavior Reuses the first slot whose flags are all zero, otherwise grows numlinks by one.
 * @return the slot, not yet initialised
 * @hazard The 4400 link capacity is not checked.
 */
Link *newlink(void) {
    int idx = -1;
    int i;
    for (i = 0; idx < 0 && i < numlinks; i++) {
        if (levellinks[i].flags == 0) {
            idx = i;
        }
    }
    if (idx < 0) {
        idx = numlinks++;
    }
    return &levellinks[idx];
}
/**
 * Looks for an enabled link joining two pads in either direction.
 *
 * @behavior Scans all links and ignores the one-way flag.
 * @param p1 first pad in levelpads
 * @param p2 second pad in levelpads
 * @return the link, or null when the pads are not linked
 */
Link *findlink(Pad *p1, Pad *p2) {
    int n1 = p1 - levelpads;
    int n2 = p2 - levelpads;
    int i;
    for (i = 0; i < numlinks; i++) {
        Link *l = &levellinks[i];
        if (l->flags & 1) {
            if ((l->from == n1 && l->to == n2) ||
                (l->from == n2 && l->to == n1)) {
                return l;
            }
        }
    }
    return 0;
}
/**
 * Finds the link index joining two pads given by external reference.
 *
 * @behavior Converts both references to pad indexes and returns the first link between them,
 *   enabled or not, in either direction.
 * @param extref1 external reference of one pad
 * @param extref2 external reference of the other pad
 * @return the link index, or 0 when none matches
 * @bug A missing link is indistinguishable from link 0.
 */
int padGetLinkNum(int extref1, int extref2) {
    int p1 = padNumFromExtref(extref1);
    int p2 = padNumFromExtref(extref2);
    int i;
    for (i = 0; i < numlinks; i++) {
        Link *l = &levellinks[i];
        if ((l->from == p1 && l->to == p2) || (l->from == p2 && l->to == p1)) {
            return i;
        }
    }
    return 0;
}
/**
 * Lists the pads reachable from a pad over one enabled link.
 *
 * @behavior Writes the far end of each enabled link, following one-way links only from their
 *   start.
 * @param pad pad index
 * @param out receives pad indexes; MUST hold `max` entries
 * @param max output capacity; MUST be positive
 * @return the number of indexes written
 */
int findpadslinked2pad(int pad, int *out, int max) {
    int i;
    int count = 0;
    for (i = 0; i < numlinks; i++) {
        Link *l = &levellinks[i];
        if (l->flags & 1) {
            if (l->from == pad) {
                out[count++] = l->to;
            }
            if (l->to == pad && !(l->flags & 2)) {
                out[count++] = l->from;
            }
        }
        if (count >= max) {
            return count;
        }
    }
    return count;
}

/**
 * Tells whether a pad can take part in an editor link.
 *
 * @behavior Reads the pad only.
 * @param p pad, or null
 * @return 1 when non-null, in use and with an external reference other than -1, else 0
 */
int padvalid(Pad *p) {
    int ok = 0;
    if (p && (p->flags & 1) && p->extref != -1) {
        ok = 1;
    }
    return ok;
}

/**
 * Adds an editor link when two distinct valid pads are not yet linked.
 *
 * @behavior Takes a link slot, sets flags from linkmode (1 one-way, 2 adds flag 4) and counts it
 *   as internal or between halls. The cost is not set.
 * @param p1 first pad, used for the validity tests
 * @param p2 second pad, used for the validity tests
 * @note The link stores lastpadnum and curpadnum, so callers MUST pass those pads.
 */
void createlink(Pad *p1, Pad *p2) {
    Link *l;
    if (padvalid(p1) && padvalid(p2) && p1 != p2 && !findlink(p1, p2)) {
        l = newlink();
        l->flags = 1;
        if (linkmode == 1) {
            l->flags = 3;
        }
        if (linkmode == 2) {
            l->flags |= 4;
        }
        l->from = lastpadnum;
        l->to = curpadnum;
        if (levelpads[lastpadnum].hall == levelpads[curpadnum].hall) {
            numactiveintlinks++;
        } else {
            numactivehalllinks++;
        }
    }
}
/**
 * Counts the pads in use in a hall.
 *
 * @behavior Scans all pads.
 * @param hall hall number
 * @return the number of pads of that hall with the in-use flag
 */
int counthallpads(int hall) {
    int i;
    int count = 0;
    for (i = 0; i < numpads; i++) {
        if (levelpads[i].hall == hall) {
            count += levelpads[i].flags & 1;
        }
    }
    return count;
}



int sprintf(char *s, const char *fmt, ...);
/**
 * Formats flag bits as a string of ones and zeroes.
 *
 * @behavior Writes bit n-1 first and bit 0 last.
 * @param flags flag word
 * @param n number of low bits to write
 * @param buf receives the text; MUST hold n+1 bytes
 * @return buf
 * @note With `n` of 0 or less nothing is written, not even a terminator.
 */
char *padFlagsToString(int flags, int n, char *buf) {
    char *p = buf;
    int i;
    for (i = n - 1; i >= 0; i--) {
        if ((flags >> i) & 1) {
            sprintf(p, padFlagOneFmt);
        } else {
            sprintf(p, padFlagZeroFmt);
        }
        p++;
    }
    return buf;
}

/**
 * Toggles flag bits of a pad.
 *
 * @behavior Clears the whole mask when any of its bits is set, else sets all of them.
 * @param p pad to change
 * @param flag bit mask
 */
void padTogglePadFlag(Pad *p, int flag) {
    if (p->flags & flag) {
        p->flags &= ~flag;
    } else {
        p->flags |= flag;
    }
}



void textPrint(int *x, int *y, char *s, int col);
/**
 * Draws a text panel describing a pad.
 *
 * @behavior Prints external reference, position, heading and the low 8 flag bits near the top of
 *   the window.
 * @param p pad to describe
 */
void padInfoGfx(Pad *p) {
    char buf[1008];
    char flags[112];
    int x = window.x0 + 360;
    int y = window.y0 + 60;
    padFlagsToString(p->flags, 8, flags);
    sprintf(buf, padInfoFmt, p->extref, p->pos[0], p->pos[1], p->pos[2], p->heading, flags);
    textPrint(&x, &y, buf, 0x7f7f7f7f);
}

/**
 * Empty retail stub of the pad display.
 *
 * @behavior Does nothing and has no side effects.
 */
void padDisplayPads(void) {
}

/**
 * Empty retail stub of pad editor drawing.
 *
 * @behavior Does nothing and has no side effects.
 */
void padGfx(void) {
}

/**
 * Converts a pad's external reference to its table index.
 *
 * @behavior Scans the loaded pads, including unused ones, and takes the first match.
 * @param extref external reference
 * @return the pad index, or -1 when none matches
 */
int padNumFromExtref(int extref) {
    int i;
    for (i = 0; i < numpads; i++) {
        if (levelpads[i].extref == extref) {
            return i;
        }
    }
    return -1;
}

/**
 * Re-enables a link.
 *
 * @behavior Sets the enabled flag only; link totals and hall tables are not updated.
 * @param idx link index; not range checked
 */
void linkEnable(int idx) {
    levellinks[idx].flags |= 1;
}

/**
 * Closes a link so routing and neighbour searches skip it.
 *
 * @behavior Clears the enabled flag only; link totals and hall tables are not updated.
 * @param idx link index; not range checked
 */
void linkDisable(int idx) {
    levellinks[idx].flags &= 0xfffffffe;
}



/**
 * Finds the nearest matching pad of another hall that touches a position.
 *
 * @behavior Considers pads outside `hall` with any of the flags, closer than 3.5 units.
 * @param pos position to search from
 * @param flags mask of which at least one bit must be set
 * @param hall hall to exclude
 * @return the pad index, or -1 when none is close enough
 */
int findTwinPlugPad(float *pos, int flags, int hall) {
    int best = -1;
    float bestd = padTwinMaxDist;
    int i;
    for (i = 0; i < numpads; i++) {
        if ((levelpads[i].flags & flags) && levelpads[i].hall != hall) {
            float dx = levelpads[i].pos[0] - pos[0];
            float dy = levelpads[i].pos[1] - pos[1];
            float dz = levelpads[i].pos[2] - pos[2];
            float d = sqrtf(dx * dx + dy * dy + dz * dz);
            if (d < bestd && d < 3.5f) {
                bestd = d;
                best = i;
            }
        }
    }
    return best;
}
/**
 * Joins the plug pads of adjoining tiles in a tile-built level.
 *
 * @behavior For each open plug pad (flags 0x1e0 without 0x200), finds a pad of another hall with
 *   the opposite direction flag, adds an enabled two-way link and marks both pads connected with
 *   0x200.
 * @hazard The link capacity is not checked.
 */
void padLinkTileSetPads(void) {
    int i;
    for (i = 0; i < numpads; i++) {
        Pad *p = (Pad *)(i * sizeof(Pad) + (unsigned int)levelpads);
        if ((p->flags & 0x1e0) && !(p->flags & 0x200)) {
            int flags = ((p->flags & 0x180u) >> 2) | ((p->flags & 0x60) << 2);
            int twin = findTwinPlugPad(p->pos, flags, p->hall);
            if (twin != -1 && levelpads[twin].hall != levelpads[i].hall) {
                Link *l = &levellinks[numlinks++];
                l->flags = 1;
                l->from = i;
                l->to = twin;
                l->cost = 0.0f;
                {
                    int twinflags = levelpads[twin].flags;
                    l->fileCost = 0.0f;
                    levelpads[twin].flags = twinflags | 0x200;
                }
                levelpads[i].flags |= 0x200;
                numactivehalllinks++;
            }
        }
    }
}









/**
 * A link record as stored in a map tile.
 * @behavior padAddTilePads reads these after the tile pad records.
 */
typedef struct {
    /** flags: link flag bits. from: external reference of the start pad. to: external reference of the end pad. */
    int flags, from, to;
    /** Link cost. */
    float cost;
    /** Not read. */
    int spare;
} TileLink;

void matrixVecMul(float *, float *);

/**
 * Appends one map tile's pads and links to the level graph.
 *
 * @behavior Places each pad by the tile matrix and rotation, renumbers it, marks unsealed plugs
 *   with a direction flag, resolves links by the tile's references and grows the pad, link and
 *   hall totals.
 * @param data tile pad block: word 1 pad count, word 2 link count, then pads and links
 * @param matrix placement transform of the tile
 * @param tile placement record giving tile id, rotation (0 to 3 quarter turns) and seal mask
 * @hazard Table capacity is not checked, and a link reference missing from the tile leaves index
 *   -1.
 */
void padAddTilePads(int *data, float *matrix, PadTile *tile) {
    int i, j, padCount = data[1], linkCount = data[2];
    Pad *pads = (Pad *)(data + 3);
    TileLink *links = (TileLink *)(pads + padCount);
    int halls = 1;
    for (i = 0; i < padCount; i++)
        if (pads[i].hall + 1 > halls) halls = pads[i].hall + 1;
    for (i = 0; i < padCount; i++) {
        int k = numpads + i;
        Plug *plug;
        levelpads[k].extref = k + 1001;
        levelpads[k].flags = pads[i].flags;
        levelpads[k].hall = numhalls + pads[i].hall;
        levelpads[k].pos[0] = pads[i].pos[0];
        levelpads[k].pos[1] = pads[i].pos[1];
        levelpads[k].pos[2] = pads[i].pos[2];
        levelpads[k].heading = pads[i].heading;
        if (tile->rot == 1) levelpads[k].heading -= 90.0f;
        else if (tile->rot == 2) levelpads[k].heading -= 180.0f;
        else if (tile->rot == 3) levelpads[k].heading -= 270.0f;
        if (levelpads[k].heading < 0.0f) levelpads[k].heading += 360.0f;
        matrixVecMul(matrix, levelpads[k].pos);
        if (levelpads[k].flags & 1) numactivepads++;
        plug = tileplugpads[tile->id];
        while (plug->extref > 0 && plug->extref != pads[i].extref) plug++;
        if (plug->extref > 0 && !(plug->mask & tile->seal)) {
            if (levelpads[k].heading == 0.0f) levelpads[k].flags |= 128;
            else if (levelpads[k].heading == 90.0f) levelpads[k].flags |= 64;
            else if (levelpads[k].heading == 180.0f) levelpads[k].flags |= 32;
            else if (levelpads[k].heading == 270.0f) levelpads[k].flags |= 256;
        }
    }
    for (i = 0; i < linkCount; i++) {
        int k = numlinks + i;
        levellinks[k].flags = links[i].flags;
        levellinks[k].fileCost = links[i].cost;
        levellinks[k].to = levellinks[k].from = -1;
        for (j = 0; j < padCount; j++) {
            if (pads[j].extref == links[i].from) levellinks[k].from = numpads + j;
            else if (pads[j].extref == links[i].to) levellinks[k].to = numpads + j;
        }
        {
            register int stride = sizeof(Link);
            register int offset = k * stride;
            register Link *edge = (Link *)((u32)levellinks + offset);
            
            {
                register int from = edge->from;
                if (edge->flags & 1) {
                    int to = edge->to;
                    register int size = sizeof(Pad);
                    register Pad *points = levelpads;
                    register int offA = from * size;
                    int offB = to * size;
                    Pad *a = (Pad *)(offA + (u32)points);
                    Pad *b = (Pad *)(offB + (u32)points);
                    register int hall = a->hall;
                    register int other = b->hall;
                    if (hall == other)
                        numactiveintlinks++;
                    else numactivehalllinks++;
                }
            }
        }
    }
    numpads += padCount;
    numlinks += linkCount;
    numhalls += halls;
}


PadPreload *preloadGetFile(char *name);
void *fileLoad(char *name, int mode, int *size);

/**
 * Reads a pad file into the pad and link tables.
 *
 * @behavior Uses the preloaded file or loads it, copies every pad, keeps only links whose two
 *   references resolve and recounts the pads and enabled links.
 * @param name path of the pad file
 * @note Room numbers and link costs are not filled from the file; costs are set to 0.
 * @hazard Counts from the file are copied without capacity checks.
 */
void padLoad(char *name) {
    int size;
    int i, count, skipped;
    int *data;
    Pad *pads;
    Link *links;
    PadPreload *file;
    numpads = 0;
    numlinks = 0;
    numactivepads = 0;
    numactiveintlinks = 0;
    numactivehalllinks = 0;
    file = preloadGetFile(name);
    if (file) {
        size = file->loaded.size;
        data = file->arg;
    } else {
        data = fileLoad(name, 1, &size);
    }
    if (size > 0) {
        skipped = 0;
        numpads = data[1];
        numlinks = data[2];
        pads = (Pad *)(data + 3);
        links = (Link *)(pads + numpads);
        for (i = 0; i < numpads; i++) {
            levelpads[i].extref = pads[i].extref;
            levelpads[i].pos[0] = pads[i].pos[0];
            levelpads[i].pos[1] = pads[i].pos[1];
            levelpads[i].pos[2] = pads[i].pos[2];
            levelpads[i].hall = pads[i].hall;
            levelpads[i].flags = pads[i].flags;
            levelpads[i].heading = pads[i].heading;
            if (levelpads[i].flags & 1) numactivepads++;
        }
        count = numlinks;
        for (i = 0; i < count; i++) {
            if (padNumFromExtref(links[i].from) != -1 && padNumFromExtref(links[i].to) != -1) {
                int k = i - skipped;
                levellinks[k].flags = links[i].flags;
                levellinks[k].from = padNumFromExtref(links[i].from);
                levellinks[k].to = padNumFromExtref(links[i].to);
                levellinks[k].fileCost = 0.0f;
                if (levellinks[k].flags & 1) {
                    if (levelpads[levellinks[k].from].hall == levelpads[levellinks[k].to].hall)
                        numactiveintlinks++;
                    else
                        numactivehalllinks++;
                }
            } else {
                skipped++;
                numlinks--;
            }
        }
    }
}
int moveFindRoom(float *pos, float height, float rad);

/**
 * Assigns each pad its room and drops it onto the floor.
 *
 * @behavior For every pad in use, stores the room found at its position and replaces its height
 *   with the floor height plus 0.01.
 */
void padSetRoomNums(void) {
    int i;
    for (i = 0; i < numpads; i++) {
        if (levelpads[i].flags & 1) {
            int room = moveFindRoom(levelpads[i].pos, 1.25f, 0.0f);
            float moved = lastfloorheight - levelpads[i].pos[1];
            levelpads[i].room = room;
            /* Fakematch: nobody reads room after this test. It leaves no code and only steers the register choice. An empty
               test that the pad moved less than 1 either way gives the same bytes, so a removed check may have stood here. */
            if (moved > 1.0f)
                room = -1;
            levelpads[i].pos[1] = lastfloorheight + 0.01f;
        }
    }
}

/* The release build discards the diagnostic counts but retains both scans. */
/**
 * Scans the pad links, as the remains of a debug consistency check.
 *
 * @behavior Counts links into a local that is discarded, so there are no side effects. Returns at
 *   once when there are exactly 4 pads.
 */
void padCheckLinks(void) {
    int i, j, k, count = 0;
    if (numpads == 4) return;
    for (i = 0; i < numpads; i++) {
        if (levelpads[i].flags & 1) {
            for (j = 0; j < numlinks; j++) {
                if ((levellinks[j].flags & 1) && levellinks[j].from == i) count++;
            }
        }
    }
    for (k = 0; k < numlinks; k++) {
        if (levellinks[k].flags & 1) count++;
    }
}


void *malloc(unsigned int size);
void free(void *p);
unsigned int strlen(const char *s);
int fileSize(const char *name);
void fileCopy(const char *src, const char *dst);
void fileSave(const char *name, void *buf, int len);

/**
 * Writes the edited pad graph as a text file on the development host.
 *
 * @behavior Formats the pads in use and enabled links into a heap buffer, clears flag 0x10000 on
 *   every pad, backs up an existing output file and saves the new one.
 * @note numactivepads is corrected if it disagrees with the pad flags.
 * @hazard The 1000000 byte allocation is not checked and writes are unbounded.
 */
void padSave(void) {
    char *name = padFileOutName();
    char backup[1008];
    int n = numactiveintlinks + numactivehalllinks;
    char *buf = malloc(1000000);
    char *out = buf;
    int i, j, count = 0;
    for (j = 0; j < numpads; j++)
        count += levelpads[j].flags & 1;
    if (numactivepads != count) numactivepads = count;
    count = 0;
    for (j = 0; j < numlinks; j++)
        count += levellinks[j].flags & 1;
    if (n != count) n = count;
    sprintf(out, padHeader);
    out += strlen(out);
    sprintf(out, padCounts, numactivepads, n);
    out += strlen(out);
    sprintf(out, padList);
    out += strlen(out);
    for (i = 0; i < numpads; i++) {
        Pad *p = (Pad *)(i * sizeof(Pad) + (unsigned int)levelpads);
        p->flags &= ~0x10000;
        if ((p->flags & 1) && p->extref != -1) {
            sprintf(out, padRecord, pad_rev, p->extref, p->flags, p->hall,
                    levelpads[i].pos[0], levelpads[i].pos[1], levelpads[i].pos[2], levelpads[i].heading);
            out += strlen(out);
        }
    }
    sprintf(out, linkList);
    out += strlen(out);
    for (i = 0; i < numlinks; i++) {
        Link *l = (Link *)(i * sizeof(Link) + (unsigned int)levellinks);
        if (l->flags & 1) {
            sprintf(out, linkRecord, pad_rev, l->flags,
                    levelpads[l->from].extref, levelpads[l->to].extref, l->fileCost);
            out += strlen(out);
        }
    }
    sprintf(backup, padBackupFmt, name);
    if (fileSize(name) > 0) {
        fileCopy(name, backup);
        fileSave(name, buf, out - buf);
    } else {
        fileSave(name, buf, out - buf);
    }
    free(buf);
}

int joyBut(int pad);
int joyNewBut(int pad);
/**
 * Nudges a position with pad 0 in the editor.
 *
 * @behavior Acts on a new press, or continuously while button 8 is held: directions move x and z
 *   by 0.01; with button 0x400 held, up and down move y instead of x.
 * @param v position to adjust
 */
void editTranslate(float *v) {
    int fast = joyBut(0) & 0x400;
    int go = 0;
    if (joyNewBut(0) || (joyBut(0) & 8)) {
        go = 1;
    }
    if (go && (joyBut(0) & 0x1000) && !fast) {
        v[0] -= 0.01f;
    }
    if (go && (joyBut(0) & 0x4000) && !fast) {
        v[0] += 0.01f;
    }
    if (go && (joyBut(0) & 0x2000)) {
        v[2] += 0.01f;
    }
    if (go && (joyBut(0) & 0x8000)) {
        v[2] -= 0.01f;
    }
    if (go && (joyBut(0) & 0x1000) && fast) {
        v[1] += 0.01f;
    }
    if (go && (joyBut(0) & 0x4000) && fast) {
        v[1] -= 0.01f;
    }
}

int joyNewBut(int pad);
int joyBut(int pad);
/**
 * Turns a heading with pad 0 in the editor.
 *
 * @behavior On a new press, or while button 8 is held, right adds 1 degree and left subtracts 1,
 *   then wraps once into 0 to 360.
 * @param rot heading in degrees
 */
void editRotate(float *rot) {
    int active = 0;
    float step = 1.0f;
    if (joyNewBut(0) || (joyBut(0) & 8)) {
        active = 1;
    }
    if (active) {
        if (joyBut(0) & 0x2000) {
            *rot += step;
        }
        if (joyBut(0) & 0x8000) {
            *rot -= step;
        }
    }
    if (*rot < 0.0f) {
        *rot += 360.0f;
    }
    if (*rot >= 360.0f) {
        *rot -= 360.0f;
    }
}

/**
 * Empties the between-hall route search.
 *
 * @behavior Chains all 1000 nodes into the free list and clears the open and closed lists.
 */
void hrInitroutes(void) {
    int i;
    for (i = 0; i < 999; i++) {
        hr_routes[i].next = i + 1;
    }
    hr_routes[999].next = -1;
    hr_openlist = -1;
    hr_closedlist = -1;
    hr_freelist = 0;
}

/**
 * Queues a between-hall search node in order of estimated total cost.
 *
 * @behavior Takes a free node, inserts it into the open list after nodes of equal or lower cost
 *   and stores the fields.
 * @param parent node it was reached from, or -1 for the start
 * @param pad pad reached by this node
 * @param dest link index used to reach that pad
 * @param g cost from the start
 * @param f estimated total cost
 * @hazard Running out of the 1000 nodes is not detected.
 */
void hrAddroute(int parent, int pad, int dest, float g, float f) {
    int index = hr_freelist;
    Route *route = &hr_routes[index];
    int cur = hr_openlist;
    Route *next;
    hr_freelist = route->next;
    if (cur < 0) {
        route->next = -1;
        hr_openlist = index;
    } else if (f < (next = &hr_routes[cur])->f) {
        hr_openlist = index;
        route->next = cur;
    } else {
        int done = 0;
        do {
            Route *prev = next;
            cur = prev->next;
            if (cur < 0) {
                prev->next = index;
                route->next = cur;
                done = 1;
            } else if (f < (next = &hr_routes[cur])->f) {
                prev->next = index;
                route->next = cur;
                done = 1;
            }
        } while (!done);
    }
    route->parent = parent;
    route->navPad = pad;
    route->dest = dest;
    route->g = g;
    route->f = f;
}

/**
 * Finds the between-hall node that uses a given link.
 *
 * @behavior Walks one node list.
 * @param head pointer to the open or closed list head
 * @param dest link index
 * @return the node index, or -1 when absent
 */
int hrFindroute(int *head, int dest) {
    int r = *head;
    while (r >= 0) {
        if (hr_routes[r].dest == dest) {
            return r;
        }
        r = hr_routes[r].next;
    }
    return -1;
}

/**
 * Checks a node list for one that has reached a hall.
 *
 * @behavior Walks the list in order and stops at the first node whose pad is in the hall.
 * @param head pointer to the list head
 * @param hall hall number
 * @return that node's link index, or -1 when none has reached the hall
 */
int hrFindroutetohall(int *head, int hall) {
    int r = *head;
    while (r >= 0) {
        if (levelpads[hr_routes[r].navPad].hall == hall) {
            return hr_routes[r].dest;
        }
        r = hr_routes[r].next;
    }
    return -1;
}

/**
 * Removes a between-hall node from a list and frees it.
 *
 * @behavior Unlinks the node and pushes it on the free list.
 * @param head pointer to the head of the list holding the node
 * @param r node index; MUST be in that list
 */
void hrDeleteroute(int *head, int r) {
    if (*head == r) {
        *head = hr_routes[r].next;
    } else {
        int cur = *head;
        int found = 0;
        while (cur >= 0 && !found) {
            int nxt = hr_routes[cur].next;
            if (nxt == r) {
                hr_routes[cur].next = hr_routes[r].next;
                found = 1;
            } else {
                cur = nxt;
            }
        }
    }
    hr_routes[r].next = hr_freelist;
    hr_freelist = r;
}
/**
 * Estimates between-hall travel cost by straight line distance.
 *
 * @behavior Reads the two pad positions.
 * @param from pad index
 * @param to pad index
 * @return the distance in world units
 */
float hrCalcestcost(int from, int to) {
    Pad *a = &levelpads[from];
    Pad *b = &levelpads[to];
    float dx = b->pos[0] - a->pos[0];
    float dy = b->pos[1] - a->pos[1];
    float dz = b->pos[2] - a->pos[2];
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

/**
 * Measures the length of a link for the between-hall search.
 *
 * @behavior Uses the distance between the link's end pads, not its stored cost.
 * @param link link record, passed as its words
 * @return the distance in world units
 */
float hrCalclinkcost(int *link) {
    return hrCalcestcost(link[1], link[2]);
}

/**
 * Expands one between-hall search node over its hall's exit links.
 *
 * @behavior Queues or improves a node for each usable link leaving the hall of `pad`, honouring
 *   one-way links, then looks for an open node in the destination hall.
 * @param parent node being expanded, or -1 at the start
 * @param pad pad reached by that node
 * @param cost cost accumulated to that pad
 * @return the link index that reaches hr_desthallnum, or -1 when not reached yet
 */
int hrAddnewroutes(int parent, int pad, float cost) {
    Pad *p = levelpads + pad;
    int hall = p->hall;
    Hall *h = halls[hall];
    int count = h->external;
    int *ids = h->indices + h->pads;
    int i;
    for (i = 0; i < count; i++) {
        int id = ids[i];
        Link *l = &levellinks[id];
        int from, dest, r;
        float g, f;
        if (!(l->flags & 1)) continue;
        if (levelpads[l->from].hall == hall) {
            from = l->from;
            dest = l->to;
        } else if (!(l->flags & 2)) {
            from = l->to;
            dest = l->from;
        } else
            continue;
        g = cost + hrCalcestcost(pad, from) + hrCalclinkcost((int *)l);
        f = g + hrCalcestcost(dest, hr_destpadnum);
        r = hrFindroute(&hr_openlist, id);
        {
            int open = r >= 0;
            if (!open)
                r = hrFindroute(&hr_closedlist, id);
            if (open) {
                if (f < hr_routes[r].f) {
                    hrDeleteroute(&hr_openlist, r);
                    hrAddroute(parent, dest, id, g, f);
                }
            } else if (r >= 0) {
                if (f < hr_routes[r].f && hr_routes[r].navPad == dest) {
                    hrDeleteroute(&hr_closedlist, r);
                    hrAddroute(parent, dest, id, g, f);
                }
            } else {
                hrAddroute(parent, dest, id, g, f);
            }
        }
    }
    return hrFindroutetohall(&hr_openlist, hr_desthallnum);
}

/**
 * Takes the head node off a between-hall search list.
 *
 * @behavior Moves the list head to the node's successor. The node is not freed.
 * @param head pointer to the list head
 * @param r node index; MUST be the head of that list
 */
static __inline__ void hrPoproute(int *head, int r) {
    *head = hr_routes[r].next;
}

/**
 * Puts a node at the front of a between-hall search list.
 *
 * @behavior Links the node to the old head and makes it the head. Cost order is not kept.
 * @param head pointer to the list head
 * @param r node index; MUST NOT be on a list
 */
static __inline__ void hrPushroute(int *head, int r) {
    hr_routes[r].next = *head;
    *head = r;
}

/**
 * Finds a chain of between-hall links towards a destination pad's hall.
 *
 * @behavior A* search over the links that join halls. Writes link indexes from the destination end
 *   back to the start and records the cost in lasthallroutecost.
 * @param from start pad index
 * @param to destination pad index; SHOULD lie in another hall than `from`
 * @param out receives link indexes, last hop first
 * @param max output capacity; SHOULD be positive
 * @return the number of links written, 0 when the open list runs out
 * @note lasthallroutecost excludes the final link; for a one-link route it reads the link cost
 *   field, which padLoad does not fill.
 */
int hallrouteCalc(int from, int to, int *out, int max) {
    int index = -1;
    Route *route = 0;
    int count = 0;
    int link;
    hrInitroutes();
    hr_destpadnum = to;
    hr_desthallnum = levelpads[to].hall;
    link = hrAddnewroutes(-1, from, 0.0f);
    if (hr_openlist < 0) return 0;
    while (link < 0) {
        index = hr_openlist;
        route = &hr_routes[index];
        hrPoproute(&hr_openlist, index);
        hrPushroute(&hr_closedlist, index);
        link = hrAddnewroutes(index, route->navPad, route->g);
        if (hr_openlist < 0) return 0;
    }
    if (max > 0) {
        out[count++] = link;
        max--;
    }
    while (index >= 0 && max > 0) {
        out[count++] = hr_routes[index].dest;
        index = hr_routes[index].parent;
        max--;
    }
    lasthallroutecost = route ? route->g : levellinks[out[0]].cost;
    return count;
}

/**
 * Empties the in-hall route search.
 *
 * @behavior Chains all 1000 nodes into the free list and clears the open and closed lists.
 */
void rInitroutes(void) {
    int i;
    for (i = 0; i < 999; i++) {
        r_routes[i].next = i + 1;
    }
    r_routes[999].next = -1;
    r_openlist = -1;
    r_closedlist = -1;
    r_freelist = 0;
}

/**
 * Queues an in-hall search node in order of estimated total cost.
 *
 * @behavior Takes a free node, inserts it into the open list after nodes of equal or lower cost
 *   and stores the fields.
 * @param parent node it was reached from, or -1 for the start
 * @param pad pad reached by this node
 * @param dest link index used to reach that pad
 * @param g cost from the start
 * @param f estimated total cost
 * @hazard Running out of the 1000 nodes is not detected.
 */
void rAddroute(int parent, int pad, int dest, float g, float f) {
    int index = r_freelist;
    Route *route = &r_routes[index];
    int cur = r_openlist;
    Route *next;
    r_freelist = route->next;
    if (cur < 0) {
        route->next = -1;
        r_openlist = index;
    } else if (f < (next = &r_routes[cur])->f) {
        r_openlist = index;
        route->next = cur;
    } else {
        int done = 0;
        do {
            Route *prev = next;
            cur = prev->next;
            if (cur < 0) {
                prev->next = index;
                route->next = cur;
                done = 1;
            } else if (f < (next = &r_routes[cur])->f) {
                prev->next = index;
                route->next = cur;
                done = 1;
            }
        } while (!done);
    }
    route->parent = parent;
    route->navPad = pad;
    route->dest = dest;
    route->g = g;
    route->f = f;
}

/**
 * Finds the in-hall node that uses a given link.
 *
 * @behavior Walks one node list.
 * @param head pointer to the open or closed list head
 * @param dest link index
 * @return the node index, or -1 when absent
 */
int rFindroute(int *head, int dest) {
    int r = *head;
    while (r >= 0) {
        if (r_routes[r].dest == dest) {
            return r;
        }
        r = r_routes[r].next;
    }
    return -1;
}

/**
 * Removes an in-hall node from a list and frees it.
 *
 * @behavior Unlinks the node and pushes it on the free list.
 * @param head pointer to the head of the list holding the node
 * @param r node index; MUST be in that list
 */
void rDeleteroute(int *head, int r) {
    if (*head == r) {
        *head = r_routes[r].next;
    } else {
        int cur = *head;
        int found = 0;
        while (cur >= 0 && !found) {
            int nxt = r_routes[cur].next;
            if (nxt == r) {
                r_routes[cur].next = r_routes[r].next;
                found = 1;
            } else {
                cur = nxt;
            }
        }
    }
    r_routes[r].next = r_freelist;
    r_freelist = r;
}
/**
 * Estimates in-hall travel cost by straight line distance.
 *
 * @behavior Reads the two pad positions.
 * @param from pad index
 * @param to pad index
 * @return the distance in world units
 */
float rCalcestcost(int from, int to) {
    Pad *a = &levelpads[from];
    Pad *b = &levelpads[to];
    float dx = b->pos[0] - a->pos[0];
    float dy = b->pos[1] - a->pos[1];
    float dz = b->pos[2] - a->pos[2];
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

/**
 * Measures the length of a link for the in-hall search.
 *
 * @behavior Uses the distance between the link's end pads, not its stored cost.
 * @param link link record, passed as its words
 * @return the distance in world units
 */
float rCalclinkcost(int *link) {
    return rCalcestcost(link[1], link[2]);
}

/**
 * Expands one in-hall search node over the hall's internal links.
 *
 * @behavior Stops at the first usable link that reaches the destination; otherwise queues or
 *   improves a node for each usable link from `pad`, honouring one-way links.
 * @param parent node being expanded, or -1 at the start
 * @param pad pad reached by that node
 * @param cost cost accumulated to that pad
 * @return the link index that reaches r_destpadnum, or -1 when not reached yet
 */
int rAddnewroutes(int parent, int pad, float cost) {
    Pad *p = levelpads + pad;
    int hall = p->hall;
    Hall *h = halls[hall];
    int count = h->internal;
    int *ids = h->indices + (h->pads + h->external);
    int i;
    for (i = 0; i < count; i++) {
        int id = ids[i];
        Link *l = &levellinks[id];
        int dest, r;
        float g, f;
        if (!(l->flags & 1)) continue;
        if (l->from == pad)
            dest = l->to;
        else if (l->to == pad && !(l->flags & 2))
            dest = l->from;
        else
            continue;
        if (dest == r_destpadnum) return id;
        g = cost + rCalclinkcost((int *)l);
        f = g + rCalcestcost(dest, r_destpadnum);
        r = rFindroute(&r_openlist, id);
        {
            int open = r >= 0;
            if (!open)
                r = rFindroute(&r_closedlist, id);
            if (open) {
                if (f < r_routes[r].f) {
                    rDeleteroute(&r_openlist, r);
                    rAddroute(parent, dest, id, g, f);
                }
            } else if (r >= 0) {
                if (f < r_routes[r].f && r_routes[r].navPad == dest) {
                    rDeleteroute(&r_closedlist, r);
                    rAddroute(parent, dest, id, g, f);
                }
            } else {
                rAddroute(parent, dest, id, g, f);
            }
        }
    }
    return -1;
}

/**
 * Takes the head node off an in-hall search list.
 *
 * @behavior Moves the list head to the node's successor. The node is not freed.
 * @param head pointer to the list head
 * @param r node index; MUST be the head of that list
 */
static __inline__ void rPoproute(int *head, int r) {
    *head = r_routes[r].next;
}

/**
 * Puts a node at the front of an in-hall search list.
 *
 * @behavior Links the node to the old head and makes it the head. Cost order is not kept.
 * @param head pointer to the list head
 * @param r node index; MUST NOT be on a list
 */
static __inline__ void rPushroute(int *head, int r) {
    r_routes[r].next = *head;
    *head = r;
}

/**
 * Finds the chain of links between two pads of the same hall.
 *
 * @behavior A* search over internal links. Writes link indexes from the destination back to the
 *   start and records the cost in lastroutecost.
 * @param from start pad index
 * @param to destination pad index; MUST differ from `from` and be reachable within the hall
 * @param out receives link indexes, last hop first
 * @param max output capacity; SHOULD be positive
 * @return the number of links written
 * @bug An unreachable destination is not detected: the search runs past the empty open list and
 *   indexes with -1.
 * @note lastroutecost excludes the final link; for a one-link route it reads the link cost field,
 *   which padLoad does not fill.
 */
int routeCalc(int from, int to, int *out, int max) {
    int index = -1;
    Route *route = 0;
    int count = 0;
    int link;
    rInitroutes();
    r_destpadnum = to;
    link = rAddnewroutes(-1, from, 0.0f);
    while (link < 0) {
        index = r_openlist;
        route = &r_routes[index];
        rPoproute(&r_openlist, index);
        rPushroute(&r_closedlist, index);
        link = rAddnewroutes(index, route->navPad, route->g);
    }
    if (max > 0) {
        out[count++] = link;
        max--;
    }
    while (index >= 0 && max > 0) {
        out[count++] = r_routes[index].dest;
        index = r_routes[index].parent;
        max--;
    }
    lastroutecost = route ? route->g : levellinks[out[0]].cost;
    return count;
}


/**
 * Finds the pad nearest a position, optionally skipping close ones.
 *
 * @behavior Scans every pad, including unused ones.
 * @param pos position to search from
 * @param mindist minimum distance; 0 or less accepts any
 * @return the pad index, or -1 when none qualifies
 * @note A positive `mindist` is squared and raised by 0.01 before comparing.
 */
int closestpad(float *pos, float mindist) {
    float best = padClosestMaxDist;
    int besti = -1;
    int i;
    float min2;
    if (mindist <= 0.0f) {
        min2 = 0.0f;
    } else {
        min2 = mindist * mindist + 0.01f;
    }
    for (i = 0; i < numpads; i++) {
        float dx = levelpads[i].pos[0] - pos[0];
        float dy = levelpads[i].pos[1] - pos[1];
        float dz = levelpads[i].pos[2] - pos[2];
        float d = dx * dx + dy * dy + dz * dz;
        if (d < best && min2 <= d) {
            best = d;
            besti = i;
        }
    }
    return besti;
}


/**
 * Picks the pad of a list nearest a position.
 *
 * @behavior Measures each listed pad.
 * @param pos position to search from
 * @param n number of entries
 * @param list pad indexes
 * @return the nearest pad index, or 0 when the list is empty
 */
int closestpadinlist(float *pos, int n, int *list) {
    float best = padListMaxDist;
    int besti = 0;
    int i;
    for (i = 0; i < n; i++) {
        int p = list[i];
        float dx = levelpads[p].pos[0] - pos[0];
        float dy = levelpads[p].pos[1] - pos[1];
        float dz = levelpads[p].pos[2] - pos[2];
        float d = sqrtf(dx * dx + dy * dy + dz * dz);
        if (d < best) {
            best = d;
            besti = p;
        }
    }
    return besti;
}
/* Format strings of the pad listing, defined last to follow the constants the functions emit. */
#define PAD_TEXT __attribute__((section(".rodata"), aligned(8)))
char padInfoFmt[] PAD_TEXT = "pad: extref %d\npos=(%.2f,%.2f,%.2f)\nroty=%.2f\nflags=%s\n";
char padHeader[] PAD_TEXT = ".include \"vumacros.h\"\n.include \"pad/data/padmacros.h\"\n";
char padCounts[] PAD_TEXT = ";numpads numlinks\n;\n.int %d, %d\n\n";
char padList[] PAD_TEXT = "\n;==========\n; Pads\n;\n\n";
char padRecord[] PAD_TEXT = "pad%d %d, %d, %d, %f, %f, %f, %f\n";
char linkList[] PAD_TEXT = "\n;==========\n; Links\n;\n\n";
char linkRecord[] PAD_TEXT = "link%d %d, %d, %d, %f\n";
