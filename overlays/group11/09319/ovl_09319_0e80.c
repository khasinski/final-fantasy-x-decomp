#include "vu0.h"
#include "p8_types.h"
#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
#define VEC_COPY(dst, src) MMI_COPY_VEC_A3(dst, src)

typedef struct {
    s32 w00;
    float f04;
    s32 w08;
    s32 w0C;
    P8Vec v10;
    u8 pad20[0x40];
    u8 sub60[0xA4];
    float f104;
    s32 w108;
    s32 w10C;
    s32 w110;
} Work09319_09319;

extern u8 g_target_sound_cmds[];
extern u8 effect_apply_damage_all[];
extern Work09319_09319 *g_scene_work;
extern P8PObj g_particles[];
extern u8 g_effect_oef2_data[];


extern void voodoo_draw_clone(P8Vec *, int);
extern void *effect_target_get_handle(int);
extern void effect_target_get_pos(int, P8Vec *, int);
extern void effect_target_make_scale_rot_mtx(int, P8Vec *, Work09319_09319 *);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_task_free(void *);
extern int particle_mgr_start(void *, P8PObj *, int, float, int, int, void *);

void voodoo_doll_task(void *task)
{
    P8Vec mat[4];
    float scale[4];
    int alpha = 128;
    Work09319_09319 *w = g_scene_work;
    P8PObj *eff;
    float s = w->f104;
    s32 cnt;

    scale[0] = s;
    scale[1] = s;
    scale[2] = s;
    cnt = --w->w10C;
    switch (w->w108) {
    case 0:
        if (cnt == 0) {
            w->w108 = 1;
            w->w10C = 60;
        }
        return;
    case 1:
        if (cnt == 0) {
            eff = &g_particles[3];
            particle_mgr_start(g_particle_mgr, eff, 3, 0.1f, 85, 0, 0);
            VEC_COPY(&eff->trans, &w->v10);
            *(eff->trans.f + 1) -= 4.5f;
            *(eff->rot.f + 1) = w->f04;
            eff = &g_particles[0];
            particle_mgr_start(g_particle_mgr, eff, 0, 0.18f, 95, 0, effect_apply_damage_all);
            effect_target_get_pos(0, &eff->trans, 1);
            *(eff->rot.f + 1) = effect_target_get_yaw(0);
            effect_sound_seq_init(w->sub60, g_effect_oef2_data, g_target_sound_cmds);
            eff->attachment = w->sub60;
            w->w10C = 90;
            w->w108 = 2;
        } else {
            float f2 = (float)cnt;
            float f3 = 60.0f;
            float f1 = 0.0f;
            float f0;
            f2 = f2 / f3;
            f0 = 1.0f;
            f0 = f0 - f2;
            f1 = f2 * f1;
            s = s * (f0 + f1);
            scale[0] = s;
            scale[1] = s;
            scale[2] = s;
            {
                s32 d = 60;
                alpha = (u8)(((d - cnt) * 128) / d);
            }
        }
        break;
    case 2:
        if (cnt == 0) {
            eff = &g_particles[1];
            particle_mgr_start(g_particle_mgr, eff, 1, 0.05f, 0, 0, 0);
            VEC_COPY(&eff->trans, &w->v10);
            *(eff->rot.f + 1) = w->f04;
            w->w10C = 40;
            w->w108 = 3;
            *(eff->trans.f + 1) -= 1.0f;
        }
        break;
    case 3:
        if (cnt == 0) {
            Ch_ClutDispose(effect_target_get_handle(1));
            Ch_Dispose(effect_target_get_handle(1));
            w->w110 = 1;
            effect_task_free(task);
            return;
        } else {
            float t = (float)cnt / 40.0f;
            float omt = 1.0f - t;
            float sy = s * (omt * 0.0f + t);
            float sxz = s * (omt * 2.0f + t);
            scale[1] = sy;
            scale[0] = sxz;
            scale[2] = sxz;
            alpha = (u8)((cnt * 128) / 40);
        }
        break;
    }
    effect_target_make_scale_rot_mtx(1, mat, w);
    sceVu0ScaleVectorXYZ(&mat[0], &mat[0], scale[0]);
    sceVu0ScaleVectorXYZ(&mat[1], &mat[1], scale[1]);
    sceVu0ScaleVectorXYZ(&mat[2], &mat[2], scale[2]);
    VEC_COPY(&mat[3], &w->v10);
    voodoo_draw_clone(mat, alpha);
}
