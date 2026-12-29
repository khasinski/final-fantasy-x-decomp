/* Turns the neck of a character towards another character, a point or the camera, with limits to both sides, or to a
 * fixed angle, with a smooth start and end. ATEL scripts and battle code choose the target. The file also holds
 * Ch_CalcMiddle_Batch, called by Sg_MainLoop after the camera: it runs mouth, neck, bone matrices, map shade, motion
 * events and texture animation, first for the free characters, then for those attached to another one. */
#include "common.h"
#include "ch_func_check.h"
#include "ffx/chr_misc_ext.h"

void sceVu0RotMatrixX(void *, void *, float);
void sceVu0RotMatrixY(void *, void *, float);
void sceVu0RotMatrixZ(void *, void *, float);
void Sg_MatrixToQuaternion(float (*matrix)[4], float *quaternion);
void Ch_IdShadeCalc(Chr *chr);
void Ch_MotEvent(Chr *chr);

typedef struct {
    s8 enable;
    s8 mode;
    s8 lastMode;
    u8 pad03[5];
    float goalWeight;
    float weight;
    float yaw;
    float f14;
    float limitMin;
    float limitMax;
    float baseMatrix[4][4];
    float matrix[4][4];
    float blendFrom[4];
    float blend;
    u8 padB4[0xC];
    union {
        struct {
            float y;
            float z;
        } rot;
        Chr *target;
        ChrVector position;
    } goal;
} ChrNeck;

void Ch_NeckSetEnable(void *a, int v)
{
    ChrNeck *n = (ChrNeck *)((u8 *)a + 0x410);

    n->enable = v;
    if (v != 0) {
        n->goalWeight = 1.0f;
        if (n->lastMode != n->mode) {
            Sg_MatrixToQuaternion(n->matrix, n->blendFrom);
            n->blend = 1.0f;
        }
    } else {
        n->goalWeight = 0.0f;
    }
    n->lastMode = n->mode;
}

void Ch_NeckSetTarget(Chr *chr, Chr *target)
{
    CH_CHECK(g_ChCalc, chr, 1522);
    chr->neck.target = target;
    chr->neckMode = 2;
    Ch_NeckSetEnable(chr, 1);
}

void Ch_NeckSetTargetPos(Chr *chr, void *src)
{
    CH_CHECK(g_ChCalc, chr, 1529);
    chr->neckMode = 3;
    chr->neck.position = *(ChrVector *)src;
    Ch_NeckSetEnable(chr, 1);
}

void Ch_NeckSetTargetCamera(Chr *chr)
{
    CH_CHECK(g_ChCalc, chr, 1536);
    chr->neckMode = 1;
    Ch_NeckSetEnable(chr, 1);
}

void Ch_NeckSetRot(Chr *chr, float a, float b)
{
    CH_CHECK(g_ChCalc, chr, 1542);
    chr->neckMode = 4;
    chr->neck.rot.y = a;
    chr->neck.rot.z = b;
    Ch_NeckSetEnable(chr, 1);
}

void Ch_NeckSetSpeed(Chr *chr, float v)
{
    CH_CHECK(g_ChCalc, chr, 1550);
    if (v == 0.0f) {
        v = 6.0f;
    }
    chr->neckSpeed = v;
}

void Ch_NeckSetLimit(Chr *chr, float x, float y)
{
    CH_CHECK(g_ChCalc, chr, 1556);
    chr->neckLimitMin = x;
    chr->neckLimitMax = y;
}

void Ch_NeckInit(Chr *chr)
{
    ChrNeck *neck = (ChrNeck *)((u8 *)chr + 0x410);
    float rotation[4][4];
    int index;
    CH_CHECK_LOCAL(g_ChCalc, chr, 1566);
    Ch_NeckSetLimit(chr, 20.0f, 160.0f);
    index = Ch_OptposGetElement(chr, 9, 0);
    if (index != 0) {
        ChrSlot *slot = &chr->slots[index];
        sceVu0UnitMatrix(rotation);
        sceVu0RotMatrixX(rotation, rotation, slot->rotation[0]);
        sceVu0RotMatrixY(rotation, rotation, slot->rotation[1]);
        sceVu0RotMatrixZ(rotation, rotation, slot->rotation[2]);
        sceVu0MulMatrix(neck->baseMatrix, slot->parent->baseMatrix, rotation);
        sceVu0CopyMatrix(neck->matrix, neck->baseMatrix);
        Sg_MatrixToQuaternion(neck->matrix, neck->blendFrom);
        neck->yaw = 3.141592f / 2.0f;
        /* DEBT(ORDER): the end is aligned to 8 as after a loop. An if, an early return or a switch does not do that,
           a while with a break does (distance 0); which loop the original had is unknown. */
        __asm__ volatile (".balign 8" ::: "memory");
    }
}

