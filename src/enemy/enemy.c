/* TimeSplitters (USA) v2.00, enemy/enemy.c. */

typedef struct {
    unsigned char pad0[16];
    int team;
} EnemyDropData;

typedef struct {
    unsigned char pad0[352];
    EnemyDropData *data;
} EnemyDropProp;

typedef struct {
    int unk0;
    int unk4;
} EnemyBase;

extern int numBases;
extern EnemyBase bases[];
extern int numEscorts;
extern void *escort[];
typedef struct {
    unsigned char pad0[16];
    unsigned int flags;
} EnemyProp;

typedef struct {
    unsigned char pad0[44];
    int count;
} EnemyGroup;

typedef struct {
    int idx;
    short type;
    short pad6;
    int unk8;
    unsigned char padc[12];
    int team;
    unsigned char pad1c[484 - 28];
    int unk1e4;
    unsigned char pad1e8[680 - 488];
    int pad;
    int nextpad;
    unsigned char pad2b0[1000];
    int unk698;
    unsigned char pad69c[1000];
    int unka84;
    unsigned char pada88[8];
    unsigned int unka90;
    int unka94;
    int unka98;
    int unka9c;
    int unkaa0;
    int unkaa4;
    unsigned char padaa8[60];
    int unkae4;
    unsigned char padaec[100];
    int unkb4c;
    unsigned char padb50[12];
    int unkb5c;
    unsigned char padb60[108];
    EnemyProp *prop;
    unsigned char padbd0[8];
    EnemyGroup *group;
    unsigned char padbdc[4624 - 3036];
} EnemyChr;

typedef struct {
    unsigned char pad0[384];
    int unk180;
    unsigned char pad184[880 - 388];
    float camptimer;
    unsigned char pad374[24];
    int numrooms;
    int rooms[227];
} EnemyPlayer;

typedef struct {
    unsigned char pad0[10];
    short hall;
    unsigned char padc[16];
} EnemyPad;

typedef struct {
    int unk0;
    int type;
    unsigned char pad8[8];
    unsigned int flags10;
    unsigned char pad14[28];
    float pos[3];
    unsigned char pad3c[352 - 60];
    EnemyChr *chr;
    unsigned char pad164[4516 - 356];
    int *spawnfx;
} Enemy;

extern EnemyChr *chrinfo;
extern EnemyPlayer *players;
extern EnemyPad *levelpads;
extern int numactivechars;
extern int lvnumplayers;
extern int totactivespawnedchars;
extern int curgameparms[];
extern int story_state1;
extern int updateframesi;
void doorOpen(int door);
void doorUnlock(int door);
void bgPortalEnableFromRooms(int r1, int r2);
int padGetLinkNum(int p1, int p2);
void linkEnable(int link);
void soundStart(int sound, int *pos);
void soundDelayStartEx(int sfx, float *pos, int delay, int a3);
void specialfxFreeSpawn(int *p);
void chrClearGuns(EnemyChr *chr);
void enemySetMoveMode(Enemy *e, int mode);
void enemyFromSleepToAwake(Enemy *e);
int closestpad(float *pos, float f);
int findpadslinked2pad(int pad, int *out, int max);
int closestpadinlist(float *pos, int n, int *pads);
int padNumFromExtref(int extref);

extern int numPickupWeapons;
extern int numPickupBags;
extern int numPickupHealth;
extern int numPickupDrops;
/* Type name unconfirmed. Each entry holds a pad number and the prop placed on it (see lvLevelSetup). */
typedef struct {
    int unk0;
    void *unk4;
} EnemySpawn;

extern EnemySpawn weaponspawn[];
extern EnemySpawn bagspawn[];
extern EnemySpawn healthspawn[];
extern EnemySpawn dropspawn[];

void enemyRestart(void);

__asm__(".include \"asm/data/enemy/enemy.c.0/data.s\"");
__asm__(
    ".pushsection .rodata,\"a\",@progbits\n"
    ".globl enemyFwdVec\n"
    ".set enemyFwdVec, . + 0x130\n"
    ".globl enemySideVec\n"
    ".set enemySideVec, . + 0x260\n"
    ".popsection"
);
/* The jump table at 0x360 (0x350 in us-1.1) is the one enemyAILaunchHandler1's switch emits; the compiler places it there. */
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/enemy/enemy.c.0/rodata.0000_0350.s\"");
#else
__asm__(".include \"asm/data/enemy/enemy.c.0/rodata.0000_0360.s\"");
#endif
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/enemy/enemy.c.0/lit4.0000_00ac.s\"");
#else
__asm__(".include \"asm/data/enemy/enemy.c.0/lit4.0000_00bc.s\"");
#endif
__asm__(
    ".pushsection .sdata,\"aw\",@progbits\n"
    ".globl enemyTargetMaxDist\n"
    ".set enemyTargetMaxDist, . + 0xc4\n"
    ".popsection"
);
__asm__(".include \"asm/data/enemy/enemy.c.0/sdata.s\"");
__asm__(".include \"asm/data/enemy/enemy.c.0/sbss.s\"");
__asm__(".include \"asm/data/enemy/enemy.c.0/bss.s\"");

__asm__(".include \"asm/fn/enemyRestart.s\"");
void enemyReset(void) {
    enemyRestart();
}

__asm__(".include \"asm/fn/enemyPreload.s\"");
__asm__(".include \"asm/fn/enemySetup.s\"");
__asm__(".include \"asm/fn/aiTickBefore.s\"");
__asm__(".include \"asm/fn/enemyTick.s\"");
void enemyEnd(void) {
}

void enemyCheckSpawnfx(Enemy *e) {
    int *fx = e->spawnfx;
    if (fx != 0) {
        switch (fx[1]) {
        case 0:
        case 1:
            break;
        case 2:
            specialfxFreeSpawn(fx);
            e->spawnfx = 0;
            break;
        }
    }
}
__asm__(".include \"asm/fn/updatePos.s\"");
__asm__(".include \"asm/fn/rotateChr.s\"");
__asm__(".include \"asm/fn/setAnimation.s\"");
__asm__(".include \"asm/fn/setZombieAnimation.s\"");
__asm__(".include \"asm/fn/setTimeSplitterAnimation.s\"");

