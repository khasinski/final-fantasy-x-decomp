#include "collapse_scene.h"

typedef struct CollapseScene {
    EgoTask task;
    u32 state;                  /* 0x18 */
    float f1C;
    float f20;
    int index;                  /* 0x24 next piece */
    u32 frames;                 /* 0x28 */
} CollapseScene;

extern int g_water_surface_part_indices[];            /* particle of each piece */
extern u32 g_water_surface_start_frames[];            /* frame of each piece */
extern u_long128 g_water_surface_pos_table[];      /* position of each piece */
extern u_long128 g_water_surface_rot_table[];      /* rotation of each piece */
extern u_long128 g_water_surface_scale_table[];      /* scale of each piece */
extern EgoNdPart g_scene_start_part;
extern EgoStdMat g_scene_start_mat;

void geosgano_collapse_scene_task(EgoTaskCall *call)
{
    CollapseScene *scene = call->context;

    scene->f1C += 1.0f / 30.0f;
    scene->f20 += 1.0f / 30.0f;
    switch (scene->state) {
    case 0:
        scene->state = 10;
    case 10:
        ego_vec_init(&g_part_transform_vecs[0], &g_scene_root);
        g_part_transform_vecs[0].v.x = 1.0f;
        g_part_transform_vecs[0].v.y = 1.0f;
        g_part_transform_vecs[0].v.z = 1.0f;
        g_part_transform_vecs[0].v.w = 0.01f;
        ego_std_mat_init(&g_scene_start_mat, &g_scene_root, &g_root_mat, &g_root_pos, &g_root_rot, &g_part_transform_vecs[0]);
        ego_part_init(&g_scene_start_part, &g_effect_root, &g_scene_start_mat, g_particle_cfg, &g_particle_heap_mgr, 3);
        scene->frames = 0;
        scene->state = 1000;
        scene->index = 0;
        break;
    case 1000:
        if (scene->frames >= g_water_surface_start_frames[scene->index]) {
            ego_vec_init(&g_water_surface_scale_vecs[scene->index], &g_scene_root);
            *(u_long128 *)&g_water_surface_scale_vecs[scene->index].v = g_water_surface_scale_table[scene->index];
            ego_vec_init(&g_water_surface_pos_vecs[scene->index], &g_scene_root);
            *(u_long128 *)&g_water_surface_pos_vecs[scene->index].v = g_water_surface_pos_table[scene->index];
            g_water_surface_pos_vecs[scene->index].v.y = Sg_GetSuimen() - 0.1f;
            ego_ivec_init(&g_water_surface_rot_vecs[scene->index], &g_scene_root);
            *(u_long128 *)&g_water_surface_rot_vecs[scene->index].v = g_water_surface_rot_table[scene->index];
            ego_std_mat_init(&g_water_surface_mats[scene->index], &g_scene_root, &g_root_mat, &g_water_surface_pos_vecs[scene->index],
                             &g_water_surface_rot_vecs[scene->index], &g_water_surface_scale_vecs[scene->index]);
            ego_part_init(&g_water_surface_parts[scene->index], &g_effect_root, &g_water_surface_mats[scene->index], g_particle_cfg, &g_particle_heap_mgr,
                          g_water_surface_part_indices[scene->index]);
            scene->index++;
            if (scene->index >= 7) {
                scene->state++;
            }
        }
        break;
    case 1001:
        if ((int)scene->frames >= 35) {
            ego_part_free(&g_scene_start_part);
            ego_part_release(&g_scene_start_part);
            scene->state = 10000;
        }
        break;
    case 10000:
        ego_task_unlink(call->task);
        break;
    }
    scene->frames++;
}
