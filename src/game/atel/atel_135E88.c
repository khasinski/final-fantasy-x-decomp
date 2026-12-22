/* tu_063 0x135e88-0x1365d0: low; ~Atel (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/atel_expansion.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"

extern float g_AtelSndActorCameraMatrix[16];
extern float g_AtelSndCameraMatrix[16];
void sceVu0InversMatrix(void *dst, void *src);

void AtelSetSndCameraPos(void)
{
    float mat[16];
    EvGameState *old;
    EvGameState *ctrl;

    MsCopyCameraMatrix(g_AtelSndCameraMatrix);
    g_AtelSndVu0MatrixKind = -1;
    old = AtelChangeCurrentCtrl(0);
    ctrl = AtelGetCurCtrlWork();
    if (ctrl->controlledActorId != 0xFFFF) {
        ActorState *st;

        sceVu0InversMatrix(mat, g_AtelSndCameraMatrix);
        st = AtelGetPosWorkAdrs(AtelGetBasicWork(ctrl->controlledActorId));
        mat[12] = st->x;
        mat[13] = st->y;
        mat[14] = st->z;
        sceVu0InversMatrix(g_AtelSndActorCameraMatrix, mat);
    } else {
        sceVu0CopyMatrix(g_AtelSndActorCameraMatrix, g_AtelSndCameraMatrix);
    }
    AtelSetCurrentCtrl(old);
}

void AtelClearCameraMatrixFlag(void) {
    g_AtelSndVu0MatrixKind = -1;
}

extern float Math_SegmentNearestT(void *p0, void *p1, void *p2);
extern s32 AtelGetEventActorType(s32 id);

extern u_long128 g_AtelSndZeroVec;

void Snd3dFootRequest(Snd3dWork *work, int b, int c)
{
    float v0[4];
    float v1[4];
    float v2[4];
    register Snd3dWork *w __asm__("$19") = work; /* DEBT(REG): retain the sound slot in s3 across actor and camera calls. */
    Snd3dParam *param;
    s32 flags;
    register float t __asm__("$f4"); /* DEBT(REG): gcc otherwise uses f1 for the interpolation factor. */
    float dist;
    float angle;
    float s;
    s32 vol;
    s32 pan;

    param = w->param;
    if (w->sep == 0 || param == 0) {
        return;
    }
    flags = param->flags;
    v0[3] = 1.0f;
    if (flags & ATEL_SOUND_LISTEN_AT_ACTOR) {
        if (g_AtelSndVu0MatrixKind != 1) {
            float *m = g_AtelSndActorCameraMatrix;
            __asm__ volatile("lqc2     $vf16, 0(%0)\n"
                             "lqc2     $vf17, 0x10(%0)\n"
                             "lqc2     $vf18, 0x20(%0)\n"
                             "lqc2     $vf19, 0x30(%0)"
                             :
                             : "r"(m)
                             : "memory");
        }
        g_AtelSndVu0MatrixKind = 1;
    } else {
        if (g_AtelSndVu0MatrixKind != 0) {
            float *m = g_AtelSndCameraMatrix;
            __asm__ volatile("lqc2     $vf16, 0(%0)\n"
                             "lqc2     $vf17, 0x10(%0)\n"
                             "lqc2     $vf18, 0x20(%0)\n"
                             "lqc2     $vf19, 0x30(%0)"
                             :
                             : "r"(m)
                             : "memory");
        }
        g_AtelSndVu0MatrixKind = 0;
    }
    if (flags & ATEL_SOUND_ACTOR) {
        u16 id = w->source.actorId;
        s32 kind;
        Atel_GetEventActorPos(id, &v0[0], &v0[1], &v0[2]);
        kind = AtelGetEventActorType(id);
        if (kind == 2 || kind == 5) {
            Atel_GetEventActorRot(id, &v1[0], &v1[1], &v1[2]);
            flags |= ATEL_SOUND_SEGMENT;
        }
    } else {
        float x = w->source.pos.start[0];
        float y = w->source.pos.start[1];
        float z = w->source.pos.start[2];
        v0[0] = x;
        v0[1] = y;
        v0[2] = z;
        if (flags & ATEL_SOUND_SEGMENT) {
            float x2 = w->source.pos.end[0];
            float y2 = w->source.pos.end[1];
            float z2 = w->source.pos.end[2];
            v1[0] = x2;
            v1[1] = y2;
            v1[2] = z2;
        }
    }
    __asm__ volatile("lqc2     $vf24, 0(%0)\n"
                     "vmulax.xyzw ACC, $vf16, $vf24x\n"
                     "vmadday.xyzw ACC, $vf17, $vf24y\n"
                     "vmaddaz.xyzw ACC, $vf18, $vf24z\n"
                     "vmaddw.xyzw $vf24, $vf19, $vf24w"
                     :
                     : "r"(v0)
                     : "memory");
    if (flags & ATEL_SOUND_SEGMENT) {
        v1[3] = 1.0f;
        __asm__ volatile("lqc2     $vf25, 0(%0)\n"
                         "vmulax.xyzw ACC, $vf16, $vf25x\n"
                         "vmadday.xyzw ACC, $vf17, $vf25y\n"
                         "vmaddaz.xyzw ACC, $vf18, $vf25z\n"
                         "vmaddw.xyzw $vf25, $vf19, $vf25w\n"
                         "sqc2     $vf24, 0(%1)\n"
                         "sqc2     $vf25, 0(%0)"
                         :
                         : "r"(v1), "r"(v0)
                         : "memory");
        t = Math_SegmentNearestT(&g_AtelSndZeroVec, v0, v1);
    } else {
        __asm__ volatile("vaddx.xyzw $vf25, $vf24, $vf0x");
        t = 0.0f;
    }
    __asm__ volatile("sqc2 $vf24, 0(%0)" : : "r"(v0) : "memory");
    v2[1] = t;
    v2[0] = 1.0f - t;
    __asm__ volatile("lqc2     $vf26, 0(%0)\n"
                     "vmulax.xyz ACC, $vf24, $vf26x\n"
                     "vmaddy.xyz $vf24, $vf25, $vf26y\n"
                     "sqc2     $vf24, 0(%1)"
                     :
                     : "r"(v2), "r"(v0)
                     : "memory");
    if (flags & ATEL_SOUND_DISTANCE_XZ) {
        __asm__ volatile("vmul.xyzw $vf26, $vf24, $vf24\n"
                         "vaddz.x  $vf26, $vf26, $vf26z\n"
                         "vsqrt    Q, $vf26x");
    } else {
        __asm__ volatile("vmul.xyzw $vf26, $vf24, $vf24\n"
                         "vaddy.x  $vf26, $vf26, $vf26y\n"
                         "vaddz.x  $vf26, $vf26, $vf26z\n"
                         "vsqrt    Q, $vf26x");
    }
    __asm__ volatile("vwaitq\n"
                     "vaddq.x  $vf26, $vf0, Q\n"
                     "sqc2     $vf26, 0(%0)"
                     :
                     : "r"(v2)
                     : "memory");
    dist = v2[0];
    angle = Math_Atan2XZ(0.0f, 0.0f, v0[2], v0[0]);
    if (angle > 1.5707963705062866f) {
        angle = 3.1415927410125732f - angle;
    }
    if (angle < -1.5707963705062866f) {
        angle = -3.1415927410125732f - angle;
    }
    if (dist <= param->panNear) {
        s = 0.0f;
    } else if (dist >= param->panFar || param->panFar == param->panNear) {
        s = 1.0f;
    } else {
        s = (dist - param->panNear) / (param->panFar - param->panNear);
        s = (s < 0.0f) ? 0.0f : ((s > 1.0f) ? 1.0f : s);
    }
    s *= param->panScale;
    angle *= s;
    {
        float min_d = param->volumeNear;
        if (dist < min_d) {
            vol = (s32)((float)param->nearVolume * g_AtelSnd3dVolumeTotalRatio);
        } else {
            float max_d = param->volumeFar;
            if (dist > max_d || max_d == min_d) {
                vol = (s32)((float)param->farVolume * g_AtelSnd3dVolumeTotalRatio);
            } else {
                float u = (dist - min_d) / (max_d - min_d);
                float d = g_AtelSnd3dVolumeTotalRatio;
                u = (float)param->nearVolume * (1.0f - u) + (float)param->farVolume * u;
                vol = (s32)(u * d);
                vol = (vol < 0) ? 0 : ((vol >= 0x80) ? 0x7F : vol);
            }
        }
    }
    pan = (s32)((angle + 3.1415927410125732f) * 127.0f / 6.2831854820251465f);
    pan = (pan < 0) ? 0 : ((pan > 127) ? 127 : pan);
    if (c <= 2) {
        vol = 0;
    }
    if (b == 0) {
        SndSepVolumeDirect(w->sep, vol);
        SndSepPanDirect(w->sep, pan);
        w->volume = vol;
    } else {
        SndSepPlay(w->sep, pan, vol);
        w->volume = vol;
    }
    w->pan = pan;
}

