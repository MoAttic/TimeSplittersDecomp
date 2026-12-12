/* TimeSplitters (USA) v2.00, gun/gun.c. */

typedef struct {
    unsigned char pad0[292];
    unsigned short flags;
} GunFlashOb;

typedef struct {
    unsigned char pad0[32];
    GunFlashOb *ob;
} GunFlashInfo;

typedef struct {
    int type;
    int clip[15];
    GunFlashInfo *info;
    unsigned char pad44[40];
} GunFlashChr;

typedef struct {
    unsigned char pad0[24];
    int *prefs;
} GunSwitchPlayer;

typedef struct {
    unsigned char pad0[356];
    GunSwitchPlayer *player;
} GunSwitchProp;

typedef struct {
    unsigned char pad0[260];
    int combo;
    int unk108;
    GunFlashChr left;
    GunFlashChr right;
    unsigned char pad1e4[620 - 484];
    int ammo[34];
    unsigned char pad2f4[3020 - 756];
    GunSwitchProp *prop;
    unsigned char padbd0[4544 - 3024];
    int mines[20];
} GunChr;

typedef struct {
    unsigned char pad0[268];
    float fov1;
    float fov2;
} GunZoomPlayer;

typedef struct {
    unsigned char pad0[32];
    GunFlashOb *ob;
    unsigned char pad24[352 - 36];
    GunChr *chr;
} GunProp;

typedef struct {
#ifdef VERSION_US_1_1
    int unk0;
    int left;
    int right;
    int unk6;
#else
    short unk0;
    short left;
    short right;
    short unk6;
#endif
} GunCombo;

typedef struct {
    int chr;
    unsigned char pad4[168];
    int *unkac;
    unsigned char padb0[260 - 176];
    int type;
    unsigned char pad108[484 - 264];
    int x484;
} GunHand;

typedef struct {
    unsigned char pad0[612];
    GunProp *prop;
    unsigned char pad268[756 - 616];
    int unk2f4;
    unsigned char pad2f8[1820 - 760];
} GunPlayer;

typedef struct {
    int index;
    unsigned char pad4[256];
    float viewFov;
    unsigned char pad108[120];
    GunProp *prop;
} GunCurrentPlayer;

typedef struct {
    unsigned char pad0[3020];
    void *gun;
    unsigned char padbd0[4624 - 3024];
} GunChrEntry;

typedef struct {
    int max;
    int pad4;
} AmmoInfo;

typedef struct {
    unsigned char pad0[44];
    int shot;
    int alternateShot;
    int echo;
    unsigned char pad38[80];
} GunHandInfo;

typedef struct {
    unsigned char pad0[52];
    GunHandInfo left;
    GunHandInfo right;
    unsigned char pad144[76];
} GunSoundInfo;

typedef struct {
    unsigned char pad0[16];
    int ammotype;
    int clipsize;
    unsigned char pad18[20];
    float fov1;
    float fov2;
    int bullettype;
    unsigned char pad38[400 - 56];
} GunInfo;

extern GunInfo guns[];
extern GunSoundInfo gunSoundInfo[] __asm__("guns");
extern AmmoInfo ammoinfo[];
extern int numactivechars;
extern GunCurrentPlayer *currentplayer;
extern GunChrEntry *chrinfo;

extern int lvnumplayers;
extern GunPlayer *players;
extern unsigned int curgameparms[];
extern unsigned int unlockedcheats;
extern unsigned int selectedcheats;
extern unsigned int allowedcheats;
extern int updateframesi;
extern GunCombo guncombos[];
extern int gunsinventory[33];
void gunRestart(void);
int getmostpowerfulcombo(GunHand *g);
int gunShouldKeepWithNoAmmo(GunChr *chr, int type);
int gunShouldSwitchTo(GunHand *g, int idx);
int gunLeftHandAble(GunHand *g);
int gunGetGunAmmo(GunChr *chr, int ammotype);
void enemyGunUpdate(void *gun);
void bulletExplodeRemoteMine(int mine);
int soundStart(int sfx, float *position);
int soundDelayStartEx(int sfx, float *pos, int volume, int delay);
void changeToComboWithAmmo(GunHand *g);

__asm__(".include \"asm/data/gun/gun.c.0/data.s\"");
__asm__(".include \"asm/data/gun/gun.c.0/rodata.s\"");
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/gun/gun.c.0/lit4.0000_007c.s\"");
#else
__asm__(".include \"asm/data/gun/gun.c.0/lit4.0000_0080.s\"");
#endif
__asm__(".include \"asm/data/gun/gun.c.0/sdata.s\"");
__asm__(".include \"asm/data/gun/gun.c.0/bss.s\"");

