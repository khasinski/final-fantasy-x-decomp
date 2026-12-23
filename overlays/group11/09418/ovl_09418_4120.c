#include "collapse_scene.h"

typedef struct CollapseScene {
    EgoTask task;
    u32 state;                  /* 0x18 */
    float f1C;
    float f20;
    int index;                  /* 0x24 next piece */
    u32 frames;                 /* 0x28 */
} CollapseScene;

extern int D_01B005F0[];            /* particle of each piece */
extern u32 D_01B00610[];            /* frame of each piece */
extern u_long128 D_01B00630[];      /* position of each piece */
extern u_long128 D_01B006A0[];      /* rotation of each piece */
extern u_long128 D_01B00710[];      /* scale of each piece */
extern EgoNdPart D_01B00BA0;
extern EgoStdMat D_01B01A80;

void geosgano_collapse_scene_task(EgoTaskCall *call)
{
    CollapseScene *scene = call->context;

    scene->f1C += 1.0f / 30.0f;
    scene->f20 += 1.0f / 30.0f;
    switch (scene->state) {
    case 0:
        scene->state = 10;
    case 10:
        ego_vec_init(&D_01B016F0[0], &D_01B00B58);
        D_01B016F0[0].v.x = 1.0f;
        D_01B016F0[0].v.y = 1.0f;
        D_01B016F0[0].v.z = 1.0f;
        D_01B016F0[0].v.w = 0.01f;
        ego_std_mat_init(&D_01B01A80, &D_01B00B58, &D_01B00930, &D_01B008A0, &D_01B00900, &D_01B016F0[0]);
        ego_part_init(&D_01B00BA0, &D_01B00B78, &D_01B01A80, D_01B0F4FC, &D_01B0F4D0, 3);
        scene->frames = 0;
        scene->state = 1000;
        scene->index = 0;
        break;
    case 1000:
        if (scene->frames >= D_01B00610[scene->index]) {
            ego_vec_init(&D_01B005DC[scene->index], &D_01B00B58);
            *(u_long128 *)&D_01B005DC[scene->index].v = D_01B00710[scene->index];
            ego_vec_init(&D_01B005D8[scene->index], &D_01B00B58);
            *(u_long128 *)&D_01B005D8[scene->index].v = D_01B00630[scene->index];
            D_01B005D8[scene->index].v.y = Sg_GetSuimen() - 0.1f;
            ego_ivec_init(&D_01B005E0[scene->index], &D_01B00B58);
            *(u_long128 *)&D_01B005E0[scene->index].v = D_01B006A0[scene->index];
            ego_std_mat_init(&D_01B005E8[scene->index], &D_01B00B58, &D_01B00930, &D_01B005D8[scene->index],
                             &D_01B005E0[scene->index], &D_01B005DC[scene->index]);
            ego_part_init(&D_01B005E4[scene->index], &D_01B00B78, &D_01B005E8[scene->index], D_01B0F4FC, &D_01B0F4D0,
                          D_01B005F0[scene->index]);
            scene->index++;
            if (scene->index >= 7) {
                scene->state++;
            }
        }
        break;
    case 1001:
        if ((int)scene->frames >= 35) {
            ego_part_free(&D_01B00BA0);
            ego_part_release(&D_01B00BA0);
            scene->state = 10000;
        }
        break;
    case 10000:
        ego_task_unlink(call->task);
        break;
    }
    scene->frames++;
}
