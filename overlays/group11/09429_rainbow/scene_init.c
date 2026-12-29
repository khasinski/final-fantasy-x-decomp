/* Effect 09429 (Rainbow, Photon Wings): start of the scene. Particles and glow sprites appear one after another on 22
 * bones of the caster, who is drawn brighter. After 140 frames particles burst around the center of the targets, with
 * screen blur and shake; each target gets three bursts, the first two with only the hit motion, the third with the
 * damage. rainbow_main_task ends the effect when motion, particles, blur and shake are done. */
#include "shared/motion/motion_sequence.h"
#include "shared/draw/blur/blur_track.h"
#include "shared/particle/particle_shake.h"
#include "attached_particle.h"
#include "common.h"
#include "ffx/oef2.h"
#include "vu0.h"

#include "shared/battle/resident_api.h"
#include "ray_emitter.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/target/target_shade_pulse.h"
static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

extern u8 g_heap_base[];
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 *g_shape_packet_buf;
extern P8PppMgr g_particle_mgr;
extern Oef2Hdr g_res_data;
extern u8 g_particle_prop_ops[];
extern P8Targets g_targets;
extern int g_caster_joint_ids[];
extern u8 g_caster_sound_cmds[];
extern u8 g_targets_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern P8Motion g_motion_seq;
extern BlurTrack *g_screen_blur;
extern ParticleShake *g_screen_shake;
extern void shape_draw_work_reset_packet(P8Task *);
extern void rainbow_main_task(P8Task *);
extern void rainbow_emit_rays_task(P8Task *);
extern void rainbow_attach_bone_cb(P8PObj *);
extern void particle_apply_damage(P8PObj *);
extern void particle_apply_hit_motion_only(P8PObj *);

