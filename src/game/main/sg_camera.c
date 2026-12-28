/* tu_026 0x1194e0-0x119f30: low; ~Sg (config/tu_map.tsv) */
/* Free camera that circles around the player: the right stick turns it and a button steps through six distances. The
 * main loop in sg_11A538.c calls Sg_CameraSetPlayer after the characters are calculated; it computes the position and
 * passes it to the camera module (MsCameraSetRect in ms_1A56F8.c), which uses it only while no other camera is
 * registered there. Also here: the settings of the screen matrix, and the clip matrix for character drawing. */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"
#include "ffx/globals.h"

ChrVector *Sg_GetLookVector(ChrVector *out)
{
    g_SgLookVector.x = g_SgCameraRef[0] - g_SgCameraPos[0];
    g_SgLookVector.y = g_SgCameraRef[1] - g_SgCameraPos[1];
    g_SgLookVector.z = g_SgCameraRef[2] - g_SgCameraPos[2];
    if (out) {
        *out = g_SgLookVector;
    }
    return &g_SgLookVector;
}

float *Sg_CameraGetPos(float *out)
{
    if (out) {
        MsCameraGetPosNow(1, g_SgCameraPos);
        out[0] = g_SgCameraPos[0];
        out[1] = g_SgCameraPos[1];
        out[2] = g_SgCameraPos[2];
    }
    return g_SgCameraPos;
}

float *Sg_CameraGetRef(float *dst)
{
    if (dst) {
        dst[0] = g_SgCameraRef[0];
        dst[1] = g_SgCameraRef[1];
        dst[2] = g_SgCameraRef[2];
    }
    return g_SgCameraRef;
}

void Sg_SetScreenCenter(s32 x, s32 y)
{
    g_SgScreenCenterX = (float)(x - 0x100) + 2048.0f;
    g_SgScreenCenterY = (float)(y - 0xD0) + 2048.0f;
}

void func_00119628(void) {
}

void MsSetScreen(s32, float, float, float, float, float, float, float, float, float);

void Sg_CalcScreenMatrix(void)
{
    MsSetScreen(0, MsCameraGetScrDpt(), 0.8f, 14.0f / 15.0f, g_SgScreenCenterX, g_SgScreenCenterY, 1.0f, 16770000.0f, 1.0f, 65536.0f);
}

void Sg_CalcCameraMatrix(void)
{
    s32 h = MsCameraGet(6, 0, 0);

    MsCameraSetRect(h, 0, g_SgCameraRef);
    MsCameraSetRect(h, 1, g_SgCameraPos);
}

void sceVu0UnitMatrix(void *);
void sceVu0RotMatrixX(void *, void *, float);
void sceVu0RotMatrixY(void *, void *, float);
extern float g_SgCameraRefOffset[];
extern float g_SgCameraAngle[];
extern s32 g_SgMouseCameraYawStep;
extern s32 g_SgMouseCameraPitchStep;
void Sg_CaptureEnable(void);
int Sg_GetPlayerPos(float *);

void Sg_CalcViewClipMatrix(float (*m)[4], u64 mode)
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
    g_SgCameraFrameCount = 0;
    g_SgCameraDistanceTarget = g_SgCameraDistance = 50.0f;
}

float Sg_CameraGetYaw(void)
{
    return MsCameraGetYaw();
}

void Sg_SetMouseCameraEnable(s32 v)
{
    g_SgMouseCameraEnable = v;
}

/* mouse state at fixed addresses, like the clock at 0x2004A1C */
extern s32 g_SgMouseButtons __asm__("0x2004ABC");
extern float g_SgMouseMoveX __asm__("0x2004AC0");
extern float g_SgMouseMoveY __asm__("0x2004AC4");

void Sg_ControlMouseCamera(void)
{
    float v0[4];
    float v1[4];
    float m[4][4];
    float fx;
    float fy;
    if (g_SgMouseCameraEnable == 0) {
        return;
    }
    fx = g_SgMouseMoveX;
    fy = g_SgMouseMoveY;
    if (g_SgMouseButtons & 1) {
        g_SgMouseCameraYawStep = ((g_SgMouseMoveX < 0.0f) ? (g_SgMouseMoveX * -g_SgMouseMoveX) : (g_SgMouseMoveX * g_SgMouseMoveX));
        g_SgMouseCameraPitchStep = ((g_SgMouseMoveY < 0.0f) ? (g_SgMouseMoveY * -g_SgMouseMoveY) : (g_SgMouseMoveY * g_SgMouseMoveY));
    }
    if (g_SgMouseButtons & 0x100) {
        g_SgCameraDistanceTarget = g_SgCameraDistance = g_SgCameraDistance - (fy * g_SgCameraDistance) / 250.0f;
        fy = 0.0f;
    } else if (!(g_SgMouseButtons & 0x10000)) {
        return;
    }
    v0[0] = -(fx * g_SgCameraDistance) / 1000.0f;
    v0[1] = -(fy * g_SgCameraDistance) / 1000.0f;
    v0[2] = 0.0f;
    sceVu0UnitMatrix(m);
    sceVu0RotMatrixX(m, m, -g_SgCameraAngle[0]);
    sceVu0RotMatrixY(m, m, g_SgCameraAngle[1]);
    sceVu0ApplyMatrix(v1, m, v0);
    g_SgCameraRefOffset[0] += v1[0];
    g_SgCameraRefOffset[1] += v1[1];
    g_SgCameraRefOffset[2] += v1[2];
}

