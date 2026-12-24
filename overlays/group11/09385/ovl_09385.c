/* Effect 09385: particles for a scene with character 7 and the first monster (character 20); no command uses it. The
 * event script switches between four stages with the Atel effect flags 1 to 4: a particle at a fixed place, particles
 * at the body of character 7, one between character 7 and two bones of the monster, and one on the monster. The
 * effect ends itself 50 frames into the last stage. */
#include "particle_runtime.h"
#include "ffx/particle_step.h"
#include "ffx/types.h"
#include "ffx/script_slot.h"
/* EE Battle-Effect Overlay: group 0x11, file 09385
 * Load base: 0x01B00000, .text: 0x01B00698..0x01B01220 (11 functions)
 */
#include "oef_overlay.h"
#include "vu0.h"
#include "vu0_overlay.h"

void sceVu0ApplyMatrix(void *dst, const void *matrix, const void *src);

extern T6_PrOps g_particle_prop_ops[];
extern int g_cue_done;
extern int g_ready_sent;
extern int g_motion_ready;
extern PartCallback g_part_callbacks[];
extern Vec4 g_seymour_lower_part_offset;
extern Vec4 g_flag3_part_offset;
extern Vec4 g_flag4_part_offset;
extern Vec4 g_seymour_upper_part_offset;
extern int g_effect_id;
extern Slot80 g_flag1_part;
extern Slot80 g_seymour_root_part;
extern Slot80 g_seymour_lower_part;
extern Slot80 g_seymour_upper_part;
extern Slot80 g_flag3_part;
extern Slot80 g_flag4_part;
extern HeapMgr g_particle_heap_mgr;
extern int g_effect_frame;
extern void *g_seymour_chr;
extern void *g_monster1_chr;
extern int g_flag1_frame;
extern int g_flag2_frame;
extern int g_flag3_frame;
extern int g_flag4_frame;
extern int g_flag1_started;
extern int g_flag2_started;
extern int g_flag3_started;
extern int g_flag4_started;
extern float g_flag3_part_inv_mtx[16];
extern HeapCfg g_particle_cfg_data;
extern u8 g_particle_heap_mem[];
extern u8 g_effect_oef2_data[];
extern u8 g_ppp_packet_mem[];

struct Chr;
struct Vec4;
void Ch_GetPos(void *chr, float *x, float *y, float *z);
void pppGetRotMatrixY(float *mtx, u32 angle);
#define ROW_SCALE(row, f, ki) \
    OVL_SCALE_XYZ_VF9(row, f, ki)

void particle_slot_start_transform(Slot80 *o, int id,
    float x, float y, float z, float rx, float ry, float rz,
    float sx, float sy, float sz)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(o, 0x1000, PARTICLE_PART(g_particle_cfg_data.parts, id), 1);
    o->pose.angles[0] = (int)rx;
    o->pose.angles[1] = (int)ry;
    o->pose.position.x = x;
    o->pose.angles[2] = (int)rz;
    o->pose.position.y = y;
    o->pose.position.z = z;
    o->pose.scale[0] = sx;
    o->pose.scale[1] = sy;
    o->pose.scale[2] = sz;
    o->pose.position.w = 1.0f;
    o->slotIndex = 1;
    o->pose.angles[3] = 1;
    o->pose.scale[3] = 1.0f;
}

void particle_slot_update_active(Slot80 *o)
{
    if (o->slotIndex != 0) {
        pppSetMatrix(o);
        sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
        sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        if (_pppRunPart(o, PARTICLE_STEP_CALLBACKS) != 0) {
            o->slotIndex = 0;
        }
    }
}

void oef2_cue_tex_and_sound_100(void *res)
{
    op_oef2_set2(res);
    op_oef2_tex_clut_cue_multi(res, 0, 1000, 0x100);
    op_oef2_sound_cue_multi(res, 0, 1000, 0x100);
}

int gagazet_seymour_init(int eff_id)
{
    g_effect_id = eff_id;
    pppEffectInitStub();
    g_seymour_chr = AtelGetCharHandleFromBindPC2(7);
    g_monster1_chr = AtelGetCharHandleFromBindPC2(20);
    oef2_cue_tex_and_sound_100(g_effect_oef2_data);
    g_effect_frame = g_flag1_frame = g_flag2_frame = g_flag3_frame = g_flag1_started = g_flag2_started = g_flag3_started = 0;
    return 0;
}

int effect_release_stub(void)
{
    return 0;
}

