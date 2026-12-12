/* TimeSplitters (USA) v2.00, pad/pad.c. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int extref;
    int flags;
    short hall;
    u8 padA[2];
    float pos[3];
    float unk18;
} Pad;

typedef struct {
    int flags;
    int from;
    int to;
    int padc;
    int pad10;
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
int lastroutecost __attribute__((section(".sdata"))) = 0;
int lasthallroutecost __attribute__((section(".sdata"))) = 0;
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
    ".globl padClosestMaxDist\n"
    ".set padClosestMaxDist, . + 0x1c\n"
    ".globl padListMaxDist\n"
    ".set padListMaxDist, . + 0x20\n"
    ".popsection"
);
__asm__(".include \"asm/data/pad/pad.c.0/sdata.003c_0060.s\"");
int numpads __attribute__((section(".sdata"))) = 0;
int numlinks __attribute__((section(".sdata"))) = 0;
int halls __attribute__((section(".sdata"))) = 0;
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

char *padFileOutName(void) {
    sprintf(padfileoutname, "host0:pad/data/level%d.dsm", lvlevelnum);
    return padfileoutname;
}

void padMake(void) {
}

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

void padRestart(void) {
    int i;
    for (i = 0; i < numpads; i++) {
        levelpads[i].flags &= ~0x10000;
    }
}

__asm__(".include \"asm/fn/padReset.s\"");

void padEnd(void) {
    if (!restart) {
        levelpads = 0;
        levellinks = 0;
    }
}

void padOnePadLabelGfx(void) {
}

void padOnePadLabelExtrefGfx(void) {
}

void padPadExtrefGfx(void) {
}

void padOnePadGfx(void) {
}

void padDrawLineGfx(void) {
}

void padOneLinkGfx(void) {
}

void printpadinfo(Pad *p) {
}

typedef struct {
    u8 pad0[832];
    float pos[3];
    float dir[3];
} PadPlayer;
extern PadPlayer *currentplayer;
float atan2f(float y, float x);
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
/* The words from 0x8 are the six 0.01 constants editTranslate loads and the 0.01 closestpad loads; the compiler emits them after this slice. */
__asm__(".include \"asm/data/pad/pad.c.0/lit4.0004_0008.s\"");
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

int padvalid(Pad *p) {
    int ok = 0;
    if (p && (p->flags & 1) && p->extref != -1) {
        ok = 1;
    }
    return ok;
}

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
void padInfoGfx(Pad *p) {
    char buf[1008];
    char flags[112];
    int x = window.x0 + 360;
    int y = window.y0 + 60;
    padFlagsToString(p->flags, 8, flags);
    sprintf(buf, padInfoFmt, p->extref, p->pos[0], p->pos[1], p->pos[2], p->unk18, flags);
    textPrint(&x, &y, buf, 0x7f7f7f7f);
}

void padDisplayPads(void) {
}

void padGfx(void) {
}

int padNumFromExtref(int extref) {
    int i;
    for (i = 0; i < numpads; i++) {
        if (levelpads[i].extref == extref) {
            return i;
        }
    }
    return -1;
}

void linkEnable(int idx) {
    levellinks[idx].flags |= 1;
}

void linkDisable(int idx) {
    levellinks[idx].flags &= 0xfffffffe;
}


extern float padTwinMaxDist[];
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
__asm__(".include \"asm/fn/padLinkTileSetPads.s\"");
__asm__(".include \"asm/fn/padAddTilePads.s\"");
__asm__(".include \"asm/fn/padLoad.s\"");
__asm__(".include \"asm/fn/padSetRoomNums.s\"");
__asm__(".include \"asm/fn/padCheckLinks.s\"");
__asm__(".include \"asm/fn/padSave.s\"");

int joyBut(int pad);
int joyNewBut(int pad);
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

__asm__(".include \"asm/fn/hr_addroute.s\"");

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
float hr_calcestcost(int from, int to) {
    Pad *a = &levelpads[from];
    Pad *b = &levelpads[to];
    float dx = b->pos[0] - a->pos[0];
    float dy = b->pos[1] - a->pos[1];
    float dz = b->pos[2] - a->pos[2];
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

float hr_calclinkcost(int *link) {
    return hr_calcestcost(link[1], link[2]);
}

__asm__(".include \"asm/fn/hr_addnewroutes.s\"");
__asm__(".include \"asm/fn/hallrouteCalc.s\"");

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

__asm__(".include \"asm/fn/r_addroute.s\"");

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
float r_calcestcost(int from, int to) {
    Pad *a = &levelpads[from];
    Pad *b = &levelpads[to];
    float dx = b->pos[0] - a->pos[0];
    float dy = b->pos[1] - a->pos[1];
    float dz = b->pos[2] - a->pos[2];
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

float r_calclinkcost(int *link) {
    return r_calcestcost(link[1], link[2]);
}

__asm__(".include \"asm/fn/r_addnewroutes.s\"");
__asm__(".include \"asm/fn/routeCalc.s\"");

extern float padClosestMaxDist[];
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
    "\t.popsection\n"
    ".include \"asm/data/pad/pad.c.0/rodata.0068_0180.s\""
);