void Sg_ControlCamera(void)
{
    s32 ry;
    s32 rx;

    ry = g_SgPadRightStickY;
    if (ry > 80 && ry < 176) {
        ry = 128;
    }
    g_SgCameraAngle[0] += (float)g_SgMouseCameraPitchStep * (3.141592f / 180.0f) / 60.0f;
    g_SgMouseCameraPitchStep = 0;
    g_SgCameraAngle[0] -= (float)(ry - 128) * (3.141592f / 180.0f) / 12.0f;
    rx = g_SgPadRightStickX;
    if (rx > 80 && rx < 176) {
        rx = 128;
    }
    g_SgCameraAngle[1] += (float)g_SgMouseCameraYawStep * (3.141592f / 180.0f) / 60.0f;
    g_SgCameraAngle[1] -= (float)(rx - 128) * (3.141592f / 180.0f) / 12.0f;
    if (g_SgCameraAngle[0] > 3.141592f) {
        g_SgCameraAngle[0] -= 3.141592f * 2.0f;
    }
    if (g_SgCameraAngle[0] < -3.141592f) {
        g_SgCameraAngle[0] += 3.141592f * 2.0f;
    }
    if (g_SgCameraAngle[1] > 3.141592f) {
        g_SgCameraAngle[1] -= 3.141592f * 2.0f;
    }
    if (g_SgCameraAngle[1] < -3.141592f) {
        g_SgCameraAngle[1] += 3.141592f * 2.0f;
    }
    if (ffx_debugmode && (g_SgPadHeld & 0x100) && Sg_CaptureGetSelect()) {
        Sg_CaptureEnable();
    }
    if (Sg_GetLRButtonMode() != 0) {
        if (g_SgPadHeld & 2) {
            g_SgCameraRefOffset[1] += 0.2f;
        }
        if (g_SgPadHeld & 8) {
            g_SgCameraRefOffset[1] -= 0.2f;
        }
        if (g_SgPadHeld & 1) {
            g_SgCameraDistanceTarget += 0.4f;
        }
        if (g_SgPadHeld & 4) {
            g_SgCameraDistanceTarget -= 0.4f;
        }
    }
    if (g_SgPadPressed & 0x400) {
        g_SgCameraFrameCount++;
        switch ((g_SgCameraFrameCount & 0xFF) % 6) {
        case 0:
            g_SgCameraDistanceTarget = 50.0f;
            break;
        case 1:
            g_SgCameraDistanceTarget = 100.0f;
            break;
        case 2:
            g_SgCameraDistanceTarget = 180.0f;
            break;
        case 3:
            g_SgCameraDistanceTarget = 250.0f;
            break;
        case 4:
            g_SgCameraDistanceTarget = 1000.0f;
            break;
        case 5:
            g_SgCameraDistanceTarget = 30.0f;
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

    g_SgCameraDistance -= (g_SgCameraDistance - g_SgCameraDistanceTarget) * 0.125f;
    if (Sg_GetPlayerPos(g_SgCameraRef) != 0) {
        g_SgCameraRef[0] = 0.0f;
        g_SgCameraRef[1] = 0.0f;
        g_SgCameraRef[2] = 0.0f;
    }
    p = Sg_GetPlayer();
    if (p != 0) {
        Ch_GetFieldMode(p);
    }
    g_SgCameraRef[1] -= 10.0f;
    g_SgCameraRef[0] += g_SgCameraRefOffset[0];
    g_SgCameraRef[1] += g_SgCameraRefOffset[1];
    g_SgCameraRef[2] += g_SgCameraRefOffset[2];
    if (g_SgCameraAngle[0] > 3.141592f / 2.0f) {
        g_SgCameraAngle[0] = 3.141592f / 2.0f;
    }
    if (g_SgCameraAngle[0] < -3.141592f / 2.0f) {
        g_SgCameraAngle[0] = -3.141592f / 2.0f;
    }
    if (g_SgCameraDistance < 1.0f) {
        g_SgCameraDistance = 1.0f;
    }
    v[1] = (float)sin((double)g_SgCameraAngle[0]);
    c = (float)cos((double)g_SgCameraAngle[0]);
    v[0] = (float)(sin((double)g_SgCameraAngle[1]) * (double)c);
    v[2] = (float)(cos((double)g_SgCameraAngle[1]) * (double)c);
    v[0] *= -g_SgCameraDistance;
    v[1] *= -g_SgCameraDistance;
    v[2] *= -g_SgCameraDistance;
    g_SgCameraPos[0] = g_SgCameraRef[0] + v[0];
    g_SgCameraPos[1] = g_SgCameraRef[1] + v[1];
    g_SgCameraPos[2] = g_SgCameraRef[2] + v[2];
    Sg_CalcCameraMatrix();
}

#ifndef FFX_PARTIAL_EE
/* Homogeneous camera vectors. Sg_ControlCamera uses pitch and yaw in radians. */
float g_SgCameraPos[4] PAL_DATA("sg_camera_pos") = { 0.0f, -200.0f, -900.0f, 1.0f };
float g_SgCameraRef[4] PAL_DATA("sg_camera_ref") = { 0.0f, 0.0f, 0.0f, 1.0f };
float g_SgCameraRefOffset[4] PAL_DATA("sg_camera_offset") = { 0.0f, 0.0f, 0.0f, 1.0f };
float g_SgCameraAngle[2] PAL_DATA("sg_camera_angle") = { 0.0f, -3.141592f / 2.0f };
s32 g_SgMouseCameraPitchStep PAL_DATA("sg_mouse_pitch") = 0;
#endif
