/* TimeSplitters (USA) v2.00, player/player.c. */

extern int autoaimskipframes;
extern int nexttestfrom;
extern int nexttestto;

void *memAlloc(int size, int flags);
void *memset(void *dst, int c, unsigned int n);
void *memcpy(void *dst, const void *src, unsigned int n);
void propDelete(void *prop);
void playerRestart(void);

__asm__(".include \"asm/data/player/player.c.0/data.s\"");
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/player/player.c.0/rodata.0000_00a8.s\"");
__asm__(
    "\t.pushsection .rodata,\"a\",@progbits\n"
    "\t.globl playerDeathFormat\n"
    "playerDeathFormat:\n"
    "\t.popsection\n"
);
__asm__(".include \"asm/data/player/player.c.0/rodata.00a8_00d8.s\"");
__asm__(".globl playerThirdPerson\n.set playerThirdPerson, playerDeathFormat - 0x30");
#else
__asm__(
    "\t.pushsection .rodata,\"a\",@progbits\n"
    "\t.globl playerThirdPerson\n"
    "playerThirdPerson:\n"
    "\t.popsection\n"
);
__asm__(".include \"asm/data/player/player.c.0/rodata.0000_0050.s\"");
__asm__(".globl playerDeathFormat\n.set playerDeathFormat, playeranim - 8");
#endif
__asm__(".set restartCases, playerThirdPerson + 16");
__asm__(".include \"asm/data/player/player.c.0/sdata.s\"");
#ifndef VERSION_US_1_1
__asm__(".include \"asm/data/player/player.c.0/sbss.s\"");
#endif
__asm__(".include \"asm/data/player/player.c.0/bss.s\"");

void playerprintpos(void) {
}

typedef struct {
    int index;
    int x1;
    int y1;
    int x2;
    int y2;
} PlayerWin;

typedef struct {
    unsigned char pad0[48];
    int *chrs;
    int pad34;
    int startgun;
} PlayerChallengeSetup;

typedef struct {
    unsigned char pad0[260];
    int combo;
    unsigned char pad108[224];
    int combos[33];
} PlayerStartGunChr;

typedef struct {
    unsigned char pad0[352];
    PlayerStartGunChr *chr;
} PlayerStartGunProp;

typedef struct {
    unsigned char pad0[384];
    PlayerStartGunProp *prop;
} PlayerStartGun;

typedef struct {
    unsigned char pad0[116];
    int chr;
    unsigned char pad78[2936 - 120];
} PlayerSignon;

extern int lvnumplayers;
extern int curgameparms[];
extern PlayerSignon *signonarray;

int ilinkGetNumLocalPlayers(void);
int lvGetSkyPropNum(void);
void propAddPreLoad(int prop);
PlayerChallengeSetup *challengeGetSetup(void);
int signonGet(int idx);
void chrPreload(int chr, int head);
int *lvGetGunComboNums(void);
void gunSetAmmoToMax(PlayerStartGunChr *chr, int combo);

void playerSetWindow(PlayerWin *w) {
#ifdef VERSION_EU
    const int h = 255;
    const int hmid1 = 127;
    const int hmid2 = 129;
#else
    const int h = 223;
    const int hmid1 = 111;
    const int hmid2 = 113;
#endif
    switch (ilinkGetNumLocalPlayers()) {
        case 1:
            w->x1 = 0;
            w->y1 = 0;
            w->x2 = 639;
            w->y2 = h;
            break;
        case 2:
            w->x1 = 0;
            w->y1 = (w->index & 1) ? hmid2 : 0;
            w->x2 = 639;
            w->y2 = (w->index & 1) ? h : hmid1;
            break;
        case 3:
        case 4:
            w->x1 = (w->index & 1) ? 322 : 0;
            w->y1 = (w->index & 2) ? hmid2 : 0;
            w->x2 = (w->index & 1) ? 639 : 317;
            w->y2 = (w->index & 2) ? h : hmid1;
            break;
    }
}

void playerSetStartGun(PlayerStartGun *p) {
    PlayerStartGunChr *chr = p->prop->chr;
    int combo = 0;
    if (curgameparms[20] & 0x20) {
        combo = challengeGetSetup()->startgun;
    } else if (curgameparms[20] & 0x200) {
        int g = lvGetGunComboNums()[0];
        combo = 1;
        if (g >= 1) {
            combo = g;
        }
    }
    if ((unsigned int)(combo - 1) < 32) {
        chr->combos[combo] = 1;
        chr->combo = combo;
        gunSetAmmoToMax(chr, combo);
    }
}
typedef struct { int flags, pad[2], index; } StartRef;
typedef struct { int pad[8]; StartRef *refs; int count; } StartLevel;
typedef struct { int pad[3]; float pos[3], angle; } StartPad;
typedef struct { int pad[170], padnum, pad2[958]; void *fx; } StartChr;
typedef struct {
    int pad[12];
    float pos[3], pad2[4], angle, pad3[8], prev[3];
    int pad4[57];
    StartChr *chr;
} StartProp;
typedef struct {
    int index, pad[25];
    float radius, pad2[2], height, pad3[3], limit, pad4, pos[3], eye[3];
    float pad5[28], angle, pad6, pitch;
    int roll;
    float pad7[13], prev[3], prevEye[3], pad8[4];
    StartProp *prop;
    int pad9[102], room, pad10[6], unk824, pad11[14];
    float camera[3];
    int room2, room3, unk904, pad12[221], unk1792, pad13[3], unk1808, unk1812;
    float unk1816;
} StartPlayer;
extern int lvlevelnum, numpads;
extern StartPad *levelpads;
#ifndef VERSION_US_1_1
extern const float startMinimum[];
__asm__(".set startMinimum, viewprop_mode + 4");
#endif
StartLevel *lvGetLevelSetup(int);
int lvCheckCreateFlags(int);
int padNumFromExtref(int);
int lvGetRandomPlayerSpawn(StartChr *);
int closestpad(float *,float);
int moveFindRoom(float *,float,float);
int bgPortalCrossed(float *, float *, int, int, int);
void specialfxFreeSpawn(void *);
int specialfxGetBestSpawnType(int, float *, int);
void *specialfxNewSpawn(int,float *,int,StartChr *,int);

