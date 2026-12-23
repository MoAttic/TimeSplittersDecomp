/* TimeSplitters (USA) v2.00, pad/pad.c. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int extref;
    int flags;
    short hall;
    short room;
    float pos[3];
    float unk18;
} Pad;

typedef struct {
    int flags;
    int from;
    int to;
    int padc;
    float cost;
} Link;

typedef struct {
    short next;
    short parent;
    short unk4;
    short dest;
    float g;
    float f;
} Route;

typedef struct {
    u8 pad0[72];
    int gametype;
} GameParms;

extern int restart;
extern int lvlevelnum;
extern GameParms curgameparms;

int sprintf(char *s, const char *fmt, ...);
void *memAlloc(int size, int align);
void *memset(void *dst, int val, unsigned int size);
void preloadAddFile(const char *name, int flag);
float hr_calcestcost(int from, int to);
float r_calcestcost(int from, int to);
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
__asm__(
    ".pushsection .sdata,\"aw\",@progbits\n"
    ".globl padFlagOneFmt\n"
    ".set padFlagOneFmt, . + 0x4\n"
    ".globl padFlagZeroFmt\n"
    ".set padFlagZeroFmt, . + 0xc\n"
    ".globl padTwinMaxDist\n"
    ".set padTwinMaxDist, . + 0x10\n"
    ".set padBackupFmt, . + 0x14\n"
    ".globl padClosestMaxDist\n"
    ".set padClosestMaxDist, . + 0x1c\n"
    ".globl padListMaxDist\n"
    ".set padListMaxDist, . + 0x20\n"
    ".popsection"
);
__asm__(".include \"asm/data/pad/pad.c.0/sdata.003c_0060.s\"");
int numpads __attribute__((section(".sdata"))) = 0;
int numlinks __attribute__((section(".sdata"))) = 0;
typedef struct {
    int pads, external, internal;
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
 * Builds the name of the pad file the level loads. Some game types of level 27 use their own file.
 *
 * @return The shared name buffer.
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
 * Builds the name of the pad file the editor saves.
 *
 * @return The shared name buffer.
 */
char *padFileOutName(void) {
    sprintf(padfileoutname, "host0:pad/data/level%d.dsm", lvlevelnum);
    return padfileoutname;
}

/**
 * Creates the pad module. Does nothing.
 */
void padMake(void) {
}

/**
 * Allocates the level pad and link tables and clears the pad table.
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
 * Clears the visited flag of every pad.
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
 * Loads the pads and links of the level and builds the hall tables. Level 100 gets its tile pads
 * set up first.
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
 * Releases the pad and link tables unless the level is only restarting.
 */
void padEnd(void) {
    if (!restart) {
        levelpads = 0;
        levellinks = 0;
    }
}

/**
 * Draws the label of one pad. Does nothing.
 */
void padOnePadLabelGfx(void) {
}

/**
 * Draws the external reference label of one pad. Does nothing.
 */
void padOnePadLabelExtrefGfx(void) {
}

/**
 * Draws the external reference of a pad. Does nothing.
 */
void padPadExtrefGfx(void) {
}

/**
 * Draws one pad. Does nothing.
 */
void padOnePadGfx(void) {
}

/**
 * Draws a line between pads. Does nothing.
 */
void padDrawLineGfx(void) {
}

/**
 * Draws one link. Does nothing.
 */
void padOneLinkGfx(void) {
}

/**
 * Prints the details of a pad. Does nothing.
 *
 * @param p Pad to print.
 */
void printpadinfo(Pad *p) {
}

typedef struct {
    u8 pad0[832];
    float pos[3];
    float dir[3];
} PadPlayer;
extern PadPlayer *currentplayer;
float atan2f(float y, float x);
/**
 * Fills a pad from the position and angle of the current player.
 *
 * @param p Pad to fill.
 */
