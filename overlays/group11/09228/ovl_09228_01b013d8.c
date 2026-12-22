#include "ffx/particle_step.h"
#include "scene.h"

s32 func_01B013D8(void)
{
    s32 frame;
    s32 t0;
    s32 t1;
    s32 t2;

    if (D_01B00458 == 0) {
        return 0;
    }

    if (D_01D023C0 == 0x83) {
        op_oef2_se_on(D_01B01944, 0x40, 0x100);
        op_oef2_se_on(D_01B01948, 0x40, 0x100);
    }
    if (D_01D023C0 == 0xD3) {
        op_oef2_se_on(D_01B0194C, 0x40, 0x100);
        op_oef2_se_on(D_01B01950, 0x40, 0x100);
    }

    frame = D_01D023C0;
    t1 = frame - 0xDD;
    t0 = frame - 0x83;
    t2 = frame - 0xF1;
    if (t0 >= 0 || t1 >= 0 || t2 >= 0) {
        BindParticleResources(&D_01B01B60, &D_01D02620);
        SelectParticleHeap(&D_01B01B60);
        MsCopyScreenMatrix(&g_pppScreenMatrix);
        MsCopyCameraMatrix(&g_pppCameraMatrix);
        g_pppPacketPtr = D_01C01BC0;

        if (t0 >= 0 && D_01B01AE0.slotIndex != 0) {
            D_01B01AE0.pose.scale[0] = D_01B01AE0.pose.scale[1] = D_01B01AE0.pose.scale[2] = D_01B01AE0.pose.scale[3] = 0.8f;
            sceVu0ScaleVector(g_pppWorldMatrix[0], D_01D02500[0], D_01B01AE0.pose.scale[0]);
            sceVu0ScaleVector(g_pppWorldMatrix[1], D_01D02500[1], D_01B01AE0.pose.scale[1]);
            sceVu0ScaleVector(g_pppWorldMatrix[2], D_01D02500[2], D_01B01AE0.pose.scale[2]);
            *(u_long128 *)g_pppWorldMatrix[3] = *(u_long128 *)D_01D02500[3];
            sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
            sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
            SelectParticleHeap(&D_01B01B60);
            if (func_00267FA0(&D_01B01AE0, PARTICLE_STEP_CALLBACKS) != 0) {
                D_01B01AE0.slotIndex = 0;
            }
        }
        if (t1 >= -5 && D_01B01960.slotIndex != 0) {
            D_01B01960.pose.scale[0] = D_01B01960.pose.scale[1] = D_01B01960.pose.scale[2] = D_01B01960.pose.scale[3] = 1.0f;
            sceVu0ScaleVector(g_pppWorldMatrix[0], D_01D02440[0], D_01B01960.pose.scale[0]);
            sceVu0ScaleVector(g_pppWorldMatrix[1], D_01D02440[1], D_01B01960.pose.scale[1]);
            sceVu0ScaleVector(g_pppWorldMatrix[2], D_01D02440[2], D_01B01960.pose.scale[2]);
            *(u_long128 *)g_pppWorldMatrix[3] = *(u_long128 *)D_01D02440[3];
            sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
            sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
            SelectParticleHeap(&D_01B01B60);
            if (func_00267FA0(&D_01B01960, PARTICLE_STEP_CALLBACKS) != 0) {
                D_01B01960.slotIndex = 0;
            }
        }
        if (t1 >= 0 && D_01B01A60.slotIndex != 0) {
            D_01B01A60.pose.scale[0] = D_01B01A60.pose.scale[1] = D_01B01A60.pose.scale[2] = D_01B01A60.pose.scale[3] = 1.0f;
            sceVu0ScaleVector(g_pppWorldMatrix[0], D_01D024C0[0], D_01B01A60.pose.scale[0]);
            sceVu0ScaleVector(g_pppWorldMatrix[1], D_01D024C0[1], D_01B01A60.pose.scale[1]);
            sceVu0ScaleVector(g_pppWorldMatrix[2], D_01D024C0[2], D_01B01A60.pose.scale[2]);
            *(u_long128 *)g_pppWorldMatrix[3] = *(u_long128 *)D_01D024C0[3];
            sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
            sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
            SelectParticleHeap(&D_01B01B60);
            if (func_00267FA0(&D_01B01A60, PARTICLE_STEP_CALLBACKS) != 0) {
                D_01B01A60.slotIndex = 0;
            }
        }
        if (t2 >= 0 && D_01B019E0.slotIndex != 0) {
            D_01B019E0.pose.scale[0] = D_01B019E0.pose.scale[1] = D_01B019E0.pose.scale[2] = D_01B019E0.pose.scale[3] = 1.0f;
            sceVu0ScaleVector(g_pppWorldMatrix[0], D_01D02480[0], D_01B019E0.pose.scale[0]);
            sceVu0ScaleVector(g_pppWorldMatrix[1], D_01D02480[1], D_01B019E0.pose.scale[1]);
            sceVu0ScaleVector(g_pppWorldMatrix[2], D_01D02480[2], D_01B019E0.pose.scale[2]);
            *(u_long128 *)g_pppWorldMatrix[3] = *(u_long128 *)D_01D02480[3];
            sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
            sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
            SelectParticleHeap(&D_01B01B60);
            if (func_00267FA0(&D_01B019E0, PARTICLE_STEP_CALLBACKS) != 0) {
                D_01B019E0.slotIndex = 0;
            }
        }
        if (t2 >= 0) {
            sceVu0CopyMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix);
            func_01B004E0();
        }
    }

    if (D_01D023C0 >= 0x11E && MsTestCheckMotion(D_01D023C8) != 0) {
        MsEffectEndMotion(D_01D023C4, 0);
        MsEffectEndMotion(D_01D023C8, 4);
        MsEffectTerminate(D_01B01940);
    }

    D_01D023C0++;
    return 0;
}