void playerSetStartPos(void *player) {
    StartPlayer *p = player;
    int pad;
    if (p->index < numpads) {
        pad = 0;
        if (curgameparms[18] == 7) {
            StartLevel *level = lvGetLevelSetup(lvlevelnum);
            int index = p->index;
            int i;
            for (i = 0; i < level->count; i++) {
                if (lvCheckCreateFlags(level->refs[i].flags) && --index == -1) {
                    pad = level->refs[i].index;
                    break;
                }
            }
        } else if (curgameparms[20] & 32) {
            StartChr *chr = p->prop->chr;
            int ref = challengeGetSetup()->pad34;
            pad = -1;
            if (ref >= 0) pad = padNumFromExtref(ref);
            if (pad == -1) pad = lvGetRandomPlayerSpawn(chr);
        } else {
            pad = lvGetRandomPlayerSpawn(p->prop->chr);
        }
        p->pos[0] = levelpads[pad].pos[0];
        p->pos[1] = levelpads[pad].pos[1];
        p->pos[2] = levelpads[pad].pos[2];
        p->angle = levelpads[pad].angle;
    } else {
        p->pos[0] = p->index;
        p->pos[1] = 0;
        p->pos[2] = 0;
    }
    if (lvlevelnum == 6) p->pos[2] = 4;
    p->roll = 0;
    p->pitch = 0;
    p->prop->pos[0] = p->pos[0];
    p->prop->pos[1] = p->pos[1];
    p->prop->pos[2] = p->pos[2];
    p->prop->angle = p->angle;
    p->prop->prev[0] = p->prop->pos[0];
    p->prop->prev[1] = p->prop->pos[1];
    p->prop->prev[2] = p->prop->pos[2];
    p->eye[0] = p->pos[0];
    p->eye[1] = p->pos[1] + p->height;
    p->eye[2] = p->pos[2];
    p->prev[0] = p->pos[0];
    p->prev[1] = p->pos[1];
    p->prev[2] = p->pos[2];
    p->prevEye[0] = p->eye[0];
    p->prevEye[1] = p->eye[1];
    p->prevEye[2] = p->eye[2];
    p->prop->chr->padnum = closestpad(p->pos, 0.0f);
    if (lvlevelnum == 101 || lvlevelnum == 102 || lvlevelnum == 104 || lvlevelnum == 105) {
        p->room = 0;
    } else {
        int room = moveFindRoom(p->pos, p->radius, p->limit);
        int from = room, last = 0, to = 0;
        float delta[3];
        StartChr *chr = p->prop->chr;
        delta[0] = p->eye[0] - p->pos[0];
        delta[1] = p->eye[1] - p->pos[1];
        delta[2] = p->eye[2] - p->pos[2];
        if (from) {
            do {
                to = bgPortalCrossed(p->pos, delta, from, last, 0);
                last = from;
                from = to;
            } while (to != last);
        }
        p->camera[0] = p->eye[0];
        p->camera[1] = p->eye[1];
        p->camera[2] = p->eye[2];
        p->room = to;
        p->room2 = to;
        p->room3 = to;
        p->unk904 = 0;
        p->unk824 = 0;
        if (chr->fx) {
            specialfxFreeSpawn(chr->fx);
            chr->fx = 0;
        }
        if (curgameparms[18] != 7) {
            int type = specialfxGetBestSpawnType(p->index, p->pos, room);
            chr->fx = specialfxNewSpawn(type, p->pos, -1, chr, 0);
        }
    }
#ifndef VERSION_US_1_1
    p->unk1792 = 0;
    p->unk1808 = 0;
    p->unk1812 = 0;
    p->unk1816 = startMinimum[0];
#endif
    playerSetStartGun((PlayerStartGun *)p);
}

void playerPreload(void) {
    int sky = lvGetSkyPropNum();
    int i;
    if (sky >= 0) {
        propAddPreLoad(sky);
    }
    for (i = 0; i < lvnumplayers; i++) {
        int chr;
        if (curgameparms[20] & 0x2000) {
            chr = 0;
        } else if (curgameparms[20] & 0x20) {
            chr = challengeGetSetup()->chrs[0];
        } else {
            chr = signonarray[signonGet(i)].chr;
        }
        chrPreload(chr, chr);
    }
    propAddPreLoad(427);
    propAddPreLoad(428);
    propAddPreLoad(429);
    propAddPreLoad(430);
}
typedef struct {
    int values[19];
} PscControls;

typedef struct {
    unsigned short preset;
    unsigned short flags;
    PscControls controls;
} PscConfig;

typedef struct {
    unsigned char pad0[24];
    PscConfig *cfg;
    PscControls controls;
} PscPlayer;

void playerSetControls(PscPlayer *p) {
    int preset = p->cfg ? p->cfg->preset : 2;
    switch (preset) {
    case 0:
        p->controls = p->cfg->controls;
        return;
    case 1:
        p->controls.values[1] = 8;
        p->controls.values[3] = 16;
        p->controls.values[7] = 4;
        p->controls.values[5] = 4096;
        p->controls.values[6] = 16384;
        p->controls.values[2] = 64;
        p->controls.values[8] = 8192;
        p->controls.values[9] = 0x8000;
        p->controls.values[0] = 2;
        p->controls.values[4] = 1;
        p->controls.values[10] = 1;
        p->controls.values[12] = 3;
        p->controls.values[14] = 1;
        p->controls.values[16] = 3;
        p->controls.values[11] = 0;
        p->controls.values[13] = 2;
        p->controls.values[15] = 0;
        p->controls.values[17] = 2;
        return;
    case 2:
        p->controls.values[1] = 8;
        p->controls.values[3] = 16;
        p->controls.values[7] = 4;
        p->controls.values[5] = 4096;
        p->controls.values[6] = 16384;
        p->controls.values[2] = 64;
        p->controls.values[8] = 8192;
        p->controls.values[9] = 0x8000;
        p->controls.values[0] = 2;
        p->controls.values[4] = 1;
        p->controls.values[10] = 3;
        p->controls.values[12] = 1;
        p->controls.values[14] = 1;
        p->controls.values[16] = 3;
        p->controls.values[11] = 0;
        p->controls.values[13] = 2;
        p->controls.values[15] = 0;
        p->controls.values[17] = 2;
        return;
    case 3:
        p->controls.values[1] = 4;
        p->controls.values[3] = 4096;
        p->controls.values[7] = 8;
        p->controls.values[5] = 16;
        p->controls.values[6] = 64;
        p->controls.values[2] = 0x8000;
        p->controls.values[8] = 32;
        p->controls.values[9] = 128;
        p->controls.values[0] = 1;
        p->controls.values[4] = 2;
        p->controls.values[10] = 3;
        p->controls.values[14] = 3;
        p->controls.values[12] = 1;
        p->controls.values[16] = 1;
        p->controls.values[11] = 2;
        p->controls.values[15] = 2;
        p->controls.values[13] = 0;
        p->controls.values[17] = 0;
        return;
    }
}
typedef struct {
    unsigned char pad0[292];
    int unk124;
    unsigned char pad128[340 - 296];
    int unk154;
    unsigned char pad158[820 - 344];
    void *unk334;
    unsigned char pad338[1820 - 824];
} PlayerPos;

extern PlayerPos *players;
extern int lvnumplayers;

typedef struct {
    int index;
    unsigned char pad4[20];
    PscConfig *prefs;
    unsigned char pad28[76];
    float height, minimum, eye, offset, rest, bob, phase, radius, speed;
    float origin[3], pos[3], up[3], dir[4][3];
    float pad224, axis[8], fov[4], turn[4];
    int mode;
    float drift[4], scale[3], delta[4];
    int state;
    float motion[6];
    unsigned char pad368[16];
    struct RestartProp *prop, *sky;
    int state392[4], right[4];
    unsigned char pad424[124];
    int clips[3];
    unsigned char pad560[40];
    int left[4];
    unsigned char pad616[124];
    int clips2[3];
    unsigned char pad752[40];
    int flags, room, unk800;
    float view[4];
    int (*targets)[3];
    int moving;
    float sway[7];
    unsigned char pad856[28];
    float previous[3];
    int roomA, roomB, cam, unk908;
    unsigned char pad912[848];
    float rotation[3];
    int unk1772;
    float tilt[4];
    unsigned char tail[28];
} RestartPlayer;
typedef struct RestartProp {
    int pad[3], id;
    unsigned int flags;
    int pad20[3];
    void *ob;
    int pad36[3];
    float pos[3];
    int pad60[73];
    int *chr;
    RestartPlayer *player;
    int pad360[40];
    float scale;
    int pad524[3];
    struct RestartProp *marker;
} RestartProp;
typedef struct {
#ifdef VERSION_US_1_1
    int pad[6];
#else
    int pad[5];
#endif
    float height, minimum, eye, radius, speed;
    int pad40;
} RestartDef;
extern RestartPlayer *restartPlayers __asm__("players");
extern RestartPlayer *restartCurrent __asm__("currentplayer");
extern PscConfig demoPrefs __asm__("demoplayer_prefs.129");
extern RestartDef restartDefs[] __asm__("chrs");
extern int teamdata[][2], charcolours[], bosscammode, bosscampropnum;
extern const char playerThirdPerson[];
void playerprefsNew(PscConfig *);
unsigned char *demoGetHeader(void);
RestartProp *chrNew(int, int, int, int, float, float, float, float, int, int);
void obInstSetAnim(void *, int, float);
RestartProp *propNew(int, float, float, float, float);
void restartAmmo(int *) __asm__("chrResetAmmo");
void playerClearGuns(PlayerPos *);
void playerAutoAimRestart(void);
int bossCheckParm(const char *);
void camSetMode(int);
int propGetNum(int);

