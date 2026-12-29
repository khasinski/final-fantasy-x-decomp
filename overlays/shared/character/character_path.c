#include "character_path.h"

#include "shared/battle/resident_api.h"
#include "shared/math/vector_ops.h"
#include "shared/battle/effect_api.h"
extern int MsSetChrPos(int, P8Point *);


void effect_chr_path_task(P8Task *task);

void effect_chr_path_start(void *pathArg, int idx, void *destArg, float fraction1, float fraction2, float fraction3, int frames)
{
    P8CharacterPath *path = pathArg;
    P8Point *destination = destArg;
    P8Point position;
    P8Point offset;
    int id;
    int i;
    P8Task *task;

    id = effect_target_get_chr_id(idx);
    MsGetChrPos(id, (float *)&position);
    copy_vec(&path->origin, &position);
    copy_vec(&path->destination, destination);
    sceVu0SubVector(&offset, destination, &position);

    {
        float z = 0.0f;
        path->control[0].z = z;
        path->control[0].y = z;
        path->control[0].x = z;
    }
    copy_vec(&path->control[4], &offset);
    sceVu0ScaleVector(&path->control[1], &offset, fraction1);
    sceVu0ScaleVector(&path->control[2], &offset, fraction2);
    sceVu0ScaleVector(&path->control[3], &offset, fraction3);

    for (i = 4; i >= 0; i--) {
        path->control[i].w = 1.0f;
    }

    path->characterId = id;
    path->remaining = frames;
    path->progress = 0.0f;
    path->increment = 1.0f / (float)frames;
    path->onStep = 0;
    path->onArrival = 0;
    path->delay = 0;
    path->flags = 0;

    task = effect_task_alloc(effect_chr_path_task);
    task->group = 1;
    task->arg.work = path;
    effect_task_enqueue(task);
}

void effect_chr_path_task(P8Task *task)
{
    P8Point pos;
    P8CharacterPath *path = task->arg.work;
    int motionDone;

    if (path->delay > 0) {
        if (path->flags & P8_PATH_RUN_SEQUENCE_DURING_DELAY) {
            effect_motion_seq_update(&path->motion);
        }
        path->delay--;
        return;
    }

    if (path->remaining > 0 && --path->remaining > 0) {
        float t = path->progress + path->increment;
        path->progress = t;
        pos.x = curve_blend_5pt(path->control[0].x, path->control[1].x, path->control[2].x, path->control[3].x, path->control[4].x, t);
        pos.y = curve_blend_5pt(path->control[0].y, path->control[1].y, path->control[2].y, path->control[3].y, path->control[4].y, t);
        pos.z = curve_blend_5pt(path->control[0].z, path->control[1].z, path->control[2].z, path->control[3].z, path->control[4].z, t);
        sceVu0AddVector(&pos, &path->origin, &pos);
    } else {
        copy_vec(&pos, &path->destination);
    }

    MsSetChrPos(path->characterId, &pos);

    if (path->remaining >= 0) {
        if (path->onStep != 0) {
            path->onStep(path);
        }
        if (path->remaining == 0) {
            if (path->onArrival != 0) {
                path->onArrival(path);
            }
            path->remaining--;
        }
    }

    motionDone = effect_motion_seq_update(&path->motion);
    if (path->remaining <= 0 && motionDone == 1) {
        path->flags |= P8_PATH_COMPLETE;
        effect_task_free(task);
    }
}
