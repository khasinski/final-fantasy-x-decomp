#include "shared/particle/particle_step.h"
#include "shared/particle/particle_resource_bindings.h"

#include "shared/battle/resident_api.h"
#include "event_particles.h"

extern HeapMgr g_particle_heap_mgr;
extern float g_pppWorldMatrix[4][4];
extern float g_pppCameraMatrix[4][4];
extern float g_pppWorldViewMatrix[4][4];
extern float g_pppScreenMatrix[4][4];
extern float g_pppWorldScreenMatrix[4][4];

struct Vec4;
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
extern void particle_slot_update_active(Slot80 *);
extern void particle_slot_update_view_space(Slot80 *);

void event_particle_group_update(EventParticleGroup *group) {
    Vec4 pos;
    float mat[4][4];
    float unused[4]; /* DEBT(PADDING): 16 bytes of the stack, nothing uses them */
    int i;

    for (i = 0; i < 12; i++) {
        EventParticle *particle = &group->objs[i];
        Slot80 *slot = &particle->slot;

        if (slot->slotIndex == 0) {
            continue;
        }

        switch (particle->mode) {
            case 0:
                if (particle->bone != -1) {
                    Ch_ElemGetPos(group->character, particle->bone, 0, &slot->pose.position);
                    if (particle->secondBone != -1) {
                        Ch_ElemGetPos(group->character, particle->secondBone, 0, &pos);
                        slot->pose.position.x = (slot->pose.position.x + pos.x) * 0.5f;
                        slot->pose.position.y = (slot->pose.position.y + pos.y) * 0.5f;
                        slot->pose.position.z = (slot->pose.position.z + pos.z) * 0.5f;
                    }
                    slot->pose.position.x += particle->offset[0];
                    slot->pose.position.y += particle->offset[1];
                    slot->pose.position.z += particle->offset[2];
                } else {
                    slot->pose.position.x = particle->offset[0];
                    slot->pose.position.y = particle->offset[1];
                    slot->pose.position.z = particle->offset[2];
                }
                slot->pose.position.w = 1.0f;
                particle_slot_update_active(slot);
                break;

            case 1:
                Ch_ElemGetMatrix(group->character, particle->bone, mat);
                {
                    float scale = slot->pose.scale[0] * 1000.0f;
                    sceVu0ScaleVector(g_pppWorldMatrix[0], mat[0], scale);
                    sceVu0ScaleVector(g_pppWorldMatrix[1], mat[1], scale);
                    sceVu0ScaleVector(g_pppWorldMatrix[2], mat[2], scale);
                }
                *(u_long128 *)g_pppWorldMatrix[3] = *(u_long128 *)mat[3];
                sceVu0ApplyMatrix(g_pppWorldMatrix[3], g_pppWorldMatrix, particle->offset);
                g_pppWorldMatrix[3][3] = 1.0f;
                sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
                sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
                SelectParticleHeap(&g_particle_heap_mgr);
                if (_pppRunPart(slot, PARTICLE_STEP_CALLBACKS) != 0) {
                    slot->slotIndex = 0;
                }
                break;

            case 2:
                slot->pose.position.x = particle->offset[0];
                slot->pose.position.y = particle->offset[1];
                slot->pose.position.z = particle->offset[2];
                slot->pose.position.w = 1.0f;
                particle_slot_update_view_space(slot);
                break;
        }
    }
}
