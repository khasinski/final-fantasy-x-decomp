#include "trail_scene.h"
#include "vu0.h"

extern s32 D_01B00D2C;
extern void D_01B01F38(P8Task *);

extern void vec3_dir_to_pitch_yaw(void *, float *, float *);
extern float vec3_distance(float *, float *);

void func_01B021B0(void) {
    float pos[4];
    TrailGroup *blk = &D_01B0B398->group;
    TrailFlight *item = blk->items;
    s32 count = D_01B00D2C;
    s32 i;

    func_01B03E00(pos);

    for (i = 0; i < count; i++, item++) {
        P8Task *task;
        MMI_COPY_VEC_A3(item->start, pos);
        effect_target_get_pos(i, item->end, 4);
        vec3_dir_to_pitch_yaw(item->angles, item->start, item->end);
        item->remaining = (s32)(vec3_distance(item->start, item->end) / 6.0f);
        if (item->remaining < 0) {
            item->remaining = 1;
        }
        item->duration = item->remaining;
        {
            s32 kind = blk->mode;
            if (kind == 0) {
                func_01B01CE8(&item->trail);
            } else {
                func_01B02170(item, kind);
                MMI_COPY_VEC_A3(item->moving.rot.f, item->angles);
            }
        }
        item->target = i;
        task = effect_task_alloc(D_01B01F38);
        task->arg.work = item;
        effect_task_enqueue(task);
    }

    blk->count = count;
    blk->completed = 0;
    func_01B03E48();
}
