/* TimeSplitters (USA) v2.00, prop/car.c. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkc;
    int unk10;
    int unk14;
    int unk18;
    u8 pad1c[0x34 - 0x1c];
    float rotation[3];
    u8 pad40[0x50 - 0x40];
    float f50;
    float f54;
    float f58;
    float f5c;
    float turn;
    int unk64;
    float f68;
    int unk6c;
} CarData;

typedef struct {
    int pad0;
    int id;
    int pad8;
    int health;
    int flags;
    int unk14[3];
    void *obinst;
    int unk24[3];
    float pos[3];
    int unk3c[73];
    CarData *cardata;
    int unk164[11];
    void (*damage_fn)(void *, ...);
    int unk194[26];
    float bb_min_x;
    float unk200;
    float bb_min_z;
} Prop;

extern int lvnumplayers;

void *propNew(int, float x, float y, float z, float yaw);
void updateData(Prop *p);
void obInstSetAnim(void *obinst, int anim, float speed);
int closestpad(float *pos, float unused);
int soundStartLoopRange(int snd, float *pos, float dist);
void taxiDamage(Prop *p, int source, int hit, int effect, int flags,
        const float direction[3], float damage);
void copterDamage(Prop *p, int source, int hit, int effect, int flags,
        const float direction[3], float damage);

__asm__(".pushsection .rodata,\"a\",@progbits\n"
#ifdef VERSION_US_1_1
        ".set vehicleForward, . + 0x40\n"
#else
        ".set vehicleForward, . + 0x50\n"
#endif
        ".popsection\n"
        ".pushsection .sdata,\"aw\",@progbits\n"
#if defined(VERSION_US_1_1)
        ".set taxiDamagePi, . - 0x2a10\n"
#elif defined(VERSION_EU)
        ".set taxiDamagePi, . - 0x41dc\n"
#else
        ".set taxiDamagePi, . - 0x2afc\n"
#endif
        ".set copterDamagePi, taxiDamagePi + 4\n"
        ".popsection");
__asm__(".include \"asm/data/prop/car.c.0/lit4.0000_0028.s\"");
__asm__(".include \"asm/data/prop/car.c.0/sdata.s\"");

typedef struct {
    int type;
    float pos[3];
    float angle;
    float radius;
    unsigned char pad18[20];
} PathNode;

float sqrtf(float x);
float sinf(float x);
float cosf(float x);
__asm__(".pushsection .sdata,\"aw\",@progbits\n"
        ".set pathAbsTwoPi, taxiDamagePi - 0x7c\n"
        ".set pathAbsPi, taxiDamagePi - 0x78\n"
        ".set pathAbsReversePi, taxiDamagePi - 0x74\n"
        ".popsection");
extern const float pathAbsTwoPi, pathAbsPi, pathAbsReversePi;

#define PATH_NODE(data) (*(PathNode **)&(data)->unkc)

/* GNU as puts a hazard nop between mtc1 and a dependent c.lt.s. Emit the words directly. */
__asm__(".macro mtc1 source, destination\n"
        ".ifnc \\source,$0\n.error \"unexpected mtc1 source\"\n.endif\n"
        ".ifc \\destination,$f0\n.word 0x44800000\n.endif\n"
        ".ifc \\destination,$f22\n.word 0x4480b000\n.endif\n"
        ".ifc \\destination,$f26\n.word 0x4480d000\n.endif\n"
        ".endm");