typedef char sizeCheck[sizeof(RestartPlayer)==1820 ? 1 : -1];
typedef struct { unsigned char pad[35], teams[4], more[33]; int mode, field, flags; } RestartParms;
extern RestartParms restartParms __asm__("curgameparms");
typedef struct { int pad[67]; int a,b; int tail[19]; } RestartHud;
extern void *restartCases[];

void playerRestart(void) {
    int i, j;
    for (i = 0; i < lvnumplayers; i++) {
        RestartPlayer *p = &restartPlayers[i];
        int *c;
        register RestartProp *prop asm("$2");
        int model, sky, team;
        RestartDef *def;
        restartCurrent = 0;
        p->index = i;
        playerSetWindow((PlayerWin *)p);
        if (lvlevelnum >= 101 && lvlevelnum <= 105) {
            p->height = 0;
            p->prop = 0;
            p->sky = 0;
            p->right[3] = 0;
            p->clips[0] = 0;
            p->clips[1] = 0;
            p->left[3] = 0;
            p->clips2[0] = 0;
            p->clips2[1] = 0;
            p->minimum = 0;
            p->eye = 0;
            p->offset = 0;
            p->rest = 0;
            p->bob = 0;
            p->radius = 0;
            p->speed = 0;
            p->origin[0] = 0;
            p->origin[1] = 0;
            p->origin[2] = 0;
            p->pos[0] = p->height;
            p->pos[1] = p->height;
            p->pos[2] = p->height;
            p->motion[0] = p->height;
            p->motion[1] = p->height;
            p->motion[2] = p->height;
            p->motion[3] = p->height;
            p->motion[4] = p->height;
            p->motion[5] = p->height;
            p->prefs = 0;
        } else {
            register int hudBase asm("$21");
            if (restartParms.flags & 0x2000) {
                playerprefsNew(&demoPrefs);
                demoPrefs.preset = 2;
                demoPrefs.flags &= ~0x50;
                p->prefs = &demoPrefs;
                ((int *)p->prefs)[21] = *((demoGetHeader() + i) + 21);
            } else {
                signonGet(i);
                p->prefs = (PscConfig *)((char *)&signonarray[signonGet(i)] + 32);
            }
            playerSetControls((PscPlayer *)p);
            model = (restartParms.flags & 32) ? restartParms.pad[21] : ((int *)p->prefs)[21];
            def = &restartDefs[model];
            prop = chrNew(model, model, 0, i, 0, 0, 0, 180, -1, 1);
            prop->id = 1;
            prop->flags |= ((0x1000000u << lvnumplayers) - 1) & 0xf000000;
            p->prop = prop;
            prop->player = p;
            obInstSetAnim(prop->ob, 4, 2);
            p->height = def->height;
            p->minimum = def->minimum;
            p->eye = def->eye;
            p->bob = 0;
            p->rest = p->offset = p->height - p->eye;
            p->radius = def->radius;
            p->speed = def->speed;
            p->tilt[0] = 0;
            p->tilt[1] = 0;
            sky = lvGetSkyPropNum();
            if (sky >= 0) {
                prop = propNew(sky, 0, 0, 0, 0);
                prop->id = p->index + 205;
                p->sky = prop;
                prop->flags |= 0x40000000;
            } else
                p->sky = 0;
            {
                RestartProp *owner = p->prop;
                register int ammo asm("$3");
                __asm__("lui %0,%%hi(hudparms)\n\tli %1,32" : "=r"(hudBase), "=r"(ammo) : "r"(owner));
                c = owner->chr;
                {
                    register int *dst asm("$2") = c + 154;
                    do {
                        *dst-- = 0;
                    } while (--ammo >= 0);
                }
            }
            c[65] = 0;
            restartAmmo(c);
            {
                register int arg asm("$4") = i;
                c[64] = 0;
                p->prop->scale = 1;
                __asm__("" : : "m"(p->prop->scale));
                __asm__("" : "+r"(arg));
                c[3] = 0;
                c[7] = 0;
                {
                    int slot = signonGet(arg);
                    register int stride asm("$4") = sizeof(PlayerSignon);
                    register int off asm("$2");
                    register PlayerSignon *who asm("$4");
                    register int mode asm("$5");
                    *(volatile int *)&c[1132] = 0;
                    __asm__(".set push\n\t.set arch=r5900\n\tmult %0,%1,%2\n\t.set pop"
                            : "=r"(off)
                            : "r"(slot), "r"(stride));
                    __asm__("" : "+r"(off));
                    {
                        register RestartParms *parms asm("$3") = &restartParms;
                        __asm__("" : : "r"(parms), "r"(off));
                        mode = parms->mode;
                    }
                    who = (PlayerSignon *)((char *)signonarray + off);
                    {
                        unsigned int index = mode - 1;
                        __asm__("" : : "i"(&&forced), "i"(&&selected), "i"(&&optional));
                        c[4] = (int)who;
                        if (index < 7) goto *restartCases[index];
                        goto assigned;
                    }
                /* These labels follow the original mode table. */
                forced:
                    c[6] = 1;
                    c[5] = (teamdata - 1)[1][1];
                    goto assigned;
                selected: {
                    int team;
                    register int *entry asm("$2");
                    team = restartParms.teams[i];
                    c[6] = team;
                    entry = (teamdata - 1)[team];
                    c[5] = entry[1];
                }
                    goto assigned;
                optional:
                    if (restartParms.flags & 1) {
                        {
                            int team;
                            register int *entry asm("$2");
                            team = restartParms.teams[i];
                            c[6] = team;
                            entry = (teamdata - 1)[team];
                            c[5] = entry[1];
                        }
                    } else {
                        c[6] = i + 1;
                        c[5] = charcolours[i];
                    }
                assigned:;
                }
            }
            if (restartParms.flags & 1) {
                RestartProp *label;
                int marker = -1;
                switch (c[6]) {
                case 1:
                    marker = 427;
                    break;
                case 2:
                    marker = 429;
                    break;
                case 3:
                    marker = 428;
                    break;
                case 4:
                    marker = 430;
                    break;
                }
                label = propNew(marker, p->prop->pos[0], p->prop->pos[1] + 1.8f, p->prop->pos[2], 0);
                switch (i) {
                case 0:
                    label->flags &= ~0x1000000;
                    break;
                case 1:
                    label->flags &= ~0x2000000;
                    break;
                case 2:
                    label->flags &= ~0x4000000;
                    break;
                case 3:
                    label->flags &= ~0x8000000;
                    break;
                }
                label->flags |= 0x40000000;
                {
                    RestartProp *owner = p->prop;
                    owner->marker = label;
                    label->id = owner->id;
                }
            }
            {
                register RestartHud *table asm("$5");
                register int offset asm("$2") = i * sizeof(RestartHud);
                RestartHud *hud;
                register int empty asm("$3") = -1;
                __asm__("addiu %0,%1,%%lo(hudparms)" : "=r"(table) : "r"(hudBase));
                __asm__("" : : "r"(empty));
                p->right[3] = 0;
                c[83] = 0;
                p->clips[0] = 0;
                __asm__("addu %0,%1,%2" : "=r"(hud) : "r"(offset), "r"(table), "m"(p->clips[0]));
                p->clips[1] = 0;
                hud->b = hud->a = 0;
                ((int *)p)[5] = 0;
                c[67] = empty;
            }
            p->right[2] = -1;
            p->right[0] = 0;
            p->clips[2] = 0;
            p->left[3] = 0;
            c[94] = -1;
            c[110] = 0;
            p->right[1] = 0;
            p->left[0] = 0;
            p->left[1] = 0;
            p->clips2[2] = 0;
            p->clips2[0] = 0;
            p->clips2[1] = 0;
            p->left[2] = -1;
            playerClearGuns((PlayerPos *)p);
            p->flags = 0;
            p->unk908 = 0;
            c[1130] = 0;
            p->view[0] = 0;
            p->view[1] = 0;
            p->view[2] = 0;
            p->view[3] = 0;
            __asm__("" : : "m"(c[1130]));
            c[1129] = 0;
            __asm__("" : : "m"(c[1129]));
            c[1131] = 0;
        }
        p->state392[0] = 0;
        p->state392[1] = 0;
        p->state392[2] = 0;
        p->state392[3] = 0;
        p->up[0] = 0;
        p->up[1] = 1;
        p->up[2] = 0;
        p->axis[0] = 0;
        p->axis[1] = 1;
        p->axis[2] = 0;
        p->axis[3] = 1;
        p->axis[4] = 0;
        p->axis[5] = 0;
        p->axis[6] = 1;
        p->axis[7] = 1;
        p->fov[0] = 60;
        p->fov[1] = 60;
        p->fov[2] = 60;
        p->fov[3] = 60;
        p->turn[0] = 0;
        p->turn[1] = 0;
        p->turn[2] = 0;
        p->turn[3] = 0;
        p->drift[0] = 0;
        p->drift[1] = 0;
        p->drift[2] = 0;
        p->drift[3] = 0;
        if (p->prop) {
            p->prop->chr[170] = -1;
            p->prop->chr[716] = 0;
        }
        p->scale[1] = 1.3f;
        p->scale[2] = 1;
        p->scale[0] = 1;
        p->delta[2] = 0;
        p->delta[3] = 0;
        p->delta[0] = 0;
        p->delta[1] = 0;
        p->dir[0][0] = 0;
        p->dir[0][1] = 0;
        p->dir[1][0] = 0;
        p->dir[1][1] = 0;
        p->dir[2][0] = 0;
        p->dir[2][1] = 0;
        p->dir[3][0] = 0;
        p->dir[3][1] = 0;
        p->dir[0][2] = 1;
        p->dir[1][2] = 1;
        p->dir[2][2] = 1;
        p->dir[3][2] = 1;
        p->tilt[2] = 0;
        p->tilt[3] = 0;
        p->sway[0] = 0;
        p->sway[1] = 0;
        p->sway[2] = 0;
        p->sway[3] = 0;
        p->sway[4] = 0;
        p->sway[6] = 0;
        p->sway[5] = 1;
        p->moving = 0;
        for (j = 107; j >= 0; j--)
            p->targets[j][0] = 0;
        p->previous[0] = p->pos[0];
        p->previous[1] = p->pos[1];
        p->previous[2] = p->pos[2];
        p->roomB = p->roomA = p->room;
        p->cam = 0;
        p->phase = 0;
        if (bossCheckParm(playerThirdPerson))
            camSetMode(1);
        else if (bosscammode) {
            camSetMode(bosscammode);
            p->cam = propGetNum(bosscampropnum);
        }
        p->rotation[0] = 0;
        p->rotation[1] = 0;
        p->rotation[2] = 0;
    }
    restartCurrent = restartPlayers;
    playerAutoAimRestart();
}

