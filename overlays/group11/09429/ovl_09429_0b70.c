#include "p8_motion.h"
#include "blur_track.h"
#include "particle_shake.h"
#include "attached_particle.h"
#include "common.h"
#include "ffx/oef2.h"
#include "vu0.h"

#include "ovl_resident.h"
#include "externs.h"
static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

typedef struct {
    float f00;
    float f04;
    float f08;
    u8 pad0C[0xC];
    int w18;
    int w1C;
    int w20;
    int w24;
    int w28;
} OvlA1;

extern u8 g_heap_base[];
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 *g_shape_packet_buf;
extern P8PppMgr g_particle_mgr;
extern Oef2Hdr g_res_data;
extern u8 g_particle_prop_ops[];
extern struct { int w00; int w04; } g_targets;
extern int g_caster_joint_ids[];
extern u8 g_caster_sound_cmds[];
extern u8 g_targets_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern P8Motion g_motion_seq;
extern BlurTrack *g_screen_blur;
extern ParticleShake *g_screen_shake;
extern u8 shape_draw_work_reset_packet[];
extern u8 rainbow_main_task[];
extern u8 rainbow_emit_rays_task[];
extern void rainbow_attach_bone_cb(P8PObj *);
extern void particle_apply_damage(P8PObj *);
extern void particle_apply_hit_motion_only(P8PObj *);

extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_target_get_yaw(int);
extern void particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, P8PObjFn);
extern void effect_target_get_pos(int, void *, int);
extern int effect_target_get_chr_id(int);
extern void particle_obj_pool_init(void *, int);
extern P8Task *attached_particle_pool_init(AttachedParticle *, int);
extern AttachedParticle *attached_particle_pool_alloc(void);
extern ShapeAnimation **particle_mgr_get_shape_anim(P8PppMgr *, int);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern void effect_screen_blur_start(BlurTrack *, int);
extern void effect_screen_shake_start(ParticleShake *, int);
extern void effect_target_shade_pulse_start(void *);
extern void effect_sound_follower_start(void *, void *, void *, int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern u8 *effect_task_alloc(void *);
extern void effect_task_enqueue(void *);

int rainbow_scene_init(void)
{
    float v00[4];
    u8 *heap = g_heap_base;
    int i;
    int j;
    int t;
    P8PObj *obj;
    BlurTrack *s0;
    ParticleShake *s1;
    OvlA1 *a1;
    u8 *p;
    u8 *q;

    g_particle_heap_buf = heap;
    g_ppp_packet_buf = heap + 0x40000;
    g_shape_packet_buf = heap + 0x140000;
    {
        P8PppMgr *mgr = &g_particle_mgr;
        int k0 = 0;
        /* DEBT(REG): Keep the odd object index in s4 across both spawn calls. */
        register int k1 __asm__("$20") = 1;
        P8PObj *o1;

        mgr->cfg = op_oef2_a_get(&g_res_data, 8, 0);
        particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
        effect_target_get_yaw(-1);

        t = 40;
        obj = (P8PObj *)(heap + 0x165000);
        o1 = obj + 1;
        for (i = 0; i < 11; i++) {
            particle_mgr_start(mgr, obj, 1, 0.15f, t, 0, 0);
            obj->param.chr = k0;
            obj->on_tick = rainbow_attach_bone_cb;
            obj->mode = 2;
            particle_mgr_start(mgr, o1, 1, 0.15f, t, 0, 0);
            o1->param.chr = k1;
            o1->on_tick = rainbow_attach_bone_cb;
            o1->mode = 2;
            obj += 2;
            o1 += 2;
            k0 += 2;
            k1 += 2;
            t += 4;
        }
    }

    for (i = 0; i < g_targets.w04; i++) {
        int c912 = 912;
        int off = i * c912;
        int c6a20 = 0x166A20;
        off += c6a20;
        obj = (P8PObj *)(heap + off);
        effect_target_get_pos(i, v00, 0);
        t = 140;
        for (j = 0; j < 3; j++) {
            P8PObjFn cb;
            t += rand() % 8 + 13;
            cb = (j == 2) ? particle_apply_damage : particle_apply_hit_motion_only;
            particle_mgr_start(&g_particle_mgr, obj, 0, 0.2f, t, 0, cb);
            obj->rot.v.x = op_random(0.17453293f);
            obj->rot.v.y = op_random(6.2831855f);
            obj->rot.v.z = op_random(0.17453293f);
            copy_vec(obj->trans.f, v00);
            obj->param.chr = effect_target_get_chr_id(i);
            obj++;
        }
    }

    particle_obj_pool_init(heap + 0x160000, 64);
    attached_particle_pool_init((AttachedParticle *)(heap + 0x168720), 32);

    t = 0;
    i = 0;
    {
        int cm1 = -1;
        int c40 = 40;
        int c15 = 15;
        for (; i < 22; i++) {
            /* DEBT(ORDER): Preserve the store order from joint through scaleFrame. */
            volatile AttachedParticle *ordered;
            AttachedParticle *n = attached_particle_pool_alloc();
            if (n == 0) {
                break;
            }
            shape_player_init(&n->animation, *particle_mgr_get_shape_anim(&g_particle_mgr, 3));
            /* DEBT(FAKE): Keep s4 out of the loop constants across animation setup. */
            __asm__("" : : : "$20");
            n->target = cm1;
            n->baseScale = 0.2f;
            {
                int v = g_caster_joint_ids[i];
                n->delay = t;
                ordered = n;
                ordered->joint = v;
            }
            if (i & 1) {
                t += 2;
            }
            ordered->angle = 0.0f;
            ordered->angularVelocity = 0.0f;
            ordered->life = c40;
            ordered->colorDuration = 0;
            ordered->scaleFactor = 0.0f;
            ordered->growFrames = c15;
            ordered->holdFrames = 10;
            ordered->shrinkFrames = c15;
            ordered->scaleFrame = 0;
        }
    }

    s0 = (BlurTrack *)(heap + 0x1686A0);
    s0->onFinish = 0;
    s0->start = 80;
    s0->end = 0;
    s0->delay = 144;
    effect_screen_blur_start(s0, 76);
    g_screen_blur = s0;

    s1 = (ParticleShake *)(heap + 0x1686BC);
    effect_screen_shake_start(s1, 76);
    s1->delay = 144;
    s1->curve[0][0] = 1.0f;
    s1->curve[0][1] = 1.0f;
    s1->curve[0][2] = 0.0f;
    s1->curve[1][0] = 4.0f;
    s1->curve[1][1] = 4.0f;
    s1->curve[1][2] = 0.0f;
    s1->flags |= 3;
    g_screen_shake = s1;
    g_ray_emit_delay_frames = 140;
    g_ray_emit_frames_left = 64;
    g_ray_emit_interval_timer = 0;

    a1 = (OvlA1 *)(heap + 0x1686EC);
    a1->f00 = 2.0f;
    a1->f04 = 2.0f;
    a1->f08 = 2.0f;
    a1->w18 = 32;
    a1->w1C = 0;
    a1->w20 = 16;
    a1->w24 = 110;
    a1->w28 = -1;
    effect_target_shade_pulse_start(a1);

    p = heap + 0x169520;
    effect_sound_follower_start(p, &g_res_data, g_caster_sound_cmds, 1);
    *(int *)(p + 0x54) = -1;
    effect_sound_follower_start(p + 0x60, &g_res_data, g_targets_sound_cmds, 2);

    effect_motion_seq_init(-1, &g_motion_seq, g_caster_motion_cmds);
    q = effect_task_alloc(shape_draw_work_reset_packet);
    q[0x18] = 1;
    effect_task_enqueue(q);
    effect_task_enqueue(effect_task_alloc(rainbow_emit_rays_task));
    q = effect_task_alloc(rainbow_main_task);
    q[0x18] = 2;
    effect_task_enqueue(q);
    return 0;
}
