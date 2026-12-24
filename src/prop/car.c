#include "../../include/car_layout.h"
#include "../../include/ob_layout.h"
#include "../../include/chr_layout.h"
#include "../../include/player_layout.h"
#include "../../include/challenge_layout.h"
#include "../../include/car.h"
/* TimeSplitters (USA) v2.00, prop/car.c. */
#include "../../include/game.h"
#include "../../include/lv.h"
#include "../../include/timer.h"
#include "../../include/trig.h"
void *propNew(int, float x, float y, float z, float yaw);
void updateData(CarObject *p);
void obInstSetAnim(void *obinst, int anim, float speed);
int closestpad(float *pos, float unused);
int soundStartLoopRange(int snd, float *pos, float dist);
void taxiDamage(CarObject *p, int source, int hit, int effect, int flags,
        const float direction[3], float damage);
void copterDamage(CarObject *p, int source, int hit, int effect, int flags,
        const float direction[3], float damage);


float sqrtf(float x);
float sinf(float x);
float cosf(float x);

/**
 * Advances a vehicle along its absolute path.
 * @behavior Consumes dist node by node, moving p->pos, the yaw and the current node. A stop
 *   node discards the remaining distance.
 * @param p Vehicle prop to move.
 * @param dist Distance in world units; nothing happens when it is not positive.
 * @hazard A node type above 3 loops forever while distance remains.
 */
void pathPosUpdateAbs(CarObject *p, float dist) {
    CarData *data = (CarData *)p->door;

    while (dist > 0.0f) {
        float quarterTurn = 90.0f;
        CarNode *node = data->node;

        switch (node->type) {
        case 0: {
            float delta[3];
            float length;

            delta[0] = node->pos[0] - p->pos[0];
            delta[1] = node->pos[1] - p->pos[1];
            delta[2] = node->pos[2] - p->pos[2];
            length = sqrtf(delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2]);
            if (length < dist) {
                CarNode *next = data->node;

                dist -= length;
                data->node = next + 1;
                p->pos[0] = next->pos[0];
                p->pos[1] = next->pos[1];
                p->pos[2] = next->pos[2];
            } else {
                p->pos[0] += delta[0] * dist / length;
                p->pos[1] += delta[1] * dist / length;
                p->pos[2] += delta[2] * dist / length;
                dist = 0.0f;
            }
            break;
        }
        case 1: {
            float turn = node->angle - data->rotation[1];
            float arc;
            float s, c, cx, cz;
            CarNode *cur;

            if (turn < 0.0f) {
                turn += 360.0f;
            }
            arc = node->radius * 6.2831855f * (turn / 360.0f);
            if (arc < dist) {
                dist -= arc;
                data->node = node + 1;
                p->pos[0] = node->pos[0];
                p->pos[1] = node->pos[1];
                p->pos[2] = node->pos[2];
                break;
            }
            s = sinf(node->angle * 3.1415927f / 180.0f);
            c = cosf(data->node->angle * 3.1415927f / 180.0f);
            cur = data->node;
            cx = cur->pos[0] + cur->radius * c;
            cz = cur->pos[2] + cur->radius * -s;
            data->rotation[1] += dist * turn / arc;
            if (data->rotation[1] >= 360.0f) {
                data->rotation[1] -= 360.0f;
            }
            dist = 0.0f;
            p->pos[0] = cx + cur->radius * sinf((data->rotation[1] - quarterTurn) * 3.1415927f / 180.0f);
            cur = data->node;
            p->pos[2] = cz + cur->radius * cosf((data->rotation[1] - quarterTurn) * 3.1415927f / 180.0f);
            break;
        }
        case 2: {
            float turn = data->rotation[1] - node->angle;
            float arc;
            float s, c, cx, cz;
            CarNode *cur;

            if (turn < 0.0f) {
                turn += 360.0f;
            }
            arc = node->radius * 6.2831855f * (turn / 360.0f);
            if (arc < dist) {
                dist -= arc;
                data->node = node + 1;
                p->pos[0] = node->pos[0];
                p->pos[1] = node->pos[1];
                p->pos[2] = node->pos[2];
                break;
            }
            s = sinf(node->angle * 3.1415927f / 180.0f);
            c = cosf(data->node->angle * 3.1415927f / 180.0f);
            cur = data->node;
            cx = cur->pos[0] + cur->radius * -c;
            cz = cur->pos[2] + cur->radius * s;
            data->rotation[1] -= dist * turn / arc;
            if (data->rotation[1] < 0.0f) {
                data->rotation[1] += 360.0f;
            }
            dist = 0.0f;
            p->pos[0] = cx + cur->radius * sinf((data->rotation[1] + quarterTurn) * 3.1415927f / 180.0f);
            cur = data->node;
            p->pos[2] = cz + cur->radius * cosf((data->rotation[1] + quarterTurn) * 3.1415927f / 180.0f);
            break;
        }
        case 3:
            dist = 0.0f;
            break;
        }
    }
}