void generatepad(Pad *p) {
    PadPlayer *pl = currentplayer;
    p->extref = -1;
    p->flags = 1;
    p->hall = curhall;
    p->pos[0] = pl->pos[0];
    p->pos[1] = pl->pos[1];
    p->pos[2] = pl->pos[2];
    if (pl->dir[1] == 1.0f) {
        p->unk18 = 0;
    } else if (pl->dir[1] == -1.0f) {
        p->unk18 = 0;
    } else {
        p->unk18 = atan2f(pl->dir[0], pl->dir[2]) * 180.0f / 3.1415927f;
    }
}
/**
 * Adds a new pad at the current player and links it to the hall.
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
 * Disables a link and updates the hall link counts.
 *
 * @param l Link to delete.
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
 * Disables a pad and every link that uses it.
 *
 * @param p Pad to delete.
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
 * Finds a free link slot, or adds one at the end of the table.
 *
 * @return The link.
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
 * Looks for an active link between two pads.
 *
 * @param p1 First pad.
 * @param p2 Second pad.
 * @return The link, or null when none exists.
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
 * Finds the link between two pads named by external reference.
 *
 * @param extref1 External reference of the first pad.
 * @param extref2 External reference of the second pad.
 * @return The link index, or a negative value when none exists.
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
 * Lists the pads that a pad is linked to.
 *
 * @param pad Pad index.
 * @param out Receives the linked pad indexes.
 * @param max Size of the output list.
 * @return Number of pads written.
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
 * Tells whether a pad is in use and has an external reference.
 *
 * @param p Pad to test.
 * @return Nonzero when valid.
 */
int padvalid(Pad *p) {
    int ok = 0;
    if (p && (p->flags & 1) && p->extref != -1) {
        ok = 1;
    }
    return ok;
}

/**
 * Links two valid pads when they are different and not yet linked.
 *
 * @param p1 First pad.
 * @param p2 Second pad.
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
 * Counts the pads of a hall.
 *
 * @param hall Hall number.
 * @return Number of pads.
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

extern char padFlagOneFmt[];
extern char padFlagZeroFmt[];
int sprintf(char *s, const char *fmt, ...);
/**
 * Writes the pad flag bits as text, highest bit first.
 *
 * @param flags Flag word.
 * @param n Number of bits to write.
 * @param buf Receives the text.
 * @return The buffer.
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
 * Flips a flag bit of a pad.
 *
 * @param p Pad to change.
 * @param flag Flag mask.
 */
void padTogglePadFlag(Pad *p, int flag) {
    if (p->flags & flag) {
        p->flags &= ~flag;
    } else {
        p->flags |= flag;
    }
}


typedef struct { int x0, x1, xc, w, hw, y0; } PiWindow;
extern PiWindow window;
extern char padInfoFmt[];
void textPrint(int *x, int *y, char *s, int col);
/**
 * Draws the info text of a pad on the screen.
 *
 * @param p Pad to describe.
 */
void padInfoGfx(Pad *p) {
    char buf[1008];
    char flags[112];
    int x = window.x0 + 360;
    int y = window.y0 + 60;
    padFlagsToString(p->flags, 8, flags);
    sprintf(buf, padInfoFmt, p->extref, p->pos[0], p->pos[1], p->pos[2], p->unk18, flags);
    textPrint(&x, &y, buf, 0x7f7f7f7f);
}

/**
 * Draws the pads. Does nothing.
 */
void padDisplayPads(void) {
}

/**
 * Draws the pad editor display. Does nothing.
 */
void padGfx(void) {
}

/**
 * Finds the pad that holds an external reference.
 *
 * @param extref External reference.
 * @return The pad index, or a negative value when none matches.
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
 * Turns a link on.
 *
 * @param idx Link index.
 */
void linkEnable(int idx) {
    levellinks[idx].flags |= 1;
}

/**
 * Turns a link off.
 *
 * @param idx Link index.
 */
void linkDisable(int idx) {
    levellinks[idx].flags &= 0xfffffffe;
}


