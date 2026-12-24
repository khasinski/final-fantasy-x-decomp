#include "p8_motion.h"
#include "p8_types.h"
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

typedef struct Work09393_09393_1348 {
    u8 pad0000[0xAB0];
    P8PObj ctxA[6];          /* 0xAB0 */
    P8PObj ctxB[6];          /* 0x11D0 */
    u8 unk18F0[3][0x40];     /* 0x18F0 */
    float unk19B0[3][4];     /* 0x19B0 */
    float unk19E0[3][4];     /* 0x19E0 */
    u8 pad1A10[0x04];
    float unk1A14;           /* 0x1A14 */
    u8 pad1A18[0xC8];
    u8 unk1AE0[6][0x40];     /* 0x1AE0 */
} Work09393_09393_1348;

extern u8 g_bite_sound_cmds[];
extern const P8MotCmd g_head_bite_motion_cmds[];
extern u8 g_particle_mgr[];
extern P8Motion g_head_motion_seqs[3];
extern Work09393_09393_1348 *g_scene_work;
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
    Work09393_09393_1348 *w = g_scene_work;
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
        int slot4;
        /* DEBT(REG): Keep tgt in $22 to avoid an extra move. */
        register int tgt __asm__("$22");
        int idx;
        int fp_tgt;
        void *cb;
        idx = t->b17;
        {
            int c304 = 304;
            ctx = (P8PObj *)((u8 *)w->ctxA + idx * c304);
        }
        slot = t->b16;
        chr = t->b15;
        slot4 = slot << 4;
        tgt = slot + 3;
        fp_tgt = tgt;

        particle_mgr_start(g_particle_mgr, ctx, 2, 2, 0.1f, 0, 0);
        ctx->rot.v.y = w->unk1A14;
        ctx->on_tick = hellbiter_snap_par_to_head_cb;
        ctx->param.chr = chr;
        effect_target_get_pos(tgt, (u8 *)w->unk19E0 + slot4, 3);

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
            *(float *)((u8 *)w->unk19B0 + slot4 + 4) = b;
        }
        effect_target_make_scale_rot_mtx(chr, w->unk18F0[slot], (u8 *)w->unk19B0 + slot4);
        effect_target_set_hide_effect(chr, 0);

        owner = effect_target_get_chr_id(tgt);
        if (idx < 3) {
            if (flip == 0) {
                owner = fp_tgt;
                cb = hellbiter_trigger_hit_motion_cb;
            } else {
                cb = particle_apply_hit_motion_only;
            }
        } else {
            cb = particle_apply_damage;
        }

        sc = (op_random(0.2f) + 1.0f) * 0.13f;
        {
            int off = idx * 304;
            ctx = (P8PObj *)((u8 *)w->ctxB + off);
        }
        particle_mgr_start(g_particle_mgr, ctx, 0, 6, sc, 0, cb);
        ctx->rot.v.y = w->unk1A14;
        effect_target_get_pos(tgt, ctx->trans.f, 3);
        ctx->trans.f[1] -= 10.0f;
        ctx->param.chr = owner;
        buf = w->unk1AE0[idx];
        effect_sound_seq_init(buf, g_effect_oef2_data, g_bite_sound_cmds);
        ctx->attachment = buf;
        effect_task_free(t);
    }
}