/**
 * Advances a vehicle along its relative path.
 * @behavior Consumes dist on the current node and blends speed and body angles towards that
 *   node's targets by the fraction covered. A finished node is passed to updateData.
 * @param p Vehicle prop to move.
 * @param dist Distance in world units; nothing happens when it is not positive.
 * @bug The decreasing-heading arc wraps the body yaw instead of the path heading it just
 *   lowered.
 */
void pathPosUpdateRel(CarObject *p, float dist) {
    CarData *data = (CarData *)p->door;

    while (dist > 0.0f) {
        float frac = 0.0f;
        int advance = 0;
        CarNode *node = data->node;

        switch (node->type) {
        case 0: {
            float delta[3];
            float rel[3];
            float target[3];
            float step[3];
            float length;

            target[0] = data->last[0] + node->pos[0];
            target[1] = data->last[1] + node->pos[1];
            target[2] = data->last[2] + node->pos[2];
            rel[0] = p->pos[0] - data->last[0];
            rel[1] = p->pos[1] - data->last[1];
            rel[2] = p->pos[2] - data->last[2];
            delta[0] = node->pos[0] - rel[0];
            delta[1] = node->pos[1] - rel[1];
            delta[2] = node->pos[2] - rel[2];
            length = sqrtf(delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2]);
            if (length < dist) {
                dist -= length;
                advance = 1;
                p->pos[0] = target[0];
                p->pos[1] = target[1];
                p->pos[2] = target[2];
                frac = 1.0f;
            } else {
                float scale = dist / length;

                step[0] = delta[0] * scale;
                step[1] = delta[1] * scale;
                step[2] = delta[2] * scale;
                frac = sqrtf(step[0] * step[0] + step[1] * step[1] + step[2] * step[2]) / length;
                p->pos[0] += step[0];
                p->pos[1] += step[1];
                p->pos[2] += step[2];
                dist = 0.0f;
            }
            break;
        }
        case 3:
            dist = 0.0f;
            break;
        case 2: {
            float angle = node->angle;
            float turn = data->heading - angle;
            float radius = node->radius;
            float arc;
            float pi;

            if (turn < 0.0f) {
                turn += 360.0f;
            }
            arc = radius * 6.2831855f * (turn / 360.0f);
            if (arc < dist) {
                data->heading = node->angle;
                dist -= arc;
                frac = 1.0f;
                advance = 1;
            } else {
                frac = dist / arc;
                data->heading -= turn * dist / arc;
                if (data->rotation[1] < 0.0f) {
                    data->rotation[1] += 360.0f;
                }
                dist = 0.0f;
            }
            pi = 3.1415927f;
            p->pos[0] = data->target[0] + radius * sinf((data->heading + 90.0f) * pi / 180.0f);
            p->pos[2] = data->target[2] + radius * cosf((data->heading + 90.0f) * pi / 180.0f);
            break;
        }
        case 1: {
            float turn = node->angle - data->heading;
            float radius = node->radius;
            float arc;
            float pi;

            if (turn < 0.0f) {
                turn += 360.0f;
            }
            arc = radius * 6.2831855f * (turn / 360.0f);
            if (arc < dist) {
                data->heading = node->angle;
                dist -= arc;
                frac = 1.0f;
                advance = 1;
            } else {
                frac = dist / arc;
                data->heading += turn * dist / arc;
                if (data->heading > 360.0f) {
                    data->heading -= 360.0f;
                }
                dist = 0.0f;
            }
            pi = 3.1415927f;
            p->pos[0] = data->target[0] + radius * sinf((data->heading - 90.0f) * pi / 180.0f);
            p->pos[2] = data->target[2] + radius * cosf((data->heading - 90.0f) * pi / 180.0f);
            break;
        }
        case 4:
            if (data->waitDistance < dist) {
                dist -= data->waitDistance;
                data->waitDistance = 0.0f;
                advance = 1;
            } else {
                data->waitDistance -= dist;
                dist = 0.0f;
            }
            break;
        }
        node = data->node;
        if (node->type != 3) {
            float a, b;

            data->speed += frac * (node->speed - data->speed);
            a = data->rotation[2];
            if (a >= 180.0f) {
                a -= 360.0f;
            }
            b = node->bodyAngles[0];
            if (b >= 180.0f) {
                b -= 360.0f;
            }
            data->rotation[2] = a + frac * (b - a);
            if (data->rotation[2] < 0.0f) {
                data->rotation[2] += 360.0f;
            }
            a = data->rotation[0];
            if (a >= 180.0f) {
                a -= 360.0f;
            }
            b = node->bodyAngles[1];
            if (b >= 180.0f) {
                b -= 360.0f;
            }
            data->rotation[0] = a + frac * (b - a);
            if (data->rotation[0] < 0.0f) {
                data->rotation[0] += 360.0f;
            }
            a = data->yawOffset;
            if (a >= 180.0f) {
                a -= 360.0f;
            }
            b = node->yawOffset;
            if (b >= 180.0f) {
                b -= 360.0f;
            }
            data->yawOffset = a + frac * (b - a);
            if (data->yawOffset < 0.0f) {
                data->yawOffset += 360.0f;
            }
            data->rotation[1] = data->yawOffset + data->heading;
            if (data->rotation[1] >= 360.0f) {
                data->rotation[1] -= 360.0f;
            }
            if (p->id == 311) {
                data->height = g_SinTable[(int)((float)data->frames * 0.05f * 325.94931f + 0.5f) & 2047]
                        * (30.0f - data->speed) / 30.0f * 0.08f;
            }
        }
        if (advance == 1) {
            data->node = node + 1;
            updateData(p);
        }
    }
}