typedef struct {
    int from;
    int to;
    int route[250];
    int numroute;
    int hallroute[250];
    int numhall;
} NavRoute;
typedef struct {
    int flags;
    int from;
    int to;
    int a;
    int b;
} NLink;
/* A pad seen with the short at 8, the hall that the route code compares. */
typedef struct { unsigned char p0[8]; short hall; unsigned char pa[18]; } NPad;
#define NPADS ((NPad *)levelpads)
extern NLink *levellinks;
int routeCalc(int from, int to, int *out, int max);
int hallrouteCalc(int from, int to, int *out, int max);
int findNextPad(int *pad) {
    NavRoute *r = (NavRoute *)pad;
    NLink *l;
    NLink *l2;
    int s = r->from;
    int d = r->to;
    if (s == d || d < 0) {
        r->numroute = 0;
        r->numhall = 0;
        return -1;
    }
    if (s == -1) {
        r->numroute = 0;
        r->numhall = 0;
        return -2;
    }
    if (r->numroute == 0) {
        if (r->numhall == 0) {
            if (NPADS[s].hall != NPADS[d].hall) {
                r->numhall = hallrouteCalc(s, d, r->hallroute, 250);
                if (r->numhall == 0) {
                    return -2;
                }
            } else {
                r->numroute = routeCalc(s, d, r->route, 250);
            }
        }
        if (r->numroute == 0) {
            int h, x;
            int hall = NPADS[r->from].hall;
            h = r->hallroute[--r->numhall];
            r->route[0] = h;
            l = (NLink *)(h * 20 + (int)levellinks);
            if (NPADS[l->from].hall != hall) {
                x = l->to;
            } else {
                x = l->from;
            }
            if (r->from == x) {
                r->numroute = 1;
            } else {
                r->numroute = routeCalc(r->from, x, &r->route[1], 99) + 1;
            }
        }
    }
    l2 = (NLink *)(r->route[r->numroute - 1] * 20 + (int)levellinks);
    if (l2->from == r->from) {
        return l2->to;
    }
    return l2->from;
}

extern int framecheck;
extern int updatechr;
void enemyCheckValidPad(int idx);
void updatePlayerPadPos(void) {
    int i;
    int pads[20];
    for (i = 0; i < lvnumplayers; i++) {
        EnemyChr *c = ((Enemy *)players[i].unk180)->chr;
        int n = findpadslinked2pad(c->pad, &pads[1], 19);
        int best;
        pads[0] = c->pad;
        best = closestpadinlist((float *)((char *)&players[i] + 140), n + 1, pads);
        if (best != c->pad) {
            c->pad = best;
        }
    }
    framecheck++;
    if (framecheck >= 7) {
        enemyCheckValidPad(updatechr);
        framecheck = 0;
        updatechr++;
        if (updatechr >= lvnumplayers) {
            updatechr = 0;
        }
    }
}
__asm__(".include \"asm/fn/enemyCheckValidPad.s\"");
void updateNPCPadPos(Enemy *e) {
    EnemyChr *c = e->chr;
    int pads[20];
    int n = findpadslinked2pad(c->pad, &pads[1], 19);
    int best;
    pads[0] = c->pad;
    best = closestpadinlist(e->pos, n + 1, pads);
    if (best != c->pad) {
        c->pad = best;
        c->unk698 = 0;
        c->unka84 = 0;
    }
}

#define AT_F(p, o) (*(float *)((char *)(p) + (o)))
#define AT_I(p, o) (*(int *)((char *)(p) + (o)))
void checkProgress(Enemy *e) {
    EnemyChr *c = e->chr;
    float dx, dy, dz;
    c->unka90 &= ~1;
    if (AT_F(c, 2896) < 0.75f) {
        return;
    }
    dx = e->pos[0] - AT_F(c, 2988);
    dy = e->pos[1] - AT_F(c, 2992);
    dz = e->pos[2] - AT_F(c, 2996);
    if (dx * dx + dy * dy + dz * dz < 0.05f * 0.05f && !(c->unka94 & 8)) {
        if (c->unka9c != 512) {
            AT_I(c, 3000) = 0;
            c->unka90 |= 1;
        } else {
            c->unka90 |= 1;
            AT_I(c, 3000)++;
        }
    }
    AT_F(c, 2896) = 0.0f;
    AT_F(c, 2988) = e->pos[0];
    AT_F(c, 2992) = e->pos[1];
    AT_F(c, 2996) = e->pos[2];
}
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/enemy/enemy.c.0/lit4.00b0_00c8.s\"");
#else
__asm__(".include \"asm/data/enemy/enemy.c.0/lit4.00c0_00d0.s\"");
#endif
__asm__(".include \"asm/fn/enemyGunUpdate.s\"");

#ifdef VERSION_US_1_1
#define MINE_ARM_TIME 2.0f
#else
#define MINE_ARM_TIME 2.65f
#endif
void bulletExplodeRemoteMine(void *m);
void enemyDetonateMines(Enemy *e) {
    char **mines = (char **)((char *)e->chr + 4544);
    int i;
    for (i = 0; i < 20; i++) {
        char *m = mines[i];
        if (m && AT_F(m, 72) > MINE_ARM_TIME && AT_F(m, 48) == 0.0f && AT_F(m, 52) == 0.0f && AT_F(m, 56) == 0.0f) {
            float dx = AT_F(m, 24) - e->pos[0];
            float dy = AT_F(m, 28) - e->pos[1];
            float dz = AT_F(m, 32) - e->pos[2];
            if (dx * dx + dy * dy + dz * dz > 49.0f || AT_F(m, 72) > 6.0f) {
                bulletExplodeRemoteMine(m);
            }
        }
    }
}
#ifndef VERSION_US_1_1
__asm__(".include \"asm/data/enemy/enemy.c.0/lit4.00d4_00dc.s\"");
#endif
__asm__(".include \"asm/fn/trackTarget.s\"");

extern int updatedistindex;
int findNextPad(int *pad);
int enemyChooseDefendPad(Enemy *e);
int enemyCycleThroughTargets(Enemy *e);
void enemyDefend(Enemy *e) {
    EnemyChr *c = e->chr;
    int pad = c->nextpad;
    int p = -1;
    if (pad == -1) {
        c->nextpad = enemyChooseDefendPad(e);
        if (c->nextpad == -1) {
            c->unkaa0 = c->unka9c;
            c->unka9c = 128;
            goto clr;
        }
    }
    if (c->nextpad != pad && updatedistindex == c->idx) {
        c->unk698 = 0;
        c->unka84 = 0;
    }
    c->nextpad = pad;
    p = findNextPad(&c->pad);
    if (p == -2) {
        c->unkaa0 = c->unka9c;
        c->unka9c = 128;
        goto clr;
    }
    if (p == -1 && c->pad == c->nextpad) {
        enemySetMoveMode(e, 8);
        if (c->unkae4) {
            if (AT_I(c, 2772)) {
                c->unkaa0 = c->unka9c;
                c->unka9c = 2;
                goto clr;
            }
            if (c->idx != updatedistindex) {
                return;
            }
        }
        {
            int t = enemyCycleThroughTargets(e);
            if (t) {
                c->unkae4 = t;
            }
        }
        return;
    }
    enemySetMoveMode(e, 1);
    AT_F(c, 2872) = AT_F(c, 2856);
    AT_F(c, 2796) = AT_F(&levelpads[p], 12);
    AT_F(c, 2800) = AT_F(&levelpads[p], 16);
    AT_F(c, 2804) = AT_F(&levelpads[p], 20);
    {
        float dx = e->pos[0] - AT_F(c, 2796);
        float dy = e->pos[1] - AT_F(c, 2800);
        float dz = e->pos[2] - AT_F(c, 2804);
        if (dx * dx + dy * dy + dz * dz < 0.45f * 0.45f) {
            c->pad = p;
            c->unk698--;
        }
    }
    if (AT_F(c, 2892) > 0.3f && (c->unka90 & 1)) {
        c->unkaa0 = c->unka9c;
        c->unka9c = 256;
    clr:
        c->unkb4c = 0;
    }
}
__asm__(".include \"asm/fn/enemyCycleThroughTargets.s\"");