void playerReset(void) {
    int i;
    players = memAlloc((lvnumplayers * 1820 + 15) & 0xfffffff0, 1);
    for (i = 0; i < lvnumplayers; i++) {
        PlayerPos *p = &players[i];
        p->unk334 = memAlloc(1296, 1);
    }
    playerRestart();
}
typedef struct {
    unsigned char pad0[260];
    int combo;
    unsigned char pad108[8];
    int leftclip[15];
    unsigned char pad140[48];
    int rightclip[15];
} PlayerClearChr;

typedef struct {
    unsigned char pad0[352];
    PlayerClearChr *chr;
} PlayerClearProp;

typedef struct {
    unsigned char pad0[384];
    PlayerClearProp *prop;
    unsigned char pad184[20];
    int leftstate;
    unsigned char pad19c[8];
    void *leftgun;
    unsigned char pad1a8[124];
    void *leftsub1;
    void *leftsub2;
    unsigned char pad22c[44];
    int rightstate;
    unsigned char pad25c[8];
    void *rightgun;
    unsigned char pad268[124];
    void *rightsub1;
    void *rightsub2;
} PlayerClear;

void playerClearGuns(PlayerPos *player) {
    PlayerClear *p = (PlayerClear *)player;
    PlayerClearChr *chr = p->prop->chr;
    if (p->leftgun != 0) {
        if (p->leftsub1 != 0) {
            propDelete(p->leftsub1);
            p->leftsub1 = 0;
        }
        if (p->leftsub2 != 0) {
            propDelete(p->leftsub2);
            p->leftsub2 = 0;
        }
        propDelete(p->leftgun);
        p->leftgun = 0;
    }
    if (p->rightgun != 0) {
        if (p->rightsub1 != 0) {
            propDelete(p->rightsub1);
            p->rightsub1 = 0;
        }
        if (p->rightsub2 != 0) {
            propDelete(p->rightsub2);
            p->rightsub2 = 0;
        }
        propDelete(p->rightgun);
        p->rightgun = 0;
    }
    p->rightstate = 0;
    p->leftstate = 0;
    chr->combo = 0;
    memset(chr->leftclip, 0, sizeof(chr->leftclip));
    memset(chr->rightclip, 0, sizeof(chr->rightclip));
}

void playerDirtyPosReset(void) {
    int i;
    for (i = 0; i < lvnumplayers; i++) {
        PlayerPos *p = &players[i];
        playerSetStartPos(p);
        p->unk124 = 1;
        p->unk154 = 1;
    }
}
typedef struct {
#ifdef VERSION_US_1_1
    unsigned char pad0[32];
#else
    unsigned char pad0[28];
#endif
    float eyeheight;
#ifdef VERSION_US_1_1
    unsigned char pad24[12];
#else
    unsigned char pad20[12];
#endif
} PrChrDef;

typedef struct {
    unsigned char pad0[104];
    float pos1[3];
    float pos2[3];
    float vel[3];
} PrOb;

typedef struct {
    unsigned char pad0[16];
    unsigned int flags;
    unsigned char pad14[12];
    PrOb *ob;
    unsigned char pad24[16];
    float y;
} PrProp;

typedef struct {
    unsigned char pad0[4];
    short def;
    unsigned char pad6[2894];
    float unkb54;
} PrChr;

typedef struct {
    int unk0;
    unsigned char pad4[8];
} PrTarget;

typedef struct {
    int index;
    unsigned char pad4[16];
    int flags;
    unsigned char pad18[88];
    float eyeheight;
    unsigned char pad74[12];
    float unk80;
    unsigned char pad84[8];
    float pos[3];
    unsigned char pad98[108];
    float fov0;
    float fov1;
    float fov2;
    float fov3;
    unsigned char pad114[20];
    int unk128;
    unsigned char pad12c[84];
    PrProp *prop;
    unsigned char pad184[416];
    float unk324[4];
    PrTarget *targets;
    unsigned char pad338[56];
    float unk370;
    float unk374[3];
    unsigned char pad380[880];
    float unk6f0[2];
} PrPlayer;

typedef struct {
    unsigned char pad0[268];
    int unk10c;
    int unk110;
    unsigned char pad114[76];
} PrHud;

extern PrPlayer *prPlayer __asm__("currentplayer");
extern PrHud prHud[] __asm__("hudparms");
extern PrChrDef chrs[];
extern int numactivechars;
extern const char playerThirdPerson[];
void chrRespawn(PrChr *chr);
void chrResetAmmo(PrChr *chr);
void chrClearGunsPr(PrChr *chr) __asm__("chrClearGuns");
void playerClearGunsPr(PrPlayer *p) __asm__("playerClearGuns");
void playerSetStartPosPr(PrPlayer *p) __asm__("playerSetStartPos");
int bossCheckParm(const char *s);
void setAnimPr(PrProp *p, int anim, float f1, float f2) __asm__("setAnim");



void camSetMode(int mode);