int soundStart(int sound, float *pos);

/**
 * Enters the current path node of a vehicle.
 * @behavior Saves the position as the leg origin, runs control nodes (restart, jump, set pose,
 *   event) until a leg or wait is reached, and stores the arc centre for an arc node.
 * @param p Vehicle prop whose path data is updated.
 * @hazard Control nodes that form a cycle without a leg or wait never return.
 */
void updateData(CarObject *p) {
    register CarData *data __asm__("$17");
    register CarNode *node __asm__("$16");
    CarNode *n;
    float angle;
    float a;

    data = (CarData *)p->door;
next:
    data->last[0] = p->pos[0];
    data->last[1] = p->pos[1];
    data->last[2] = p->pos[2];
    node = data->node;
    n = node;
    switch (node->type) {
    case 8:
        if (p->id == 313) {
            soundStart(3, 0);
            node = data->node;
        }
        {
            register CarNode *t __asm__("$2") = node + 1;

            data->node = t;
        }
        data = (CarData *)p->door;
        goto next;
    case 5:
        data->node = data->first;
        goto next;
    case 7:
        data->node = data->first + (int)n->yawOffset;
        goto next;
    case 6:
        data->last[0] = n->pos[0];
        data->last[1] = n->pos[1];
        data->last[2] = n->pos[2];
        p->pos[0] = n->pos[0];
        p->pos[1] = n->pos[1];
        p->pos[2] = n->pos[2];
        data->rotation[0] = n->bodyAngles[0];
        data->heading = n->angle;
        if (data->pathMode == 0) {
            data->rotation[1] = node->angle;
        }
        data->rotation[2] = n->bodyAngles[1];
        data->node = n + 1;
        data->frames = 0;
        data->yawOffset = n->yawOffset;
        data->speed = n->speed;
        goto next;
    case 4:
        data->waitDistance = n->speed;
        return;
    case 1: {
        float angle1;

        angle1 = 360.0f - n->arcBearing + data->heading + 180.0f;
        if (angle1 >= 360.0f) {
            angle1 -= 360.0f;
        }
        a = 3.1415927f;
        a = angle1 * a;
        a /= 180.0f;
        break;
    }
    case 2: {
        float angle2;

        {
            float mirrored = 360.0f - n->arcBearing;

            angle2 = mirrored + data->heading;
        }
        if (angle2 >= 360.0f) {
            angle2 -= 360.0f;
        }
        a = 3.1415927f;
        a = angle2 * a;
        {
            float k = 180.0f;

            a /= k;
        }
        break;
    }
    default:
        return;
    }
    {
        float s = sinf(a);

        data->target[0] = p->pos[0] + node->radius * s;
        node = data->node;
    }
    data->target[1] = p->pos[1];
    data->target[2] = p->pos[2] + node->radius * cosf(a);
}

