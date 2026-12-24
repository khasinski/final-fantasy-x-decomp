#include "collapse_scene.h"

/* Position that follows a character. */
typedef struct ChrFollowPos {
    EgoVec position;
    u8 pad30[0x14];
    u8 b44;
    u8 pad45[0x0B];
} ChrFollowPos;

typedef struct CollapseDebris {
    EgoTask task;
    u8 pad18[8];
    EgoChr chr;                 /* 0x20 */
    ChrFollowPos chrPos;        /* 0xC0 */
    u32 state;                  /* 0x110 */
    u32 frames;                 /* 0x114 */
} CollapseDebris;

extern EgoNdPart g_tidus_fall_part;
extern EgoNdPart g_water_entry_parts[2];
extern EgoIVec g_water_surface_rot_vec_data;
extern EgoStdMat g_tidus_fall_mat;
extern EgoStdMat g_water_entry_mats[2];

extern void EgoChrPos2_init(void *);

static __inline__ void chr_follow_pos_init(ChrFollowPos *position, EgoNode *parent, EgoChr *chr)
{
    struct { ChrFollowPos *position; EgoNode *parent; EgoChr *chr; } m;
    m.position = position;
    m.parent = parent;
    m.chr = chr;
    EgoChrPos2_init(&m);
}

void geosgano_collapse_debris_task(EgoTaskCall *call)
{
    CollapseDebris *debris = call->context;
    int i;

    switch (debris->state) {
    case 0:
        ego_chr_init(&debris->chr, &g_scene_root, 0, 1);
        chr_follow_pos_init(&debris->chrPos, &g_scene_root, &debris->chr);
        debris->chrPos.b44 = 1;
        debris->state = 10;
        debris->frames = 0;
        break;
    case 10:
        if (debris->frames < 4) {
            break;
        }
        debris->state = 11;
    case 11:
        if (debris->frames < 80) {
            break;
        }
        ego_vec_init(&g_part_transform_vecs[1], &g_scene_root);
        g_part_transform_vecs[1].v.x = 1.0f;
        g_part_transform_vecs[1].v.y = 1.0f;
        g_part_transform_vecs[1].v.z = 1.0f;
        g_part_transform_vecs[1].v.w = 0.06000000238f;

        ego_vec_init(&g_part_transform_vecs[2], &g_scene_root);
        sceVu0CopyVector(&g_part_transform_vecs[2].v, &debris->chrPos.position.v);
        g_part_transform_vecs[2].v.y = Sg_GetSuimen() - 20.1f;
        ego_std_mat_init(&g_tidus_fall_mat, &g_scene_root, &g_root_mat, &g_part_transform_vecs[2], &g_root_rot, &g_part_transform_vecs[1]);
        ego_part_init(&g_tidus_fall_part, &g_effect_root, &g_tidus_fall_mat, g_particle_cfg, &g_particle_heap_mgr, 2);

        debris->state++;
        break;
    case 12:
        if (debris->chrPos.position.v.y < Sg_GetSuimen()) {
            break;
        }
        ego_part_free(&g_tidus_fall_part);
        ego_part_release(&g_tidus_fall_part);
        for (i = 0; i < 7; i++) {
            ego_part_free(&g_water_surface_parts[i]);
            ego_part_release(&g_water_surface_parts[i]);
        }

        ego_vec_init(&g_part_transform_vecs[3], &g_scene_root);
        g_part_transform_vecs[3].v.x = 1.0f;
        g_part_transform_vecs[3].v.y = 1.0f;
        g_part_transform_vecs[3].v.z = 1.0f;
        g_part_transform_vecs[3].v.w = 0.1f;

        ego_vec_init(&g_part_transform_vecs[4], &g_scene_root);
        sceVu0CopyVector(&g_part_transform_vecs[4].v, &debris->chrPos.position.v);
        g_part_transform_vecs[4].v.y += g_part_transform_vecs[3].v.y * 30.0f;
        ego_std_mat_init(&g_water_entry_mats[0], &g_scene_root, &g_root_mat, &g_part_transform_vecs[4], &g_root_rot, &g_part_transform_vecs[3]);
        ego_part_init(&g_water_entry_parts[0], &g_effect_root, &g_water_entry_mats[0], g_particle_cfg, &g_particle_heap_mgr, 0);

        g_part_transform_vecs[5].v.x = -101.5192413f;
        g_part_transform_vecs[5].v.y = -140.0f;
        g_part_transform_vecs[5].v.z = 119.7922821f;
        g_water_surface_rot_vec_data.v.x = 0;
        g_water_surface_rot_vec_data.v.y = -33280;
        g_water_surface_rot_vec_data.v.z = 0;
        ego_part_init(&g_water_entry_parts[1], &g_effect_root, &g_water_entry_mats[1], g_particle_cfg, &g_particle_heap_mgr, 9);

        debris->state = 10000;
        break;
    case 10000:
        ego_task_unlink(call->task);
        break;
    }
    debris->frames++;
}
