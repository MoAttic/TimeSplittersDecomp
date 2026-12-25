#include "../../include/gun_layout.h"
#include "../../include/gun.h"
#include "../../include/bullet_layout.h"
#include "../../include/bullet.h"
#include "../../include/cartridge_layout.h"
#include "../../include/cartridge.h"
/* TimeSplitters (USA) v2.00, gun/gun.c. */
#include "../../include/debugmenu.h"
#include "../../include/enemy.h"
#include "../../include/game.h"
#include "../../include/lv.h"
#include "../../include/timer.h"

void gunRestart(void);
int getmostpowerfulcombo(GunHand *g);
int gunShouldKeepWithNoAmmo(GunChr *chr, int type);
int gunShouldSwitchTo(GunHand *g, int idx);
int gunLeftHandAble(GunHand *g);
int gunGetGunAmmo(GunChr *chr, int ammotype);
int soundStart(int sfx, float *position);
int soundDelayStartEx(int sfx, float *pos, int volume, int delay);
void changeToComboWithAmmo(GunHand *g);

/** Reserve limit and HUD icon texture of each ammo type. */
AmmoInfo ammoinfo[15] = {
    { 0, 0 },
    { 500, (int)"host0:textures/misc/ammo_small.qpm" },
    { 200, (int)"host0:textures/misc/ammo_big.qpm" },
    { 100, (int)"host0:textures/misc/ammo_shell.qpm" },
    { 200, (int)"host0:textures/misc/ammo_plasma.qpm" },
    { 30, (int)"host0:textures/misc/ammo_rocket.qpm" },
    { 20, (int)"host0:textures/misc/ammo_granade.qpm" },
    { 20, 0 },
    { 20, 0 },
    { 20, 0 },
    { 20, (int)"host0:textures/misc/ammo_brick.qpm" },
    { 20, (int)"host0:textures/misc/ammo_remote.qpm" },
    { 10, (int)"host0:textures/misc/ammo_timed.qpm" },
    { 10, (int)"host0:textures/misc/ammo_prox.qpm" },
    { 20, (int)"host0:textures/misc/ammo_tnt.qpm" },
};

#ifdef VERSION_US_1_1
/** Name of the gun that a level fixes, shown in the weapon set menus. */
char *fixedgunname = "Gun Turret";
#else
/** Text id of the name of the gun that a level fixes, shown in the weapon set menus. */
s16 fixedgunname = 771;
#endif

/**
 * Every gun: its models and ammo, two firing modes and first person placement.
 */
GunInfo guns[30] = {
    /* gun 0 */
    {
        390, 360, 360, 342, 1, 10, 50, 1,
        { 0.15f, -0.21f, -0.39f }, 6e+01f, 6e+01f,
        {
            {
#ifdef VERSION_EU
                2, 219, { 2, 17 },
#else
                2, 219, { 2, 20 },
#endif
                0.15f, 0.3f, 0.4f, 3.0f, 0.01f,
                1, 1, 113, 243, -1,
                0.07f, 1.0f, 0.5f,
                0.9f, -0.1f, 0.75f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.3f, 0.9f,
            },
            {
#ifdef VERSION_EU
                2, 219, { 2, 17 },
#else
                2, 219, { 2, 20 },
#endif
                0.15f, 0.3f, 0.4f, 3.0f, 0.01f,
                1, 1, 113, 243, -1,
                0.1f, 1.0f, 0.5f,
                0.9f, -0.1f, 0.75f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.45f, 0.8f,
            },
        },
        { 0.01f, 0.01f, 0.005f }, 1.0f,
        0, 1, 2, { -1, -1, -1, 0 }, { 2, -1, -1, -1 },
        1, 0, 0, 0,
    },
    /* gun 1 */
    {
        391, 361, 361, 343, 2, 30, 90, 14,
        { 0.31f, -0.33f, -0.55f }, 2e+01f, 2e+01f,
        {
            {
#ifdef VERSION_EU
                3, 218, { 7, 6 },
#else
                3, 218, { 8, 7 },
#endif
                0.15f, 0.2f, 0.4f, 4.0f, 0.01f,
                1, 1, 110, 247, -1,
                0.03f, 0.75f, 0.1f,
                0.8f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.004f, 0.98f, 0.005f, 0.9f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.4f, 0.8f,
            },
            {
#ifdef VERSION_EU
                3, 218, { 7, 6 },
#else
                3, 218, { 8, 7 },
#endif
                0.15f, 0.2f, 0.4f, 4.0f, 0.01f,
                1, 1, 110, 247, -1,
                0.05f, 0.5f, 0.1f,
                0.8f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.007f, 0.98f, 0.001f, 0.9f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.4f, 0.8f,
            },
        },
        { 0.01f, 0.01f, 0.005f }, 0.23f,
        0, 1, 2, { -1, -1, -1, 0 }, { -1, -1, -1, -1 },
        1, 0, 0, 0,
    },
    /* gun 2 */
    {
        392, 362, 362, 343, 2, 30, 90, 14,
        { 0.2f, -0.27f, -0.31f }, 3e+01f, 3e+01f,
        {
            {
#ifdef VERSION_EU
                3, 218, { 5, 6 },
#else
                3, 218, { 6, 7 },
#endif
                0.15f, 0.25f, 0.4f, 4.0f, 0.01f,
                1, 1, 106, 246, -1,
                0.03f, 0.75f, 0.1f,
                0.8f, -0.02f, 0.8f,
                0.0f, 0.0f, 0.007f, 0.98f, 0.001f, 0.9f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.25f, 0.8f,
            },
            {
#ifdef VERSION_EU
                3, 218, { 5, 6 },
#else
                3, 218, { 6, 7 },
#endif
                0.15f, 0.25f, 0.4f, 4.0f, 0.01f,
                1, 1, 106, 246, -1,
                0.05f, 0.5f, 0.1f,
                0.8f, -0.02f, 0.8f,
                0.0f, 0.0f, 0.01f, 0.98f, 0.002f, 0.9f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.25f, 0.8f,
            },
        },
        { 0.01f, 0.01f, 0.005f }, 0.23f,
        0, 1, 2, { -1, -1, -1, 0 }, { 1, -1, -1, -1 },
        2, 0, 0, 0,
    },
    /* gun 3 */
    {
        393, 363, 363, 342, 2, 5, 30, 6,
        { 0.25f, -0.28f, -0.46f }, 2e+01f, 8.0f,
        {
            {
#ifdef VERSION_EU
                3, 218, { 17, 50 },
#else
                3, 218, { 20, 60 },
#endif
                0.15f, 0.45f, 0.2f, 8.0f, 0.001f,
                1, 1, 112, 253, -1,
                0.1f, 0.0f, 0.0f,
                0.8f, -0.1f, 0.95f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.95f, 0.6f,
            },
            {
#ifdef VERSION_EU
                3, 218, { 17, 50 },
#else
                3, 218, { 20, 60 },
#endif
                0.15f, 0.45f, 0.2f, 8.0f, 0.001f,
                1, 1, 112, 253, -1,
                0.12f, 0.0f, 0.0f,
                0.8f, -0.1f, 0.95f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                1.0f, 0.7f,
            },
        },
        { 0.01f, 0.01f, 0.005f }, 1.0f,
        0, 1, 2, { -1, -1, -1, 0 }, { 2, -1, -1, -1 },
        1, 0, 0, 0,
    },
    /* gun 4 */
    {
        394, 364, 364, 345, 4, 20, 60, 1,
        { 0.17f, -0.24f, -0.41f }, 6e+01f, 6e+01f,
        {
            {
#ifdef VERSION_EU
                5, 218, { 9, 13 },
#else
                5, 218, { 10, 15 },
#endif
                0.0f, 0.4f, 0.45f, 2.5f, 0.01f,
                1, 1, 117, 238, -1,
                0.06f, 0.5f, 0.25f,
                0.8f, -0.2f, 0.85f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.6f, 0.85f,
            },
            {
#ifdef VERSION_EU
                5, 218, { 9, 9 },
#else
                5, 218, { 10, 10 },
#endif
                0.5f, 0.2f, 0.55f, 0.4f, 0.01f,
                1, 1, 117, 239, -1,
                0.08f, 0.5f, 0.25f,
                0.8f, -0.2f, 0.85f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.6f, 0.85f,
            },
        },
        { 0.01f, 0.01f, 0.005f }, 1.0f,
        0, -1, -1, { -1, -1, -1, -1 }, { 1, -1, -1, -1 },
        -1, 0, 0, 0,
    },
    /* gun 5 */
    {
        395, 365, 365, 345, 4, 20, 60, 14,
        { 0.31f, -0.3f, -0.55f }, 6e+01f, 6e+01f,
        {
            {
#ifdef VERSION_EU
                6, 218, { 7, 7 },
#else
                6, 218, { 8, 8 },
#endif
                0.4f, 0.15f, 0.3f, 2.0f, 0.01f,
                1, 1, 118, 236, -1,
                0.06f, 0.5f, 0.0f,
                0.8f, -0.2f, 0.85f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.6f, 0.85f,
            },
            {
#ifdef VERSION_EU
                6, 218, { 7, 5 },
#else
                6, 218, { 8, 6 },
#endif
                0.4f, 0.15f, 0.3f, 2.0f, 0.01f,
                1, 1, 118, 236, -1,
                0.08f, 0.5f, 0.0f,
                0.8f, -0.2f, 0.85f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.45f, 0.75f,
            },
        },
        { 0.01f, 0.01f, 0.005f }, 1.0f,
        0, -1, -1, { -1, -1, -1, 0 }, { 3, -1, -1, -1 },
        1, 0, 0, 0,
    },
    /* gun 6 */
    {
        396, 366, 366, 345, 4, 50, 150, 10,
        { 0.29f, -0.31f, -0.47f }, 6e+01f, 6e+01f,
        {
            {
#ifdef VERSION_EU
                7, 221, { 7, 7 },
#else
                7, 221, { 8, 8 },
#endif
                0.15f, 0.3f, 0.5f, 2.2f, 0.01f,
                1, 1, 119, 237, -1,
                0.03f, 0.75f, 0.1f,
                0.8f, -0.16f, 0.65f,
                0.0f, 0.0f, 0.01f, 0.98f, 0.005f, 0.9f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.4f, 0.5f,
            },
            {
#ifdef VERSION_EU
                12, -1, { 25, 50 },
#else
                12, -1, { 30, 60 },
#endif
                0.15f, 0.3f, 0.5f, 1.2f, 0.04f,
                10, 10, 107, 234, -1,
                0.05f, 0.5f, 0.1f,
                0.8f, -0.16f, 0.65f,
                0.0f, 0.0f, 0.015f, 0.98f, 0.005f, 0.9f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.6f, 0.8f,
            },
        },
        { 0.01f, 0.01f, 0.005f }, 0.23f,
        0, 1, 2, { -1, -1, -1, 0 }, { 3, -1, -1, -1 },
        1, 0, 0, 0,
    },
    /* gun 7 */
    {
        397, 367, 367, 342, 1, 20, 60, 1,
        { 0.17f, -0.22f, -0.42f }, 6e+01f, 6e+01f,
        {
            {
#ifdef VERSION_EU
                2, 221, { 5, 7 },
#else
                2, 221, { 6, 8 },
#endif
                0.15f, 0.2f, 0.5f, 3.5f, 0.01f,
                1, 1, 108, 249, -1,
                0.03f, 0.75f, 0.1f,
                0.8f, -0.07f, 0.7f,
                0.0f, 0.0f, 0.01f, 0.98f, 0.004f, 0.9f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.45f, 0.7f,
            },
            {
#ifdef VERSION_EU
                2, 221, { 7, 10 },
#else
                2, 221, { 8, 12 },
#endif
#ifdef VERSION_US_1_1
                0.999f, 0.8f, 0.9f, 1.0f, 0.01f,
#else
                0.999f, 0.8f, 0.5f, 1.0f, 0.01f,
#endif
                1, 1, 108, 249, -1,
                0.05f, 0.5f, 0.1f,
                0.8f, -0.07f, 0.7f,
                0.0f, 0.0f, 0.015f, 0.98f, 0.005f, 0.9f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.6f, 0.8f,
            },
        },
        { 0.01f, 0.01f, 0.005f }, 0.4f,
        0, 1, 2, { -1, -1, -1, 0 }, { 2, -1, -1, -1 },
        1, 0, 0, 0,
    },
    /* gun 8 */
    {
        398, 368, 368, 346, 5, -1, 15, 6,
        { 0.2f, -0.27f, -0.41f }, 6e+01f, 6e+01f,
        {
            {
#ifdef VERSION_EU
                8, 218, { 25, 50 },
#else
                8, 218, { 30, 60 },
#endif
                0.0f, 0.5f, 1.0f, 0.8f, 0.01f,
                1, 1, 190, 250, -1,
                0.05f, 0.1f, 0.0f,
                0.95f, -0.17f, 0.9f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.7f, 0.9f,
            },
            {
#ifdef VERSION_EU
                9, 218, { 75, 100 },
#else
                9, 218, { 90, 120 },
#endif
                0.0f, 0.5f, 1.3f, 0.3f, 0.08f,
                3, 3, 190, 250, -1,
                0.05f, 0.1f, 0.0f,
                0.99f, -0.17f, 0.9f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.9f, 0.9f,
            },
        },
        { 0.01f, 0.01f, 0.005f }, 1.0f,
        0, -1, -1, { -1, -1, -1, -1 }, { 1, -1, -1, -1 },
        -1, 0, 0, 20,
    },
    /* gun 9 */
    {
        399, 369, 369, 342, 1, 15, 45, 1,
        { 0.27f, -0.38f, -0.51f }, 6e+01f, 6e+01f,
        {
            {
#ifdef VERSION_EU
                2, 218, { 9, 10 },
#else
                2, 218, { 10, 12 },
#endif
                0.15f, 0.3f, 0.26f, 3.0f, 0.01f,
                1, 1, 115, 241, -1,
                0.13f, 0.7f, 2.0f,
                0.85f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 24.0f, 7e+01f, 0.8f, 0.0f, 0.0f, 0.0f,
                0.6f, 0.75f,
            },
            {
#ifdef VERSION_EU
                2, 218, { 9, 20 },
#else
                2, 218, { 10, 24 },
#endif
                0.15f, 0.3f, 0.26f, 3.0f, 0.01f,
                1, 1, 115, 241, -1,
                0.18f, 0.7f, 2.0f,
                0.85f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 24.0f, 7e+01f, 0.8f, 0.0f, 0.0f, 0.0f,
                0.6f, 0.75f,
            },
        },
        { 0.01f, 0.01f, 0.005f }, 0.23f,
        0, 1, 2, { -1, 3, -1, 0 }, { -1, -1, 2, 0 },
        1, 5, 1, 0,
    },
    /* gun 10 */
    {
        400, 370, 370, 343, 2, 60, 300, 14,
        { 0.21f, -0.27f, -0.29f }, 6e+01f, 6e+01f,
        {
            {
#ifdef VERSION_EU
                3, 218, { 5, 5 },
#else
                3, 218, { 6, 6 },
#endif
                0.15f, 0.2f, 0.55f, 1.5f, 0.01f,
                1, 1, 148, 254, -1,
                0.005f, 1.0f, 0.1f,
                0.7f, 0.0f, 0.0f,
                8.0f, 0.985f, 0.007f, 0.98f, 0.001f, 0.9f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.65f, 0.8f,
            },
            {
                3, 218, { 4, 4 },
                0.15f, 0.2f, 0.55f, 2.5f, 0.05f,
                1, 1, 148, 254, -1,
                0.01f, 1.0f, 0.1f,
                0.6f, 0.0f, 0.0f,
                12.0f, 0.98f, 0.01f, 0.98f, 0.002f, 0.9f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.65f, 0.8f,
            },
        },
        { 0.01f, 0.01f, 0.005f }, 0.23f,
        1, 2, 3, { 0, -1, -1, 4 }, { -1, 1, -1, -1 },
        2, 0, 0, 0,
    },
    /* gun 11 */
    {
        401, 371, 371, 347, 6, 8, 24, 2,
        { 0.19f, -0.24f, -0.37f }, 6e+01f, 6e+01f,
        {
            {
#ifdef VERSION_EU
                11, 218, { 25, 50 },
#else
                11, 218, { 30, 60 },
#endif
                0.0f, 1.0f, 0.1f, 0.85f, 0.05f,
                1, 1, 111, 252, -1,
                0.05f, 0.1f, 0.0f,
                0.95f, -0.25f, 0.95f,
                4.57f, 0.9f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.75f, 0.9f,
            },
            {
#ifdef VERSION_EU
                10, 218, { 25, 50 },
#else
                10, 218, { 30, 60 },
#endif
                0.0f, 1.0f, 0.1f, 0.75f, 0.05f,
                1, 1, 111, 252, -1,
                0.05f, 0.1f, 0.0f,
                0.95f, -0.25f, 0.95f,
                4.57f, 0.9f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.8f, 0.9f,
            },
        },
        { 0.01f, 0.01f, 0.005f }, 1.0f,
        0, -1, -1, { 2, -1, -1, -1 }, { 10, 1, -1, -1 },
        -1, 0, 0, 15,
    },
    /* gun 12 */
    {
        402, 372, 372, 345, 4, 10, 30, 6,
        { 0.22f, -0.26f, -0.37f }, 2e+01f, 5.0f,
        {
            {
#ifdef VERSION_EU
                5, 221, { 25, 50 },
#else
                5, 221, { 30, 60 },
#endif
                0.15f, 0.75f, 0.15f, 15.0f, 0.001f,
                1, 1, 120, 244, -1,
                0.2f, 0.5f, 0.0f,
                0.8f, -0.25f, 0.9f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.95f, 0.5f,
            },
            {
#ifdef VERSION_EU
                5, 221, { 25, 50 },
#else
                5, 221, { 30, 60 },
#endif
                0.15f, 0.75f, 0.15f, 15.0f, 0.001f,
                1, 1, 120, 244, -1,
                0.3f, 0.5f, 0.0f,
                0.8f, -0.25f, 0.9f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                1.0f, 0.6f,
            },
        },
        { 0.01f, 0.01f, 0.005f }, 0.4f,
        0, 1, 2, { -1, -1, -1, 0 }, { 3, -1, -1, -1 },
        1, 0, 0, 0,
    },
    /* gun 13 */
    {
        403, 373, 373, 347, 7, 8, 24, 2,
        { 0.19f, -0.26f, -0.37f }, 6e+01f, 6e+01f,
        {
            {
#ifdef VERSION_EU
                13, 218, { 25, 50 },
#else
                13, 218, { 30, 60 },
#endif
                0.15f, 1.0f, 0.1f, 0.35f, 0.05f,
                1, 1, 111, 234, -1,
                0.03f, 0.6f, 0.0f,
                0.9f, -0.25f, 0.95f,
                4.57f, 0.9f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.0f, 0.0f,
            },
            {
#ifdef VERSION_EU
                13, 218, { 25, 50 },
#else
                13, 218, { 30, 60 },
#endif
                0.15f, 1.0f, 0.1f, 0.35f, 0.05f,
                1, 1, 111, 234, -1,
                0.03f, 0.6f, 0.0f,
                0.9f, -0.25f, 0.95f,
                4.57f, 0.9f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.0f, 0.0f,
            },
        },
        { 0.01f, 0.01f, 0.005f }, 1.0f,
        0, -1, -1, { 2, -1, -1, -1 }, { 10, -1, -1, -1 },
        -1, 0, 0, 15,
    },
    /* gun 14 */
    {
        404, 374, 351, 351, 13, 0, 10, 1,
        { 0.2f, -0.28f, -0.36f }, 6e+01f, 6e+01f,
        {
            {
#ifdef VERSION_EU
                16, 218, { 34, 34 },
#else
                16, 218, { 40, 40 },
#endif
                0.15f, 1.0f, 0.2f, 0.35f, 0.01f,
                1, 1, 139, 234, -1,
                0.0f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.1f, 0.1f,
            },
            {
#ifdef VERSION_EU
                16, 218, { 34, 34 },
#else
                16, 218, { 40, 40 },
#endif
                0.15f, 1.0f, 0.2f, 0.35f, 0.01f,
                1, 1, 139, 234, -1,
                0.0f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.1f, 0.1f,
            },
        },
        { 0.01f, 0.01f, 0.005f }, 1.0f,
        -1, -1, -1, { -1, -1, -1, -1 }, { -1, -1, -1, -1 },
        -1, 0, 0, 0,
    },
    /* gun 15 */
    {
        405, 375, 349, 349, 11, 0, 10, 1,
        { 0.27f, -0.27f, -0.52f }, 6e+01f, 6e+01f,
        {
            {
#ifdef VERSION_EU
                14, 218, { 34, 34 },
#else
                14, 218, { 40, 40 },
#endif
                0.15f, 1.0f, 0.1f, 0.35f, 0.05f,
                1, 1, 139, 234, -1,
                0.0f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.1f, 0.1f,
            },
            {
#ifdef VERSION_EU
                14, 218, { 9, 9 },
#else
                14, 218, { 10, 10 },
#endif
                0.15f, 1.0f, 0.1f, 0.35f, 0.05f,
                1, 1, 139, 234, -1,
                0.0f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.1f, 0.1f,
            },
        },
        { 0.01f, 0.01f, 0.005f }, 1.0f,
        -1, -1, -1, { -1, -1, -1, -1 }, { -1, -1, -1, -1 },
        -1, 0, 0, 0,
    },
    /* gun 16 */
    {
        406, 376, 350, 350, 12, 0, 10, 1,
        { 0.27f, -0.33f, -0.52f }, 6e+01f, 6e+01f,
        {
            {
#ifdef VERSION_EU
                15, 218, { 34, 34 },
#else
                15, 218, { 40, 40 },
#endif
                0.15f, 1.0f, 0.1f, 0.35f, 0.05f,
                1, 1, 139, 234, -1,
                0.0f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.1f, 0.1f,
            },
            {
#ifdef VERSION_EU
                15, 218, { 34, 34 },
#else
                15, 218, { 40, 40 },
#endif
                0.15f, 1.0f, 0.1f, 0.35f, 0.05f,
                1, 1, 139, 234, -1,
                0.0f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.1f, 0.1f,
            },
        },
        { 0.01f, 0.01f, 0.005f }, 1.0f,
        -1, -1, -1, { -1, -1, -1, -1 }, { -1, -1, -1, -1 },
        -1, 0, 0, 0,
    },
    /* gun 17 */
    {
        407, 407, 350, 350, 12, 0, 10, 1,
        { 0.29f, -0.33f, -0.73f }, 6e+01f, 6e+01f,
        {
            {
#ifdef VERSION_EU
                15, 218, { 50, 50 },
#else
                15, 218, { 60, 60 },
#endif
                0.15f, 1.0f, 0.1f, 0.35f, 0.05f,
                1, 1, 139, 234, -1,
                0.0f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.1f, 0.1f,
            },
            {
#ifdef VERSION_EU
                15, 218, { 50, 50 },
#else
                15, 218, { 60, 60 },
#endif
                0.15f, 1.0f, 0.1f, 0.35f, 0.05f,
                1, 1, 139, 234, -1,
                0.0f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.1f, 0.1f,
            },
        },
        { 0.01f, 0.01f, 0.005f }, 1.0f,
        -1, -1, -1, { -1, -1, -1, -1 }, { -1, -1, -1, -1 },
        -1, 0, 0, 0,
    },
    /* gun 18 */
    {
        408, 378, 352, 352, 14, 0, 10, 1,
        { 0.75f, -0.6f, -1.06f }, 6e+01f, 6e+01f,
        {
            {
#ifdef VERSION_EU
                17, 218, { 34, 34 },
#else
                17, 218, { 40, 40 },
#endif
                0.15f, 5.0f, 0.1f, 0.35f, 0.05f,
                1, 1, 139, 234, -1,
                0.0f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.1f, 0.1f,
            },
            {
#ifdef VERSION_EU
                18, 218, { 34, 34 },
#else
                18, 218, { 40, 40 },
#endif
                0.15f, 5.0f, 0.1f, 0.2f, 0.05f,
                1, 1, 139, 234, -1,
                0.0f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.1f, 0.1f,
            },
        },
        { 0.01f, 0.01f, 0.005f }, 1.0f,
        -1, -1, -1, { -1, -1, -1, -1 }, { -1, -1, -1, -1 },
        -1, 0, 0, 0,
    },
    /* gun 19 */
    {
        409, 379, 379, 342, 1, 32, 128, 14,
        { 0.22f, -0.23f, -0.45f }, 6e+01f, 6e+01f,
        {
            {
#ifdef VERSION_EU
                2, 218, { 6, 6 },
#else
                2, 218, { 7, 7 },
#endif
                0.15f, 0.2f, 0.25f, 2.5f, 0.01f,
                1, 1, 116, 245, -1,
                0.06f, 0.5f, 0.05f,
                0.8f, -0.15f, 0.8f,
                0.0f, 0.0f, 0.007f, 0.98f, 0.001f, 0.9f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.85f, 0.6f,
            },
            {
#ifdef VERSION_EU
                2, 218, { 13, 13 },
#else
                2, 218, { 15, 15 },
#endif
                0.15f, 0.2f, 0.25f, 3.5f, 0.002f,
                1, 1, 116, 245, -1,
                0.08f, 0.5f, 0.05f,
                0.8f, -0.15f, 0.8f,
                0.0f, 0.0f, 0.01f, 0.98f, 0.002f, 0.9f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.85f, 0.6f,
            },
        },
        { 0.01f, 0.01f, 0.005f }, 0.5f,
        0, 1, 2, { -1, -1, -1, 0 }, { 2, -1, -1, -1 },
        1, 0, 0, 0,
    },
    /* gun 20 */
    {
        410, 380, 380, 344, 3, 8, 40, 6,
        { 0.23f, -0.25f, -0.36f }, 6e+01f, 6e+01f,
        {
            {
#ifdef VERSION_EU
                4, 220, { 13, 17 },
#else
                4, 220, { 15, 20 },
#endif
                0.0f, 0.3f, 0.6f, 3.0f, 0.03f,
                1, 1, 189, 248, -1,
                0.3f, 0.5f, 0.1f,
                0.9f, -0.015f, 1.0f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                1.0f, 0.65f,
            },
            {
#ifdef VERSION_EU
                4, 220, { 13, 17 },
#else
                4, 220, { 15, 20 },
#endif
                0.0f, 0.3f, 0.6f, 3.0f, 0.06f,
                1, 1, 189, 248, -1,
                0.35f, 0.5f, 0.1f,
                0.9f, -0.015f, 1.0f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                1.0f, 0.7f,
            },
        },
        { 0.01f, 0.01f, 0.005f }, 0.7f,
        0, 1, 2, { -1, -1, -1, 0 }, { 2, -1, -1, -1 },
        1, 0, 0, 0,
    },
    /* gun 21 */
    {
        411, 381, 381, 342, 1, 20, 160, 1,
        { 0.15f, -0.22f, -0.38f }, 6e+01f, 6e+01f,
        {
            {
#ifdef VERSION_EU
                2, 219, { 5, 5 },
#else
                2, 219, { 6, 6 },
#endif
                0.15f, 0.2f, 0.35f, 3.0f, 0.01f,
                1, 1, 147, 242, -1,
                0.06f, 0.5f, 0.1f,
                0.8f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.7f, 0.6f,
            },
            {
#ifdef VERSION_EU
                2, 219, { 5, 5 },
#else
                2, 219, { 6, 6 },
#endif
                0.15f, 0.2f, 0.35f, 3.0f, 0.01f,
                1, 1, 147, 242, -1,
                0.08f, 0.5f, 0.1f,
                0.8f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.7f, 0.6f,
            },
        },
        { 0.01f, 0.01f, 0.005f }, 0.23f,
        0, 1, 2, { -1, -1, -1, 0 }, { -1, -1, -1, -1 },
        1, 0, 0, 0,
    },
    /* gun 22 */
    {
        412, 382, 382, 344, 3, -1, 30, 2,
        { 0.16f, -0.19f, -0.29f }, 6e+01f, 6e+01f,
        {
            {
#ifdef VERSION_EU
                4, 218, { 50, 50 },
#else
                4, 218, { 60, 60 },
#endif
                0.0f, 0.2f, 0.4f, 2.0f, 0.05f,
                1, 1, 109, 235, -1,
                0.3f, 0.7f, 0.1f,
                0.87f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 12.0f, 9e+01f, 1.0f, 6.0f, 9e+01f, 1.0f,
                0.55f, 0.8f,
            },
            {
#ifdef VERSION_EU
                4, 218, { 50, 50 },
#else
                4, 218, { 60, 60 },
#endif
                0.0f, 0.2f, 0.4f, 2.0f, 0.15f,
                1, 1, 109, 235, -1,
                0.4f, 0.7f, 0.1f,
                0.85f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 12.0f, 9e+01f, 1.0f, 6.0f, 9e+01f, 1.0f,
                1.0f, 0.8f,
            },
        },
        { 0.01f, 0.01f, 0.005f }, 1.0f,
        2, -1, -1, { -1, 1, 0, 2 }, { -1, -1, 3, 2 },
        1, 4, 2, 20,
    },
    /* gun 23 */
    {
        413, 383, 383, 342, 1, 6, 36, 1,
        { 0.3f, -0.37f, -0.53f }, 6e+01f, 6e+01f,
        {
            {
#ifdef VERSION_EU
                2, 218, { 17, 34 },
#else
                2, 218, { 20, 40 },
#endif
                0.15f, 0.5f, 0.2f, 4.0f, 0.002f,
                1, 1, 114, 240, -1,
                0.18f, 1.0f, 0.3f,
                0.9f, 0.0f, 0.0f,
                8.0f, 0.9f, 0.0f, 0.0f, 0.0f, 0.0f, -2e+01f, -7e+01f, 0.7f, 0.0f, 0.0f, 0.0f,
                0.45f, 0.7f,
            },
            {
#ifdef VERSION_EU
                2, 218, { 25, 50 },
#else
                2, 218, { 30, 60 },
#endif
                0.15f, 0.5f, 0.2f, 4.0f, 0.01f,
                1, 1, 114, 240, -1,
                0.23f, 1.0f, 0.3f,
                0.9f, 0.0f, 0.0f,
                8.0f, 0.9f, 0.0f, 0.0f, 0.0f, 0.0f, -2e+01f, -7e+01f, 0.7f, 0.0f, 0.0f, 0.0f,
                0.7f, 0.75f,
            },
        },
        { 0.01f, 0.01f, 0.005f }, 1.0f,
        0, -1, -1, { 2, 1, -1, 0 }, { -1, 3, 2, -1 },
        1, 4, 1, 0,
    },
    /* gun 24 */
    {
        414, 384, 384, 344, 3, 2, 24, 6,
        { 0.27f, -0.37f, -0.55f }, 6e+01f, 6e+01f,
        {
            {
#ifdef VERSION_EU
                4, 218, { 10, 20 },
#else
                4, 218, { 12, 25 },
#endif
                0.0f, 0.5f, 0.7f, 2.0f, 0.03f,
                1, 1, 104, 251, -1,
                0.2f, 0.7f, 0.1f,
                0.9f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.95f, 0.75f,
            },
            {
#ifdef VERSION_EU
                4, 218, { 10, 20 },
#else
                4, 218, { 12, 25 },
#endif
                0.0f, 0.5f, 0.7f, 2.0f, 0.08f,
                1, 1, 104, 251, -1,
                0.25f, 0.7f, 0.1f,
                0.9f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                1.0f, 0.8f,
            },
        },
        { 0.01f, 0.01f, 0.005f }, 1.0f,
        2, -1, -1, { -1, -1, -1, 0 }, { -1, -1, -1, -1 },
        1, 0, 0, 0,
    },
    /* gun 25 */
    {
        415, 385, 348, 348, 10, 0, 20, 1,
        { 0.4f, -0.37f, -0.8f }, 6e+01f, 6e+01f,
        {
            {
#ifdef VERSION_EU
                19, 218, { 33, 33 },
#else
                19, 218, { 40, 40 },
#endif
                0.15f, 0.4f, 0.7f, 0.2f, 0.05f,
                1, 1, 139, 234, -1,
                0.0f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.1f, 0.1f,
            },
            {
#ifdef VERSION_EU
                19, 218, { 33, 33 },
#else
                19, 218, { 40, 40 },
#endif
                0.24f, 0.3f, 0.7f, 0.2f, 0.05f,
                1, 1, 139, 234, -1,
                0.0f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.1f, 0.1f,
            },
        },
        { 0.01f, 0.01f, 0.005f }, 1.0f,
        -1, -1, -1, { -1, -1, -1, -1 }, { -1, -1, -1, -1 },
        -1, 0, 0, 0,
    },
    /* gun 26 */
    {
        395, 365, 365, 345, 4, 20, 20, 2,
        { 0.31f, -0.3f, -0.55f }, 6e+01f, 6e+01f,
        {
            {
#ifdef VERSION_EU
                6, 218, { 7, 7 },
#else
                6, 218, { 8, 8 },
#endif
                0.25f, 0.5f, 2.0f, 0.1f, 0.01f,
                1, 1, 173, 236, -1,
                0.06f, 0.5f, 0.0f,
                0.8f, -0.2f, 0.85f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.9f, 0.8f,
            },
            {
#ifdef VERSION_EU
                7, 218, { 7, 5 },
#else
                7, 218, { 8, 6 },
#endif
                0.25f, 0.5f, 2.0f, 0.1f, 0.01f,
                1, 1, 118, 236, -1,
                0.08f, 0.5f, 0.0f,
                0.8f, -0.2f, 0.85f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                1.0f, 0.8f,
            },
        },
        { 0.01f, 0.01f, 0.005f }, 1.0f,
        0, -1, -1, { -1, -1, -1, 0 }, { 3, -1, -1, -1 },
        1, 0, 0, 0,
    },
    /* gun 27 */
    {
        417, 360, 360, 343, 2, 30, 90, 1,
        { 0.31f, -0.33f, -0.55f }, 2e+01f, 2e+01f,
        {
            {
                7, 218, { 5, 4 },
                0.0f, 0.5f, 1.0f, 4.0f, 0.03f,
                1, 1, 216, 247, -1,
                0.03f, 0.75f, 0.1f,
                0.8f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.004f, 0.98f, 0.005f, 0.9f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.6f, 0.8f,
            },
            {
#ifdef VERSION_EU
                6, 218, { 14, 14 },
#else
                6, 218, { 17, 16 },
#endif
                0.0f, 0.4f, 1.0f, 4.0f, 0.001f,
                1, 1, 216, 247, -1,
                0.05f, 0.5f, 0.1f,
                0.8f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.007f, 0.98f, 0.001f, 0.9f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.65f, 0.8f,
            },
        },
        { 0.01f, 0.01f, 0.005f }, 1.0f,
        -1, -1, -1, { -1, -1, -1, -1 }, { -1, -1, -1, -1 },
        -1, 0, 0, 0,
    },
    /* gun 28 */
    {
        418, 360, 360, 342, 1, 10, 40, 1,
        { 0.23f, -0.18f, -0.24f }, 6e+01f, 6e+01f,
        {
            {
                2, 218, { 60, 60 },
                0.15f, 0.2f, 0.2f, 1.0f, 0.01f,
                1, 1, 113, 243, -1,
                0.06f, 0.5f, 0.0f,
                0.8f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.0f, 0.0f,
            },
            {
                2, 218, { 60, 60 },
                0.15f, 0.2f, 0.2f, 1.0f, 0.01f,
                1, 1, 113, 243, -1,
                0.08f, 0.5f, 0.0f,
                0.8f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.0f, 0.0f,
            },
        },
        { 0.01f, 0.01f, 0.005f }, 1.0f,
        -1, -1, -1, { -1, -1, -1, -1 }, { -1, -1, -1, -1 },
        -1, 0, 0, 0,
    },
    /* gun 29 */
    {
        419, 360, 360, 342, 1, 10, 40, 1,
        { 0.23f, -0.18f, -0.24f }, 6e+01f, 6e+01f,
        {
            {
                2, 218, { 60, 60 },
                0.15f, 0.2f, 0.2f, 1.0f, 0.01f,
                1, 1, 113, 243, -1,
                0.06f, 0.5f, 0.0f,
                0.8f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.0f, 0.0f,
            },
            {
                2, 218, { 60, 60 },
                0.15f, 0.2f, 0.2f, 1.0f, 0.01f,
                1, 1, 113, 243, -1,
                0.08f, 0.5f, 0.0f,
                0.8f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                0.0f, 0.0f,
            },
        },
        { 0.01f, 0.01f, 0.005f }, 1.0f,
        -1, -1, -1, { -1, -1, -1, -1 }, { -1, -1, -1, -1 },
        -1, 0, 0, 0,
    },
};