void AtelCalcSound(Snd3dWork *a, int b) {
    Snd3dFootRequest(a, b, 0x100);
}

void AtelSetSnd3dVolumeTotalRatio(float v) {
    g_AtelSnd3dVolumeTotalRatio = v;
}

void AtelSetSnd3dVolumeDiffRatio(float v) {
    g_AtelSnd3dVolumeDiffRatio = v;
}

/* DEBT(CAST): the loop compares EE addresses as signed words. */
void AtelExecSound(void)
{
    Snd3dWork *next;
    Snd3dWork *entry;
    float value;

    value = g_AtelSnd3dVolumeTotalRatio + g_AtelSnd3dVolumeDiffRatio;
    g_AtelSnd3dVolumeTotalRatio = value;
    if (value < 0.0f)
    {
        g_AtelSnd3dVolumeTotalRatio = 0.0f;
    }
    if (g_AtelSnd3dVolumeTotalRatio > 1.0f)
    {
        g_AtelSnd3dVolumeTotalRatio = 1.0f;
    }
    AtelSetSndCameraPos();
    next = g_AtelSnd3dWork;
    entry = g_AtelSnd3dWork;
    do
    {
        next++;
        Snd3dFootRequest(entry, 0, 0x100);
        entry = next;
    } while ((sptr)next < (sptr)(g_AtelSnd3dWork + ATEL_SOUND_SLOTS));
}