typedef struct { float x, y, z; } EnemyVec;
extern EnemyVec enemyFwdVec;
float sqrtf(float x);
void matrixRotY(float *m, float a);
void matrixVecRotAligned(float *m, EnemyVec *v);
float checkInFrontOfDir(float *a, float *b, float dot);
int enemyOnPad(Enemy *e, int pad);
int enemyChooseDefendPad(Enemy *e) {
    EnemyChr *c = e->chr;
    int pads[20];
    float d[3];
    EnemyVec fwd = enemyFwdVec;
    float m[16];
    int i;
    int idx = -1;
    int home, n;
    int best;
    float bestv;
    for (i = 0; i < numPickupDrops; i++) {
        if (((EnemyDropProp *)dropspawn[i].unk4)->data->team == c->team) {
            idx = i;
            break;
        }
    }
    home = AT_I(((EnemyDropProp *)dropspawn[idx].unk4)->data, 36);
    best = -1;
    bestv = -1.0f;
    n = findpadslinked2pad(home, pads, 20);
    matrixRotY(m, AT_F(&levelpads[home], 24) * 3.1415927f / 180.0f);
    matrixVecRotAligned(m, &fwd);
    for (i = 0; i < n; i++) {
        float len, v;
        d[0] = AT_F(&levelpads[pads[i]], 12) - AT_F(&levelpads[home], 12);
        d[1] = AT_F(&levelpads[pads[i]], 16) - AT_F(&levelpads[home], 16);
        d[2] = AT_F(&levelpads[pads[i]], 20) - AT_F(&levelpads[home], 20);
        len = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
        d[0] *= 1.0f / len;
        d[1] *= 1.0f / len;
        d[2] *= 1.0f / len;
        v = checkInFrontOfDir(&fwd.x, d, 0.0f);
        if (v != -1.0f && !enemyOnPad(e, pads[i]) && bestv < v) {
            best = pads[i];
            bestv = v;
        }
    }
    return best;
}
int enemyOnPad(Enemy *e, int pad) {
    int i;
    EnemyChr *c = e->chr;
    for (i = 0; i < numactivechars; i++) {
        if (i != c->idx && chrinfo[i].nextpad == pad) {
            return i;
        }
    }
    return 0;
}
__asm__(".include \"asm/fn/enemyReselectTarget.s\"");

typedef struct {
    unsigned char pad0[8];
    int type;
    unsigned char padc[340];
    EnemyChr *data;
} EnemyTarget;
extern int currentbase;
int enemyGetTargetPad(Enemy *e) {
    EnemyChr *c = e->chr;
    int pad = -1;
    EnemyTarget *t;
    if (curgameparms[18] == 1 && c->unk1e4 != 0) {
        return c->nextpad;
    }
    t = (EnemyTarget *)c->unkae4;
    switch (t->type) {
    case 64:
        if (c->unk1e4 == 0) {
            pad = ((int *)t->data)[9];
        } else {
            pad = c->nextpad;
        }
        break;
    case 1:
        if (curgameparms[18] == 6) {
            pad = bases[currentbase].unk0;
        }
        break;
    case 8:
        pad = t->data->pad;
        break;
    case 256:
        pad = ((int *)t->data)[25];
        break;
    }
    return pad;
}
int selectDrop(Enemy *e) {
    EnemyChr *chr = e->chr;
    int i;
    for (i = 0; i < numPickupDrops; i++) {
        EnemyDropProp *p = (EnemyDropProp *)dropspawn[i].unk4;
        if (p->data->team == chr->team) {
            chr->unka90 = (chr->unka90 | 0x80) & ~0x40;
            return dropspawn[i].unk0;
        }
    }
    return -1;
}

extern int updatedistindex;
int findNextPad(int *pad);
void followTarget(Enemy *e) {
    EnemyChr *c = e->chr;
    int pad = enemyGetTargetPad(e);
    int p;
    if (c->nextpad != pad && updatedistindex == c->idx) {
        c->unk698 = 0;
        c->unka84 = 0;
    }
    c->nextpad = pad;
    p = findNextPad(&c->pad);
    if (p == -2) {
        c->unkaa0 = c->unka9c;
        c->unka9c = 128;
        goto clr;
    }
    if (p == -1) {
        enemySetMoveMode(e, 8);
        return;
    }
    enemySetMoveMode(e, 1);
    AT_F(c, 2872) = AT_F(c, 2856);
    AT_F(c, 2796) = AT_F(&levelpads[p], 12);
    AT_F(c, 2800) = AT_F(&levelpads[p], 16);
    AT_F(c, 2804) = AT_F(&levelpads[p], 20);
    {
        float dx = e->pos[0] - AT_F(c, 2796);
        float dy = e->pos[1] - AT_F(c, 2800);
        float dz = e->pos[2] - AT_F(c, 2804);
        if (dx * dx + dy * dy + dz * dz < 0.45f * 0.45f) {
            c->pad = p;
            c->unk698--;
        }
    }
    if (AT_F(c, 2892) > 0.3f && (c->unka90 & 1)) {
        int prev;
        c->unkaa4 = 2048;
        prev = c->unka9c;
        c->unka9c = 256;
        c->unkaa0 = prev;
    clr:
        c->unkb4c = 0;
    }
}
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/enemy/enemy.c.0/lit4.00dc_0184.s\"");
#else
__asm__(".include \"asm/data/enemy/enemy.c.0/lit4.00f0_0198.s\"");
#endif
__asm__(".include \"asm/fn/enemyReactTime.s\"");
__asm__(".include \"asm/fn/attack.s\"");
__asm__(".include \"asm/fn/enemyAttackObject.s\"");
__asm__(".include \"asm/fn/enemyTimeSplitterAttack.s\"");
__asm__(".include \"asm/fn/dying.s\"");
__asm__(".include \"asm/fn/spawn.s\"");