/**
 * Creates a vehicle prop and starts it on its path.
 * @behavior Creates the prop at the first node, fills its levelcars slot, picks the nearest pad
 *   and installs the taxi or helicopter damage handler.
 * @param param0 Prop number passed to propNew.
 * @param param1 Path mode: 0 for absolute nodes, else relative.
 * @param param2 Path node array; words 1 to 3 of the first node are the start position.
 * @param param3 Stored in CarData.pathDir.
 * @param param4 Address of the first trail pair of vehicle id 310.
 * @param param5 Address of the second trail pair of vehicle id 310.
 * @param param6 Stored in CarData.lastTick.
 * @return The new vehicle prop.
 * @hazard The propNew result is not checked for null.
 */
CarObject *carPropNew(int param0, int param1, float *param2, int param3, int param4, int param5, int param6) {
    float pos[3];
    CarObject *p = (CarObject *)propNew(param0, param2[1], param2[2], param2[3], 0.0f);
    CarData *data = (CarData *)p->door;
    CarData *tick = (CarData *)p->door;

    data->pathMode = param1;
    data->first = (CarNode *)param2;
    data->node = (CarNode *)param2;
    data->pathDir = param3;
    data->trail = (CarPair *)param4;
    data->previousTrail = (CarPair *)param5;
    data->lastTick = param6;
    data->height = 0.0f;
    data->f58 = 0.0f;
    data->f5c = 0.0f;
    data->turn = 0.0f;
    updateData(p);
    obInstSetAnim(p->ob, 1, 0.0f);
    pos[0] = p->boundsCenter[0];
    pos[1] = p->pos[1];
    pos[2] = p->boundsCenter[2];
    tick->curpad = closestpad(pos, 0.0f);
    tick->rotor = 0.0f;
    if (p->id == 311) {
        p->handlers[3].damage = (void (*)(void))taxiDamage;
        p->flags10 |= 0x10;
    }
    if (p->id == 312) {
        p->handlers[3].damage = (void (*)(void))copterDamage;
        p->flags10 |= 0x40000010;
        if (lvnumplayers < 3) {
            p->room = 212;
        } else {
            p->room = 0;
        }
        p->ob->flags = 0;
        tick->sound = soundStartLoopRange(26, p->pos, 180.0f);
    }
    if (p->id == 313) {
        p->flags10 |= 0x40000000;
        p->room = 212;
        p->ob->flags = 0;
    }
    return p;
}

#define CARPARTS(m) ((ObPart *)(m) - (m)->numparts)
#define CARSIN(x) g_SinTable[(int)((x) * 325.94931f + 0.5f) & 2047]
#ifdef VERSION_EU
#define CARFRAME (1.0f / 50.0f)
#else
#define CARFRAME (1.0f / 60.0f)
#endif

void pathPosUpdateAbs(CarObject *p, float dist);
void pathPosUpdateRel(CarObject *p, float dist);
void matrixRotZXY(float matrix[4][4], float x, float y, float z);
void matrixTrans(float m[4][4], float x, float y, float z);
void matrixRotX(float matrix[4][4], float angle);
void matrixRotY(float matrix[4][4], float angle);
void sceVu0UnitMatrix(float m[4][4]);
void sceVu0CopyMatrix(float dst[4][4], float src[4][4]);
void sceVu0MulMatrix(float dst[4][4], float a[4][4], float b[4][4]);
/* sceVu0MulMatrix declared with a result, so the yaw barrier can depend on the call. */
int carMulMatrix(float dst[4][4], float a[4][4], float b[4][4]) __asm__("sceVu0MulMatrix");
void soundSetLoopPos(int handle, float *pos);
int findpadslinked2pad(int pad, int *out, int max);
int closestpadinlist(float *pos, int n, int *pads);
float atan2f(float y, float x);