Snd3dWork *AtelGetSnd3dWork(s32 id) {
    s32 n;

    if (id >= 0) {
        if (id >= ATEL_SOUND_SLOTS) {
            n = ATEL_SOUND_SLOTS - 1;
        } else {
            n = id;
        }
    } else {
        n = 0;
    }
    return &g_AtelSnd3dWork[n];
}

void AtelClearSnd3dWork(int i)
{
    int idx;
    Snd3dWork *e;

    if (i >= 0) {
        if (i >= ATEL_SOUND_SLOTS) {
            idx = ATEL_SOUND_SLOTS - 1;
        } else {
            idx = i;
        }
    } else {
        idx = 0;
    }
    e = &g_AtelSnd3dWork[idx];
    e->sep = 0;
    e->param = 0;
    e->pan = 0;
    e->volume = 0;
}

void AtelClearSnd3dWorkAll(void) {
    int i;

    for (i = 0; i < ATEL_SOUND_SLOTS; i++) {
        AtelClearSnd3dWork(i);
    }
    g_AtelSnd3dVolumeTotalRatio = 0;
    g_AtelSnd3dVolumeDiffRatio = 0;
}


void AtelInitCalcSound(void)
{
    AtelClearSnd3dWorkAll();
    VU0_STORE_VF0(&g_AtelSndZeroVec);
}