extern float padTwinMaxDist[];
/**
 * Finds the closest pad with matching flags inside a hall. Gives up beyond the twin plug distance
 * limit.
 *
 * @param pos Position to search from.
 * @param flags Flags the pad must hold.
 * @param hall Hall to search.
 * @return The pad index, or -1.
 */
int findTwinPlugPad(float *pos, int flags, int hall) {
    int best = -1;
    float bestd = padTwinMaxDist[0];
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
 * Links the pads of the tile set level to their neighbours.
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
                    l->padc = 0;
                    levelpads[twin].flags = twinflags | 0x200;
                }
                levelpads[i].flags |= 0x200;
                numactivehalllinks++;
            }
        }
    }
}

typedef struct {
    int id;
    float x, y, z;
    int rot;
    u16 seal;
} PadTile;

typedef struct {
    short extref;
    u16 mask;
} Plug;

typedef struct {
    int flags, from, to;
    float cost;
    int spare;
} TileLink;

extern Plug *tileplugpads[];
void matrixVecMul(float *, float *);

/**
 * Adds the pads and links of a tile at its place in the level. Moves each pad by the tile matrix.
 *
 * @param data Pad data of the tile.
 * @param matrix Placement matrix of the tile.
 * @param tile Tile being added.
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
        levelpads[k].unk18 = pads[i].unk18;
        if (tile->rot == 1) levelpads[k].unk18 -= 90.0f;
        else if (tile->rot == 2) levelpads[k].unk18 -= 180.0f;
        else if (tile->rot == 3) levelpads[k].unk18 -= 270.0f;
        if (levelpads[k].unk18 < 0.0f) levelpads[k].unk18 += 360.0f;
        matrixVecMul(matrix, levelpads[k].pos);
        if (levelpads[k].flags & 1) numactivepads++;
        plug = tileplugpads[tile->id];
        while (plug->extref > 0 && plug->extref != pads[i].extref) plug++;
        if (plug->extref > 0 && !(plug->mask & tile->seal)) {
            if (levelpads[k].unk18 == 0.0f) levelpads[k].flags |= 128;
            else if (levelpads[k].unk18 == 90.0f) levelpads[k].flags |= 64;
            else if (levelpads[k].unk18 == 180.0f) levelpads[k].flags |= 32;
            else if (levelpads[k].unk18 == 270.0f) levelpads[k].flags |= 256;
        }
    }
    for (i = 0; i < linkCount; i++) {
        int k = numlinks + i;
        levellinks[k].flags = links[i].flags;
        *(float *)&levellinks[k].padc = links[i].cost;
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

typedef struct {
    int pad[4];
    void *data;
    int size;
} PadPreload;

PadPreload *preloadGetFile(char *name);
void *fileLoad(char *name, int mode, int *size);

/**
 * Reads a pad file and fills the pad and link tables. Skips entries that are not in use.
 *
 * @param name Path of the pad file.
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
        size = file->size;
        data = file->data;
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
            levelpads[i].unk18 = pads[i].unk18;
            if (levelpads[i].flags & 1) numactivepads++;
        }
        count = numlinks;
        for (i = 0; i < count; i++) {
            if (padNumFromExtref(links[i].from) != -1 && padNumFromExtref(links[i].to) != -1) {
                int k = i - skipped;
                levellinks[k].flags = links[i].flags;
                levellinks[k].from = padNumFromExtref(links[i].from);
                levellinks[k].to = padNumFromExtref(links[i].to);
                levellinks[k].padc = 0;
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
extern float lastfloorheight;
int moveFindRoom(float *pos, float height, float rad);

/**
 * Works out the room number of every pad in use.
 */
void padSetRoomNums(void) {
    int i;
    for (i = 0; i < numpads; i++) {
        if (levelpads[i].flags & 1) {
            int room = moveFindRoom(levelpads[i].pos, 1.25f, 0.0f);
            register Pad *p __asm__("$4") = (Pad *)((i * sizeof(Pad)) + (unsigned int)levelpads);
            register float floor __asm__("$f2") = lastfloorheight;
            register float y __asm__("$f0") = floor + 0.01f;
            __asm__("" : "+r"(p));
            p->room = room;
            p->pos[1] = y;
        }
    }
}