/* Body matrix from the three body angles, with the hit turn added to the last one. */
#define CAR_BODY_ROTATION(mtx) \
    { \
        float pi = 3.1415927f; \
        matrixRotZXY(mtx, data->rotation[0] * pi / 180.0f, data->rotation[1] * pi / 180.0f, \
                (data->rotation[2] + data->turn) * pi / 180.0f); \
    }

/**
 * Runs one frame of a vehicle.
 * @behavior Advances the path, decays the hit turn, poses the model matrices by vehicle id and
 *   updates the nearest pad.
 * @param p Vehicle prop to update.
 * @hazard The id 310 trailer divides by point distances without testing for zero.
 */
void carPropTick(CarObject *p) {
    CarData *data = (CarData *)p->door;
    float speed = data->speed;
    float m[4][4];
    int pads[20];
    float d[3];
    int n;

    data->frames += updateframesi;
    if (speed == 0.0f) {
        speed = 1.0f;
    }
    p->pos[1] -= data->height;
    speed *= updateframesf;
#ifdef VERSION_US_1_1
    if (data->pathMode == 0) {
        pathPosUpdateAbs(p, speed * 0.015f);
    } else {
        pathPosUpdateRel(p, speed * 0.015f);
    }
#else
    if (data->pathMode == 0) {
        pathPosUpdateAbs(p, speed * 0.9 * CARFRAME);
    } else {
        pathPosUpdateRel(p, speed * 0.9f * CARFRAME);
    }
#endif
    p->pos[1] += data->height;
    data->turn *= 0.97f;
    switch (p->id) {
    case 311:
        CAR_BODY_ROTATION(p->ob->mtx[0]);
        break;
    case 313: {
        float tmp[4][4];
        float frame = gameframe;
        int a, b, c, i;

        a = 0;
        if (CARSIN(frame * 0.05f) > 0.5f) {
            a = 2;
        }
        b = 0;
        if (CARSIN(frame * 0.1f) > 0.5f) {
            b = 4;
        }
        c = 0;
        if (CARSIN(frame * 0.2f) > 0.5f) {
            c = 8;
        }
        p->ob->flags = a + b + c;
        for (i = 0; i < p->ob->model->mtxCount; i++) {
            sceVu0UnitMatrix(p->ob->mtx[i]);
            CAR_BODY_ROTATION(m);
            sceVu0CopyMatrix(tmp, p->ob->mtx[i]);
            sceVu0MulMatrix(p->ob->mtx[i], m, tmp);
        }
        break;
    }
    case 312: {
        float tmp[4][4];
        float frame = gameframe;
        int a, b, c, i;

        data->rotor += updateframesf * 31.0f;
        a = 0;
        if (CARSIN(frame * 0.05f) > 0.5f) {
            a = 2;
        }
        b = 0;
        if (CARSIN(frame * 0.1f) > 0.5f) {
            b = 4;
        }
        c = 0;
        if (CARSIN(frame * 0.2f) > 0.5f) {
            c = 8;
        }
        p->ob->flags = a + b + c;
        for (i = 0; i < p->ob->model->mtxCount; i++) {
            if (i == 6) {
                float *v6 = (float *)CARPARTS(p->ob->model)->points;
                matrixTrans(p->ob->mtx[i], v6[0], v6[1], v6[2]);
                matrixRotZXY(m, 0.0f, data->rotor * 3.1415927f / 180.0f, 0.0f);
                sceVu0MulMatrix(p->ob->mtx[i], p->ob->mtx[i], m);
                matrixTrans(m, -v6[0], -v6[1], -v6[2]);
                sceVu0MulMatrix(p->ob->mtx[i], p->ob->mtx[i], m);
            } else if (i == 7) {
                float *v7 = (float *)CARPARTS(p->ob->model)->points + 3;
                matrixTrans(p->ob->mtx[i], v7[0], v7[1], v7[2]);
                matrixRotZXY(m, data->rotor * 3.1415927f / 180.0f, 0.0f, 0.0f);
                sceVu0MulMatrix(p->ob->mtx[i], p->ob->mtx[i], m);
                matrixTrans(m, -v7[0], -v7[1], -v7[2]);
                sceVu0MulMatrix(p->ob->mtx[i], p->ob->mtx[i], m);
            } else {
                sceVu0UnitMatrix(p->ob->mtx[i]);
            }
            CAR_BODY_ROTATION(m);
            sceVu0CopyMatrix(tmp, p->ob->mtx[i]);
            sceVu0MulMatrix(p->ob->mtx[i], m, tmp);
        }
        soundSetLoopPos(data->sound, p->pos);
        break;
    }
    case 310: {
        CarPair *a = data->trail;
        CarPair *b = data->previousTrail;
        ObPart *parts;
        float *r1, *r6, *v;
        float *endpoint1 = a->p1;
        float *b1 = b->p1;
        float len;
        register float ang1 __asm__("$f21");
        float ang2;
        float spin;
        register float yaw __asm__("$f20");
        int dep;
        static float wheelSpin1 = 0.0f;
        static float wheelSpin2 = 0.0f;
        static float wheelSpin3 = 0.0f;
        static float wheelSpin4 = 0.0f;
        static float wheelSpin5 = 0.0f;
        static float wheelSpin6 = 0.0f;

        b->p0[0] = a->p0[0];
        b->p0[1] = a->p0[1];
        b->p0[2] = a->p0[2];
        b1[0] = endpoint1[0];
        b1[1] = endpoint1[1];
        b1[2] = endpoint1[2];
        parts = CARPARTS(p->ob->model);
        r1 = (float *)parts[1].points;
        r6 = (float *)parts[6].points;
        d[0] = p->pos[0] - a->p0[0];
        d[1] = p->pos[1] - a->p0[1];
        d[2] = p->pos[2] - a->p0[2];
        len = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
        a->p0[0] += (len + r1[2]) / len * d[0];
        a->p0[1] += (len + r1[2]) / len * d[1];
        a->p0[2] += (len + r1[2]) / len * d[2];
        p->yaw = 0.0f;
        ang1 = atan2f(d[0], d[2]);
        d[0] = a->p0[0] - endpoint1[0];
        d[1] = a->p0[1] - endpoint1[1];
        d[2] = a->p0[2] - endpoint1[2];
        len = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
        endpoint1[0] += (len + (r6[2] - r1[2])) / len * d[0];
        endpoint1[1] += (len + (r6[2] - r1[2])) / len * d[1];
        endpoint1[2] += (len + (r6[2] - r1[2])) / len * d[2];
        ang2 = atan2f(d[0], d[2]);
        matrixTrans(p->ob->mtx[0], 0.0f, 0.0f, 0.0f);
        matrixRotY(p->ob->mtx[1], ang1);
        ang1 = ang1 * 180.0f / 3.1415927f;
        spin = speed * 0.022f;

        wheelSpin1 += spin;
        yaw = data->rotation[1] - ang1;
        v = (float *)parts[2].points;
        sceVu0CopyMatrix(p->ob->mtx[2], p->ob->mtx[1]);
        matrixTrans(m, v[0], v[1], v[2]);
        dep = carMulMatrix(p->ob->mtx[2], p->ob->mtx[2], m);
        __asm__("" : "+f"(yaw) : "r"(dep));
        yaw *= 3.1415927f;
        matrixRotY(m, yaw / 180.0f);
        sceVu0MulMatrix(p->ob->mtx[2], p->ob->mtx[2], m);
        matrixRotX(m, wheelSpin1);
        sceVu0MulMatrix(p->ob->mtx[2], p->ob->mtx[2], m);
        matrixTrans(m, -v[0], -v[1], -v[2]);
        sceVu0MulMatrix(p->ob->mtx[2], p->ob->mtx[2], m);

        wheelSpin2 += spin;
        yaw = data->rotation[1] - ang1;
        v = (float *)parts[3].points;
        sceVu0CopyMatrix(p->ob->mtx[3], p->ob->mtx[1]);
        matrixTrans(m, v[0], v[1], v[2]);
        dep = carMulMatrix(p->ob->mtx[3], p->ob->mtx[3], m);
        __asm__("" : "+f"(yaw) : "r"(dep));
        yaw *= 3.1415927f;
        matrixRotY(m, yaw / 180.0f);
        sceVu0MulMatrix(p->ob->mtx[3], p->ob->mtx[3], m);
        matrixRotX(m, wheelSpin2);
        sceVu0MulMatrix(p->ob->mtx[3], p->ob->mtx[3], m);
        matrixTrans(m, -v[0], -v[1], -v[2]);
        sceVu0MulMatrix(p->ob->mtx[3], p->ob->mtx[3], m);

        wheelSpin3 += spin;
        v = (float *)parts[4].points;
        sceVu0CopyMatrix(p->ob->mtx[4], p->ob->mtx[1]);
        matrixTrans(m, v[0], v[1], v[2]);
        sceVu0MulMatrix(p->ob->mtx[4], p->ob->mtx[4], m);
        matrixRotX(m, wheelSpin3);
        sceVu0MulMatrix(p->ob->mtx[4], p->ob->mtx[4], m);
        matrixTrans(m, -v[0], -v[1], -v[2]);
        sceVu0MulMatrix(p->ob->mtx[4], p->ob->mtx[4], m);

        wheelSpin4 += spin;
        v = (float *)parts[5].points;
        sceVu0CopyMatrix(p->ob->mtx[5], p->ob->mtx[1]);
        matrixTrans(m, v[0], v[1], v[2]);
        sceVu0MulMatrix(p->ob->mtx[5], p->ob->mtx[5], m);
        matrixRotX(m, wheelSpin4);
        sceVu0MulMatrix(p->ob->mtx[5], p->ob->mtx[5], m);
        matrixTrans(m, -v[0], -v[1], -v[2]);
        sceVu0MulMatrix(p->ob->mtx[5], p->ob->mtx[5], m);

        matrixTrans(p->ob->mtx[6], a->p0[0] - p->pos[0], a->p0[1] - p->pos[1],
                a->p0[2] - p->pos[2]);
        matrixRotY(m, ang2);
        sceVu0MulMatrix(p->ob->mtx[6], p->ob->mtx[6], m);
        matrixTrans(m, 0.0f, 0.0f, 2.17f);
        sceVu0MulMatrix(p->ob->mtx[6], p->ob->mtx[6], m);

        wheelSpin5 += spin;
        v = (float *)parts[7].points;
        sceVu0CopyMatrix(p->ob->mtx[7], p->ob->mtx[6]);
        matrixTrans(m, v[0], v[1], v[2]);
        sceVu0MulMatrix(p->ob->mtx[7], p->ob->mtx[7], m);
        matrixRotX(m, wheelSpin5);
        sceVu0MulMatrix(p->ob->mtx[7], p->ob->mtx[7], m);
        matrixTrans(m, -v[0], -v[1], -v[2]);
        sceVu0MulMatrix(p->ob->mtx[7], p->ob->mtx[7], m);

        wheelSpin6 += spin;
        v = (float *)parts[8].points;
        sceVu0CopyMatrix(p->ob->mtx[8], p->ob->mtx[6]);
        matrixTrans(m, v[0], v[1], v[2]);
        sceVu0MulMatrix(p->ob->mtx[8], p->ob->mtx[8], m);
        matrixRotX(m, wheelSpin6);
        sceVu0MulMatrix(p->ob->mtx[8], p->ob->mtx[8], m);
        matrixTrans(m, -v[0], -v[1], -v[2]);
        sceVu0MulMatrix(p->ob->mtx[8], p->ob->mtx[8], m);
        break;
    }
    }
    n = findpadslinked2pad(data->curpad, &pads[1], 19);
    pads[0] = data->curpad;
    data->curpad = closestpadinlist(p->pos, n + 1, pads);
}
__asm__(".include \"asm/data/prop/car.c.0/lit4.007c_0084.s\"");
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/prop/car.c.0/rodata.0040_0050.s\"");
#else
__asm__(".include \"asm/data/prop/car.c.0/rodata.0050_0060.s\"");
#endif

