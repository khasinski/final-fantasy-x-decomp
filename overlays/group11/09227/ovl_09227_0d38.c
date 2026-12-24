/* Effect 09227 (Swallow): Per-frame update of the scene. It draws two particles between two bones of the caster,
 * plays the sounds and ends the effect at frame 0x183. Meanwhile ovl_09227_09a8.c pulls the first target to the
 * caster, spinning faster and faster, and then makes it invisible. The counterpart is Regurgitate (09228), which uses
 * the same two bones and shows the target again. */
#include "particle_runtime.h"
#include "ffx/particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09227
 * Load base: 0x01B00000, .text: 0x01B00648..0x01B012A8 (9 functions)
 */
#include "oef_overlay.h"
#include "vu0.h"
#include "externs.h"
#include "vu0_overlay.h"

extern Slot80 g_mouth_front_part;
extern Slot80 g_mouth_part;
extern HeapMgr g_particle_heap_mgr;
extern u8 g_ppp_packet_mem[];
extern void *g_target_chr;
extern HeapCfg g_particle_cfg_data;

void op_oef2_set2(void *res);
void *MsGetWeaponHandle(int id, int n);
float MsGetChrHeight(int id);
int MsSetChrVisible(int id, int v);
int MsEffectMotionLevel(int id);
void MsEffectEndMotion(int h, int v);
int MsEffectSetMotion(int h, int v);
int op_oef2_se_on(void *h, int a, int b);
void Ch_SetOrgMatrix(struct Chr *chr, float *m);
signed char Ch_SetShadowMode(void *chr, int v);
void pppGetRotMatrixZ(void *m, int angle);
void sceVu0ApplyMatrix(void *out, void *m, void *in);
void func_01B00938(float *p, float scale);

