/* TimeSplitters (USA) v2.00, cam/cam.c. */
extern int cammode;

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
	"\t.globl near.105\n"
	"near.105:\n"
	"\t.word 0x3e19999a\n"
	"\t.globl far.106\n"
	"far.106:\n"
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
	"\t.globl lastcampos.107\n"
	"lastcampos.107:\n"
	"\t.space 16\n"
	"\t.globl lastproppos.108\n"
	"lastproppos.108:\n"
	"\t.space 16\n"
	"\t.popsection\n"
);

/**
 * Restarts the camera module by returning to mode 0.
 */
void camRestart(void) {
	cammode = 0;
}

/**
 * Resets the camera module, the same as a restart.
 */
void camReset(void) {
	camRestart();
}

/**
 * Ends the camera module. Does nothing.
 */
void camEnd(void) {
}

/**
 * Sets the camera mode.
 *
 * @param mode New camera mode.
 */
void camSetMode(int mode) {
	cammode = mode;
}

/**
 * Gets the camera mode.
 *
 * @return The current camera mode.
 */
int camGetMode(void) {
	return cammode;
}


typedef struct {
    float x, y, z;
} CamVec;
typedef struct {
    int pad[2], type, reserved;
    unsigned int flags;
    char pad14[28];
    CamVec pos;
} CamProp;
typedef struct {
    int index;
    char pad04[112];
    float height;
    char pad78[12];
    float radius;
    char pad88[16];
    CamVec eye, up, look, dir;
    char padc8[52];
    float tanY, tanX, fov;
    char pad108[120];
    CamProp *prop;
    char pad184[408];
    int room;
    char pad320[84];
    CamVec camera;
    int cameraRoom, previousRoom;
    CamProp *target;
    char pad38c[852];
    float *projection, *view, *combined, *inverse;
} CamPlayer;
extern struct {
    int pad[3], width;
    int reserved[4], height;
    int rest[15];
} window;
extern CamPlayer *currentplayer;
extern int mnum, viewprop_mode;
extern float viewprop_dirx, viewprop_diry, viewprop_dist, viewprop_side, viewprop_height;
extern float camNear __asm__("near.105");
extern float camFar __asm__("far.106");
extern CamVec lastcampos __asm__("lastcampos.107");
extern CamVec lastproppos __asm__("lastproppos.108");
extern const CamVec camUp;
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
 * Updates the camera of the current player each frame. Builds the look target from the player
 * position and view angles and uses the world up vector.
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
                      currentplayer->fov * PI / 180.0f, camNear, camFar);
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
__asm__(".pushsection .rodata\n"
        ".asciz \"Hero (Health - 10)\"\n"
        ".p2align 3\n"
        ".popsection");
#endif