void gunSetAmmoToMax(GunChr *chr, int combo) {
    if (guncombos[combo].left >= 0 && guncombos[combo].left < 30) {
        int ammotype = guns[guncombos[combo].left].ammotype;
        chr->ammo[ammotype] = ammoinfo[ammotype].max;
    }
    if (guncombos[combo].right >= 0 && guncombos[combo].right < 30) {
        int ammotype = guns[guncombos[combo].right].ammotype;
        chr->ammo[ammotype] = ammoinfo[ammotype].max;
    }
}
__asm__(".include \"asm/fn/gunPreload.s\"");
void gunRestart(void) {
}

void gunReset(void) {
    gunRestart();
}

int getnextcombo(GunChr *chr) {
    int lo = 0;
    int idx;
    int i;
    if (curgameparms[20] & 0x20) {
        if (curgameparms[17] == 0) {
            lo = chr->ammo[3] > 0;
        }
    }
    for (i = 0, idx = -1; i < 33; i++) {
        if (gunsinventory[i] == chr->combo) {
            idx = i;
        }
    }
    i = idx;
    idx++;
    if (idx >= 33) {
        idx = lo;
    }
    for (;;) {
        if (gunShouldSwitchTo((GunHand *)chr, gunsinventory[idx])) {
            break;
        }
        if (i == idx) {
            break;
        }
        idx++;
        if (idx >= 33) {
            idx = lo;
        }
    }
    return (i != idx) ? gunsinventory[idx] : chr->combo;
}
int getmostpowerfulcombo(GunHand *g) {
    int best = 0;
    int bestscore = 100;
    int i;
    for (i = 0; i < 33; i++) {
        if (guncombos[i].unk0 < bestscore && gunShouldSwitchTo(g, i)) {
            bestscore = guncombos[i].unk0;
            best = i;
        }
    }
    return best;
}
int getprevcombo(GunChr *chr) {
    int lo = 0;
    int idx;
    int i;
    if (curgameparms[20] & 0x20) {
        if (curgameparms[17] == 0) {
            lo = chr->ammo[3] > 0;
        }
    }
    for (i = 0, idx = -1; i < 33; i++) {
        if (gunsinventory[i] == chr->combo) {
            idx = i;
        }
    }
    i = idx;
    idx--;
    if (idx < lo) {
        idx = 32;
    }
    for (;;) {
        if (gunShouldSwitchTo((GunHand *)chr, gunsinventory[idx])) {
            break;
        }
        if (i == idx) {
            break;
        }
        idx--;
        if (idx < lo) {
            idx = 32;
        }
    }
    return (i != idx) ? gunsinventory[idx] : chr->combo;
}
void changeToComboWithAmmo(GunHand *g) {
    if (!gunShouldKeepWithNoAmmo((GunChr *)g, g->type)) {
        if (getmostpowerfulcombo(g) != g->type) {
            g->type = getmostpowerfulcombo(g);
        } else {
            g->type = 0;
        }
    }
}
int gunReloadCore(GunChr *chr, GunFlashChr *hand) {
    int ammotype = guns[hand->type].ammotype;
    int total = chr->ammo[ammotype];
    int clipsize;
    if (total == 0) {
        return 0;
    }
    clipsize = guns[hand->type].clipsize;
    if (clipsize <= 0) {
        return 0;
    } else {
        int cur = hand->clip[ammotype];
        int add = clipsize - cur;
        if (total < add) {
            add = total;
        }
        hand->clip[ammotype] = cur + add;
        chr->ammo[ammotype] -= add;
        return add;
    }
}
__asm__(".include \"asm/fn/gunReload.s\"");
void gunFireSfx(GunFlashChr *hand, int right, float *position) {
    GunHandInfo *info;
    int shot;
    int echo;

    if (right == 0) {
        info = &gunSoundInfo[hand->type].left;
    } else {
        info = &gunSoundInfo[hand->type].right;
    }
    shot = (allowedcheats & selectedcheats & unlockedcheats & 0x20)
        ? info->alternateShot : info->shot;
    echo = info->echo;
    if (updateframesi > 0) {
        if (shot >= 0) {
            soundStart(shot, position);
        }
        if (echo >= 0) {
            soundDelayStartEx(echo, position, 40, 0);
        }
    }
}
__asm__(".include \"asm/fn/fireCartridges.s\"");
void chrMuzzleFlash(GunFlashChr *c) {
    c->info->ob->flags |= 1;
}
__asm__(".include \"asm/fn/playerFireShots.s\"");
__asm__(".include \"asm/fn/gunPlayerFire.s\"");
__asm__(".include \"asm/fn/gunChrFire.s\"");
__asm__(".include \"asm/fn/gunRemoteFire.s\"");
typedef struct {
    int type;
    unsigned char pad4[68];
    float pos[3];
    unsigned char pad54[28];
} NtgShot;

