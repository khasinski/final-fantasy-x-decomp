/* Group 11 effect 09629: the model of Auron drawn a second time over him, with a moving texture. */
#include "shared/ego/character/model_fade.h"

/* A step that goes on at once calls the function again; the compiler makes a jump of it. */
static inline void draws_sword_chr_glow_step(EgoTaskCall *call, EgoFadeModel *work)
{
    switch (work->state) {
        case 0:
            work->speed0 = 200000;
            work->accel0 = 20000;
            work->accel1 = 2000;
            work->state++;
            work->speed1 = 0;
            /* fallthrough */
        case 1:
            work->draw.alpha += 4;
            if (work->draw.alpha == 80) {
                work->accel0 = -5000;
                work->accel1 = -500;
                work->timer = 60;
                work->state++;
            }
            break;
        case 2:
            if (work->timer <= 0) {
                work->accel0 = 10000;
                work->accel1 = 1000;
                work->timer = 30;
                work->state++;
            }
            break;
        case 3:
            if (work->timer <= 0) {
                work->timer = 240;
                work->state++;
                work->accel0 = 0;
                work->accel1 = 0;
            }
            break;
        case 4:
            if (work->timer <= 0) {
                work->state++;
            }
            break;
        case 5:
            work->draw.alpha -= 4;
            if (work->draw.alpha == 0) {
                work->state = 10;
                draws_sword_chr_glow_step(call, work);
                return;
            }
            break;
        case 10:
            ego_chr_ovr_mark_done(&work->draw);
            work->timer = 2;
            work->state++;
            /* fallthrough */
        case 11:
            if (work->timer <= 0) {
                ego_task_unlink(call->task);
                work->state = 20000;
            }
            break;
    }

    work->draw.offset0 -= work->speed0;
    work->draw.offset1 -= work->speed1;
    work->speed0 += work->accel0;
    work->speed1 += work->accel1;
    work->timer--;
}

void draws_sword_chr_glow_task(EgoTaskCall *call)
{
    EgoFadeModel *work = call->context;
    draws_sword_chr_glow_step(call, work);
}
