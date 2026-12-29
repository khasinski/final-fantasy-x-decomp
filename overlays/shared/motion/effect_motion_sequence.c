#include "motion_sequence.h"
/* Shared 09053-family helper (TU rank 13, 215 containers): motion script step. */
#include "shared/particle/effect_particle_api.h"

extern int g_targets_effect_id; /* Packed battle character id and kind. */
extern int MsEffectCheckMotion(int);
extern int Ch_GetWaitMotion(void *);
extern void effect_motion_seq_set_speed(P8Motion *, int);
extern void Ch_MotionSetNextHokan(void *, int);
extern void effect_target_cloth_reset(int);
extern void MsEffectPlayEndMotion(int arg);
extern int MsEffectSetMotion(int id, int b);
extern void Ch_ResetMotion(void *);
extern void Ch_SetSequence(void *, int);
extern void Ch_SetSysMotion(void *, int, int);
extern int Ch_GetSeqFrame(void *);
extern void effect_motion_seq_end(P8Motion *, int);

int effect_motion_seq_update(P8Motion *m)
{
    int ready;
    const P8MotCmd *c;
    int wait_val;

    if (m->done == 1) {
        return 1;
    }
    if (m->wait == 0) {
        m->timer++;
        if (m->kind == 0) {
            ready = MsEffectCheckMotion(m->slot);
        } else {
            int r = 1;
            if (Ch_GetWaitMotion((void *)m->handle) != 0) {
                r = 0;
            }
            ready = r;
        }
    } else {
        m->wait--;
        ready = (m->wait == 0);
    }
    if (!ready) {
        return m->done;
    }
    for (;;) {
        c = &m->cmds[++m->pc];
        switch (c->cmd) {
        case -2:
            effect_motion_seq_set_speed(m, c->arg);
            continue;
        case -3:
            Ch_MotionSetNextHokan((void *)m->handle, 0);
            continue;
        case -4:
            effect_target_cloth_reset(m->id);
            continue;
#ifndef FFX_EFFECT_JP
        case -5:
            MsEffectPlayEndMotion(g_targets_effect_id);
            wait_val = 1;
            break;
#endif
        case -1:
            wait_val = 1;
            break;
        default:
            switch (m->kind) {
            case 0:
                wait_val = MsEffectSetMotion(m->slot, c->cmd);
                break;
            case 1:
                Ch_ResetMotion((void *)m->handle);
                Ch_SetSequence((void *)m->handle, c->cmd);
                wait_val = Ch_GetSeqFrame((void *)m->handle);
                break;
            case 2:
                Ch_ResetMotion((void *)m->handle);
                Ch_SetSysMotion((void *)m->handle, 1, c->cmd);
                wait_val = Ch_GetSeqFrame((void *)m->handle);
                break;
            default:
                wait_val = 1;
                break;
            }
            break;
        }
        switch (c->arg) {
        case -1:
            effect_motion_seq_end(m, 0);
            break;
        case -2:
            m->wait = 0;
            m->timer = 0;
            break;
        case -3:
            effect_motion_seq_end(m, 1);
            break;
        case -4:
            m->done = 1;
            break;
        case -5:
            effect_motion_seq_end(m, 3);
            break;
        case -6:
            effect_motion_seq_end(m, 2);
            break;
        case -7:
            if (wait_val <= 0) {
                if (m->kind == 0) {
                    wait_val = MsEffectSetMotion(m->slot, 0x10);
                    if (wait_val <= 0) {
                        wait_val = 1;
                    }
                } else {
                    wait_val = 1;
                }
            }
            m->wait = wait_val;
            m->pc--;
            break;
        default:
            m->wait = c->arg;
            break;
        }
        return m->done;
    }
}
