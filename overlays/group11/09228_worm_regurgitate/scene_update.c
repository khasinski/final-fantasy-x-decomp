#include "ffx/particle_step.h"
#include "scene.h"

s32 regurgitate_update(void)
{
    s32 frame;
    s32 t0;
    s32 t1;
    s32 t2;

    if (g_motion_ready == 0) {
        return 0;
    }

    if (g_effect_frame == 0x83) {
        op_oef2_se_on(g_sound_cue_0, 0x40, 0x100);
        op_oef2_se_on(g_sound_cue_1, 0x40, 0x100);
    }
    if (g_effect_frame == 0xD3) {
        op_oef2_se_on(g_sound_cue_2, 0x40, 0x100);
        op_oef2_se_on(g_sound_cue_3, 0x40, 0x100);
    }

    frame = g_effect_frame;
    t1 = frame - 0xDD;
    t0 = frame - 0x83;
    t2 = frame - 0xF1;
    if (t0 >= 0 || t1 >= 0 || t2 >= 0) {
        BindParticleResources(&g_particle_heap_mgr, &g_particle_cfg_data);
        SelectParticleHeap(&g_particle_heap_mgr);
        MsCopyScreenMatrix(&g_pppScreenMatrix);
        MsCopyCameraMatrix(&g_pppCameraMatrix);
        g_pppPacketPtr = g_ppp_packet_mem;

        if (t0 >= 0 && g_windup_part.slotIndex != 0) {
            g_windup_part.pose.scale[0] = g_windup_part.pose.scale[1] = g_windup_part.pose.scale[2] = g_windup_part.pose.scale[3] = 0.8f;
            sceVu0ScaleVector(g_pppWorldMatrix[0], g_windup_mtx[0], g_windup_part.pose.scale[0]);
            sceVu0ScaleVector(g_pppWorldMatrix[1], g_windup_mtx[1], g_windup_part.pose.scale[1]);
            sceVu0ScaleVector(g_pppWorldMatrix[2], g_windup_mtx[2], g_windup_part.pose.scale[2]);
            *(u_long128 *)g_pppWorldMatrix[3] = *(u_long128 *)g_windup_mtx[3];
            sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
            sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
            SelectParticleHeap(&g_particle_heap_mgr);
            if (_pppRunPart(&g_windup_part, PARTICLE_STEP_CALLBACKS) != 0) {
                g_windup_part.slotIndex = 0;
            }
        }
        if (t1 >= -5 && g_spit_part.slotIndex != 0) {
            g_spit_part.pose.scale[0] = g_spit_part.pose.scale[1] = g_spit_part.pose.scale[2] = g_spit_part.pose.scale[3] = 1.0f;
            sceVu0ScaleVector(g_pppWorldMatrix[0], g_spit_mtx[0], g_spit_part.pose.scale[0]);
            sceVu0ScaleVector(g_pppWorldMatrix[1], g_spit_mtx[1], g_spit_part.pose.scale[1]);
            sceVu0ScaleVector(g_pppWorldMatrix[2], g_spit_mtx[2], g_spit_part.pose.scale[2]);
            *(u_long128 *)g_pppWorldMatrix[3] = *(u_long128 *)g_spit_mtx[3];
            sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
            sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
            SelectParticleHeap(&g_particle_heap_mgr);
            if (_pppRunPart(&g_spit_part, PARTICLE_STEP_CALLBACKS) != 0) {
                g_spit_part.slotIndex = 0;
            }
        }
        if (t1 >= 0 && g_flight_part.slotIndex != 0) {
            g_flight_part.pose.scale[0] = g_flight_part.pose.scale[1] = g_flight_part.pose.scale[2] = g_flight_part.pose.scale[3] = 1.0f;
            sceVu0ScaleVector(g_pppWorldMatrix[0], g_flight_mtx[0], g_flight_part.pose.scale[0]);
            sceVu0ScaleVector(g_pppWorldMatrix[1], g_flight_mtx[1], g_flight_part.pose.scale[1]);
            sceVu0ScaleVector(g_pppWorldMatrix[2], g_flight_mtx[2], g_flight_part.pose.scale[2]);
            *(u_long128 *)g_pppWorldMatrix[3] = *(u_long128 *)g_flight_mtx[3];
            sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
            sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
            SelectParticleHeap(&g_particle_heap_mgr);
            if (_pppRunPart(&g_flight_part, PARTICLE_STEP_CALLBACKS) != 0) {
                g_flight_part.slotIndex = 0;
            }
        }
        if (t2 >= 0 && g_landing_part.slotIndex != 0) {
            g_landing_part.pose.scale[0] = g_landing_part.pose.scale[1] = g_landing_part.pose.scale[2] = g_landing_part.pose.scale[3] = 1.0f;
            sceVu0ScaleVector(g_pppWorldMatrix[0], g_landing_mtx[0], g_landing_part.pose.scale[0]);
            sceVu0ScaleVector(g_pppWorldMatrix[1], g_landing_mtx[1], g_landing_part.pose.scale[1]);
            sceVu0ScaleVector(g_pppWorldMatrix[2], g_landing_mtx[2], g_landing_part.pose.scale[2]);
            *(u_long128 *)g_pppWorldMatrix[3] = *(u_long128 *)g_landing_mtx[3];
            sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
            sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
            SelectParticleHeap(&g_particle_heap_mgr);
            if (_pppRunPart(&g_landing_part, PARTICLE_STEP_CALLBACKS) != 0) {
                g_landing_part.slotIndex = 0;
            }
        }
        if (t2 >= 0) {
            sceVu0CopyMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix);
            regurgitate_debris_draw();
        }
    }

    if (g_effect_frame >= 0x11E && MsTestCheckMotion(g_target_id) != 0) {
        MsEffectEndMotion(g_caster_id, 0);
        MsEffectEndMotion(g_target_id, 4);
        MsEffectTerminate(g_effect_id);
    }

    g_effect_frame++;
    return 0;
}
