#include "particle_runtime.h"
/* EE Battle-Effect Overlay: group 0x11, file 09227
 * Load base: 0x01B00000, .text: 0x01B00648..0x01B012A8 (9 functions)
 */
#include "oef_overlay.h"
#include "vu0.h"
#include "externs.h"

extern T6_PrOps g_particle_prop_ops[];
extern Slot80 g_mouth_front_part;
extern Slot80 g_mouth_part;
extern HeapMgr g_particle_heap_mgr;
extern u8 g_particle_heap_mem[];
extern struct Chr *g_target_chr;
extern void *g_target_weapon_chr_0;
extern void *g_target_weapon_chr_1;
extern u16 g_target_spin_angle;
extern u16 g_target_spin_speed;
extern float g_target_base_mtx[16];
extern HeapCfg g_particle_cfg_data;
extern u8 g_effect_oef2_data[];

void op_oef2_set2(void *res);
void *MsGetWeaponHandle(int id, int n);
float MsGetChrHeight(int id);
int MsSetChrVisible(int id, int v);
int MsEffectMotionLevel(int id);
void MsEffectEndMotion(int h, int v);
int MsEffectSetMotion(int h, int v);
int op_oef2_se_on(void *h, int a, int b);
struct Chr;
void *Ch_GetRootGlobalMatrix(struct Chr *chr, void *dst);
signed char Ch_SetShadowMode(void *chr, int v);
void pppGetRotMatrixZ(void *m, int angle);
void sceVu0ApplyMatrix(void *out, void *m, void *in);
void func_01B00938(float *p, float scale);

void opus_cue_oef2_tex_sound_shapes(void *res);

int swallow_init(int eff_id)
{
    int targetCount;

    g_effect_id = eff_id;
    g_target_id = MsGetEff2Chr(eff_id);
    g_caster_id = *MsGetTargetList(g_effect_id, &targetCount);
    g_caster_id = MsGetEff2Chr(g_effect_id);
    g_target_id = *MsGetTargetList(g_effect_id, &targetCount);
    g_caster_chr = MsGetChrHandle(g_caster_id);
    g_target_chr = MsGetChrHandle(g_target_id);
    g_target_weapon_chr_0 = MsGetWeaponHandle(g_target_id, 0);
    g_target_weapon_chr_1 = MsGetWeaponHandle(g_target_id, 1);
    MsGetChrPos(g_target_id, g_target_start_pos);
    g_target_half_height = MsGetChrHeight(g_target_id) * 0.5;
    g_target_saved_shadow_mode = -1;
    g_target_spin_speed = g_target_spin_angle = 0;
    Ch_GetRootGlobalMatrix(g_target_chr, g_target_base_mtx);
    *(u_long128 *)&g_target_base_mtx[12] = 0;
    g_target_base_mtx[15] = 1.0f;
    sceVu0ScaleVector(&g_target_base_mtx[0], &g_target_base_mtx[0], 100.0f);
    sceVu0ScaleVector(&g_target_base_mtx[4], &g_target_base_mtx[4], 100.0f);
    sceVu0ScaleVector(&g_target_base_mtx[8], &g_target_base_mtx[8], 100.0f);
    g_effect_frame = 0x47;
    opus_cue_oef2_tex_sound_shapes(g_effect_oef2_data);
    _pppInitData(&g_particle_cfg_data, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, &g_particle_cfg_data, g_particle_heap_mem, 0x100000);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(&g_mouth_front_part, 0x1000, PARTICLE_PART(g_particle_cfg_data.parts, 0), 1);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(&g_mouth_part, 0x1000, PARTICLE_PART(g_particle_cfg_data.parts, 1), 1);
    g_mouth_part.slotIndex = 1;
    g_mouth_front_part.slotIndex = 1;
    return 0;
}

