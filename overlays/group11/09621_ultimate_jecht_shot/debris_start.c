#include "shot_work.h"
#include "vu0.h"
#include "shared/battle/resident_api.h"

extern EgoTaskTag g_task_tag;
extern int g_debris_bone_ids[];                /* bone of each piece */

extern void jecht_shot_debris_piece_task(EgoTaskCall *);

/* Piece `index` of the model flies away from `center`. */
void jecht_shot_debris_piece_start(DebrisPiece *piece, EgoChr *model, int index, EgoFloat4 *center,
                                   EgoFloat4 *toMeteor)
{
    EgoFloat4 direction;

    ego_task_init(&piece->task, jecht_shot_debris_piece_task, piece);
    ego_task_push_back(&g_task_tag, &piece->task);
    ego_chr_get_bone_mtx(model, g_debris_bone_ids[index], piece->matrix);
    sceVu0SubVector(&direction, &piece->matrix[3], center);
    sceVu0Normalize(&direction, &direction);
    sceVu0ScaleVector(&piece->velocity, &direction, 5.0f);
    piece->velocity.w = 0.0f;
    piece->velocity.y += -2.0f;
    piece->rotation.x = 0;
    piece->rotation.y = 0;
    piece->rotation.z = 0;
    piece->spin.x = (MsRnd() & 0x7FF) - 0x400;
    piece->spin.y = (MsRnd() & 0x7FF) - 0x400;
    piece->spin.z = (MsRnd() & 0x7FF) - 0x400;
    piece->toMeteor = toMeteor;
    piece->index = index;
    piece->model = model;
    piece->speed = 1.0f;
    piece->state = 0;
}
