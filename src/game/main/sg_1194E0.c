/* tu_026 0x1194e0-0x119f30: low; ~Sg (config/tu_map.tsv) */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"
#include "ffx/globals.h"

U0Vec *Sg_GetLookVector(U0Vec *out)
{
    D_00580480.x = D_00307ED0[0] - D_00307EC0[0];
    D_00580480.y = D_00307ED0[1] - D_00307EC0[1];
    D_00580480.z = D_00307ED0[2] - D_00307EC0[2];
    if (out) {
        *out = D_00580480;
    }
    return &D_00580480;
}

float *Sg_CameraGetPos(float *out)
{
    if (out) {
        MsCameraGetPosNow(1, D_00307EC0);
        out[0] = D_00307EC0[0];
        out[1] = D_00307EC0[1];
        out[2] = D_00307EC0[2];
    }
    return D_00307EC0;
}

float *Sg_CameraGetRef(float *dst)
{
    if (dst) {
        dst[0] = D_00307ED0[0];
        dst[1] = D_00307ED0[1];
        dst[2] = D_00307ED0[2];
    }
    return D_00307ED0;
}

void Sg_SetScreenCenter(s32 x, s32 y)
{
    D_0058046C = (float)(x - 0x100) + 2048.0f;
    D_00580470 = (float)(y - 0xD0) + 2048.0f;
}

void func_00119628(void) {
}

void MsSetScreen(s32, float, float, float, float, float, float, float, float, float);

void Sg_CalcScreenMatrix(void)
{
    MsSetScreen(0, MsCameraGetScrDpt(), 0.8f, 14.0f / 15.0f, D_0058046C, D_00580470, 1.0f, 16770000.0f, 1.0f, 65536.0f);
}

void Sg_CalcCameraMatrix(void)
{
    s32 h = MsCameraGet(6, 0, 0);

    MsCameraSetRect(h, 0, D_00307ED0);
    MsCameraSetRect(h, 1, D_00307EC0);
}

void sceVu0UnitMatrix(void *);
void sceVu0RotMatrixX(void *, void *, float);
void sceVu0RotMatrixY(void *, void *, float);
void sceVu0ApplyMatrix(void *, void *, void *);
extern float D_00307EE0[];
extern float D_00307EF0[];
extern s32 D_00307F00;
extern s32 D_00307F04;
void Sg_CaptureEnable(void);
int Sg_GetPlayerPos(float *);
double func_002E8278(double);
double func_002E7B28(double);

void Sg_CalcViewClipMatrix(float (*m)[4], s32 mode)
{
    float dpt;
    float near;
    float far;
    float w;
    float hw;
    float s;

    dpt = MsCameraGetScrDpt();
    far = 16770000.0f;
    if (mode != 0) {
        near = 1.0f;
        w = 3000.0f;
    } else {
        near = 1.0f;
        w = 500.0f;
    }
    sceVu0UnitMatrix(m);
    hw = (near * w) / dpt;
    s = (near * 2.0f) / (hw * 2.0f);
    m[2][3] = 1.0f;
    m[3][3] = 0.0f;
    m[2][2] = (far + near) / (far - near);
    m[3][2] = (far * near * -2.0f) / (far - near);
    m[0][0] = s;
    m[1][1] = s;
}

void Sg_InitCamera(void)
{
    D_00580460 = 0;
    D_00580468 = D_00580464 = 50.0f;
}

float Sg_CameraGetYaw(void)
{
    return MsCameraGetYaw();
}

void Sg_SetMouseCameraEnable(s32 v)
{
    D_005804D0 = v;
}

