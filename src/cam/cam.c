#include "../../include/cam.h" /* TimeSplitters (USA) v2.00, cam/cam.c. */


float pm[4][2][16] = { { 0 } };
float mvm[4][2][16] = { { 0 } };
float mvpm[4][2][16] = { { 0 } };
float imvm[4][2][16] = { { 0 } };
float flexcam[6] = { 0 };

__asm__(
	".pushsection .rodata,\"a\",@progbits\n"
	"\t.align 0\n"
#ifndef VERSION_US_2_0
	"\t.word 0x00000000, 0x3f800000, 0x00000000, 0x00000000\n"
#endif
    ".set camUp, . - 16\n"
    ".popsection\n"
	".pushsection .sdata,\"aw\",@progbits\n"
	"\t.align 0\n"
	"\t.globl cammode\n"
	"cammode:\n"
	"\t.word 0x00000000\n"
	"\t.globl mnum\n"
	"mnum:\n"
	"\t.word 0x00000000\n"
	"near:\n"
	"\t.word 0x3e19999a\n"
	"far:\n"
	"\t.word 0x447a0000\n"
	"\t.globl viewprop_mode\n"
	"viewprop_mode:\n"
#ifdef VERSION_US_2_0
	"\t.word 0x00000000, 0xff7fffff, 0x00000000, 0x25207325\n"
	"\t.word 0x00000073\n"
#else
	"\t.word 0x00000000\n"
#endif
	"\t.popsection\n"
	".pushsection .sbss,\"aw\",@nobits\n"
	"\t.align 0\n"
	"\t.globl viewprop_dirx\n"
	"viewprop_dirx:\n"
	"\t.space 4\n"
	"\t.globl viewprop_diry\n"
	"viewprop_diry:\n"
	"\t.space 4\n"
	"\t.globl viewprop_dist\n"
	"viewprop_dist:\n"
	"\t.space 4\n"
	"\t.globl viewprop_side\n"
	"viewprop_side:\n"
	"\t.space 4\n"
	"\t.globl viewprop_height\n"
	"viewprop_height:\n"
#ifdef VERSION_US_1_1
	"\t.space 8\n"
#else
	"\t.space 4\n"
#endif
	"\t.popsection\n"
	".pushsection .bss,\"aw\",@nobits\n"
	"\t.align 0\n"
	"lastcampos:\n"
	"\t.space 16\n"
	"lastproppos:\n"
	"\t.space 16\n"
	"\t.popsection\n"
);

/**
 * Restarts the camera module.
 * @behavior Sets cammode to 0.
 */
void camRestart(void) {
	cammode = 0;
}

/**
 * Resets the camera module for a new level.
 * @behavior Calls camRestart.
 */
void camReset(void) {
	camRestart();
}

/**
 * Ends the camera module.
 * @behavior Does nothing.
 */
void camEnd(void) {
}

/**
 * Sets the camera mode that camTick runs.
 * @behavior Writes cammode.
 * @param mode 0 or 7 eye view, 1 start chase then 2 chase, 3 no view update, 4 start orbit then 5
 *   orbit, 6 follow behind the target, 8 flexcam view, 9 spin around the player prop. Others act as
 *   0.
 */
void camSetMode(int mode) {
	cammode = mode;
}

/**
 * Gets the camera mode.
 * @behavior Reads cammode.
 * @return The current camera mode.
 */
int camGetMode(void) {
	return cammode;
}


#include "../../include/cam_layout.h"



void *memset(void *, int, unsigned int);
int debugmenuGetJoyMode(void);
void viewTick(void);
void matrixPerspective(float *, float, float, float, float);
float tanf(float);
float cosf(float);
float sinf(float);
int joyNewButLOCAL(int);
int joyButLOCAL(int);
float joyGetAxisLOCAL(int, int);
CamProp *propGetNext(CamProp *, int);
int moveFindRoom(CamVec *, float, float);
void matrixLookAt(float *, CamVec *, CamVec *, CamVec *);
void sceVu0MulMatrix(float *, float *, float *);
void sceVu0InversMatrix(float *, float *);
int bgLineTest(int, CamVec *, CamVec *, int, CamVec *, CamVec *, int *, int, int, int);
#ifdef VERSION_EU
#define CAM_HZ 50.0f
#define ASPECT 0.5333333f
#define ROTATION 0.36f
#else
#define CAM_HZ 60.0f
#define ASPECT 0.46666667f
#define ROTATION 0.3f
#endif
#define PI 3.14159265f