typedef struct {
    unsigned char pad0[24];
    int part;
} NtgModel;

typedef struct {
    unsigned char pad0[4];
    unsigned char *mtx;
    unsigned char pad8[84];
    NtgModel *model;
} NtgOb;

typedef struct {
    int gun;
} NtgChr;

typedef struct {
    unsigned char pad0[16];
    unsigned int flags;
    unsigned char pad14[12];
    NtgOb *ob;
    unsigned char pad24[12];
    float pos[3];
    unsigned char pad3c[16];
    float ry;
    unsigned char pad50[272];
    NtgChr *chr;
} NtgProp;

void matrixTransRotY(float *m, float x, float y, float z, float ry);
void sceVu0MulMatrix(float *out, float *a, void *b);
float sqrtf(float);
void gunFire(NtgProp *prop, NtgShot *shot, int a, int b, float *vel, int c, int gun, int d);

void npcThrowGrenade(NtgProp *prop, float *vel, NtgProp *target) {
    NtgShot shot;
    float mtx[16];
    float rot[16];
    NtgChr *chr;
    float dx, dy, dz;
    float dist;
    float s;
    shot.type = 13;
    chr = prop->chr;
    if (!(prop->flags & 0x80) && (prop->flags & 0x0f000000)) {
        matrixTransRotY(rot, prop->pos[0], prop->pos[1], prop->pos[2], prop->ry * 3.1415927f / 180.0f);
        sceVu0MulMatrix(mtx, rot, prop->ob->mtx + prop->ob->model->part * 64);
        dx = target->pos[0] - mtx[12];
        dy = target->pos[1] - mtx[13];
        dz = target->pos[2] - mtx[14];
        shot.pos[0] = mtx[12];
        shot.pos[1] = mtx[13];
        shot.pos[2] = mtx[14];
        dist = sqrtf(dx * dx + dy * dy + dz * dz);
        s = (dist - 6.5f) / 62.0f + 0.2f;
        vel[0] *= s;
        vel[1] *= s;
        vel[2] *= s;
        gunFire(prop, &shot, 0, 0, vel, 2, chr->gun, 1);
    }
}
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/gun/gun.c.0/lit4.0084_00fc.s\"");
#elif defined(VERSION_EU)
__asm__(".include \"asm/data/gun/gun.c.0/lit4.0088_0118.s\"");
#else
__asm__(".include \"asm/data/gun/gun.c.0/lit4.0088_0104.s\"");
#endif
int gunGetBulletType(GunHand *g) {
    return guns[g->unkac[0]].bullettype;
}
__asm__(".include \"asm/fn/gunFire.s\"");
typedef struct {
    unsigned char pad0[32];
    GunFlashOb *ob;
    unsigned char pad24[36];
    int unk48;
    int unk4c;
    unsigned char pad50[8];
    int unk58;
} ResetGunSub;

typedef struct {
    int unk0;
    int unk4;
    unsigned char pad8[4];
    ResetGunSub *unkc;
    unsigned char pad10[44];
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    unsigned char pad68[12];
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    int unk8c;
    int unk90;
    int unk94;
    int unk98;
    int unk9c;
    int unka0;
    int unka4;
    unsigned char pada8[16];
    int unkb8;
    int unkbc;
} ResetGun;

typedef struct {
    unsigned char pad0[68];
    int unk44;
} ResetGunOwner;

void resetPlayerGunReload(ResetGun *g, GunFlashChr *c) {
    int type = c->type;
    g->unk80 = 0;
    g->unk84 = 0;
    if (type == 11 || type == 13) {
        g->unk54 = 0;
        g->unk58 = 0;
    }
    g->unkb8 = 0;
    if (c->type == 11 || c->type == 13) {
        int clip = c->clip[guns[c->type].ammotype];
        int i;
        if (clip > 0) {
            g->unkc->ob->flags = 2;
        }
        for (i = 0; i < clip - 1; i++) {
            g->unkc->ob->flags |= (256 >> i);
        }
    }
    g->unka4 = 0;
    g->unk98 = -1;
    g->unka0 = 0;
}