void matrixRotZXY(float matrix[4][4], float x, float y, float z);
void matrixVecMulAligned(float matrix[4][4], VehicleVector *vector);
unsigned long long fptodp(float value);
float dptofp(unsigned long long value);
unsigned long long vehicleSqrtDouble(unsigned long long value) __asm__("sqrt");
float acosf(float value);

/**
 * Turns a vehicle away from a hit.
 * @behavior Compares the hit direction with the body forward vector and adds damage times a
 *   factor between -1 and 1 times turnScale to the hit turn.
 * @param p Vehicle prop that was hit.
 * @param direction Direction of the hit.
 * @param damage Amount of damage dealt.
 * @param piConstant Pi value of the calling handler.
 * @param turnScale Turn added per unit of damage.
 * @hazard A zero direction divides by zero.
 */
static __inline__ void vehicleDamage(CarObject *p, const float direction[3],
        float damage, const float *piConstant, float turnScale) {
    float matrix[4][4];
    VehicleVector unit;
    VehicleVector forward = vehicleForward;
    VehicleVector *forwardVector = &forward;
    float pi = *piConstant;
    float halfTurn = 180.0f;
    float turn = 0.0f;
    float length, angle, forwardX, dotX, dotY, dotZ;
    float x;
    register float y __asm__("$f3");
    register float z __asm__("$f4");
    float forwardY;
    float forwardZ;
    float rotX, rotY, rotZ;
    register CarObject *vehicle __asm__("$4") = p;
    CarData *data = (CarData *)p->door;

    __asm__("" : "+r"(forwardVector));
    rotX = data->rotation[0] * pi / halfTurn;
    rotY = data->rotation[1] * pi / halfTurn;
    rotZ = data->rotation[2] * pi / halfTurn;
    __asm__("" : "+f"(turn) : "f"(rotX), "f"(rotY), "f"(rotZ), "r"(vehicle));
    matrixRotZXY(matrix, rotX, rotY, rotZ);
    matrixVecMulAligned(matrix, forwardVector);
    fptodp(direction[0] * direction[0] + direction[1] * direction[1] + direction[2] * direction[2]);
    length = dptofp(vehicleSqrtDouble(fptodp(
        direction[0] * direction[0] + direction[1] * direction[1] + direction[2] * direction[2])));
    x = direction[0] / length;
    y = direction[1];
    __asm__("" : : "f"(x) : "memory");
    z = direction[2];
    __asm__("" : "+f"(y) : "f"(z));
    y /= length;
    __asm__("" : : "f"(y) : "memory");
    forwardX = forward.x;
    __asm__("" : "+f"(z) : "f"(forwardX) : "memory");
    z /= length;
    forwardZ = forward.z;
    forwardY = forward.y;
    __asm__("" : "+f"(forwardZ), "+f"(forwardY), "+f"(forwardX));
    dotX = forwardX * x;
    __asm__("" : "+f"(x) : "f"(dotX));
    unit.x = x;
    __asm__("" : "+f"(y) : "m"(unit.x));
    dotY = forwardY * y;
    __asm__("" : "+f"(y) : "f"(dotY));
    unit.y = y;
    __asm__("" : "+f"(z) : "m"(unit.y));
    dotZ = forwardZ * z;
    unit.z = z;
    __asm__("" : : "m"(unit));
    angle = acosf(dotX + dotY + dotZ) * halfTurn / pi;
    if (angle < turn) {
        angle += 360.0f;
    }
    if (angle < 90.0f) {
        turn = -((90.0f - angle) / 90.0f);
    }
    if (angle >= 90.0f && angle < halfTurn) {
        turn = (angle - 90.0f) / 90.0f;
    }
    if (angle >= 180.0f && angle < 270.0f) {
        turn = (90.0f - (angle - 180.0f)) / 90.0f;
    }
    if (angle >= 270.0f) {
        turn = -((angle - 270.0f) / 90.0f);
    }
    data->turn += damage * turn * turnScale;
}

/**
 * Handles damage to a taxi.
 * @behavior Calls vehicleDamage with a turn scale of 13.
 * @param p Taxi prop that was hit.
 * @param source Ignored.
 * @param hit Ignored.
 * @param effect Ignored.
 * @param flags Ignored.
 * @param direction Direction of the hit.
 * @param damage Amount of damage dealt.
 */
void taxiDamage(CarObject *p, int source, int hit, int effect, int flags,
        const float direction[3], float damage) {
    vehicleDamage(p, direction, damage, &taxiDamagePi, 13.0f);
}

/**
 * Handles damage to a helicopter.
 * @behavior Calls vehicleDamage with a turn scale of 20.
 * @param p Helicopter prop that was hit.
 * @param source Ignored.
 * @param hit Ignored.
 * @param effect Ignored.
 * @param flags Ignored.
 * @param direction Direction of the hit.
 * @param damage Amount of damage dealt.
 */
void copterDamage(CarObject *p, int source, int hit, int effect, int flags,
        const float direction[3], float damage) {
    vehicleDamage(p, direction, damage, &copterDamagePi, 20.0f);
}