void pathPosUpdateAbs(Prop *p, float dist) {
    CarData *data = p->cardata;

    while (dist > 0.0f) {
        PathNode *node = PATH_NODE(data);

        switch (node->type) {
        case 0: {
            float delta[3];
            float length;

            delta[0] = node->pos[0] - p->pos[0];
            delta[1] = node->pos[1] - p->pos[1];
            delta[2] = node->pos[2] - p->pos[2];
            length = sqrtf(delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2]);
            if (length < dist) {
                PathNode *next = PATH_NODE(data);

                dist -= length;
                PATH_NODE(data) = next + 1;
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
            PathNode *cur;
            float pi, k180;

            if (turn < 0.0f) {
                turn += 360.0f;
            }
            arc = node->radius * pathAbsTwoPi * (turn / 360.0f);
            if (arc < dist) {
                dist -= arc;
                PATH_NODE(data) = node + 1;
                p->pos[0] = node->pos[0];
                p->pos[1] = node->pos[1];
                p->pos[2] = node->pos[2];
                break;
            }
            __asm__ volatile ("lwc1 %0,%%gp_rel(pathAbsPi)($28)\n1:" : "=f"(pi));
            k180 = 180.0f; __asm__ ("" : "+f"(pi) : "f"(k180));
            s = sinf(node->angle * pi / k180);
            c = cosf(PATH_NODE(data)->angle * pi / k180);
            cur = PATH_NODE(data);
            cx = cur->pos[0] + cur->radius * c;
            cz = cur->pos[2] + cur->radius * -s;
            data->rotation[1] += dist * turn / arc;
            if (data->rotation[1] >= 360.0f) {
                data->rotation[1] -= 360.0f;
            }
            {
                float r = data->rotation[1];
                dist = 0.0f;
                __asm__ volatile ("1:" : "+f"(dist) : "f"(r));
                p->pos[0] = cx + cur->radius * sinf((r - 90.0f) * pi / k180);
            }
            cur = PATH_NODE(data);
            p->pos[2] = cz + cur->radius * cosf((data->rotation[1] - 90.0f) * pi / k180);
            break;
        }
        case 2: {
            float turn = data->rotation[1] - node->angle;
            float arc;
            float s, c, cx, cz;
            PathNode *cur;
            float pi, k180;

            if (turn < 0.0f) {
                turn += 360.0f;
            }
            arc = node->radius * pathAbsTwoPi * (turn / 360.0f);
            if (arc < dist) {
                dist -= arc;
                PATH_NODE(data) = node + 1;
                p->pos[0] = node->pos[0];
                p->pos[1] = node->pos[1];
                p->pos[2] = node->pos[2];
                break;
            }
            __asm__ volatile ("lwc1 %0,%%gp_rel(pathAbsReversePi)($28)\n1:" : "=f"(pi));
            k180 = 180.0f; __asm__ ("" : "+f"(pi) : "f"(k180));
            s = sinf(node->angle * pi / k180);
            c = cosf(PATH_NODE(data)->angle * pi / k180);
            cur = PATH_NODE(data);
            cx = cur->pos[0] + cur->radius * -c;
            cz = cur->pos[2] + cur->radius * s;
            data->rotation[1] -= dist * turn / arc;
            if (data->rotation[1] < 0.0f) {
                data->rotation[1] += 360.0f;
            }
            dist = 0.0f;
            p->pos[0] = cx + cur->radius * sinf((data->rotation[1] + 90.0f) * pi / k180);
            cur = PATH_NODE(data);
            p->pos[2] = cz + cur->radius * cosf((data->rotation[1] + 90.0f) * pi / k180);
            break;
        }
        case 3:
            dist = 0.0f;
            break;
        }
    }
}
__asm__(".purgem mtc1");
typedef struct {
    int type;
    float pos[3];
    float angle;
    float radius;
    unsigned char pad18[4];
    float pitch;
    float yaw;
    float roll;
    float turn;
} PathRelNode;

float sqrtf(float x);
float sinf(float x);
float cosf(float x);
extern float g_SinTable[2048];
__asm__(".pushsection .sdata,\"aw\",@progbits\n"
        ".set pathRelReverseTwoPi, taxiDamagePi - 0x70\n"
        ".set pathRelReversePi, taxiDamagePi - 0x6c\n"
        ".set pathRelTwoPi, taxiDamagePi - 0x68\n"
        ".set pathRelPi, taxiDamagePi - 0x64\n"
        ".set pathRelWobbleRate, taxiDamagePi - 0x60\n"
        ".set pathRelWobblePhase, taxiDamagePi - 0x5c\n"
        ".set pathRelWobbleScale, taxiDamagePi - 0x58\n"
        ".popsection");
extern const float pathRelReverseTwoPi, pathRelReversePi, pathRelTwoPi, pathRelPi;
extern const float pathRelWobbleRate, pathRelWobblePhase, pathRelWobbleScale;

#define REL_NODE(data) (*(PathRelNode **)&(data)->unkc)
#define CAR_F(data, i) (((float *)(data))[i])

__asm__(".macro mtc1 source, destination\n"
        ".irp r,0,1\n"
        ".ifc \\source,$\\r\n"
        ".irp f,0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31\n"
        ".ifc \\destination,$f\\f\n.word 0x44800000 | (\\r << 16) | (\\f << 11)\n.endif\n"
        ".endr\n"
        ".endif\n"
        ".endr\n"
        ".endm");
