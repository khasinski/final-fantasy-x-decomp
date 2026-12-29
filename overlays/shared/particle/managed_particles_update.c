#include "shared/math/effect_interpolation.h"
#include "vu0.h"
#include "particle_step.h"
/* Shared 09053-family ppp object update loop (TU rank 17, 912 B, 211 containers). */

#include "effect_particle_api.h"

extern void effect_copy_screen_camera_mtx(P8Mtx *, P8Mtx *);
extern void effect_sound_seq_update(void *);
extern void effect_vec_copy(void *, P8Vec *);

int particle_mgr_update(P8PppMgr *manager, void *packet)
{
    P8Mtx m;
    P8Mtx unit;
    P8Vec v;
    int count;
    P8List *list = &manager->list;
    P8PObj *node;

    count = 0;
    list->links.iter.cur = manager->list.links.iter.head;
    g_PppCurrentHeapMgr = manager;
    if (packet != 0) {
        g_pppPacketPtr = packet;
    }
    effect_copy_screen_camera_mtx(&g_pppScreenMatrix, &g_pppCameraMatrix);
    sceVu0UnitMatrix(&unit);

    while ((node = effect_list_iter_get(list)) != 0) {
        if (node->flags & 0x8000) {
            if (!(node->flags & 1)) {
                if (node->delay == 0) {
                    Slot80 *slot = (Slot80 *)node;
                    int finished;
                    if (node->on_tick != 0) {
                        node->on_tick(node);
                    }
                    if (node->on_frame != 0 && node->trigger == node->frame) {
                        node->on_frame(node);
                    }
                    switch (node->mode) {
                    case 1:
                        sceVu0RotMatrix(&m, &unit, &node->rot);
                        break;
                    case 2:
                        copy_vec(&m.r[0], &node->basis.mtx[0]);
                        copy_vec(&m.r[1], &node->basis.mtx[1]);
                        copy_vec(&m.r[2], &node->basis.mtx[2]);
                        copy_vec(&m.r[3], &unit.r[3]);
                        break;
                    default:
                        sceVu0RotMatrixZ(&m, &unit, node->rot.f[2]);
                        sceVu0RotMatrixX(&m, &m, node->rot.f[0]);
                        sceVu0RotMatrixY(&m, &m, node->rot.f[1]);
                        break;
                    }
                    sceVu0ApplyMatrix(&v, &m, &node->offset);
                    sceVu0ScaleVectorXYZ(&m.r[0], &m.r[0], node->scale.v.x);
                    sceVu0ScaleVectorXYZ(&m.r[1], &m.r[1], node->scale.v.y);
                    sceVu0ScaleVectorXYZ(&m.r[2], &m.r[2], node->scale.v.z);
                    m.r[3].f[0] = node->trans.v.x + v.f[0];
                    m.r[3].f[1] = node->trans.v.y + v.f[1];
                    m.r[3].f[2] = node->trans.v.z + v.f[2];
                    sceVu0CopyVectorXYZ(&node->position, &m.r[3]);
                    sceVu0CopyMatrix(&g_pppWorldMatrix, &m);
                    if (node->slotCallbacks != 0) {
                        g_pppSlotCallbackTable = node->slotCallbacks;
                    }
                    copy_vec(&g_pppChrScale, &node->color);
                    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
                    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
                    if (!(node->flags & 0x4000)) {
                        g_PppCurrentHeapMgr = manager;
                        finished = _pppRunPart(slot, PARTICLE_STEP_CALLBACKS);
                    } else {
                        node->flags &= 0xBFFF;
                        finished = 1;
                    }
                    if (finished == 1) {
                        g_PppCurrentHeapMgr = manager;
                        _pppAllFreePObject(slot);
                        node->flags &= 0x7FFF;
                        effect_list_remove(list, node);
                    } else if (node->partCallbacks != 0) {
                        pppCallObjectCallbacks(slot, node->partCallbacks, node);
                    }
                    if (node->attachment != 0) {
                        effect_vec_copy(node->attachment, &m.r[3]);
                        effect_sound_seq_update(node->attachment);
                    }
                    node->frame++;
                } else {
                    node->delay--;
                }
            }
            count++;
        }
        if (node == effect_list_iter_get(list)) {
            effect_list_iter_next(list);
        }
    }
    return count == 0;
}