void playerRespawn(void) {
    PrChr *chr;
    float y;
    int i;
    prPlayer->unk128 = 0;
    chr = (PrChr *)((PrProp **)prPlayer->prop)[88];
    (prPlayer->index + prHud)->unk10c = 0;
    (prPlayer->index + prHud)->unk110 = 0;
    chrRespawn(chr);
    prPlayer->prop->flags |= 0x121;
    prPlayer->flags &= ~3;
    prPlayer->eyeheight = chrs[chr->def].eyeheight;
    chrResetAmmo(chr);
    if (!bossCheckParm(playerThirdPerson)) {
        camSetMode(0);
    } else {
        camSetMode(1);
    }
    chrClearGunsPr(chr);
    playerClearGunsPr(prPlayer);
    playerSetStartPosPr(prPlayer);
    prPlayer->unk324[0] = 0;
    prPlayer->unk324[1] = 0;
    prPlayer->unk324[2] = 0;
    prPlayer->unk324[3] = 0;
    for (i = 0; i < lvnumplayers + numactivechars; i++) {
        prPlayer->targets[i].unk0 = 0;
    }
    prPlayer->fov0 = 60.0f;
    prPlayer->fov1 = 60.0f;
    prPlayer->fov2 = 60.0f;
    prPlayer->fov3 = 60.0f;
    y = prPlayer->prop->y;
    setAnimPr(prPlayer->prop, 3, 0.0f, 2.0f);
    setAnimPr(prPlayer->prop, 3, 0.0f, 2.0f);
    prPlayer->prop->y = y;
    prPlayer->prop->ob->vel[0] = 0.0f;
    prPlayer->prop->ob->vel[1] = 0.0f;
    prPlayer->prop->ob->vel[2] = 0.0f;
    prPlayer->prop->ob->pos1[0] = prPlayer->pos[0];
    prPlayer->prop->ob->pos1[1] = prPlayer->pos[1];
    prPlayer->prop->ob->pos1[2] = prPlayer->pos[2];
    prPlayer->prop->ob->pos2[0] = prPlayer->pos[0];
    prPlayer->prop->ob->pos2[1] = prPlayer->pos[1];
    prPlayer->prop->ob->pos2[2] = prPlayer->pos[2];
    prPlayer->unk6f0[0] = 0.0f;
    prPlayer->unk6f0[1] = 0.0f;
    prPlayer->unk80 = 0.0f;
    if (curgameparms[18] == 7) {
        chr->unkb54 = 0.0f;
    }
    prPlayer->unk374[0] = prPlayer->pos[0];
    prPlayer->unk374[1] = prPlayer->pos[1];
    prPlayer->unk374[2] = prPlayer->pos[2];
    prPlayer->unk370 = 0.0f;
}
typedef struct PlayerDieProp PlayerDieProp;

typedef struct {
    int index;
    unsigned char pad4[12];
    const char *name;
    unsigned char pad14[236];
    PlayerDieProp *killer;
    unsigned char pad104[2708 - 260];
    int deathFlags;
    unsigned char pada98[4520 - 2712];
    void *spawnfx;
} PlayerDieChr;

struct PlayerDieProp {
    unsigned char pad0[8];
    int type;
    unsigned char padc[20];
    void *object;
    unsigned char pad24[316];
    PlayerDieChr *chr;
};

typedef struct {
    int index;
    unsigned char pad4[16];
    int flags;
    unsigned char pad18[272];
    int unk128;
    unsigned char pad12c[84];
    PlayerDieProp *prop;
} PlayerDie;

extern const char playerDeathFormat[];
#ifndef VERSION_US_1_1
extern int cur_language;
extern const char **languages[];
#endif
char *vafmt(const char *format, ...);
void playerMessage(PlayerWin *player, const unsigned char *message);
void hudMessage(int player, const char *message);

void playerDeathMessage(PlayerDie *player) {
    PlayerDieChr *victim = player->prop->chr;
    PlayerDieProp *killer = victim->killer;

    if (killer != 0 && killer->type == 8) {
        PlayerDieChr *attacker = killer->chr;
        if (attacker->index != victim->index) {
#ifdef VERSION_US_1_1
            char *message = vafmt(playerDeathFormat, attacker->name);
#else
            char *message = vafmt(playerDeathFormat, languages[cur_language][1141], attacker->name);
#endif
            playerMessage((PlayerWin *)player, (const unsigned char *)message);
        } else {
            playerMessage((PlayerWin *)player, 0);
        }
        hudMessage(player->prop->chr->index, 0);
    }
}

void specialfxFreePtr(void *p);
void StatsKillMade(PlayerDieChr *killer, PlayerDieChr *victim);
void playerOnGroundDie(PlayerDie *p, int a1, int a2, int a3, int a4, int a5);

void playerDie(PlayerDie *p, PlayerDieProp *killer, int a1, int a2, int a3, int a4, int a5) {
    PlayerDieChr *chr = p->prop->chr;
    if (chr->spawnfx != 0) {
        specialfxFreePtr(chr->spawnfx);
        chr->spawnfx = 0;
    }
    StatsKillMade((killer != 0 && killer->type == 8) ? killer->chr : 0, p->prop->chr);
    if (p->unk128 != 2) {
        playerOnGroundDie(p, a1, a2, a3, a4, a5);
    }
}
void obInstResetOverride(void *object);
void chrSelectDeathAnim(PlayerDieProp *prop, int a1, int a2, int a3, int a4, int a5);
void chrClearGuns(PlayerDieChr *chr);
void camSetMode(int mode);
void ingamemenuStart(int player);

void playerOnGroundDie(PlayerDie *p, int a1, int a2, int a3, int a4, int a5) {
    p->unk128 = 4;
    p->flags &= ~0x20;
    obInstResetOverride(p->prop->object);
    chrSelectDeathAnim(p->prop, a1, a2, a3, a4, a5);
    p->prop->chr->deathFlags = 0x20;
    playerDeathMessage(p);
    chrClearGuns(p->prop->chr);
    playerClearGuns((PlayerPos *)p);
    camSetMode(7);
    if (curgameparms[18] == 7) {
        ingamemenuStart(p->index);
    }
}
typedef struct {
    char message[256];
    unsigned char pad100[16];
    int messageTimer;
    unsigned char pad114[76];
} PlayerHud;

extern PlayerHud hudparms[];

void playerMessage(PlayerWin *player, const unsigned char *message) {
    if (message == 0) {
        (player->index + hudparms)->messageTimer = 0;
    } else {
        int length = 0;
        while (message[length] != '\0') {
            length++;
        }
        memcpy(hudparms[player->index].message, message, length > 255 ? 256 : length + 1);
        hudparms[player->index].message[255] = '\0';
#ifdef VERSION_EU
        hudparms[player->index].messageTimer = 150;
#else
        hudparms[player->index].messageTimer = 180;
#endif
    }
}
void playerAutoAimRestart(void) {
#ifndef VERSION_US_1_1
    autoaimskipframes = 0;
#endif
    nexttestfrom = 0;
    nexttestto = 0;
}
float sqrtf(float x);

void playerAutoAimCalc(float *a, float *dir, float *out) {
    float n[3];
    float len = sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
    float inv;
    out[2] = len;
    inv = 1.0f / len;
    n[0] = dir[0] * inv;
    n[1] = dir[1] * inv;
    n[2] = dir[2] * inv;
    out[1] = a[0] * n[0] + a[1] * n[1] + a[2] * n[2];
}
typedef struct {
    unsigned char pad0[20];
    int unk14;
} AaModel;

typedef struct {
    unsigned char pad0[4];
    float (*mtx)[16];
    unsigned char pad8[84];
    AaModel *model;
} AaObj;

typedef struct {
    unsigned char pad0[24];
    int team;
} AaPChr;

typedef struct {
    unsigned char pad0[16];
    unsigned int flags;
    unsigned char pad14[12];
    AaObj *obj;
    unsigned char pad24[12];
    float x;
    float y;
    float z;
    unsigned char pad3c[16];
    float angle;
    unsigned char pad50[272];
    AaPChr *chr;
} AaProp;