int findNextPad(int *pad);
void enemySetIdleAnimation(Enemy *e);
void findweapon(Enemy *e) {
    EnemyChr *c = e->chr;
    Enemy *t = (Enemy *)c->unkae4;
    int flag = 0;
    int p;
    if (t && AT_I(t, 8) == 64) {
        flag = *(int *)t->chr == 4;
    }
    if (!flag) {
        if (c->unk8) {
            c->unkaa0 = c->unka9c;
            c->unka9c = 8;
            c->unkb4c = 0;
            return;
        }
        if (AT_I(c, 440) == 0) {
            if (c->nextpad < 0 || (AT_I(c, 2792) && !(AT_I(AT_I(c, 2792), 16) & 1))) {
                Enemy *w = selectWeaponPad(e);
                AT_I(c, 2792) = (int)w;
                if (w) {
                    c->nextpad = AT_I(w->chr, 36);
                } else {
                    enemySetMoveMode(e, 8);
                    enemySetMoveMode(e, 512);
                    enemySetIdleAnimation(e);
                    return;
                }
            }
        }
    }
    enemySetMoveMode(e, 1);
    AT_F(c, 2872) = AT_F(c, 2856);
    if (!flag && (AT_I(c, 332) || AT_I(c, 440))) {
        c->unkaa0 = c->unka9c;
        c->unka9c = 128;
        c->unkb4c = 0;
        return;
    }
    p = findNextPad(&c->pad);
    if (p == -2) {
        c->unkaa0 = c->unka9c;
        c->unka9c = 256;
        AT_I(c, 2792) = 0;
        goto clr;
    }
    if (p == -1) {
        if (flag) {
            c->unkaa0 = c->unka9c;
            c->unka9c = 128;
            c->unkb4c = 0;
            return;
        }
        c->nextpad = p;
        return;
    }
    AT_F(c, 2796) = AT_F(&levelpads[p], 12);
    AT_F(c, 2800) = AT_F(&levelpads[p], 16);
    AT_F(c, 2804) = AT_F(&levelpads[p], 20);
    {
        float dx = e->pos[0] - AT_F(c, 2796);
        float dy = e->pos[1] - AT_F(c, 2800);
        float dz = e->pos[2] - AT_F(c, 2804);
        if (dx * dx + dy * dy + dz * dz < 0.45f * 0.45f) {
            c->pad = p;
            c->unk698--;
        }
    }
    if (c->unka90 & 1) {
        c->unkaa0 = c->unka9c;
        c->unka9c = 256;
    clr:
        c->unkb4c = 0;
    }
}
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/enemy/enemy.c.0/lit4.0188_019c.s\"");
#else
__asm__(".include \"asm/data/enemy/enemy.c.0/lit4.019c_01b0.s\"");
#endif

typedef struct {
    unsigned char pad0[8];
    Enemy *slot[5];
} PadExtra;
extern PadExtra *levelpadsextra;
unsigned int newrnd(void);
int campingPad(int pad);
Enemy *selectWeaponPad(Enemy *e) {
    EnemyChr *c = e->chr;
    Enemy *list[8];
    int n = 0;
    int i;
    int pad;
    Enemy *p;
    int d;
    for (i = 4; i >= 0; i--) {
        pad = c->pad;
        p = levelpadsextra[pad].slot[i];
        if (p == 0) continue;
        if (!(p->flags10 & 1)) continue;
        d = ((int *)p->chr)[9];
        if (pad == d) continue;
        if (campingPad(d)) continue;
        pad = c->pad;
        list[n++] = levelpadsextra[pad].slot[i];
    }
    if (n == 1) {
        return list[0];
    }
    if (n >= 2) {
        return list[newrnd() % n];
    }
    pad = c->pad;
    for (i = 4; i >= 0; i--) {
        p = levelpadsextra[pad].slot[i];
        if (p != 0 && (p->flags10 & 1) && pad != ((int *)p->chr)[9]) {
            return p;
        }
    }
    for (i = 4; i >= 0; i--) {
        p = levelpadsextra[pad].slot[i];
        if (p != 0 && pad != ((int *)p->chr)[9]) {
            return p;
        }
    }
    return 0;
}
__asm__(".include \"asm/fn/enemyCheckHealth.s\"");
__asm__(".include \"asm/fn/selectTarget.s\"");

extern float enemyTargetMaxDist[];
int suggestTarget(Enemy *e, int target, int mode) {
    if (curgameparms[18] == 7) {
        if ((unsigned int)(mode - 3) < 2 || mode == 1) {
            return target;
        }
        if (target == players->unk180 && lvnumplayers >= 2) {
            int best = -1;
            float bestd = enemyTargetMaxDist[0];
            int i;
            float d, dx, dy, dz;
            for (i = 0; i < lvnumplayers; i++) {
                if (AT_I(&players[i], 296) != 4) {
                    Enemy *t;
                    if (chrinfo[i].unk1e4) {
                        return (int)chrinfo[i].prop;
                    }
                    t = (Enemy *)chrinfo[i].prop;
                    dx = t->pos[0] - e->pos[0];
                    dy = t->pos[1] - e->pos[1];
                    dz = t->pos[2] - e->pos[2];
                    d = dx * dx + dy * dy + dz * dz;
                    if (d < bestd) {
                        bestd = d;
                        best = i;
                    }
                }
            }
            if (best == -1) {
                for (i = 0; i < lvnumplayers; i++) {
                    Enemy *t = (Enemy *)chrinfo[i].prop;
                    dx = t->pos[0] - e->pos[0];
                    dy = t->pos[1] - e->pos[1];
                    dz = t->pos[2] - e->pos[2];
                    d = dx * dx + dy * dy + dz * dz;
                    if (d < bestd) {
                        bestd = d;
                        best = i;
                    }
                }
            }
            return (int)chrinfo[best].prop;
        }
    }
    return target;
}
__asm__(".include \"asm/fn/findbearings.s\"");
__asm__(".include \"asm/fn/findmypad.s\"");

