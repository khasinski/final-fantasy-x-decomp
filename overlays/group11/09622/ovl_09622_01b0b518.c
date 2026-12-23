#include "paired_effect.h"

void func_01B0D7B8(void *);
void EgoNode_detach(void *);
void EgoListItm_unlink(void *);

void power_wave_dual_beam_task(PairedEffectTask *arg)
{
    PairedEffect *w = arg->work;

    for (;;) {
        switch (w->state) {
        case 0:
            w->timer = 5;
            w->state++;
        case 1:
            if (w->timer <= 0) {
                PairPalette *d = &D_01B004F0[w->side];
                d->f24 += 0.05f;
                if (d->f24 >= 0.7f) {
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
                void *m0[1];
                void *m1[1];
                void *m2[1];
                void *m3[1];
                m0[0] = &w->emitter[0];
                EgoNode_detach(m0);
                m1[0] = &w->emitter[0];
                func_01B0D7B8(m1);
                m2[0] = &w->emitter[1];
                EgoNode_detach(m2);
                m3[0] = &w->emitter[1];
                func_01B0D7B8(m3);
                w->state = 20;
                continue;
            } else {
                D_01B004F0[w->side].col[0] = (u8)((float)D_01B004F0[w->side].col[0] * w->fade);
                D_01B004F0[w->side].col[1] = (u8)((float)D_01B004F0[w->side].col[1] * w->fade);
                D_01B004F0[w->side].col[2] = (u8)((float)D_01B004F0[w->side].col[2] * w->fade);
                D_01B004F0[w->side].col[3] = (u8)((float)D_01B004F0[w->side].col[3] * w->fade);
                D_01B004F0[w->side].col[4] = (u8)((float)D_01B004F0[w->side].col[4] * w->fade);
                D_01B004F0[w->side].col[5] = (u8)((float)D_01B004F0[w->side].col[5] * w->fade);
                D_01B004F0[w->side].col[6] = (u8)((float)D_01B004F0[w->side].col[6] * w->fade);
                D_01B004F0[w->side].col[7] = (u8)((float)D_01B004F0[w->side].col[7] * w->fade);
            }
            break;
        case 20:
            {
                void *m4[1];
                m4[0] = arg->task;
                EgoListItm_unlink(m4);
                w->state = 20000;
            }
            break;
        }
        w->timer--;
        break;
    }
}
