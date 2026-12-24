#include "p8_motion.h"
#include "scene.h"
#include "ovl_resident.h"
/* EE Battle-Effect Overlay: group 0x11, file 09393 (shared 0x01B01348..0x01B0167C, also in 09635)
 * Load base: 0x01B00000, .text: 0x01B01348..0x01B0167C (1 function)
 */

typedef struct Task09393 {
    u8 pad00[0x14];
    s8 b14;
    s8 b15;
    s8 b16;
    s8 b17;
} Task09393;

extern u8 g_bite_sound_cmds[];
extern const P8MotCmd g_head_bite_motion_cmds[];
extern u8 g_particle_mgr[];
extern P8Motion g_head_motion_seqs[3];
extern HellbiterWork *g_scene_work;
extern u8 g_effect_oef2_data[];

extern void hellbiter_snap_par_to_head_cb(P8PObj *);
extern void hellbiter_trigger_hit_motion_cb(void);
extern void particle_apply_damage(void);
extern void particle_apply_hit_motion_only(void);

void particle_mgr_start(void *, void *, int, int, float, int, void *);
void effect_target_get_pos(int, void *, int);
extern void effect_motion_seq_init_sys(int, P8Motion *, const P8MotCmd *);
void effect_target_make_scale_rot_mtx(int, void *, void *);
void effect_target_set_hide_effect(int, int);
int effect_target_get_chr_id(int);
void effect_sound_seq_init(void *, void *, void *);
void effect_task_free(void *);

void hellbiter_bite_strike_task(Task09393 *t)
{
    HellbiterWork *w = g_scene_work;
    int flip;
    float vec[4];
    float tmp;
    float sc;
    P8PObj *ctx;
    int owner;
    u8 *buf;

    if (t->b14 > 0) {
        t->b14--;
    } else {
        int slot;
        int chr;
        int idx;
        void *cb;
        idx = t->b17;
        ctx = &w->biteA[idx];
        slot = t->b16;
        chr = t->b15;

        particle_mgr_start(g_particle_mgr, ctx, 2, 2, 0.1f, 0, 0);
        ctx->rot.v.y = w->casterYaw;
        ctx->on_tick = hellbiter_snap_par_to_head_cb;
        ctx->param.chr = chr;
        effect_target_get_pos(slot + 3, w->headPos[slot].f, 3);

        vec[1] = 0.0f;
        flip = rand() & 1;
        if (flip == 0) {
            float a = vec[1] + 3.1415927f;
            if (a > 3.1415927f) {
                a -= 6.2831855f;
            } else if (a < -3.1415927f) {
                a += 6.2831855f;
            }
            vec[1] = a;
        }

        effect_motion_seq_init_sys(chr, &g_head_motion_seqs[slot], g_head_bite_motion_cmds);
        {
            float b = vec[1] + op_random(0.7853982f);
            if (b > 3.1415927f) {
                b -= 6.2831855f;
            } else if (b < -3.1415927f) {
                b += 6.2831855f;
            }
            w->headRot[slot].v.y = b;
        }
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
        particle_mgr_start(g_particle_mgr, ctx, 0, 6, sc, 0, cb);
        ctx->rot.v.y = w->casterYaw;
        effect_target_get_pos(slot + 3, ctx->trans.f, 3);
        ctx->trans.f[1] -= 10.0f;
        ctx->param.chr = owner;
        buf = w->biteSoundSeq[idx];
        effect_sound_seq_init(buf, g_effect_oef2_data, g_bite_sound_cmds);
        ctx->attachment = buf;
        effect_task_free(t);
    }
}
