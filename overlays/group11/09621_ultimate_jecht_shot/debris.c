#include "shot_work.h"
#include "vu0.h"
#include "shared/battle/resident_api.h"

extern void Ch_ModelSetAlpha(struct Chr *chr, s32 mesh, float alpha);
extern void Ch_ElemSetReplaceMatrix(struct Chr *chr, s32 bone, void *matrix);

extern void (*g_ego_std_mat_rot_zyx_fn)(void *matrix, void *rotation);
extern int g_debris_bone_ids[];                /* bone of each piece */
extern int g_debris_model_part_ids[];                /* mesh of each piece */

/* A piece of the broken meteor flies away, turns and fades out. */
void jecht_shot_debris_piece_task(EgoTaskCall *call)
{
    EgoFloat4 v;
    EgoFloat4 matrix[4];
    DebrisPiece *piece = call->context;

    switch (piece->state) {
    case 0:
        piece->timer = MsRnd() % 20 + 40;
        piece->state++;
        /* fallthrough */
    case 1:
        if (piece->timer <= 0) {
            piece->alpha = 1.0f;
            piece->state++;
        }
        break;
    case 2:
        piece->alpha -= 0.05f;
        if (piece->alpha <= 0.0f) {
            piece->alpha = 0.0f;
            piece->state = 10000;
        }
        Ch_ModelSetAlpha(piece->model->chr, g_debris_model_part_ids[piece->index], piece->alpha);
        break;
    case 10000:
        ego_task_unlink(call->task);
        piece->state = 20000;
        break;
    }

    piece->velocity.y += 0.2f;
    sceVu0ScaleVector(&v, &piece->velocity, piece->speed);
    sceVu0AddVector(&piece->matrix[3], &piece->matrix[3], &v);
    piece->rotation.x += (int)(piece->spin.x * piece->speed);
    piece->rotation.y += (int)(piece->spin.y * piece->speed);
    piece->rotation.z += (int)(piece->spin.z * piece->speed);
    if (piece->speed >= 0.3f) {
        piece->speed *= 0.95f;
    }
    g_ego_std_mat_rot_zyx_fn(matrix, &piece->rotation);
    sceVu0MulMatrix(matrix, piece->matrix, matrix);
    sceVu0MulMatrix(piece->replacement, piece->toMeteor, matrix);
    Ch_ElemSetReplaceMatrix(piece->model->chr, g_debris_bone_ids[piece->index], piece->replacement);
    piece->timer--;
}