typedef struct {
    int unk0;
    float unk4;
    float unk8;
} AaTarget;

typedef struct {
    unsigned char pad0[152];
    float pos[3];
    unsigned char pada4[24];
    float aim[3];
    unsigned char padc8[184];
    AaProp *prop;
    unsigned char pad184[408];
    int room;
    unsigned char pad320[20];
    AaTarget *targets;
    unsigned char pad338[996];
} AaPlayer;

typedef struct {
    unsigned char pad0[24];
    int team;
    unsigned char pad1c[2676];
    int flags;
    unsigned char pada94[8];
    int unka9c;
    unsigned char padaa0[56];
    int target;
    unsigned char padadc[240];
    AaProp *prop;
    unsigned char padbd0[1600];
} AaChr;

typedef struct {
    unsigned char pad0[8];
    int unk8;
} AaHit;

typedef struct {
    unsigned char pad0[296];
    int state;
} AaCur;

extern AaPlayer *aaPlayers __asm__("players");
extern AaChr *aaChrs __asm__("chrinfo");
extern AaCur *aaCur __asm__("currentplayer");
void matrixTransRotY(float *m, float x, float y, float z, float ang);
void sceVu0MulMatrix(float *dst, float *a, float *b);
AaHit *aaLineTest(int room, float *start, float *dir, int type, float *o1, float *o2, float *o3, int flags, int a8, int a9) __asm__("bgLineTest");

void playerAutoAimTick(void) {
    int found = 0;
    int count = 0;
    AaPlayer *p;
    AaChr *c;
    AaTarget *t;
    AaProp *prop;
    AaHit *r;
    float m1[4][4];
    float m2[4][4];
    float pos[3];
    float dir[3];
#ifndef VERSION_US_1_1
    autoaimskipframes++;
    if (autoaimskipframes & 3) {
        return;
    }
#endif
    while (!found && count < lvnumplayers * (lvnumplayers + numactivechars)) {
        count++;
        nexttestto++;
        if (nexttestto >= lvnumplayers + numactivechars) {
            nexttestto = 0;
            nexttestfrom++;
            if (nexttestfrom >= lvnumplayers) {
                nexttestfrom = 0;
            }
        }
        if (nexttestfrom == nexttestto) {
            continue;
        }
        p = &aaPlayers[nexttestfrom];
        c = &aaChrs[nexttestto];
        t = &p->targets[nexttestto];
        prop = c->prop;
        t->unk0 = 0;
#ifdef VERSION_US_1_1
        if (p->prop->chr->team == c->team) {
            return;
        }
        if (nexttestto >= lvnumplayers) {
            if (c->unka9c == 0 || (prop->flags & 0x80) || !(prop->flags & 0x0f000000) || (prop->flags & 0x100)) {
                return;
            }
        }
#else
        if (p->prop->chr->team == c->team) {
            continue;
        }
        if (nexttestto >= lvnumplayers) {
            if (c->unka9c == 0 || c->unka9c == 8192 || (prop->flags & 0x80) || !(prop->flags & 0x0f000000) || (prop->flags & 0x100)) {
                continue;
            }
        }
#endif
        matrixTransRotY(m1[0], prop->x, prop->y, prop->z, prop->angle * 3.1415927f / 180.0f);
        sceVu0MulMatrix(m2[0], m1[0], c->prop->obj->mtx[c->prop->obj->model->unk14]);
        pos[0] = m2[3][0];
        pos[1] = m2[3][1] - 0.15f;
        pos[2] = m2[3][2];
        dir[0] = pos[0] - p->pos[0];
        dir[1] = pos[1] - p->pos[1];
        dir[2] = pos[2] - p->pos[2];
        playerAutoAimCalc(p->aim, dir, (float *)t);
        if (t->unk4 > 0.5f) {
            r = aaLineTest(p->room, p->pos, dir, 0, 0, 0, 0, 120, 1, 0);
            found = 1;
            if (r == 0) {
                if (aaChrs[nexttestto].team != aaChrs[nexttestfrom].team && aaCur->state != 4) {
                    aaChrs[nexttestto].target = nexttestfrom;
                }
                t->unk0 = 1;
            } else if (r->unk8 == 2) {
                aaChrs[nexttestto].target = -1;
                aaChrs[nexttestto].flags |= 8;

            }
        } else {
            aaChrs[nexttestto].target = -1;
            aaChrs[nexttestto].flags |= 8;

        }
    }
}
typedef struct {
    unsigned char pad[2708];
    int flags, unknown, state;
    unsigned char pad2720[300];
    AaProp *prop;
    unsigned char pad3024[1600];
} ViewChr;
extern ViewChr *viewChrs __asm__("chrinfo");

typedef struct {
    unsigned char pad[256];
    AaProp *focus;
} ViewActor;

typedef struct {
    int index;
    unsigned char pad4[100];
    float height, minimum, eye, offset, pad120, bob;
    unsigned char pad128[12];
    float origin[3], pos[3], pad164[6], aim[3];
    unsigned char pad200[184];
    AaProp *prop;
    unsigned char pad388[408];
    int room;
    unsigned char pad800[992];
    int timer;
#ifdef VERSION_US_1_1
    float goal[3], dir[3];
#else
    float dir[3];
    int scanning;
    AaProp *best;
    float dot;
#endif
} ViewPlayer;

extern int ipblur[], updateframesi;
extern ViewPlayer *viewPlayer __asm__("currentplayer");
extern float viewMin[];
__asm__(".set viewMin, nexttestto + 4");
#ifdef VERSION_EU
#define VIEW_DELAY 20.0f
#define VIEW_STEP 0.07f
#elif defined(VERSION_US_1_1)
#define VIEW_DELAY 30.0f
#define VIEW_STEP (3.5f / 60.0f)
#else
#define VIEW_DELAY 24.0f
#define VIEW_STEP (3.5f / 60.0f)
#endif
#define VIEW_ZERO(a) ((a)[0] == 0 && (a)[1] == 0 && (a)[2] == 0)
#define VIEW_NORM(a) { \
    float inv = 1.0f / sqrtf((a)[0]*(a)[0] + (a)[1]*(a)[1] + (a)[2]*(a)[2]); \
    (a)[0] *= inv; (a)[1] *= inv; (a)[2] *= inv; \
}
#define VIEW_COPY(a,b) { (a)[0] = (b)[0]; (a)[1] = (b)[1]; (a)[2] = (b)[2]; }
#define VIEW_DELTA(a,p) { \
    (a)[0] = (p)->x - viewPlayer->pos[0]; \
    (a)[1] = (p)->y + 1.5f - viewPlayer->pos[1]; \
    (a)[2] = (p)->z - viewPlayer->pos[2]; \
}