/** The weapon combos of a weapon set: rank, left gun, right gun and name. */
ComboPair guncombos[33] = {
#ifdef VERSION_US_1_1
    { 99, -1, -1, (int)"Punch" },
    { 90, -1, 0, (int)"Pistol" },
    { 80, 0, 0, (int)"Pistol (x2)" },
    { 50, -1, 1, (int)"M16" },
    { 40, 1, 1, (int)"M16 (x2)" },
    { 45, -1, 2, (int)"Assault Rifle" },
    { 85, -1, 3, (int)"Sniper Rifle" },
    { 40, -1, 4, (int)"Raygun" },
    { 42, -1, 5, (int)"Raygun Carbine" },
    { 8, -1, 6, (int)"Scifi Autorifle" },
    { 35, -1, 7, (int)"Scifi Handgun" },
    { 4, -1, 8, (int)"Rocket Launcher" },
    { 90, -1, 9, (int)"Mauser Pistol" },
    { 80, 9, 9, (int)"Mauser Pistol (x2)" },
    { 10, -1, 10, (int)"Minigun" },
    { 5, 10, 10, (int)"Minigun (x2)" },
    { 20, -1, 11, (int)"Grenade Launcher" },
    { 85, -1, 12, (int)"Scifi Sniper Rifle" },
    { 98, -1, 14, (int)"Proximity Mine" },
    { 98, -1, 15, (int)"Remote Mine" },
    { 98, -1, 16, (int)"Timed Mine" },
    { 95, -1, 18, (int)"TNT" },
    { 60, -1, 19, (int)"Tommy Gun" },
    { 50, 19, 19, (int)"Tommy Gun (x2)" },
    { 35, -1, 20, (int)"Assault Shotgun" },
    { 55, -1, 21, (int)"Uzi" },
    { 45, 21, 21, (int)"Uzi (x2)" },
    { 91, -1, 22, (int)"Blunderbuss" },
    { 95, -1, 23, (int)"Colt Pistol" },
    { 85, 23, 23, (int)"Colt Pistol (x2)" },
    { 45, -1, 24, (int)"Shotgun" },
    { 35, 24, 24, (int)"Shotgun (x2)" },
    { 98, -1, 25, (int)"Brick" },
#else
    { 99, -1, -1, 772 },
    { 90, -1, 0, 773 },
    { 80, 0, 0, 774 },
    { 50, -1, 1, 775 },
    { 40, 1, 1, 776 },
    { 45, -1, 2, 777 },
    { 85, -1, 3, 778 },
    { 40, -1, 4, 779 },
    { 42, -1, 5, 780 },
    { 8, -1, 6, 781 },
    { 35, -1, 7, 782 },
    { 4, -1, 8, 783 },
    { 90, -1, 9, 784 },
    { 80, 9, 9, 785 },
    { 10, -1, 10, 786 },
    { 5, 10, 10, 787 },
    { 20, -1, 11, 788 },
    { 85, -1, 12, 789 },
    { 98, -1, 14, 791 },
    { 98, -1, 15, 792 },
    { 98, -1, 16, 793 },
    { 95, -1, 18, 795 },
    { 60, -1, 19, 796 },
    { 50, 19, 19, 797 },
    { 35, -1, 20, 798 },
    { 55, -1, 21, 799 },
    { 45, 21, 21, 800 },
    { 91, -1, 22, 801 },
    { 95, -1, 23, 803 },
    { 85, 23, 23, 804 },
    { 45, -1, 24, 805 },
    { 35, 24, 24, 806 },
    { 98, -1, 25, 807 },
#endif
};

/** The guns a character can carry, in the order that weapon cycling visits them. */
int gunsinventory[33] = {
    0, 27, 28, 29, 1, 2, 12, 13, 22, 23, 30,
    31, 24, 25, 26, 5, 3, 4, 14, 15, 6, 17,
    7, 8, 9, 10, 16, 11, 18, 19, 20, 21, 32,
};

