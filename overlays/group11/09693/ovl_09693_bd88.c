#include "p6_fade_model.h"

extern void func_01B0E858(void *);
extern void EgoChrOvr_mark_done(void *);
extern void EgoListItm_unlink(void *);

void power_wave_chr_glow_task(EgoFadeTask *s1) {
    EgoFadeScale m;
    void *m0[1];
    void *m1[1];
    EgoFadeModel *s0 = s1->work;

loop:
    switch (s0->state) {
    case 0:
        s0->speed0 = -0x9C40;
        s0->speed1 = 0x13880;
        s0->accel0 = 0;
        s0->accel1 = 0;
        m.target = s0->target;
        m.x = 3.0f;
        m.y = 3.0f;
        m.z = 3.0f;
        m.frames = 0x3C;
        func_01B0E858(&m);
        s0->state += 1;
    case 1:
        s0->draw.alpha += 4;
        if (s0->draw.alpha == 0x40) {
            s0->timer = 0x28;
            s0->state += 1;
        }
        break;
    case 2:
        if (s0->timer <= 0) {
            m.target = s0->target;
            m.x = 1.0f;
            m.y = 1.0f;
            m.z = 1.0f;
            m.frames = 0x28;
            func_01B0E858(&m);
            s0->state += 1;
        }
        break;
    case 3:
        s0->draw.alpha -= 4;
        if (s0->draw.alpha == 0) {
            s0->state = 10;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 10:
        m0[0] = &s0->draw;
        EgoChrOvr_mark_done(m0);
        s0->timer = 2;
        s0->state += 1;
    case 11:
        if (s0->timer <= 0) {
            m1[0] = s1->task;
            EgoListItm_unlink(m1);
            s0->state = 20000;
        }
        break;
    }

    s0->draw.offset0 += s0->speed0;
    s0->draw.offset1 += s0->speed1;
    s0->speed0 += s0->accel0;
    s0->speed1 += s0->accel1;
    s0->timer -= 1;
}