#define NECK_PI 3.141592f

int Ch_CheckHandle(Chr *chr);
struct Chr;
float *Sg_CameraGetPos(float *out);
int Ch_OptposGetExist(Chr *chr, int idx);
double atan2(double y, double x);
float sinf(float x);
float cosf(float x);
float sqrtf(float x);
void Sg_VectorToMatrix2(float (*m)[4], float *v);
void Sg_QuaternionSlerp(float *dst, float *q0, float *q1, float t);
void Sg_QuaternionToMatrix(float *q, float (*m)[4]);

static inline float wrap_angle(float angle)
{
    CH_RETURN_IF_INVALID_ANGLE(angle);
    while (angle > NECK_PI) {
        angle -= NECK_PI * 2.0f;
    }
    while (angle < -NECK_PI) {
        angle += NECK_PI * 2.0f;
    }
    return angle;
}

/* The same calculation as sg_106440_deg2rad and sg_1201B0_deg2rad. */
static inline float deg2rad(float deg)
{
    float pi = NECK_PI;
    float rad = deg;

    rad = rad * pi / 180.0f;
    CH_RETURN_IF_INVALID_ANGLE(rad);
    while (rad > NECK_PI) {
        rad -= NECK_PI * 2.0f;
    }
    while (rad < -NECK_PI) {
        rad += NECK_PI * 2.0f;
    }
    return rad;
}

void Ch_Neck(Chr *chr)
{
    float dir[4];
    float p13[4];
    float p14[4];
    float vec[4];
    float target[4];
    float mat[4][4];
    float quat[4];
    ChrNeck *neck;
    int elem;
    int is_angle_mode;
    float base_deg;
    float deg;
    float prev;
    float diff;
    float rad;
    float horiz;

    elem = Ch_OptposGetElement(chr, 9, 0);
    if (elem == 0) {
        return;
    }
    neck = (ChrNeck *)((u8 *)chr + 0x410);
    neck->weight += (neck->goalWeight - neck->weight) / chr->neckSpeed;
    if (neck->weight > 0.99f) {
        neck->weight = 1.0f;
    }
    if (neck->weight <= 0.01f) {
        neck->weight = 0.0f;
    }
    if (neck->weight == 0.0f) {
        Ch_ElemSetQuatMatrix(chr, elem, 0.0f, 0);
        return;
    }

    is_angle_mode = 0;
    switch (neck->mode) {
    case 2:
        if (Ch_CheckHandle(neck->goal.target) != 0) {
            Ch_ElemSetQuatMatrix(chr, elem, 0.0f, 0);
            return;
        }
        Ch_OptposGet(neck->goal.target, 9, target);
        break;
    case 3:
        *(ChrVector *)target = neck->goal.position;
        break;
    case 1:
        Sg_CameraGetPos(target);
        break;
    case 4:
        is_angle_mode = 1;
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixZ(mat, mat, neck->goal.rot.z);
        sceVu0RotMatrixY((u8 *)chr + 0x470, mat, neck->goal.rot.y);
        break;
    }

    if (!is_angle_mode) {
        base_deg = 0.0f;
        if (Ch_OptposGetExist(chr, 0x13) != 0 && Ch_OptposGetExist(chr, 0x14) != 0) {
            float ang;
            Ch_OptposGet(chr, 0x13, p13);
            Ch_OptposGet(chr, 0x14, p14);
            p13[0] -= p14[0];
            p13[1] -= p14[1];
            p13[2] -= p14[2];
            ang = wrap_angle(atan2(p13[2], p13[0]) + deg2rad(90.0f) - chr->rot);
            base_deg = (ang * 180.0f) / NECK_PI;
        }

        Ch_OptposGet(chr, 9, dir);
        dir[0] -= target[0];
        dir[1] -= target[1];
        dir[2] -= target[2];
        sceVu0Normalize(dir, dir);
        {
            float ang = wrap_angle(atan2(dir[2], dir[0]) - deg2rad(90.0f) - chr->rot);

            deg = (ang * 180.0f) / NECK_PI;

            if (deg > base_deg + -90.0f && deg < neck->limitMin + base_deg) {
                deg = neck->limitMin + base_deg;
            } else if (deg <= base_deg + -90.0f || deg > neck->limitMax + base_deg) {
                deg = neck->limitMax + base_deg;
            }

            if (deg < -90.0f) {
                deg += 360.0f;
            }

            if (((deg - neck->yaw) < 0.0f ? -(deg - neck->yaw) : (deg - neck->yaw)) > 90.0f) {
                neck->yaw += (deg - neck->yaw) * 0.25f;
            } else {
                neck->yaw = (float)(neck->yaw + (deg - neck->yaw) / 1.5);
            }

            rad = deg2rad(neck->yaw);
            horiz = sqrtf(dir[0] * dir[0] + dir[2] * dir[2]);
        }
        vec[0] = sinf(rad);
        vec[2] = cosf(rad);
        vec[1] = sinf((float)atan2(dir[1], horiz));
        if (*((s8 *)chr->param + 0x40) == 1) {
            vec[1] = -vec[1];
            vec[2] = -vec[2];
        }
        Sg_VectorToMatrix2(neck->matrix, vec);
    }

    sceVu0MulMatrix(neck->matrix, neck->baseMatrix, neck->matrix);
    if (neck->blend != 0.0f) {
        Sg_MatrixToQuaternion(neck->matrix, quat);
        Sg_QuaternionSlerp(quat, neck->blendFrom, quat, neck->blend);
        Sg_QuaternionToMatrix(quat, neck->matrix);
        neck->blend -= 0.25f;
    }
    Ch_ElemSetQuatMatrix(chr, elem, chr->neckWeight, neck->matrix);
}