/** Eye offset of the male third person body that `gunUpdate` shows during a melee attack. */
static float offsetvecjoy_m[4] __attribute__((aligned(16))) = { -0.291753f, -0.000803f, 0.0f, 0.0f };
/** The same offset for the female body. */
static float offsetvecjoy_f[4] __attribute__((aligned(16))) = { -0.216191f, 0.076035f, 0.0f, 0.0f };
/** The same offset for character type 24. */
static float offsetvecjoy_rf[4] __attribute__((aligned(16))) = { -0.149401f, 0.658415f, 0.0f, 0.0f };

/** Segment counter of the shot trace. */
int df = 0;
/** Shots counted as fired off screen. */
int offscreenshots = 0;
/** Shots counted as on target. */
int propershots = 0;
/** Reserve ammo of the right hand gun before the last tick. */
int righthandprevammo = 0;
/** Prop each player last punched. */
static Prop *pLastPropPunched[4] __attribute__((section(".bss"))) = { 0 };

/**
 * Tops up the reserve ammo used by both guns of a combo.
 *
 * @behavior Sets the reserve of each gun's ammo type to `ammoinfo[].max`. Gun indexes outside 0 to
 *     29 are skipped.
 * @param chr character whose reserve is written.
 * @param combo index into `guncombos`. It MUST be valid.
 */
void gunSetAmmoToMax(GunChr *chr, int combo) {
    if (guncombos[combo].left >= 0 && guncombos[combo].left < 30) {
        int ammotype = guns[guncombos[combo].left].ammotype;
        chr->slotAmmo[ammotype] = ammoinfo[ammotype].max;
    }
    if (guncombos[combo].right >= 0 && guncombos[combo].right < 30) {
        int ammotype = guns[guncombos[combo].right].ammotype;
        chr->slotAmmo[ammotype] = ammoinfo[ammotype].max;
    }
}
int *lvGetGunComboNums(void);
int *challengeGetSetup(void);
void propAddPreLoad(int model);
void soundLoad(int sound);

#define PRELOAD_GUN(slot) { \
    int id = (slot); \
    if (id >= 0) { \
        GunInfo *info = &guns[id]; \
        propAddPreLoad(info->object); \
        propAddPreLoad(info->model); \
        if (allowedcheats & selectedcheats & unlockedcheats & 0x20) { \
            if (info->modes[0].alternateShot >= 0) soundLoad(info->modes[0].alternateShot); \
            if (info->modes[1].alternateShot >= 0) soundLoad(info->modes[1].alternateShot); \
        } else { \
            if (info->modes[0].shot >= 0) soundLoad(info->modes[0].shot); \
            if (info->modes[1].shot >= 0) soundLoad(info->modes[1].shot); \
        } \
    } \
}

/**
 * Queues the models and sounds of the guns a level can hand out, so they are loaded before play.
 *
 * @behavior Calls `propAddPreLoad` and `soundLoad` for the guns of the 5 combos from
 *     `lvGetGunComboNums`, plus the challenge combo (1 to 32) when `curgameparms[20]` has bit 0x20,
 *     then queues casing, projectile and mine prop models.
 * @note With the cheat in bit 0x20 of the cheat masks active, the alternate shot sounds are loaded
 *     instead of the normal ones.
 */
void gunPreload(void) {
    int *list = lvGetGunComboNums();
    int i;
    if (curgameparms[20] & 0x20) {
        int id = challengeGetSetup()[14];
        if (id > 0 && id <= 32) {
            ComboPair *combo = &guncombos[id];
            PRELOAD_GUN(combo->left);
            PRELOAD_GUN(combo->right);
        }
    }
    for (i = 0; i < 5; i++) {
        ComboPair *combo = &guncombos[list[i]];
        PRELOAD_GUN(combo->left);
        PRELOAD_GUN(combo->right);
    }
    propAddPreLoad(218);
    propAddPreLoad(219);
    propAddPreLoad(220);
    propAddPreLoad(221);
    propAddPreLoad(222);
    propAddPreLoad(223);
    propAddPreLoad(224);
    propAddPreLoad(225);
    propAddPreLoad(230);
    propAddPreLoad(231);
    propAddPreLoad(226);
    propAddPreLoad(227);
    propAddPreLoad(228);
    propAddPreLoad(229);
    propAddPreLoad(232);
    propAddPreLoad(421);
    propAddPreLoad(424);
    propAddPreLoad(233);
}
#undef PRELOAD_GUN
/**
 * Level restart hook of the gun module.
 *
 * @behavior Does nothing.
 */
void gunRestart(void) {
}

/**
 * Module reset entry for guns.
 *
 * @behavior Calls `gunRestart`, which does nothing.
 */
void gunReset(void) {
    gunRestart();
}

/**
 * Chooses the combo that a next weapon press selects.
 *
 * @behavior Walks `gunsinventory` forward from the current combo, wrapping, until
 *     `gunShouldSwitchTo` accepts an entry.
 * @param chr character holding the guns.
 * @return the accepted combo index, or `chr->combo` when the walk returns to its start.
 * @note With `curgameparms[20]` bit 0x20, `curgameparms[17]` 0 and reserve ammo of type 3,
 *     combo slot 0 is skipped.
 * @hazard The walk never ends when nothing is accepted and it cannot return to its start: the
 *     current combo is not listed, or it sits in the skipped slot.
 */
