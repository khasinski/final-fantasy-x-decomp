#include "common.h"
#include "ffx/chr_misc_ext.h"

void sceVu0RotMatrixX(void *, void *, float);
void sceVu0RotMatrixY(void *, void *, float);
void sceVu0RotMatrixZ(void *, void *, float);
void Sg_MatrixToQuaternion(float (*matrix)[4], float *quaternion);
void Ch_IdShadeCalc(Chr *chr);
void Ch_MotEvent(Chr *chr);

typedef struct {
    s8 b00;
    s8 b01;
    s8 b02;
    u8 pad03[5];
    float f08;
    float f0C;
    float f10;
    float f14;
    float f18;
    float f1C;
    float m20[4][4];
    float m60[4][4];
    float qA0[4];
    float fB0;
    u8 padB4[0xC];
    union {
        struct {
            float f0;
            float f4;
        } f;
        s32 w0;
        Cmd16 cmd;
    } uC0;
} ChrNeck;

void Ch_NeckSetEnable(void *a, int v)
{
    ChrNeck *n = (ChrNeck *)((u8 *)a + 0x410);

    n->b00 = v;
    if (v != 0) {
        n->f08 = 1.0f;
        if (n->b02 != n->b01) {
            Sg_MatrixToQuaternion(n->m60, n->qA0);
            n->fB0 = 1.0f;
        }
    } else {
        n->f08 = 0.0f;
    }
    n->b02 = n->b01;
}

void Ch_NeckSetTarget(Chr *chr, Chr *target)
{
    chr->neck.target = target;
    chr->neckMode = 2;
    Ch_NeckSetEnable(chr, 1);
}

void Ch_NeckSetTargetPos(Chr *chr, Cmd16 *src)
{
    chr->neckMode = 3;
    chr->neck.cmd = *src;
    Ch_NeckSetEnable(chr, 1);
}

void Ch_NeckSetTargetCamera(Chr *chr)
{
    chr->neckMode = 1;
    Ch_NeckSetEnable(chr, 1);
}

void Ch_NeckSetRot(Chr *chr, float a, float b)
{
    chr->neckMode = 4;
    chr->neck.f.f4D0 = a;
    chr->neck.f.f4D4 = b;
    Ch_NeckSetEnable(chr, 1);
}

void Ch_NeckSetSpeed(Chr *chr, float v)
{
    if (v == 0.0f) {
        v = 6.0f;
    }
    chr->f424 = v;
}

void Ch_NeckSetLimit(Chr *chr, float x, float y)
{
    chr->f428 = x;
    chr->f42C = y;
}

void Ch_NeckInit(Chr *chr)
{
    ChrNeck *neck = (ChrNeck *)((u8 *)chr + 0x410);
    float rotation[4][4];
    int index;
    Ch_NeckSetLimit(chr, 20.0f, 160.0f);
    index = Ch_OptposGetElement(chr, 9, 0);
    if (index != 0) {
        ChrSlot *slot = &chr->slots[index];
        sceVu0UnitMatrix(rotation);
        sceVu0RotMatrixX(rotation, rotation, slot->rotation[0]);
        sceVu0RotMatrixY(rotation, rotation, slot->rotation[1]);
        sceVu0RotMatrixZ(rotation, rotation, slot->rotation[2]);
        sceVu0MulMatrix(neck->m20, slot->parent->u90, rotation);
        sceVu0CopyMatrix(neck->m60, neck->m20);
        Sg_MatrixToQuaternion(neck->m60, neck->qA0);
        neck->f10 = 3.141592f / 2.0f;
        __asm__ volatile (".balign 8" ::: "memory");
    }
}

#define NECK_PI 3.141592f

