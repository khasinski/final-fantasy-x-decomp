#include "effect_target_table.h"
#include "paired_scene.h"
#include "vu0.h"

#include "ovl_resident.h"
#include "p1_overlay.h"
extern EffectTargetTable g_targets;
extern Scene9478 *g_scene;

extern void effect_gs_restore_zbuf_clamp_fog(P8Task *unused);
extern void effect_gs_restore_zbuf(void);
extern void mesh_draw_lit(void *mesh, float matrix[4][4], void *vertices, int alpha);
extern void zanmato_spawn_slice_sparks(int idx, int alpha, float height);
extern void *effect_target_get_chr_id(int idx);
extern void *effect_target_get_handle(int idx);
extern void effect_target_set_motion_speed(int idx, int speed);
extern void effect_apply_damage(void *p, int a1);
extern void effect_task_free(P8Task *task);
extern void mtx_rot_zxy(float transform[4][4], float *rot);


static inline void wrap_add(float *p, float d) {
    float v = *p + d;
    if (v > 3.1415927f) {
        v -= 6.2831855f;
    } else if (v < -3.1415927f) {
        v += 6.2831855f;
    }
    *p = v;
}

static inline void vu0_add_xyz(float *dst, float *src) {
    VU0_ADD_XYZ_INPLACE(dst, src);
}

void zanmato_sliced_targets_task(P8Task *task) {
    float base[4][4];
    float rotated[4][4];
    float offset[4];
    Scene9478 *work;
    ReflectionItem *item;
    int i;
    void *chr;

    effect_gs_restore_zbuf_clamp_fog(task);
    work = g_scene;
    item = work->scene.effects.items;

    for (i = 1; i < g_targets.count; i++, item++) {
        if (item->mode == 0) {
            if (item->delay > 0) {
                item->delay--;
                if (item->delay == 0) {
                    effect_target_set_motion_speed(i, -1);
                    effect_apply_damage(effect_target_get_chr_id(i), 0);
                }
            }
            continue;
        }

        if (item->delay > 0) {
            item->delay--;
            if (item->delay == 0) {
                effect_apply_damage(effect_target_get_chr_id(i), 0);
            }
        } else {
            wrap_add(&item->rot[0], item->drot[0]);
            wrap_add(&item->rot[1], item->drot[1]);
            wrap_add(&item->rot[2], item->drot[2]);

            if (item->fadeDelay > 0) {
                item->fadeDelay--;
            } else {
                if (item->fadeFrames > 0) {
                    item->fadeFrames--;
                    if (item->fadeFrames == 0) {
                        for (i = 1; i < g_targets.count; i++) {
                            effect_target_set_motion_speed(i, -1);
                        }
                        work->scene.reflectionTask = 0;
                        effect_task_free(task);
                        return;
                    }
                }
                {
                    int denom = 30;
                    item->alpha = (item->fadeFrames * 128) / denom;
                }
            }

            item->m0[3][1] -= item->speed;
            item->speed -= item->deceleration;
            zanmato_spawn_slice_sparks(i, item->alpha, item->height);
        }

        chr = effect_target_get_handle(i);
        Ch_TextureSetImageBase(chr, -1, 0x3C00);
        Ch_TextureSetClutBase(chr, -1, 0x2EE0);
        Ch_TextureLoadImage(chr, -1);
        Ch_TextureLoadClut(chr, -1);

        sceVu0UnitMatrix(rotated);
        mtx_rot_zxy(rotated, item->rot);
        sceVu0UnitMatrix(base);
        base[3][1] = item->planeY;
        sceVu0MulMatrix(rotated, base, rotated);
        sceVu0ApplyMatrix(rotated[3], rotated, base[3]);
        sceVu0CopyMatrix(base, item->m0);
        sceVu0MulMatrix(rotated, base, rotated);

        offset[0] = 0.0f;
        offset[1] = item->planeY * -2.0f;
        offset[2] = 0.0f;
        offset[3] = 1.0f;
        base[3][0] = 0.0f;
        base[3][1] = 0.0f;
        base[3][2] = 0.0f;
        sceVu0ApplyMatrix(offset, base, offset);
        vu0_add_xyz(rotated[3], offset);

        mesh_draw_lit(item->upperMesh, rotated, item->vertices, item->alpha);
        sceVu0CopyMatrix(base, item->m1);
        mesh_draw_lit(item->lowerMesh, base, item->vertices, item->alpha);

        Ch_TextureSetImageBase(chr, -1, -1);
        Ch_TextureSetClutBase(chr, -1, -1);
    }

    effect_gs_restore_zbuf();
}
