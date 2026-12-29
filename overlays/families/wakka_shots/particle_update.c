#include "shared/particle/particle_step.h"
#include "shared/sound/sound_and_fade.h"
#include "vu0.h"

#include "shared/battle/resident_api.h"
#include "shared/math/vector_ops.h"
extern P8PppMgr *g_PppCurrentHeapMgr;
extern float g_pppWorldMatrix[4][4];
extern float g_pppCameraMatrix[4][4];
extern float g_pppWorldViewMatrix[4][4];
extern float g_pppScreenMatrix[4][4];
extern float g_pppWorldScreenMatrix[4][4];
extern float g_pppChrScale[4];
extern s32 g_pppUpdatePaused;
extern u8 *g_pppPacketPtr;

extern void sceVu0CopyVectorXYZ(float *, float *);
extern void effect_copy_screen_camera_mtx(float *, float *);
extern s32 effect_sound_seq_update_gated(P8SoundSequence *);
extern void effect_vec_copy(P8SoundSequence *, float *);
extern int effect_list_remove(P8List *, P8PObj *);
extern void effect_list_iter_next(P8List *);
extern P8PObj *effect_list_iter_get(P8List *);

/* The links of a list seen as a node: prev is the head, val the cursor. */
static inline void effect_list_iter_begin(P8Node *ends)
{
    ends->val = ends->prev;
}

s32 particle_mgr_update_gated(P8PppMgr *manager, u8 *packet) {
    float mat[4][4];
    float id_mat[4][4];
    float vec[4];
    s32 count;
    P8PObj *cur;
    P8List *list;

    list = &manager->list;
    effect_list_iter_begin(&list->links.node);
    g_pppUpdatePaused = 1;
    count = 0;
    if (Sg_GetCurExecFrames() != 0) {
        g_pppUpdatePaused = 0;
    }
    g_PppCurrentHeapMgr = manager;
    if (packet != 0) {
        g_pppPacketPtr = packet;
    }

    effect_copy_screen_camera_mtx(&g_pppScreenMatrix[0][0], &g_pppCameraMatrix[0][0]);
    sceVu0UnitMatrix(&id_mat[0][0]);

    while ((cur = effect_list_iter_get(list)) != 0) {
        if (cur->flags & 0x8000) {
            if (!(cur->flags & 1)) {
                if (cur->delay == 0) {
                    Slot80 *slot = (Slot80 *)cur;
                    s32 ret;

                    if (Sg_GetCurExecFrames() != 0) {
                        if (cur->on_tick != 0) {
                            cur->on_tick(cur);
                        }
                        if (cur->on_frame != 0 && cur->trigger == cur->frame) {
                            cur->on_frame(cur);
                        }
                    }

                    switch (cur->mode) {
                    case 1:
                        sceVu0RotMatrix(&mat[0][0], &id_mat[0][0], cur->rot.f);
                        break;
                    case 2:
                        copy_vec(mat[0], cur->basis.matrix[0]);
                        copy_vec(mat[1], cur->basis.matrix[1]);
                        copy_vec(mat[2], cur->basis.matrix[2]);
                        copy_vec(mat[3], id_mat[3]);
                        break;
                    default:
                        sceVu0RotMatrixZ(&mat[0][0], &id_mat[0][0], cur->rot.f[2]);
                        sceVu0RotMatrixX(&mat[0][0], &mat[0][0], cur->rot.f[0]);
                        sceVu0RotMatrixY(&mat[0][0], &mat[0][0], cur->rot.f[1]);
                        break;
                    }

                    sceVu0ApplyMatrix(vec, &mat[0][0], cur->offset.f);
                    sceVu0ScaleVectorXYZ(mat[0], mat[0], cur->scale.f[0]);
                    sceVu0ScaleVectorXYZ(mat[1], mat[1], cur->scale.f[1]);
                    sceVu0ScaleVectorXYZ(mat[2], mat[2], cur->scale.f[2]);
                    mat[3][0] = cur->trans.f[0] + vec[0];
                    mat[3][1] = cur->trans.f[1] + vec[1];
                    mat[3][2] = cur->trans.f[2] + vec[2];
                    sceVu0CopyVectorXYZ(cur->position.f, mat[3]);
                    sceVu0CopyMatrix(&g_pppWorldMatrix[0][0], &mat[0][0]);
                    if (cur->slotCallbacks != 0) {
                        g_pppSlotCallbackTable = cur->slotCallbacks;
                    }
                    MMI_COPY_VEC_A3(g_pppChrScale, cur->color.f);
                    sceVu0MulMatrix(&g_pppWorldViewMatrix[0][0], &g_pppCameraMatrix[0][0], &g_pppWorldMatrix[0][0]);
                    sceVu0MulMatrix(&g_pppWorldScreenMatrix[0][0], &g_pppScreenMatrix[0][0], &g_pppWorldViewMatrix[0][0]);

                    if (!(cur->flags & 0x4000)) {
                        g_PppCurrentHeapMgr = manager;
                        ret = _pppRunPart(slot, PARTICLE_STEP_CALLBACKS);
                    } else {
                        cur->flags &= ~0x4000;
                        ret = 1;
                    }

                    if (ret == 1) {
                        g_PppCurrentHeapMgr = manager;
                        _pppAllFreePObject(slot);
                        cur->flags &= ~0x8000;
                        effect_list_remove(list, cur);
                    } else if (cur->partCallbacks != 0) {
                        pppCallObjectCallbacks(slot, cur->partCallbacks, cur);
                    }

                    if (Sg_GetCurExecFrames() != 0) {
                        if (cur->attachment != 0) {
                            effect_vec_copy(cur->attachment, mat[3]);
                            effect_sound_seq_update_gated(cur->attachment);
                        }
                        cur->frame++;
                    }
                } else {
                    if (Sg_GetCurExecFrames() != 0) {
                        cur->delay--;
                    }
                }
            }
            count++;
        }

        if (cur == effect_list_iter_get(list)) {
            effect_list_iter_next(list);
        }
    }

    return count == 0;
}
