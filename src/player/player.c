#include "../../include/player_layout.h"
#include "../../include/player.h"
/* TimeSplitters (USA) v2.00, player/player.c. */
#include "../../include/boss.h"
#include "../../include/enemy.h"
#include "../../include/imageproc.h"
#include "../../include/lv.h"
#include "../../include/pad.h"
void *memAlloc(int size, int flags);
void *memset(void *dst, int c, unsigned int n);
void *memcpy(void *dst, const void *src, unsigned int n);
void propDelete(void *prop);
void playerRestart(void);
#include "../../include/timer.h"
__asm__(".include \"asm/data/player/player.c.0/data.s\"");
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/player/player.c.0/rodata.0000_00d8.s\"");
#else
__asm__(".include \"asm/data/player/player.c.0/rodata.0000_0050.s\"");
__asm__(".globl playerDeathFormat\n.set playerDeathFormat, playeranim - 8");
#endif
__asm__(".include \"asm/data/player/player.c.0/sdata.s\"");
#ifndef VERSION_US_1_1
/** Counts scan calls so that the auto aim visibility scan runs once every four frames. */
int autoaimskipframes __attribute__((section(".sbss"))) = 0;
#endif
__asm__(".include \"asm/data/player/player.c.0/bss.s\"");

/**
 * Stub for a debug printout of player positions.
 * @behavior Does nothing.
 * @note The demo replay code calls it with a player index that this definition does not take.
 */
void playerprintpos(void) {
}



int ilinkGetNumLocalPlayers(void);
int lvGetSkyPropNum(void);
void propAddPreLoad(int prop);
PlayerChallengeSetup *challengeGetSetup(void);
int signonGet(int idx);
void chrPreload(int chr, int head);
int *lvGetGunComboNums(void);
void gunSetAmmoToMax(PlayerStartGunChr *chr, int combo);

/**
 * Lays out a player's screen rectangle for the number of local players.
 * @behavior One player gets the full screen, two split top and bottom, three or four get quarters.
 *     Writes x1, y1, x2 and y2. Other counts change nothing.
 * @param[in,out] w Window record. Its index picks the half or quarter.
 * @note Quirk: the full height is 255 on EU and 223 on the other versions.
 */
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

/**
 * Arms a player with the starting weapon set of the game, if it defines one.
 * @behavior Takes the challenge start gun (game flag 0x20) or the first level gun combo, at least
 *     1 (flag 0x200). For a combo of 1 to 32 marks it owned, selects it and calls gunSetAmmoToMax.
 *     Otherwise does nothing.
 * @param p Player with its prop and character record set.
 */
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


#ifndef VERSION_US_1_1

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

/**
 * Places a player at a spawn point and rebuilds the position, view and room state that depend on
 * it.
 * @behavior Picks a pad (setup list in mode 7, challenge pad with flag 32, else random), writes
 *     player and prop positions, finds the nearest pad and room, restarts the spawn effect outside
 *     mode 7 and calls playerSetStartGun.
 * @param player Player record with a prop and character.
 * @note Players beyond numpads are lined up along x at the origin. Level 6 forces z to 4. Levels
 *     101, 102, 104 and 105 use room 0. Builds without VERSION_US_1_1 also reset the hit flash
 *     state and minimum eye gap.
 */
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
            int ref = challengeGetSetup()->padextref;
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
        p->camRoomPrev = 0;
        p->respawnPending = 0;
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
    p->hitFlash = 0;
    p->hitTimer = 0;
    p->hitAngle = 0;
    p->minimum = startMinimum[0];
#endif
    playerSetStartGun((PlayerStartGun *)p);
}

/**
 * Queues the assets the local players need before the level starts.
 * @behavior Preloads the sky prop if any, a character type for each local player (0 with game flag
 *     0x2000, the challenge choice with 0x20, else the sign-on choice) and props 427 to 430.
 */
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

/**
 * Applies a player's chosen button layout.
 * @behavior Preset 0 copies the mapping saved in the config. Presets 1, 2 and 3 write fixed
 *     layouts. A null config uses preset 2. Other presets change nothing.
 * @param[in,out] p Player to set up. Writes p->controls.
 */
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




