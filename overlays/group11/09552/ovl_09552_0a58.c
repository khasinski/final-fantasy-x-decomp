#include "p8_motion.h"
#include "particle_shake.h"
#include "p8_character_path.h"
#include "color_track.h"
#include "p8_effects.h"
#include "p8_particle_setup.h"
#include "vu0.h"

#include "ovl_resident.h"
extern u8 g_particle_prop_ops[];
extern u8 g_caster_sound_cmds[];
extern u8 g_hit_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern void effect_task_terminate_after_delay(P8Task *);
extern void effect_apply_damage_all(P8PObj *);
extern P8Motion g_caster_motion_seq;
extern P8CharacterPath g_caster_paths[];
extern ColorTrack g_hit_flash;
extern ParticleShake g_screen_shake;
extern P8SoundFollower g_caster_sound_follower;
extern s32 g_weapon_afterimage_id;
extern s32 g_afterimage_frames_left;
extern s32 g_return_delay_frames_left;
extern P8PppMgr g_particle_mgr;
extern P8PObj g_particles[];
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];

struct Chr;

extern void *effect_target_get_handle(int);
extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, P8Point *, int);
extern void effect_target_get_btl_pos(int, P8Point *);
extern float effect_target_get_width(int);
extern int effect_target_is_flying(int, int, int);
extern int effect_target_is_party(int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_motion_seq_end(P8Motion *, int);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_vibrate_stream_play(void *, int, int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(void *, void *, void *, int);
extern void particle_mgr_start(P8PppMgr *, P8PObj *, float, int, int, int, P8PObjFn);
extern int particle_mgr_update(P8PppMgr *, void *);
extern void vec3_add_rotated_offset(P8Point *, P8Point *, P8Point *);
extern void effect_chr_path_start(P8CharacterPath *, int, P8Point *, int, float, float, float);
extern void effect_color_flash_start(void *, int);
extern void effect_screen_shake_start(ParticleShake *, int);
extern void effect_sound_follower_start(P8SoundFollower *, void *, void *, int);

void jump_main_task(P8Task *a0);
void jump_snap_target_y_cb(P8PObj *a0);

static inline void copy_vec(P8Point *dst, P8Point *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

int jump_scene_init(void)
{
    u8 *p = g_work_mem;
    u8 *res;
    P8PppMgr *mgr;
    P8PObj *ctx;
    P8Point dest_pos;
    P8Point caster_rot;
    P8Point local_offset;
    P8Task *t;
    int delay;

    {
        u8 *p4 = p + 0x40000;
        g_particle_heap_buf = p;
        g_ppp_packet_buf = p4;
    }
    res = g_effect_oef2_data;
    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    caster_rot.x = 0.0f;
    caster_rot.y = effect_target_get_yaw(-1);
    caster_rot.z = 0.0f;

    ctx = &g_particles[3];
    particle_mgr_start(mgr, ctx, 0.01f, 3, 53, 0, 0);
    effect_target_get_pos(-1, &ctx->trans.v, 0);
    ctx->rot.v.y = caster_rot.y;
    ctx->trans.v.y -= 0.5f;
    ctx->offset.v.z = -4.0f;

    effect_target_get_pos(0, &dest_pos, 3);
    local_offset.x = 0.0f;
    local_offset.y = 0.0f;
    local_offset.z = effect_target_get_width(0) + 32.0f;
    vec3_add_rotated_offset(&caster_rot, &dest_pos, &local_offset);

    effect_chr_path_start(&g_caster_paths[0], -1, &dest_pos, 27, 0.2f, 1.0f, 1.0f);
    g_return_delay_frames_left = 120;
    g_caster_paths[0].motion.done = 1;
    g_caster_paths[0].delay = 56;
    g_caster_paths[1].flags = 0;

    if (effect_target_is_flying(0, 1, 56) == 0) {
        u8 *buf;
        ctx = &g_particles[1];
        particle_mgr_start(mgr, ctx, 0.015f, 1, 83, 0, effect_apply_damage_all);
        effect_target_get_pos(0, &ctx->trans.v, 3);
        copy_vec(&ctx->trans.v, &dest_pos);
        ctx->rot.v.y = caster_rot.y;
        ctx->trans.v.y -= 0.5f;
        ctx->offset.v.z = -35.0f;
        buf = p + 0x140000;
        effect_sound_seq_init(buf, res, g_hit_sound_cmds);
        ctx->attachment = buf;
        delay = 83;
    } else {
        u8 *buf;
        ctx = &g_particles[0];
        particle_mgr_start(mgr, ctx, 0.015f, 0, 80, 0, effect_apply_damage_all);
        effect_target_get_pos(0, &ctx->trans.v, 4);
        delay = 80;
        ctx->rot.v.y = caster_rot.y;
        ctx->on_tick = jump_snap_target_y_cb;
        ctx->trans.v.x = dest_pos.x;
        ctx->trans.v.z = dest_pos.z;
        ctx->offset.v.z = -35.0f;
        buf = p + 0x140000;
        effect_sound_seq_init(buf, res, g_hit_sound_cmds);
        ctx->attachment = buf;

        ctx = &g_particles[2];
        particle_mgr_start(mgr, ctx, 0.015f, 2, 83, 0, 0);
        effect_target_get_pos(-1, &ctx->trans.v, 3);
        ctx->rot.v.y = caster_rot.y;
        copy_vec(&ctx->trans.v, &dest_pos);
        ctx->trans.v.y -= 0.5f;
        ctx->offset.v.z = -32.0f;
    }

    {
        u8 *res2 = g_effect_oef2_data;
        effect_screen_shake_start(&g_screen_shake, 20);
        g_screen_shake.curve[0][0] = 1.0f;
        g_screen_shake.curve[0][1] = 0.5f;
        g_screen_shake.curve[1][0] = 3.0f;
        g_screen_shake.curve[1][1] = 1.0f;
        g_screen_shake.curve[0][2] = 0.0f;
        g_screen_shake.curve[1][2] = 0.0f;
        g_screen_shake.flags |= 3;
        g_screen_shake.delay = 83;

        g_hit_flash.delay = delay;
        g_hit_flash.start[2] = 128;
        g_hit_flash.start[1] = 128;
        g_hit_flash.start[0] = 128;
        g_hit_flash.start[3] = 128;
        g_hit_flash.end[3] = 0;
        g_hit_flash.end[2] = 0;
        g_hit_flash.end[1] = 0;
        g_hit_flash.end[0] = 0;
        g_hit_flash.blend = 72;
        g_hit_flash.fix = 0;
        effect_color_flash_start(&g_hit_flash, 20);

        effect_sound_follower_start(&g_caster_sound_follower, res2, g_caster_sound_cmds, 1);
        g_caster_sound_follower.target = -1;
        g_weapon_afterimage_id = op_et_weapon_afterimage(effect_target_get_handle(-1), 0, 0, 0, 0, 0, 0);
        g_afterimage_frames_left = 83;
        if (effect_target_is_party(-1) == 1) {
            effect_vibrate_stream_play(res2, 0, 0);
        }
    }
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    t = effect_task_alloc(jump_main_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}

void jump_main_task(P8Task *task)
{
    P8Point btl_pos;
    int r;

    if (g_return_delay_frames_left > 0) {
        if (--g_return_delay_frames_left == 0) {
            effect_target_get_btl_pos(-1, &btl_pos);
            effect_chr_path_start(&g_caster_paths[1], -1, &btl_pos, 19, 0.1f, 1.2f, 1.0f);
            g_caster_paths[1].motion.done = 1;
        }
    }
    if (g_afterimage_frames_left > 0) {
        if (--g_afterimage_frames_left == 0) {
            op_et_weapon_afterimage_fade(g_weapon_afterimage_id);
        }
    }
    r = effect_motion_seq_update(&g_caster_motion_seq);
    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1 && r == 1 && g_afterimage_frames_left == 0 && (g_caster_paths[1].flags & P8_PATH_COMPLETE)) {
        effect_motion_seq_end(&g_caster_motion_seq, 0);
        task->arg.value = 3;
        task->top->fn = effect_task_terminate_after_delay;
    }
}

void jump_snap_target_y_cb(P8PObj *obj)
{
    P8Point target_pos;
    effect_target_get_pos(0, &target_pos, 4);
    obj->trans.v.y = target_pos.y;
    obj->on_tick = 0;
}
