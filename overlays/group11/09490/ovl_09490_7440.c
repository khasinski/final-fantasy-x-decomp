#include "particle_step.h"
#include "p8_effects.h"
#include "vu0.h"

#include "ovl_resident.h"
extern P8PppMgr *D_006A3924;
extern float D_006A3930[4][4];
extern float D_006A3970[4][4];
extern float D_006A39B0[4][4];
extern float D_006A3A70[4][4];
extern float D_006A3AB0[4][4];
extern float D_006A3BB0[4];
extern s32 D_006A3BC4;
extern u8 *D_006A3BCC;

extern void func_002DD3C0(float *, float *, float *);
extern void func_002DD948(float *, float *);
extern void func_01B06120(float *, float *);
extern void func_01B06B30(P8SoundSequence *);
extern void func_01B06CE0(P8SoundSequence *, float *);
extern void func_01B07BF8(P8List *, P8PObj *);
extern void func_01B07D28(P8List *);
extern P8PObj *func_01B07D88(P8List *);

s32 func_01B07440(P8PppMgr *manager, u8 *packet) {
    float mat[4][4];
    float id_mat[4][4];
    float vec[4];
    s32 count;
    P8PObj *cur;
    P8List *list;
    /* DEBT(REG): retain the identity matrix in s6 across matrix calls. */
    register float *id_p __asm__("$22");

    list = &manager->list;
    /* DEBT(ORDER): Keep the cursor reset before the simulation flag store. */
    *(P8Node **)&list->links.iter.cur = *(P8Node **)&manager->list.links.iter.head;
    D_006A3BC4 = 1;
    count = 0;
    if (func_00116068() != 0) {
        D_006A3BC4 = 0;
    }
    D_006A3924 = manager;
    if (packet != 0) {
        D_006A3BCC = packet;
    }

    func_01B06120(&D_006A3A70[0][0], &D_006A3970[0][0]);
    id_p = &id_mat[0][0];
    func_002DD128(id_p);

    while ((cur = func_01B07D88(list)) != 0) {
        if (cur->flags & 0x8000) {
            if (!(cur->flags & 1)) {
                if (cur->delay == 0) {
                    Slot80 *slot = (Slot80 *)cur;
                    s32 ret;

                    if (func_00116068() != 0) {
                        if (cur->on_tick != 0) {
                            cur->on_tick(cur);
                        }
                        if (cur->on_frame != 0 && cur->trigger == cur->frame) {
                            cur->on_frame(cur);
                        }
                    }

                    switch (cur->mode) {
                    case 1:
                        func_002DD3C0(&mat[0][0], id_p, cur->rot.f);
                        break;
                    case 2:
                        MMI_COPY_VEC_A3(mat[0], cur->basis.matrix[0]);
                        /* DEBT(FAKE): hand-scheduled row copy uses the destination already in s2. */
                        __asm__ volatile("lq $7, 0(%1)" : : "r"(mat[1]), "r"(cur->basis.matrix[1]), "g"(mat[1]) : "$7");
                        __asm__ volatile("sq $7, 0($18)" : : : "memory");
                        /* DEBT(ORDER): Keep lq/sq split on mat[2]/mat[3] so ee-gcc keeps mat[1] (sp+16) in v1 and mat[2] (sp+32) in s8 (merging swaps them). */
                        MMI_COPY_LQ_A3(mat[2], cur->basis.matrix[2]);
                        MMI_COPY_SQ_A3(mat[2]);
                        MMI_COPY_LQ_A3(mat[3], id_mat[3]);
                        MMI_COPY_SQ_A3(mat[3]);
                        break;
                    default:
                        func_002DD1C8(&mat[0][0], id_p, cur->rot.f[2]);
                        func_002DD270(&mat[0][0], &mat[0][0], cur->rot.f[0]);
                        func_002DD318(&mat[0][0], &mat[0][0], cur->rot.f[1]);
                        break;
                    }

                    func_002DCE08(vec, &mat[0][0], cur->offset.f);
                    func_002DD998(mat[0], mat[0], cur->scale.f[0]);
                    func_002DD998(mat[1], mat[1], cur->scale.f[1]);
                    func_002DD998(mat[2], mat[2], cur->scale.f[2]);
                    mat[3][0] = cur->trans.f[0] + vec[0];
                    mat[3][1] = cur->trans.f[1] + vec[1];
                    mat[3][2] = cur->trans.f[2] + vec[2];
                    func_002DD948(cur->position.f, mat[3]);
                    func_002DD0C0(&D_006A3930[0][0], &mat[0][0]);
                    if (cur->slotCallbacks != 0) {
                        g_pppSlotCallbackTable = cur->slotCallbacks;
                    }
                    MMI_COPY_VEC_A3(D_006A3BB0, cur->color.f);
                    func_002DCE38(&D_006A39B0[0][0], &D_006A3970[0][0], &D_006A3930[0][0]);
                    func_002DCE38(&D_006A3AB0[0][0], &D_006A3A70[0][0], &D_006A39B0[0][0]);

                    if (!(cur->flags & 0x4000)) {
                        D_006A3924 = manager;
                        ret = func_00267FA0(slot, PARTICLE_STEP_CALLBACKS);
                    } else {
                        cur->flags &= ~0x4000;
                        ret = 1;
                    }

                    if (ret == 1) {
                        D_006A3924 = manager;
                        func_00267530(slot);
                        cur->flags &= ~0x8000;
                        func_01B07BF8(list, cur);
                    } else if (cur->partCallbacks != 0) {
                        func_00268610(slot, cur->partCallbacks, cur);
                    }

                    if (func_00116068() != 0) {
                        if (cur->attachment != 0) {
                            func_01B06CE0(cur->attachment, mat[3]);
                            func_01B06B30(cur->attachment);
                        }
                        cur->frame++;
                    }
                } else {
                    if (func_00116068() != 0) {
                        cur->delay--;
                    }
                }
            }
            count++;
        }

        if (cur == func_01B07D88(list)) {
            func_01B07D28(list);
        }
    }

    return count == 0;
}