int Ch_CheckHandle(Chr *chr);
struct Chr;
void Ch_OptposGet(struct Chr *chr, int index, void *dst);
float *Sg_CameraGetPos(float *out);
int Ch_OptposGetExist(Chr *chr, int idx);
double func_002E8C28(double y, double x);
float func_002E89C0(float x);
float func_002E8648(float x);
float sqrtf(float x);
void Sg_VectorToMatrix2(float (*m)[4], float *v);
void Sg_QuaternionSlerp(float *dst, float *q0, float *q1, float t);
void Sg_QuaternionToMatrix(float *q, float (*m)[4]);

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
    neck->f0C += (neck->f08 - neck->f0C) / chr->f424;
    if (neck->f0C > 0.99f) {
        neck->f0C = 1.0f;
    }
    if (neck->f0C <= 0.01f) {
        neck->f0C = 0.0f;
    }
    if (neck->f0C == 0.0f) {
        Ch_ElemSetQuatMatrix(chr, elem, 0.0f, 0);
        return;
    }

    is_angle_mode = 0;
    switch (neck->b01) {
    case 2:
        if (Ch_CheckHandle((Chr *)neck->uC0.w0) != 0) {
            Ch_ElemSetQuatMatrix(chr, elem, 0.0f, 0);
            return;
        }
        Ch_OptposGet((void *)neck->uC0.w0, 9, target);
        break;
    case 3:
        *(Cmd16 *)target = neck->uC0.cmd;
        break;
    case 1:
        Sg_CameraGetPos(target);
        break;
    case 4:
        is_angle_mode = 1;
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixZ(mat, mat, neck->uC0.f.f4);
        sceVu0RotMatrixY((u8 *)chr + 0x470, mat, neck->uC0.f.f0);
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
            {
                double a0 = func_002E8C28(p13[2], p13[0]);
                double hd;
                __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                __asm__("" : : "r"(neck->m60)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                {
                    float half = NECK_PI / 2.0f;
                    __asm__("" : : "r"(vec)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    hd = (double)half;
                }
                __asm__("" : : "r"(neck->m20)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                ang = (float)(a0 + hd - chr->f164);
            }
            while (ang > NECK_PI) {
                ang -= NECK_PI * 2.0f;
            }
            while (ang < -NECK_PI) {
                ang += NECK_PI * 2.0f;
            }
            base_deg = (ang * 180.0f) / NECK_PI;
        }

        Ch_OptposGet(chr, 9, dir);
        dir[0] -= target[0];
        dir[1] -= target[1];
        dir[2] -= target[2];
        sceVu0Normalize(dir, dir);
        {
            double a = func_002E8C28(dir[2], dir[0]);
            float dx, dz, f10;
            double hd;
            float ang;
            dx = dir[0];
            __asm__("" :  : "f"(base_deg), "f"(dx)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            {
                float half = NECK_PI / 2.0f;
                dz = dir[2];
                hd = (double)half;
            }
            ang = (float)((a - hd) - (f10 = neck->f10, chr->f164));
            while (ang > NECK_PI) {
                ang -= NECK_PI * 2.0f;
            }
            __asm__("" :  : "f"(dz), "f"(f10)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            while (ang < -NECK_PI) {
                ang += NECK_PI * 2.0f;
            }
            deg = (ang * 180.0f) / NECK_PI;

            if (deg > base_deg + -90.0f && deg < neck->f18 + base_deg) {
                deg = neck->f18 + base_deg;
            } else if (deg <= base_deg + -90.0f || deg > neck->f1C + base_deg) {
                deg = neck->f1C + base_deg;
            }

            if (deg < -90.0f) {
                deg += 360.0f;
            }

            if (((deg - neck->f10) < 0.0f ? -(deg - neck->f10) : (deg - neck->f10)) > 90.0f) {
                neck->f10 += (deg - neck->f10) * 0.25f;
            } else {
                neck->f10 = (float)(neck->f10 + (deg - neck->f10) / 1.5);
            }

            {
                float pi = NECK_PI;
                rad = neck->f10;
                rad = (rad * pi) / 180.0f;
            }
            while (rad > NECK_PI) {
                rad -= NECK_PI * 2.0f;
            }
            while (rad < -NECK_PI) {
                rad += NECK_PI * 2.0f;
            }

            horiz = sqrtf(dir[0] * dir[0] + dir[2] * dir[2]);
        }
        vec[0] = func_002E89C0(rad);
        vec[2] = func_002E8648(rad);
        vec[1] = func_002E89C0((float)func_002E8C28(dir[1], horiz));
        if (*((s8 *)chr->param + 0x40) == 1) {
            vec[1] = -vec[1];
            vec[2] = -vec[2];
        }
        Sg_VectorToMatrix2(neck->m60, vec);
    }

    sceVu0MulMatrix(neck->m60, neck->m20, neck->m60);
    if (neck->fB0 != 0.0f) {
        Sg_MatrixToQuaternion(neck->m60, quat);
        Sg_QuaternionSlerp(quat, neck->qA0, quat, neck->fB0);
        Sg_QuaternionToMatrix(quat, neck->m60);
        neck->fB0 -= 0.25f;
    }
    Ch_ElemSetQuatMatrix(chr, elem, chr->f41C, (s32)neck->m60);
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
void Ch_CalcElement(Chr *chr);
void Ch_OptposCalc(Chr *chr);
void chr_texanim_main(s32 a);

void Ch_CalcMiddle_Batch(void)
{
    u32 t0 = *(volatile u32 *)0x10000000; /* volatile: EE T0_COUNT (HW MMIO) */
    s32 pass;
    Chr *p;

    for (pass = 0; pass < 2; pass++) {
        for (p = g_ChrPool; p != g_ChrPool + g_ChrPoolCount; p++) {
            if (p->active) {
                if (p->p1A8 != 0) {
                    if (pass == 0) {
                        continue;
                    }
                } else {
                    if (pass != 0) {
                        continue;
                    }
                }
                if ((s32)((u64)p->flags.raw >> 32) & 1) {
                    op_et_chr_draw_off(p);
                    p->flags.raw &= ~(1LL << 32);
                }
                if (p->b18C == 0 || p->b18D != 0) {
                    if (Sg_GetPause() == 0) {
                        Ch_Mouth(p);
                        Ch_Neck(p);
                        if (p->flags.raw & 0x3000000) {
                            Ch_CalcElement(p);
                            Ch_OptposCalc(p);
                        }
                        Ch_IdShadeCalc(p);
                        if (FLAGS_BIT(p, 24)) {
                            Ch_MotEvent(p);
                            p->flags.raw &= ~0x1000;
                        } else {
                            p->flags.raw |= 0x1000;
                        }
                        if (p->textureAnim != 0 && Sg_GuiGetTextureAnim() != 0) {
                            chr_texanim_main(p->textureAnimSlot);
                        }
                        {
                            s32 is_player = (Sg_GetPlayer() == p);
                            FLAGS_SET(p, 9, is_player);
                        }
                    }
                }
            }
        }
    }
    Ch_RequestCalcNormal();
    g_ChrFuka[2] = *(volatile u32 *)0x10000000 - t0; /* volatile: EE T0_COUNT (HW MMIO) */
}