void pathPosUpdateRel(Prop *p, float dist) {
    CarData *data = p->cardata;

    while (dist > 0.0f) {
        float frac = 0.0f;
        int advance = 0;
        PathRelNode *node = REL_NODE(data);

        switch (node->type) {
        case 0: {
            float delta[3];
            float rel[3];
            float target[3];
            float step[3];
            float length;

            target[0] = CAR_F(data, 10) + node->pos[0];
            target[1] = CAR_F(data, 11) + node->pos[1];
            target[2] = CAR_F(data, 12) + node->pos[2];
            rel[0] = p->pos[0] - CAR_F(data, 10);
            rel[1] = p->pos[1] - CAR_F(data, 11);
            rel[2] = p->pos[2] - CAR_F(data, 12);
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
            float turn = CAR_F(data, 18) - angle;
            float radius = node->radius;
            float arc;
            register float pi __asm__("$f22");
            register float k180 __asm__("$f20");
            register float k90 __asm__("$f21");
            float r;

            if (turn < 0.0f) {
                turn += 360.0f;
            }
            arc = radius * pathRelReverseTwoPi * (turn / 360.0f);
            if (arc < dist) {
                CAR_F(data, 18) = node->angle;
                dist -= arc;
                frac = 1.0f;
                advance = 1;
            } else {
                frac = dist / arc;
                CAR_F(data, 18) -= turn * dist / arc;
                if (CAR_F(data, 14) < 0.0f) {
                    CAR_F(data, 14) += 360.0f;
                }
                dist = 0.0f;
            }
            r = CAR_F(data, 18); k90 = 90.0f;
            __asm__ volatile ("lwc1 %0,%%gp_rel(pathRelReversePi)($28)\n1:" : "=f"(pi) : "f"(r), "f"(k90));
            k180 = 180.0f; __asm__ ("" : "+f"(pi) : "f"(k180));
            p->pos[0] = CAR_F(data, 7) + radius * sinf((r + k90) * pi / k180);
            p->pos[2] = CAR_F(data, 9) + radius * cosf((CAR_F(data, 18) + k90) * pi / k180);
            break;
        }
        case 1: {
            float turn = node->angle - CAR_F(data, 18);
            float radius = node->radius;
            float arc;
            register float pi __asm__("$f22");
            register float k180 __asm__("$f20");
            register float k90 __asm__("$f21");
            float r;

            if (turn < 0.0f) {
                turn += 360.0f;
            }
            arc = radius * pathRelTwoPi * (turn / 360.0f);
            if (arc < dist) {
                CAR_F(data, 18) = node->angle;
                dist -= arc;
                frac = 1.0f;
                advance = 1;
            } else {
                frac = dist / arc;
                CAR_F(data, 18) += turn * dist / arc;
                if (CAR_F(data, 18) > 360.0f) {
                    CAR_F(data, 18) -= 360.0f;
                }
                dist = 0.0f;
            }
            r = CAR_F(data, 18); k90 = 90.0f;
            __asm__ volatile ("lwc1 %0,%%gp_rel(pathRelPi)($28)\n1:" : "=f"(pi) : "f"(r), "f"(k90));
            k180 = 180.0f; __asm__ ("" : "+f"(pi) : "f"(k180));
            p->pos[0] = CAR_F(data, 7) + radius * sinf((r - k90) * pi / k180);
            p->pos[2] = CAR_F(data, 9) + radius * cosf((CAR_F(data, 18) - k90) * pi / k180);
            break;
        }
        case 4:
            if (CAR_F(data, 16) < dist) {
                dist -= CAR_F(data, 16);
                CAR_F(data, 16) = 0.0f;
                advance = 1;
            } else {
                CAR_F(data, 16) -= dist;
                dist = 0.0f;
            }
            break;
        }
        node = REL_NODE(data);
        if (node->type != 3) {
            float a, b;

            CAR_F(data, 17) += frac * (node->pitch - CAR_F(data, 17));
            a = CAR_F(data, 15);
            if (a >= 180.0f) {
                a -= 360.0f;
            }
            b = node->yaw;
            if (b >= 180.0f) {
                b -= 360.0f;
            }
            CAR_F(data, 15) = a + frac * (b - a);
            if (CAR_F(data, 15) < 0.0f) {
                CAR_F(data, 15) += 360.0f;
            }
            a = CAR_F(data, 13);
            if (a >= 180.0f) {
                a -= 360.0f;
            }
            b = node->roll;
            if (b >= 180.0f) {
                b -= 360.0f;
            }
            CAR_F(data, 13) = a + frac * (b - a);
            if (CAR_F(data, 13) < 0.0f) {
                CAR_F(data, 13) += 360.0f;
            }
            a = CAR_F(data, 19);
            if (a >= 180.0f) {
                a -= 360.0f;
            }
            b = node->turn;
            if (b >= 180.0f) {
                b -= 360.0f;
            }
            CAR_F(data, 19) = a + frac * (b - a);
            if (CAR_F(data, 19) < 0.0f) {
                CAR_F(data, 19) += 360.0f;
            }
            CAR_F(data, 14) = CAR_F(data, 19) + CAR_F(data, 18);
            if (CAR_F(data, 14) >= 360.0f) {
                CAR_F(data, 14) -= 360.0f;
            }
            if (p->id == 311) {
                CAR_F(data, 20) = g_SinTable[(int)((float)((int *)data)[21] * pathRelWobbleRate * pathRelWobblePhase + 0.5f) & 2047]
                        * (30.0f - CAR_F(data, 17)) / 30.0f * pathRelWobbleScale;
            }
        }
        if (advance == 1) {
            REL_NODE(data) = node + 1;
            updateData(p);
        }
    }
}
__asm__(".purgem mtc1");
__asm__(".include \"asm/data/prop/car.c.0/rodata.0014_0020.s\"");
typedef struct {
    int type;
    float pos[3];
    float param10;
    float param14;
    float param18;
    float param1c;
    float param20;
    float param24;
    float param28;
} CarNode;

