#include "scene.h"

void passado_chr_glow_task(EgoTaskCall *call)
{
    CharacterEffect *s = call->context;

top:
    switch (s->state) {
    case 0:
        s->draw.baseLevel -= 2;
        if (s->draw.baseLevel == 0x60) {
            s->timer = 26;
            s->state++;
        }
        break;
    case 1:
        if (s->timer > 0) {
            break;
        }
        s->state = 30;
        goto top; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 30:
        s->timer = 40;
        s->state++;
        /* fallthrough */
    case 31:
        if (s->timer > 0) {
            break;
        }
        s->pulses = 16;
        s->timer = 0;
        s->state++;
        goto top; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 32:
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
    case 33:
        s->draw.lightLevel -= 0x20;
        if (s->draw.lightLevel != 0) {
            break;
        }
        s->state = 10;
        goto top; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 10:
        s->timer = 20;
        s->state++;
        /* fallthrough */
    case 11:
        if (s->timer > 0) {
            break;
        }
        s->state++;
        break;
    case 12:
        s->draw.baseLevel += 2;
        if (s->draw.baseLevel == 0x80) {
            ego_chr_ovr_restore_chr(&s->draw);
            s->timer = 2;
            s->state++;
        }
        break;
    case 13:
        if (s->timer > 0) {
            break;
        }
        ego_task_unlink(call->task);
        s->state = 20000;
        break;
    }
    s->timer--;
}
