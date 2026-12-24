#include "particle_runtime.h"
#include "ovl_resident.h"

extern Slot80 g_soul_parts[];
extern s32 g_target_count;
extern s32 g_target_death_flags[];

extern HeapMgr g_particle_heap_mgr;
extern u8 *g_target_chr_ids;
struct Chr;
extern void Ch_OptposGet(struct Chr *chr, int index, void *dst);

extern float g_soul_part_scale;
extern const float g_soul_path_frames;
extern struct PtrHolder8 *g_sound_cue_1;
extern HeapCfg *g_particle_cfg;

extern float g_soul_positions[][4], g_soul_gather_pos[4], g_soul_path_points[][4][4], g_soul_path_spline_tables[][4][4];
extern float g_soul_path_t[], g_soul_path_step[];
extern void mega_death_build_jittered_path(float *, float *, float *, int);
extern void op_spline_xyz_table(float *, float *, int);
extern void op_spline_xyz(float *, float, float *, float *, int);
struct PtrHolder8;
extern int op_oef2_se_3d_on(struct PtrHolder8 *ent, const float *a, int b);

int mega_death_soul_spline_init(Slot80 *obj)
{
    int index = obj - g_soul_parts;
    void *actor;

    if (g_target_count - 1 < index)
        return 1;
    if (!g_target_death_flags[index])
        return 1;

    actor = MsGetChrHandle(g_target_chr_ids[index]);
    {
        HeapMgr **slot = &g_PppCurrentHeapMgr;
        HeapCfg *cfg = g_particle_cfg;
        DISC_WORD(PppPdt) *args = DISC_PTR(DISC_WORD(PppPdt), cfg->parts);
        *slot = &g_particle_heap_mgr;
        _pppStartPart(obj, 0x1000, DISC_PTR(PppPdt, args[3]), 1);
    }
    Ch_OptposGet(actor, 16, &obj->pose.position.x);

    {
        float scale;
        ((Slot80 *)obj)->pose.angles[0] = 0;
        scale = g_soul_part_scale;
        obj->pose.angles[3] = 1;
        obj->pose.scale[0] = scale;
        obj->pose.scale[1] = scale;
        obj->pose.scale[2] = scale;
        obj->pose.angles[1] = 0;
        obj->pose.angles[2] = 0;
        obj->pose.scale[3] = 1.0f;
    }

    sceVu0CopyVector(g_soul_positions[index], &obj->pose.position.x);
    mega_death_build_jittered_path(g_soul_positions[index], g_soul_gather_pos, g_soul_path_points[index][0], 4);
    op_spline_xyz_table(g_soul_path_spline_tables[index][0], g_soul_path_points[index][0], 4);

    g_soul_path_t[index] = 0.0f;
    g_soul_path_step[index] = 1.0f / g_soul_path_frames;
    op_spline_xyz(g_soul_positions[index], g_soul_path_t[index], g_soul_path_points[index][0], g_soul_path_spline_tables[index][0], 4);

    {
        struct PtrHolder8 **psound = &g_sound_cue_1;
        g_soul_positions[index][3] = 1.0f;
        op_oef2_se_3d_on(*psound, g_soul_positions[index], 0x100);
    }
    return 1;
}
