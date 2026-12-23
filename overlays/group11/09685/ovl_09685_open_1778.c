#include "particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09685
 * .text: 0x01B01778..0x01B02080 (11 functions).
 */
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
extern float D_01B00380;
extern float D_01B00384;
extern float D_01B00390[9][4];
extern float D_01B00420;
extern float D_01B00428[9];
extern HeapCfg *D_01B00474;
extern HeapMgr D_01B00478;
extern s32 D_01B00ED0[9];
extern s32 D_01B00EF8[9];
extern float D_01B00F20[9];
extern float D_01B00F48[9];
extern s32 D_01B00F70[9];
extern char D_01B043F8[];
extern char D_01B04410[];
extern char D_01B04428[];
extern char D_01B04440[];
extern char D_01B04458[];
extern char D_01B04470[];
extern char D_01B04488[];

extern void mtx_make_scale_uniform(float *, float);
extern int func_01B02910(const char *, int);
extern void func_01B04080(void *, float);

static inline float clamp_val(float v, float lo, float hi)
{
    if (v < lo) {
        return lo;
    }
    if (v > hi) {
        return hi;
    }
    return v;
}

static inline void clamp_f(float *p, float lo, float hi)
{
    *p = clamp_val(*p, lo, hi);
}

void jecht_shot_windows_state_update(int flag)
{
    int i;

    for (i = 0; i < 9; i++) {
        if (D_01B00E80[i] == 1 && D_01B00ED0[i] == 0) {
            D_01B00ED0[i] = 1;
            D_01B00F20[i] = 1.0f;
            func_01B02910(D_01B043F8, i);
        } else if (D_01B00E80[i] == 0 && D_01B00EA8[i] == 1) {
            func_01B02910(D_01B04410, i);
            D_01B00F48[i] = 1.0f;
            if (flag != 0) {
                D_01B00EF8[i] = 1;
                func_01B02910(D_01B04428, i);
                D_01B00F70[i] = 0x18;
            }
        }
        if (D_01B00F48[i] == 1.0f) {
            D_01B00F20[i] -= 0.125f;
            clamp_f(&D_01B00F20[i], 0.0f, 1.0f);
            if (D_01B00F20[i] == 0.0f) {
                D_01B00ED0[i] = 0;
                func_01B02910(D_01B04440, i);
                D_01B00F48[i] = 0.0f;
            }
        }
        if (D_01B00EF8[i] != 0) {
            if (--D_01B00F70[i] == 0) {
                D_01B00EF8[i] = 0;
                func_01B02910(D_01B04458, i);
            }
        }
    }
}

void jecht_shot_winclose_part_start(Slot80 *o)
{
    g_PppCurrentHeapMgr = &D_01B00478;
    _pppStartPart(o, 0x1000, PARTICLE_PART(D_01B00474->parts, 0), 1);
    o->pose.position.x = 0.0f;
    o->pose.position.y = 0.0f;
    o->pose.position.z = 0.0f;
    o->pose.position.w = 1.0f;
    o->pose.angles[0] = 0;
    o->pose.angles[1] = 0;
    o->pose.angles[2] = 0;
    o->pose.angles[3] = 1;
    o->pose.scale[0] = 1.0f;
    o->pose.scale[1] = 1.0f;
    o->pose.scale[2] = 1.0f;
    o->pose.scale[3] = 1.0f;
}

void jecht_shot_winclose_part_draw(int idx, Slot80 *o)
{
    float m0[16];
    float m1[16];
    float m2[16];
    float m3[4][4];
    float v1[4];

    o->pose.scale[0] = D_01B00384;
    o->pose.scale[1] = D_01B00384;
    o->pose.scale[2] = D_01B00384;
    o->pose.scale[3] = 1.0f;
    MsCopyCameraMatrix(m0);
    sceVu0InversMatrix(m1, m0);
    sceVu0CopyMatrix(m3, m1);
    D_01B00390[idx][2] = D_01B00380;
    sceVu0ApplyMatrix(v1, m3[0], D_01B00390[idx]);
    sceVu0AddVector(m3[3], m3[3], v1);
    mtx_make_scale_uniform(m2, D_01B00384);
    sceVu0MulMatrix(m3, m3, m2);
    sceVu0CopyMatrix(g_pppWorldMatrix, m3);
    func_01B04080(g_pppWorldMatrix, 50.0f);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00478;
    _pppRunPart(o, PARTICLE_STEP_CALLBACKS);
}