void Sg_ControlMouseCamera(void)
{
    float v0[4];
    float v1[4];
    float m[4][4];
    float fx;
    float fy;
    if (D_005804D0 == 0) {
        return;
    }
    {
        register u8 *b0 __asm__("$6") = (u8 *)0x2000000; /* DEBT(REG): pin to match ee-gcc allocation */
        u8 *b1;
        u8 *b2;
        s32 btn;
        btn = *(volatile s32 *)(b0 + 0x4ABC); /* DEBT(FAKE): keeps the load in place */
        b1 = (u8 *)0x2000000;
        b2 = (u8 *)0x2000000;
        __asm__ volatile("" : "+r"(b2)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        fx = *(float *)(b1 + 0x4AC0);
        fy = *(float *)(b2 + 0x4AC4);
        if (btn & 1) {
            D_00307F00 = (s32)((fx < 0.0f) ? (fx * -fx) : (fx * fx));
            {
                float t = *(volatile float *)(b2 + 0x4AC4); /* DEBT(FAKE): keeps the load in place */
                D_00307F04 = (s32)((t < 0.0f) ? (t * -t) : (t * t));
            }
        }
        {
            s32 b = *(s32 *)(b0 + 0x4ABC);
            if (b & 0x100) {
                D_00580468 = D_00580464 = D_00580464 - (fy * D_00580464) / 250.0f;
                fy = 0.0f;
            } else if (!(b & 0x10000)) {
                return;
            }
        }
    }
    v0[0] = -(fx * D_00580464) / 1000.0f;
    v0[1] = -(fy * D_00580464) / 1000.0f;
    v0[2] = 0.0f;
    sceVu0UnitMatrix(m);
    sceVu0RotMatrixX(m, m, -D_00307EF0[0]);
    sceVu0RotMatrixY(m, m, D_00307EF0[1]);
    sceVu0ApplyMatrix(v1, m, v0);
    D_00307EE0[0] += v1[0];
    D_00307EE0[1] += v1[1];
    D_00307EE0[2] += v1[2];
}

void Sg_ControlCamera(void)
{
    s32 ry;
    s32 rx;

    ry = D_003038FD;
    if (ry > 80 && ry < 176) {
        ry = 128;
    }
    D_00307EF0[0] += (float)D_00307F04 * (3.141592f / 180.0f) / 60.0f;
    D_00307F04 = 0;
    D_00307EF0[0] -= (float)(ry - 128) * (3.141592f / 180.0f) / 12.0f;
    rx = D_003038FC;
    if (rx > 80 && rx < 176) {
        rx = 128;
    }
    D_00307EF0[1] += (float)D_00307F00 * (3.141592f / 180.0f) / 60.0f;
    D_00307EF0[1] -= (float)(rx - 128) * (3.141592f / 180.0f) / 12.0f;
    if (D_00307EF0[0] > 3.141592f) {
        D_00307EF0[0] -= 3.141592f * 2.0f;
    }
    if (D_00307EF0[0] < -3.141592f) {
        D_00307EF0[0] += 3.141592f * 2.0f;
    }
    if (D_00307EF0[1] > 3.141592f) {
        D_00307EF0[1] -= 3.141592f * 2.0f;
    }
    if (D_00307EF0[1] < -3.141592f) {
        D_00307EF0[1] += 3.141592f * 2.0f;
    }
    if (ffx_debugmode && (D_003038F4 & 0x100) && Sg_CaptureGetSelect()) {
        Sg_CaptureEnable();
    }
    if (Sg_GetLRButtonMode() != 0) {
        if (D_003038F4 & 2) {
            D_00307EE0[1] += 0.2f;
        }
        if (D_003038F4 & 8) {
            D_00307EE0[1] -= 0.2f;
        }
        if (D_003038F4 & 1) {
            D_00580468 += 0.4f;
        }
        if (D_003038F4 & 4) {
            D_00580468 -= 0.4f;
        }
    }
    if (D_003038F8 & 0x400) {
        D_00580460++;
        switch ((D_00580460 & 0xFF) % 6) {
        case 0:
            D_00580468 = 50.0f;
            break;
        case 1:
            D_00580468 = 100.0f;
            break;
        case 2:
            D_00580468 = 180.0f;
            break;
        case 3:
            D_00580468 = 250.0f;
            break;
        case 4:
            D_00580468 = 1000.0f;
            break;
        case 5:
            D_00580468 = 30.0f;
            break;
        }
    }
}

void Sg_CameraSetPlayer(void)
{
    float v[4];
    float unused[4];
    float c;
    Chr *p;

    D_00580464 -= (D_00580464 - D_00580468) * 0.125f;
    if (Sg_GetPlayerPos(D_00307ED0) != 0) {
        D_00307ED0[0] = 0.0f;
        D_00307ED0[1] = 0.0f;
        D_00307ED0[2] = 0.0f;
    }
    p = Sg_GetPlayer();
    if (p != 0) {
        Ch_GetFieldMode(p);
    }
    D_00307ED0[1] -= 10.0f;
    D_00307ED0[0] += D_00307EE0[0];
    D_00307ED0[1] += D_00307EE0[1];
    D_00307ED0[2] += D_00307EE0[2];
    if (D_00307EF0[0] > 3.141592f / 2.0f) {
        D_00307EF0[0] = 3.141592f / 2.0f;
    }
    if (D_00307EF0[0] < -3.141592f / 2.0f) {
        D_00307EF0[0] = -3.141592f / 2.0f;
    }
    if (D_00580464 < 1.0f) {
        D_00580464 = 1.0f;
    }
    v[1] = (float)func_002E8278((double)D_00307EF0[0]);
    c = (float)func_002E7B28((double)D_00307EF0[0]);
    v[0] = (float)(func_002E8278((double)D_00307EF0[1]) * (double)c);
    v[2] = (float)(func_002E7B28((double)D_00307EF0[1]) * (double)c);
    v[0] *= -D_00580464;
    v[1] *= -D_00580464;
    v[2] *= -D_00580464;
    D_00307EC0[0] = D_00307ED0[0] + v[0];
    D_00307EC0[1] = D_00307ED0[1] + v[1];
    D_00307EC0[2] = D_00307ED0[2] + v[2];
    Sg_CalcCameraMatrix();
}
