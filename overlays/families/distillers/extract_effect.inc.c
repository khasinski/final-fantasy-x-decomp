/* The effect of Extract Power, Mana, Speed and Ability (09744 to 09747): the target flashes and one particle plays on it.
 * The includer defines EXTRACT_INIT, EXTRACT_UPDATE, EXTRACT_DRAW and EXTRACT_PART (index of the particle). */
#include "shared/particle/particle_resource_bindings.h"
#include "shared/particle/particle_slot_pose.h"
#include "ffx/particle_step.h"
#include "shared/battle/oef_overlay.h"

extern T6_PrOps g_particle_prop_ops[];
extern int g_cue_done;
extern int g_ready_sent;
extern int g_motion_ready;
extern int g_effect_id;
extern void *g_extract_sound_cue;
#ifdef FFX_EFFECT_EARLY_EXTRACT
extern void *g_extract_sound_cue_alt;
#endif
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

void extract_cue_resources(void *oef2)
{
    void **soundCue = &g_extract_sound_cue;
#ifdef FFX_EFFECT_EARLY_EXTRACT
    void **altCue = &g_extract_sound_cue_alt;
#endif

    op_oef2_set2(oef2);
    op_oef2_tex_clut_cue_multi(oef2, 0, 1000, 0x100);
    op_oef2_sound_cue_multi(oef2, 0, 1000, 0x100);
    *soundCue = op_oef2_a_get(oef2, 6, 0);
#ifdef FFX_EFFECT_EARLY_EXTRACT
    *altCue = op_oef2_a_get(oef2, 6, 1);
#endif
}

void particle_slot_start_transform(Slot80 *slot, int part,
    float x, float y, float z, float rx, float ry, float rz,
    float sx, float sy, float sz)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(slot, 0x1000, PARTICLE_PART(g_particle_cfg_data.parts, part), 1);
    SetSlotTransform(slot, x, y, z, rx, ry, rz, sx, sy, sz);
}

void particle_slot_update_active(Slot80 *slot)
{
    if (slot->slotIndex != 0) {
        pppSetMatrix(slot);
        sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
        sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        if (_pppRunPart(slot, PARTICLE_STEP_CALLBACKS) != 0) {
            slot->slotIndex = 0;
        }
    }
}

int EXTRACT_INIT(int effectId)
{
    int targetCount;
    int paletteSize;
    void **palette = &g_target_hsv_palette;

    g_effect_id = effectId;
    g_caster_id = MsGetEff2Chr(effectId);
    g_target_id = *MsGetTargetList(g_effect_id, &targetCount);
    g_caster_chr = MsGetChrHandle(g_caster_id);
    g_target_chr = MsGetChrHandle(g_target_id);
#if defined(FFX_EFFECT_EARLY_EXTRACT) && !defined(EXTRACT_SOUND_FIRST)
    g_effect_frame = 0;
#else
    g_effect_frame = -1;
#endif
    extract_cue_resources(g_effect_oef2_data);
    _pppInitData(&g_particle_cfg_data, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, &g_particle_cfg_data, g_particle_heap_mem, 0x100000);
    particle_slot_start_transform(&g_extract_part, EXTRACT_PART, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.04f, 0.04f, 0.04f);
    Ch_OptposGet(g_target_chr, 16, &g_extract_part.pose.position.x);
    g_extract_part.pose.position.w = 1.0f;
    Ch_ClutCreate(g_target_chr);
    paletteSize = op_chara_hsv_size_get(g_target_chr);
    *palette = pppMemAlloc(&g_particle_heap_mgr.main, &g_particle_heap_mgr.sub, paletteSize + 0x400);
#ifndef FFX_EFFECT_EARLY_EXTRACT
    op_chara_hsv_make(g_target_chr, *palette);
#endif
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

void chr_hsv_fade_step(void *chr, void *palette, int frame, int start, int duration, int from, int to)
{
    int value;

    frame -= start;
    if (frame > 0 && frame <= duration) {
        value = ((to - from) * frame) / duration + from;
        op_chara_hsv(chr, palette, 0, -value, value, 0);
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
#ifdef FFX_EFFECT_EARLY_EXTRACT
    if (MsGetChrMotionSignal(g_target_id) == 0) {
        MsSetDamage(g_effect_id, -5, 0);
        g_effect_frame = 0;
    }
    if (g_effect_frame < 0)
        return 0;
#else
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
#endif
    op_chara_hsv_make(g_target_chr, g_target_hsv_palette);
#if defined(FFX_EFFECT_EARLY_EXTRACT) && defined(EXTRACT_SOUND_FIRST)
    chr_hsv_fade_step(g_target_chr, g_target_hsv_palette, g_effect_frame, 0, 15, 0, 255);
    chr_hsv_fade_step(g_target_chr, g_target_hsv_palette, g_effect_frame, 15, 30, 255, 0);
#elif defined(FFX_EFFECT_EARLY_EXTRACT)
    chr_hsv_fade_step(g_target_chr, g_target_hsv_palette, g_effect_frame, 0, 15, 0, 64);
    chr_hsv_fade_step(g_target_chr, g_target_hsv_palette, g_effect_frame, 15, 45, 64, 0);
#else
    chr_hsv_fade_step(g_target_chr, g_target_hsv_palette, g_effect_frame, 0, 15, 0, 64);
    chr_hsv_fade_step(g_target_chr, g_target_hsv_palette, g_effect_frame, 15, 30, 64, 0);
#endif
    return 0;
}

int EXTRACT_DRAW(void)
{
    if (g_motion_ready == 0) {
        return 0;
    }
#if defined(EXTRACT_DRAW_WAITS) && (!defined(FFX_EFFECT_EARLY_EXTRACT) || defined(EXTRACT_SOUND_FIRST))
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