typedef struct {
    int unk0;
    CarNode *first;
    int unk8;
    CarNode *node;
    u8 pad10[0x1c - 0x10];
    float target[3];
    float last[3];
    float f34;
    float f38;
    float f3c;
    float f40;
    float f44;
    float f48;
    float f4c;
    float f50;
    int unk54;
} CarPathData;

int soundStart(int sound, float *pos);
float sinf(float x);
float cosf(float x);

/* GNU as puts a hazard nop between mfc1 and the R5900 three-operand mult. Emit the word directly. */
__asm__(".macro mfc1 t, s
"
        ".ifnc \\t\\s,$2$f1
.error \"unexpected mfc1 operands\"
.endif
"
        ".word 0x44020800
"
        ".endm");
void updateData(Prop *p) {
    register CarPathData *data __asm__("$17");
    register CarNode *node __asm__("$16");
    register CarNode *n __asm__("$5");
    float angle;
    register float a __asm__("$f20");

    data = (CarPathData *)p->cardata;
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
        data = (CarPathData *)p->cardata;
        goto next;
    case 5:
        data->node = data->first;
        goto next;
    case 7:
        data->node = data->first + (int)n->param28;
        goto next;
    case 6:
        data->last[0] = n->pos[0];
        data->last[1] = n->pos[1];
        data->last[2] = n->pos[2];
        p->pos[0] = n->pos[0];
        p->pos[1] = n->pos[1];
        p->pos[2] = n->pos[2];
        data->f34 = n->param20;
        data->f48 = n->param10;
        if (data->unk0 == 0) {
            data->f38 = node->param10;
        }
        data->f3c = n->param24;
        data->node = n + 1;
        data->unk54 = 0;
        data->f4c = n->param28;
        data->f44 = n->param1c;
        goto next;
    case 4:
        data->f40 = n->param1c;
        return;
    case 1: {
        register float angle1 __asm__("$f0");

        angle1 = 360.0f - n->param18 + data->f48 + 180.0f;
        if (angle1 >= 360.0f) {
            angle1 -= 360.0f;
        }
        a = 3.1415927f;
        a = angle1 * a;
        a /= 180.0f;
        __asm__ volatile ("1:" : "+f" (a));
        break;
    }
    case 2: {
        register float angle2 __asm__("$f1");

        {
            register float t2 __asm__("$f0") = 360.0f - n->param18;

            angle2 = t2 + data->f48;
        }
        if (angle2 >= 360.0f) {
            angle2 -= 360.0f;
        }
        a = 3.1415927f;
        a = angle2 * a;
        {
            register float k __asm__("$f0") = 180.0f;

            a /= k;
        }
        break;
    }
    default:
        return;
    }
    {
        float s = sinf(a);

        data->target[0] = p->pos[0] + node->param14 * s;
        node = data->node;
    }
    data->target[1] = p->pos[1];
    data->target[2] = p->pos[2] + node->param14 * cosf(a);
}
__asm__(".purgem mfc1");

Prop *carPropNew(int param0, int param1, float *param2, int param3, int param4, int param5, int param6) {
    float pos[3];
    Prop *p = (Prop *)propNew(param0, param2[1], param2[2], param2[3], 0.0f);
    u32 *data = (u32 *)p->cardata;
    ((volatile u32 *)data)[0] = param1;
    ((volatile u32 *)data)[3] = (u32)param2;
    data[2] = param3;
    data[4] = param4;
    data[5] = param5;
    data[6] = param6;
    ((volatile u32 *)data)[1] = (u32)param2;
    ((float *)data)[20] = 0.0f;
    ((float *)data)[22] = 0.0f;
    ((float *)data)[23] = 0.0f;
    ((float *)data)[24] = 0.0f;
    updateData(p);
    obInstSetAnim(p->obinst, 1, 0.0f);
    pos[0] = p->bb_min_x;
    pos[1] = p->pos[1];
    pos[2] = p->bb_min_z;
    data[25] = closestpad(pos, 0.0f);
    ((float *)data)[26] = 0.0f;
    if (p->id == 311) {
        p->damage_fn = (void (*)(void *, ...))taxiDamage;
        p->flags |= 0x10;
    }
    if (p->id == 312) {
        p->damage_fn = (void (*)(void *, ...))copterDamage;
        p->flags |= 0x40000010;
        if (lvnumplayers < 3) {
            p->health = 212;
        } else {
            p->health = 0;
        }
        *(u16 *)((u8 *)p->obinst + 292) = 0;
        data[27] = soundStartLoopRange(26, p->pos, 180.0f);
    }
    if (p->id == 313) {
        p->flags |= 0x40000000;
        p->health = 212;
        *(u16 *)((u8 *)p->obinst + 292) = 0;
    }
    return p;
}