void playerprefsNew(PscConfig *);
unsigned char *demoGetHeader(void);
RestartProp *chrNew(int, int, int, int, float, float, float, float, int, int);
void obInstSetAnim(void *, int, float);
RestartProp *propNew(int, float, float, float, float);
void chrResetAmmo(PrChr *chr);
void playerClearGuns(PlayerPos *);
void playerAutoAimRestart(void);
int bossCheckParm(const char *);
void camSetMode(int);
int propGetNum(int);




/**
 * Rebuilds every local player from scratch for a level start or restart.
 * @behavior Sets window, prefs, controls, character, sky prop, team, marker prop, guns, view and
 *     movement state per player, sets the camera mode, points currentplayer at the first player
 *     and restarts auto aim. Levels 101 to 105 create no character.
 * @note Team by game mode: 6 and 7 give team 1, modes 2, 4 and 5 the configured team, modes 1 and
 *     3 the configured team only when teams are on. Each player's team marker is hidden from their
 *     own view.
 * @hazard players and each player's 108 entry target buffer MUST already be allocated by
 *     playerReset.
 */
void playerRestart(void) {
    int i, j;
    for (i = 0; i < lvnumplayers; i++) {
        RestartPlayer *p = &((RestartPlayer *)players)[i];
        int *c;
        register RestartProp *prop asm("$2");
        int model, sky, team;
        RestartDef *def;
        currentplayer = 0;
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
            register int hudBase;
            if (((RestartParms *)curgameparms)->flags & 0x2000) {
                playerprefsNew(&demoplayer_prefs);
                demoplayer_prefs.preset = 2;
                demoplayer_prefs.flags &= ~0x50;
                p->prefs = &demoplayer_prefs;
                ((int *)p->prefs)[21] = *((demoGetHeader() + i) + 21);
            } else {
                signonGet(i);
                p->prefs = (PscConfig *)((char *)&signonarray[signonGet(i)] + 32);
            }
            playerSetControls((PscPlayer *)p);
            model = (((RestartParms *)curgameparms)->flags & 32) ? ((RestartParms *)curgameparms)->chr[0] : ((int *)p->prefs)[21];
            def = &((RestartDef *)chrs)[model];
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
                register int ammo;
                __asm__("lui %0,%%hi(hudparms)\n\tli %1,32" : "=r"(hudBase), "=r"(ammo) : "r"(owner));
                c = owner->chr;
                {
                    register int *dst = c + 154;
                    do {
                        *dst-- = 0;
                    } while (--ammo >= 0);
                }
            }
            c[65] = 0;
            chrResetAmmo((PrChr *)c);
            {
                register int arg asm("$4") = i;
                c[64] = 0;
                p->prop->scale = 1;
                __asm__("" : : "m"(p->prop->scale));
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
                    {
                        register RestartParms *parms asm("$3") = &(*(RestartParms *)curgameparms);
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
                    team = ((RestartParms *)curgameparms)->teams[i];
                    c[6] = team;
                    entry = (teamdata - 1)[team];
                    c[5] = entry[1];
                }
                    goto assigned;
                optional:
                    if (((RestartParms *)curgameparms)->flags & 1) {
                        {
                            int team;
                            register int *entry asm("$2");
                            team = ((RestartParms *)curgameparms)->teams[i];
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
            if (((RestartParms *)curgameparms)->flags & 1) {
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
            p->camPrev = 0;
            c[1130] = 0;
            p->view[0] = 0;
            p->view[1] = 0;
            p->view[2] = 0;
            p->view[3] = 0;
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
    currentplayer = (int *)((RestartPlayer *)players);
    playerAutoAimRestart();
}

/**
 * Allocates the player array for a new level and initialises the players.
 * @behavior Allocates lvnumplayers records of 1820 bytes into players and a 1296 byte auto aim
 *     target buffer for each, then calls playerRestart.
 */
void playerReset(void) {
    int i;
    players = (AaPlayer *)(memAlloc((lvnumplayers * 1820 + 15) & 0xfffffff0, 1));
    for (i = 0; i < lvnumplayers; i++) {
        PlayerPos *p = &((PlayerPos *)players)[i];
        p->scratch = memAlloc(1296, 1);
    }
    playerRestart();
}

/**
 * Takes away the guns a player holds in both hands.
 * @behavior Deletes each hand's gun prop with its two sub props (only when the gun prop exists),
 *     zeroes both hand states, the selected combo and both clip arrays.
 * @param player Player whose guns are removed. Its prop and character record MUST be set.
 */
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

/**
 * Sends every local player back to a start position.
 * @behavior Calls playerSetStartPos for each player, then sets its spawned and startPlaced fields
 *     to 1.
 */
void playerDirtyPosReset(void) {
    int i;
    for (i = 0; i < lvnumplayers; i++) {
        PlayerPos *p = &((PlayerPos *)players)[i];
        playerSetStartPos(p);
        p->spawned = 1;
        p->startPlaced = 1;
    }
}



void chrRespawn(PrChr *chr);
void chrClearGuns(PlayerDieChr *chr);
int bossCheckParm(const char *s);
void setAnim(TestProp *p, int anim, float, float);

void camSetMode(int mode);

/**
 * Brings the current player back to life after death.
 * @behavior For currentplayer: resets death state, HUD flash, character state, eye height, ammo
 *     and guns, picks first or third person camera, moves to a start position, clears look, target
 *     visibility, velocity and bob, sets the field of view to 60 and restarts animation 3.
 * @note The animation call is made twice, and the prop height is preserved across it. In mode 7
 *     one extra character field is zeroed.
 */
void playerRespawn(void) {
    PrChr *chr;
    float y;
    int i;
    ((PrPlayer *)currentplayer)->deathState = 0;
    chr = (PrChr *)((PrProp **)((PrPlayer *)currentplayer)->prop)[88];
    (((PrPlayer *)currentplayer)->index + ((PrHud *)hudparms))->unk10c = 0;
    (((PrPlayer *)currentplayer)->index + ((PrHud *)hudparms))->hitFlash = 0;
    chrRespawn(chr);
    ((PrPlayer *)currentplayer)->prop->flags |= 0x121;
    ((PrPlayer *)currentplayer)->flags &= ~3;
    ((PrPlayer *)currentplayer)->eyeheight = chrs[chr->def].eyeheight;
    chrResetAmmo(chr);
    if (!bossCheckParm(playerThirdPerson)) {
        camSetMode(0);
    } else {
        camSetMode(1);
    }
    chrClearGuns((PlayerDieChr *)chr);
    playerClearGuns((PlayerPos *)currentplayer);
    playerSetStartPos(currentplayer);
    ((PrPlayer *)currentplayer)->lookDelta[0] = 0;
    ((PrPlayer *)currentplayer)->lookDelta[1] = 0;
    ((PrPlayer *)currentplayer)->lookDelta[2] = 0;
    ((PrPlayer *)currentplayer)->lookDelta[3] = 0;
    for (i = 0; i < lvnumplayers + numactivechars; i++) {
        ((PrPlayer *)currentplayer)->targets[i].visible = 0;
    }
    ((PrPlayer *)currentplayer)->fov0 = 60.0f;
    ((PrPlayer *)currentplayer)->fov1 = 60.0f;
    ((PrPlayer *)currentplayer)->fov2 = 60.0f;
    ((PrPlayer *)currentplayer)->fov3 = 60.0f;
    y = ((PrPlayer *)currentplayer)->prop->y;
    setAnim((TestProp *)((PrPlayer *)currentplayer)->prop, 3, 0.0f, 2.0f);
    setAnim((TestProp *)((PrPlayer *)currentplayer)->prop, 3, 0.0f, 2.0f);
    ((PrPlayer *)currentplayer)->prop->y = y;
    ((PrPlayer *)currentplayer)->prop->ob->vel[0] = 0.0f;
    ((PrPlayer *)currentplayer)->prop->ob->vel[1] = 0.0f;
    ((PrPlayer *)currentplayer)->prop->ob->vel[2] = 0.0f;
    ((PrPlayer *)currentplayer)->prop->ob->pos1[0] = ((PrPlayer *)currentplayer)->pos[0];
    ((PrPlayer *)currentplayer)->prop->ob->pos1[1] = ((PrPlayer *)currentplayer)->pos[1];
    ((PrPlayer *)currentplayer)->prop->ob->pos1[2] = ((PrPlayer *)currentplayer)->pos[2];
    ((PrPlayer *)currentplayer)->prop->ob->pos2[0] = ((PrPlayer *)currentplayer)->pos[0];
    ((PrPlayer *)currentplayer)->prop->ob->pos2[1] = ((PrPlayer *)currentplayer)->pos[1];
    ((PrPlayer *)currentplayer)->prop->ob->pos2[2] = ((PrPlayer *)currentplayer)->pos[2];
    ((PrPlayer *)currentplayer)->unk6f0[0] = 0.0f;
    ((PrPlayer *)currentplayer)->unk6f0[1] = 0.0f;
    ((PrPlayer *)currentplayer)->bob = 0.0f;
    if (curgameparms[18] == 7) {
        chr->unkb54 = 0.0f;
    }
    ((PrPlayer *)currentplayer)->lastPos[0] = ((PrPlayer *)currentplayer)->pos[0];
    ((PrPlayer *)currentplayer)->lastPos[1] = ((PrPlayer *)currentplayer)->pos[1];
    ((PrPlayer *)currentplayer)->lastPos[2] = ((PrPlayer *)currentplayer)->pos[2];
    ((PrPlayer *)currentplayer)->spinAngle = 0.0f;
}


char *vafmt(const char *format, ...);
void playerMessage(PlayerWin *player, const unsigned char *message);
void hudMessage(int player, const char *message);

/**
 * Tells a killed player who killed them.
 * @behavior When the recorded killer is a character prop, shows a message naming it, or clears the
 *     message for a suicide, and calls hudMessage with null. Otherwise does nothing.
 * @param player Player who died.
 * @note Builds without VERSION_US_1_1 also pass a language string to the format.
 */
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
void statsKillMade(PlayerDieChr *killer, PlayerDieChr *victim);
void playerOnGroundDie(PlayerDie *p, int, int, int, int, int);

/**
 * Processes a player's death: effects, statistics and the fall.
 * @behavior Frees the spawn effect, calls statsKillMade and, unless deathState is 2,
 *     playerOnGroundDie.
 * @param p Player who died.
 * @param killer Prop that dealt the death, or null. Only a character prop (type 8) is credited.
 * @param param1 Weapon argument for chrSelectDeathAnim, or -1.
 * @param param2 Hit position argument for chrSelectDeathAnim.
 * @param param3 Hit direction argument for chrSelectDeathAnim.
 * @param param4 Hit part argument for chrSelectDeathAnim.
 * @param param5 Front hit flag for chrSelectDeathAnim.
 */
void playerDie(PlayerDie *p, PlayerDieProp *killer, int param1, int param2, int param3, int param4, int param5) {
    PlayerDieChr *chr = p->prop->chr;
    if (chr->spawnfx != 0) {
        specialfxFreePtr(chr->spawnfx);
        chr->spawnfx = 0;
    }
    statsKillMade((killer != 0 && killer->type == 8) ? killer->chr : 0, p->prop->chr);
    if (p->deathState != 2) {
        playerOnGroundDie(p, param1, param2, param3, param4, param5);
    }
}
void obInstResetOverride(void *object);
void chrSelectDeathAnim(PlayerDieProp *prop, int, int, int, int, int);
void chrClearGuns(PlayerDieChr *chr);
void camSetMode(int mode);
void ingamemenuStart(int player);

/**
 * Puts a dead player into the collapsing state.
 * @behavior Sets deathState to 4, clears player flag 0x20 and the animation override, starts the
 *     death animation, shows the kill message, removes all guns, selects camera mode 7 and in game
 *     mode 7 opens the in-game menu.
 * @param p Player who died.
 * @param param1 Weapon argument for chrSelectDeathAnim, or -1.
 * @param param2 Hit position argument for chrSelectDeathAnim.
 * @param param3 Hit direction argument for chrSelectDeathAnim.
 * @param param4 Hit part argument for chrSelectDeathAnim.
 * @param param5 Front hit flag for chrSelectDeathAnim.
 */
void playerOnGroundDie(PlayerDie *p, int param1, int param2, int param3, int param4, int param5) {
    p->deathState = 4;
    p->flags &= ~0x20;
    obInstResetOverride(p->prop->object);
    chrSelectDeathAnim(p->prop, param1, param2, param3, param4, param5);
    p->prop->chr->deathFlags = 0x20;
    playerDeathMessage(p);
    chrClearGuns(p->prop->chr);
    playerClearGuns((PlayerPos *)p);
    camSetMode(7);
    if (curgameparms[18] == 7) {
        ingamemenuStart(p->index);
    }
}


/**
 * Posts a timed message on a player's HUD, or removes the current one.
 * @behavior Copies the text into the player's HUD buffer and sets its timer (150 on EU, 180
 *     elsewhere). A null message only zeroes the timer.
 * @param player Player window record. Only its index is used.
 * @param message Null terminated text, or null to clear.
 * @note Text longer than 255 characters is cut to 255.
 */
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
/**
 * Rewinds the round-robin position of the auto aim tests.
 * @behavior Zeroes nexttestfrom and nexttestto, and autoaimskipframes in builds without
 *     VERSION_US_1_1.
 */
void playerAutoAimRestart(void) {
#ifndef VERSION_US_1_1
    autoaimskipframes = 0;
#endif
    nexttestfrom = 0;
    nexttestto = 0;
}
float sqrtf(float x);

/**
 * Measures how far a target is and how closely the aim points at it.
 * @behavior Writes out[1] and out[2] only.
 * @param a Aim vector, expected to be unit length.
 * @param dir Vector to the target.
 * @param[out] out Index 1 receives the dot of a with the unit of dir, index 2 the length of dir.
 * @hazard A zero dir divides by zero.
 */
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

void matrixTransRotY(float *m, float x, float y, float z, float ang);
void sceVu0MulMatrix(float *dst, float *a, float *b);
int bgLineTest(int room, float *start, float *dir, int type, float *o1, float *o2, float *o3, int flags, int a8, int a9);

/**
 * Advances the auto aim visibility scan by at most one line test.
 * @behavior Steps through player and character pairs, skipping self, team mates and inactive
 *     non-players. Scores the target's chest joint against the player's aim and, above 0.5, runs
 *     bgLineTest. Updates the target's visible flag and the character's target and flags.
 * @note Builds without VERSION_US_1_1 run once every four frames and also skip behavior 8192.
 *     VERSION_US_1_1 returns instead of moving to the next pair. The state 4 check reads
 *     currentplayer, not the scanning player.
 */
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
        p = &players[nexttestfrom];
        c = &chrinfo[nexttestto];
        t = &p->targets[nexttestto];
        prop = c->prop;
        t->visible = 0;
#ifdef VERSION_US_1_1
        if (p->prop->chr->team == c->team) {
            return;
        }
        if (nexttestto >= lvnumplayers) {
            if (c->behavior == 0 || (prop->flags & 0x80) || !(prop->flags & 0x0f000000) || (prop->flags & 0x100)) {
                return;
            }
        }
#else
        if (p->prop->chr->team == c->team) {
            continue;
        }
        if (nexttestto >= lvnumplayers) {
            if (c->behavior == 0 || c->behavior == 8192 || (prop->flags & 0x80) || !(prop->flags & 0x0f000000) || (prop->flags & 0x100)) {
                continue;
            }
        }
#endif
        matrixTransRotY(m1[0], prop->x, prop->y, prop->z, prop->angle * 3.1415927f / 180.0f);
        sceVu0MulMatrix(m2[0], m1[0], c->prop->obj->mtx[c->prop->obj->model->jointIndex]);
        pos[0] = m2[3][0];
        pos[1] = m2[3][1] - 0.15f;
        pos[2] = m2[3][2];
        dir[0] = pos[0] - p->pos[0];
        dir[1] = pos[1] - p->pos[1];
        dir[2] = pos[2] - p->pos[2];
        playerAutoAimCalc(p->aim, dir, (float *)t);
        if (t->score > 0.5f) {
            r = (AaHit *)bgLineTest(p->room, p->pos, dir, 0, 0, 0, 0, 120, 1, 0);
            found = 1;
            if (r == 0) {
                if (chrinfo[nexttestto].team != chrinfo[nexttestfrom].team && ((AaCur *)currentplayer)->state != 4) {
                    chrinfo[nexttestto].target = nexttestfrom;
                }
                t->visible = 1;
            } else if (r->kind == 2) {
                chrinfo[nexttestto].target = -1;
                chrinfo[nexttestto].flags |= 8;

            }
        } else {
            chrinfo[nexttestto].target = -1;
            chrinfo[nexttestto].flags |= 8;

        }
    }
}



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
    (a)[0] = (p)->x - ((ViewPlayer *)currentplayer)->pos[0]; \
    (a)[1] = (p)->y + 1.5f - ((ViewPlayer *)currentplayer)->pos[1]; \
    (a)[2] = (p)->z - ((ViewPlayer *)currentplayer)->pos[2]; \
}

/**
 * Runs the death camera of the current player: lower the eye and keep looking at someone
 * interesting.
 * @behavior Eases eye height, places the camera, and turns the view toward the focused character.
 *     After a delay, when the focus is self, dead or hidden, picks the visible living character
 *     closest to the view direction as the new focus. Writes aim and ipblur.
 * @note The scan delay is 20 (EU), 30 (US 1.1) or 24 timer units and the turn step also differs.
 *     Builds without VERSION_US_1_1 spread the scan over eight frames and only turn while the
 *     focus is another character.
 */
void playerDeathView(void) {
    AaProp *self;
    ViewActor *actor;
    int scan = 0, i;
#ifndef VERSION_US_1_1
    int tracking = 0;
    float goal[3];
#define VIEW_GOAL goal
#else
#define VIEW_GOAL ((ViewPlayer *)currentplayer)->goal
#endif
    float delta[3], unit[3];
    self = ((ViewPlayer *)currentplayer)->prop;
    actor = (ViewActor *)self->chr;
    ipblur[((ViewPlayer *)currentplayer)->index] = 0;
    ((ViewPlayer *)currentplayer)->eye += (((ViewPlayer *)currentplayer)->height - ((ViewPlayer *)currentplayer)->eye) / 35.0f;
    if (((ViewPlayer *)currentplayer)->height + ((ViewPlayer *)currentplayer)->bob - ((ViewPlayer *)currentplayer)->eye < ((ViewPlayer *)currentplayer)->minimum)
        ((ViewPlayer *)currentplayer)->eye = ((ViewPlayer *)currentplayer)->height + ((ViewPlayer *)currentplayer)->bob - ((ViewPlayer *)currentplayer)->minimum;
    ((ViewPlayer *)currentplayer)->pos[0] = ((ViewPlayer *)currentplayer)->origin[0];
    ((ViewPlayer *)currentplayer)->pos[1] = ((ViewPlayer *)currentplayer)->origin[1] + ((ViewPlayer *)currentplayer)->offset + ((ViewPlayer *)currentplayer)->bob;
    ((ViewPlayer *)currentplayer)->pos[2] = ((ViewPlayer *)currentplayer)->origin[2];
#ifndef VERSION_US_1_1
    if (!((ViewPlayer *)currentplayer)->scanning)
#endif
        ((ViewPlayer *)currentplayer)->timer += updateframesi;
    if (actor->focus) {
        if (actor->focus == self) {
#ifdef VERSION_US_1_1
            VIEW_COPY(VIEW_GOAL, ((ViewPlayer *)currentplayer)->dir);
#else
            if (!((ViewPlayer *)currentplayer)->scanning)
#endif
            if (((ViewPlayer *)currentplayer)->timer > VIEW_DELAY) {
                ((ViewPlayer *)currentplayer)->timer = 0;
                scan = 1;
            }
        } else {
            VIEW_DELTA(delta, actor->focus);
            if (!VIEW_ZERO(delta)) {
                VIEW_COPY(VIEW_GOAL, delta);
#ifndef VERSION_US_1_1
                tracking = 1;
                if (!((ViewPlayer *)currentplayer)->scanning)
#endif
                if (((ViewPlayer *)currentplayer)->timer > VIEW_DELAY) {
                    ((ViewPlayer *)currentplayer)->timer = 0;
                    if (((ViewChr *)actor->focus->chr)->flags & 32) scan = 1;
                    else if (bgLineTest(((ViewPlayer *)currentplayer)->room, ((ViewPlayer *)currentplayer)->pos, VIEW_GOAL, 0, 0, 0, 0, -3, 0, 0)) scan = 1;
                }
            }
        }
    }
#ifdef VERSION_US_1_1
    if (scan) {
        AaProp *best = 0;
        float bestDot = viewMin[0];
        ((ViewPlayer *)currentplayer)->timer = 0;
        VIEW_NORM(((ViewPlayer *)currentplayer)->dir);
#else
    if (scan) {
        ((ViewPlayer *)currentplayer)->scanning = 1;
        ((ViewPlayer *)currentplayer)->dot = viewMin[0];
        ((ViewPlayer *)currentplayer)->timer = 0;
        ((ViewPlayer *)currentplayer)->best = 0;
    }
    if (((ViewPlayer *)currentplayer)->scanning) {
#define best ((ViewPlayer *)currentplayer)->best
#define bestDot ((ViewPlayer *)currentplayer)->dot
#endif
        for (i = 0; i < numactivechars + lvnumplayers; i++) {
            ViewChr *candidate;
            AaProp *prop;
            float dot;
#ifndef VERSION_US_1_1
            if ((i & 7) != ((ViewPlayer *)currentplayer)->timer) continue;
#endif
            candidate = ((ViewChr *)chrinfo) + i;
            if ((candidate->flags & 32) || (candidate->state & 0x2010) || !candidate->state) continue;
            prop = candidate->prop;
            unit[0] = delta[0] = prop->x - ((ViewPlayer *)currentplayer)->pos[0];
            unit[1] = delta[1] = prop->y + 1.5f - ((ViewPlayer *)currentplayer)->pos[1];
            unit[2] = delta[2] = prop->z - ((ViewPlayer *)currentplayer)->pos[2];
            VIEW_NORM(unit);
            dot = ((ViewPlayer *)currentplayer)->dir[0] * unit[0] + ((ViewPlayer *)currentplayer)->dir[1] * unit[1] + ((ViewPlayer *)currentplayer)->dir[2] * unit[2];
            if (dot > bestDot && !bgLineTest(((ViewPlayer *)currentplayer)->room, ((ViewPlayer *)currentplayer)->pos, delta, 0, 0, 0, 0, -3, 0, 0)) {
                bestDot = dot;
                best = prop;
            }
        }
#ifdef VERSION_US_1_1
        if (best) actor->focus = best;
#else
        if (++((ViewPlayer *)currentplayer)->timer >= 8) {
            ((ViewPlayer *)currentplayer)->timer = 0;
            ((ViewPlayer *)currentplayer)->scanning = 0;
            if (best) actor->focus = best;
        }
#undef best
#undef bestDot
#endif
    }
#ifdef VERSION_US_1_1
    if (!VIEW_ZERO(((ViewPlayer *)currentplayer)->dir) && !VIEW_ZERO(VIEW_GOAL))
#else
    if (tracking)
#endif
    for (i = 0; i < updateframesi; i++) {
        float x, y, z, step;
#ifdef VERSION_US_1_1
        VIEW_NORM(((ViewPlayer *)currentplayer)->dir);
#endif
        VIEW_NORM(VIEW_GOAL);
        x = VIEW_GOAL[0] - ((ViewPlayer *)currentplayer)->dir[0];
        if (!(x >= 0)) x = -x;
        y = VIEW_GOAL[1] - ((ViewPlayer *)currentplayer)->dir[1];
        if (!(y >= 0)) y = -y;
        z = VIEW_GOAL[2] - ((ViewPlayer *)currentplayer)->dir[2];
        if (!(z >= 0)) z = -z;
        if (x > y && x > z) { if (x * VIEW_STEP > 0.1f) step = 0.1f / x; else step = VIEW_STEP; }
        else if (y > x && y > z) { if (y * VIEW_STEP > 0.1f) step = 0.1f / y; else step = VIEW_STEP; }
        else { if (z * VIEW_STEP > 0.1f) step = 0.1f / z; else step = VIEW_STEP; }
        ((ViewPlayer *)currentplayer)->dir[0] += step * (VIEW_GOAL[0] - ((ViewPlayer *)currentplayer)->dir[0]);
        ((ViewPlayer *)currentplayer)->dir[1] += step * (VIEW_GOAL[1] - ((ViewPlayer *)currentplayer)->dir[1]);
        ((ViewPlayer *)currentplayer)->dir[2] += step * (VIEW_GOAL[2] - ((ViewPlayer *)currentplayer)->dir[2]);
#ifndef VERSION_US_1_1
        if (!VIEW_ZERO(((ViewPlayer *)currentplayer)->dir)) VIEW_NORM(((ViewPlayer *)currentplayer)->dir);
#endif
    }
    VIEW_COPY(((ViewPlayer *)currentplayer)->aim, ((ViewPlayer *)currentplayer)->dir);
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
/**
 * Stub for drawing the players' view frustums.
 * @behavior Does nothing.
 */
void playerFrustrumGfx(void) {
}

/**
 * Stub for drawing player hit positions, called from level rendering.
 * @behavior Does nothing.
 */
void playerHitPosGfx(void) {
}


int joyNewBut(int pad);
int curAnim(TestProp *p, int anim);
void setAnim(TestProp *p, int anim, float, float);

/**
 * Debug control for browsing animations on the current player's prop.
 * @behavior Button but1 steps playanim through 223 to 442, but2 steps the prop's animslot through
 *     0 to 9. Starts playanim if not playing and writes the player's val into the prop x and y.
 */
void testanims(void) {
    TestProp *p = ((TestPlayer *)currentplayer)->prop;
    if (joyNewBut(((TestPlayer *)currentplayer)->playernum) & ((TestPlayer *)currentplayer)->but1) {
        playanim++;
        if (playanim >= 443) {
            playanim = 223;
        }
    }
    if (joyNewBut(((TestPlayer *)currentplayer)->playernum) & ((TestPlayer *)currentplayer)->but2) {
        p->animslot++;
        if (p->animslot >= 10) {
            p->animslot = 0;
        }
    }
    if (!curAnim(p, playanim)) {
        setAnim(p, playanim, 0.0f, 1.0f);
    }
    p->x = ((TestPlayer *)currentplayer)->val;
    p->y = ((TestPlayer *)currentplayer)->val;
}

double fabs(double);
float anglediff(float, float);
double atan(double);
int curAnimSlot1(TestProp *, int);
int curAnimSlot2(TestProp *, int);
void curAnimSpeed(int *, float);
void extractAnimRoot(TestProp *, float *, float *, float *, int);
#define ANIM_PLAYER ((AnimPlayer *)((TestPlayer *)currentplayer))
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
/**
 * Chooses the current player's body animation, facing and playback speed from its movement.
 * @behavior State 4 freezes body yaw to the heading. State 7 turns in place from the turn input.
 *     State 2 more than 1 above the floor plays 469. Otherwise picks idle, turn, walk, run or
 *     strafe animations (flag bit 0 selects a second set) and matches speed to root motion. Also
 *     eases the character weight value.
 * @param forward Forward movement input, full deflection 1. Negative is backward.
 * @param side Sideways movement input, full deflection 1.
 * @param turn Turn input, used only in state 7.
 */
void playerselectanim(float forward, float side, float turn) {
    PropMotion *prop = ANIM_PLAYER->prop;
    TestProp *p = (TestProp *)prop;
    ChrMotion *chr = prop->chr;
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
#endif
/**
 * Level shutdown hook for the player module.
 * @behavior Does nothing.
 */
void playerEnd(void) {
}

/**
 * Gives the signed turn from one heading to another the short way round.
 * @behavior Computes b - a and wraps it once by 360 degrees. No side effects.
 * @param a Start angle in degrees.
 * @param b End angle in degrees.
 * @return b - a, within -180 to 180 when a and b differ by at most 540 degrees.
 */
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

int bgLineTest(int room, float *start, float *dir, int type, float *o1, float *o2, float *o3, int flags, int a8,
               int a9);
void drawLine(float *a, float *b, unsigned int color, float w);

/**
 * Debug visualisation of a line test from the first player toward its target point.
 * @behavior Temporarily clears flag 0x20 of the player's character, runs bgLineTest from 1.5 above
 *     the player and draws a line when it hits something, in one colour for the recorded target
 *     and another for anything else.
 */
void debugtesthits(void) {
    float start[4];
    float end[4];
    float dir[4];
    float hit[4];
    float nrm[4];
    float aux[4];
    int r;
    int t;
    start[0] = ((DbgPlayer *)players)->x;
    start[1] = ((DbgPlayer *)players)->y + 1.5f;
    start[2] = ((DbgPlayer *)players)->z;
    ((DbgPlayer *)players)->chr->flags &= ~0x20;
    dir[0] = ((DbgPlayer *)players)->tx - ((DbgPlayer *)players)->x;
    dir[1] = ((DbgPlayer *)players)->ty - ((DbgPlayer *)players)->y;
    dir[2] = ((DbgPlayer *)players)->tz - ((DbgPlayer *)players)->z;
    end[0] = start[0] + dir[0];
    end[1] = start[1] + dir[1];
    end[2] = start[2] + dir[2];
    r = bgLineTest(((DbgPlayer *)players)->room, start, dir, 0, hit, nrm, aux, 48, 1, 0);
    t = ((DbgPlayer *)players)->target;
    ((DbgPlayer *)players)->chr->flags |= 0x20;
    if (r == t) {
        drawLine(start, hit, 0x640060, 0.0f);
    } else if (r != 0) {
        drawLine(start, end, 0x64000060, 0.0f);
    }
}