void resetPlayerGun(ResetGun *g, ResetGunOwner *p) {
    ResetGunSub *sub;
    g->unk4 = 0;
    sub = g->unkc;
    g->unk44 = 0;
    g->unk48 = 0;
    g->unk4c = 0;
    g->unk3c = 0;
    g->unk40 = 0;
    sub->unk48 = 0;
    sub->unk4c = 0;
    sub->unk58 = 0;
    g->unk50 = 0;
    g->unk5c = 0;
    g->unk60 = 0;
    g->unk64 = 0;
    g->unk74 = 0;
    g->unk78 = 0;
    g->unk7c = 0;
    g->unk88 = 0;
    g->unk54 = 0;
    g->unk58 = 0;
    g->unk8c = 0;
    g->unk90 = 0;
    g->unkbc = 0;
    g->unk0 = 5;
    g->unk9c = 1;
    resetPlayerGunReload(g, (GunFlashChr *)p);
    g->unk94 = 1000;
    p->unk44 = 1000;
}
__asm__(".include \"asm/fn/gunUpdateParts.s\"");
__asm__(".include \"asm/fn/updateShotgunReload.s\"");
typedef struct {
    unsigned char pad0[72];
    float *verts;
    unsigned char pad4c[4];
} FuseSeg;

typedef struct {
    unsigned char pad0[32];
    int **segs;
    unsigned char pad24[12];
    float pos[3];
    unsigned char pad3c[12];
    float rx;
    float ry;
    unsigned char pad50[8];
    float rz;
} FuseOb;

typedef struct {
    unsigned char pad0[12];
    FuseOb *ob;
} FuseGun;

typedef struct {
    int index;
    unsigned char pad4[1768];
    float *mtx;
} FusePlayer;

extern int gameframe;
void matrixTransRotZXY(float *m, float x, float y, float z, float rx, float ry, float rz);
void matrixVecMulAligned(float *m, float *v);
int *particleNewGunSparks(int a, float *pos, float *vel);
void particleSetViewmask(int *p, int m);
void *memset(void *, int, unsigned int);

void updateFuse(FuseGun *g, float frac) {
    float m[16];
    float a[3];
    float b[3];
    float d[3];
    float p[3];
    float z[3];
    FuseOb *ob = g->ob;
    int *base = *ob->segs;
    FuseSeg *seg;
    float *v;
    seg = (FuseSeg *)base - *base;
    matrixTransRotZXY(m, ob->pos[0], ob->pos[1], ob->pos[2],
                      ob->rx * 3.1415927f / 180.0f, ob->ry * 3.1415927f / 180.0f, ob->rz * 3.1415927f / 180.0f);
    v = seg->verts;
    a[0] = v[0];
    a[1] = v[1];
    a[2] = v[2];
    v += 3;
    b[0] = v[0];
    b[1] = v[1];
    b[2] = v[2];
    d[0] = b[0] - a[0];
    d[1] = b[1] - a[1];
    d[2] = b[2] - a[2];
    p[0] = a[0] + d[0] * frac;
    p[1] = a[1] + d[1] * frac;
    p[2] = a[2] + d[2] * frac;
    matrixVecMulAligned(m, p);
    matrixVecMulAligned(((FusePlayer *)currentplayer)->mtx, p);
    if (gameframe % 3) {
        memset(z, 0, 12);
        particleSetViewmask(particleNewGunSparks(0, p, z), 1 << ((FusePlayer *)currentplayer)->index);
    }
}
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/gun/gun.c.0/lit4.0100_0198.s\"");
#elif defined(VERSION_EU)
__asm__(".include \"asm/data/gun/gun.c.0/lit4.011c_01b4.s\"");
#else
__asm__(".include \"asm/data/gun/gun.c.0/lit4.0108_01a0.s\"");
#endif
void gunSetPlayerZoom(GunZoomPlayer *chr, int id) {
    GunInfo *g = &guns[id];
    chr->fov1 = g->fov1;
    chr->fov2 = g->fov2;
}
__asm__(".include \"asm/fn/gunUpdate.s\"");
typedef struct {
    unsigned char pad0[16];
    unsigned int flags;
#ifdef VERSION_US_1_1
    unsigned char pad14[548 - 20];
#else
    unsigned char pad14[564 - 20];
#endif
    float pos[3];
} GcuProp;

