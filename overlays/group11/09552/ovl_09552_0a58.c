#include "p8_motion.h"
#include "particle_shake.h"
#include "p8_character_path.h"
#include "color_track.h"
#include "p8_effects.h"
#include "p8_particle_setup.h"
#include "vu0.h"

#include "ovl_resident.h"
extern u8 D_01B00040[];
extern u8 D_01B005B8[];
extern u8 D_01B005E0[];
extern const P8MotCmd D_01B005F8[];
extern void effect_task_terminate_after_delay(P8Task *);
extern void effect_apply_damage_all(P8PObj *);
extern P8Motion D_01B059C8;
extern P8CharacterPath D_01B059F0[];
extern ColorTrack D_01B05B70;
extern ParticleShake D_01B05C10;
extern P8SoundFollower D_01B05C40;
extern s32 D_01B05CA0;
extern s32 D_01B05CA4;
extern s32 D_01B05CA8;
extern P8PppMgr D_01B05CB0;
extern P8PObj D_01B05CF0[];
extern u8 *D_01B061B0;
extern u8 *D_01B061B4;
extern u8 D_01B0B9B0[];
extern u8 D_01BADF00[];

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
    u8 *p = D_01BADF00;
    u8 *res;
    P8PppMgr *mgr;
    P8PObj *ctx;
    P8Point v00;
    P8Point v10;
    P8Point v20;
    P8Task *t;
    int delay;

    {
        u8 *p4 = p + 0x40000;
        D_01B061B0 = p;
        D_01B061B4 = p4;
    }
    res = D_01B0B9B0;
    mgr = &D_01B05CB0;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, D_01B00040, D_01B061B0, 0x40000);

    v10.x = 0.0f;
    v10.y = effect_target_get_yaw(-1);
    v10.z = 0.0f;

    ctx = &D_01B05CF0[3];
    particle_mgr_start(mgr, ctx, 0.01f, 3, 53, 0, 0);
    effect_target_get_pos(-1, &ctx->trans.v, 0);
    ctx->rot.v.y = v10.y;
    ctx->trans.v.y -= 0.5f;
    ctx->offset.v.z = -4.0f;

    effect_target_get_pos(0, &v00, 3);
    v20.x = 0.0f;
    v20.y = 0.0f;
    v20.z = effect_target_get_width(0) + 32.0f;
    vec3_add_rotated_offset(&v10, &v00, &v20);

    effect_chr_path_start(&D_01B059F0[0], -1, &v00, 27, 0.2f, 1.0f, 1.0f);
    D_01B05CA8 = 120;
    D_01B059F0[0].motion.done = 1;
    D_01B059F0[0].delay = 56;
    D_01B059F0[1].flags = 0;

    if (effect_target_is_flying(0, 1, 56) == 0) {
        u8 *buf;
        ctx = &D_01B05CF0[1];
        particle_mgr_start(mgr, ctx, 0.015f, 1, 83, 0, effect_apply_damage_all);
        effect_target_get_pos(0, &ctx->trans.v, 3);
        copy_vec(&ctx->trans.v, &v00);
        ctx->rot.v.y = v10.y;
        ctx->trans.v.y -= 0.5f;
        ctx->offset.v.z = -35.0f;
        buf = p + 0x140000;
        effect_sound_seq_init(buf, res, D_01B005E0);
        ctx->attachment = buf;
        delay = 83;
    } else {
        u8 *buf;
        ctx = &D_01B05CF0[0];
        particle_mgr_start(mgr, ctx, 0.015f, 0, 80, 0, effect_apply_damage_all);
        effect_target_get_pos(0, &ctx->trans.v, 4);
        delay = 80;
        ctx->rot.v.y = v10.y;
        ctx->on_tick = jump_snap_target_y_cb;
        ctx->trans.v.x = v00.x;
        ctx->trans.v.z = v00.z;
        ctx->offset.v.z = -35.0f;
        buf = p + 0x140000;
        effect_sound_seq_init(buf, res, D_01B005E0);
        ctx->attachment = buf;

        ctx = &D_01B05CF0[2];
        particle_mgr_start(mgr, ctx, 0.015f, 2, 83, 0, 0);
        effect_target_get_pos(-1, &ctx->trans.v, 3);
        ctx->rot.v.y = v10.y;
        copy_vec(&ctx->trans.v, &v00);
        ctx->trans.v.y -= 0.5f;
        ctx->offset.v.z = -32.0f;
    }

    {
        u8 *res2 = D_01B0B9B0;
        effect_screen_shake_start(&D_01B05C10, 20);
        D_01B05C10.curve[0][0] = 1.0f;
        D_01B05C10.curve[0][1] = 0.5f;
        D_01B05C10.curve[1][0] = 3.0f;
        D_01B05C10.curve[1][1] = 1.0f;
        D_01B05C10.curve[0][2] = 0.0f;
        D_01B05C10.curve[1][2] = 0.0f;
        D_01B05C10.flags |= 3;
        D_01B05C10.delay = 83;

        D_01B05B70.delay = delay;
        D_01B05B70.start[2] = 128;
        D_01B05B70.start[1] = 128;
        D_01B05B70.start[0] = 128;
        D_01B05B70.start[3] = 128;
        D_01B05B70.end[3] = 0;
        D_01B05B70.end[2] = 0;
        D_01B05B70.end[1] = 0;
        D_01B05B70.end[0] = 0;
        D_01B05B70.blend = 72;
        D_01B05B70.fix = 0;
        effect_color_flash_start(&D_01B05B70, 20);

        effect_sound_follower_start(&D_01B05C40, res2, D_01B005B8, 1);
        D_01B05C40.target = -1;
        D_01B05CA0 = op_et_weapon_afterimage(effect_target_get_handle(-1), 0, 0, 0, 0, 0, 0);
        D_01B05CA4 = 83;
        if (effect_target_is_party(-1) == 1) {
            effect_vibrate_stream_play(res2, 0, 0);
        }
    }
    effect_motion_seq_init(-1, &D_01B059C8, D_01B005F8);
    t = effect_task_alloc(jump_main_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}

void jump_main_task(P8Task *a0)
{
    P8Point v00;
    int r;

    if (D_01B05CA8 > 0) {
        if (--D_01B05CA8 == 0) {
            effect_target_get_btl_pos(-1, &v00);
            effect_chr_path_start(&D_01B059F0[1], -1, &v00, 19, 0.1f, 1.2f, 1.0f);
            D_01B059F0[1].motion.done = 1;
        }
    }
    if (D_01B05CA4 > 0) {
        if (--D_01B05CA4 == 0) {
            op_et_weapon_afterimage_fade(D_01B05CA0);
        }
    }
    r = effect_motion_seq_update(&D_01B059C8);
    if (particle_mgr_update(&D_01B05CB0, D_01B061B4) == 1 && r == 1 && D_01B05CA4 == 0 && (D_01B059F0[1].flags & P8_PATH_COMPLETE)) {
        effect_motion_seq_end(&D_01B059C8, 0);
        a0->arg.value = 3;
        a0->top->fn = effect_task_terminate_after_delay;
    }
}

void jump_snap_target_y_cb(P8PObj *a0)
{
    P8Point v00;
    effect_target_get_pos(0, &v00, 4);
    a0->trans.v.y = v00.y;
    a0->on_tick = 0;
}