extern void particle_mgr_init(void *, void *, void *, int);
extern float effect_target_get_yaw(int);
extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, P8PObjFn);
extern void effect_target_get_pos(int, void *, int);
extern int effect_target_get_chr_id(int);
extern void particle_obj_pool_init(void *, int);
extern P8Task *attached_particle_pool_init(AttachedParticle *, int);
extern AttachedParticle *attached_particle_pool_alloc(void);
extern ShapeAnimation **particle_mgr_get_shape_anim(P8PppMgr *, int);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern void effect_screen_blur_start(BlurTrack *, int);
extern void effect_screen_shake_start(ParticleShake *, int);
extern void effect_target_shade_pulse_start(TargetShadePulse *);
extern void effect_sound_follower_start(void *, void *, void *, int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

/* Reserves 0x60 bytes for each sound. */
typedef struct {
    P8SoundFollower follower;
    u8 pad5C[4];
} RainbowSound;

/* Work memory of the scene, behind the particle heap and the packet buffers. */
typedef struct {
    P8PObj casterParts[22];         /* 0x0000; two for each of the eleven steps */
    P8PObj targetParts[8][3];       /* 0x1A20 */
    BlurTrack blur;                 /* 0x36A0 */
    ParticleShake shake;            /* 0x36BC */
    TargetShadePulse shadePulse;    /* 0x36EC */
    AttachedParticle bonded[32];    /* 0x3720 */
    RainbowSound sounds[2];         /* 0x4520; of the caster and of the targets */
} RainbowWork;

#define RAINBOW_WORK ((RainbowWork *)(heap + 0x165000))

int rainbow_scene_init(void)
{
    float target_pos[4];
    u8 *heap = g_heap_base;
    int i;
    int j;
    int t;
    P8PObj *obj;
    BlurTrack *blur;
    ParticleShake *shake;
    TargetShadePulse *pulse;
    RainbowSound *sound;
    P8Task *task;

    g_particle_heap_buf = heap;
    g_ppp_packet_buf = heap + 0x40000;
    g_shape_packet_buf = heap + 0x140000;
    {
        P8PppMgr *mgr = &g_particle_mgr;
        int chr = 0;

        mgr->cfg = op_oef2_a_get(&g_res_data, OEF2_TABLE_PARTICLES, 0);
        particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
        effect_target_get_yaw(-1);

        t = 40;
        obj = RAINBOW_WORK->casterParts;
        for (i = 0; i < 11; i++) {
            particle_mgr_start(mgr, obj, 1, 0.15f, t, 0, 0);
            obj->param.chr = chr++;
            obj->on_tick = rainbow_attach_bone_cb;
            obj->mode = 2;
            obj++;
            particle_mgr_start(mgr, obj, 1, 0.15f, t, 0, 0);
            obj->param.chr = chr++;
            obj->on_tick = rainbow_attach_bone_cb;
            obj->mode = 2;
            obj++;
            t += 4;
        }
    }

    for (i = 0; i < g_targets.count; i++) {
        obj = RAINBOW_WORK->targetParts[i];
        effect_target_get_pos(i, target_pos, 0);
        t = 140;
        for (j = 0; j < 3; j++) {
            P8PObjFn cb;
            t += rand() % 8 + 13;
            cb = (j == 2) ? particle_apply_damage : particle_apply_hit_motion_only;
            particle_mgr_start(&g_particle_mgr, obj, 0, 0.2f, t, 0, cb);
            obj->rot.v.x = op_random(0.17453293f);
            obj->rot.v.y = op_random(6.2831855f);
            obj->rot.v.z = op_random(0.17453293f);
            copy_vec(obj->trans.f, target_pos);
            obj->param.chr = effect_target_get_chr_id(i);
            obj++;
        }
    }

    particle_obj_pool_init(heap + 0x160000, 64);
    attached_particle_pool_init(RAINBOW_WORK->bonded, 32);

    t = 0;
    for (i = 0; i < 22; i++) {
        AttachedParticle *n = attached_particle_pool_alloc();

        if (n == 0) {
            break;
        }
        shape_player_init(&n->animation, *particle_mgr_get_shape_anim(&g_particle_mgr, 3));
        n->target = -1;
        n->baseScale = 0.2f;
        n->joint = g_caster_joint_ids[i];
        n->angle = 0.0f;
        n->angularVelocity = 0.0f;
        n->life = 40;
        n->colorDuration = 0;
        n->scaleFactor = 0.0f;
        n->growFrames = 15;
        n->holdFrames = 10;
        n->shrinkFrames = 15;
        n->scaleFrame = 0;
        n->delay = t;
        if (i & 1) {
            t += 2;
        }
    }

    blur = &RAINBOW_WORK->blur;
    blur->onFinish = 0;
    blur->start = 80;
    blur->end = 0;
    blur->delay = 144;
    effect_screen_blur_start(blur, 76);
    g_screen_blur = blur;

    shake = &RAINBOW_WORK->shake;
    effect_screen_shake_start(shake, 76);
    shake->delay = 144;
    shake->curve[0][0] = 1.0f;
    shake->curve[0][1] = 1.0f;
    shake->curve[0][2] = 0.0f;
    shake->curve[1][0] = 4.0f;
    shake->curve[1][1] = 4.0f;
    shake->curve[1][2] = 0.0f;
    shake->flags |= 3;
    g_screen_shake = shake;
    g_ray_emit_delay_frames = 140;
    g_ray_emit_frames_left = 64;
    g_ray_emit_interval_timer = 0;

    pulse = &RAINBOW_WORK->shadePulse;
    pulse->shadeR = 2.0f;
    pulse->shadeG = 2.0f;
    pulse->shadeB = 2.0f;
    pulse->shadeFadeFrames = 32;
    pulse->shadeFadeDelay = 0;
    pulse->endFadeFrames = 16;
    pulse->endFadeDelay = 110;
    pulse->targetIndex = -1;
    effect_target_shade_pulse_start(pulse);

    sound = RAINBOW_WORK->sounds;
    effect_sound_follower_start(&sound->follower, &g_res_data, g_caster_sound_cmds, 1);
    sound->follower.target = -1;
    effect_sound_follower_start(&sound[1].follower, &g_res_data, g_targets_sound_cmds, 2);

    effect_motion_seq_init(-1, &g_motion_seq, g_caster_motion_cmds);
    task = effect_task_alloc(shape_draw_work_reset_packet);
    task->group = 1;
    effect_task_enqueue(task);
    effect_task_enqueue(effect_task_alloc(rainbow_emit_rays_task));
    task = effect_task_alloc(rainbow_main_task);
    task->group = 2;
    effect_task_enqueue(task);
    return 0;
}
