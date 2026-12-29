#include "scene.h"

#ifdef FFX_EFFECT_JP
extern char g_regurgitate_init_msg[];
#endif

s32 regurgitate_init(s32 effect_id) {
    Mat4 rotation;
    SceneVector v40;
    Vec4 mouthPointA __attribute__((aligned(16)));
    Vec4 mouthPointB __attribute__((aligned(16)));
    s32 targetCount;

    g_effect_id = effect_id;
#ifdef FFX_EFFECT_JP
    printf(g_regurgitate_init_msg);
    g_caster_id = MsGetEff2Chr(g_effect_id);
#else
    g_caster_id = MsGetEff2Chr(effect_id);
#endif
    g_target_id = MsGetTargetList(g_effect_id, &targetCount)[0];
    g_caster_chr = MsGetChrHandle(g_caster_id);
    g_target_chr = MsGetChrHandle(g_target_id);
    MsGetChrPos(g_target_id, g_target_home_pos);
    g_target_pivot_height = (double)MsGetChrHeight(g_target_id) * 0.3;
    D_01D023D4 = -1;
    g_target_spin_angle = 0;
    Ch_GetRootGlobalMatrix(g_target_chr, g_target_base_mtx);
    *(u_long128 *)g_target_base_mtx[3] = 0;
    g_target_base_mtx[3][3] = 1.0f;
    Ch_ElemGetPos(g_caster_chr, 0xA8, 0, &mouthPointA);
    Ch_ElemGetPos(g_caster_chr, 0xEB, 0, &mouthPointB);
    SetBoneMidpoint(g_mouth_pos, &mouthPointA, &mouthPointB);
    sceVu0UnitMatrix(g_flight_mtx);
    *(u_long128 *)g_flight_mtx[3] = *(u_long128 *)g_mouth_pos;
    g_flight_mtx[3][3] = 1.0f;
    pppGetRotMatrixX(rotation, 0);
    sceVu0MulMatrix(g_target_org_mtx, g_target_base_mtx, rotation);
    v40[0] = v40[2] = 0.0f;
    v40[1] = g_target_pivot_height * 100.0f;
    v40[3] = 1.0f;
    sceVu0ApplyMatrix(v40, g_target_org_mtx, v40);
    v40[1] -= g_target_pivot_height;
    g_target_org_mtx[3][0] = g_flight_mtx[3][0] + v40[0];
    g_target_org_mtx[3][1] = g_flight_mtx[3][1] + v40[1] + g_target_pivot_height;
    g_target_org_mtx[3][2] = g_flight_mtx[3][2] + v40[2];
    g_target_org_mtx[3][3] = 1.0f;
    Ch_SetOrgMatrix(g_target_chr, g_target_org_mtx[0]);
    D_01D023D8 = 0;
    g_effect_frame = 0x47;
    regurgitate_load_resources(g_effect_oef2_data);
    func_0029B810(0, 0, -1);
    _pppInitData(&g_particle_cfg_data, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, &g_particle_cfg_data, g_particle_heap_mem, 0x100000);
    SelectParticleHeap(&g_particle_heap_mgr);
    _pppStartPart(&g_spit_part, 0x1000, PARTICLE_PART(g_particle_cfg_data.parts, 0), 1);
    SelectParticleHeap(&g_particle_heap_mgr);
    _pppStartPart(&g_landing_part, 0x1000, PARTICLE_PART(g_particle_cfg_data.parts, 1), 1);
    SelectParticleHeap(&g_particle_heap_mgr);
    _pppStartPart(&g_flight_part, 0x1000, PARTICLE_PART(g_particle_cfg_data.parts, 2), 1);
    SelectParticleHeap(&g_particle_heap_mgr);
    _pppStartPart(&g_windup_part, 0x1000, PARTICLE_PART(g_particle_cfg_data.parts, 3), 1);
    g_windup_part.slotIndex = 1;
    g_flight_part.slotIndex = 1;
    g_landing_part.slotIndex = 1;
    g_spit_part.slotIndex = 1;
    regurgitate_debris_clear();
#ifdef FFX_EFFECT_JP
    printf(g_msg_file_line, g_src_file_name, 0x140);
#else
    printf(g_msg_file_line, g_src_file_name, 0x142);
#endif
    return 0;
}