typedef struct {
    float p0[3];
    float p1[3];
} CarPair;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkc;
    CarPair *a;
    CarPair *b;
    u8 pad18[0x34 - 0x18];
    float rot[3];
    u8 pad40[0x44 - 0x40];
    float speed;
    u8 pad48[0x50 - 0x48];
    float height;
    int frames;
    u8 pad58[0x60 - 0x58];
    float turn;
    int pad;
    float rotor;
    int sound;
} CarTickData;

typedef struct {
    u8 pad0[72];
    float *pos;
    u8 pad4c[80 - 76];
} CarPart;

typedef struct {
    int n;
    int count;
} CarModel;

typedef struct {
    CarModel *model;
    float (*mtx)[4][4];
    u8 pad8[292 - 8];
    u16 flags;
} CarObInst;

#define CARPARTS(m) ((CarPart *)(m) - (m)->n)
#define CARSIN(x) g_SinTable[(int)((x) * 325.94931f + 0.5f) & 2047]
#ifdef VERSION_EU
#define CARFRAME (1.0f / 50.0f)
#else
#define CARFRAME (1.0f / 60.0f)
#endif

extern int updateframesi;
extern float updateframesf;
extern int gameframe;
extern float g_SinTable[];
extern float carRot1 __asm__("rot.123");
extern float carRot2 __asm__("rot.124");
extern float carRot3 __asm__("rot.125");
extern float carRot4 __asm__("rot.126");
extern float carRot5 __asm__("rot.127");
extern float carRot6 __asm__("rot.128");
void pathPosUpdateAbs(Prop *p, float dist);
void pathPosUpdateRel(Prop *p, float dist);
void matrixRotZXY(float matrix[4][4], float x, float y, float z);
void matrixTrans(float m[4][4], float x, float y, float z);
void matrixRotX(float matrix[4][4], float angle);
void matrixRotY(float matrix[4][4], float angle);
void sceVu0UnitMatrix(float m[4][4]);
void sceVu0CopyMatrix(float dst[4][4], float src[4][4]);
void sceVu0MulMatrix(float dst[4][4], float a[4][4], float b[4][4]);
int carMulMatrix(float dst[4][4], float a[4][4], float b[4][4]) __asm__("sceVu0MulMatrix");
void soundSetLoopPos(int handle, float *pos);
int findpadslinked2pad(int pad, int *out, int max);
int closestpadinlist(float *pos, int n, int *pads);
float sqrtf(float x);
float atan2f(float y, float x);

__asm__(".macro sqrt.s destination, source\n"
        ".ifc \\destination,$f1\n.word 0x460c0044\n.endif\n"
        ".ifc \\destination,$f2\n.word 0x460c0084\n.endif\n"
        ".endm");
typedef float (*CarMtxPtr)[4];
/* Body rotation. The empty asm keeps the matrix argument (and, in CARBODYROT3, the loop
 * increment) after the three divides, as the original schedule has it. */
#define CARBODYROT(T, base, mtx, R) { \
        float pi = 3.1415927f; \
        float rx, ry, rz; \
        register T bb R; \
        rx = data->rot[0] * pi; \
        ry = data->rot[1] * pi; \
        rz = (data->rot[2] + data->turn) * pi; \
        rx /= 180.0f; \
        ry /= 180.0f; \
        rz /= 180.0f; \
        bb = base; \
        __asm__("" : "+r"(bb) : "f"(rx), "f"(ry), "f"(rz)); \
        matrixRotZXY(mtx, rx, ry, rz); \
    }
#define CARBODYROT3(mtx) { \
        float pi = 3.1415927f; \
        float rx, ry, rz; \
        CarMtxPtr bb; \
        rx = data->rot[0] * pi; \
        ry = data->rot[1] * pi; \
        rz = (data->rot[2] + data->turn) * pi; \
        rx /= 180.0f; \
        ry /= 180.0f; \
        rz /= 180.0f; \
        bb = mtx; \
        __asm__("" : "+r"(bb) : "f"(rx), "f"(ry), "f"(rz), "r"(i)); \
        matrixRotZXY(bb, rx, ry, rz); \
    }