Chr *Ch_TextureAnimGetHandle(s32 v)
{
    Chr *p;

    for (p = g_ChrPool; p != g_ChrPool + g_ChrPoolCount; p++) {
        if (p->active && p->textureAnimSlot == v) {
            return p;
        }
    }
    return 0;
}

void Ch_Mouth(Chr *chr);
void Ch_Neck(Chr *chr);
void chr_texanim_main(s32 a);

void Ch_CalcMiddle_Batch(void)
{
    u32 t0 = *(volatile u32 *)0x10000000; /* volatile: EE T0_COUNT (HW MMIO) */
    s32 pass;
    Chr *p;

    for (pass = 0; pass < 2; pass++) {
        for (p = g_ChrPool; p != g_ChrPool + g_ChrPoolCount; p++) {
            if (p->active) {
                if (p->bindTarget != 0) {
                    if (pass == 0) {
                        continue;
                    }
                } else {
                    if (pass != 0) {
                        continue;
                    }
                }
                if ((s32)((u64)p->flags.raw >> CHR_FLAG_EFFECT_DRAW_ON) & 1) {
                    op_et_chr_draw_off(p);
                    p->flags.raw &= ~(1LL << CHR_FLAG_EFFECT_DRAW_ON);
                }
                if (p->hideFlags == 0 || p->hideCalc != 0) {
                    if (Sg_GetPause() == 0) {
                        Ch_Mouth(p);
                        Ch_Neck(p);
                        if (p->flags.raw & ((1 << CHR_FLAG_ANIMATED) | (1 << CHR_FLAG_MOVED))) {
                            Ch_CalcElement(p);
                            Ch_OptposCalc(p);
                        }
                        Ch_IdShadeCalc(p);
                        if (FLAGS_BIT(p, CHR_FLAG_ANIMATED)) {
                            Ch_MotEvent(p);
                            p->flags.raw &= ~(1 << CHR_FLAG_SKINNED);
                        } else {
                            p->flags.raw |= (1 << CHR_FLAG_SKINNED);
                        }
                        if (p->textureAnim != 0 && Sg_GuiGetTextureAnim() != 0) {
                            chr_texanim_main(p->textureAnimSlot);
                        }
                        {
                            s32 is_player = (Sg_GetPlayer() == p);
                            FLAGS_SET(p, CHR_FLAG_PLAYER, is_player);
                        }
                    }
                }
            }
        }
    }
    Ch_RequestCalcNormal();
    g_ChrFuka[2] = *(volatile u32 *)0x10000000 - t0; /* volatile: EE T0_COUNT (HW MMIO) */
}
