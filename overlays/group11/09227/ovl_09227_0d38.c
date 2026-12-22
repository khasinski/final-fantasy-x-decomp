#include "particle_runtime.h"
#include "ffx/particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09227
 * Load base: 0x01B00000, .text: 0x01B00648..0x01B012A8 (9 functions)
 */
#include "oef_overlay.h"
#include "vu0.h"
#include "externs.h"

extern Slot80 D_01B012D0;
extern Slot80 D_01B01350;
extern HeapMgr D_01B013D0;
extern u8 D_01C01400[];
extern void *D_01D01410;
extern HeapCfg D_01D01550;

void op_oef2_set2(void *res);
int func_002944B0(void *res, int a, int b, int c);
void *func_002B49A0(void *res, int a, int b);
void *MsGetWeaponHandle(int id, int n);
float MsGetChrHeight(int id);
int MsSetChrVisible(int id, int v);
int func_001CDAF8(int id);
void func_001CDC58(int id, int v);
void func_001CDDD8(int id);
void MsEffectEndMotion(int h, int v);
int MsEffectSetMotion(int h, int v);
int op_oef2_se_on(void *h, int a, int b);
void *func_00107378(void *chr, void *dst);
void Ch_SetOrgMatrix(struct Chr *chr, float *m);
signed char Ch_SetShadowMode(void *chr, int v);
void pppGetRotMatrixZ(void *m, int angle);
void sceVu0ApplyMatrix(void *out, void *m, void *in);
void func_01B00938(float *p, float scale);

int func_01B00D38(void)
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

    if (D_01B00638 == 0) {
        return 0;
    }
    ia = D_01D01400 - 0xA1;
    ib = D_01D01400 - 0xBF;
    if (D_01D01400 == 0xA1) {
        op_oef2_se_on(D_01B012C4, 0x40, 0x100);
        op_oef2_se_on(D_01B012C8, 0x40, 0x100);
    }
    if (ib >= 0 || ia >= 0) {
        Ch_ElemGetPos(D_01D0140C, 0xA8, 0, (struct Vec4 *)a);
        Ch_ElemGetPos(D_01D0140C, 0xEB, 0, (struct Vec4 *)b);
        Ch_ElemGetPos(D_01D0140C, 0x2D, 0, (struct Vec4 *)D_01D01530);
        mid[0] = (a[0] + b[0]) * 0.5;
        mid[1] = (a[1] + b[1]) * 0.5;
        mid[2] = (a[2] + b[2]) * 0.5;
        D_01D01530[1] = mid[1];
        Ch_ElemGetMatrix(D_01D0140C, 0x2D, w);
        sceVu0ScaleVector(&w[0], &w[0], 100.0f);
        sceVu0ScaleVector(&w[4], &w[4], 100.0f);
        sceVu0ScaleVector(&w[8], &w[8], 100.0f);
        __asm__("por %0,$0,$0" : "=r"(zz)); *(u_long128 *)&w[12] = zz;
        w[15] = 1.0f;
        pppGetRotMatrixZ(r, 0x4000);
        sceVu0MulMatrix(m, w, r);
        z = 0.0f;
        one = 1.0f;
        c[0] = one;
        c[2] = z;
        c[1] = z;
        c[3] = one;
        sceVu0ApplyMatrix(D_01D01520, w, c);
        m[12] = mid[0];
        m[13] = mid[1];
        m[14] = mid[2];
        m[15] = 1.0f;
        if (ib == 0) {
            tb0 = D_01D01440[0];
            ta2 = D_01D01530[2];
            ta0 = D_01D01530[0];
            tb2 = D_01D01440[2];
            dx = ta0 - tb0;
            dz = ta2 - tb2;
            q = dx * dx + dz * dz;
            D_01D01514 = q;
            __asm__ volatile("mfc1 %1, %2\n\tqmtc2 %1, $vf2\n\t.word 0x4A0203BD\n\tvwaitq\n\tvaddq.x $vf2, $vf0, Q\n\tqmfc2 %1, $vf2\n\tmtc1 %1, %0"
                             : "=f"(q), "=&r"(tmp) : "f"(q), "m"(D_01D01514));
            D_01D01514 = q;
        }
        hm = &D_01B013D0;
        BindParticleResources(hm, &D_01D01550);
        g_PppCurrentHeapMgr = hm;
        MsCopyScreenMatrix(g_pppScreenMatrix);
        MsCopyCameraMatrix(g_pppCameraMatrix);
        g_pppPacketPtr = D_01C01400;
        if (D_01B012D0.slotIndex != 0 && ib >= 0) {
            D_01B012D0.pose.scale[0] = D_01B012D0.pose.scale[1] = D_01B012D0.pose.scale[2] = D_01B012D0.pose.scale[3] = 0.35f;
            sceVu0ScaleVector(g_pppWorldMatrix, &m[0], D_01B012D0.pose.scale[0]);
            sceVu0ScaleVector(g_pppWorldMatrix + 0x10, &m[4], D_01B012D0.pose.scale[1]);
            sceVu0ScaleVector(g_pppWorldMatrix + 0x20, &m[8], D_01B012D0.pose.scale[2]);
            *(u_long128 *)(g_pppWorldMatrix + 0x30) = *(u_long128 *)&m[12];
            sceVu0ScaleVector(d, D_01D01520, 5.0f);
            ((float *)(g_pppWorldMatrix + 0x30))[0] += d[0];
            ((float *)(g_pppWorldMatrix + 0x30))[1] += d[1];
            ((float *)(g_pppWorldMatrix + 0x30))[2] += d[2];
            sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
            sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
            g_PppCurrentHeapMgr = &D_01B013D0;
            if (_pppRunPart(&D_01B012D0, PARTICLE_STEP_CALLBACKS) != 0) {
                D_01B012D0.slotIndex = 0;
            }
        }
        if (D_01B01350.slotIndex != 0 && ia >= 0) {
            D_01B01350.pose.scale[0] = D_01B01350.pose.scale[1] = D_01B01350.pose.scale[2] = D_01B01350.pose.scale[3] = 0.3f;
            sceVu0ScaleVector(g_pppWorldMatrix, &m[0], D_01B01350.pose.scale[0]);
            sceVu0ScaleVector(g_pppWorldMatrix + 0x10, &m[4], D_01B01350.pose.scale[1]);
            sceVu0ScaleVector(g_pppWorldMatrix + 0x20, &m[8], D_01B01350.pose.scale[2]);
            *(u_long128 *)(g_pppWorldMatrix + 0x30) = *(u_long128 *)&m[12];
            sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
            sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
            g_PppCurrentHeapMgr = &D_01B013D0;
            if (_pppRunPart(&D_01B01350, PARTICLE_STEP_CALLBACKS) != 0) {
                D_01B01350.slotIndex = 0;
            }
        }
    }
    if (D_01D01400 == 0x183) {
        Ch_SetOrgMatrix(D_01D01410, 0);
        Ch_SetShadowMode(D_01D01410, D_01D0141C);
        MsEffectEndMotion(D_01D01404, 0);
        MsEffectEndMotion(D_01D01408, 0);
        func_001CDDD8(D_01B012C0);
    }
    D_01D01400++;
    return 0;
}