void playerDeathView(void) {
    AaProp *self;
    register ViewActor *actor asm("$19");
    int scan = 0, i;
#ifndef VERSION_US_1_1
    int tracking = 0;
    float goal[3];
#define VIEW_GOAL goal
#else
#define VIEW_GOAL viewPlayer->goal
#endif
    float delta[3], unit[3];
    self = viewPlayer->prop;
    actor = (ViewActor *)self->chr;
    ipblur[viewPlayer->index] = 0;
    viewPlayer->eye += (viewPlayer->height - viewPlayer->eye) / 35.0f;
    if (viewPlayer->height + viewPlayer->bob - viewPlayer->eye < viewPlayer->minimum)
        viewPlayer->eye = viewPlayer->height + viewPlayer->bob - viewPlayer->minimum;
    viewPlayer->pos[0] = viewPlayer->origin[0];
    viewPlayer->pos[1] = viewPlayer->origin[1] + viewPlayer->offset + viewPlayer->bob;
    viewPlayer->pos[2] = viewPlayer->origin[2];
#ifndef VERSION_US_1_1
    if (!viewPlayer->scanning)
#endif
        viewPlayer->timer += updateframesi;
    if (actor->focus) {
        if (actor->focus == self) {
#ifdef VERSION_US_1_1
            VIEW_COPY(VIEW_GOAL, viewPlayer->dir);
#else
            if (!viewPlayer->scanning)
#endif
            if (viewPlayer->timer > VIEW_DELAY) {
                viewPlayer->timer = 0;
                scan = 1;
            }
        } else {
            VIEW_DELTA(delta, actor->focus);
            if (!VIEW_ZERO(delta)) {
                VIEW_COPY(VIEW_GOAL, delta);
#ifndef VERSION_US_1_1
                tracking = 1;
                if (!viewPlayer->scanning)
#endif
                if (viewPlayer->timer > VIEW_DELAY) {
                    viewPlayer->timer = 0;
                    if (((ViewChr *)actor->focus->chr)->flags & 32) scan = 1;
                    else if (aaLineTest(viewPlayer->room, viewPlayer->pos, VIEW_GOAL, 0, 0, 0, 0, -3, 0, 0)) scan = 1;
                }
            }
        }
    }
#ifdef VERSION_US_1_1
    if (scan) {
        AaProp *best = 0;
        float bestDot = viewMin[0];
        viewPlayer->timer = 0;
        VIEW_NORM(viewPlayer->dir);
#else
    if (scan) {
        viewPlayer->scanning = 1;
        viewPlayer->dot = viewMin[0];
        viewPlayer->timer = 0;
        viewPlayer->best = 0;
    }
    if (viewPlayer->scanning) {
#define best viewPlayer->best
#define bestDot viewPlayer->dot
#endif
        for (i = 0; i < numactivechars + lvnumplayers; i++) {
            ViewChr *candidate;
            AaProp *prop;
            float dot;
#ifndef VERSION_US_1_1
            if ((i & 7) != viewPlayer->timer) continue;
#endif
            candidate = viewChrs + i;
            if ((candidate->flags & 32) || (candidate->state & 0x2010) || !candidate->state) continue;
            prop = candidate->prop;
            unit[0] = delta[0] = prop->x - viewPlayer->pos[0];
            unit[1] = delta[1] = prop->y + 1.5f - viewPlayer->pos[1];
            unit[2] = delta[2] = prop->z - viewPlayer->pos[2];
            VIEW_NORM(unit);
            dot = viewPlayer->dir[0] * unit[0] + viewPlayer->dir[1] * unit[1] + viewPlayer->dir[2] * unit[2];
            if (dot > bestDot && !aaLineTest(viewPlayer->room, viewPlayer->pos, delta, 0, 0, 0, 0, -3, 0, 0)) {
                bestDot = dot;
                best = prop;
            }
        }
#ifdef VERSION_US_1_1
        if (best) actor->focus = best;
#else
        if (++viewPlayer->timer >= 8) {
            viewPlayer->timer = 0;
            viewPlayer->scanning = 0;
            if (best) actor->focus = best;
        }
#undef best
#undef bestDot
#endif
    }
#ifdef VERSION_US_1_1
    if (!VIEW_ZERO(viewPlayer->dir) && !VIEW_ZERO(VIEW_GOAL))
#else
    if (tracking)
#endif
    for (i = 0; i < updateframesi; i++) {
        float x, y, z, step;
#ifdef VERSION_US_1_1
        VIEW_NORM(viewPlayer->dir);
#endif
        VIEW_NORM(VIEW_GOAL);
        x = VIEW_GOAL[0] - viewPlayer->dir[0];
        if (!(x >= 0)) x = -x;
        y = VIEW_GOAL[1] - viewPlayer->dir[1];
        if (!(y >= 0)) y = -y;
        z = VIEW_GOAL[2] - viewPlayer->dir[2];
        if (!(z >= 0)) z = -z;
        if (x > y && x > z) { if (x * VIEW_STEP > 0.1f) step = 0.1f / x; else step = VIEW_STEP; }
        else if (y > x && y > z) { if (y * VIEW_STEP > 0.1f) step = 0.1f / y; else step = VIEW_STEP; }
        else { if (z * VIEW_STEP > 0.1f) step = 0.1f / z; else step = VIEW_STEP; }
        viewPlayer->dir[0] += step * (VIEW_GOAL[0] - viewPlayer->dir[0]);
        viewPlayer->dir[1] += step * (VIEW_GOAL[1] - viewPlayer->dir[1]);
        viewPlayer->dir[2] += step * (VIEW_GOAL[2] - viewPlayer->dir[2]);
#ifndef VERSION_US_1_1
        if (!VIEW_ZERO(viewPlayer->dir)) VIEW_NORM(viewPlayer->dir);
#endif
    }
    VIEW_COPY(viewPlayer->aim, viewPlayer->dir);
}
#undef VIEW_GOAL
#undef VIEW_NORM
#undef VIEW_DELTA
#undef VIEW_ZERO
#undef VIEW_COPY
#undef VIEW_DELAY
#undef VIEW_STEP

#ifdef VERSION_EU
__asm__(".include \"asm/data/player/player.c.0/lit4.002c_012c.s\"");
#else
__asm__(".include \"asm/data/player/player.c.0/lit4.002c_0124.s\"");
#endif
__asm__(".include \"asm/fn/playerTick.s\"");
void playerFrustrumGfx(void) {
}

void playerHitPosGfx(void) {
}

typedef struct {
    unsigned char pad0[80];
    float x;
    float y;
    unsigned char pad58[344 - 88];
    int animslot;
} TestProp;

typedef struct {
    int pad;
    unsigned char pad4[32];
    int but1;
    int but2;
    unsigned char pad2c[276 - 44];
    float val;
    unsigned char pad118[384 - 280];
    TestProp *prop;
} TestPlayer;

extern TestPlayer *currentplayer;
extern int playanim;
int joyNewBut(int pad);
int curAnim(TestProp *p, int anim);
void setAnim(TestProp *p, int anim, float f1, float f2);

void testanims(void) {
    TestProp *p = currentplayer->prop;
    if (joyNewBut(currentplayer->pad) & currentplayer->but1) {
        playanim++;
        if (playanim >= 443) {
            playanim = 223;
        }
    }
    if (joyNewBut(currentplayer->pad) & currentplayer->but2) {
        p->animslot++;
        if (p->animslot >= 10) {
            p->animslot = 0;
        }
    }
    if (!curAnim(p, playanim)) {
        setAnim(p, playanim, 0.0f, 1.0f);
    }
    p->x = currentplayer->val;
    p->y = currentplayer->val;
}

double fabs(double);
typedef struct {
    int pad[740];
    float weight, padb94;
    int turning;
    float yaw, padba0[382], floor;
} AnimChr;
typedef struct {
    int pad[8], *model, pad24[10];
    float heading, body, direction, pad58[66];
    AnimChr *chr;
} AnimProp;
typedef struct {
    int pad[5], flags, pad18[30];
    float height, pad94[19], offset, pade4[12], yaw;
    int pad118[4], state, pad12c[21];
    AnimProp *prop;
} AnimPlayer;
float anglediff(float, float);
double atan(double);
int curAnimSlot1(TestProp *, int);
int curAnimSlot2(TestProp *, int);
void curAnimSpeed(int *, float);
void extractAnimRoot(TestProp *, float *, float *, float *, int);
#define ANIM_PLAYER ((AnimPlayer *)currentplayer)
#ifdef VERSION_EU
#define ANIM_FPS 50.0f
#else
#define ANIM_FPS 60.0f
#endif
#define BLENDING(n) (curAnimSlot1(p, n) && prop->model[38])
#define LEAVING(n) (BLENDING(n) && !curAnimSlot2(p, n))
#define PLAY(n) if (!curAnim(p, n)) setAnim(p, n, 0.1f, 1.0f)
#define IDLE() { if (ANIM_PLAYER->flags & 1) { PLAY(113); } else { PLAY(3); } }
#define MOVE_ANIM(a,b) { if (ANIM_PLAYER->flags & 1) { PLAY(a); } else { PLAY(b); } }
void playerselectanim(float forward, float side, float turn) {
    AnimProp *prop = ANIM_PLAYER->prop;
    TestProp *p = (TestProp *)prop;
    AnimChr *chr = prop->chr;
    float speed, angle, start, end, frames, distance;
    int axis;
    if (ANIM_PLAYER->state == 4) {
        chr->turning = 0;
        __asm__("" : : : "memory");
        chr->yaw = prop->body = prop->heading;
        return;
    }
    if (ANIM_PLAYER->state == 7) {
        speed = turn * 2.5f;
        speed = speed >= 0 ? speed : -speed;
        angle = anglediff(ANIM_PLAYER->yaw, prop->heading);
        if (angle < 0) {
            if (!curAnim(p, 467) || LEAVING(467)) setAnim(p, 467, 0.1f, 1);
            curAnimSpeed(prop->model, speed);
        } else if (angle > 0) {
            if (!curAnim(p, 466) || LEAVING(466)) setAnim(p, 466, 0.1f, 1);
            curAnimSpeed(prop->model, speed);
        } else {
            PLAY(468);
            curAnimSpeed(prop->model, 1);
        }
        if ((BLENDING(466) || BLENDING(467)) && !curAnimSlot2(p, 466) && !curAnimSlot2(p, 467)) {
            PLAY(468);
            curAnimSpeed(prop->model, 1);
        }
        prop->direction = prop->body = ANIM_PLAYER->yaw;
        return;
    }
    if (ANIM_PLAYER->state == 2 && ANIM_PLAYER->height - chr->floor > 1) {
        if (!curAnim(p, 469) || LEAVING(469)) setAnim(p, 469, 0.1f, 1.5f);
        return;
    }
    speed = sqrtf(forward * 8 * forward * 8 + side * 7 * side * 7);
    if (speed > sqrtf(113) * 0.5f)
        chr->weight += (speed - sqrtf(113) * 0.5f) / sqrtf(113) * 0.005f * (1 - chr->weight);
    else
        chr->weight += (speed - sqrtf(113) * 0.5f) / sqrtf(113) * 0.005f * chr->weight;
    {
        register float zero asm("$f20") = 0;
        if (speed < 0.15f) {
            angle = anglediff(prop->body, prop->heading);
            if (angle > 65) {
                if ((!curAnim(p, 13) && !curAnim(p, 123)) || LEAVING(13) || LEAVING(123)) {
                    if (ANIM_PLAYER->flags & 1) setAnim(p, 123, 0.1f, 2.1f);
                    else setAnim(p, 13, 0.1f, 1.3f);
                }
            } else if (angle < -25) {
                if ((!curAnim(p, 12) && !curAnim(p, 122)) || LEAVING(12) || LEAVING(122)) {
                    if (ANIM_PLAYER->flags & 1) setAnim(p, 122, 0.1f, 2.1f);
                    else setAnim(p, 12, 0.1f, 1.3f);
                }
            } else if (!curAnim(p, 12) && !curAnim(p, 13) && !curAnim(p, 122) && !curAnim(p, 123)) IDLE();
            if ((BLENDING(12) || BLENDING(122) || BLENDING(13) || BLENDING(123)) &&
                !curAnimSlot2(p, 12) && !curAnimSlot2(p, 122) && !curAnimSlot2(p, 13) && !curAnimSlot2(p, 123)) IDLE();
            if (curAnim(p, 113) || curAnim(p, 3)) curAnimSpeed(prop->model, 2 * chr->weight + 1);
        } else {
            double a = forward, b;
            if (a < 0) a = 0 - a;
            b = side * 0.8f;
            if (b < 0) b = 0 - b;
            if (a > b) {
                __asm__("" : : : "memory");
                ANIM_PLAYER->offset = atan(-side / forward) * 180 / 3.1415927f;
                axis = 2;
                prop->body = ANIM_PLAYER->yaw;
                prop->direction = ANIM_PLAYER->yaw + ANIM_PLAYER->offset;
                if (forward > zero) {
                    if (speed > 4) MOVE_ANIM(114, 4)
                    else MOVE_ANIM(120, 8);
                } else {
                    if (speed > 4) MOVE_ANIM(115, 5)
                    else MOVE_ANIM(121, 9);
                }
            } else {
                if (forward != zero) {
                    ANIM_PLAYER->offset = atan(-side / forward) * 180 / 3.1415927f;
                    if (forward < zero) {
                        if (side > zero) ANIM_PLAYER->offset -= 90;
                        else ANIM_PLAYER->offset += 90;
                    } else {
                        if (side > zero) ANIM_PLAYER->offset += 90;
                        else ANIM_PLAYER->offset -= 90;
                    }
                } else ANIM_PLAYER->offset = zero;
                axis = 0;
                prop->body = ANIM_PLAYER->yaw;
                prop->direction = ANIM_PLAYER->yaw + ANIM_PLAYER->offset;
                if (side > 0) {
                    if (speed > 3) MOVE_ANIM(119, 6)
                    else MOVE_ANIM(117, 10);
                } else {
                    if (speed > 3) MOVE_ANIM(118, 7)
                    else MOVE_ANIM(116, 11);
                }
            }
            extractAnimRoot(p, &start, &end, &frames, axis);
            distance = fabs(end - start);
            if (distance) {
                __asm__("" : : : "memory");
                curAnimSpeed(prop->model, speed * frames / (distance * ANIM_FPS) / 1.05f);
            }
            else curAnimSpeed(prop->model, speed + 0.75f);
        }
    }
}
#undef MOVE_ANIM
#undef IDLE
#undef PLAY
#undef LEAVING
#undef BLENDING
#undef ANIM_PLAYER
#undef ANIM_FPS

#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/player/player.c.0/rodata.00f8_0108.s\"");
#elif defined(VERSION_US_2_0)
__asm__(".include \"asm/data/player/player.c.0/rodata.0070_0090.s\"");
#endif
void playerEnd(void) {
}

float anglediff(float a, float b) {
    float d = b - a;
    if (d < -180.0f) {
        return d + 360.0f;
    }
    if (d > 180.0f) {
        return d - 360.0f;
    }
    return d;
}
typedef struct {
    unsigned char pad0[16];
    unsigned int flags;
} DbgChr;

typedef struct {
    unsigned char pad0[140];
    float x;
    float y;
    float z;
    unsigned char pad98[384 - 152];
    DbgChr *chr;
    unsigned char pad184[796 - 388];
    int room;
    unsigned char pad320[1960 - 800];
    float tx;
    float ty;
    float tz;
    unsigned char pad7ac[2204 - 1972];
    int target;
} DbgPlayer;

extern DbgPlayer *dbgplayers __asm__("players");
int bgLineTest(int room, float *start, float *dir, int type, float *o1, float *o2, float *o3, int flags, int a8,
               int a9);
void drawLine(float *a, float *b, unsigned int color, float w);

void debugtesthits(void) {
    float start[4];
    float end[4];
    float dir[4];
    float hit[4];
    float nrm[4];
    float aux[4];
    int r;
    int t;
    start[0] = dbgplayers->x;
    start[1] = dbgplayers->y + 1.5f;
    start[2] = dbgplayers->z;
    dbgplayers->chr->flags &= ~0x20;
    dir[0] = dbgplayers->tx - dbgplayers->x;
    dir[1] = dbgplayers->ty - dbgplayers->y;
    dir[2] = dbgplayers->tz - dbgplayers->z;
    end[0] = start[0] + dir[0];
    end[1] = start[1] + dir[1];
    end[2] = start[2] + dir[2];
    r = bgLineTest(dbgplayers->room, start, dir, 0, hit, nrm, aux, 48, 1, 0);
    t = dbgplayers->target;
    dbgplayers->chr->flags |= 0x20;
    if (r == t) {
        drawLine(start, hit, 0x640060, 0.0f);
    } else if (r != 0) {
        drawLine(start, end, 0x64000060, 0.0f);
    }
}

__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");