typedef struct {
    int type;
    int clip[15];
    GcuProp *prop;
} GcuHand;

typedef struct {
    unsigned char pad0[24];
    int left;
    int right;
} GcuSub;

typedef struct {
    unsigned char pad0[92];
    GcuSub *sub;
} GcuObj;

typedef struct {
    unsigned char pad0[48];
    float pos[3];
} GcuPos;

typedef struct {
    unsigned char pad0[260];
    int combo;
    int unk108;
    GcuHand left;
    unsigned char padl[108 - 68];
    GcuHand right;
    unsigned char padr[3020 - 376 - 68];
    GcuPos *prop;
} GcuChr;

typedef struct {
    unsigned char pad0[32];
    GcuObj *obj;
    unsigned char pad24[12];
    float x, y, z;
    unsigned char pad3c[352 - 60];
    GcuChr *chr;
} GcuOwner;

typedef struct {
    int unk0;
    int model;
    unsigned char pad8[392];
} GcuGun;

extern int viewguns;
GcuProp *propNew(int model, float x, float y, float z, float w);
void propDelete(GcuProp *p);
void propSetAttached(GcuProp *p, GcuObj *obj, int part, int mode);
typedef struct {
    unsigned char pad0[12];
    int room;
    unsigned int flags;
    unsigned char pad14[12];
    void *inst;
    unsigned char pad24[100];
    int unk88;
    int unk8c;
} CpgOb;

typedef struct {
    int index;
    unsigned char pad4[16];
    unsigned int flags;
    unsigned char pad18[240];
    float fov;
    float fov1;
    float fov2;
    unsigned char pad114[108];
    GcuOwner *prop;
} CpgPlayer;

typedef struct {
    int obj;
    int model;
    unsigned char pad8[36];
    float fov1;
    float fov2;
} CpgInfo;

CpgOb *gunNew(int obj, float x, float y, float z, float w);
void obInstSetAnim(void *inst, int anim, float t);
int gunReloadCore3(GunChr *chr, GcuHand *hand, ResetGun *g) __asm__("gunReloadCore");

void gunCreatePlayerGun(ResetGun *g, GcuHand *hand, int left) {
    CpgInfo *info = (CpgInfo *)&guns[hand->type];
    GcuChr *chr = ((CpgPlayer *)currentplayer)->prop->chr;
    CpgOb *ob;
    GcuOwner *p;
    int i;
    float fov1;
    if (hand->prop) {
        propDelete(hand->prop);
        hand->prop = 0;
    }
    if (left) {
        if (chr->right.type != guncombos[chr->combo].right) {
            return;
        }
    }
    if (!left || gunLeftHandAble((GunHand *)chr)) {
        ob = gunNew(info->obj, 0.0f, -100.0f, 0.0f, 0.0f);
        ob->unk8c = 2;
        ob->unk88 = 2;
        ob->room = ((CpgPlayer *)currentplayer)->index + 201;
        ob->flags |= 0x40000000;
        g->unkc = (ResetGunSub *)ob;
        obInstSetAnim(ob->inst, 1, 0.0f);
        hand->prop = propNew(info->model, -8.6f, 1.0f, -9.3f, 0.0f);
        p = ((CpgPlayer *)currentplayer)->prop;
        propSetAttached(hand->prop, p->obj, left ? p->obj->sub->left : p->obj->sub->right, left ? 2 : 1);
        hand->prop->pos[0] = ((CpgPlayer *)currentplayer)->prop->x;
        hand->prop->pos[1] = ((CpgPlayer *)currentplayer)->prop->y;
        hand->prop->pos[2] = ((CpgPlayer *)currentplayer)->prop->z;
        resetPlayerGun(g, (ResetGunOwner *)hand);
        for (i = 14; i >= 0; i--) {
            hand->clip[i] = 0;
        }
        gunReloadCore3((GunChr *)((CpgPlayer *)currentplayer)->prop->chr, hand, g);
        resetPlayerGunReload(g, (GunFlashChr *)hand);
        fov1 = info->fov1;
        ((CpgPlayer *)currentplayer)->fov1 = fov1;
        ((CpgPlayer *)currentplayer)->fov2 = info->fov2;
        if (((CpgPlayer *)currentplayer)->flags & 2) {
            ((CpgPlayer *)currentplayer)->fov = fov1;
        } else {
            ((CpgPlayer *)currentplayer)->fov1 = ((CpgPlayer *)currentplayer)->fov;
            ((CpgPlayer *)currentplayer)->fov = 60.0f;
        }
    } else {
        g->unk0 = 0;
    }
}
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/gun/gun.c.0/lit4.01a0_01b0.s\"");
#elif defined(VERSION_EU)
__asm__(".include \"asm/data/gun/gun.c.0/lit4.01bc_01cc.s\"");
#else
__asm__(".include \"asm/data/gun/gun.c.0/lit4.01a8_01b8.s\"");
#endif
int gunIsLeftGunVisible(GunFlashChr *hand) {
    GunChr *chr = currentplayer->prop->chr;
    if (gunLeftHandAble((GunHand *)chr) && hand->type != 0 && chr->right.type == guncombos[chr->combo].right) {
        return 1;
    }
    return 0;
}

