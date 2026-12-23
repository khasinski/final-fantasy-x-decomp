#include "p6_fade_model.h"

extern void func_01B0E820(EgoFadeScale *msg);
extern void EgoChrOvr_mark_done(void *msg);
extern void EgoListItm_unlink(void *msg);

void power_wave_chr_glow_task(EgoFadeTask *a0)
{
    EgoFadeScale m0;      /* sp+0x00 */
    void *msg[2];    /* sp+0x20, sp+0x24 */
    EgoFadeModel *s0 = a0->work;

retry:
    switch (s0->state) {
        case 0:
            s0->speed0 = -40000;
            s0->speed1 = 80000;
            s0->accel0 = 0;
            s0->accel1 = 0;
            m0.target = s0->target;
            m0.x = 3.0f;
            m0.y = 3.0f;
            m0.z = 3.0f;
            m0.frames = 60;
            func_01B0E820(&m0);
            s0->state++;
            /* fallthrough */
        case 1:
            s0->draw.alpha += 4;
            if (s0->draw.alpha == 64) {
                s0->timer = 40;
                s0->state++;
            }
            break;
        case 2:
            if (s0->timer <= 0) {
                m0.target = s0->target;
                m0.x = 1.0f;
                m0.y = 1.0f;
                m0.z = 1.0f;
                m0.frames = 40;
                func_01B0E820(&m0);
                s0->state++;
            }
            break;
        case 3:
            s0->draw.alpha -= 4;
            if (s0->draw.alpha == 0) {
                s0->state = 10;
                goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            break;
        case 10:
            msg[0] = &s0->draw;
            EgoChrOvr_mark_done(&msg[0]);
            s0->timer = 2;
            s0->state++;
            /* fallthrough */
        case 11:
            if (s0->timer <= 0) {
                msg[1] = a0->task;
                EgoListItm_unlink(&msg[1]);
                s0->state = 20000;
            }
            break;
    }

    s0->draw.offset0 += s0->speed0;
    s0->draw.offset1 += s0->speed1;
    s0->speed0 += s0->accel0;
    s0->speed1 += s0->accel1;
    s0->timer--;
}
