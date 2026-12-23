#include "total_annihilation.h"

void total_annihilation_laser_task(EgoTaskCall *call)
{
    Laser *laser = call->context;
    EgoFloat4 color;
    register int timer __asm__("$2"); /* DEBT(REG): the allocator takes another register for the timer */
    int fadeTimer;

retry:
    switch (laser->state) {
    case 0:
        if (laser->arc.state >= 0x50) {
            ego_part_init(&laser->part, &g_effect_root, &laser->mat, g_particle_cfg, &g_particle_heap_mgr, 1);
            laser->state = 0x10;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 0x10:
        laser->timer = 8;
        laser->state = 0x11;
        /* fallthrough */
    case 0x11:
        if (laser->timer <= 0) {
            laser->emitter.active = 1;
            laser->state = 0x40;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 0x40:
        laser->state = 0x41;
        laser->fadeTimer = 4;
        laser->timer = 0;
        /* fallthrough */
    case 0x41:
        if (laser->arc.state >= 0x80) {
            color.x = 1.0f;
            color.y = 1.0f;
            color.z = 1.0f;
            color.w = 0.0f;
            ego_part_start_color_fade(&laser->part, &color, 8);
            laser->state++;
        }
        /* fallthrough */
    case 0x42:
        if (laser->state >= 0x42 && laser->part.remaining <= 0) {
            laser->emitter.active = 0;
            laser->state++;
        }
        /* fallthrough */
    case 0x43:
        fadeTimer = laser->fadeTimer;
        if (fadeTimer <= 0) {
            if (laser->timer <= 0) {
                laser->timer = 2;
                laser->beam.spriteCount += 3;
            }
            if (laser->beam.spriteCount >= 0x30) {
                timer = 10;
                laser->timer = timer;
                laser->state++;
                goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
        timer = laser->timer;
        goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 0x44:
        if (laser->timer <= 0) {
            laser->state = 0x1000;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 0x1000:
        if ((laser->arc.state & 0x2000) && (laser->part.flags & 4)) {
            ego_std_mat_detach(&laser->mat);
            ego_std_mat_free(&laser->mat);
            ego_vec_detach(&laser->scale);
            ego_vec_free(&laser->scale);
            ego_line_pos_detach(&laser->hit);
            ego_line_pos_free(&laser->hit);
            ego_lzr_detach(&laser->beam);
            ego_lzr_free(&laser->beam);
            ego_lzr_mv_detach(&laser->emitter);
            ego_lzr_mv_free(&laser->emitter);
            ego_task_unlink(call->task);
            ego_task_free(call->task);
            laser->state = 0x2000;
            fadeTimer = laser->fadeTimer;
            timer = laser->timer;
            goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    }
    timer = laser->timer;
    fadeTimer = laser->fadeTimer;
done:
    laser->timer = timer - 1;
    timer = fadeTimer - 1;
    laser->fadeTimer = timer;
}
