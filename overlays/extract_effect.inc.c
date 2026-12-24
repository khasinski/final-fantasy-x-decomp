/* The effect of Extract Power, Mana, Speed and Ability (09744 to 09747): the target flashes and one particle plays on it.
 * The includer defines EXTRACT_INIT, EXTRACT_UPDATE, EXTRACT_DRAW and EXTRACT_PART (index of the particle). */
#include "particle_runtime.h"
#include "ffx/particle_step.h"
#include "oef_overlay.h"

extern T6_PrOps g_particle_prop_ops[];
extern int g_cue_done;
extern int g_ready_sent;
extern int g_motion_ready;
extern int g_effect_id;
extern void *g_extract_sound_cue;
extern Slot80 g_extract_part;
extern HeapMgr g_particle_heap_mgr;
extern u8 g_particle_heap_mem[];
extern u8 g_ppp_packet_mem[];
extern int g_effect_frame;
extern int g_caster_id;
extern int g_target_id;
extern struct Chr *g_caster_chr;
extern struct Chr *g_target_chr;
extern void *g_target_hsv_palette;
extern HeapCfg g_particle_cfg_data;
extern u8 g_effect_oef2_data[];

void extract_cue_resources(void *res)
{
    void **p = &g_extract_sound_cue;

    op_oef2_set2(res);
    op_oef2_tex_clut_cue_multi(res, 0, 1000, 0x100);
    op_oef2_sound_cue_multi(res, 0, 1000, 0x100);
    *p = op_oef2_a_get(res, 6, 0);
}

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

int EXTRACT_INIT(int eff_id)
{
    int targetCount;
    int size;
    void **p30 = &g_target_hsv_palette;

    g_effect_id = eff_id;
    g_caster_id = MsGetEff2Chr(eff_id);
    g_target_id = *MsGetTargetList(g_effect_id, &targetCount);
    g_caster_chr = MsGetChrHandle(g_caster_id);
    g_target_chr = MsGetChrHandle(g_target_id);
    g_effect_frame = -1;
    extract_cue_resources(g_effect_oef2_data);
    _pppInitData(&g_particle_cfg_data, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, &g_particle_cfg_data, g_particle_heap_mem, 0x100000);
    particle_slot_start_transform(&g_extract_part, EXTRACT_PART, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.04f, 0.04f, 0.04f);
    Ch_OptposGet(g_target_chr, 16, &g_extract_part.pose.position.x);
    g_extract_part.pose.position.w = 1.0f;
    Ch_ClutCreate(g_target_chr);
    size = op_chara_hsv_size_get(g_target_chr);
    *p30 = pppMemAlloc(&g_particle_heap_mgr.main, &g_particle_heap_mgr.sub, size + 0x400);
    op_chara_hsv_make(g_target_chr, *p30);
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

void chr_hsv_fade_step(void *chr, void *buf, int frame, int start, int len, int v0, int v1)
{
    int val;

    frame -= start;
    if (frame > 0 && frame <= len) {
        val = ((v1 - v0) * frame) / len + v0;
        op_chara_hsv(chr, buf, 0, -val, val, 0);
    }
}

int EXTRACT_UPDATE(void)
{
    if (g_cue_done == 0) {
        if (op_et_cue_busy_check(g_effect_id) != 0) {
            return 0;
        }
        g_cue_done++;
    }
    if (g_ready_sent == 0) {
        g_ready_sent = 1;
        MsEffectReady(g_effect_id, 1);
    }
    if (g_motion_ready == 0) {
        if (MsEffectMotionLevel(g_effect_id) <= 0) {
            return 0;
        }
        g_motion_ready++;
    }
    if (g_effect_frame < 0) {
        if ((MsGetChrMotionSignal(g_effect_id) & 1) == 0) {
            return 0;
        }
#ifdef EXTRACT_SOUND_FIRST /* 09744 */
        op_oef2_se_on(g_extract_sound_cue, 64, 256);
#endif
        MsSetDamage(g_effect_id, -5, 0);
        g_effect_frame = 0;
#ifndef EXTRACT_SOUND_FIRST
        op_oef2_se_on(g_extract_sound_cue, 64, 256);
#endif
    }
    op_chara_hsv_make(g_target_chr, g_target_hsv_palette);
    chr_hsv_fade_step(g_target_chr, g_target_hsv_palette, g_effect_frame, 0, 15, 0, 64);
    chr_hsv_fade_step(g_target_chr, g_target_hsv_palette, g_effect_frame, 15, 30, 64, 0);
    return 0;
}

int EXTRACT_DRAW(void)
{
    if (g_motion_ready == 0) {
        return 0;
    }
#ifdef EXTRACT_DRAW_WAITS /* 09744, 09745 */
    if (g_effect_frame < 0) {
        return 0;
    }
#endif
    g_pppPacketPtr = g_ppp_packet_mem;
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    particle_slot_update_active(&g_extract_part);
    if (g_extract_part.slotIndex == 0) {
        Ch_ClutDispose(g_target_chr);
        MsEffectTerminate(g_effect_id);
    }
    g_effect_frame++;
    return 0;
}

int effect_callback3c_stub(void)
{
    return 0;
}

void effect_optional_callbacks_stub(void)
{
}
