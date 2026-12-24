#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
typedef int int128 __attribute__((mode(TI)));

typedef struct {
    u8 type;
    u8 pad01[3];
    s32 bone;
    s32 secondBone;
    u8 pad0C[4];
    float off[4];
    Slot80 sub;
} EntryA0;

typedef struct {
    struct Chr *character;
    u8 pad04[0xC];
    EntryA0 entries[12];
} Obj4500;

extern HeapMgr g_particle_heap_mgr;

struct Chr;
struct Vec4;
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
struct Chr;
extern void particle_slot_update_active(void *);
extern void particle_slot_update_view_space(void *);

void event_particle_group_update(Obj4500 *a0) {
    Vec4 pos;
    float mat[4][4];
    float pad_stack[4];
    int i;

    for (i = 0; i < 12; i++) {
        EntryA0 *e = &a0->entries[i];
        Slot80 *sub = &e->sub;

        if (sub->slotIndex == 0) {
            continue;
        }

        switch (e->type) {
            case 0:
                if (e->bone != -1) {
                    Ch_ElemGetPos(a0->character, e->bone, 0, &sub->pose.position);
                    if (e->secondBone != -1) {
                        Ch_ElemGetPos(a0->character, e->secondBone, 0, &pos);
                        sub->pose.position.x = (sub->pose.position.x + pos.x) * 0.5f;
                        sub->pose.position.y = (sub->pose.position.y + pos.y) * 0.5f;
                        sub->pose.position.z = (sub->pose.position.z + pos.z) * 0.5f;
                    }
                    sub->pose.position.x += e->off[0];
                    sub->pose.position.y += e->off[1];
                    sub->pose.position.z += e->off[2];
                } else {
                    sub->pose.position.x = e->off[0];
                    sub->pose.position.y = e->off[1];
                    sub->pose.position.z = e->off[2];
                }
                sub->pose.position.w = 1.0f;
                particle_slot_update_active(sub);
                break;

            case 1:
                Ch_ElemGetMatrix(a0->character, e->bone, mat);
                {
                    float scale = sub->pose.scale[0] * 1000.0f;
                    sceVu0ScaleVector((float *)(g_pppWorldMatrix + 0x00), mat[0], scale);
                    sceVu0ScaleVector((float *)(g_pppWorldMatrix + 0x10), mat[1], scale);
                    sceVu0ScaleVector((float *)(g_pppWorldMatrix + 0x20), mat[2], scale);
                }
                *(int128 *)(g_pppWorldMatrix + 0x30) = *(int128 *)mat[3];
                sceVu0ApplyMatrix((float *)(g_pppWorldMatrix + 0x30), g_pppWorldMatrix, e->off);
                *(float *)(g_pppWorldMatrix + 0x3C) = 1.0f;
                sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
                sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
                SelectParticleHeap(&g_particle_heap_mgr);
                if (_pppRunPart(sub, PARTICLE_STEP_CALLBACKS) != 0) {
                    sub->slotIndex = 0;
                }
                break;

            case 2:
                sub->pose.position.x = e->off[0];
                sub->pose.position.y = e->off[1];
                sub->pose.position.z = e->off[2];
                sub->pose.position.w = 1.0f;
                particle_slot_update_view_space(sub);
                break;
        }
    }
}