int effect_callback08_stub(void)
{
    return 0;
}

int gagazet_seymour_ready_poll(void)
{
    u8 pad[0x50]; /* DEBT(PADDING): needed to preserve 0x60 stack frame (6-insn diff without it) */

    if (g_cue_done == 0) {
        if (op_et_cue_busy_check(g_effect_id) != 0) {
            return 0;
        }
        g_cue_done++;
    }
    if (g_ready_sent == 0) {
        g_ready_sent = 1;
        MsEffectReady(g_effect_id, 0);
    }
    if (g_motion_ready == 0) {
        if (MsEffectMotionLevel(g_effect_id) <= 0) {
            return 0;
        }
        g_motion_ready++;
    }
    return 0;
}

void gagazet_seymour_midpoint_cb(struct ScriptWork *obj, void *context)
{
    float a[4];
    float b[4];
    float *out = (float *)obj->data;

    Ch_ElemGetPos(g_monster1_chr, 19, 0, (struct Vec4 *)a);
    Ch_ElemGetPos(g_monster1_chr, 35, 0, (struct Vec4 *)b);
    a[0] = (a[0] + b[0]) * 0.5f;
    a[1] = (a[1] + b[1]) * 0.5f;
    a[2] = (a[2] + b[2]) * 0.5f;
    a[3] = 1.0f;
    sceVu0ApplyMatrix(out, g_flag3_part_inv_mtx, a);
}