extern int invisible;
extern float bulletSoundRadius[];
int checkInFront(Enemy *e, float *pos, float angle);
int awareOfTarget(Enemy *e) {
    EnemyChr *c = e->chr;
    Enemy *t;
    int i;
    float dx, dy, dz;
    if (invisible) {
        return 0;
    }
    if (checkInFront(e, ((Enemy *)c->unkae4)->pos, AT_F(c, 2700)) && AT_I(c, 2772)) {
        return 1;
    }
    if (c->unka90 & 0x20) {
        for (i = 0; i < lvnumplayers; i++) {
            EnemyChr *ch = &chrinfo[i];
            dx = AT_F(ch, 2932) - e->pos[0];
            dy = AT_F(ch, 2936) - e->pos[1];
            dz = AT_F(ch, 2940) - e->pos[2];
            if (dx * dx + dy * dy + dz * dz < bulletSoundRadius[AT_I(ch, 2944)]) {
                return 2;
            }
        }
    }
    t = (Enemy *)c->unkae4;
    dx = t->pos[0] - e->pos[0];
    dy = t->pos[1] - e->pos[1];
    dz = t->pos[2] - e->pos[2];
    if (dx * dx + dy * dy + dz * dz < 4.0f) {
        return 3;
    }
    return 0;
}

int checkInFront(Enemy *e, float *pos, float dot) {
    float d[3];
    EnemyVec fwd = enemyFwdVec;
    float m[16];
    float len;
    d[0] = pos[0] - e->pos[0];
    d[1] = pos[1] - e->pos[1];
    d[2] = pos[2] - e->pos[2];
    len = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    d[0] *= 1.0f / len;
    d[1] *= 1.0f / len;
    d[2] *= 1.0f / len;
    matrixRotY(m, *(float *)((char *)e + 80) * 3.1415927f / 180.0f);
    matrixVecRotAligned(m, &fwd);
    if (d[0] * fwd.x + d[1] * fwd.y + d[2] * fwd.z > dot) {
        return 1;
    }
    return 0;
}

float sqrtf(float x);
void matrixRotY(float *m, float a);
void matrixVecRotAligned(float *m, EnemyVec *v);
int checkInFrontOfPad(int pad, float *pos, float dot) {
    float d[3];
    EnemyVec fwd = enemyFwdVec;
    float m[16];
    float len;
    d[0] = pos[0] - *(float *)((char *)&levelpads[pad] + 12);
    d[1] = pos[1] - *(float *)((char *)&levelpads[pad] + 16);
    d[2] = pos[2] - *(float *)((char *)&levelpads[pad] + 20);
    len = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    d[0] *= 1.0f / len;
    d[1] *= 1.0f / len;
    d[2] *= 1.0f / len;
    matrixRotY(m, *(float *)((char *)&levelpads[pad] + 24) * 3.1415927f / 180.0f);
    matrixVecRotAligned(m, &fwd);
    if (d[0] * fwd.x + d[1] * fwd.y + d[2] * fwd.z > dot) {
        return 1;
    }
    return 0;
}
float checkInFrontOfDir(float *a, float *b, float dot) {
    float d = a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
    if (d > dot) {
        return d;
    }
    return -1.0f;
}

float sqrtf(float x);
void matrixRotY(float *m, float a);
void matrixVecRotAligned(float *m, EnemyVec *v);
int checkAimingFront(Enemy *a, Enemy *b, float dot) {
    float d[3];
    EnemyVec fwd = enemyFwdVec;
    float m[16];
    float len;
    d[0] = a->pos[0] - b->pos[0];
    d[1] = a->pos[1] - b->pos[1];
    d[2] = a->pos[2] - b->pos[2];
    len = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    d[0] *= 1.0f / len;
    d[1] *= 1.0f / len;
    d[2] *= 1.0f / len;
    matrixRotY(m, *(float *)((char *)b->chr + 2972) * 3.1415927f / 180.0f);
    matrixVecRotAligned(m, &fwd);
    if (d[0] * fwd.x + d[1] * fwd.y + d[2] * fwd.z > dot) {
        return 1;
    }
    return 0;
}

extern EnemyVec enemySideVec;
int checkSide(Enemy *e, float *pos, float dot) {
    float d[3];
    EnemyVec side = enemySideVec;
    float m[16];
    d[0] = pos[0] - e->pos[0];
    d[1] = pos[1] - e->pos[1];
    d[2] = pos[2] - e->pos[2];
    matrixRotY(m, *(float *)((char *)e + 80) * 3.1415927f / 180.0f);
    matrixVecRotAligned(m, &side);
    if (d[0] * side.x + d[1] * side.y + d[2] * side.z > dot) {
        return 1;
    }
    return 0;
}

typedef struct { int pad0[4]; int slot; int pad14; int maxammo; int flags; unsigned char pad20[368]; } DieGun;
extern DieGun guns[];
void specialfxFreePtr(int p);
void obInstResetOverride(int ob);
void StatsKillMade(EnemyChr *killer, EnemyChr *victim);
void chrSelectDeathAnim(Enemy *e, int a2, int a3, int a4, int a5, int a6);
unsigned int newrnd(void);
int gunCanDetonateMines(EnemyChr *c);
void gunDetonateRemoteMines(EnemyChr *c);
void enemyDie(Enemy *e, Enemy *killer, int a2, int a3, int a4, int a5, int a6) {
    EnemyChr *c = e->chr;
    EnemyChr *kc;
    if (AT_I(c, 4520)) {
        specialfxFreePtr(AT_I(c, 4520));
        AT_I(c, 4520) = 0;
    }
    obInstResetOverride(AT_I(e, 32));
    kc = 0;
    if (killer && AT_I(killer, 8) == 8) {
        kc = killer->chr;
    }
    if (c->unk8 != 1) {
        StatsKillMade(kc, c);
        if (curgameparms[18] == 6 && killer && AT_I(killer, 8) == 8) {
            AT_I(killer->chr, 248) += 10;
        }
    }
    if (curgameparms[18] == 4 && killer && AT_I(killer, 8) == 8 && e == escort[0]) {
        AT_I(killer->chr, 248) += 1;
    }
    if (!(c->unka94 & 0x1000)) {
        chrSelectDeathAnim(e, a2, a3, a4, a5, a6);
    }
    c->unkb4c = 0;
    c->unkaa0 = c->unka9c;
    c->unka9c = 16;
    enemySetMoveMode(e, 32);
    if (c->unk8 == 1) {
        AT_I(c, 2920) = 0;
        AT_I(c, 2924) = 0;
        AT_I(c, 2928) = 0;
    }
    if (AT_I(c, 440)) {
        unsigned int r = newrnd();
        int v = r % (int)(guns[AT_I(c, 376)].maxammo * 0.3f) + 5;
        int *p = (int *)((char *)c + 620);
        p += guns[AT_I(c, 376)].slot;
        *p = v;
    }
    if (gunCanDetonateMines(c)) {
        gunDetonateRemoteMines(c);
    }
    chrClearGuns(c);
}
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/enemy/enemy.c.0/lit4.01b0_026c.s\"");
#else
__asm__(".include \"asm/data/enemy/enemy.c.0/lit4.01c4_027c.s\"");
#endif

