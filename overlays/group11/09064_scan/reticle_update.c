#include "shared/particle/particle_step.h"
#include "shared/particle/particle_resource_bindings.h"
#include "common.h"

#include "shared/battle/resident_api.h"
extern s32 g_scan_reticle_tt_scene;
extern float g_reticle_part1_z;
extern float g_reticle_part1_z_speed;
extern float g_reticle_part0_z;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_scan_parts[];
extern float g_pppWorldMatrix[4][4];
extern float g_pppCameraMatrix[4][4];
extern float g_pppWorldViewMatrix[4][4];
extern float g_pppScreenMatrix[4][4];
extern float g_pppWorldScreenMatrix[4][4];

static __inline__ void set_offset(float *vec, const float *z_offset, u16 alpha, Slot80 *obj)
{
    float z = *z_offset;
    vec[0] = 0.0f;
    obj->scale[3] = alpha;
    vec[1] = 0.0f;
    vec[3] = 0.0f;
    vec[2] = z;
}

s32 scan_reticle_part_update(Slot80 *part)
{
    float world[4][4];
    float cameraWorld[4][4];
    float scale[4][4];
    float offset[4];
    int idx = part - g_scan_parts;

    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    sceVu0InversMatrix(cameraWorld, g_pppCameraMatrix);
    sceVu0CopyMatrix(world, cameraWorld);
    sceVu0UnitMatrix(scale);

    scale[2][2] = 0.13197001f;
    scale[1][1] = 0.13197001f;
    scale[0][0] = 0.13197001f;
    sceVu0MulMatrix(world, world, scale);

    if (idx == 0) {
        set_offset(offset, &g_reticle_part0_z, 0x800, part);
    } else if (idx == 1) {
        if (g_scan_reticle_tt_scene >= 116) {
            g_reticle_part1_z -= g_reticle_part1_z_speed;
            g_reticle_part1_z_speed += 1.0f;
            part->scale[3] = (u16)((float)part->scale[3] * 0.800000012f);
        }
        offset[0] = 0.0f;
        offset[1] = 0.0f;
        offset[2] = g_reticle_part1_z;
        offset[3] = 0.0f;
    }

    sceVu0ApplyMatrix(offset, cameraWorld, offset);

    world[3][0] += offset[0];
    world[3][1] += offset[1];
    world[3][2] += offset[2];
    sceVu0CopyMatrix(g_pppWorldMatrix, world);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);

    SelectParticleHeap(&g_particle_heap_mgr);
    if (_pppRunPart(part, PARTICLE_STEP_CALLBACKS) != 0) {
        SelectParticleHeap(&g_particle_heap_mgr);
        _pppAllFreePObject(part);
        return 0;
    }
    return 1;
}