int getnextcombo(GunChr *chr) {
    int lo = 0;
    int idx;
    int i;
    if (curgameparms[20] & 0x20) {
        if (curgameparms[17] == 0) {
            lo = chr->slotAmmo[3] > 0;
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
        if (gunShouldSwitchTo(chr, gunsinventory[idx])) {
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
/**
 * Picks the best ranked combo that the character could switch to now.
 *
 * @behavior Scans all 33 combos and keeps the lowest `rank` below 100 that `gunShouldSwitchTo`
 *     accepts.
 * @param g gun owner.
 * @return the combo index, or 0 when none qualifies.
 */
int getmostpowerfulcombo(GunHand *g) {
    int best = 0;
    int bestscore = 100;
    int i;
    for (i = 0; i < 33; i++) {
        if (guncombos[i].rank < bestscore && gunShouldSwitchTo(g, i)) {
            bestscore = guncombos[i].rank;
            best = i;
        }
    }
    return best;
}
/**
 * Chooses the combo that a previous weapon press selects.
 *
 * @behavior Walks `gunsinventory` backward from the current combo, wrapping, until
 *     `gunShouldSwitchTo` accepts an entry.
 * @param chr character holding the guns.
 * @return the accepted combo index, or `chr->combo` when the walk returns to its start.
 * @note With `curgameparms[20]` bit 0x20, `curgameparms[17]` 0 and reserve ammo of type 3,
 *     combo slot 0 is skipped.
 * @hazard The walk never ends when nothing is accepted and it cannot return to its start: the
 *     current combo is not listed, or it sits in the skipped slot.
 */
int getprevcombo(GunChr *chr) {
    int lo = 0;
    int idx;
    int i;
    if (curgameparms[20] & 0x20) {
        if (curgameparms[17] == 0) {
            lo = chr->slotAmmo[3] > 0;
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
        if (gunShouldSwitchTo(chr, gunsinventory[idx])) {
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
/**
 * Moves the character off a combo that has run dry.
 *
 * @behavior Unless the combo may be kept with no ammo, sets the combo to `getmostpowerfulcombo`, or
 *     to 0 when that is the current one.
 * @param g gun owner whose combo is rewritten.
 */
void changeToComboWithAmmo(GunHand *g) {
    if (!gunShouldKeepWithNoAmmo((GunChr *)g, g->combo)) {
        if (getmostpowerfulcombo(g) != g->combo) {
            g->combo = getmostpowerfulcombo(g);
        } else {
            g->combo = 0;
        }
    }
}
/**
 * Transfers rounds from the reserve into one hand's clip.
 *
 * @behavior Moves as many rounds as the clip has room for and the reserve holds.
 * @param chr owner of the reserve ammo.
 * @param hand hand whose clip is filled. Its gun picks the ammo type and clip size.
 * @param view unused.
 * @return rounds moved. 0 when the reserve is empty or the gun has no positive clip size.
 */
int gunReloadCore(GunChr *chr, GunHandState *hand, void *view) {
    int ammotype = guns[hand->type].ammotype;
    int total = chr->slotAmmo[ammotype];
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
        chr->slotAmmo[ammotype] -= add;
        return add;
    }
}

int gunBothHandsActive(GunHand *g);
void updateShotgunReload(GunViewState *view, GunHandState *hand);
Prop *propNew(int model, float x, float y, float z, float w);

/**
 * Begins a reload of one hand, or switches weapon when there is nothing to reload with.
 *
 * @behavior Ignored while the current shot delay runs. A gun with clip size -1 restarts its ready
 *     state from the reserve. A clip gun loads its clip, plays the reload sound and sets the view
 *     state. Gun 24 also creates two shell props for its reload animation. With no reserve it may
 *     call `changeToComboWithAmmo`.
 * @param chr character that owns the guns.
 * @param hand hand to reload.
 * @param view first person view state of that hand. It MUST NOT be null.
 * @param manual nonzero when the player asked, which suppresses the automatic weapon switch.
 * @param left nonzero for the left hand. With two guns held, the switch then waits until the other
 *     clip is also empty.
 */
void gunReload(GunChr *chr, GunHandState *hand, GunViewState *view, int manual, int left) {
    int ammo = guns[hand->type].ammotype;
    if (view->delay != -1 && view->delay <= guns[hand->type].reloadDelay) return;
    if (guns[hand->type].clipsize == -1) {
        if (view->active) {
            if (chr->slotAmmo[ammo]) {
                view->state = 7;
                view->timer = 0;
                if (hand->type == 8) {
                    soundStart(215, 0);
                    return;
                }
                soundStart(138, 0);
                return;
            }
            if (!manual) {
                changeToComboWithAmmo(chr);
                return;
            }
        }
    } else if (guns[hand->type].clipsize) {
        if (!chr->slotAmmo[ammo]) {
            int empty = 0;
            if (gunBothHandsActive(chr)) {
                empty = (left ? chr->hands[1].clip[ammo] : chr->hands[0].clip[ammo]) <= 0;
            }
            if (!manual && (!gunBothHandsActive(chr) || empty)) {
                changeToComboWithAmmo(chr);
                return;
            }
        } else if (gunReloadCore(chr, hand, view) && view) {
            if (hand->type == 24) {
                view->state = 9;
                view->firstShell = propNew(222, 0.0f, 0.0f, 0.0f, 0.0f);
                view->firstShell->previousMode = view->firstShell->mode = 2;
                view->firstShell->room = currentplayer->index + 201;
                view->firstShell->flags10 |= 0x40000000;
                view->secondShell = propNew(222, 0.0f, 0.0f, 0.0f, 0.0f);
                view->secondShell->previousMode = view->secondShell->mode = 2;
                view->secondShell->room = currentplayer->index + 201;
                view->secondShell->flags10 |= 0x40000000;
                updateShotgunReload(view, hand);
            } else {
                view->state = 7;
            }
            view->timer = 0;
            soundStart(138, 0);
        }
    }
}
/**
 * Sounds a shot and its echo.
 *
 * @behavior Plays the shot sound and queues the echo at volume 40. Does nothing while
 *     `updateframesi` is not positive. The cheat in bit 0x20 swaps in the alternate shot sound.
 * @param hand hand that fired, which selects the gun.
 * @param right 0 takes the sounds of fire mode 0, nonzero those of mode 1.
 * @param position sound position of three floats, or null for a flat sound.
 */
void gunFireSfx(GunHandState *hand, int right, float *position) {
    GunMode *info;
    int shot;
    int echo;

    if (right == 0) {
        info = &guns[hand->type].modes[0];
    } else {
        info = &guns[hand->type].modes[1];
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

void *memset(void *, int, unsigned int);
void matrixTrans(float *, float, float, float);
void matrixTransRotY(float *m, float x, float y, float z, float ry);
void matrixTransRotZXY(float *m, float x, float y, float z, float rx, float ry, float rz);
void sceVu0MulMatrix(float *out, float *a, void *b);
void matrixVecRotAligned(float *, float *);
void matrixVecMul(float *, float *);

/**
 * Locates the ejection points of the first person gun and throws out a casing.
 *
 * @behavior Computes the barrel points of the hand model and of the view model, the latter in world
 *     space, then calls `addCartridge` when the fire mode names a casing and the gun has an
 *     ejection vertex. Returns early when a model is missing.
 * @param v first person view state. It MAY be null.
 * @param hand hand data whose barrel points are written.
 * @param gun gun record with the two ejection vertex indexes, -1 for none.
 * @param mode fire mode record. Entry 1 is the casing prop model, -1 for none.
 */
void fireCartridges(GunViewState *v, GunHandState *hand, GunInfo *gun, GunMode *mode) {
    float m[16], out[16], offset[3], pos[3], zero[3];
    GunChr *chr;
    float *p;
    Prop *prop;
    ObPart *seg;
    int *base;
    int stride;
    memset(zero, 0, sizeof(zero));
    if (!v || !v->hand || !v->hand->prop || !v->hand->prop->ob ||
        !v->hand->prop->ob->model || !v->model || !v->model->ob) return;
    prop = hand->prop;
    chr = (GunChr *)currentplayer->prop->door;
    p = zero;
    pos[0] = prop->pos[0] + v->offset[0];
    pos[1] = prop->pos[1] + v->offset[1];
    pos[2] = prop->pos[2] + v->offset[2];
    matrixTransRotY(m, pos[0], pos[1], pos[2], prop->yaw * 3.1415927f / 180.0f);
    stride = sizeof(ObPart);
    
    sceVu0MulMatrix(out, m, prop->ob->mtx);
    matrixTrans(m, p[0], p[1], p[2]);
    sceVu0MulMatrix(out, out, m);
    hand->caseA[0] = out[12];
    hand->caseA[1] = out[13];
    hand->caseA[2] = out[14];
    matrixTransRotY(m, pos[0], pos[1], pos[2], prop->yaw * 3.1415927f / 180.0f);
    sceVu0MulMatrix(out, m, prop->ob->mtx);
    matrixTrans(m, p[0], p[1], p[2]);
    sceVu0MulMatrix(out, out, m);
    hand->caseB[0] = out[12];
    hand->caseB[1] = out[13];
    hand->caseB[2] = out[14];
    prop = v->model;
    base = (int *)prop->ob->model;
    seg = (ObPart *)((char *)base - *base * stride);
    if (gun->caseVertexA >= 0) p = (float *)seg->points + gun->caseVertexA * 3;
    offset[0] = p[0];
    offset[1] = p[1];
    offset[2] = p[2];
    matrixTransRotZXY(m, pos[0], pos[1], pos[2], prop->pitch * 3.1415927f / 180.0f, prop->yaw * 3.1415927f / 180.0f, prop->rollOffset * 3.1415927f / 180.0f);
    matrixVecRotAligned(m, offset);
    v->caseA[0] = offset[0] + prop->pos[0];
    v->caseA[1] = offset[1] + prop->pos[1];
    v->caseA[2] = offset[2] + prop->pos[2];
    matrixVecMul(((float **)currentplayer)[443], v->caseA);
    if (gun->caseVertexB >= 0) p = (float *)seg->points + gun->caseVertexB * 3;
    else p = zero;
    offset[0] = p[0];
    offset[1] = p[1];
    offset[2] = p[2];
    matrixTransRotZXY(m, pos[0], pos[1], pos[2], v->model->pitch * 3.1415927f / 180.0f, v->model->yaw * 3.1415927f / 180.0f, v->model->rollOffset * 3.1415927f / 180.0f);
    matrixVecRotAligned(m, offset);
    v->caseB[0] = offset[0] + prop->pos[0];
    v->caseB[1] = offset[1] + prop->pos[1];
    v->caseB[2] = offset[2] + prop->pos[2];
    matrixVecMul(((float **)currentplayer)[443], v->caseB);
    if (mode->casing != -1 && gun->caseVertexA >= 0)
        addCartridge(v->player, 0, mode->casing, hand, v, gun, chr);
}
/**
 * Shows the muzzle flash on the gun held in a hand.
 *
 * @behavior Sets flag bit 0 of the gun object.
 * @param c hand that fired. Its `prop` and object MUST exist.
 */
void chrMuzzleFlash(GunHandState *c) {
    c->prop->ob->flags |= 1;
}

unsigned int newrnd(void);
float sqrtf(float);
void matrixRotZXY(float *, float, float, float);
void matrixVecRot(float *, float *);
void matrixVecMulAligned(float *, float *);
int *particleNewGunSparks(int, float *, float *);
void particleSetViewmask(int *, int);
void statsAdd(int, int, float);
void statsAddGun(int, int, int, float);
void gunFire(Prop *prop, GunHandState *shot, int a, int b, float *vel, int c, int gun, int d);

/**
 * Releases the shot of one first person gun, with its recoil, effects, projectiles and sound.
 *
 * @behavior Spins barrel parts, flashes the muzzle, sets recoil and shake, spawns sparks and calls
 *     `gunFire` for 1 bullet (6 for bullet type 4, 3 for type 9) with random spread along the aim.
 *     It records shot statistics, ejects a casing, sounds the shot, marks the view as fired and
 *     starts the follow up state of guns 14 to 18 and 25.
 * @param view view state of the firing hand. It does nothing when the view, hand or models are
 *     missing.
 * @note View flag 2 cuts the spread of a single bullet to a tenth.
 */
void playerFireShots(GunViewState *view) {
    GunViewState *v = view;
    float vel[3], zero[3], point[3], rot[16], m[16], out[16], pos[3], offset[3];
    GunHandState *hand;
    Prop *prop, *model;
    GunChr *chr;
    GunInfo *gun;
    GunMode *info;
    ObPart *seg;
    int *base;
    float *p;
    int type, count, i;
    memset(zero, 0, sizeof(zero));
    if (!v || !v->hand || !v->hand->prop || !v->hand->prop->ob ||
        !v->hand->prop->ob->model || !v->model || !v->model->ob) return;
    hand = v->hand;
    prop = hand->prop;
    gun = &guns[hand->type];
    chr = (GunChr *)currentplayer->prop->door;
    /* The 80 byte records ahead of a model header are its parts; here numpoints is read signed and points is a vertex array. */
    base = (int *)prop->ob->model;
    info = (GunMode *)((char *)gun + (!v->mode ? 52 : 188));
    seg = (ObPart *)base - *base;
    v->model->ob->flags |= 1;
    if (gun->pivot[3] >= 0 && gun->spinPart >= 0) {
        float tmp[16], *mat, *p;
        int *base;
        float angle = newrnd() * (1.0f / 4294967296.0f) * 360;
        if (v->hand->type == 1 || v->hand->type == 19)
            angle = newrnd() % 6 * 60.0f + (newrnd() * (1.0f / 4294967296.0f) - 0.5f) * 5;
        base = (int *)v->model->ob->model;
        p = (float *)((ObPart *)base - *base)->points + gun->pivot[3] * 3;
        mat = (float *)v->model->ob->mtx + gun->spinPart * 16;
        matrixTrans(mat, p[0], p[1], p[2]);
        matrixRotZXY(tmp, 0, 0, angle * 3.1415927f / 180.0f);
        sceVu0MulMatrix(mat, mat, tmp);
        matrixTrans(tmp, -p[0], -p[1], -p[2]);
        sceVu0MulMatrix(mat, mat, tmp);
    }
    chrMuzzleFlash(hand);
    if (hand->type == 11 || hand->type == 13) {
        if (!v->count) v->model->ob->flags &= ~2;
        else v->model->ob->flags &= ~(2 << (8 - v->count));
    }
    v->count++;
    v->offset[0] = 0;
    v->offset[1] = 0;
    v->offset[2] = info->offset;
    v->shift = info->offset * -200 * info->scale;
    v->recoil = info->recoil;
    v->wobble = 1;
    if (v->shakeWeight < 0.05f) {
        v->shake[0] = 0;
        v->shake[1] = 0;
        v->shake[2] = 0;
        v->shakeVelocity[0] = (newrnd() * (1.0f / 4294967296.0f) - 0.5) * 2 * info->shake;
        v->shakeVelocity[1] = (newrnd() * (1.0f / 4294967296.0f) - 0.5) * 2 * info->shake;
        v->shakeVelocity[2] = newrnd() * (1.0f / 4294967296.0f) * 0.7f * info->shake;
        v->shakeWeight = 1;
    }
    v->rumble = info->rumble;
    matrixRotZXY(rot, prop->pitch * 3.1415927f / 180.0f, prop->yaw * 3.1415927f / 180.0f, prop->rollOffset * 3.1415927f / 180.0f);
    offset[0] = v->offset[0];
    offset[1] = v->offset[1];
    offset[2] = v->offset[2];
    matrixVecRot(rot, offset);
    pos[0] = prop->pos[0] + offset[0];
    pos[1] = prop->pos[1] + offset[1];
    pos[2] = prop->pos[2] + offset[2];
    p = zero;
    if ((signed char)seg->numpoints > 0) p = (float *)seg->points;
    point[0] = p[0];
    point[1] = p[1];
    point[2] = p[2];
    matrixTransRotY(m, prop->pos[0], prop->pos[1], prop->pos[2], prop->yaw * 3.1415927f / 180.0f);
    sceVu0MulMatrix(out, m, prop->ob->mtx);
    matrixTrans(m, p[0], p[1], p[2]);
    sceVu0MulMatrix(out, out, m);
    hand->muzzle[0] = out[12];
    hand->muzzle[1] = out[13];
    hand->muzzle[2] = out[14];
    model = v->model;
    base = (int *)model->ob->model;
    seg = (ObPart *)base - *base;
    if (gun->muzzle >= 0) p = (float *)seg->points + gun->muzzle * 3;
    else p = zero;
    point[0] = p[0];
    point[1] = p[1];
    point[2] = p[2];
    matrixTransRotZXY(m, model->pos[0], model->pos[1], model->pos[2], model->pitch * 3.1415927f / 180.0f, model->yaw * 3.1415927f / 180.0f, model->rollOffset * 3.1415927f / 180.0f);
    matrixVecMul(m, point);
    v->pos[0] = point[0];
    v->pos[1] = point[1];
    v->pos[2] = point[2];
    matrixVecMul(currentplayer->inverseViewMatrix, v->pos);
    if (gun->pivot[2] >= 0) {
        ShotVector delta;
        int *particle;
        delta = (ShotVector){{v->prop->pos[0] - v->prop->previousPos[0],
                              v->prop->pos[1] - v->prop->previousPos[1],
                              v->prop->pos[2] - v->prop->previousPos[2]}};
        p = (float *)seg->points + gun->pivot[2] * 3;
        point[0] = p[0];
        point[1] = p[1];
        point[2] = p[2];
        matrixTransRotZXY(m, pos[0], pos[1], pos[2], v->model->pitch * 3.1415927f / 180.0f, v->model->yaw * 3.1415927f / 180.0f, v->model->rollOffset * 3.1415927f / 180.0f);
        matrixVecRotAligned(m, point);
        point[0] += model->pos[0];
        point[1] += model->pos[1];
        point[2] += model->pos[2];
        matrixVecMulAligned(currentplayer->inverseViewMatrix, point);
        particle = particleNewGunSparks(0, point, delta.xyz);
        particleSetViewmask(particle, 1 << currentplayer->index);
    }
    type = info->type;
    if (type == 4) count = 6;
    else count = type == 9 ? 3 : 1;
    statsAdd(8, v->player, count);
    statsAddGun(0, v->player, chr->combo, count);
    for (i = 0; i < count; i++) {
        float x = (newrnd() * (1.0f / 4294967296.0f) * 2 - 1) * info->spread;
        float y = (newrnd() * (1.0f / 4294967296.0f) * 2 - 1) * info->spread;
        int full;
        if ((currentplayer->flags & 2) && count == 1) {
            x *= 0.1f;
            y *= 0.1f;
        }
        if (currentplayer->aim.lookedAt) {
            float inv;
            vel[0] = currentplayer->aim.aimPoint[0] - v->pos[0];
            vel[1] = currentplayer->aim.aimPoint[1] - v->pos[1];
            vel[2] = currentplayer->aim.aimPoint[2] - v->pos[2];
            inv = 1.0f / sqrtf(vel[0] * vel[0] + vel[1] * vel[1] + vel[2] * vel[2]);
            vel[0] = (vel[0] * inv + x * currentplayer->camSide[0] + y * currentplayer->camUp[0]) * info->speed;
            vel[1] = (vel[1] * inv + x * currentplayer->camSide[1] + y * currentplayer->camUp[1]) * info->speed;
            vel[2] = (vel[2] * inv + x * currentplayer->camSide[2] + y * currentplayer->camUp[2]) * info->speed;
        } else {
            vel[0] = (chr->aimDir[0] + x * currentplayer->camSide[0] + y * currentplayer->camUp[0]) * info->speed;
            vel[1] = (chr->aimDir[1] + x * currentplayer->camSide[1] + y * currentplayer->camUp[1]) * info->speed;
            vel[2] = (chr->aimDir[2] + x * currentplayer->camSide[2] + y * currentplayer->camUp[2]) * info->speed;
        }
        full = 0;
        if (type != 4 || i < 2) full = 1;
        gunFire(v->prop, v->hand, (int)v,v->mode, vel, v->source, v->player, full);
    }
    if (hand->type != 20) fireCartridges(v, hand, gun, info);
    if (!(hand->type == 18 && v->state == 17 && !v->mode && v->timer > 1.7f))
        gunFireSfx(hand, v->mode, 0);
    v->shotIssued = 1;
    chr->animFlags |= 16;
    currentplayer->restartFlags = 60;
    if ((unsigned)(hand->type - 14) < 4 || hand->type == 25) {
        v->state = 5;
        v->timer = 0.4f;
    }
    if (hand->type == 18) {
        v->state = 18;
        v->timer = 0.4f;
    }
}

void gunDetonateRemoteMines(GunChr *);

/**
 * Handles one trigger pull of the local player, from ammo check to the shot.
 *
 * @behavior Does nothing while paused. Secondary fire of gun 15 detonates the placed mines instead.
 *     An empty clip reloads or clicks and an empty reserve clicks or switches weapon. Otherwise it
 *     takes the ammo cost, fills the view state and fires at once unless the gun delays its shot.
 * @param hand hand that fires.
 * @param view view state of that hand.
 * @param mode 0 for primary, 1 for secondary fire.
 * @param alt nonzero to charge the alternate cost.
 * @param left nonzero for the left hand.
 * @note The infinite ammo cheat (bit 8) and `curgameparms[20]` bit 128 skip the ammo cost.
 */
void gunPlayerFire(GunHandState *hand, GunViewState *view, int mode, int alt, int left) {
    GunChr *chr = (GunChr *)currentplayer->prop->door;
    GunInfo *gun = &guns[hand->type];
    GunMode *info = (GunMode *)((char *)gun + (!mode ? 52 : 188));
    int ammo = gun->ammotype;
    int count;
    if (updateframesi <= 0) return;
    if (hand->type == 15 && mode == 1) {
        gunDetonateRemoteMines(chr);
        return;
    }
    view->delay = 0;
    view->active = 1;
    view->mode = mode;
    view->empty = alt;
    view->casingDone = 0;
    count = alt ? info->altCost : info->cost;
    if (hand->clip[ammo] < count && gun->clipsize > 0) {
        view->delay = -1;
        if (alt || chr->slotAmmo[ammo] < count) {
            view->empty = 1;
            if (hand->type != 8 && hand->type != 11 && hand->type != 13) view->recoil = info->recoil * 0.4f;
            if (hand->type == 23 || hand->type == 9) view->kick = info->kickLimit;
            if (view->tick >= 6) {
                soundStart(187, 0);
                view->tick = 0;
            }
        } else {
            gunReload(chr, hand, view, 1, left);
            return;
        }
    } else if (gun->clipsize <= 0 && chr->slotAmmo[ammo] < count) {
        if (chr->slotAmmo[ammo] <= 0) {
            view->active = 0;
            changeToComboWithAmmo(chr);
        } else {
            if (view->tick >= 6) {
                soundStart(187, 0);
                view->tick = 0;
            }
            view->active = 0;
        }
        return;
    } else {
        if (!(allowedcheats & selectedcheats & unlockedcheats & 8) && !(curgameparms[20] & 128)) {
            if (gun->clipsize > 0) hand->clip[ammo] -= count;
            else chr->slotAmmo[ammo] -= count;
        }
        view->tick = 0;
        hand->shotTimer = 0;
        view->source = 1;
        view->prop = currentplayer->prop;
        view->spin = info->spinSpeed;
        view->player = currentplayer->index;
        view->shotIssued = 0;
        view->hand = hand;
        if (hand->type == 18 && mode == 0) {
            view->state = 15;
            view->timer = 0;
        } else if (gun->shotDelay <= 0) {
            playerFireShots(view);
        }
    }
    if (gun->stages) view->kickStage = 1;
}


int curAnim(ChrShotProp *, int);
int moveFindRoom(float *, float, float);
double sqrt(double);
void propDamage(ChrShotProp *, ChrShotProp *, float *, int, float *, float *, int, int, float);
#define SHOT_LEN2(a) ((a)[0] * (a)[0] + (a)[1] * (a)[1] + (a)[2] * (a)[2])
/**
 * Upper half of the address of the gun table.
 *
 * @behavior All three builds share the value. Code loads it early and adds the low half later.
 */
enum { GUN_TABLE_HIGH_HALF = 0x360000 };
#define GUN_TABLE_HIGH ((GunInfo *)GUN_TABLE_HIGH_HALF)
#define SHOT_RAND (newrnd() * (1.0f / 4294967296.0f))

/**
 * Fires a computer character's gun at its current target.
 *
 * @behavior Aims by target kind and places the muzzle from the model, then calls `gunFire` with
 *     spread and sounds the shot. A computer character target that is off screen is damaged
 *     directly with `propDamage`, scaled by the difficulty of the shooter and its miss factor. Does
 *     nothing without a target, a room or elapsed time.
 * @param prop shooter. Its room MAY be rewritten when it is not drawn.
 * @param hand hand that fires.
 * @param mode fire mode 0 or 1. It only affects the direct damage path, as projectiles always use
 *     mode 0.
 * @note The muzzle flash and shot timer are updated even when the aim is too far off and no bullet
 *     leaves. Bullet type 4 fires 3 pellets here, not the 6 of a player.
 * @bug The distance to the target uses the X offset for all three terms.
 * @hazard Target kinds other than 1, 8 and 256 leave the aim point unset.
 */
void gunChrFire(Prop *prop, GunHandState *hand, int mode) {
    float vel[3], delta[3], pos[3], bone[16], m[16], out[16], zero[3];
    GunChr *chr;
    Prop *target, *model;
    register Prop *other asm("$5");
    GunInfo *tableHigh;
    GunMode *info;
    register GunMode *damage asm("$18");
    ObPart *seg;
    int *base;
    float *point;
    float dx;
    register float dz asm("$f0");
    float dist;
    float inv;
    int count, i;
    point = zero;
    memset(point, 0, sizeof(zero));
    chr = (GunChr *)prop->door;
    df = 0;
    target = (Prop *)chr->target;
    other = target;
    if (!target || !prop->room || updateframesi <= 0) return;
    switch (target->type) {
    case 8:
        {
            register float tx asm("$f0");
            if (((GunChr *)target->door)->chrnum >= lvnumplayers && ((target->flags10 & 128) || !(target->flags10 & 0xf000000))) {
                float scale;
                pos[0] = target->pos[0];
                pos[1] = target->pos[1] + 1.4f;
                pos[2] = target->pos[2];
                {
                    register int id asm("$2") = hand->type;
                    register GunInfo *g asm("$2") = &guns[id];
                    damage = (GunMode *)((char *)g + (!mode ? 52 : 188));
                }
                if (damage->type == 4)
                    count = 6;
                else
                    count = damage->type == 9 ? 3 : 1;
                if (curgameparms[18] == 7) {
                    hand->shotTimer = 0;
                    return;
                }
                switch (((unsigned char *)curgameparms)[49 + chr->chrnum]) {
                case 0:
                    scale = 0.25f;
                    break;
                case 1:
                    scale = 0.75f;
                    break;
                case 2:
                    scale = 1.05f;
                    break;
                case 3:
                    scale = 1.75f;
                    break;
                default:
                    scale = 2.25f;
                    break;
                }
                for (i = 0; i < count; i++) {
                    propDamage((Prop *)chr->target, prop, pos, -1, 0, 0, 0, 0,
                               damage->damage * scale * (1 - chr->miss));
                    offscreenshots++;
                }
                hand->shotTimer = (int)curgameparms[27] / 40.0f * 8 * SHOT_RAND;
                return;
            }
            tx = target->pos[0];
            dx = prop->pos[0] - tx;
        }
        dz = prop->pos[2] - target->pos[2];
        dist = dx * dx + dz * dz;
        if ((hand->type == 8 || hand->type == 11 || hand->type == 13 || hand->type == 25 ||
             (unsigned)(hand->type - 14) < 5) &&
            target->pos[1] < prop->pos[1] - 0.1f && dist > 25) {
            pos[0] = other->pos[0];
            pos[1] = other->pos[1] + 0.4f;
            pos[2] = other->pos[2];
        } else {
            matrixTransRotY(m, target->pos[0], target->pos[1], target->pos[2],
                            target->yaw * 3.1415927f / 180.0f);
            sceVu0MulMatrix(bone, m, ((float (*)[16])((Prop *)chr->target)->ob->mtx)[((ObSkeletonInstance *)((Prop *)chr->target)->ob)->bones->boneMatrix[3]]);
            pos[0] = bone[12];
            pos[1] = bone[13] - 0.2f;
            pos[2] = bone[14];
        }
        break;
    case 1:
        pos[0] = target->pos[0] + target->boundsCenter[0];
        pos[1] = target->pos[1] + target->boundsCenter[1];
        pos[2] = target->pos[2] + target->boundsCenter[2];
        break;
    case 256:
        pos[0] = target->pos[0];
        pos[1] = target->pos[1] + 0.5f;
        pos[2] = target->pos[2];
        break;
    }
    if (chr->mode == 3) {
        model = prop;
        base = (int *)model->ob->model;
        seg = (ObPart *)base - *base;
        tableHigh = GUN_TABLE_HIGH;
        if (++df >= (signed char)seg->numpoints) df = 0;
    } else if (chr->mode == 2) {
        if (prop->flags10 & 128) return;
        matrixTransRotY(m, prop->pos[0], prop->pos[1], prop->pos[2], prop->yaw * 3.1415927f / 180.0f);
        sceVu0MulMatrix(bone, m, ((float (*)[16])prop->ob->mtx)[((ObSkeletonInstance *)prop->ob)->bones->boneMatrix[5]]);
        hand->muzzle[0] = bone[12];
        hand->muzzle[1] = bone[13];
        hand->muzzle[2] = bone[14];
        delta[0] = pos[0] - hand->muzzle[0];
        delta[1] = pos[1] - hand->muzzle[1];
        delta[2] = pos[2] - hand->muzzle[2];
        inv = 1.0 / sqrt(SHOT_LEN2(delta));
        delta[0] *= inv;
        delta[1] *= inv;
        delta[2] *= inv;
        chr->aimDir[0] = delta[0] + SHOT_RAND * 0.02f - 0.01f;
        chr->aimDir[1] = delta[1] + SHOT_RAND * 0.02f - 0.01f;
        chr->aimDir[2] = delta[2] + SHOT_RAND * 0.02f - 0.01f;
        gunFire(prop, hand,0, 0, chr->aimDir, 2, chr->chrnum, 1);
        gunFireSfx(hand, 0, prop->pos);
        return;
    } else {
        model = hand->prop;
        tableHigh = GUN_TABLE_HIGH;
        base = (int *)model->ob->model;
        seg = (ObPart *)base - *base;
    }
    hand->shotTimer = 0;
    chrMuzzleFlash(hand);
    if (df < (signed char)seg->numpoints) point = ((float(*)[3])seg->points)[df];
    if ((prop->flags10 & 0xf000000)
#ifndef VERSION_US_1_1
        && model->ob->mtx
#endif
    ) {
        matrixTransRotY(m, model->pos[0], model->pos[1], model->pos[2], model->yaw * 3.1415927f / 180.0f);
        sceVu0MulMatrix(out, m, model->ob->mtx);
        matrixTrans(m, point[0], point[1], point[2]);
        sceVu0MulMatrix(out, out, m);
        hand->muzzle[0] = out[12];
        hand->muzzle[1] = out[13];
        hand->muzzle[2] = out[14];
        vel[0] = out[8];
        vel[1] = out[9];
        vel[2] = out[10];
    } else {
        prop->room = moveFindRoom(chr->origin, 1.8f, ((float *)currentplayer)[33]);
        if (!prop->room) return;
        hand->muzzle[0] = chr->origin[0];
        hand->muzzle[1] = chr->origin[1];
        hand->muzzle[2] = chr->origin[2];
        vel[0] = ((Prop *)chr->target)->pos[0] - prop->pos[0];
        vel[1] = ((Prop *)chr->target)->pos[1] - prop->pos[1];
        vel[2] = ((Prop *)chr->target)->pos[2] - prop->pos[2];
        inv = 1.0 / sqrt(SHOT_LEN2(vel));
        vel[0] *= inv;
        vel[1] *= inv;
        vel[2] *= inv;
    }
    delta[0] = pos[0] - hand->muzzle[0];
    delta[1] = pos[1] - hand->muzzle[1];
    delta[2] = pos[2] - hand->muzzle[2];
    inv = 1.0 / sqrt(SHOT_LEN2(delta));
    delta[0] *= inv;
    delta[1] *= inv;
    delta[2] *= inv;
    {
        float dx;
        {
            float x1 = prop->pos[0];
            float x2 = ((Prop *)chr->target)->pos[0];
            __asm__("sub.s %0,%1,%2" : "=&f"(dx) : "f"(x1), "f"(x2));
        }
        /* The original uses the X component for all three terms. */
        dist = sqrtf(dx * dx + dx * dx + dx * dx);
    }
#ifndef VERSION_US_1_1
    if (curAnim(prop, 449) || curAnim(prop, 477) || curAnim(prop, 478)) {
        chr->aimDir[0] = vel[0];
        chr->aimDir[1] = delta[1];
        chr->aimDir[2] = vel[2];
        if (chr->aimDir[1] < -0.05f && (curAnim(prop, 477) || curAnim(prop, 478))) chr->aimDir[1] = -0.05f;
    } else
#endif
    if (vel[0] * delta[0] + vel[1] * delta[1] + vel[2] * delta[2] > 0.98f || dist < 2.5f) {
        chr->aimDir[0] = delta[0];
        chr->aimDir[1] = delta[1];
        chr->aimDir[2] = delta[2];
    } else
        return;
    vel[0] = chr->aimDir[0];
    vel[1] = chr->aimDir[1];
    vel[2] = chr->aimDir[2];
    {
        GunInfo *table;
        GunInfo *gun;
        int idx = hand->type;
        __asm__("addiu %0,%1,%%lo(guns)" : "=r"(table) : "r"(tableHigh));
        gun = (GunInfo *)(idx * sizeof(GunInfo) + (unsigned)table);
        info = &gun->modes[0];
    }
    count = info->type == 4 ? 3 : 1;
    for (i = 0; i < count; i++) {
        float x = (SHOT_RAND * 2 - 1) * (info->spread + chr->spread);
        float y = (SHOT_RAND * 2 - 1) * (info->spread + chr->spread);
        if (!i)
            inv = 1;
        else
            inv = 1.0f / sqrtf(SHOT_LEN2(vel));
        {
            float dirX = vel[0] * inv;
            float dirY = vel[1] * inv;
            float dirZ = vel[2] * inv;
            float speed = info->speed;
            vel[0] = (dirX + x * dirZ) * speed;
            vel[1] = (dirY + y) * speed;
            vel[2] = (dirZ - x * (vel[0] * inv)) * speed;
        }
        gunFire(prop, hand,0, 0, vel, 2, chr->chrnum, 1);
        propershots++;
    }
    gunFireSfx(hand, 0, prop->pos);
}
#undef SHOT_RAND
#undef GUN_TABLE_HIGH
#undef SHOT_LEN2

unsigned int newrnd(void);
float sqrtf(float);
void statsAdd(int, int, float);

/**
 * Fires the gun of a remotely operated prop.
 *
 * @behavior Refills the clip, then once the gun delay has passed flashes the muzzle, takes the
 *     muzzle point and direction from the model, calls `gunFire` and sounds the shot. Prop 425
 *     alternates two barrels, aims with its owner's aim and spread when it has one and records
 *     statistics 8 and 62.
 * @param prop operated prop.
 * @param hand gun hand data of the prop.
 * @param right 0 for fire mode 0, nonzero for fire mode 1.
 * @param repeat picks the second of the two shot delays when nonzero.
 * @param kind shot source code passed to `gunFire`.
 * @param player player index credited with the shot.
 */
void gunRemoteFire(Prop *prop, GunHandState *hand, int right, int repeat, int kind, int player) {
    float vel[3], m[16], out[16], zero[3];
    ObInstance *model;
    ObPart *seg;
    GunMode *info;
    RTRemote *state;
    GunInfo *gun;
    float *point;
    int part;
    memset(zero, 0, sizeof(zero));
    model = prop->ob;
    gun = &guns[hand->type];
    {
        register PropObModel *s = model->model;
        seg = (ObPart *)s - s->numparts;
    }
    state = (RTRemote *)prop->door;
    hand->clip[gun->ammotype] = gun->clipsize ? gun->clipsize : 1;
    info = &gun->modes[1];
    if (!right) info = &gun->modes[0];
    if (updateframesi <= 0) return;
    if (repeat) {
        if (hand->shotTimer < info->delay[1]) return;
    } else if (hand->shotTimer < info->delay[0]) return;
    if (prop->id == 425) {
        part = 3;
        model->flags &= ~3;
        {
            int flags = model->flags;
            prop->ob->flags = !state->zoomFlag ? flags | 2 : flags | 1;
        }
        if (!state->zoomFlag)
            state->recoil[0] = 0.8f;
        else
            state->recoil[1] = 0.8f;
        point = ((float(*)[3])seg->points)[state->zoomFlag + 1];
        state->recoil[3] = 1;
        if (++state->zoomFlag >= 2) state->zoomFlag = 0;
    } else {
        part = 1;
        model->flags |= 1;
        point = zero;
        if ((signed char)seg->numpoints > 0) point = ((float(*)[3])seg->points)[0];
    }
    hand->shotTimer = 0;
    matrixTransRotY(m, prop->pos[0], prop->pos[1], prop->pos[2], prop->yaw * 3.1415927f / 180.0f);
    sceVu0MulMatrix(out, m, prop->ob->mtx);
    sceVu0MulMatrix(out, out, ((float (*)[16])prop->ob->mtx)[part]);
    matrixTrans(m, point[0], point[1], point[2]);
    sceVu0MulMatrix(out, out, m);
    hand->muzzle[0] = out[12];
    hand->muzzle[1] = out[13];
    hand->muzzle[2] = out[14];
    if (prop->id == 425 && state->target->handlerFlags) {
        GunPlayer *p = (GunPlayer *)state->target->handlerFlags;
        float x = (newrnd() * (1.0f / 4294967296.0f) * 2 - 1) * info->spread;
        float y = (newrnd() * (1.0f / 4294967296.0f) * 2 - 1) * info->spread;
        float inv;
        if (p->aim.lookedAt) {
            vel[0] = p->aim.aimPoint[0] - hand->muzzle[0];
            vel[1] = p->aim.aimPoint[1] - hand->muzzle[1];
            vel[2] = p->aim.aimPoint[2] - hand->muzzle[2];
        } else {
            vel[0] = out[8];
            vel[1] = out[9];
            vel[2] = out[10];
        }
        inv = 1.0f / sqrtf(vel[0] * vel[0] + vel[1] * vel[1] + vel[2] * vel[2]);
        vel[0] = (vel[0] * inv + x * p->camSide[0] + y * p->camUp[0]) * info->speed;
        vel[1] = (vel[1] * inv + x * p->camSide[1] + y * p->camUp[1]) * info->speed;
        vel[2] = (vel[2] * inv + x * p->camSide[2] + y * p->camUp[2]) * info->speed;
    } else {
        vel[0] = out[8];
        vel[1] = out[9];
        vel[2] = out[10];
    }
    if (prop->id == 425) {
        statsAdd(8, player, 1.0f);
        statsAdd(62, player, 1.0f);
    }
    gunFire(prop, hand,0, right, vel, kind, player, 1);
    gunFireSfx(hand, right, prop->pos);
}

float sqrtf(float);

/**
 * Has a computer character lob a grenade from its hand toward a target.
 *
 * @behavior Only for a character that is drawn and lacks flag 0x80: scales `vel` by the distance to
 *     the target and calls `gunFire` with gun 13.
 * @param prop thrower.
 * @param[in,out] vel throw direction, three floats. It is scaled in place.
 * @param target prop being thrown at.
 */
void npcThrowGrenade(Prop *prop, float *vel, Prop *target) {
    GunHandState shot;
    float mtx[16];
    float rot[16];
    GunChr *chr;
    float dx, dy, dz;
    float dist;
    float s;
    shot.type = 13;
    chr = (GunChr *)prop->door;
    if (!(prop->flags10 & 0x80) && (prop->flags10 & 0x0f000000)) {
        matrixTransRotY(rot, prop->pos[0], prop->pos[1], prop->pos[2], prop->yaw * 3.1415927f / 180.0f);
        sceVu0MulMatrix(mtx, rot, ((float (*)[16])prop->ob->mtx)[((ObSkeletonInstance *)prop->ob)->bones->boneMatrix[4]]);
        dx = target->pos[0] - mtx[12];
        dy = target->pos[1] - mtx[13];
        dz = target->pos[2] - mtx[14];
        shot.muzzle[0] = mtx[12];
        shot.muzzle[1] = mtx[13];
        shot.muzzle[2] = mtx[14];
        dist = sqrtf(dx * dx + dy * dy + dz * dz);
        s = (dist - 6.5f) / 62.0f + 0.2f;
        vel[0] *= s;
        vel[1] *= s;
        vel[2] *= s;
        gunFire(prop, &shot, 0, 0, vel, 2, chr->chrnum, 1);
    }
}
/**
 * Reports what a hand's gun shoots in primary fire.
 *
 * @behavior Reads `g` as a first person view record and looks up the gun of its hand.
 * @param g gun owner.
 * @return the bullet type of fire mode 0.
 */
int gunGetBulletType(GunHand *g) {
    return guns[((GunViewState *)g)->hand->type].modes[0].type;
}

int particleNewTracer(int *, float *, float *, int);
int particleNewPulse(int *, int, float *, float *, int);
void propSetMtxRoll(Prop *, void *, float *, float);

/**
 * Spawns one bullet for a shot and sets up its flight, visuals and ownership.
 *
 * @behavior Takes a slot from `bulletNew`, copies damage, force and radius from the fire mode, adds
 *     tracer, pulse or model props by bullet type, and records remote mines on the shooter,
 *     dropping the oldest of 20. Sources other than 3 and 4 also record the shot on the shooter.
 * @param prop shooter.
 * @param hand shot data naming the gun and muzzle position.
 * @param viewAddr address of the first person view state. Read only when `source` is 1, otherwise
 *     it MAY be 0.
 * @param right 0 for fire mode 0, nonzero for fire mode 1.
 * @param velocity bullet velocity, three floats.
 * @param source 1 for the local player's view, 2 for a computer character. 3 and 4 leave the
 *     shooter record alone.
 * @param player player or character index credited with the bullet.
 * @param id value stored in the bullet, 0 for the extra pellets of a shotgun blast.
 * @note A held gun 18 shot ages by its charge time and loses its velocity past 1.7 s (1.0 s in mode
 *     1).
 * @bug Bullet type 10 falls through into the type 11 colour, so both look the same.
 */
void gunFire(Prop *prop, GunHandState *hand, int viewAddr, int right, float *velocity, int source, int player, int id) {
    GunChr *actor = (GunChr *)prop->door;
    GunViewState *view = (GunViewState *)viewAddr;
    GunInfo *gun = &guns[hand->type];
    GunMode *mode = &gun->modes[1];
    int type;
    Bullet *b;
    int active;
    if (!right) mode = &gun->modes[0];
    type = mode->type;
    b = bulletNew(type);
    if (source != 3 && source != 4) {
        actor->shotClock = 0;
        actor->shotType = type;
        actor->shotPos[0] = prop->pos[0];
        actor->shotPos[1] = prop->pos[1];
        actor->shotPos[2] = prop->pos[2];
    }
    active = 1;
    b->color[0] = 1;
    b->color[1] = 0;
    b->color[2] = 1;
    b->fade = 1;
    b->age = 0;
    b->tint[0] = 1;
    b->tint[1] = 1;
    b->tint[2] = 1;
    b->type = type;
    b->damage = mode->damage;
    b->player = player;
    b->glassDamage = mode->glassDamage;
    b->source = source;
    b->ricocheted = 0;
    b->ricochetChance = mode->ricochetChance;
    b->room = prop->room;
    b->velocity[0] = velocity[0];
    b->velocity[1] = velocity[1];
    b->velocity[2] = velocity[2];
    b->trail[0] = 0;
    b->trail[1] = 0;
    b->trailEmitter = 0;
    b->glowEmitter = 0;
    b->state = 0;
    b->extra2 = 0;
    b->extra1 = 0;
    b->spin[0] = 0;
    b->spin[1] = 0;
    b->spin[2] = 0;
    b->timer = 0;
    b->bounces = 0;
    b->first = 1;
    b->owner = prop;
    b->attachProp = 0;
    b->attachPart = -1;
    b->beepCount = 0;
    b->viewFlag = 0;
    b->sound = -1;
    b->id = id;
    if (source == active) {
        if (currentplayer->flags & 2) b->viewFlag = 1;
        b->pos[0] = view->pos[0];
        b->pos[1] = view->pos[1];
        b->pos[2] = view->pos[2];
        if (hand->type == 18) {
            float limit = 1.0f;
            if (!right) limit = 1.7f;
#ifdef VERSION_EU
            b->age += view->delay / 50.0f - 0.4f;
#else
            b->age += view->delay / 60.0f - 0.4f;
#endif
            if (b->age >= limit) {
                b->velocity[0] = 0;
                b->velocity[1] = 0;
                b->velocity[2] = 0;
            }
        }
    } else {
        b->pos[0] = hand->muzzle[0];
        b->pos[1] = hand->muzzle[1];
        b->pos[2] = hand->muzzle[2];
    }
    b->last[0] = b->pos[0];
    b->last[1] = b->pos[1];
    b->last[2] = b->pos[2];
    switch (b->type) {
    case 2: case 3: case 4:
        b->color[0] = 0.5f;
        b->color[1] = 0.5f;
        b->color[2] = 0.2f;
        if (b->source == 1) b->trail[0] = particleNewTracer(&b->trail[0], hand->muzzle, b->velocity, 15 - (1 << currentplayer->index));
        else b->trail[0] = particleNewTracer(&b->trail[0], hand->muzzle, b->velocity, 15);
        if (b->source == 1) b->trail[1] = particleNewTracer(&b->trail[1], view->pos, b->velocity, 1 << currentplayer->index);
        break;
    case 5: case 6: case 7: {
        int color;
        if (b->type == 5) {
            color = 0;
            b->color[0] = 1;
            b->tint[0] = 1;
            b->color[1] = 0;
            b->color[2] = 0;
            b->tint[1] = 0;
            b->tint[2] = 0;
        } else if (b->type == 6) {
            color = 1;
            b->color[1] = 1;
            b->tint[1] = 1;
            b->color[0] = 0;
            b->color[2] = 0;
            b->tint[0] = 0;
            b->tint[2] = 0;
        } else {
            color = 2;
            b->color[0] = 0;
            b->color[1] = 0;
            b->color[2] = 1;
            b->tint[2] = 1;
            b->tint[0] = 0;
            b->tint[1] = 0;
        }
        if (b->source == 1) b->trail[0] = particleNewPulse(&b->trail[0], color, hand->muzzle, b->velocity, 15 - (1 << currentplayer->index));
        else b->trail[0] = particleNewPulse(&b->trail[0], color, hand->muzzle, b->velocity, 15);
        if (b->source == 1) b->trail[1] = particleNewPulse(&b->trail[1], color, view->pos, b->velocity, 1 << currentplayer->index);
        break;
    }
    case 8: case 9:
        b->color[0] = 0.8f;
        b->color[1] = 0.8f;
        b->color[2] = 0.4f;
        b->model = propNew(223, hand->muzzle[0], hand->muzzle[1], hand->muzzle[2], prop->yaw + 180);
        b->model->flags10 |= 0x40000000;
        break;
    case 10: case 11: case 12: case 13: {
        int model;
        switch (b->type) {
        case 10:
            b->color[0] = 0.1f;
            b->color[1] = 0.3f;
            b->color[2] = 0.5f;
            /* Fall through. */
        case 11:
            b->color[1] = 0.1f;
            b->color[2] = 0.1f;
            b->color[0] = 0.4f;
            break;
        case 12:
            b->color[0] = 0.1f;
            b->color[1] = 0.1f;
            b->color[2] = 0.4f;
            break;
        case 13:
            b->color[0] = 0.2f;
            b->color[1] = 0.2f;
            b->color[2] = 0.2f;
            break;
        }
        switch (b->type) {
        case 10: case 13: model = 224; break;
            /* Fall through. */
        case 11: case 12: model = 225; break;
        default: model = -1; break;
        }
        b->model = propNew(model, hand->muzzle[0], hand->muzzle[1], hand->muzzle[2], 0);
        propSetMtxRoll(b->model, b->model->ob, b->velocity, 35);
        b->model->flags10 |= 0x40000000;
        break;
    }
    case 17: case 18:
        b->color[0] = 0.3f;
        b->color[1] = 0.3f;
        b->color[2] = 0.1f;
        b->model = propNew(232, hand->muzzle[0], hand->muzzle[1], hand->muzzle[2], 0);
        b->model->mode = 2;
        b->model->flags10 &= ~32;
        b->spin[0] = (newrnd() * (1.0f / 4294967296.0f) - 0.5f) * 70;
        b->spin[1] = 0;
        b->spin[2] = (newrnd() * (1.0f / 4294967296.0f) - 0.5f) * 70;
        break;
    case 14: {
        int i, found, index;
        Prop *model;
        float max = 0;
        b->color[0] = 0.3f;
        b->color[2] = 0.3f;
        b->color[1] = 0.6f;

        model = propNew(230, hand->muzzle[0], hand->muzzle[1], hand->muzzle[2], 0);
        model->mode = 2;
        model->flags10 |= 0x40000000;
        b->model = model;
        index = -1;
        found = 0;
        for (i = 0; i < 20 && !found; i++) {
            Bullet *old = actor->mines[i];
            if (old) {
                if (old->age > max) {
                    max = old->age;
                    index = i;
                }
            } else {
                actor->mines[i] = b;
                found = 1;
            }
        }
        if (!found && index >= 0) {
            actor->mines[index]->player = -1;
            actor->mines[index] = b;
        }
        break;
    }
    case 15:
        b->color[0] = 0.3f;
        b->color[1] = 0.3f;
        b->color[2] = 0.3f;
        b->model = propNew(231, hand->muzzle[0], hand->muzzle[1], hand->muzzle[2], 0);
        b->model->mode = 2;
        b->model->flags10 |= 0x40000000;
        break;
    case 16: {
        Prop *model;
        b->color[1] = 0.3f;
        b->color[2] = 0.3f;
        b->color[0] = 0.4f;
        model = propNew(227, hand->muzzle[0], hand->muzzle[1], hand->muzzle[2], 0);
        model->flags10 |= 0x40000000;
        model->mode = 2;
        b->model = model;
        b->extra2 = propNew(228, hand->muzzle[0], hand->muzzle[1], hand->muzzle[2], 0);
        b->extra2->flags10 |= 0x40000000;
        b->extra2->mode = 2;
        b->extra1 = propNew(229, hand->muzzle[0], hand->muzzle[1], hand->muzzle[2], 0);
        b->extra1->flags10 |= 0x40000000;
        b->extra1->mode = 2;
        break;
    }
    case 19:
        b->color[0] = 0;
        b->color[1] = 0;
        b->color[2] = 0;
        b->model = propNew(233, hand->muzzle[0], hand->muzzle[1], hand->muzzle[2], b->color[0]);
        b->model->mode = 2;
        b->model->flags10 |= 0x40000000;
        b->spin[0] = (newrnd() * (1.0f / 4294967296.0f) - 0.5f) * 70;
        b->spin[1] = 0;
        b->spin[2] = (newrnd() * (1.0f / 4294967296.0f) - 0.5f) * 70;
        if (!right) b->velocity[1] += 0.05f;
        else b->velocity[1] += 0.2f;
        break;
    }
}


/**
 * Returns a view's reload animation to idle.
 *
 * @behavior Clears the reload fields. For guns 11 and 13 it also rebuilds the visible rounds from
 *     the clip count.
 * @param g view state.
 * @param c hand that names the gun and clip.
 */
void resetPlayerGunReload(GunViewState *g, GunHandState *c) {
    int type = c->type;
    g->kick = 0;
    g->returnAngle = 0;
    if (type == 11 || type == 13) {
        g->angle = 0;
        g->spin = 0;
    }
    g->count = 0;
    if (c->type == 11 || c->type == 13) {
        int clip = c->clip[guns[c->type].ammotype];
        int i;
        if (clip > 0) {
            g->model->ob->flags = 2;
        }
        for (i = 0; i < clip - 1; i++) {
            g->model->ob->flags |= (256 >> i);
        }
    }
    g->casingDone = 0;
    g->delay = -1;
    g->active = 0;
}

/**
 * Puts a first person view into its freshly drawn state.
 *
 * @behavior Clears the animation, sway, recoil and kick fields, sets state 5 and ready to fire,
 *     resets the reload and sets both idle timers to 1000.
 * @param g view state. Its model object MUST exist.
 * @param p hand data of that view.
 */
void resetPlayerGun(GunViewState *g, GunHandState *p) {
    Prop *model;
    g->timer = 0;
    model = g->model;
    g->offset[0] = 0;
    g->offset[1] = 0;
    g->offset[2] = 0;
    g->shift = 0;
    g->recoilStep = 0;
    model->pitch = 0;
    model->yaw = 0;
    model->rollOffset = 0;
    g->recoil = 0;
    g->shake[0] = 0;
    g->shake[1] = 0;
    g->shake[2] = 0;
    g->shakeWeight = 0;
    g->wobble = 0;
    g->kickStage = 0;
    g->barrelAngle = 0;
    g->angle = 0;
    g->spin = 0;
    g->firstShell = 0;
    g->secondShell = 0;
    g->rumble = 0;
    g->state = 5;
    g->shotIssued = 1;
    resetPlayerGunReload(g, p);
    g->tick = 1000;
    p->shotTimer = 1000;
}


void matrixRotZXY(float *, float, float, float);
void sceVu0UnitMatrix(float *);
void sceVu0CopyMatrix(float *, float *);
float powf(float, float);
int joyGetShockLeft(int);
int joyGetShockRight(int);
void joySetShock(int, int, int);


#ifdef VERSION_EU
#define GUN_FRAME(x) ((float)((x) / 1.2))
#define GUN_DELTA(x) ((x) * updateframesf * 1.2f)
#elif defined(VERSION_US_1_1)
#define GUN_FRAME(x) (x)
#define GUN_DELTA(x) ((x) * updateframesf)
#else
#define GUN_FRAME(x) ((float)(x))
#define GUN_DELTA(x) ((x) * updateframesf)
#endif
#ifdef VERSION_US_1_1
#define RECOIL_DELTA(x) ((x) * updateframesi)
#else
#define RECOIL_DELTA(x) GUN_DELTA(x)
#endif
#ifdef VERSION_US_2_0
#define GUN_DAMP(x) ((x) * 0.9f)
#else
#define GUN_DAMP(x) (x)
#endif
#define PART_SIN(x) g_SinTable[(int)((x) * 325.94931f + 0.5f) & 2047]
#define PART_MATRIX(i) ((float *)v->model->ob->mtx + (i) * 16)
#define PART_BASE(base) ((ObPart *)(base) - *(int *)(base))
#define PART_TURN(mat, tmp, p, z, xangle, yangle, zangle)                                               \
    {                                                                                                   \
        matrixTrans(mat, p[0], p[1], (z));                                                              \
        matrixRotZXY(tmp, xangle, yangle, zangle);                                                      \
        sceVu0MulMatrix(mat, mat, tmp);                                                                 \
        matrixTrans(tmp, -p[0], -p[1], -p[2]);                                                          \
        sceVu0MulMatrix(mat, mat, tmp);                                                                 \
    }
/**
 * Animates the moving parts of the first person gun each frame.
 *
 * @behavior Resets the part matrices, fires a delayed shot once due, applies sway, recoil and spin
 *     to the model, may rumble the pad, and poses slide, barrel and lever parts by the fire mode
 *     data. Gun 20 ejects its casing from here.
 * @param v view state.
 * @param hand hand holding the gun.
 * @note Timing and damping constants differ between the three builds.
 */
void gunUpdateParts(GunViewState *v, GunHandState *hand)
{
    GunInfo *info = &guns[hand->type];
    GunMode *mode = &info->modes[1];
    float m[16], first[16], second[16];
    float t;
    int i;
    if (!v->mode)
        mode = &info->modes[0];
    for (i = 0; i < ((int *)v->model->ob->model)[1]; i++)
        sceVu0UnitMatrix(PART_MATRIX(i));
    if (v->delay != -1)
        v->delay += updateframesi;
    if (!v->shotIssued && v->delay >= info->shotDelay && hand->type != 18 && updateframesi > 0)
        playerFireShots(v);
    t = (float)gameframe / 20;
    v->model->pos[0] +=
        v->offset[0] + PART_SIN(t * 1.1f) * mode->strength * v->wobble + v->shake[0] * v->shakeWeight;
    v->model->pos[1] += v->offset[1] + PART_SIN(t) * mode->strength * v->wobble + v->shake[1] * v->shakeWeight;
    v->model->pos[2] +=
        v->offset[2] + PART_SIN(t * 1.2f) * mode->strength * v->wobble + v->shake[2] * v->shakeWeight;
    v->angle += v->spin * updateframesf;
    if (hand->type == 23 && v->delay >= 9)
        v->angle = 0;
    if (v->rumble > 0.1f && updateframesi &&
        ((currentplayer->prefs->flags & 0x50) == 0x50)) {
        GunPlayer *player = currentplayer;
        int left = joyGetShockLeft(player->index);
        int right = joyGetShockRight(currentplayer->index);
        joySetShock(player->index, left, right + (int)(v->rumble * 128));
    }
    for (i = 0; i < updateframesi; i++) {
        v->shift *= GUN_DAMP(mode->damp);
        v->offset[0] *= GUN_DAMP(mode->damp);
        v->offset[1] *= GUN_DAMP(mode->damp);
        v->offset[2] *= GUN_DAMP(mode->damp);
        v->spin *= GUN_DAMP(mode->spinDecay);
        v->shakeWeight *= GUN_DAMP(mode->weightDecay);
        v->wobble *= GUN_DAMP(mode->wobbleDecay);
        v->rumble *= GUN_DAMP(mode->rumbleDecay);
    }
    if (hand->type != 20 && (v->delay != -1 || !v->empty))
        v->recoil *= powf(mode->decay, updateframesf);
    else if (v->delay >= GUN_FRAME(25) && v->delay < GUN_FRAME(33))
        v->recoil += RECOIL_DELTA(mode->recoil);
    else if (v->delay > GUN_FRAME(33) && !v->casingDone) {
        fireCartridges(v, hand, info, mode);
        v->casingDone = 1;
    } else if (v->delay > GUN_FRAME(37) && v->delay < GUN_FRAME(50))
        v->recoil -= RECOIL_DELTA(mode->recoil);
    v->shake[0] += GUN_DELTA(v->shakeVelocity[0]);
    v->shake[1] += GUN_DELTA(v->shakeVelocity[1]);
    v->shake[2] += GUN_DELTA(v->shakeVelocity[2]);
    if (v->kickStage == 1) {
        v->kick += GUN_DELTA(mode->kickSpeed);
        if (mode->kickSpeed < 0) {
            if (v->kick < mode->kickLimit) {
                v->kick = mode->kickLimit;
                v->kickStage = 2;
            }
        } else if (v->kick > mode->kickLimit) {
            v->kick = mode->kickLimit;
            v->kickStage = 2;
        }
        if (v->kickStage > info->stages)
            v->kickStage = 0;
        if ((hand->type == 23 || hand->type == 9) && v->empty && v->delay == -1)
            v->kickStage = 1;
    } else
        v->kick *= powf(mode->kickDecay, updateframesf);
    if (v->kickStage == 2) {
        v->returnAngle += mode->returnSpeed * updateframesf;
        if (mode->returnSpeed < 0) {
            if (v->returnAngle < mode->returnLimit) {
                v->returnAngle = mode->returnLimit;
                v->kickStage = 0;
            }
        } else if (v->returnAngle > mode->returnLimit) {
            v->returnAngle = mode->returnLimit;
            v->kickStage = 0;
        }
    } else if (v->kickStage != 1)
        v->returnAngle *= powf(mode->returnDecay, updateframesf);
    if (info->matrix[0] >= 0) {
        matrixTrans(PART_MATRIX(info->matrix[0]), 0, 0, v->recoil);
        if (hand->type == 5) {
            float a = v->recoil * 90 * -12, b = v->recoil * -90 * -12;
            ObPart *base = PART_BASE(v->model->ob->model);
            float *mat = PART_MATRIX(5);
            float *p = (float *)base->points + 3;
            PART_TURN(mat, m, p, p[2] + v->recoil, 0, a * 3.14159274f / 180, 0)
            p = (float *)base->points + 6;
            mat = PART_MATRIX(4);
            PART_TURN(mat, m, p, p[2] + v->recoil, 0, b * 3.14159274f / 180, 0)
        }
    }
    if (info->pivot[0] >= 0) {
        float *p = (float *)PART_BASE(v->model->ob->model)->points + info->pivot[0] * 3;
        float *mat = PART_MATRIX(info->matrix[1]);
        PART_TURN(mat, m, p, p[2], 0, 0, v->angle * 3.14159274f / 180)
        if (hand->type == 11 || hand->type == 13)
            for (i = 2; i < 10; i++)
                sceVu0CopyMatrix(PART_MATRIX(i), mat);
    }
    if (info->pivot[1] >= 0) {
        float *p = (float *)PART_BASE(v->model->ob->model)->points + info->pivot[1] * 3;
        float *mat = PART_MATRIX(info->matrix[2]);
        PART_TURN(mat, first, p, p[2], v->kick * 3.14159274f / 180, 0, 0)
    }
    if (info->pivot[2] >= 0) {
        float *p = (float *)PART_BASE(v->model->ob->model)->points + info->pivot[2] * 3;
        float *mat = PART_MATRIX(info->matrix[3]);
        PART_TURN(mat, second, p, p[2], v->returnAngle * 3.14159274f / 180, 0, 0)
    }
    if (hand->type == 18)
        v->model->rollOffset -= 50;
    if (hand->type == 25) {
        v->model->rollOffset -= 50;
        v->model->pitch -= 30;
    }
}
#undef PART_TURN
#undef PART_MATRIX
#undef PART_BASE
#undef PART_SIN
#undef GUN_FRAME
#undef RECOIL_DELTA
#undef GUN_DELTA
#undef GUN_DAMP

/**
 * Animates the break barrel reload and its two shells.
 *
 * @behavior Poses the barrel hinge by `v->barrelAngle`. The two shell props ride the barrel, or in state
 *     11 fly on by their velocity once per call.
 * @param v view state with the shell props.
 * @param hand unused.
 */
void updateShotgunReload(GunViewState *v, GunHandState *hand) {
    float m[16], hinge[16], rot[16], offset[3], pivot[3];
    int *base = (int *)v->model->ob->model;
    float *mtx = (float *)v->model->ob->mtx + 32;
    ObPart *seg = (ObPart *)base - *base;
    float *p = (float *)seg->points + 9;
    Prop *ob;
    matrixTrans(mtx, p[0], p[1], p[2]);
    matrixRotZXY(m, v->barrelAngle * 3.1415927f / 180.0f, 0.0f, 0.0f);
    sceVu0MulMatrix(mtx, mtx, m);
    matrixTrans(m, -p[0], -p[1], -p[2]);
    sceVu0MulMatrix(mtx, mtx, m);
    if (v->firstShell && v->secondShell) {
        if (v->state == 11) {
            v->firstShell->pos[0] += v->firstShell->fpos[0];
            v->firstShell->pos[1] += v->firstShell->fpos[1];
            v->firstShell->pos[2] += v->firstShell->fpos[2];
            v->secondShell->pos[0] += v->secondShell->fpos[0];
            v->secondShell->pos[1] += v->secondShell->fpos[1];
            v->secondShell->pos[2] += v->secondShell->fpos[2];
        } else {
            ob = v->model;
            matrixRotZXY(hinge, v->barrelAngle * 3.1415927f / 180.0f, 0.0f, 0.0f);
            matrixRotZXY(rot, v->model->pitch * 3.1415927f / 180.0f, v->model->yaw * 3.1415927f / 180.0f, v->model->rollOffset * 3.1415927f / 180.0f);
            p = (float *)seg->points + 9;
            pivot[0] = p[0];
            pivot[1] = p[1];
            pivot[2] = p[2];
            p = (float *)seg->points;
            offset[0] = p[0] - pivot[0];
            offset[1] = p[1] - pivot[1];
            offset[2] = p[2] - pivot[2];
            matrixVecRotAligned(hinge, offset);
            matrixVecRotAligned(rot, pivot);
            matrixVecRotAligned(rot, offset);
            v->firstShell->pos[0] = offset[0] + pivot[0] + ob->pos[0];
            v->firstShell->pos[1] = offset[1] + pivot[1] + ob->pos[1];
            v->firstShell->pos[2] = offset[2] + pivot[2] + ob->pos[2];
            v->firstShell->pitch = v->model->pitch + v->barrelAngle;
            v->firstShell->yaw = v->model->yaw;
            v->firstShell->rollOffset = v->model->rollOffset;
            p = (float *)seg->points + 9;
            pivot[0] = p[0];
            pivot[1] = p[1];
            pivot[2] = p[2];
            p = (float *)seg->points + 3;
            offset[0] = p[0] - pivot[0];
            offset[1] = p[1] - pivot[1];
            offset[2] = p[2] - pivot[2];
            matrixVecRotAligned(hinge, offset);
            matrixVecRotAligned(rot, pivot);
            matrixVecRotAligned(rot, offset);
            v->secondShell->pos[0] = offset[0] + pivot[0] + ob->pos[0];
            v->secondShell->pos[1] = offset[1] + pivot[1] + ob->pos[1];
            v->secondShell->pos[2] = offset[2] + pivot[2] + ob->pos[2];
            v->secondShell->pitch = v->model->pitch + v->barrelAngle;
            v->secondShell->yaw = v->model->yaw;
            v->secondShell->rollOffset = v->model->rollOffset;
        }
    }
}


void matrixVecMulAligned(float *m, float *v);
int *particleNewGunSparks(int a, float *pos, float *vel);
void particleSetViewmask(int *p, int m);

/**
 * Draws the burning fuse of a held explosive.
 *
 * @behavior Interpolates between the first two model vertices and spawns sparks there on two frames
 *     of every three, visible only to the current player.
 * @param g fuse gun data with its object.
 * @param hand unused.
 * @param frac position along the fuse, 0 at the first vertex to 1 at the second.
 */
void updateFuse(GunViewState *g, GunHandState *hand, float frac) {
    float m[16];
    float a[3];
    float b[3];
    float d[3];
    float p[3];
    float z[3];
    Prop *ob = g->model;
    int *base = (int *)ob->ob->model;
    ObPart *seg;
    float *v;
    seg = (ObPart *)base - *base;
    matrixTransRotZXY(m, ob->pos[0], ob->pos[1], ob->pos[2],
                      ob->pitch * 3.1415927f / 180.0f, ob->yaw * 3.1415927f / 180.0f, ob->rollOffset * 3.1415927f / 180.0f);
    v = (float *)seg->points;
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
    matrixVecMulAligned(currentplayer->inverseViewMatrix, p);
    if (gameframe % 3) {
        memset(z, 0, 12);
        particleSetViewmask(particleNewGunSparks(0, p, z), 1 << currentplayer->index);
    }
}
/**
 * Gives a player the zoom levels of a gun.
 *
 * @behavior Copies the two field of view values from the gun table.
 * @param chr player record to write.
 * @param id gun index.
 */
void gunSetPlayerZoom(GunPlayer *chr, int id) {
    GunInfo *g = &guns[id];
    chr->fov[2] = g->fov1;
    chr->fov[3] = g->fov2;
}
#ifdef VERSION_EU
#define GUN_FPS 50.0f
#else
#define GUN_FPS 60.0f
#endif
int ilinkGetNumLocalPlayers(void);
void propDelete(Prop *p);
void obInstSetAnim(void *inst, int anim, float t);
int joyNewBut(int player);
int joyBut(int player);
int joyReleaseBut(int player);
void propRemovePropFromCollisionList(Prop *p);
Prop *chrNew(int type, int head, int alt, int chrnum, int pad, int bbox, float x, float y, float z,
             float angle);
void matrixRotY(float *m, float angle);
int curAnimComplete(void *inst);
Prop *propSwipeTest(Prop *p, float *pos, float *from, float *to, float *hitPos, float *hitNormal);
int chrGetLastHitPart(void);
void chrSetLastHitPart(int part);
float anglediff(float from, float to);

/* The shotgun reload runs every step at this fraction of its base length. */
#define GUN_SHOTGUN_TIME(seconds) ((seconds) * 0.65f)
/* Magnitude of a value; the argument is evaluated twice. */
#define GUN_ABS(x) ((x) >= 0 ? (x) : -(x))
/* Sends the current view rumble to the player's pad, with the small motor on one frame in four. */
#define GUN_RUMBLE_PAD()                                                                     \
    {                                                                                        \
        GunPlayer *player = currentplayer;                                                   \
        int low = joyGetShockLeft(player->index);                                            \
        int high = joyGetShockRight(currentplayer->index);                                   \
        joySetShock(player->index, low, (gameframe & 3) ? high : high + 128);                \
    }

/**
 * Runs one hand of the current player's first person weapon for a frame: places the view model, then
 * advances its state.
 *
 * @behavior Advances the shot timers, adds walk sway to the model, then runs `v->state`: 0 empty hand,
 *     turret fire or melee body; 1 ready (fire, reload, switch); 2 and 6 lower and raise; 3 to 5 put
 *     away and switch; 7 and 8 reload; 9 to 14 shotgun reload; 15 to 17 fuse grenade; 18 and 19 after
 *     the throw. State 4 does nothing here. Ends by setting model flag 0x1 from `viewguns`.
 * @param v view state of the hand. It belongs to the current player.
 * @param left nonzero for the left hand.
 * @note State 0 copies no eye offset into `offset` when the player model's gender word is neither 0
 *     nor 1 and the character type is not 24, so the melee body is placed from stack contents.
 * @note The melee body is created with the character type passed as both the type and the head of
 *     `chrNew`.
 * @note Timers advance by `updateframesf` over 60, or over 50 in the EU build. The angles added to
 *     the model that also equal 60 do not change.
 */
void gunUpdate(GunViewState *v, int left) {
    GunChr *chr = (GunChr *)currentplayer->prop->door;
    GunHandState *hand = left ? &chr->hands[0] : &chr->hands[1];
    ComboPair *pair;
    int type;
    float m[16];
    float offset[3];
    float move[16];
    float part[16];
    float tip[3];
    float end[3];
    float hitPos[3];
    float hitDir[3];

    pair = &guncombos[chr->combo];
    type = left ? pair->left : pair->right;
    if ((left && !gunLeftHandAble(chr)) || (!left && !gunRightHandAble(chr))) {
        type = -1;
    }
    v->tick += updateframesi;
    hand->shotTimer += updateframesi;
    if (v->model) {
        v->model->ob->flags &= ~1;
    }
    if (hand->prop) {
        hand->prop->ob->flags &= ~3;
    }

    if (v->state && v->model) {
        float wave = g_SinTable[(int)((float)gameframe * 3.14159274f / 180 * 325.94931f + 0.5f) & 2047];
        float previous =
            g_SinTable[(int)((float)(gameframe - updateframesi) * 3.14159274f / 180 * 325.94931f + 0.5f) & 2047];
        GunInfo *info = &guns[hand->type];
        float side = 1.0f;
        float scale;
        float swayWeight;
        float swayAngle;
        float look;
        float roll;
        if (left) {
            side = -1.0f;
        }
        if (wave >= 0.5f && previous < 0.5f) {
            v->recoilStep = newrnd() * (1.0f / 4294967296.0f) * 5.0f;
        }
        roll = side * ((wave - 0.5f) * v->recoilStep);
        v->model->pos[0] = (left ? -info->viewPosition[0] : info->viewPosition[0]) + currentplayer->sway;
        v->model->pos[1] = info->viewPosition[1] + currentplayer->bob2;
        v->model->pos[2] = info->viewPosition[2] + currentplayer->recoilPitch;
        if ((hand->type >= 14 && hand->type <= 18) || hand->type == 25) {
            swayWeight = 0.2f;
        } else {
            swayWeight = 1.0f;
        }
        scale = currentplayer->fov[0] / 60.0f;
        swayAngle = swayWeight * 30.0f;
        v->model->pitch = v->shift + swayAngle * currentplayer->lookDelta[3] * scale;
        look = currentplayer->lookDelta[2];
        v->model->yaw = 180.0f - (ilinkGetNumLocalPlayers() == 2 ? swayAngle * 2 : swayAngle) * look * scale;
        v->model->rollOffset = roll + -2.0f;
    }

    switch (v->state) {
    case 0:
        if (type >= 0 && currentplayer->moveState != 6 && currentplayer->moveState != 7) {
            hand->type = type;
            v->timer = 0;
            chr->pendingCombo = chr->combo;
            v->state = 4;
            if (v->model) {
                propDelete(v->model);
                v->model = 0;
            }
        } else if (!left) {
            Prop *model = v->model;
            Prop *owner = currentplayer->prop;
            int moveState = currentplayer->moveState;
            int anim = owner->ob->animBlock[3] == 1 ? 503 : 465;
            int operating = 0;
            if (moveState != 6 && moveState != 7) {
                currentplayer->fov[3] = currentplayer->fov[2] = 60.0f;
            } else if (moveState == 7) {
                if (!v->model) {
                    operating = 1;
                } else if (!curAnim(v->model, anim)) {
                    operating = 1;
                }
            }
            if (operating) {
                Prop *turret = ((PropCharacter *)owner->door)->remote;
                GunHandState *gunner = (GunHandState *)((RTRemote *)turret->door)->link;
                if (joyBut(currentplayer->index) & currentplayer->controls.values[0]) {
                    gunRemoteFire(turret, gunner, 0, 0, 4, currentplayer->index);
                } else if (joyBut(currentplayer->index) & currentplayer->controls.values[1]) {
                    gunRemoteFire(turret, gunner, 1, 0, 4, currentplayer->index);
                }
            } else {
                GunChr *body;
                if (!model) {
                    model = v->model = chrNew(chr->type, chr->type, 0, currentplayer->index + 104, -1, 0,
                                              owner->pos[0], owner->pos[1], owner->pos[2], owner->yaw);
                    propRemovePropFromCollisionList(model);
                    model->type = 16;
                    model->room = currentplayer->index + 201;
                    model->flags10 |= 0x40000000 | (0x1000000 << currentplayer->index);
                    model->ob->flags &= 0x3FFF;
                    obInstSetAnim(model->ob, 3, 1.0f);
                }
                model->yaw = owner->yaw;
                model->yawMin = owner->yawMin;
                model->yawMax = owner->yawMax;
                body = (GunChr *)model->door;
                body->aimPitch = currentplayer->turn[2];
                body->facing = currentplayer->turn[0];
                if (chr->type == 24) {
                    offset[0] = offsetvecjoy_rf[0];
                    offset[1] = offsetvecjoy_rf[1];
                    offset[2] = offsetvecjoy_rf[2];
                } else if (currentplayer->prop->ob->animBlock[3] == 0) {
                    offset[0] = offsetvecjoy_m[0];
                    offset[1] = offsetvecjoy_m[1];
                    offset[2] = offsetvecjoy_m[2];
                } else if (currentplayer->prop->ob->animBlock[3] == 1) {
                    offset[0] = offsetvecjoy_f[0];
                    offset[1] = offsetvecjoy_f[1];
                    offset[2] = offsetvecjoy_f[2];
                }
                matrixRotY(m, owner->yawMin * 3.14159274f / 180);
                matrixVecMulAligned(m, offset);
                {
                    GunPlayer *player = (GunPlayer *)owner->handlerFlags;
                    model->pos[0] = player->feet[0] + offset[0];
                    model->pos[1] = player->feet[1] + (player->eye[1] - player->feet[1]) - player->height
                                    + offset[1];
                    model->pos[2] = player->feet[2] + offset[2];
                }
                if (curAnim(model, anim)) {
                    if (curAnimComplete(model->ob)) {
                        model->ob->flags &= 0x7FFF;
                        obInstSetAnim(model->ob, 3, 1.0f);
                    } else if (v->shotIssued) {
                        Prop *hit = 0;
                        matrixTransRotY(move, model->pos[0], model->pos[1], model->pos[2],
                                        model->yaw * 3.14159274f / 180);
                        sceVu0MulMatrix(part, move, (float *)model->ob->mtx + model->ob->skeleton->matrix * 16);
                        tip[0] = part[12];
                        tip[1] = part[13];
                        tip[2] = part[14];
                        sceVu0MulMatrix(part, move, (float *)model->ob->mtx + model->ob->skeleton->flash * 16);
                        end[0] = tip[0] + (part[12] - tip[0]) * 2.5f;
                        end[1] = tip[1] + (part[13] - tip[1]) * 2.5f;
                        end[2] = tip[2] + (part[14] - tip[2]) * 2.5f;
                        if (body->shotPos[0] != 0 || body->shotPos[1] != 0 || body->shotPos[2] != 0) {
                            float frame = model->ob->state.anim.frame;
                            float last = ((float *)pAnimations[model->ob->state.anim.number])[4];
                            if (frame > last * 0.2f && frame < last * 0.5f) {
                                Prop *found = propSwipeTest(owner, tip, body->shotPos, end, hitPos, 0);
                                if (found == pLastPropPunched[currentplayer->index]) {
                                    found = 0;
                                }
                                hit = found;
                            }
                        }
                        if (hit && updateframesi > 0) {
                            float inv;
                            bulletExplodeMines(hitPos, 0.25f);
                            hitDir[0] = end[0] - tip[0];
                            hitDir[1] = end[1] - tip[1];
                            hitDir[2] = end[2] - tip[2];
                            pLastPropPunched[currentplayer->index] = hit;
                            inv = 1.0f / sqrtf(hitDir[0] * hitDir[0] + hitDir[1] * hitDir[1] + hitDir[2] * hitDir[2]);
                            hitDir[0] *= inv;
                            hitDir[1] *= inv;
                            hitDir[2] *= inv;
                            if (hit->type == 8) {
                                int count = hit->ob->model->numparts;
                                int i;
                                if (hit->ob->skeleton->partTypes[chrGetLastHitPart()]) {
                                    if (hit->ob->skeleton->partTypes[chrGetLastHitPart()] != 11) {
                                        for (i = 0; i < count; i++) {
                                            if (!hit->ob->skeleton->partTypes[i]) {
                                                chrSetLastHitPart(i);
                                                break;
                                            }
                                        }
                                    }
                                }
                                if (GUN_ABS(anglediff(owner->yawMin, hit->yawMin)) < 60.0f) {
                                    propDamage(hit, owner, hitPos, 1, end, hitDir, 0, 0, 0.8f);
                                } else {
                                    propDamage(hit, owner, hitPos, 1, end, hitDir, 0, 0, 0.5f);
                                }
                            } else {
                                propDamage(hit, owner, hitPos, 1, end, hitDir, 0, 0, 0.4f);
                            }
                        }
                        body->shotPos[0] = end[0];
                        body->shotPos[1] = end[1];
                        body->shotPos[2] = end[2];
                    }
                } else if (!(chr->animFlags & 0x20)) {
                    if ((joyBut(currentplayer->index) & currentplayer->controls.values[0])
                        || (joyBut(currentplayer->index) & currentplayer->controls.values[1])) {
                        ObInstance *ob = v->model->ob;
                        pLastPropPunched[currentplayer->index] = 0;
                        v->shotIssued = 1;
                        ob->flags |= 0x8000;
                        obInstSetAnim(ob, anim, 1.1f);
                        if (updateframesi > 0) {
                            if (newrnd() * (1.0f / 4294967296.0f) > 0.5f) {
                                soundStart(171, owner->pos);
                            } else {
                                soundStart(172, owner->pos);
                            }
                        }
                        body->shotPos[0] = 0;
                        body->shotPos[1] = 0;
                        body->shotPos[2] = 0;
                    }
                }
            }
        }
        break;
    case 1: {
        GunInfo *info = &guns[hand->type];
        gunUpdateParts(v, hand);
        if (hand->type != type) {
            v->state = 2;
            v->timer = 0;
            if (currentplayer->moveState != 6 && currentplayer->moveState != 7) {
                currentplayer->fov[2] = info->fov1;
                currentplayer->fov[3] = info->fov2;
            }
        } else if (currentplayer->moveState != 4 && updateframesi > 0) {
            int ammo = guns[type].ammotype;
            int both = 0;
            int leftTick;
            int rightTick;
            int other;
            int turn;
            if (guncombos[chr->pendingCombo].left != -1) {
                both = !chr->bagprop;
            }
            rightTick = currentplayer->hands[1].tick;
            leftTick = both ? currentplayer->hands[0].tick : -1;
            other = leftTick;
            if (left) {
                other = both ? rightTick : leftTick;
            }
            turn = 0;
            if (both && currentplayer->hands[0].state == 1 && chr->hands[0].clip[ammo] > 0) {
                if (rightTick < leftTick || currentplayer->hands[1].state != 1 || !chr->hands[1].clip[ammo]) {
                    turn = 1;
                }
            }
            if (joyNewBut(currentplayer->index) & currentplayer->controls.values[3]) {
                gunReload((GunChr *)currentplayer->prop->door, hand, v, 1, left);
            }
            if (joyNewBut(currentplayer->index) & currentplayer->controls.values[0]) {
                if (v->tick >= info->modes[0].delay[0] && !(both && other < info->modes[0].delay[0] / 2)
                    && left == turn) {
                    gunPlayerFire(hand, v, 0, 0, left);
                }
            } else if (joyBut(currentplayer->index) & currentplayer->controls.values[0]) {
                if (v->tick >= info->modes[0].delay[1] && !(both && other < info->modes[0].delay[1] / 2)
                    && left == turn) {
                    gunPlayerFire(hand, v, 0, 1, left);
                }
            } else if (joyNewBut(currentplayer->index) & currentplayer->controls.values[1]) {
                if (v->tick >= info->modes[1].delay[0] && !(both && other < info->modes[0].delay[0] / 2)
                    && left == turn) {
                    gunPlayerFire(hand, v, 1, 0, left);
                }
            } else if (joyBut(currentplayer->index) & currentplayer->controls.values[1]) {
                if (v->tick >= info->modes[1].delay[1] && !(both && other < info->modes[0].delay[1] / 2)
                    && left == turn) {
                    gunPlayerFire(hand, v, 1, 1, left);
                }
            } else {
                v->empty = 0;
            }
            if (!(joyBut(currentplayer->index) & currentplayer->controls.values[0])
                && !(joyBut(currentplayer->index) & currentplayer->controls.values[1]) && hand->type != -1
                && !hand->clip[info->ammotype]) {
                gunReload((GunChr *)currentplayer->prop->door, hand, v, 0, left);
            }
        }
        break;
    }
    case 2: {
        float t = v->timer / 0.35f;
        v->model->pos[1] -= t * 0.4f;
        gunUpdateParts(v, hand);
        v->model->pitch += t * 60.0f;
        v->timer += updateframesf / GUN_FPS;
        if (v->timer >= 0.35f) {
            v->timer = 0;
            v->state = 3;
        }
        break;
    }
    case 7: {
        float duration = 0.35f;
        float t;
        if (hand->type == 8) {
            duration = 0.32f;
        }
        t = v->timer / duration;
        v->model->pos[1] -= t * 0.2f;
        v->model->pitch += t * 60.0f;
        gunUpdateParts(v, hand);
        v->timer += updateframesf / GUN_FPS;
        if (v->timer >= duration) {
            if (hand->type == 23) {
                GunInfo *info = &guns[hand->type];
                GunMode *mode = &info->modes[1];
                int i;
                if (!v->mode) {
                    mode = &info->modes[0];
                }
                for (i = 0; i < v->count; i++) {
                    addCartridge(v->player, 0, mode->casing, (CaseHand *)hand, (CaseModelState *)v,
                                 (CaseGun *)info, (CaseChr *)chr);
                }
            }
            resetPlayerGunReload(v, hand);
            v->state = 8;
            v->timer = 0;
        }
        break;
    }
    case 6: {
        GunInfo *info = &guns[hand->type];
        float t = (0.35f - v->timer) / 0.35f;
        v->model->pos[1] -= t * 0.4f;
        v->model->pitch += t * 60.0f;
        gunUpdateParts(v, hand);
        v->timer += updateframesf / GUN_FPS;
        if (v->timer >= 0.35f) {
            v->timer = 0;
            v->state = 1;
            currentplayer->fov[2] = info->fov1;
            currentplayer->fov[3] = info->fov2;
            if (currentplayer->flags & 2) {
                currentplayer->fov[1] = currentplayer->fov[2];
            }
            if (hand->type == 25) {
                soundStart(135, 0);
            } else if (hand->type != 18) {
                soundStart(137, 0);
            }
        }
        break;
    }
    case 8: {
        GunInfo *info = &guns[hand->type];
        float duration = 0.35f;
        float t;
        if (hand->type == 8) {
            duration = 0.32f;
        }
        t = (duration - v->timer) / duration;
        v->model->pitch += t * 60.0f;
        v->model->pos[1] -= t * 0.2f;
        gunUpdateParts(v, hand);
        v->timer += updateframesf / GUN_FPS;
        if (v->timer >= duration) {
            v->timer = 0;
            v->state = 1;
            currentplayer->fov[2] = info->fov1;
            currentplayer->fov[3] = info->fov2;
        }
        break;
    }
    case 9: {
        float t = v->timer / GUN_SHOTGUN_TIME(0.15f);
        v->barrelAngle = t * 45.0f;
        v->model->pitch += t * -20.0f;
        gunUpdateParts(v, hand);
        updateShotgunReload(v, hand);
        v->timer += updateframesf / GUN_FPS;
        if (v->timer >= GUN_SHOTGUN_TIME(0.15f)) {
            resetPlayerGunReload(v, hand);
            v->state = 10;
            v->timer = v->timer - GUN_SHOTGUN_TIME(0.15f) + 0.0f;
        }
        break;
    }
    case 10: {
        float t = v->timer / GUN_SHOTGUN_TIME(0.25f);
        float u = 1.0f - t;
        float side = 1.0f;
        if (left) {
            side = -1.0f;
        }
        v->model->pos[1] -= t * 0.0f;
        v->model->pitch += -90.0f - u * -70.0f;
        v->model->rollOffset += side * (t * 35.0f);
        gunUpdateParts(v, hand);
        updateShotgunReload(v, hand);
        v->timer += updateframesf / GUN_FPS;
        if (v->timer >= GUN_SHOTGUN_TIME(0.25f)) {
            resetPlayerGunReload(v, hand);
            v->state = 11;
            v->timer = v->timer - GUN_SHOTGUN_TIME(0.25f) + 0.0f;
            v->firstShell->fpos[0] = 0;
            v->firstShell->fpos[1] = -0.02f;
            v->firstShell->fpos[2] = 0.02f;
            v->secondShell->fpos[0] = 0;
            v->secondShell->fpos[1] = -0.02f;
            v->secondShell->fpos[2] = 0.02f;
        }
        break;
    }
    case 11: {
        float side = 1.0f;
        float t;
        if (left) {
            side = -1.0f;
        }
        t = v->timer / GUN_SHOTGUN_TIME(0.8f);
        v->model->pos[1] -= t * 0.15f * t * t + 0.0f;
        v->model->pitch += t * 140.0f * t + -90.0f;
        v->model->rollOffset += side * ((1.0f - t) * 35.0f);
        gunUpdateParts(v, hand);
        updateShotgunReload(v, hand);
        v->timer += updateframesf / GUN_FPS;
        if (v->timer >= GUN_SHOTGUN_TIME(0.8f)) {
            v->state = 14;
            v->timer = v->timer - GUN_SHOTGUN_TIME(0.8f) + 0.0f;
            propDelete(v->firstShell);
            v->firstShell = 0;
            propDelete(v->secondShell);
            v->secondShell = 0;
        }
        break;
    }
    case 14:
        v->model->pos[1] += -0.15f;
        v->model->pitch += 50.0f;
        v->timer += updateframesf / GUN_FPS;
        gunUpdateParts(v, hand);
        if (v->timer >= GUN_SHOTGUN_TIME(0.3f)) {
            float spawn;
            v->timer = 0;
            v->state = 12;
            spawn = v->timer;
            v->firstShell = propNew(222, spawn, spawn, spawn, spawn);
            v->firstShell->previousMode = v->firstShell->mode = 2;
            v->firstShell->room = currentplayer->index + 201;
            v->firstShell->flags10 |= 0x40000000;
            v->secondShell = propNew(222, spawn, spawn, spawn, spawn);
            v->secondShell->previousMode = v->secondShell->mode = 2;
            v->secondShell->room = currentplayer->index + 201;
            v->secondShell->flags10 |= 0x40000000;
        }
        updateShotgunReload(v, hand);
        break;
    case 12: {
        float t = v->timer / GUN_SHOTGUN_TIME(0.1f);
        v->model->pos[1] -= (1.0f - t) * 0.15f;
        v->model->pitch += 50.0f - t * 70.0f;
        gunUpdateParts(v, hand);
        updateShotgunReload(v, hand);
        v->timer += updateframesf / GUN_FPS;
        if (v->timer >= GUN_SHOTGUN_TIME(0.1f)) {
            v->timer = 0;
            v->state = 13;
            soundDelayStartEx(197, 0, 3, 0);
        }
        break;
    }
    case 13: {
        float t = v->timer / GUN_SHOTGUN_TIME(0.15f);
        float u = 1.0f - t;
        v->barrelAngle = u * 45.0f * u * u;
        v->model->pitch += u * -20.0f;
        gunUpdateParts(v, hand);
        updateShotgunReload(v, hand);
        v->timer += updateframesf / GUN_FPS;
        if (v->timer >= GUN_SHOTGUN_TIME(0.15f)) {
            v->timer = 0;
            v->state = 1;
            propDelete(v->firstShell);
            v->firstShell = 0;
            propDelete(v->secondShell);
            v->secondShell = 0;
        }
        break;
    }
    case 3: {
        int i;
        for (i = 1; i < 15; i++) {
            chr->slotAmmo[i] += hand->clip[i];
            if (chr->slotAmmo[i] > ammoinfo[i].max) {
                chr->slotAmmo[i] = ammoinfo[i].max;
            }
            hand->clip[i] = 0;
        }
        if (v->firstShell) {
            propDelete(v->firstShell);
            v->firstShell = 0;
        }
        if (v->secondShell) {
            propDelete(v->secondShell);
            v->secondShell = 0;
        }
        propDelete(v->model);
        v->model = 0;
        if (hand->prop) {
            propDelete(hand->prop);
            hand->prop = 0;
        }
        hand->type = type;
        chr->pendingCombo = chr->combo;
        if (type < 0) {
            v->state = 0;
        } else {
            v->state = 4;
            v->timer = 0;
        }
        break;
    }
    case 5:
        v->timer -= updateframesf / GUN_FPS;
        if (v->timer <= 0.0f) {
            int ammo = guns[hand->type].ammotype;
            int total = chr->slotAmmo[ammo] + hand->clip[ammo];
            int able = 0;
            int otherEmpty;
            if (guncombos[chr->combo].left != -1) {
                able = gunLeftHandAble(chr) != 0;
            }
            otherEmpty = 0;
            if (able) {
                otherEmpty = (left ? chr->hands[1].clip[ammo] : chr->hands[0].clip[ammo]) < 1;
            }
            if (total <= 0 && !gunShouldKeepWithNoAmmo(chr, chr->combo) && (!able || otherEmpty)) {
                v->timer = 0;
                v->state = 3;
                changeToComboWithAmmo(chr);
            } else {
                v->timer = 0;
                v->state = 6;
            }
        }
        v->model->pos[1] += -0.4f;
        v->model->pitch += 60.0f;
        gunUpdateParts(v, hand);
        break;
    case 15: {
        float t = v->timer / 0.2f;
        v->model->rollOffset += t * -50.0f;
        v->model->pos[1] -= t * 0.1f;
        gunUpdateParts(v, hand);
        v->timer += updateframesf / GUN_FPS;
        if (v->timer >= 0.2f) {
            v->timer = 0;
            v->state = 16;
            soundStart(186, 0);
        }
        break;
    }
    case 16: {
        float t = v->timer / 0.2f;
        float u = 1.0f - t;
        v->model->rollOffset += u * -50.0f;
        v->model->pos[1] -= u * 0.1f;
        gunUpdateParts(v, hand);
        updateFuse(v, hand, 0.0f);
        v->timer += updateframesf / GUN_FPS;
        if (v->timer >= 0.2f) {
            v->timer = 0;
            v->state = 17;
            soundStart(178, 0);
        }
        if ((currentplayer->prefs->flags & 0x50) == 0x50) {
            GUN_RUMBLE_PAD();
        }
        break;
    }
    case 17: {
        float duration = 1.7f;
        float t = v->timer / duration;
        gunUpdateParts(v, hand);
        updateFuse(v, hand, t);
        v->timer += updateframesf / GUN_FPS;
        if (v->timer >= duration
            || (!(joyBut(currentplayer->index) & currentplayer->controls.values[0])
                && !(joyBut(currentplayer->index) & currentplayer->controls.values[1]))
            || (joyReleaseBut(currentplayer->index) & currentplayer->controls.values[0])
            || (joyReleaseBut(currentplayer->index) & currentplayer->controls.values[1])) {
            playerFireShots(v);
        }
        if ((currentplayer->prefs->flags & 0x50) == 0x50) {
            GUN_RUMBLE_PAD();
        }
        break;
    }
    case 18:
        v->timer -= updateframesf / GUN_FPS;
        if (v->timer <= 0.0f) {
            if (chr->slotAmmo[guns[hand->type].ammotype] <= 0) {
                v->timer = 0;
                v->state = 3;
                changeToComboWithAmmo(chr);
            } else {
                v->timer = 0;
                v->state = 19;
            }
        }
        v->model->pos[1] += -0.4f;
        v->model->pitch += 90.0f;
        gunUpdateParts(v, hand);
        break;
    case 19: {
        GunInfo *info = &guns[hand->type];
        float t = (0.35f - v->timer) / 0.35f;
        v->model->pos[1] -= t * 0.4f;
        v->model->pitch += t * 90.0f;
        gunUpdateParts(v, hand);
        v->timer += updateframesf / GUN_FPS;
        if (v->timer >= 0.35f) {
            v->timer = 0;
            v->state = 1;
            currentplayer->fov[2] = info->fov1;
            currentplayer->fov[3] = info->fov2;
        }
        break;
    }
    }

    if (v->model) {
        if (viewguns) {
            v->model->flags10 |= 1;
        } else {
            v->model->flags10 &= ~1;
        }
    }
}
#undef GUN_SHOTGUN_TIME
#undef GUN_ABS
#undef GUN_RUMBLE_PAD

void propSetAttached(Prop *p, ObInstance *obj, int part, int mode);

Prop *gunNew(int obj, float x, float y, float z, float w);

/**
 * Builds the first person view model and world prop for the gun now in a hand.
 *
 * @behavior Deletes the old hand prop, then creates the view model and hand prop, attaches it,
 *     resets the view, refills the clip from the reserve and sets the field of view. A left hand
 *     the character may not use only gets `state` 0.
 * @param g view state of the hand.
 * @param hand hand data naming the gun.
 * @param left nonzero for the left hand. Nothing more happens unless the right hand's gun matches
 *     the combo's right gun.
 * @note Every clip entry is zeroed before reloading, and this function does not return the old
 *     rounds to the reserve.
 */
void gunCreatePlayerGun(GunViewState *g, GunHandState *hand, int left) {
    GunInfo *info = &guns[hand->type];
    GunChr *chr = (GunChr *)currentplayer->prop->door;
    Prop *ob;
    Prop *p;
    int i;
    float fov1;
    if (hand->prop) {
        propDelete(hand->prop);
        hand->prop = 0;
    }
    if (left) {
        if (chr->hands[1].type != guncombos[chr->combo].right) {
            return;
        }
    }
    if (!left || gunLeftHandAble(chr)) {
        ob = gunNew(info->object, 0.0f, -100.0f, 0.0f, 0.0f);
        ob->mode = 2;
        ob->previousMode = 2;
        ob->room = currentplayer->index + 201;
        ob->flags10 |= 0x40000000;
        g->model = ob;
        obInstSetAnim(ob->ob, 1, 0.0f);
        /* Stored as an untyped pointer so the compiler may load currentplayer ahead of this store. */
        *(void **)&hand->prop = propNew(info->model, -8.6f, 1.0f, -9.3f, 0.0f);
        p = currentplayer->prop;
        propSetAttached(hand->prop, p->ob, left ? ((ObSkeletonInstance *)p->ob)->bones->boneMatrix[4] : ((ObSkeletonInstance *)p->ob)->bones->boneMatrix[5], left ? 2 : 1);
        ((AttachProp *)hand->prop)->pos[0] = currentplayer->prop->pos[0];
        ((AttachProp *)hand->prop)->pos[1] = currentplayer->prop->pos[1];
        ((AttachProp *)hand->prop)->pos[2] = currentplayer->prop->pos[2];
        resetPlayerGun(g, hand);
        for (i = 14; i >= 0; i--) {
            hand->clip[i] = 0;
        }
        gunReloadCore((GunChr *)currentplayer->prop->door, hand, g);
        resetPlayerGunReload(g, hand);
        fov1 = info->fov1;
        currentplayer->fov[2] = fov1;
        currentplayer->fov[3] = info->fov2;
        if (currentplayer->flags & 2) {
            currentplayer->fov[1] = fov1;
        } else {
            currentplayer->fov[2] = currentplayer->fov[1];
            currentplayer->fov[1] = 60.0f;
        }
    } else {
        g->state = 0;
    }
}


float sinf(float x);
void statsAdd(int stat, int player, float value);
void gunUpdate(GunViewState *gun, int left);
/**
 * Decides whether the current player's left gun should be drawn.
 *
 * @behavior Checks that the left hand is usable, holds a gun and that the right hand matches the
 *     combo.
 * @param hand left hand data.
 * @return 1 when visible, otherwise 0.
 */
int gunIsLeftGunVisible(GunHandState *hand) {
    GunChr *chr = (GunChr *)currentplayer->prop->door;
    if (gunLeftHandAble(chr) && hand->type != 0 && chr->hands[1].type == guncombos[chr->combo].right) {
        return 1;
    }
    return 0;
}

/**
 * Fires the player's detonator.
 *
 * @behavior Explodes and forgets all recorded mines and plays sound 195 if there were any. Switches
 *     weapon when the reserve of ammo type 11 is empty.
 * @param chr owner of the mines.
 */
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
    if (chr->slotAmmo[11] <= 0) {
        changeToComboWithAmmo(chr);
    }
}
/**
 * Hides a character's muzzle flash.
 *
 * @behavior Clears flag bits 0 and 1 of the gun object, if the hand has one.
 * @param p character prop.
 * @param hand nonzero for the left hand, 0 for the right.
 */
void gunChrMuzzleOff(Prop *p, int hand) {
    GunChr *chr = (GunChr *)p->door;
    GunHandState *gh = hand ? &chr->hands[0] : &chr->hands[1];
    if (gh->prop != 0) {
        gh->prop->ob->flags &= ~3;
    }
}
int gunRightHandAble(GunHand *g);

/**
 * Keeps a character's held gun prop matching its combo.
 *
 * @behavior When the wanted gun changes, deletes the old prop and attaches a new one. An unusable
 *     hand holds nothing. It then sets flag bit 0 of the prop when `viewguns` is set and clears it
 *     otherwise.
 * @param p character prop.
 * @param left nonzero for the left hand.
 */
void gunChrUpdate(Prop *p, int left) {
    GunChr *chr = (GunChr *)p->door;
    int gun;
    GunHandState *h = left ? &chr->hands[0] : &chr->hands[1];
    ComboPair *c = &guncombos[chr->combo];
    if (left) {
        gun = c->left;
    } else {
        gun = c->right;
    }
    if (left) {
        if (!gunLeftHandAble(chr)) {
            goto bad;
        }
    } else if (!gunRightHandAble(chr)) {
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
            /* The cast looks redundant, but the register allocation depends on it. */
            h->prop = propNew(((GunInfo *)guns)[gun].model, p->pos[0], p->pos[1], p->pos[2], 0.0f);
            propSetAttached(h->prop, p->ob, left ? ((ObSkeletonInstance *)p->ob)->bones->boneMatrix[4] : ((ObSkeletonInstance *)p->ob)->bones->boneMatrix[5], left ? 2 : 1);
            ((AttachProp *)h->prop)->pos[0] = chr->prop->pos[0];
            ((AttachProp *)h->prop)->pos[1] = chr->prop->pos[1];
            ((AttachProp *)h->prop)->pos[2] = chr->prop->pos[2];
        }
    }
    if (h->prop) {
        if (viewguns) {
            h->prop->flags10 |= 1;
        } else {
            h->prop->flags10 &= ~1;
        }
    }
}

/**
 * Runs the current player's weapon logic for one frame.
 *
 * @behavior Handles the weapon switch buttons, advances the walk bob, updates both views and builds
 *     a new gun for a hand in state 4. Records the right clip count in `righthandprevammo` and
 *     clears some character fields after 0.6 s.
 * @note Editing links or props forces combo 0. The EU build counts 50 frames per second.
 */
void gunTick(void) {
    GunChr *chr = (GunChr *)currentplayer->prop->door;
    float angle, amount, bobAngle;
    GunPlayer *p;
    if (padlinkedit || propedit) {
        chr->combo = 0;
    } else if (currentplayer->moveState != 4 &&
               currentplayer->moveState != 6 &&
               currentplayer->moveState != 7) {
        if (joyNewBut(currentplayer->index) & currentplayer->controls.values[8]) {
            statsAdd(60, chr->chrnum, 1.0f);
            chr->combo = getnextcombo(chr);
        }
        if (joyNewBut(currentplayer->index) & currentplayer->controls.values[9]) {
            statsAdd(60, chr->chrnum, 1.0f);
            chr->combo = getprevcombo(chr);
        }
    }
    p = currentplayer;
    if (p->prevFrameStep > 0) {
        p->bobCycle += p->speedFlat * 0.15f / p->prevFrameStep * updateframesf;
    }
    angle = p->bobCycle * 360.0f;
    bobAngle = (angle * 2.0f + 45.0f) * 3.14159265f / 180.0f;
    angle = angle * 3.14159265f / 180.0f;
    amount = currentplayer->speedFlat * 0.1f / currentplayer->prevFrameStep;
    p->sway = amount * sinf(angle);
    currentplayer->bob2 = amount * sinf(bobAngle);
    righthandprevammo = 0;
    currentplayer->recoilPitch = 0.0f;
    if (chr->hands[1].type != -1) {
        righthandprevammo = chr->hands[1].clip[guns[chr->hands[1].type].ammotype];
    }
    gunUpdate(&currentplayer->hands[1], 0);
    gunUpdate(&currentplayer->hands[0], 1);
    if (currentplayer->hands[1].state == 4) {
        gunCreatePlayerGun(&currentplayer->hands[1], &chr->hands[1], 0);
    }
    if (currentplayer->hands[0].state == 4) {
        gunCreatePlayerGun(&currentplayer->hands[0], &chr->hands[0], 1);
    }
#ifdef VERSION_EU
    chr->shotClock += updateframesf / 50.0f;
#else
    chr->shotClock += updateframesf / 60.0f;
#endif
    if (chr->shotClock > 0.6f) {
        chr->clearedAfterShot[0] = 0;
        chr->clearedAfterShot[1] = 0;
        chr->clearedAfterShot[2] = 0;
    }
}

/**
 * Updates the weapons of every active computer character.
 *
 * @behavior Calls `enemyGunUpdate` for the `numactivechars` entries after the players in `chrinfo`.
 */
void chrgunTick(void) {
    int i;
    for (i = lvnumplayers; i < lvnumplayers + numactivechars; i++) {
        enemyGunUpdate(chrinfo[i].prop);
    }
}
int dlSetBlend(int mode);
int dlSetZB(int mode);
int dlSetDitherMatrix(int mode);
void propGfxRoom(int room, int pass);

/**
 * Draws the current player's first person guns over the scene.
 *
 * @behavior Draws the player's gun room in three passes with different depth and blend modes, then
 *     restores the depth and dither modes. Draws nothing when the field of view is below 13.5.
 * @note The blend mode numbers differ on US 1.1. The blend mode is not restored.
 */
void gunGfx(void) {
    int depthMode;
    int dither;

    if (currentplayer->fov[0] < 13.5f) {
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
/**
 * Teardown hook of the gun module.
 *
 * @behavior Does nothing.
 */
void gunEnd(void) {
}

/**
 * Gives a character ammo without exceeding the carry limit.
 *
 * @behavior Adds to the reserve, then trims it so reserve plus loaded rounds is at most
 *     `ammoinfo[].max`.
 * @param chr owner.
 * @param ammotype ammo type.
 * @param amount rounds to add.
 */
void gunAddAmmo(GunChr *chr, int ammotype, int amount) {
    int in_gun = gunGetGunAmmo(chr, ammotype);
    int max_ammo;
    chr->slotAmmo[ammotype] += amount;
    max_ammo = ammoinfo[ammotype].max;
    if (chr->slotAmmo[ammotype] + in_gun > max_ammo) {
        chr->slotAmmo[ammotype] = max_ammo - in_gun;
    }
}
/**
 * Counts the rounds of one ammo type already loaded in the held guns.
 *
 * @behavior Sums the clips of the hands of `chr->pendingCombo` whose gun uses the type.
 * @param chr owner of the guns.
 * @param ammotype ammo type.
 * @return loaded round count.
 */
int gunGetGunAmmo(GunChr *chr, int ammotype) {
    int left = 0, leftType = 0, right = 0, rightType = 0;
    int total = 0;

    if (guncombos[chr->pendingCombo].right != -1) {
        GunHandState *hand = &chr->hands[1];
        GunViewState *view = &currentplayer->hands[1];
        if (view && hand) {
            int ammo = guns[guncombos[chr->pendingCombo].right].ammotype;
            right = hand->clip[ammo];
            rightType = ammo;
        }
    }
    if (guncombos[chr->pendingCombo].left != -1) {
        GunHandState *hand = &chr->hands[0];
        GunViewState *view = &currentplayer->hands[0];
        if (view && hand) {
            int ammo = guns[guncombos[chr->pendingCombo].left].ammotype;
            left = hand->clip[ammo];
            leftType = ammo;
        }
    }
    if (rightType == ammotype) total += right;
    if (leftType == ammotype) total += left;
    return total;
}

/**
 * Decides whether a combo is a legal choice for a character right now.
 *
 * @behavior Requires ownership, and ammo counting reserve and loaded rounds for each gun unless the
 *     combo may be kept empty. A character without a usable left hand may not pick a combo with the
 *     current right gun.
 * @param g gun owner.
 * @param idx combo index. 0 is always allowed.
 * @return 1 when allowed, otherwise 0.
 */
int gunShouldSwitchTo(GunHand *g, int idx) {
    GunChr *chr = (GunChr *)g;
    int rightAmmo, leftAmmo, left, leftType, right, rightType;

    if (idx == 0) return 1;
    if (chr->combos[idx]) {
        rightAmmo = 1;
        leftAmmo = 1;
        rightType = right = leftType = left = 0;

        if (guncombos[chr->pendingCombo].right != -1) {
            GunHandState *hand = &chr->hands[1];
            GunViewState *view = &currentplayer->hands[1];
            if (view && hand) {
                int ammo = guns[guncombos[chr->pendingCombo].right].ammotype;
                right = hand->clip[ammo];
                rightType = ammo;
            }
        }
        if (guncombos[chr->pendingCombo].left != -1) {
            GunHandState *hand = &chr->hands[0];
            GunViewState *view = &currentplayer->hands[0];
            if (view && hand) {
                int ammo = guns[guncombos[chr->pendingCombo].left].ammotype;
                left = hand->clip[ammo];
                leftType = ammo;
            }
        }
        if (guncombos[idx].right != -1) {
            int type = guns[guncombos[idx].right].ammotype;
            rightAmmo = chr->slotAmmo[type];
            if (type == rightType) rightAmmo += right;
            if (type == leftType) rightAmmo += left;
        }
        if (guncombos[idx].left != -1) {
            int type = guns[guncombos[idx].left].ammotype;
            leftAmmo = chr->slotAmmo[type];
            if (type == rightType) leftAmmo += right;
            if (type == leftType) leftAmmo += left;
        }
        if ((!rightAmmo || !leftAmmo) && !gunShouldKeepWithNoAmmo(chr, idx)) return 0;
        if (!gunLeftHandAble(g) && guncombos[chr->combo].right == guncombos[idx].right) return 0;
        return 1;
    }
    return 0;
}

/**
 * Switches to a gun that new ammo has made usable again, if the player's preference allows.
 *
 * @behavior Scans owned combos using the ammo type whose clip is empty and selects each whose rank
 *     is no worse than the combo then selected.
 * @param chr character that took the ammo. Non players are ignored.
 * @param ammotype ammo type taken.
 * @param flag nonzero to suppress the switch.
 * @note Only auto switch preferences 0 and 2 switch.
 */
void gunPickedUpAmmo(GunChr *chr, int ammotype, int flag) {
    int *prefs;
    int pref;
    int i;
    if (chr->prop->handlerFlags == 0) {
        return;
    }
    if (flag != 0) {
        return;
    }
    prefs = (int *)((GunPlayer *)chr->prop->handlerFlags)->prefs;
    if (prefs == 0) {
        return;
    }
    pref = prefs[22];
    if (pref != 0 && pref != 2) {
        return;
    }
    for (i = 1; i < 33; i++) {
        if (chr->combos[i] != 0) {
            int has = 0;
            int n = 0;
            if (guncombos[i].left != -1) {
                GunInfo *g = &guns[guncombos[i].left];
                if (g->ammotype == ammotype) {
                    n = chr->hands[0].clip[ammotype];
                    has = 1;
                }
            }
            if (guncombos[i].right != -1) {
                GunInfo *g = &guns[guncombos[i].right];
                if (g->ammotype == ammotype) {
                    n = chr->hands[1].clip[ammotype];
                    has = 1;
                }
            }
            if (has && n == 0) {
                if (!(guncombos[chr->combo].rank < guncombos[i].rank)) {
                    chr->combo = i;
                }
            }
        }
    }
}
/**
 * Decides whether a newly collected weapon should be drawn at once.
 *
 * @behavior Computer characters take any combo of equal or better rank. Players follow their auto
 *     switch preference: 0 any legal combo, 1 never, 2 only a legal one of equal or better rank.
 * @param chr character that picked up the weapon.
 * @param combo combo index picked up.
 * @return 1 to switch, otherwise 0.
 */
int gunShouldSwitchToOnPickup(GunChr *chr, int combo) {
    GunPlayer *player = (GunPlayer *)chr->prop->handlerFlags;
    int autoswitch = 0;
    if (player == 0) {
        return guncombos[combo].rank <= guncombos[chr->combo].rank;
    } else {
        if (player->prefs != 0) {
            autoswitch = ((int *)player->prefs)[22];
        }
        switch (autoswitch) {
        case 0:
            return gunShouldSwitchTo(chr, combo);
        case 1:
            return 0;
        case 2:
            if (guncombos[chr->combo].rank < guncombos[combo].rank) {
                return 0;
            }
            return gunShouldSwitchTo(chr, combo);
        }
    }
    return 0;
}
/**
 * Debug hook for gun statistics.
 *
 * @behavior Does nothing.
 */
void gunDebugPrintStats(void) {
}

/**
 * Keeps the detonator selectable while its mines are still out.
 *
 * @behavior Checks the 20 mine entries for combo 19.
 * @param chr owner.
 * @param type combo index.
 * @return 1 when the combo is 19 and a mine is recorded, otherwise 0.
 */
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

/**
 * Tells whether the detonator has anything to set off.
 *
 * @behavior Checks the 20 mine entries.
 * @param chr owner of the mines.
 * @return 1 when one is recorded, otherwise 0.
 */
int gunCanDetonateMines(GunChr *chr) {
    int i;
    for (i = 0; i < 20; i++) {
        if (chr->mines[i] != 0) {
            return 1;
        }
    }
    return 0;
}

/**
 * Tells whether the character can use its left hand.
 *
 * @behavior Reads `g->bagprop`.
 * @param g gun owner.
 * @return 1 when `flags` is 0, otherwise 0.
 */
int gunLeftHandAble(GunHand *g) {
    return g->bagprop == 0;
}

int gunRightHandAble(GunHand *g);
int gunLeftHandActive(GunHand *g);
int gunRightHandActive(GunHand *g);

/**
 * Tells whether the character can use its right hand.
 *
 * @behavior Reads `g->bagprop` and the game option bits.
 * @param g gun owner.
 * @return 0 when `flags` is set and `curgameparms[20]` has bit 0x800, otherwise 1.
 */
int gunRightHandAble(GunHand *g) {
    if (g->bagprop != 0 && (curgameparms[20] & 0x800)) {
        return 0;
    }
    return 1;
}

/**
 * Tells whether the left hand is wielding a gun.
 *
 * @behavior Combines `gunLeftHandAble` with the combo's left gun.
 * @param g gun owner.
 * @return 1 when usable and armed, otherwise 0.
 */
int gunLeftHandActive(GunHand *g) {
    if (gunLeftHandAble(g) && guncombos[g->combo].left != -1) {
        return 1;
    }
    return 0;
}
/**
 * Tells whether the right hand is wielding a gun.
 *
 * @behavior Combines `gunRightHandAble` with the combo's right gun.
 * @param g gun owner.
 * @return 1 when usable and armed, otherwise 0.
 */
int gunRightHandActive(GunHand *g) {
    if (gunRightHandAble(g) && guncombos[g->combo].right != -1) {
        return 1;
    }
    return 0;
}

/**
 * Tells whether the character is dual wielding.
 *
 * @behavior Tests both hands.
 * @param g gun owner.
 * @return 1 when both are active, otherwise 0.
 */
int gunBothHandsActive(GunHand *g) {
    int left = gunLeftHandActive(g);
    int right = gunRightHandActive(g);
    return left && right;
}

/**
 * Detects a player in the middle of an unarmed punch.
 *
 * @behavior Checks for combo 0 with the right view holding a model, its shot issued and object flag 0x8000.
 * @param g gun owner. It MAY be null. Non players never punch.
 * @return 1 while punching, otherwise 0.
 */
int gunIsPunching(GunHand *g) {
    if (g != 0 && g->chrnum < lvnumplayers) {
        GunPlayer *p = &players[g->chrnum];
        if (g->combo == 0 && p->hands[1].model != 0 && p->hands[1].shotIssued != 0 && (p->hands[1].model->ob->flags & 0x8000)) {
            return 1;
        }
    }
    return 0;
}

/**
 * Tells whether auto aim applies to the weapon held.
 *
 * @behavior Excludes combos 6 and 17.
 * @param g gun owner. It MAY be null.
 * @return 0 for combos 6 and 17, otherwise 1.
 */
int gunDoesAutoAim(GunHand *g) {
    if (g != 0 && (g->combo == 6 || g->combo == 17)) {
        return 0;
    }
    return 1;
}
