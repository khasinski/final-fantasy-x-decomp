#include "shared/ego/character/model_fade.h"

void power_wave_chr_glow_task(EgoTaskCall *call)
{
    EgoFadeModel *w = call->context;

loop:
    switch (w->state) {
    case 0:
        w->speed0 = -40000;
        w->speed1 = 80000;
        w->accel0 = 0;
        w->accel1 = 0;
        ego_chr_set_shade_color(w->target, 3.0f, 3.0f, 3.0f, 60);
        w->state++;
        /* fallthrough */
    case 1:
        w->draw.alpha += 4;
        if (w->draw.alpha == 64) {
            w->timer = 40;
            w->state++;
        }
        break;
    case 2:
        if (w->timer <= 0) {
            ego_chr_set_shade_color(w->target, 1.0f, 1.0f, 1.0f, 40);
            w->state++;
        }
        break;
    case 3:
        w->draw.alpha -= 4;
        if (w->draw.alpha == 0) {
            w->state = 10;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10:
        ego_chr_ovr_mark_done(&w->draw);
        w->timer = 2;
        w->state++;
        /* fallthrough */
    case 11:
        if (w->timer <= 0) {
            ego_task_unlink(call->task);
            w->state = 20000;
        }
        break;
    }

    w->draw.offset0 += w->speed0;
    w->draw.offset1 += w->speed1;
    w->speed0 += w->accel0;
    w->speed1 += w->accel1;
    w->timer--;
}
