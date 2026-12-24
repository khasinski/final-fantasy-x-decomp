#include "particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09685
 * .text: 0x01B01778..0x01B02080 (11 functions).
 */
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
extern float g_window_view_depth;
extern float g_winclose_scale;
extern float g_window_view_pos[9][4];
extern float g_window_scale_yz;
extern float g_window_scale_x[9];
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern s32 g_window_visible[9];
extern s32 g_winclose_active[9];
extern float g_window_alpha[9];
extern float g_window_closing[9];
extern s32 g_winclose_frames_left[9];
extern char g_msg_drawstart_window[];
extern char g_msg_closestart_window[];
extern char g_msg_drawstart_winclose[];
extern char g_msg_drawend_window[];
extern char g_msg_drawend_winclose[];
extern char g_msg_s1_winclose_close[];
extern char g_msg_s1_window_close[];

extern void mtx_make_scale_uniform(float *, float);
extern int effect_debug_log(const char *, int);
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
        if (g_window_flags[i] == 1 && g_window_visible[i] == 0) {
            g_window_visible[i] = 1;
            g_window_alpha[i] = 1.0f;
            effect_debug_log(g_msg_drawstart_window, i);
        } else if (g_window_flags[i] == 0 && g_window_flags_prev[i] == 1) {
            effect_debug_log(g_msg_closestart_window, i);
            g_window_closing[i] = 1.0f;
            if (flag != 0) {
                g_winclose_active[i] = 1;
                effect_debug_log(g_msg_drawstart_winclose, i);
                g_winclose_frames_left[i] = 0x18;
            }
        }
        if (g_window_closing[i] == 1.0f) {
            g_window_alpha[i] -= 0.125f;
            clamp_f(&g_window_alpha[i], 0.0f, 1.0f);
            if (g_window_alpha[i] == 0.0f) {
                g_window_visible[i] = 0;
                effect_debug_log(g_msg_drawend_window, i);
                g_window_closing[i] = 0.0f;
            }
        }
        if (g_winclose_active[i] != 0) {
            if (--g_winclose_frames_left[i] == 0) {
                g_winclose_active[i] = 0;
                effect_debug_log(g_msg_drawend_winclose, i);
            }
        }
    }
}

void jecht_shot_winclose_part_start(Slot80 *o)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(o, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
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

    o->pose.scale[0] = g_winclose_scale;
    o->pose.scale[1] = g_winclose_scale;
    o->pose.scale[2] = g_winclose_scale;
    o->pose.scale[3] = 1.0f;
    MsCopyCameraMatrix(m0);
    sceVu0InversMatrix(m1, m0);
    sceVu0CopyMatrix(m3, m1);
    g_window_view_pos[idx][2] = g_window_view_depth;
    sceVu0ApplyMatrix(v1, m3[0], g_window_view_pos[idx]);
    sceVu0AddVector(m3[3], m3[3], v1);
    mtx_make_scale_uniform(m2, g_winclose_scale);
    sceVu0MulMatrix(m3, m3, m2);
    sceVu0CopyMatrix(g_pppWorldMatrix, m3);
    func_01B04080(g_pppWorldMatrix, 50.0f);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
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
        if (g_winclose_active[i] != 0) {
            if (g_winclose_frames_left[i] == 0x17) {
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

    effect_debug_log(g_msg_s1_winclose_close, g_effect_frame);
    for (i = 0; i < 9; i++) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppAllFreePObject(&o[i]);
    }
    return 1;
}

void jecht_shot_window_part_start(Slot80 *o)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(o, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 1), 1);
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

    o->pose.scale[0] = g_window_scale_x[idx];
    o->pose.scale[1] = g_window_scale_yz;
    o->pose.scale[2] = g_window_scale_yz;
    o->pose.scale[3] = 1.0f;
    MsCopyCameraMatrix(m0);
    sceVu0InversMatrix(m1, m0);
    sceVu0CopyMatrix(m3, m1);
    g_window_view_pos[idx][2] = g_window_view_depth;
    sceVu0ApplyMatrix(v1, m3[0], g_window_view_pos[idx]);
    sceVu0AddVector(m3[3], m3[3], v1);
    mtx_make_scale_uniform(m2, g_window_scale_yz);
    m2[0] = g_window_scale_x[idx];
    sceVu0MulMatrix(m3, m3, m2);
    sceVu0CopyMatrix(g_pppWorldMatrix, m3);
    func_01B04080(g_pppWorldMatrix, 50.0f);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    o->scale[3] = (s16)(alpha * 4096.0f);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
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
        if (g_window_visible[i] != 0) {
            jecht_shot_window_part_draw(i, &o[i], g_window_alpha[i]);
        }
    }
    return 1;
}

int jecht_shot_window_close(Slot80 *o)
{
    int i;

    effect_debug_log(g_msg_s1_window_close, g_effect_frame);
    for (i = 0; i < 9; i++) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppAllFreePObject(&o[i]);
    }
    return 1;
}