void carPropTick(Prop *p) {
    CarTickData *data = (CarTickData *)p->cardata;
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
    if (data->unk0 == 0) {
        pathPosUpdateAbs(p, speed * 0.015f);
    } else {
        pathPosUpdateRel(p, speed * 0.015f);
    }
#else
    if (data->unk0 == 0) {
        pathPosUpdateAbs(p, speed * 0.9 * CARFRAME);
    } else {
        pathPosUpdateRel(p, speed * 0.9f * CARFRAME);
    }
#endif
    p->pos[1] += data->height;
    data->turn *= 0.97f;
    switch (p->id) {
    case 311:
        CARBODYROT(CarObInst *, (CarObInst *)p->obinst, bb->mtx[0], );
        break;
    case 313: {
        float tmp[4][4];
        float frame = gameframe;
        int a, b, c, i;
        CarObInst *ob;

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
        ob = (CarObInst *)p->obinst;
        ob->flags = a + b + c;
        for (i = 0; i < ((CarObInst *)p->obinst)->model->count; i++) {
            sceVu0UnitMatrix(((CarObInst *)p->obinst)->mtx[i]);
            CARBODYROT(CarMtxPtr, m, bb, __asm__("$29"));
            sceVu0CopyMatrix(tmp, ((CarObInst *)p->obinst)->mtx[i]);
            sceVu0MulMatrix(((CarObInst *)p->obinst)->mtx[i], m, tmp);
        }
        break;
    }
    case 312: {
        float tmp[4][4];
        float frame = gameframe;
        int a, b, c, i;
        CarObInst *ob;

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
        ob = (CarObInst *)p->obinst;
        ob->flags = a + b + c;
        for (i = 0; i < ((CarObInst *)p->obinst)->model->count; i++) {
            if (i == 6) {
                float *v6 = CARPARTS(((CarObInst *)p->obinst)->model)->pos;
                matrixTrans(((CarObInst *)p->obinst)->mtx[i], v6[0], v6[1], v6[2]);
                matrixRotZXY(m, 0.0f, data->rotor * 3.1415927f / 180.0f, 0.0f);
                sceVu0MulMatrix(((CarObInst *)p->obinst)->mtx[i], ((CarObInst *)p->obinst)->mtx[i], m);
                matrixTrans(m, -v6[0], -v6[1], -v6[2]);
                sceVu0MulMatrix(((CarObInst *)p->obinst)->mtx[i], ((CarObInst *)p->obinst)->mtx[i], m);
            } else if (i == 7) {
                float *v7 = CARPARTS(((CarObInst *)p->obinst)->model)->pos + 3;
                matrixTrans(((CarObInst *)p->obinst)->mtx[i], v7[0], v7[1], v7[2]);
                matrixRotZXY(m, data->rotor * 3.1415927f / 180.0f, 0.0f, 0.0f);
                sceVu0MulMatrix(((CarObInst *)p->obinst)->mtx[i], ((CarObInst *)p->obinst)->mtx[i], m);
                matrixTrans(m, -v7[0], -v7[1], -v7[2]);
                sceVu0MulMatrix(((CarObInst *)p->obinst)->mtx[i], ((CarObInst *)p->obinst)->mtx[i], m);
            } else {
                sceVu0UnitMatrix(((CarObInst *)p->obinst)->mtx[i]);
            }
            CARBODYROT3(m);
            sceVu0CopyMatrix(tmp, ((CarObInst *)p->obinst)->mtx[i]);
            sceVu0MulMatrix(((CarObInst *)p->obinst)->mtx[i], m, tmp);
        }
        soundSetLoopPos(data->sound, p->pos);
        break;
    }
    case 310: {
        CarPair *a = data->a;
        CarPair *b = data->b;
        CarPart *parts;
        float *r1, *r6, *v;
        float *endpoint1 = a->p1;
        float *b1 = b->p1;
        float len;
        int dep;
        register float ang1 __asm__("$f21");
        register float ang2 __asm__("$f26");
        register float spin __asm__("$f22");
        register float yaw __asm__("$f20");
        register float pi __asm__("$f23");
        register float zero __asm__("$f25");
        register float half __asm__("$f24");

        b->p0[0] = a->p0[0];
        b->p0[1] = a->p0[1];
        b->p0[2] = a->p0[2];
        b1[0] = endpoint1[0];
        b1[1] = endpoint1[1];
        b1[2] = endpoint1[2];
        parts = CARPARTS(((CarObInst *)p->obinst)->model);
        r1 = parts[1].pos;
        r6 = parts[6].pos;
        d[0] = p->pos[0] - a->p0[0];
        d[1] = p->pos[1] - a->p0[1];
        d[2] = p->pos[2] - a->p0[2];
        len = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
        a->p0[0] += (len + r1[2]) / len * d[0];
        a->p0[1] += (len + r1[2]) / len * d[1];
        a->p0[2] += (len + r1[2]) / len * d[2];
        ((float *)p->unk3c)[4] = 0.0f;
        ang1 = atan2f(d[0], d[2]);
        d[0] = a->p0[0] - endpoint1[0];
        d[1] = a->p0[1] - endpoint1[1];
        d[2] = a->p0[2] - endpoint1[2];
        len = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
        endpoint1[0] += (len + (r6[2] - r1[2])) / len * d[0];
        endpoint1[1] += (len + (r6[2] - r1[2])) / len * d[1];
        endpoint1[2] += (len + (r6[2] - r1[2])) / len * d[2];
        ang2 = atan2f(d[0], d[2]);
        zero = 0.0f;
        half = 180.0f;
        pi = 3.1415927f;
        matrixTrans(((CarObInst *)p->obinst)->mtx[0], zero, zero, zero);
        matrixRotY(((CarObInst *)p->obinst)->mtx[1], ang1);
        ang1 = ang1 * half / pi;
        spin = speed * 0.022f;

        carRot1 += spin;
        yaw = data->rot[1] - ang1;
        v = parts[2].pos;
        sceVu0CopyMatrix(((CarObInst *)p->obinst)->mtx[2], ((CarObInst *)p->obinst)->mtx[1]);
        matrixTrans(m, v[0], v[1], v[2]);
        dep = carMulMatrix(((CarObInst *)p->obinst)->mtx[2], ((CarObInst *)p->obinst)->mtx[2], m);
        __asm__("" : "+f"(yaw) : "r"(dep));
        yaw *= pi;
        matrixRotY(m, yaw / half);
        sceVu0MulMatrix(((CarObInst *)p->obinst)->mtx[2], ((CarObInst *)p->obinst)->mtx[2], m);
        matrixRotX(m, carRot1);
        sceVu0MulMatrix(((CarObInst *)p->obinst)->mtx[2], ((CarObInst *)p->obinst)->mtx[2], m);
        matrixTrans(m, -v[0], -v[1], -v[2]);
        sceVu0MulMatrix(((CarObInst *)p->obinst)->mtx[2], ((CarObInst *)p->obinst)->mtx[2], m);

        carRot2 += spin;
        yaw = data->rot[1] - ang1;
        v = parts[3].pos;
        sceVu0CopyMatrix(((CarObInst *)p->obinst)->mtx[3], ((CarObInst *)p->obinst)->mtx[1]);
        matrixTrans(m, v[0], v[1], v[2]);
        dep = carMulMatrix(((CarObInst *)p->obinst)->mtx[3], ((CarObInst *)p->obinst)->mtx[3], m);
        __asm__("" : "+f"(yaw) : "r"(dep));
        yaw *= pi;
        matrixRotY(m, yaw / half);
        sceVu0MulMatrix(((CarObInst *)p->obinst)->mtx[3], ((CarObInst *)p->obinst)->mtx[3], m);
        matrixRotX(m, carRot2);
        sceVu0MulMatrix(((CarObInst *)p->obinst)->mtx[3], ((CarObInst *)p->obinst)->mtx[3], m);
        matrixTrans(m, -v[0], -v[1], -v[2]);
        sceVu0MulMatrix(((CarObInst *)p->obinst)->mtx[3], ((CarObInst *)p->obinst)->mtx[3], m);

        carRot3 += spin;
        v = parts[4].pos;
        sceVu0CopyMatrix(((CarObInst *)p->obinst)->mtx[4], ((CarObInst *)p->obinst)->mtx[1]);
        matrixTrans(m, v[0], v[1], v[2]);
        sceVu0MulMatrix(((CarObInst *)p->obinst)->mtx[4], ((CarObInst *)p->obinst)->mtx[4], m);
        matrixRotX(m, carRot3);
        sceVu0MulMatrix(((CarObInst *)p->obinst)->mtx[4], ((CarObInst *)p->obinst)->mtx[4], m);
        matrixTrans(m, -v[0], -v[1], -v[2]);
        sceVu0MulMatrix(((CarObInst *)p->obinst)->mtx[4], ((CarObInst *)p->obinst)->mtx[4], m);

        carRot4 += spin;
        v = parts[5].pos;
        sceVu0CopyMatrix(((CarObInst *)p->obinst)->mtx[5], ((CarObInst *)p->obinst)->mtx[1]);
        matrixTrans(m, v[0], v[1], v[2]);
        sceVu0MulMatrix(((CarObInst *)p->obinst)->mtx[5], ((CarObInst *)p->obinst)->mtx[5], m);
        matrixRotX(m, carRot4);
        sceVu0MulMatrix(((CarObInst *)p->obinst)->mtx[5], ((CarObInst *)p->obinst)->mtx[5], m);
        matrixTrans(m, -v[0], -v[1], -v[2]);
        sceVu0MulMatrix(((CarObInst *)p->obinst)->mtx[5], ((CarObInst *)p->obinst)->mtx[5], m);

        matrixTrans(((CarObInst *)p->obinst)->mtx[6], a->p0[0] - p->pos[0], a->p0[1] - p->pos[1],
                a->p0[2] - p->pos[2]);
        matrixRotY(m, ang2);
        sceVu0MulMatrix(((CarObInst *)p->obinst)->mtx[6], ((CarObInst *)p->obinst)->mtx[6], m);
        matrixTrans(m, zero, zero, 2.17f);
        sceVu0MulMatrix(((CarObInst *)p->obinst)->mtx[6], ((CarObInst *)p->obinst)->mtx[6], m);

        carRot5 += spin;
        v = parts[7].pos;
        sceVu0CopyMatrix(((CarObInst *)p->obinst)->mtx[7], ((CarObInst *)p->obinst)->mtx[6]);
        matrixTrans(m, v[0], v[1], v[2]);
        sceVu0MulMatrix(((CarObInst *)p->obinst)->mtx[7], ((CarObInst *)p->obinst)->mtx[7], m);
        matrixRotX(m, carRot5);
        sceVu0MulMatrix(((CarObInst *)p->obinst)->mtx[7], ((CarObInst *)p->obinst)->mtx[7], m);
        matrixTrans(m, -v[0], -v[1], -v[2]);
        sceVu0MulMatrix(((CarObInst *)p->obinst)->mtx[7], ((CarObInst *)p->obinst)->mtx[7], m);

        carRot6 += spin;
        v = parts[8].pos;
        sceVu0CopyMatrix(((CarObInst *)p->obinst)->mtx[8], ((CarObInst *)p->obinst)->mtx[6]);
        matrixTrans(m, v[0], v[1], v[2]);
        sceVu0MulMatrix(((CarObInst *)p->obinst)->mtx[8], ((CarObInst *)p->obinst)->mtx[8], m);
        matrixRotX(m, carRot6);
        sceVu0MulMatrix(((CarObInst *)p->obinst)->mtx[8], ((CarObInst *)p->obinst)->mtx[8], m);
        matrixTrans(m, -v[0], -v[1], -v[2]);
        sceVu0MulMatrix(((CarObInst *)p->obinst)->mtx[8], ((CarObInst *)p->obinst)->mtx[8], m);
        break;
    }
    }
    n = findpadslinked2pad(data->pad, &pads[1], 19);
    pads[0] = data->pad;
    data->pad = closestpadinlist(p->pos, n + 1, pads);
}
__asm__(".purgem sqrt.s");
__asm__(".include \"asm/data/prop/car.c.0/lit4.007c_0084.s\"");
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/prop/car.c.0/rodata.0040_0050.s\"");
#else
__asm__(".include \"asm/data/prop/car.c.0/rodata.0050_0060.s\"");
#endif

