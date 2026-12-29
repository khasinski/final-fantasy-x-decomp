#include "shared/particle/particle_resource_bindings.h"

#include "shared/battle/resident_api.h"
struct Chr;
extern struct Chr *g_reaper_chr;
extern const s32 g_slash_pos_bone;
extern s32 g_slash_mtx_bone;
extern float g_slash_offset_x;
extern Oef2SoundCue *g_sound_cue_1;
extern Oef2SoundCue *g_sound_cue_3;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern s32 g_target_dies;
extern float g_reaper_pos[4];
#ifdef FFX_EFFECT_JP
extern s32 g_target_id;
#else
extern const s32 g_target_id;
#endif
extern u8 g_slash_mtx[];

struct Vec4;
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
extern void mtx_make_scale_uniform(void *, float);
extern void vec4_swap(void *, void *);

s32 death_scythe_slash_init(Slot80 *part)
{
    float m0[16];
    float m1[16];
    float v80[4];
    float v90[4];
    HeapCfg *cfg = g_particle_cfg;
    DISC_WORD(PppPdt) *parts = DISC_PTR(DISC_WORD(PppPdt), cfg->parts);

    SelectParticleHeap(&g_particle_heap_mgr);
    _pppStartPart(part, 0x1000, DISC_PTR(PppPdt, parts[1]), 1);
#ifdef FFX_EFFECT_JP
    part->pose.position.x = 0.0f;
    part->pose.position.y = 0.0f;
    part->pose.position.z = 0.0f;
    part->pose.position.w = 1.0f;
    part->pose.angles[2] = part->pose.angles[1] = part->pose.angles[0] = 0;
    part->pose.angles[3] = 1;
    part->pose.scale[2] = part->pose.scale[1] = part->pose.scale[0] = 0.04f;
    part->pose.scale[3] = 1.0f;
    MsDamageSetMotion(g_target_id, 5, 1);
#else
    part->pose.position.x = 0.0f;
    part->pose.position.w = 1.0f;
    part->pose.scale[3] = 1.0f;
    part->pose.angles[3] = 1;
    {
        s32 p = g_target_id;
        /* DEBT(ORDER): keep g_target_id load before angles[3]/scale[2] stores without swapping $2/$3 with angles[3] = 1. */
        __asm__("" : "+r"(part) : "r"(p));
        part->pose.position.y = 0.0f;
        part->pose.position.z = 0.0f;
        part->pose.angles[0] = 0;
        part->pose.angles[1] = 0;
        part->pose.angles[2] = 0;
        part->pose.scale[2] = part->pose.scale[1] = part->pose.scale[0] = 0.04f;
        MsDamageSetMotion(p, 5, 1);
    }
#endif
    v90[0] = g_slash_offset_x;
    v90[1] = 0.0f;
    v90[2] = 0.0f;
    v90[3] = 0.0f;
    {
        struct Chr **chrSlot = &g_reaper_chr;
        struct Chr *chr = *chrSlot;
        s32 bone = g_slash_pos_bone;
        Ch_ElemGetPos(chr, bone, 0, (struct Vec4 *)v80);
        Ch_ElemGetMatrix(*chrSlot, g_slash_mtx_bone, m0);
    }
    mtx_make_scale_uniform(m1, 1000.0f);
    sceVu0MulMatrix(m0, m0, m1);
    sceVu0ApplyMatrix(v90, m0, v90);
    sceVu0AddVector(v80, v90, v80);
    mtx_make_scale_uniform(m1, 0.048000001f);
    sceVu0MulMatrix(m0, m0, m1);
    vec4_swap(m0, &m0[8]);
    m0[12] = m0[13] = m0[14] = 0.0f;
    sceVu0TransMatrix(g_slash_mtx, m0, v80);
    if (g_target_dies != 0) {
        op_oef2_se_3d_on(g_sound_cue_1, g_reaper_pos, 0x100);
    } else {
        op_oef2_se_3d_on(g_sound_cue_3, g_reaper_pos, 0x100);
    }
    return 1;
}
