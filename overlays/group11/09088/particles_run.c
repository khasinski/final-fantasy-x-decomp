#include "shared/particle/particle_step.h"
#include "ffx/types.h"
#include "shared/target/target_list_scene.h"

#include "vu0.h"
#include "shared/math/vector_ops.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"

extern u8 g_pppChrScale[];
extern void *g_pppPacketPtr;

extern void _pppStartPart(Slot80 *, s32, PppPdt *, s32);
extern void particle_obj_init(void *, s32, s32, void *);
extern void effect_copy_screen_camera_mtx(void *, void *);
extern void sceVu0CopyVectorXYZ(void *, void *);
extern s32 effect_sound_seq_update_2d(SoundSequence *);

SceneParticle *particle_mgr_start(ParticleManager *mgr, SceneParticle *obj, s32 idx, float scale, s32 delay, s32 trigger, void *on_frame)
{
    obj->position[0] = obj->position[1] = obj->position[2] = 0.0f;
    obj->position[3] = 1.0f;
    obj->scaleX = obj->scaleY = obj->scaleZ = obj->scaleW = scale;
    g_PppCurrentHeapMgr = mgr;
    obj->angles[0] = obj->angles[1] = obj->angles[2] = obj->angles[3] = 0;
    _pppStartPart((Slot80 *)obj, 0x1000, PARTICLE_PART(mgr->cfg->parts, idx), 1);
    particle_obj_init(obj, delay, trigger, on_frame);
    effect_list_push_back(&mgr->list, obj);
    return obj;
}

s32 particle_mgr_update_2d_sound(ParticleManager *mgr, void *packet)
{
    float m00[4][4];
    float m40[4][4];
    float v80[4];
    s32 cnt;
    P8List *list = &mgr->list;
    SceneParticle *e;
    float (*m40p)[4];

    list->links.iter.cur = list->links.node.prev;
    cnt = 0;
    g_PppCurrentHeapMgr = mgr;
    if (packet != 0) {
        g_pppPacketPtr = packet;
    }
    effect_copy_screen_camera_mtx(g_pppScreenMatrix, g_pppCameraMatrix);
    m40p = m40;
    sceVu0UnitMatrix(m40p);

    while ((e = effect_list_iter_get(list)) != 0) {
        if (e->flags & 0x8000) {
            if (!(e->flags & 1)) {
                if (e->delay == 0) {
                    Slot80 *slot = (Slot80 *)e;
                    if (e->onTick != 0) {
                        e->onTick(e);
                    }
                    if (e->onFrame != 0 && e->trigger == e->frame) {
                        e->onFrame(e);
                    }
                    switch (e->mode) {
                    case 1:
                        sceVu0RotMatrix(m00, m40p, e->rotation);
                        break;
                    case 2:
                        MMI_COPY_VEC_A3_SRC_FIRST(m00[0], e->basisX);
                        copy_vec(m00[1], e->basisY);
                        copy_vec(m00[2], e->basisZ);
                        copy_vec(m00[3], m40[3]);
                        break;
                    default:
                        sceVu0RotMatrixZ(m00, m40p, e->rotation[2]);
                        sceVu0RotMatrixX(m00, m00, e->rotation[0]);
                        sceVu0RotMatrixY(m00, m00, e->rotation[1]);
                        break;
                    }
                    sceVu0ApplyMatrix(v80, m00, e->offset);
                    sceVu0ScaleVectorXYZ(m00[0], m00[0], e->scaleX);
                    sceVu0ScaleVectorXYZ(m00[1], m00[1], e->scaleY);
                    sceVu0ScaleVectorXYZ(m00[2], m00[2], e->scaleZ);
                    m00[3][0] = e->translation[0] + v80[0];
                    m00[3][1] = e->translation[1] + v80[1];
                    m00[3][2] = e->translation[2] + v80[2];
                    sceVu0CopyVectorXYZ(e->position, m00[3]);
                    sceVu0CopyMatrix(g_pppWorldMatrix, m00);
                    if (e->slotCallbacks != 0) {
                        g_pppSlotCallbackTable = e->slotCallbacks;
                    }
                    copy_vec(g_pppChrScale, e->color);
                    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
                    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
                    g_PppCurrentHeapMgr = mgr;
                    if (_pppRunPart(slot, PARTICLE_STEP_CALLBACKS) == 1) {
                        g_PppCurrentHeapMgr = mgr;
                        _pppAllFreePObject(slot);
                        e->flags &= 0x7FFF;
                        effect_list_remove(list, e);
                    } else if (e->partCallbacks != 0) {
                        pppCallObjectCallbacks(slot, e->partCallbacks, 0);
                    }
                    if (e->sound != 0) {
                        if (effect_sound_seq_update_2d(e->sound) == 1) {
                            e->sound = 0;
                        }
                    }
                    e->frame++;
                } else {
                    e->delay--;
                }
            }
            cnt++;
        }
        if (e == effect_list_iter_get(list)) {
            effect_list_iter_next(list);
        }
    }

    return cnt == 0;
}
