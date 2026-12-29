#include "shared/ego/task_and_control_init.h"
#include "paired_effect.h"

void power_wave_dual_beam_task(EgoTaskCall *call)
{
    PairedEffect *w = call->context;

    for (;;) {
        switch (w->state) {
        case 0:
            w->timer = 5;
            w->state++;
        case 1:
            if (w->timer <= 0) {
                PairPalette *d = &g_beam_path_cfgs[w->side];
                d->lerp += 0.05f;
                if (d->lerp >= 0.7f) {
                    w->state = 10;
                    continue;
                }
            }
            break;
        case 10:
            w->timer = 30;
            w->count = 1;
            w->state++;
        case 11:
            if (w->timer <= 0) {
                if (w->count == 0) {
                    w->state = 40;
                    continue;
                }
                w->count--;
                w->timer = 15;
            }
            break;
        case 40:
            w->timer = 14;
            w->state++;
            break;
        case 41:
            if (w->timer <= 0) {
                w->fade = 1.0f;
                w->state++;
                continue;
            }
            break;
        case 42:
            w->fade -= 0.05f;
            if (w->fade <= 0.0f) {
                ego_node_detach(&w->emitter[0].node);
                ego_node_free(&w->emitter[0].node);
                ego_node_detach(&w->emitter[1].node);
                ego_node_free(&w->emitter[1].node);
                w->state = 20;
                continue;
            } else {
                g_beam_path_cfgs[w->side].col[0] = (u8)((float)g_beam_path_cfgs[w->side].col[0] * w->fade);
                g_beam_path_cfgs[w->side].col[1] = (u8)((float)g_beam_path_cfgs[w->side].col[1] * w->fade);
                g_beam_path_cfgs[w->side].col[2] = (u8)((float)g_beam_path_cfgs[w->side].col[2] * w->fade);
                g_beam_path_cfgs[w->side].col[3] = (u8)((float)g_beam_path_cfgs[w->side].col[3] * w->fade);
                g_beam_path_cfgs[w->side].col[4] = (u8)((float)g_beam_path_cfgs[w->side].col[4] * w->fade);
                g_beam_path_cfgs[w->side].col[5] = (u8)((float)g_beam_path_cfgs[w->side].col[5] * w->fade);
                g_beam_path_cfgs[w->side].col[6] = (u8)((float)g_beam_path_cfgs[w->side].col[6] * w->fade);
                g_beam_path_cfgs[w->side].col[7] = (u8)((float)g_beam_path_cfgs[w->side].col[7] * w->fade);
            }
            break;
        case 20:
            ego_task_unlink(call->task);
            w->state = 20000;
            break;
        }
        w->timer--;
        break;
    }
}