void enemyInformOthers(Enemy *e);
int suggestTarget(Enemy *e, int a1, int a2);
void enemyInformHit(Enemy *e, Enemy *o) {
    EnemyChr *c = e->chr;
    if (c->unk8 == 0) {
        if (curgameparms[18] != 4 || e != (Enemy *)escort[0]) {
            if (c->unka9c == 8 || c->unka9c == 128 || c->unka9c == 0x10000 || c->unka9c == 0x20000) {
                if (c->team != o->chr->team) {
                    Enemy *t = (Enemy *)suggestTarget(e, (int)o, 3);
                    int old, np;
                    EnemyChr *tc;
                    c->unk698 = 0;
                    tc = t->chr;
                    c->unka84 = 0;
                    old = c->unka9c;
                    np = tc->pad;
                    c->unka9c = 8;
                    c->nextpad = np;
                    c->unkaa0 = old;
                    c->unkae4 = (int)t;
                    c->unkb4c = 0;
                    c->unkb5c = 0;
                }
            }
            enemyInformOthers(e);
        }
    }
}
__asm__(".include \"asm/fn/robotAI.s\"");
__asm__(".include \"asm/fn/drawLine.s\"");
void enemyAddToWeaponList(void *prop, int pad) {
    weaponspawn[numPickupWeapons].unk0 = pad;
    weaponspawn[numPickupWeapons].unk4 = prop;
    if (numPickupWeapons < 35) {
        numPickupWeapons++;
    }
}

void enemyAddToBagList(void *prop, int pad) {
    bagspawn[numPickupBags].unk0 = pad;
    bagspawn[numPickupBags].unk4 = prop;
    if (numPickupBags < 6) {
        numPickupBags++;
    }
}

void enemyAddToHealthList(void *prop, int pad) {
    healthspawn[numPickupHealth].unk0 = pad;
    healthspawn[numPickupHealth].unk4 = prop;
    if (numPickupHealth < 25) {
        numPickupHealth++;
    }
}

void enemyAddToDropList(void *prop, int pad) {
    dropspawn[numPickupDrops].unk0 = pad;
    dropspawn[numPickupDrops].unk4 = prop;
    if (numPickupDrops < 20) {
        numPickupDrops++;
    }
}
/* The count is read once before the type test and again after closestpad; read only inside the test, it takes
   another register. */
void enemyAddToPropList(Enemy *p) {
    int n = numBases;
    if (p->type == 201 || p->type == 202) {
        bases[n].unk4 = (int)p;
        bases[numBases].unk0 = closestpad(p->pos, 0.0f);
        if (numBases < 10) {
            numBases++;
        }
    }
}
int enemyGetNumBases(void) {
    return numBases;
}

int enemyGetBase(int idx) {
    return bases[idx].unk4;
}
void enemyAddToEscortList(void *p) {
    escort[numEscorts] = p;
    if (numEscorts < 5) {
        numEscorts++;
    }
}
__asm__(".include \"asm/fn/enemySetRoom.s\"");
void enemySetMoveMode(Enemy *e, int mode) {
    EnemyChr *c = e->chr;
    switch (mode) {
    case 1:
        c->unka94 = (c->unka94 | 0x1) & ~0xe8c;
        break;
    case 4:
        c->unka94 = (c->unka94 | 0x4) & ~0x200;
        break;
    case 2048:
        c->unka94 = (c->unka94 | 0x800) & ~0x200;
        break;
    case 8:
        c->unka94 = (c->unka94 | 0x8) & ~0xe81;
        break;
    case 32:
        c->unka94 = (c->unka94 & 0x1000) | 0x20;
        break;
    case 128:
        c->unka94 = (c->unka94 | 0x80) & ~0xe09;
        break;
    case 512:
        c->unka98 = c->unka94;
        c->unka94 |= 0x200;
        break;
    case 1024:
        c->unka94 = (c->unka94 | 0x400) & ~0xa0d;
        break;
    }
}
__asm__(".include \"asm/fn/enemyPatrol.s\"");
__asm__(".include \"asm/fn/enemyAmbushRight.s\"");
__asm__(".include \"asm/fn/enemyAmbushLeft.s\"");
__asm__(".include \"asm/fn/enemyAmbushWallRight.s\"");
__asm__(".include \"asm/fn/enemyAmbushWallLeft.s\"");

extern int lvlevelnum;
extern void *setup;
void *lvGetLevelSetup(int level);
int enemyTriggered(Enemy *e) {
    EnemyChr *chr = e->chr;
    int i;
    setup = lvGetLevelSetup(lvlevelnum);
    for (i = 0; i < lvnumplayers; i++) {
        if (chrinfo[i].pad == AT_I(chr, 2696)) {
            chr->unkae4 = suggestTarget(e, (int)chrinfo[i].prop, 4);
            chr->unka90 |= 0x1000;
            return 1;
        }
#ifndef VERSION_US_1_1
        if ((AT_F(&players[i], 140) - e->pos[0]) * (AT_F(&players[i], 140) - e->pos[0]) +
                (AT_F(&players[i], 144) - e->pos[1]) * (AT_F(&players[i], 144) - e->pos[1]) +
                (AT_F(&players[i], 148) - e->pos[2]) * (AT_F(&players[i], 148) - e->pos[2]) < 16.0f) {
            return 1;
        }
#endif
    }
    return 0;
}
__asm__(".include \"asm/fn/enemyAmbushCrouch.s\"");
__asm__(".include \"asm/fn/enemyPillarAlien.s\"");
__asm__(".include \"asm/fn/enemySnipe1.s\"");
__asm__(".include \"asm/fn/enemyWindow.s\"");
__asm__(".include \"asm/fn/enemyNoRoute.s\"");
void enemySleep(Enemy *e) {
    if (e->chr->unkaa4 == 0x80000) {
        enemySetMoveMode(e, 8);
        enemySetMoveMode(e, 4);
    } else {
        enemySetMoveMode(e, 8);
    }
    if (e->flags10 & 0x0f000000) {
        enemyFromSleepToAwake(e);
    }
}
int suggestTarget(Enemy *e, int a1, int a2);
void enemyFromSleepToAwake(Enemy *e) {
    EnemyChr *chr = e->chr;
    if ((curgameparms[20] & 0x20) && curgameparms[17] == 24) {
        int prev = chr->unka9c;
        chr->unka9c = 8;
        chr->unkae4 = (int)chrinfo[0].prop;
        chr->unkaa0 = prev;
    } else {
        int target = suggestTarget(e, players->unk180, 0);
        e->flags10 &= ~0x80U;
        chr->unkae4 = target;
        if (chr->unkaa4 & 0x0069c000) {
            int prev = chr->unka9c;
            chr->unka9c = chr->unkaa4;
            chr->unkaa0 = prev;
            chr->unkaa4 = 0;
        } else {
            int prev = chr->unka9c;
            chr->unka9c = 0x20000;
            chr->unkaa0 = prev;
        }
    }
    chr->unkb4c = 0;
}

