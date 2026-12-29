/* Effect 09479: the first target runs away. It turns and moves along a smooth path of four points for 40 frames and
 * fades out during the last 10. Meanwhile the caster plays a motion with a particle at its place and becomes
 * invisible after 50 frames. The scene applies no damage and ends when the path and the particle are done. */
#include "shared/motion/motion_sequence.h"
#include "shared/battle/effect_types.h"
#include "shared/particle/particle_config.h"
#include "vu0.h"

#include "shared/math/vector_types.h"
#include "shared/battle/resident_api.h"
extern u8 g_particle_prop_ops[];
extern Vec4 g_flee_path_offsets[];
extern const P8MotCmd g_caster_motion_cmds[];
extern const P8MotCmd g_target_motion_cmds[];
extern P8Targets g_targets;
extern void effect_task_terminate_after_delay(P8Task *);
extern P8Motion g_caster_motion_seq;
extern P8Motion g_target_motion_seq;
extern Vec4 g_flee_path[];
extern float g_flee_path_param;
extern s32 g_flee_frames_left;
extern s32 g_caster_hide_timer;
extern s32 g_flee_done;
extern P8PppMgr g_particle_mgr;
extern P8PObj g_caster_particle;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];

extern s32 effect_target_get_weapon_handle(int, int);
extern float effect_target_get_yaw(int);
extern void effect_target_set_yaw(int, float);
extern void effect_target_get_pos(int, void *, int);
extern void effect_target_set_pos(int, float *);
extern void effect_target_set_visible(int, int);
extern void effect_target_set_transparent(int, int, float);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void effect_motion_seq_init_sys(int, P8Motion *, const P8MotCmd *);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_motion_seq_end(P8Motion *, int);
extern void effect_se_play(void *, int, int, int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_free(void *);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(void *, void *, void *, int);
extern void particle_mgr_start(void *, void *, int, float, int, int, void *);
extern int particle_mgr_update(void *, void *);
extern float float_table_sample_smooth(float, float *, int, int);
extern void vec3_dir_to_pitch_yaw(Vec4 *, Vec4 *, Vec4 *);
extern float angle_table_sample_smooth(float, float *, int, int);

void target_flee_main_task(P8Task *task);
void target_flee_path_start(void);
void target_flee_path_task(P8Task *task);

int target_flee_scene_init(void)
{
    u8 *p = g_work_mem;
    P8Targets *targets = &g_targets;
    u8 *res;
    P8PppMgr *mgr;
    P8PObj *object;

    g_ppp_packet_buf = p + 0x40000;
    g_particle_heap_buf = p;
    targets->handles[30] = effect_target_get_weapon_handle(-1, 0);
    targets->ids[0] = 30;
    targets->count = 1;

    res = g_effect_oef2_data;
    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    object = &g_caster_particle;
    particle_mgr_start(mgr, object, 0, 0.8f, 10, 0, 0);
    effect_target_get_pos(-1, object->trans.f, 0);
    object->trans.v.y -= 0.5f;
    object->rot.v.y = effect_target_get_yaw(-1);
    target_flee_path_start();
    g_caster_hide_timer = 50;
    g_flee_done = 0;
    effect_se_play(res, 0, 64, 256);
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    effect_task_enqueue(effect_task_alloc(target_flee_main_task));
    return 0;
}

static inline void copy_vec(Vec4 *dst, Vec4 *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

void target_flee_main_task(P8Task *task)
{
    if (g_caster_hide_timer > 0) {
        if (--g_caster_hide_timer <= 0) {
            effect_target_set_visible(-1, 0);
        }
    }
    effect_motion_seq_update(&g_caster_motion_seq);
    effect_motion_seq_update(&g_target_motion_seq);
    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1 && g_flee_done == 1) {
        effect_motion_seq_end(&g_caster_motion_seq, 2);
        effect_motion_seq_end(&g_target_motion_seq, 0);
        task->arg.value = 3;
        task->top->fn = effect_task_terminate_after_delay;
    }
}

void target_flee_path_start(void)
{
    float mat[4][4];
    Vec4 start_pos;
    Vec4 prev_pos;
    Vec4 angles;
    Vec4 offset;
    Vec4 *dst;
    Vec4 *src;
    int i;
    P8Task *t;

    effect_target_get_pos(0, &start_pos, 0);
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixY(mat, mat, effect_target_get_yaw(0));
    copy_vec(&prev_pos, &start_pos);
    dst = g_flee_path;
    copy_vec(dst, &start_pos);
    dst->w = effect_target_get_yaw(0);

    src = g_flee_path_offsets;
    for (i = 0; i < 3; i++) {
        sceVu0ApplyMatrix(&offset, mat, src);
        dst++;
        VU0_ADD_XYZ_SRC_FIRST(dst, &start_pos, &offset);
        vec3_dir_to_pitch_yaw(&angles, &prev_pos, dst);
        dst->w = angles.y;
        copy_vec(&prev_pos, dst);
        src++;
    }

    g_flee_frames_left = 40;
    *(s32 *)&g_flee_path_param = 0;
    effect_motion_seq_init_sys(0, &g_target_motion_seq, g_target_motion_cmds);
    t = effect_task_alloc(target_flee_path_task);
    t->group = 1;
    effect_task_enqueue(t);
}

void target_flee_path_task(P8Task *task)
{
    float pos[4];
    float t;

    if (--g_flee_frames_left == 0) {
        g_flee_done = 1;
        effect_task_free(task);
        return;
    }
    if (g_flee_frames_left == 10) {
        effect_target_set_transparent(0, 10, 0.0f);
    }
    t = g_flee_path_param + 0.1f;
    g_flee_path_param = t;
    pos[0] = float_table_sample_smooth(t, &g_flee_path[0].x, 4, 4);
    pos[1] = g_flee_path[0].y;
    pos[2] = float_table_sample_smooth(t, &g_flee_path[0].z, 4, 4);
    pos[3] = 1.0f;
    effect_target_set_yaw(0, angle_table_sample_smooth(t, &g_flee_path[0].w, 4, 4));
    effect_target_set_pos(0, pos);
}