typedef struct {
    float x, y, z;
} VehicleVector;

extern const VehicleVector vehicleForward;
extern const float taxiDamagePi, copterDamagePi;
void matrixRotZXY(float matrix[4][4], float x, float y, float z);
void matrixVecMulAligned(float matrix[4][4], VehicleVector *vector);
unsigned long long fptodp(float value);
float dptofp(unsigned long long value);
unsigned long long vehicleSqrtDouble(unsigned long long value) __asm__("sqrt");
float acosf(float value);

static __inline__ void vehicleDamage(Prop *p, const float direction[3],
        float damage, const float *piConstant, float turnScale) {
    float matrix[4][4];
    VehicleVector unit;
    VehicleVector forward = vehicleForward;
    register VehicleVector *forwardVector __asm__("$17") = &forward;
    float pi = *piConstant;
    float halfTurn = 180.0f;
    float turn = 0.0f;
    float length, angle, forwardX, dotX, dotY, dotZ;
    register float x __asm__("$f2");
    register float y __asm__("$f3");
    register float z __asm__("$f4");
    register float forwardY __asm__("$f0");
    register float forwardZ __asm__("$f1");
    float rotX, rotY, rotZ;
    register Prop *vehicle __asm__("$4") = p;
    CarData *data = p->cardata;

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
    __asm__("" : "+f"(x), "+f"(y), "+f"(z) : : "memory");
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
    __asm__("" : "+f"(z) : "f"(dotZ));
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

void taxiDamage(Prop *p, int source, int hit, int effect, int flags,
        const float direction[3], float damage) {
    vehicleDamage(p, direction, damage, &taxiDamagePi, 13.0f);
}

void copterDamage(Prop *p, int source, int hit, int effect, int flags,
        const float direction[3], float damage) {
    vehicleDamage(p, direction, damage, &copterDamagePi, 20.0f);
}