int awareOfTarget(Enemy *e);
void enemyInformOthers(Enemy *e);
void enemySetIdleAnimation(Enemy *e);
void enemyAwake(Enemy *e) {
    EnemyChr *c = e->chr;
    Enemy *t;
    if (c->unkaa4 == 0x80000) {
        enemySetMoveMode(e, 8);
        enemySetMoveMode(e, 4);
    } else {
        enemySetMoveMode(e, 8);
    }
    t = (Enemy *)c->unkae4;
    if (t) {
        AT_F(c, 2796) = t->pos[0];
        AT_F(c, 2800) = t->pos[1];
        AT_F(c, 2804) = t->pos[2];
        if ((c->unka90 & 0x800) && AT_I(c, 2772)) {
            c->unka90 &= ~0x800;
            c->unkaa0 = c->unka9c;
            c->unka9c = c->unkaa4;
            c->unkb4c = 0;
            c->unkaa4 = 0;
            enemyInformOthers(e);
            return;
        }
        if (awareOfTarget(e)) {
            c->unkaa0 = c->unka9c;
            c->unka9c = c->unkaa4;
            c->unkb4c = 0;
            c->unkaa4 = 0;
            enemyInformOthers(e);
            return;
        }
        t = (Enemy *)c->unkae4;
        if (t && lvnumplayers >= 2) {
#ifdef VERSION_US_1_1
            if (t->chr->idx == 1 && chrinfo[0].unka94 != 32) {
                c->unkae4 = players[0].unk180;
            } else if (chrinfo[1].unka94 != 32) {
                c->unkae4 = players[1].unk180;
            }
#else
            if ((c->unka90 & 0x4000) && !AT_I(c, 2772)) {
                if (t->chr->idx == 1 && chrinfo[0].unka94 != 32) {
                    int tg = players[0].unk180;
                    c->unka90 &= ~0x4000;
                    c->unkae4 = tg;
                } else if (chrinfo[1].unka94 != 32) {
                    int tg = players[1].unk180;
                    c->unka90 &= ~0x4000;
                    c->unkae4 = tg;
                }
            }
#endif
        } else {
            c->unkae4 = players[0].unk180;
        }
    } else {
        c->unkae4 = players[0].unk180;
    }
done:
    if (c->type != 31 || c->unkaa4 != 0x2000000) {
        enemySetIdleAnimation(e);
    }
}
void enemyPlayActivationSound(Enemy *e) {
    EnemyChr *chr = e->chr;
    if (updateframesi > 0) {
        switch (chr->type) {
        case 78:
            soundDelayStartEx(816, e->pos, 20, 0);
            break;
        case 79:
            soundDelayStartEx(655, e->pos, 20, 0);
            break;
        case 49:
            soundStart(655, (int *)e->pos);
            break;
        default:
            if (chr->unk8 == 0) {
                soundStart(188, (int *)e->pos);
            }
            break;
        }
    }
}

unsigned int newrnd(void);
int curAnim(Enemy *e, int anim);
void setAnim(Enemy *e, int anim, float start, float speed);
int curAnimComplete(int model);
#define IDLE_RND() (newrnd() * (1.0f / 4294967296.0f))
void enemySetIdleAnimation(Enemy *e) {
    if (e->chr->unka94 & 4) {
        return;
    }
    if (curgameparms[18] != 7) {
        if ((!curAnim(e, 450) && !curAnim(e, 451)) || (curAnim(e, 3) && curAnimComplete(AT_I(e, 32)))) {
            float r = IDLE_RND();
            if (r < 0.2f) {
                setAnim(e, 3, 0.0f, IDLE_RND() * 0.4f + 0.8f);
            } else if (r < 0.6f) {
                setAnim(e, 450, 0.0f, IDLE_RND() * 0.4f + 0.8f);
            } else {
                setAnim(e, 451, 0.0f, IDLE_RND() * 0.4f + 0.8f);
            }
        } else if (curAnimComplete(AT_I(e, 32))) {
            setAnim(e, 3, 0.0f, IDLE_RND() * 0.4f + 1.0f);
        }
    } else if (!curAnim(e, 3)) {
        setAnim(e, 3, 0.0f, IDLE_RND() * 0.4f + 1.0f);
    }
}
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/enemy/enemy.c.0/lit4.0294_0298.s\"");
#else
__asm__(".include \"asm/data/enemy/enemy.c.0/lit4.02a4_02a8.s\"");
#endif
__asm__(".include \"asm/fn/enemyInformOthers.s\"");
int enemyStoryPlayerAtPad(int extref) {
    int i;
    for (i = 0; i < lvnumplayers; i++) {
        if (chrinfo[i].pad == padNumFromExtref(extref)) {
            return 1;
        }
    }
    return 0;
}
__asm__(".include \"asm/fn/enemyAIDefaultSpawnHandler1.s\"");
void enemyAITombHandler1(void) {
    if (story_state1 == 0) {
        int i;
        int found = 0;
        for (i = 0; i < lvnumplayers; i++) {
            if (chrinfo[i].unk1e4 != 0) {
                found = 1;
            }
        }
        if (found) {
            if (curgameparms[19] == 2) {
                doorOpen(6);
                linkEnable(padGetLinkNum(1169, 1505));
                doorOpen(1);
                linkEnable(padGetLinkNum(1029, 1428));
            }
            story_state1 = 1;
        }
    }
}

void enemyAIChineseHandler1(void) {
    if (story_state1 == 0) {
        int i;
        int found = 0;
        for (i = 0; i < lvnumplayers; i++) {
            if (chrinfo[i].unk1e4 != 0) {
                found = 1;
            }
        }
        if (found) {
            if (curgameparms[19] == 0) {
                bgPortalEnableFromRooms(30, 33);
                doorUnlock(1);
            }
            if (curgameparms[19] == 1) {
                bgPortalEnableFromRooms(36, 35);
                doorUnlock(2);
            }
            story_state1 = 1;
        }
    }
}
void enemyAIMansionHandler1(void) {
    if ((unsigned int)(curgameparms[19] - 1) < 2) {
        if (story_state1 != 1) {
            if (story_state1 < 2) {
                if (story_state1 == 0 && totactivespawnedchars >= 2) {
                    story_state1 = 1;
                }
            }
        } else {
            if (totactivespawnedchars < 2) {
                story_state1 = 2;
                doorOpen(14);
                if (updateframesi > 0) {
                    soundStart(43, 0);
                }
            }
        }
    }
}
void enemyAIDocksHandler1(void) {
}