/* The release build discards the diagnostic counts but retains both scans. */
/**
 * Checks the links of every pad. Skipped for a level with only 4 pads.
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

extern char padHeader[], padCounts[], padList[], padRecord[], linkList[], linkRecord[], padBackupFmt[];
void *malloc(unsigned int size);
void free(void *p);
unsigned int strlen(const char *s);
int fileSize(const char *name);
void fileCopy(const char *src, const char *dst);
void fileSave(const char *name, void *buf, int len);

/**
 * Writes the pads and links to the editor output file and keeps a backup.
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
                    levelpads[i].pos[0], levelpads[i].pos[1], levelpads[i].pos[2], levelpads[i].unk18);
            out += strlen(out);
        }
    }
    sprintf(out, linkList);
    out += strlen(out);
    for (i = 0; i < numlinks; i++) {
        Link *l = (Link *)(i * sizeof(Link) + (unsigned int)levellinks);
        if (l->flags & 1) {
            sprintf(out, linkRecord, pad_rev, l->flags,
                    levelpads[l->from].extref, levelpads[l->to].extref, *(float *)&l->padc);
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
 * Moves a vector from the pad buttons. A held button moves faster.
 *
 * @param v Vector to change.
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
 * Turns a rotation from the pad buttons.
 *
 * @param rot Rotation to change.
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
 * Chains the hall route nodes into a free list.
 */
