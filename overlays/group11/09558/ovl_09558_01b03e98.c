#include "model_node.h"

void EgoListItm_unlink(void *a0);

void passado_chr_glow_task(CharacterTask *task)
{
    CharacterEffect *s = task->work;

top:
    switch (s->state) {
    case 0:
        s->draw.baseLevel -= 2;
        if (s->draw.baseLevel == 0x60) {
            s->timer = 0x1A;
            s->state++;
        }
        break;
    case 1:
        if (s->timer > 0) {
            break;
        }
        s->state = 0x1E;
        goto top; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 0x1E:
        s->timer = 0x28;
        s->state++;
    case 0x1F:
        if (s->timer > 0) {
            break;
        }
        s->pulses = 0x10;
        s->timer = 0;
        s->state++;
        goto top; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 0x20:
        if (s->draw.lightLevel != 0) {
            s->draw.lightLevel -= 0x20;
        }
        if (s->timer > 0) {
            break;
        }
        s->draw.lightLevel = 0x80;
        if (--s->pulses != 0) {
            s->timer = 6;
        } else {
            s->state++;
        }
        break;
    case 0x21:
        s->draw.lightLevel -= 0x20;
        if (s->draw.lightLevel != 0) {
            break;
        }
        s->state = 0xA;
        goto top; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 0xA:
        s->timer = 0x14;
        s->state++;
    case 0xB:
        if (s->timer > 0) {
            break;
        }
        s->state++;
        break;
    case 0xC:
        s->draw.baseLevel += 2;
        if (s->draw.baseLevel == 0x80) {
            CharacterDraw *arg = &s->draw;
            EgoChrOvr_restore_chr(&arg);
            s->timer = 2;
            s->state++;
        }
        break;
    case 0xD:
        if (s->timer > 0) {
            break;
        }
        {
            void *arg = task->task;
            EgoListItm_unlink(&arg);
        }
        s->state = 0x4E20;
        break;
    }
    s->timer--;
}