void gunDetonateRemoteMines(GunChr *chr) {
    int i;
    int det = 0;
    for (i = 0; i < 20; i++) {
        if (chr->mines[i] != 0) {
            bulletExplodeRemoteMine(chr->mines[i]);
            chr->mines[i] = 0;
            det = 1;
        }
    }
    if (det) {
        soundStart(195, 0);
    }
    if (chr->ammo[11] <= 0) {
        changeToComboWithAmmo((GunHand *)chr);
    }
}
void gunChrMuzzleOff(GunProp *p, int hand) {
    GunChr *chr = p->chr;
    GunFlashChr *gh = hand ? &chr->left : &chr->right;
    if (gh->info != 0) {
        gh->info->ob->flags &= ~3;
    }
}
int gunRightHandAble(GunHand *g);

void gunChrUpdate(GcuOwner *p, int left) {
    GcuChr *chr = p->chr;
    int gun;
    GcuHand *h = left ? &chr->left : &chr->right;
    GunCombo *c = &guncombos[chr->combo];
    if (left) {
        gun = c->left;
    } else {
        gun = c->right;
    }
    if (left) {
        if (!gunLeftHandAble((GunHand *)chr)) {
            goto bad;
        }
    } else if (!gunRightHandAble((GunHand *)chr)) {
    bad:
        gun = -1;
    }
    if (h->type != gun) {
        if (h->prop) {
            propDelete(h->prop);
            h->prop = 0;
        }
        h->type = gun;
        if (gun != -1) {
            h->prop = propNew(((GcuGun *)guns)[gun].model, p->x, p->y, p->z, 0.0f);
            propSetAttached(h->prop, p->obj, left ? p->obj->sub->left : p->obj->sub->right, left ? 2 : 1);
            h->prop->pos[0] = chr->prop->pos[0];
            h->prop->pos[1] = chr->prop->pos[1];
            h->prop->pos[2] = chr->prop->pos[2];
        }
    }
    if (h->prop) {
        if (viewguns) {
            h->prop->flags |= 1;
        } else {
            h->prop->flags &= ~1;
        }
    }
}
__asm__(".include \"asm/fn/gunTick.s\"");
void chrgunTick(void) {
    int i;
    for (i = lvnumplayers; i < lvnumplayers + numactivechars; i++) {
        enemyGunUpdate(chrinfo[i].gun);
    }
}
int dlSetBlend(int mode);
int dlSetZB(int mode);
int dlSetDitherMatrix(int mode);
void propGfxRoom(int room, int pass);

void gunGfx(void) {
    int depthMode;
    int dither;

    if (currentplayer->viewFov < 13.5f) {
        return;
    }
#ifdef VERSION_US_1_1
    dlSetBlend(1);
#else
    dlSetBlend(0);
#endif
    depthMode = dlSetZB(1);
    dither = dlSetDitherMatrix(1);
    propGfxRoom(currentplayer->index + 201, 0);
    dlSetZB(3);
    propGfxRoom(currentplayer->index + 201, 0);
#ifdef VERSION_US_1_1
    dlSetBlend(2);
#else
    dlSetBlend(1);
#endif
    dlSetZB(2);
    dlSetDitherMatrix(2);
    propGfxRoom(currentplayer->index + 201, 1);
    dlSetZB(depthMode);
    dlSetDitherMatrix(dither);
}
void gunEnd(void) {
}

