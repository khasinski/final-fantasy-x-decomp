#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "scene.h"

extern HeapMgr g_particle_heap_mgr;
extern float g_pppWorldMatrix[4][4];
extern float g_pppCameraMatrix[4][4];
extern float g_pppWorldViewMatrix[4][4];
extern float g_pppScreenMatrix[4][4];
extern float g_pppWorldScreenMatrix[4][4];

struct Vec4;
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
extern void particle_slot_update_active(void *);
extern void particle_slot_update_view_space(void *);

void event_particle_group_update(EventParticleGroup *group) {
    Vec4 pos;
    float mat[4][4];
    float pad_stack[4];
    int i;

    for (i = 0; i < 12; i++) {
        EventParticle *e = &group->objs[i];
        Slot80 *sub = &e->slot;

        if (sub->slotIndex == 0) {
            continue;
        }

        switch (e->mode) {
            case 0:
                if (e->bone != -1) {
                    Ch_ElemGetPos(group->character, e->bone, 0, &sub->pose.position);
                    if (e->secondBone != -1) {
                        Ch_ElemGetPos(group->character, e->secondBone, 0, &pos);
                        sub->pose.position.x = (sub->pose.position.x + pos.x) * 0.5f;
                        sub->pose.position.y = (sub->pose.position.y + pos.y) * 0.5f;
                        sub->pose.position.z = (sub->pose.position.z + pos.z) * 0.5f;
                    }
                    sub->pose.position.x += e->offset[0];
                    sub->pose.position.y += e->offset[1];
                    sub->pose.position.z += e->offset[2];
                } else {
                    sub->pose.position.x = e->offset[0];
                    sub->pose.position.y = e->offset[1];
                    sub->pose.position.z = e->offset[2];
                }
                sub->pose.position.w = 1.0f;
                particle_slot_update_active(sub);
                break;

            case 1:
                Ch_ElemGetMatrix(group->character, e->bone, mat);
                {
                    float scale = sub->pose.scale[0] * 1000.0f;
                    sceVu0ScaleVector(g_pppWorldMatrix[0], mat[0], scale);
                    sceVu0ScaleVector(g_pppWorldMatrix[1], mat[1], scale);
                    sceVu0ScaleVector(g_pppWorldMatrix[2], mat[2], scale);
                }
                *(u_long128 *)g_pppWorldMatrix[3] = *(u_long128 *)mat[3];
                sceVu0ApplyMatrix(g_pppWorldMatrix[3], g_pppWorldMatrix, e->offset);
                g_pppWorldMatrix[3][3] = 1.0f;
                sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
                sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
                SelectParticleHeap(&g_particle_heap_mgr);
                if (_pppRunPart(sub, PARTICLE_STEP_CALLBACKS) != 0) {
                    sub->slotIndex = 0;
                }
                break;

            case 2:
                sub->pose.position.x = e->offset[0];
                sub->pose.position.y = e->offset[1];
                sub->pose.position.z = e->offset[2];
                sub->pose.position.w = 1.0f;
                particle_slot_update_view_space(sub);
                break;
        }
    }
}
