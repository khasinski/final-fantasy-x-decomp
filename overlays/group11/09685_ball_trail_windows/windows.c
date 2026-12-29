#include "shared/particle/particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09685
 * .text: 0x01B01778..0x01B02080 (11 functions).
 */
#include "shared/particle/particle_slot_pose.h"
#include "shared/particle/particle_resource_bindings.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"
#include "window_timeline.h"
extern float g_window_view_depth;
extern float g_winclose_scale;
extern float g_window_view_pos[WINDOW_COUNT][4];
extern float g_window_scale_yz;
extern float g_window_scale_x[WINDOW_COUNT];
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern s32 g_window_visible[WINDOW_COUNT];
extern s32 g_winclose_active[WINDOW_COUNT];
extern float g_window_alpha[WINDOW_COUNT];
extern float g_window_closing[WINDOW_COUNT];
extern s32 g_winclose_frames_left[WINDOW_COUNT];
extern char g_msg_drawstart_window[];
extern char g_msg_closestart_window[];
extern char g_msg_drawstart_winclose[];
extern char g_msg_drawend_window[];
extern char g_msg_drawend_winclose[];
extern char g_msg_s1_winclose_close[];
extern char g_msg_s1_window_close[];

extern void mtx_make_scale_uniform(float *, float);
extern int effect_debug_log(const char *, ...);
/* Empty in the retail game; it stands behind effect_debug_draw_axis_cross and takes a matrix and a length. */
extern void effect_debug_draw_matrix_axes(void *, float);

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

static inline void clamp_f(float *value, float lo, float hi)
{
    *value = clamp_val(*value, lo, hi);
}

void jecht_shot_windows_state_update(int showClosing)
{
    int i;

    for (i = 0; i < WINDOW_COUNT; i++) {
        if (g_window_flags[i] == 1 && g_window_visible[i] == 0) {
            g_window_visible[i] = 1;
            g_window_alpha[i] = 1.0f;
            effect_debug_log(g_msg_drawstart_window, i);
        } else if (g_window_flags[i] == 0 && g_window_flags_prev[i] == 1) {
            effect_debug_log(g_msg_closestart_window, i);
            g_window_closing[i] = 1.0f;
            if (showClosing != 0) {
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

void jecht_shot_winclose_part_start(Slot80 *slot)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(slot, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    particle_pose_set(slot, 0.0f, 0.0f, 0.0f, 1.0f);
}

void jecht_shot_winclose_part_draw(int index, Slot80 *slot)
{
    float camera[16];
    float cameraInverse[16];
    float scaling[16];
    float world[4][4];
    float offset[4];

    slot->pose.scale[0] = g_winclose_scale;
    slot->pose.scale[1] = g_winclose_scale;
    slot->pose.scale[2] = g_winclose_scale;
    slot->pose.scale[3] = 1.0f;
    MsCopyCameraMatrix(camera);
    sceVu0InversMatrix(cameraInverse, camera);
    sceVu0CopyMatrix(world, cameraInverse);
    g_window_view_pos[index][2] = g_window_view_depth;
    sceVu0ApplyMatrix(offset, world[0], g_window_view_pos[index]);
    sceVu0AddVector(world[3], world[3], offset);
    mtx_make_scale_uniform(scaling, g_winclose_scale);
    sceVu0MulMatrix(world, world, scaling);
    sceVu0CopyMatrix(g_pppWorldMatrix, world);
    effect_debug_draw_matrix_axes(g_pppWorldMatrix, 50.0f);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppRunPart(slot, PARTICLE_STEP_CALLBACKS);
}

void jecht_shot_winclose_init(Slot80 *slots)
{
    int i;

    for (i = 0; i < WINDOW_COUNT; i++) {
        jecht_shot_winclose_part_start(&slots[i]);
    }
}

int jecht_shot_winclose_update(Slot80 *slots)
{
    int i;

    for (i = 0; i < WINDOW_COUNT; i++) {
        if (g_winclose_active[i] != 0) {
            if (g_winclose_frames_left[i] == 0x17) {
                jecht_shot_winclose_part_start(&slots[i]);
            }
            jecht_shot_winclose_part_draw(i, &slots[i]);
        }
    }
    return 1;
}

int jecht_shot_winclose_close(Slot80 *slots)
{
    int i;

    effect_debug_log(g_msg_s1_winclose_close, g_effect_frame);
    for (i = 0; i < WINDOW_COUNT; i++) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppAllFreePObject(&slots[i]);
    }
    return 1;
}

void jecht_shot_window_part_start(Slot80 *slot)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(slot, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 1), 1);
    particle_pose_set(slot, 0.0f, 0.0f, 0.0f, 1.0f);
}

void jecht_shot_window_part_draw(int index, Slot80 *slot, float alpha)
{
    float camera[16];
    float cameraInverse[16];
    float scaling[16];
    float world[4][4];
    float offset[4];

    slot->pose.scale[0] = g_window_scale_x[index];
    slot->pose.scale[1] = g_window_scale_yz;
    slot->pose.scale[2] = g_window_scale_yz;
    slot->pose.scale[3] = 1.0f;
    MsCopyCameraMatrix(camera);
    sceVu0InversMatrix(cameraInverse, camera);
    sceVu0CopyMatrix(world, cameraInverse);
    g_window_view_pos[index][2] = g_window_view_depth;
    sceVu0ApplyMatrix(offset, world[0], g_window_view_pos[index]);
    sceVu0AddVector(world[3], world[3], offset);
    mtx_make_scale_uniform(scaling, g_window_scale_yz);
    scaling[0] = g_window_scale_x[index];
    sceVu0MulMatrix(world, world, scaling);
    sceVu0CopyMatrix(g_pppWorldMatrix, world);
    effect_debug_draw_matrix_axes(g_pppWorldMatrix, 50.0f);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    slot->scale[3] = (s16)(alpha * 4096.0f);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppRunPart(slot, PARTICLE_STEP_CALLBACKS);
}

void jecht_shot_window_init(Slot80 *slots)
{
    int i;

    for (i = 0; i < WINDOW_COUNT; i++) {
        jecht_shot_window_part_start(&slots[i]);
    }
}

int jecht_shot_window_update(Slot80 *slots)
{
    int i;

    for (i = 0; i < WINDOW_COUNT; i++) {
        if (g_window_visible[i] != 0) {
            jecht_shot_window_part_draw(i, &slots[i], g_window_alpha[i]);
        }
    }
    return 1;
}

int jecht_shot_window_close(Slot80 *slots)
{
    int i;

    effect_debug_log(g_msg_s1_window_close, g_effect_frame);
    for (i = 0; i < WINDOW_COUNT; i++) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppAllFreePObject(&slots[i]);
    }
    return 1;
}