int swallow_update(void)
{
    float a[4];
    float b[4];
    float c[4];
    float mid[4];
    float m[16];
    float w[16];
    float r[16];
    float d[4];
    float q;
    float dx;
    float dz;
    float ta0;
    float tb0;
    float ta2;
    float tb2;
    float z;
    float one;
    /* DEBT(REG): hold the zero quadword in v1 for the work buffer store. */
    register u_long128 zz __asm__("$3");
    /* DEBT(REG): transfer the VU result through a0. */
    register int tmp __asm__("$4");
    HeapMgr *hm;
    int ia;
    int ib;

    if (g_motion_ready == 0) {
        return 0;
    }
    ia = g_effect_frame - 0xA1;
    ib = g_effect_frame - 0xBF;
    if (g_effect_frame == 0xA1) {
        op_oef2_se_on(g_sound_cue_0, 0x40, 0x100);
        op_oef2_se_on(g_sound_cue_1, 0x40, 0x100);
    }
    if (ib >= 0 || ia >= 0) {
        Ch_ElemGetPos(g_caster_chr, 0xA8, 0, (struct Vec4 *)a);
        Ch_ElemGetPos(g_caster_chr, 0xEB, 0, (struct Vec4 *)b);
        Ch_ElemGetPos(g_caster_chr, 0x2D, 0, (struct Vec4 *)g_swallow_pos);
        mid[0] = (a[0] + b[0]) * 0.5;
        mid[1] = (a[1] + b[1]) * 0.5;
        mid[2] = (a[2] + b[2]) * 0.5;
        g_swallow_pos[1] = mid[1];
        Ch_ElemGetMatrix(g_caster_chr, 0x2D, w);
        sceVu0ScaleVector(&w[0], &w[0], 100.0f);
        sceVu0ScaleVector(&w[4], &w[4], 100.0f);
        sceVu0ScaleVector(&w[8], &w[8], 100.0f);
        OVL_ZERO_128(zz); *(u_long128 *)&w[12] = zz;
        w[15] = 1.0f;
        pppGetRotMatrixZ(r, 0x4000);
        sceVu0MulMatrix(m, w, r);
        z = 0.0f;
        one = 1.0f;
        c[0] = one;
        c[2] = z;
        c[1] = z;
        c[3] = one;
        sceVu0ApplyMatrix(g_mouth_dir, w, c);
        m[12] = mid[0];
        m[13] = mid[1];
        m[14] = mid[2];
        m[15] = 1.0f;
        if (ib == 0) {
            tb0 = g_target_start_pos[0];
            ta2 = g_swallow_pos[2];
            ta0 = g_swallow_pos[0];
            tb2 = g_target_start_pos[2];
            dx = ta0 - tb0;
            dz = ta2 - tb2;
            q = dx * dx + dz * dz;
            g_pull_distance = q;
            OVL_SQRT_MEM(q, q, tmp, g_pull_distance);
            g_pull_distance = q;
        }
        hm = &g_particle_heap_mgr;
        BindParticleResources(hm, &g_particle_cfg_data);
        g_PppCurrentHeapMgr = hm;
        MsCopyScreenMatrix(g_pppScreenMatrix);
        MsCopyCameraMatrix(g_pppCameraMatrix);
        g_pppPacketPtr = g_ppp_packet_mem;
        if (g_mouth_front_part.slotIndex != 0 && ib >= 0) {
            g_mouth_front_part.pose.scale[0] = g_mouth_front_part.pose.scale[1] = g_mouth_front_part.pose.scale[2] = g_mouth_front_part.pose.scale[3] = 0.35f;
            sceVu0ScaleVector(g_pppWorldMatrix, &m[0], g_mouth_front_part.pose.scale[0]);
            sceVu0ScaleVector(g_pppWorldMatrix + 0x10, &m[4], g_mouth_front_part.pose.scale[1]);
            sceVu0ScaleVector(g_pppWorldMatrix + 0x20, &m[8], g_mouth_front_part.pose.scale[2]);
            *(u_long128 *)(g_pppWorldMatrix + 0x30) = *(u_long128 *)&m[12];
            sceVu0ScaleVector(d, g_mouth_dir, 5.0f);
            ((float *)(g_pppWorldMatrix + 0x30))[0] += d[0];
            ((float *)(g_pppWorldMatrix + 0x30))[1] += d[1];
            ((float *)(g_pppWorldMatrix + 0x30))[2] += d[2];
            sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
            sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
            g_PppCurrentHeapMgr = &g_particle_heap_mgr;
            if (_pppRunPart(&g_mouth_front_part, PARTICLE_STEP_CALLBACKS) != 0) {
                g_mouth_front_part.slotIndex = 0;
            }
        }
        if (g_mouth_part.slotIndex != 0 && ia >= 0) {
            g_mouth_part.pose.scale[0] = g_mouth_part.pose.scale[1] = g_mouth_part.pose.scale[2] = g_mouth_part.pose.scale[3] = 0.3f;
            sceVu0ScaleVector(g_pppWorldMatrix, &m[0], g_mouth_part.pose.scale[0]);
            sceVu0ScaleVector(g_pppWorldMatrix + 0x10, &m[4], g_mouth_part.pose.scale[1]);
            sceVu0ScaleVector(g_pppWorldMatrix + 0x20, &m[8], g_mouth_part.pose.scale[2]);
            *(u_long128 *)(g_pppWorldMatrix + 0x30) = *(u_long128 *)&m[12];
            sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
            sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
            g_PppCurrentHeapMgr = &g_particle_heap_mgr;
            if (_pppRunPart(&g_mouth_part, PARTICLE_STEP_CALLBACKS) != 0) {
                g_mouth_part.slotIndex = 0;
            }
        }
    }
    if (g_effect_frame == 0x183) {
        Ch_SetOrgMatrix(g_target_chr, 0);
        Ch_SetShadowMode(g_target_chr, g_target_saved_shadow_mode);
        MsEffectEndMotion(g_caster_id, 0);
        MsEffectEndMotion(g_target_id, 0);
        MsEffectTerminate(g_effect_id);
    }
    g_effect_frame++;
    return 0;
}

