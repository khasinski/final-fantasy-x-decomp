#include "shared/motion/motion_sequence.h"
#include "hellbiter_scene.h"
#include "shared/battle/resident_api.h"
#include "shared/battle/effect_api.h"
#include "shared/math/effect_interpolation.h"
/* EE Battle-Effect Overlay: group 0x11, file 09393 (shared 0x01B01348..0x01B0167C, also in 09635)
 * Load base: 0x01B00000, .text: 0x01B01348..0x01B0167C (1 function)
 */

typedef struct BiteTask {
    u8 pad00[0x14];
    s8 delay;
    s8 target;
    s8 head;
    s8 bite;
} BiteTask;

extern u8 g_bite_sound_cmds[];
extern const P8MotCmd g_head_bite_motion_cmds[];
extern u8 g_particle_mgr[];
extern P8Motion g_head_motion_seqs[3];
extern HellbiterWork *g_scene_work;
extern u8 g_effect_oef2_data[];

extern void hellbiter_snap_par_to_head_cb(P8PObj *);
extern void hellbiter_trigger_hit_motion_cb(P8PObj *);


void hellbiter_bite_strike_task(P8Task *task)
{
    void *raw = task;
    BiteTask *t = raw;
    HellbiterWork *w = g_scene_work;
    int flip;
    float vec[4];
    float tmp;
    float sc;
    P8PObj *ctx;
    int owner;
    u8 *buf;

    if (t->delay > 0) {
        t->delay--;
    } else {
        int slot;
        int chr;
        int idx;
        void *cb;
        idx = t->bite;
        ctx = &w->biteA[idx];
        slot = t->head;
        chr = t->target;

        particle_mgr_start(g_particle_mgr, ctx, 2, 0.1f, 2, 0, 0);
        ctx->rot.v.y = w->casterYaw;
        ctx->on_tick = hellbiter_snap_par_to_head_cb;
        ctx->param.chr = chr;
        effect_target_get_pos(slot + 3, w->headPos[slot].f, 3);

        vec[1] = 0.0f;
        flip = rand() & 1;
        if (flip == 0) {
            vec[1] = wrapped_angle(vec[1] + 3.1415927f);
        }

        effect_motion_seq_init_sys(chr, &g_head_motion_seqs[slot], g_head_bite_motion_cmds);
        w->headRot[slot].v.y = wrapped_angle(vec[1] + op_random(0.7853982f));
        effect_target_make_scale_rot_mtx(chr, &w->headMtx[slot], w->headRot[slot].f);
        effect_target_set_hide_effect(chr, 0);

        owner = effect_target_get_chr_id(slot + 3);
        if (idx < 3) {
            if (flip == 0) {
                owner = slot + 3;
                cb = hellbiter_trigger_hit_motion_cb;
            } else {
                cb = particle_apply_hit_motion_only;
            }
        } else {
            cb = particle_apply_damage;
        }

        sc = (op_random(0.2f) + 1.0f) * 0.13f;
        ctx = &w->biteB[idx];
        particle_mgr_start(g_particle_mgr, ctx, 0, sc, 6, 0, cb);
        ctx->rot.v.y = w->casterYaw;
        effect_target_get_pos(slot + 3, ctx->trans.f, 3);
        ctx->trans.f[1] -= 10.0f;
        ctx->param.chr = owner;
        buf = w->biteSoundSeq[idx];
        effect_sound_seq_init(buf, g_effect_oef2_data, g_bite_sound_cmds);
        ctx->attachment = buf;
        effect_task_free(task);
    }
}