int gagazet_seymour_update(void)
{
    if (g_motion_ready == 0) {
        return 0;
    }
    if (g_effect_frame == 0) {
        _pppInitData(&g_particle_cfg_data, g_particle_prop_ops);
        pppInitEnv(&g_particle_heap_mgr, &g_particle_cfg_data, g_particle_heap_mem, 0x80000);
    }
    if (Sg_GetCurExecFrames() == 0) {
        g_pppUpdatePaused = 1;
    } else {
        g_pppUpdatePaused = 0;
    }
    MsCopyScreenMatrix(g_pppScreenMatrix);
    EE_PROTO(int (*)(void *), MsCopyCameraMatrix)(g_pppCameraMatrix);
    g_pppPacketPtr = g_ppp_packet_mem;
    if (AtelGetEffectFlag(4)) {
        float a[4];
        float b[4];
        if (g_flag4_frame == 0 && g_flag4_started == 0) {
            particle_slot_start_transform(&g_flag4_part, 1, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.121998f, 0.121998f, 0.121998f);
            g_flag4_started = 1;
        }
        Ch_ElemGetPos(g_monster1_chr, 19, 0, (struct Vec4 *)a);
        Ch_ElemGetPos(g_monster1_chr, 35, 0, (struct Vec4 *)b);
        g_flag4_part.pose.position.x = (a[0] + b[0]) * 0.5f + g_flag4_part_offset.x;
        g_flag4_part.pose.position.y = (a[1] + b[1]) * 0.5f + g_flag4_part_offset.y;
        g_flag4_part.pose.position.z = (a[2] + b[2]) * 0.5f + g_flag4_part_offset.z;
        particle_slot_update_active(&g_flag4_part);
        particle_slot_update_active(&g_seymour_lower_part);
        if (g_pppUpdatePaused == 0) {
            g_flag4_frame++;
        }
    } else if (AtelGetEffectFlag(3)) {
        if (g_flag3_frame == 0 && g_flag3_started == 0) {
            particle_slot_start_transform(&g_flag3_part, 5, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.45f, 0.45f, 0.45f);
            g_part_callbacks[2] = gagazet_seymour_midpoint_cb;
            g_flag3_started = 1;
        }
        EE_PROTO(int (*)(struct Chr *, int, struct Vec4 *, struct Vec4 *), Ch_ElemGetPos)(g_seymour_chr, 35, 0, &g_seymour_lower_part.pose.position);
        g_seymour_lower_part.pose.position.x += g_seymour_lower_part_offset.x;
        g_seymour_lower_part.pose.position.y += g_seymour_lower_part_offset.y;
        g_seymour_lower_part.pose.position.z += g_seymour_lower_part_offset.z;
        EE_PROTO(int (*)(struct Chr *, int, struct Vec4 *, struct Vec4 *), Ch_ElemGetPos)(g_seymour_chr, 35, 0, &g_flag3_part.pose.position);
        g_flag3_part.pose.position.x += g_flag3_part_offset.x;
        g_flag3_part.pose.position.y += g_flag3_part_offset.y;
        g_flag3_part.pose.position.z += g_flag3_part_offset.z;
        pppGetRotMatrixY(g_flag3_part_inv_mtx, -g_flag3_part.pose.angles[1]);
        {
            float inv;
            int ki;
            inv = 1.0f / g_flag3_part.pose.scale[0];
            ROW_SCALE(&g_flag3_part_inv_mtx[0], inv, ki);
            g_flag3_part_inv_mtx[12] = -g_flag3_part.pose.position.x * inv;
            inv = 1.0f / g_flag3_part.pose.scale[1];
            ROW_SCALE(&g_flag3_part_inv_mtx[4], inv, ki);
            g_flag3_part_inv_mtx[13] = -g_flag3_part.pose.position.y * inv;
            inv = 1.0f / g_flag3_part.pose.scale[2];
            ROW_SCALE(&g_flag3_part_inv_mtx[8], inv, ki);
            g_flag3_part_inv_mtx[14] = -g_flag3_part.pose.position.z * inv;
        }
        pppCallObjectCallbacks(&g_flag3_part, g_part_callbacks, 0);
        particle_slot_update_active(&g_flag3_part);
        particle_slot_update_active(&g_seymour_lower_part);
        particle_slot_update_active(&g_seymour_root_part);
        if (g_pppUpdatePaused == 0) {
            g_flag3_frame++;
        }
    } else if (AtelGetEffectFlag(2)) {
        if (g_flag2_frame == 0 && g_flag2_started == 0) {
            particle_slot_start_transform(&g_seymour_root_part, 2, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.03f, 0.03f, 0.03f);
            Ch_GetPos(g_seymour_chr, &g_seymour_root_part.pose.position.x, &g_seymour_root_part.pose.position.y, &g_seymour_root_part.pose.position.z);
            particle_slot_start_transform(&g_seymour_lower_part, 3, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.03f, 0.03f, 0.03f);
            particle_slot_start_transform(&g_seymour_upper_part, 4, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.038f, 0.038f, 0.038f);
            g_flag2_started = 1;
        }
        if (g_flag2_frame >= 20) {
            particle_slot_update_active(&g_seymour_root_part);
        }
        if (g_flag2_frame >= 70) {
            EE_PROTO(int (*)(struct Chr *, int, struct Vec4 *, struct Vec4 *), Ch_ElemGetPos)(g_seymour_chr, 35, 0, &g_seymour_upper_part.pose.position);
            g_seymour_upper_part.pose.position.x += g_seymour_upper_part_offset.x;
            g_seymour_upper_part.pose.position.y += g_seymour_upper_part_offset.y;
            g_seymour_upper_part.pose.position.z += g_seymour_upper_part_offset.z;
            particle_slot_update_active(&g_seymour_upper_part);
        }
        if (g_flag2_frame >= 80) {
            EE_PROTO(int (*)(struct Chr *, int, struct Vec4 *, struct Vec4 *), Ch_ElemGetPos)(g_seymour_chr, 35, 0, &g_seymour_lower_part.pose.position);
            g_seymour_lower_part.pose.position.x += g_seymour_lower_part_offset.x;
            g_seymour_lower_part.pose.position.y += g_seymour_lower_part_offset.y;
            g_seymour_lower_part.pose.position.z += g_seymour_lower_part_offset.z;
            particle_slot_update_active(&g_seymour_lower_part);
        }
        particle_slot_update_active(&g_flag1_part);
        if (g_pppUpdatePaused == 0) {
            g_flag2_frame++;
        }
    } else if (AtelGetEffectFlag(1)) {
        if (g_flag1_frame == 0 && g_flag1_started == 0) {
            particle_slot_start_transform(&g_flag1_part, 0, -60.875988f, -10.102066f, -56.469658f, 0.0f, 0.0f, 0.0f, 0.073f, 0.073f, 0.073f);
            g_flag1_started = 1;
        }
        particle_slot_update_active(&g_flag1_part);
        if (g_pppUpdatePaused == 0) {
            g_flag1_frame++;
        }
    }
    if (g_flag4_frame == 50) {
        MsEffectTerminate(g_effect_id);
    }
    if (g_pppUpdatePaused == 0) {
        g_effect_frame++;
    }
    return 0;
}

int effect_callback3c_stub(void)
{
    return 0;
}

void effect_optional_callbacks_stub(void)
{
}
