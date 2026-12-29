/* Effect 09242 (Self-Destruct): the caster rushes into the first target and blows up. The step function moves the
 * caster there along a sine curve, freezes it and tints it red, then hides it, plays the explosion sound and deals
 * the damage of the command. The update function draws the explosion particles and a screen flash, and ends the
 * effect when the particles are finished. */
#include "shared/particle/particle_resource_bindings.h"
#include "ffx/particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09242
 * Load base: 0x01B00000, .text: 0x01B00508..0x01B00CA8 (1952 bytes, 9 functions)
 */
#include "shared/battle/oef_overlay.h"

extern T6_PrOps g_particle_prop_ops[];
extern int g_cue_done;
extern int g_ready_sent;
extern int g_motion_ready;
extern void *g_sound_cue_0;
extern int g_effect_id;
extern Slot80 g_effect_part;
extern u8 g_effect_part_pos[];
extern HeapMgr g_particle_heap_mgr;
extern u8 g_particle_heap_mem[];
extern u8 g_ppp_packet_mem[];
extern int g_effect_frame;
extern int g_caster_id;
extern int g_target_id;
extern struct Chr *g_caster_chr;
extern struct Chr *g_target_chr;
extern float g_caster_start_pos[4];
extern float g_approach_end_pos[4];
extern HeapCfg g_particle_cfg_data;
extern Oef2Hdr g_tex_se_oef2_data;

void self_destruct_load_resources(Oef2Hdr *res)
{
    int i;

    op_oef2_set2(res);
    for (i = 0; i < res->cnt[2]; i++) {
        op_oef2_texture_load(op_oef2_a_get(res, OEF2_TABLE_TEXTURES, i), 1);
    }
    for (i = 0; i < res->cnt[3]; i++) {
        op_oef2_clut_load(op_oef2_a_get(res, OEF2_TABLE_CLUTS, i), 1);
    }
    op_oef2_sound_cue_multi(res, 0, 1000, 0x100);
    g_sound_cue_0 = op_oef2_a_get(res, OEF2_TABLE_SOUNDS, 0);
}

int self_destruct_init(int eff_id)
{
    float dir[4];
    float ofs[4];
    int targetCount;
    float width;

    g_effect_id = eff_id;
    g_caster_id = MsGetEff2Chr(eff_id);
    g_target_id = *MsGetTargetList(g_effect_id, &targetCount);
    g_caster_chr = MsGetChrHandle(g_caster_id);
    g_target_chr = MsGetChrHandle(g_target_id);
    MsGetChrPos(g_target_id, g_approach_end_pos);
    MsGetChrPos(g_caster_id, g_caster_start_pos);
    sceVu0SubVector(dir, g_caster_start_pos, g_approach_end_pos);
    sceVu0Normalize(dir, dir);
    width = MsGetChrWidth(g_caster_id);
    sceVu0ScaleVector(ofs, dir, width);
    g_approach_end_pos[0] += ofs[0];
    g_approach_end_pos[1] += ofs[1] + MsGetChrHeight(g_target_id) * 0.5f;
    g_approach_end_pos[2] += ofs[2];
    g_effect_frame = 16;
    self_destruct_load_resources(&g_tex_se_oef2_data);
    _pppInitData(&g_particle_cfg_data, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, &g_particle_cfg_data, g_particle_heap_mem, 0x100000);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(&g_effect_part, 0x1000, PARTICLE_PART(g_particle_cfg_data.parts, 0), 1);
    g_effect_part.pose.angles[0] = 0;
    g_effect_part.pose.angles[1] = 0;
    g_effect_part.pose.angles[2] = 0;
    g_effect_part.pose.angles[3] = 1;
    g_effect_part.pose.scale[0] = 0.8f;
    g_effect_part.pose.scale[1] = 0.8f;
    g_effect_part.pose.scale[2] = 0.8f;
    g_effect_part.pose.scale[3] = 0.8f;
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

void self_destruct_draw_flash(int frame, int in_frames, int out_frames, u32 color, u32 max_alpha)
{
    u32 alpha;

    if (frame <= in_frames) {
        alpha = (frame * max_alpha) / in_frames;
    } else {
        frame -= in_frames;
        if (frame >= out_frames) {
            return;
        }
        alpha = max_alpha - (frame * max_alpha + max_alpha) / (out_frames + 1);
    }
    g_pppPacketPtr = op_flash_ot(g_pppPacketPtr, color | (alpha << 24), 72, 0);
}

int self_destruct_ready_and_motion_step(void)
{
    float pos[4];
    int t;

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
    if (Sg_GetCurExecFrames() == 0) {
        g_pppUpdatePaused = 1;
    } else {
        g_pppUpdatePaused = 0;
    }
    if (g_effect_frame == 16) {
        MsEffectSetMotion(g_caster_id, 176);
    }
    t = g_effect_frame - 30;
    if (t == 0) {
        Ch_EnBodyHit(g_caster_chr, 0);
        Ch_EnBodyHit(g_target_chr, 0);
        MsEffectSetMotion(g_caster_id, 177);
    }
    if ((u32)t < 39) {
        float ratio = (eff_sin_t[(((u32)((t << 15) / 38 + 0x4000) >> 4) & 0xFFF)] + 1.0) * 0.5;

        sceVu0InterVector(pos, g_caster_start_pos, g_approach_end_pos, ratio);
        MsSetChrPos(g_caster_id, pos);
        if (t == 38) {
            Ch_SetMotionSpeed(g_caster_chr, 0);
            Ch_ElemGetPos(g_caster_chr, 36, 0, (struct Vec4 *)g_effect_part_pos);
            Ch_SetShadeCol(g_caster_chr, 1.0f, 0.5f, 0.5f, 15);
        }
    } else if (g_effect_frame == 85) {
        op_oef2_se_on(g_sound_cue_0, 64, 256);
        Ch_SetHideEffect(g_caster_chr, 1);
        MsSetDamage(g_effect_id, -5, 0);
    }
    return 0;
}

int self_destruct_update(void)
{
    int t = g_effect_frame - 83;

    if (g_motion_ready == 0) {
        return 0;
    }
    if (t >= 0) {
        BindParticleResources(&g_particle_heap_mgr, &g_particle_cfg_data);
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        MsCopyScreenMatrix(g_pppScreenMatrix);
        MsCopyCameraMatrix(g_pppCameraMatrix);
        pppSetMatrix(&g_effect_part);
        sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
        sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        g_pppPacketPtr = g_ppp_packet_mem;
        if (_pppRunPart(&g_effect_part, PARTICLE_STEP_CALLBACKS) != 0) {
            Ch_EnBodyHit(g_caster_chr, 1);
            Ch_EnBodyHit(g_target_chr, 1);
            Ch_SetMotionSpeed(g_caster_chr, 256);
            Ch_SetShadeCol(g_caster_chr, 1.0f, 1.0f, 1.0f, 0);
            MsEffectEndMotion(g_caster_id, 1);
            MsEffectTerminate(g_effect_id);
        }
        self_destruct_draw_flash(t, 5, 10, 0x808080, 128);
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