int propControlPanelActivated(void);
void doorClose(int door);
void doorLock(int door);
void linkDisable(int link);
void enemyAIScifiHandler1(void) {
    if (story_state1 != 1) {
        if (story_state1 < 2) {
            if (story_state1 == 0) {
                if (propControlPanelActivated()) {
                    doorClose(1);
                    doorLock(1);
                    linkDisable(padGetLinkNum(1215, 1216));
                    doorOpen(2);
                    doorLock(2);
                    linkEnable(padGetLinkNum(1141, 1381));
                    doorOpen(4);
                    doorLock(4);
                    linkEnable(padGetLinkNum(1237, 1152));
                    story_state1 = 1;
                }
            }
        }
    } else {
        int i;
        int found = 0;
        for (i = 0; i < lvnumplayers; i++) {
            if (chrinfo[i].unk1e4 != 0) {
                found = 1;
            }
        }
        if (found) {
            doorClose(3);
            doorLock(3);
            linkDisable(padGetLinkNum(1075, 1076));
            story_state1 = 2;
        }
    }
}
void enemyAIVillageHandler1(void) {
    if (story_state1 == 0) {
        int i;
        int found = 0;
        for (i = 0; i < lvnumplayers; i++) {
            if (chrinfo[i].unk1e4 != 0) {
                found = 1;
            }
        }
        if (found) {
            bgPortalEnableFromRooms(18, 21);
            doorOpen(1);
            linkEnable(padGetLinkNum(1324, 1127));
            story_state1 = 1;
        }
    }
}

void enemyAILaunchHandler1(Enemy *e) {
    switch (story_state1) {
    case 0:
        if (enemyStoryPlayerAtPad(1747)) {
            doorOpen(5);
            doorOpen(6);
            if (updateframesi > 0) {
                soundStart(45, 0);
            }
            linkEnable(padGetLinkNum(1742, 1018));
            story_state1 = 1;
        }
        break;
    case 1:
        if (enemyStoryPlayerAtPad(1027)) {
            doorOpen(7);
            doorOpen(8);
            if (updateframesi > 0) {
                soundStart(45, 0);
            }
            linkEnable(padGetLinkNum(1029, 1030));
            story_state1 = 2;
        }
        break;
    case 2:
        if (enemyStoryPlayerAtPad(1059)) {
            doorOpen(1);
            doorOpen(2);
            if (updateframesi > 0) {
                soundStart(45, 0);
            }
            linkEnable(padGetLinkNum(1065, 1067));
            story_state1 = 3;
        }
        break;
    case 3:
        if (enemyStoryPlayerAtPad(1064)) {
            doorOpen(3);
            doorOpen(4);
            if (updateframesi > 0) {
                soundStart(45, 0);
            }
            linkEnable(padGetLinkNum(1070, 1570));
            story_state1 = 4;
        }
        break;
    case 4:
        break;
    }
}
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/enemy/enemy.c.0/rodata.0364_03e8.s\"");
#else
__asm__(".include \"asm/data/enemy/enemy.c.0/rodata.0374_03d0.s\"");
#endif

#ifdef VERSION_US_1_1
#define FIREDAT_DOT 0.985f
#else
#define FIREDAT_DOT 0.996f
#endif
int checkAimingFront(Enemy *e, Enemy *t, float f);
int enemyFiredAt(Enemy *e) {
    Enemy *t = (Enemy *)e->chr->unkae4;
    int r = 0;
    int v;
    if (t == 0 || t->chr == 0) {
        goto out;
    }
    {
#ifndef VERSION_US_1_1
        float dx = t->pos[0] - e->pos[0];
        float dy = t->pos[1] - e->pos[1];
        float dz = t->pos[2] - e->pos[2];
        float d = dx * dx + dy * dy + dz * dz;
#endif
        if (t->chr->idx < lvnumplayers) {
            if (AT_I(&players[t->chr->idx], 612) == 0) {
                goto out;
            }
            v = AT_I(&players[t->chr->idx], 748);
        } else {
            if (AT_I(&chrinfo[t->chr->idx], 440) == 0) {
                goto out;
            }
            v = AT_I(&chrinfo[t->chr->idx], 444);
        }
        if (v < 10
#ifndef VERSION_US_1_1
            && d > 25.0f
#endif
        ) {
            r = checkAimingFront(e, t, FIREDAT_DOT) != 0;
        }
    }
out:
    return r;
}
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/enemy/enemy.c.0/lit4.029c_02b4.s\"");
#else
__asm__(".include \"asm/data/enemy/enemy.c.0/lit4.02ac_02c0.s\"");
#endif
void enemyDeleteNPC(Enemy *e) {
    EnemyChr *chr = e->chr;
    EnemyProp *prop;
    EnemyGroup *group;
    chr->unka9c = 0;
    prop = chr->prop;
    prop->flags = (prop->flags & ~0x21) | 0x80;
    chrClearGuns(chr);
    chr->pad = -1;
    group = chr->group;
    if (group != 0) {
        chr->group = 0;
        totactivespawnedchars--;
        group->count--;
    }
}
__asm__(".include \"asm/fn/enemyCreateNPC.s\"");
__asm__(".include \"asm/fn/debugPrintStateInfo.s\"");
__asm__(".include \"asm/fn/enemyAIFutureLastStandHandler.s\"");
void aiEndTick(void) {
}

__asm__(".include \"asm/fn/enemyPreCalcEnemyRoutes.s\"");
void enemyCheckAllRoutes(void) {
}

void enemyAddToExplosionList(void) {
}

void enemyRemoveFromExplosionList(void) {
}

__asm__(".include \"asm/fn/enemyExplosionNearby.s\"");
__asm__(".include \"asm/fn/playerCampingDetection.s\"");
int campingPad(int pad) {
    int i, j;
    for (i = 0; i < lvnumplayers; i++) {
        if (players[i].camptimer > 4.0f) {
            for (j = 0; j < players[i].numrooms; j++) {
                if (players[i].rooms[j] == levelpads[pad].hall) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
int enemyRoomDrawn(int room) {
    int i, j;
    for (i = 0; i < lvnumplayers; i++) {
        for (j = 0; j < players[i].numrooms; j++) {
            if (players[i].rooms[j] == room) {
                return 1;
            }
        }
    }
    return 0;
}
EnemySpawn *enemyGetPadProp(int pad) {
    int i;
    for (i = 0; i < numPickupDrops; i++) {
        if (dropspawn[i].unk0 == pad) {
            return &dropspawn[i];
        }
    }
    return 0;
}
__asm__(".include \"asm/fn/checkCoopTarget.s\"");

__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");
