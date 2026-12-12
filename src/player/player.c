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
__asm__(".include \"asm/data/player/player.c.0/rodata.00a8_0108.s\"");
__asm__(".globl playerThirdPerson\n.set playerThirdPerson, playerDeathFormat - 0x30");
#else
__asm__(
    "\t.pushsection .rodata,\"a\",@progbits\n"
    "\t.globl playerThirdPerson\n"
    "playerThirdPerson:\n"
    "\t.popsection\n"
);
__asm__(".include \"asm/data/player/player.c.0/rodata.s\"");
__asm__(".globl playerDeathFormat\n.set playerDeathFormat, playeranim - 8");
#endif
__asm__(".include \"asm/data/player/player.c.0/lit4.s\"");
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
__asm__(".include \"asm/fn/playerSetStartPos.s\"");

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
void playerSetStartPos(void *p);

__asm__(".include \"asm/fn/playerRestart.s\"");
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
__asm__(".include \"asm/fn/playerAutoAimTick.s\"");
__asm__(".include \"asm/fn/playerDeathView.s\"");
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
__asm__(".include \"asm/fn/playerselectanim.s\"");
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
