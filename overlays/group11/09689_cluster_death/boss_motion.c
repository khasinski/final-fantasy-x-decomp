#include "death_work.h"
#include "scene_state.h"

extern void EgoChr_check_motion_thunk(void *);
extern void EgoChr_play_motion_thunk(void *);

static __inline__ void ego_chr_play_motion(EgoChr *chr, int motion)
{
    struct { EgoChr *chr; int motion; } m;
    m.chr = chr;
    m.motion = motion;
    EgoChr_play_motion_thunk(&m);
}

/* Motion 0x4A, then 0x4B as soon as the first one has ended. */
void ego_death_boss_motion_task(EgoTaskCall *call) {
    struct { EgoChr *chr; int ended; } check;
    DeathMotion *motion = call->context;

    switch (motion->state) {
    case 0:
        check.chr = motion->character;
        EgoChr_check_motion_thunk(&check);
        if (check.ended != 0) {
            ego_chr_play_motion(motion->character, 0x4B);
            motion->state++;
        }
        break;
    case 1:
        break;
    case 10000:
        ego_task_unlink(call->task);
        ego_task_free(call->task);
        motion->state = 20000;
        break;
    }
    motion->timer--;
}

void ego_death_boss_motion_start(DeathMotion *motion, EgoChr *character) {
    ego_task_init(&motion->task, ego_death_boss_motion_task, motion);
    ego_task_push_back(&g_task_tag, &motion->task);
    ego_chr_play_motion(character, 0x4A);

    motion->character = character;
    motion->state = 0;
}