void hr_initroutes(void) {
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
 * Adds a hall route node to the open list, sorted by estimated cost.
 *
 * @param parent Parent route node.
 * @param pad Pad of the node.
 * @param dest Destination pad.
 * @param g Cost so far.
 * @param f Estimated total cost.
 */
void hr_addroute(int parent, int pad, int dest, float g, float f) {
    int index = hr_freelist;
    Route *route = &hr_routes[index];
    register int cur __asm__("$7") = hr_openlist;
    Route *next;
    hr_freelist = route->next;
    if (cur < 0) {
        route->next = -1;
        hr_openlist = index;
    } else if (f < (next = &hr_routes[cur])->f) {
        hr_openlist = index;
        route->next = cur;
    } else {
        register int done __asm__("$10") = 0;
        do {
            Route *prev = next;
            cur = prev->next;
            if (cur < 0 || f < (next = &hr_routes[cur])->f) {
                prev->next = index;
                route->next = cur;
                done = 1;
            }
        } while (!done);
    }
    route->parent = parent;
    route->unk4 = pad;
    route->dest = dest;
    route->g = g;
    route->f = f;
}

/**
 * Finds the node that leads to a destination in a route list.
 *
 * @param head Head of the list.
 * @param dest Destination pad.
 * @return The node index, or a negative value when absent.
 */
int hr_findroute(int *head, int dest) {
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
 * Finds the node whose pad lies in a hall.
 *
 * @param head Head of the list.
 * @param hall Hall number.
 * @return The node index, or a negative value when absent.
 */
int hr_findroutetohall(int *head, int hall) {
    int r = *head;
    while (r >= 0) {
        if (levelpads[hr_routes[r].unk4].hall == hall) {
            return hr_routes[r].dest;
        }
        r = hr_routes[r].next;
    }
    return -1;
}

/**
 * Removes a hall route node from a list.
 *
 * @param head Head of the list.
 * @param r Node index.
 */
void hr_deleteroute(int *head, int r) {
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
 * Estimates the cost between two pads as the straight line distance.
 *
 * @param from Start pad.
 * @param to End pad.
 * @return The estimated cost.
 */
float hr_calcestcost(int from, int to) {
    Pad *a = &levelpads[from];
    Pad *b = &levelpads[to];
    float dx = b->pos[0] - a->pos[0];
    float dy = b->pos[1] - a->pos[1];
    float dz = b->pos[2] - a->pos[2];
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

/**
 * Gets the cost of a link as the distance between its pads.
 *
 * @param link Link record.
 * @return The cost.
 */
float hr_calclinkcost(int *link) {
    return hr_calcestcost(link[1], link[2]);
}

/**
 * Opens the hall route nodes for every link of a pad.
 *
 * @param parent Parent route node.
 * @param pad Pad being expanded.
 * @param cost Cost to reach the pad.
 * @return Number of nodes added.
 */
int hr_addnewroutes(int parent, int pad, float cost) {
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
        g = cost + hr_calcestcost(pad, from) + hr_calclinkcost((int *)l);
        f = g + hr_calcestcost(dest, hr_destpadnum);
        r = hr_findroute(&hr_openlist, id);
        {
            int open = r >= 0;
            if (!open)
                r = hr_findroute(&hr_closedlist, id);
            if (open) {
                if (f < hr_routes[r].f) {
                    hr_deleteroute(&hr_openlist, r);
                    hr_addroute(parent, dest, id, g, f);
                }
            } else if (r >= 0) {
                if (f < hr_routes[r].f && hr_routes[r].unk4 == dest) {
                    hr_deleteroute(&hr_closedlist, r);
                    hr_addroute(parent, dest, id, g, f);
                }
            } else {
                hr_addroute(parent, dest, id, g, f);
            }
        }
    }
    return hr_findroutetohall(&hr_openlist, hr_desthallnum);
}

/**
 * Finds a route between two pads by an A star search over the halls.
 *
 * @param from Start pad.
 * @param to End pad.
 * @param out Receives the pads of the route.
 * @param max Size of the output list.
 * @return Number of pads written, or a negative value when no route exists.
 */
int hallrouteCalc(int from, int to, int *out, int max) {
    int index = -1;
    Route *route = 0;
    int count = 0;
    int link;
    hr_initroutes();
    hr_destpadnum = to;
    hr_desthallnum = levelpads[to].hall;
    link = hr_addnewroutes(-1, from, 0.0f);
    if (hr_openlist < 0) return 0;
    while (link < 0) {
        unsigned short closed;
        float g;
        index = hr_openlist;
        route = &hr_routes[index];
        closed = hr_closedlist;
        hr_openlist = route->next;
        hr_closedlist = index;
        __asm__("" : "+r"(route) : "m"(hr_closedlist));
        g = route->g;
        route->next = closed;
        link = hr_addnewroutes(index, route->unk4, g);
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
 * Chains the route nodes into a free list.
 */
void r_initroutes(void) {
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
 * Adds a route node to the open list, sorted by estimated cost.
 *
 * @param parent Parent route node.
 * @param pad Pad of the node.
 * @param dest Destination pad.
 * @param g Cost so far.
 * @param f Estimated total cost.
 */
void r_addroute(int parent, int pad, int dest, float g, float f) {
    int index = r_freelist;
    Route *route = &r_routes[index];
    register int cur __asm__("$7") = r_openlist;
    Route *next;
    r_freelist = route->next;
    if (cur < 0) {
        route->next = -1;
        r_openlist = index;
    } else if (f < (next = &r_routes[cur])->f) {
        r_openlist = index;
        route->next = cur;
    } else {
        register int done __asm__("$10") = 0;
        do {
            Route *prev = next;
            cur = prev->next;
            if (cur < 0 || f < (next = &r_routes[cur])->f) {
                prev->next = index;
                route->next = cur;
                done = 1;
            }
        } while (!done);
    }
    route->parent = parent;
    route->unk4 = pad;
    route->dest = dest;
    route->g = g;
    route->f = f;
}

/**
 * Finds the node that leads to a destination in a route list.
 *
 * @param head Head of the list.
 * @param dest Destination pad.
 * @return The node index, or a negative value when absent.
 */
int r_findroute(int *head, int dest) {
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
 * Removes a route node from a list.
 *
 * @param head Head of the list.
 * @param r Node index.
 */
void r_deleteroute(int *head, int r) {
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
 * Estimates the cost between two pads as the straight line distance.
 *
 * @param from Start pad.
 * @param to End pad.
 * @return The estimated cost.
 */
float r_calcestcost(int from, int to) {
    Pad *a = &levelpads[from];
    Pad *b = &levelpads[to];
    float dx = b->pos[0] - a->pos[0];
    float dy = b->pos[1] - a->pos[1];
    float dz = b->pos[2] - a->pos[2];
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

/**
 * Gets the cost of a link as the distance between its pads.
 *
 * @param link Link record.
 * @return The cost.
 */
float r_calclinkcost(int *link) {
    return r_calcestcost(link[1], link[2]);
}

/**
 * Opens the route nodes for every link of a pad.
 *
 * @param parent Parent route node.
 * @param pad Pad being expanded.
 * @param cost Cost to reach the pad.
 * @return Number of nodes added.
 */
int r_addnewroutes(int parent, int pad, float cost) {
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
        g = cost + r_calclinkcost((int *)l);
        f = g + r_calcestcost(dest, r_destpadnum);
        r = r_findroute(&r_openlist, id);
        {
            int open = r >= 0;
            if (!open)
                r = r_findroute(&r_closedlist, id);
            if (open) {
                if (f < r_routes[r].f) {
                    r_deleteroute(&r_openlist, r);
                    r_addroute(parent, dest, id, g, f);
                }
            } else if (r >= 0) {
                if (f < r_routes[r].f && r_routes[r].unk4 == dest) {
                    r_deleteroute(&r_closedlist, r);
                    r_addroute(parent, dest, id, g, f);
                }
            } else {
                r_addroute(parent, dest, id, g, f);
            }
        }
    }
    return -1;
}

/**
 * Finds a route between two pads by an A star search over the pad links.
 *
 * @param from Start pad.
 * @param to End pad.
 * @param out Receives the pads of the route.
 * @param max Size of the output list.
 * @return Number of pads written, or a negative value when no route exists.
 */
int routeCalc(int from, int to, int *out, int max) {
    int index = -1;
    Route *route = 0;
    int count = 0;
    int link;
    r_initroutes();
    r_destpadnum = to;
    link = r_addnewroutes(-1, from, 0.0f);
    while (link < 0) {
        unsigned short closed;
        float g;
        index = r_openlist;
        route = &r_routes[index];
        closed = r_closedlist;
        r_openlist = route->next;
        r_closedlist = index;
        __asm__("" : "+r"(route) : "m"(r_openlist), "m"(r_closedlist));
        g = route->g;
        route->next = closed;
        link = r_addnewroutes(index, route->unk4, g);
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

extern float padClosestMaxDist[];
/**
 * Finds the pad nearest a position.
 *
 * @param pos Position to search from.
 * @param mindist Distance the pad must be at least.
 * @return The pad index, or -1.
 */
int closestpad(float *pos, float mindist) {
    float best = padClosestMaxDist[0];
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

extern float padListMaxDist[];
/**
 * Finds the pad of a list that is nearest a position.
 *
 * @param pos Position to search from.
 * @param n Number of pads in the list.
 * @param list Pad indexes.
 * @return The pad index.
 */
int closestpadinlist(float *pos, int n, int *list) {
    float best = padListMaxDist[0];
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
__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");
__asm__(
    "\t.pushsection .rodata,\"a\",@progbits\n"
    "\t.align 3\n"
    "\t.globl padInfoFmt\n"
    "padInfoFmt:\n"
    ".set padHeader, . + 56\n"
    ".set padCounts, . + 112\n"
    ".set padList, . + 152\n"
    ".set padRecord, . + 176\n"
    ".set linkList, . + 216\n"
    ".set linkRecord, . + 248\n"
    "\t.popsection\n"
    ".include \"asm/data/pad/pad.c.0/rodata.0068_0180.s\""
);