/**
 * Builds the camera matrices of the current player for this frame.
 * @behavior Points the player matrices at the buffers for mnum and flips mnum, sets the projection
 *   and tanX and tanY, places the camera by cammode, then computes combined and inverse. Modes 1
 *   and 4 advance to 2 and 5. Runs viewTick when the debug joy mode is 2. Mode 5 reads local pad 1.
 * @note mnum flips per call, not per frame, so with an even number of calls per frame each player
 *   keeps reusing the same buffer.
 * @note Mode 5 wraps the orbit angles into 360 to 720 degrees.
 * @hazard Mode 5 dereferences the player target unchecked, including after propGetNext returns
 *   null.
 */
void camTick(void) {
    CamPlayer *p = currentplayer;
    CamVec up = camUp;
    CamVec target;
    CamVec dir;
    CamProp *prop;
    float cx, sx, cy, sy;

    memset(&target, 0, sizeof(target));
    currentplayer->projection = pm[currentplayer->index][mnum];
    currentplayer->view = mvm[currentplayer->index][mnum];
    currentplayer->combined = mvpm[currentplayer->index][mnum];
    currentplayer->inverse = imvm[currentplayer->index][mnum];
    mnum = 1 - mnum;
    if (debugmenuGetJoyMode() == 2) {
        viewTick();
    }
    matrixPerspective(currentplayer->projection, window.width * ASPECT / window.height,
                      currentplayer->fov * PI / 180.0f, near, far);
    currentplayer->tanY = tanf(currentplayer->fov * 0.5f * PI / 180.0f);
    currentplayer->tanX = currentplayer->tanY * ASPECT * ((float)window.width / window.height);
    switch (camGetMode()) {
    case 4:
        viewprop_mode = 0;
        viewprop_dist = 2.5f;
        cammode = 5;
        viewprop_dirx = 0.0f;
        viewprop_diry = 0.0f;
        viewprop_height = 0.0f;
        viewprop_side = 0.0f;
        if (p->target && p->target->type == 8) {
            viewprop_height += p->height * 0.5;
        }
        /* Fall through to the orbit controls. */
    case 5:
        if (joyNewButLOCAL(1) & 0x80) {
            p->target = propGetNext(p->target, 8);
        }
        prop = p->target;
        if (joyNewButLOCAL(1) & 0x20) {
            if (++viewprop_mode >= 3) {
                viewprop_mode = 0;
            }
        }
        viewprop_dist -= joyGetAxisLOCAL(1, 3) / 20.0f;
        if (joyButLOCAL(1) & 0x40) {
            viewprop_height += joyGetAxisLOCAL(1, 1) / 20.0f;
            viewprop_side += joyGetAxisLOCAL(1, 0) / 20.0f;
        } else {
            viewprop_dirx += joyGetAxisLOCAL(1, 0) * 180.0f / CAM_HZ;
            while (viewprop_dirx > 360.0f) viewprop_dirx -= 360.0;
            while (viewprop_dirx < 360.0f) viewprop_dirx += 360.0;
            viewprop_diry += joyGetAxisLOCAL(1, 1) * 180.0f / CAM_HZ;
            while (viewprop_diry > 360.0f) viewprop_diry -= 360.0;
            while (viewprop_diry < 360.0f) viewprop_diry += 360.0;
        }
        cx = cosf(viewprop_dirx * PI / 180.0f);
        sx = sinf(viewprop_dirx * PI / 180.0f);
        cy = cosf(viewprop_diry * PI / 180.0f);
        sy = sinf(viewprop_diry * PI / 180.0f);
        dir.x = cy * sx;
        dir.y = sy;
        dir.z = cy * cx;
        if (viewprop_mode < 2) {
            target.x = prop->pos.x;
            target.y = prop->pos.y + viewprop_height;
            target.z = prop->pos.z;
            target.x += viewprop_side * dir.z;
            target.z -= viewprop_side * dir.x;
            lastproppos.x = target.x;
            lastproppos.y = target.y;
            lastproppos.z = target.z;
            if (!viewprop_mode) {
                p->camera.x = target.x + viewprop_dist * dir.x;
                p->camera.y = target.y + viewprop_dist * dir.y;
                p->camera.z = target.z + viewprop_dist * dir.z;
                lastcampos.x = target.x;
                lastcampos.y = target.y;
                lastcampos.z = target.z;
            }
        } else {
            target.x = lastproppos.x;
            target.y = lastproppos.y;
            target.z = lastproppos.z;
        }
        if (p->cameraRoom) p->previousRoom = p->cameraRoom;
        p->cameraRoom = moveFindRoom(&p->camera, 1.0f, p->radius);
        matrixLookAt(p->view, &p->camera, &target, &up);
        break;
    case 9: {
        float cx, sx, cy, sy;
        prop = p->prop;
        if (!prop) break;
        viewprop_dist = 0.5f;
        viewprop_dirx += ROTATION;
        viewprop_diry = 30.0f;
        viewprop_height = p->height * 0.5;
        while (viewprop_dirx > 360.0f) viewprop_dirx -= 360.0;
        while (viewprop_dirx < 360.0f) viewprop_dirx += 360.0;
        cx = cosf(viewprop_dirx * PI / 180.0f);
        sx = sinf(viewprop_dirx * PI / 180.0f);
        cy = cosf(viewprop_diry * PI / 180.0f);
        sy = sinf(viewprop_diry * PI / 180.0f);
        dir.x = cy * sx;
        dir.y = sy;
        dir.z = cy * cx;
        target.x = prop->pos.x;
        target.y = prop->pos.y + viewprop_height;
        target.z = prop->pos.z;
        p->camera.x = target.x + viewprop_dist * dir.x;
        p->camera.y = target.y + viewprop_dist * dir.y;
        p->camera.z = target.z + viewprop_dist * dir.z;
        if (p->cameraRoom) p->previousRoom = p->cameraRoom;
        p->cameraRoom = moveFindRoom(&p->camera, 1.0f, p->radius);
        matrixLookAt(p->view, &p->camera, &target, &up);
        break;
    }
    case 6: {
        CamProp *prop;
        prop = p->target;
        if (!prop) break;
        p->camera.x = prop->pos.x - p->dir.x * 2.5f;
        p->camera.y = prop->pos.y - p->dir.y * 2.5f;
        p->camera.z = prop->pos.z - p->dir.z * 2.5f;
        if (p->cameraRoom) p->previousRoom = p->cameraRoom;
        if (prop->type == 8) {
            p->camera.y += p->height * 0.7;
            target.x = prop->pos.x;
            target.y = prop->pos.y + p->height * 0.5;
            target.z = ((volatile CamPlayer *)p)->target->pos.z;
            p->cameraRoom = moveFindRoom(&p->camera, 1.0f, p->radius);
        matrixLookAt(p->view, &p->camera, &target, &up);
            sceVu0InversMatrix(currentplayer->inverse, currentplayer->view);
        } else {
            p->cameraRoom = moveFindRoom(&p->camera, 1.0f, p->radius);
            matrixLookAt(p->view, &p->camera, &p->target->pos, &up);
        }
        break;
    }
    case 1:
        cammode = 2;
        viewprop_height = viewprop_dist = 1.5f;
        /* Fall through to the chase camera. */
    case 2: {
        CamVec hit, normal;
        int room;
        unsigned int flags;
        dir.x = -(viewprop_dist * p->dir.x);
        dir.y = -(viewprop_dist * p->dir.y);
        dir.z = -(viewprop_dist * p->dir.z);
        p->camera.x = p->eye.x + dir.x;
        p->camera.y = p->eye.y + dir.y;
        p->camera.z = p->eye.z + dir.z;
        if (p->cameraRoom) p->previousRoom = p->cameraRoom;
        room = moveFindRoom(&p->camera, 1.0f, p->radius);
        flags = p->prop->flags;
        p->prop->flags &= ~32u;
        if (bgLineTest(room, &p->eye, &dir, 0, &hit, &normal, &room, 0, 1, 0)) {
            p->camera.x = hit.x;
            p->camera.y = hit.y;
            p->camera.z = hit.z;
            room = moveFindRoom(&p->camera, 1.0f, p->radius);
        }
        p->cameraRoom = room;
        p->prop->flags = flags;
        matrixLookAt(p->view, &p->camera, &p->look, &p->up);
        break;
    }
    case 8:
        p->previousRoom = p->cameraRoom;
        p->cameraRoom = p->room;
        matrixLookAt(p->view, (CamVec *)flexcam, (CamVec *)(flexcam + 3), &p->up);
        break;
    case 7:
        p->camera.x = p->eye.x;
        p->camera.y = p->eye.y;
        p->camera.z = p->eye.z;
        p->previousRoom = p->cameraRoom;
        p->cameraRoom = p->room;
        matrixLookAt(currentplayer->view, &currentplayer->eye, &currentplayer->look, &currentplayer->up);
        break;
    case 0:
    default:
        p->camera.x = p->eye.x;
        p->camera.y = p->eye.y;
        p->camera.z = p->eye.z;
        p->previousRoom = p->cameraRoom;
        p->cameraRoom = p->room;
        matrixLookAt(currentplayer->view, &currentplayer->eye, &currentplayer->look, &currentplayer->up);
        break;
    case 3:
        break;
    }
    sceVu0MulMatrix(currentplayer->combined, currentplayer->projection, currentplayer->view);
    sceVu0InversMatrix(currentplayer->inverse, currentplayer->view);
}

#ifdef VERSION_US_1_1
/* us-1.1 keeps this unreferenced debug text at the end of the unit's constants. */
const char camHeroText[] __attribute__((section(".rodata"))) = "Hero (Health - 10)";
#endif