void gunAddAmmo(GunChr *chr, int ammotype, int amount) {
    int in_gun = gunGetGunAmmo(chr, ammotype);
    int max_ammo;
    chr->ammo[ammotype] += amount;
    max_ammo = ammoinfo[ammotype].max;
    if (chr->ammo[ammotype] + in_gun > max_ammo) {
        chr->ammo[ammotype] = max_ammo - in_gun;
    }
}
__asm__(".include \"asm/fn/gunGetGunAmmo.s\"");
__asm__(".include \"asm/fn/gunShouldSwitchTo.s\"");
void gunPickedUpAmmo(GunChr *chr, int ammotype, int flag) {
    int *prefs;
    int pref;
    int i;
    if (chr->prop->player == 0) {
        return;
    }
    if (flag != 0) {
        return;
    }
    prefs = chr->prop->player->prefs;
    if (prefs == 0) {
        return;
    }
    pref = prefs[22];
    if (pref != 0 && pref != 2) {
        return;
    }
    for (i = 1; i < 33; i++) {
        if (((int *)chr)[122 + i] != 0) {
            int has = 0;
            int n = 0;
            if (guncombos[i].left != -1) {
                GunInfo *g = &guns[guncombos[i].left];
                if (g->ammotype == ammotype) {
                    n = chr->left.clip[ammotype];
                    has = 1;
                }
            }
            if (guncombos[i].right != -1) {
                GunInfo *g = &guns[guncombos[i].right];
                if (g->ammotype == ammotype) {
                    n = chr->right.clip[ammotype];
                    has = 1;
                }
            }
            if (has && n == 0) {
                if (!(guncombos[chr->combo].unk0 < guncombos[i].unk0)) {
                    chr->combo = i;
                }
            }
        }
    }
}
int gunShouldSwitchToOnPickup(GunChr *chr, int combo) {
    GunSwitchPlayer *player = chr->prop->player;
    int autoswitch = 0;
    if (player == 0) {
        return guncombos[combo].unk0 <= guncombos[chr->combo].unk0;
    } else {
        if (player->prefs != 0) {
            autoswitch = player->prefs[22];
        }
        switch (autoswitch) {
        case 0:
            return gunShouldSwitchTo((GunHand *)chr, combo);
        case 1:
            return 0;
        case 2:
            if (guncombos[chr->combo].unk0 < guncombos[combo].unk0) {
                return 0;
            }
            return gunShouldSwitchTo((GunHand *)chr, combo);
        }
    }
    return 0;
}
void gunDebugPrintStats(void) {
}

int gunShouldKeepWithNoAmmo(GunChr *chr, int type) {
    int i;
    if (type == 19) {
        for (i = 0; i < 20; i++) {
            if (chr->mines[i] != 0) {
                return 1;
            }
        }
    }
    return 0;
}

int gunCanDetonateMines(GunChr *chr) {
    int i;
    for (i = 0; i < 20; i++) {
        if (chr->mines[i] != 0) {
            return 1;
        }
    }
    return 0;
}

int gunLeftHandAble(GunHand *g) {
    return g->x484 == 0;
}

int gunRightHandAble(GunHand *g);
int gunLeftHandActive(GunHand *g);
int gunRightHandActive(GunHand *g);

int gunRightHandAble(GunHand *g) {
    if (g->x484 != 0 && (curgameparms[20] & 0x800)) {
        return 0;
    }
    return 1;
}

int gunLeftHandActive(GunHand *g) {
    if (gunLeftHandAble(g) && guncombos[g->type].left != -1) {
        return 1;
    }
    return 0;
}
int gunRightHandActive(GunHand *g) {
    if (gunRightHandAble(g) && guncombos[g->type].right != -1) {
        return 1;
    }
    return 0;
}

int gunBothHandsActive(GunHand *g) {
    int left = gunLeftHandActive(g);
    int right = gunRightHandActive(g);
    return left && right;
}

int gunIsPunching(GunHand *g) {
    if (g != 0 && g->chr < lvnumplayers) {
        GunPlayer *p = &players[g->chr];
        if (g->type == 0 && p->prop != 0 && p->unk2f4 != 0 && (p->prop->ob->flags & 0x8000)) {
            return 1;
        }
    }
    return 0;
}

int gunDoesAutoAim(GunHand *g) {
    if (g != 0 && (g->type == 6 || g->type == 17)) {
        return 0;
    }
    return 1;
}

__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");