void jecht_shot_winclose_init(Slot80 *o)
{
    int i;

    for (i = 0; i < 9; i++) {
        jecht_shot_winclose_part_start(&o[i]);
    }
}

int jecht_shot_winclose_update(Slot80 *o)
{
    int i;

    for (i = 0; i < 9; i++) {
        if (D_01B00EF8[i] != 0) {
            if (D_01B00F70[i] == 0x17) {
                jecht_shot_winclose_part_start(&o[i]);
            }
            jecht_shot_winclose_part_draw(i, &o[i]);
        }
    }
    return 1;
}

int jecht_shot_winclose_close(Slot80 *o)
{
    int i;

    func_01B02910(D_01B04470, D_01B00E70);
    for (i = 0; i < 9; i++) {
        g_PppCurrentHeapMgr = &D_01B00478;
        _pppAllFreePObject(&o[i]);
    }
    return 1;
}

void jecht_shot_window_part_start(Slot80 *o)
{
    g_PppCurrentHeapMgr = &D_01B00478;
    _pppStartPart(o, 0x1000, PARTICLE_PART(D_01B00474->parts, 1), 1);
    o->pose.position.x = 0.0f;
    o->pose.position.y = 0.0f;
    o->pose.position.z = 0.0f;
    o->pose.position.w = 1.0f;
    o->pose.angles[0] = 0;
    o->pose.angles[1] = 0;
    o->pose.angles[2] = 0;
    o->pose.angles[3] = 1;
    o->pose.scale[0] = 1.0f;
    o->pose.scale[1] = 1.0f;
    o->pose.scale[2] = 1.0f;
    o->pose.scale[3] = 1.0f;
}

void jecht_shot_window_part_draw(int idx, Slot80 *o, float alpha)
{
    float m0[16];
    float m1[16];
    float m2[16];
    float m3[4][4];
    float v1[4];

    o->pose.scale[0] = D_01B00428[idx];
    o->pose.scale[1] = D_01B00420;
    o->pose.scale[2] = D_01B00420;
    o->pose.scale[3] = 1.0f;
    MsCopyCameraMatrix(m0);
    sceVu0InversMatrix(m1, m0);
    sceVu0CopyMatrix(m3, m1);
    D_01B00390[idx][2] = D_01B00380;
    sceVu0ApplyMatrix(v1, m3[0], D_01B00390[idx]);
    sceVu0AddVector(m3[3], m3[3], v1);
    mtx_make_scale_uniform(m2, D_01B00420);
    m2[0] = D_01B00428[idx];
    sceVu0MulMatrix(m3, m3, m2);
    sceVu0CopyMatrix(g_pppWorldMatrix, m3);
    func_01B04080(g_pppWorldMatrix, 50.0f);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    o->scale[3] = (s16)(alpha * 4096.0f);
    g_PppCurrentHeapMgr = &D_01B00478;
    _pppRunPart(o, PARTICLE_STEP_CALLBACKS);
}

void jecht_shot_window_init(Slot80 *o)
{
    int i;

    for (i = 0; i < 9; i++) {
        jecht_shot_window_part_start(&o[i]);
    }
}

int jecht_shot_window_update(Slot80 *o)
{
    int i;

    for (i = 0; i < 9; i++) {
        if (D_01B00ED0[i] != 0) {
            jecht_shot_window_part_draw(i, &o[i], D_01B00F20[i]);
        }
    }
    return 1;
}

int jecht_shot_window_close(Slot80 *o)
{
    int i;

    func_01B02910(D_01B04488, D_01B00E70);
    for (i = 0; i < 9; i++) {
        g_PppCurrentHeapMgr = &D_01B00478;
        _pppAllFreePObject(&o[i]);
    }
    return 1;
}
