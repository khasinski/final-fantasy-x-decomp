#include "three_pass_mesh_state.h"
#include "vu0.h"
#include "vu0_overlay.h"

typedef struct {
    float x, y, z, w;
} Vec4f;

static __inline__ void copy_vec(void *dst, const void *src)
{
    OVL_LQ_A3_IN2(dst, src);
    MMI_COPY_SQ_A3(dst);
}

typedef struct {
    u8 pad00[0x14];
    int done;
    s16 wait;
    u16 timer;
    s16 kind;
} MotionControl;

extern MeshEffect09206 *g_scene_work;
extern MotionControl g_yuna_motion_seq[];
extern MotionControl g_shiva_motion_seq[];
extern MotionControl g_prop_motion_seq[];
extern MotionControl g_cloak_motion_seq[];

extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern void effect_target_set_org_mtx(int, void *);
extern void effect_target_make_scale_rot_mtx(int, void *, void *);
extern void effect_target_set_visible_appear(int, int);
extern void effect_target_set_visible(int, int);
extern void effect_target_set_effect_level(int, int);
extern void vec3_add_rotated_offset(void *, void *, void *);
extern void shiva_summon_build_crystal_uvs(void);

void shiva_summon_init_state(void)
{
    Vec4f v0;
    Vec4f v1;
    Vec4f v2;
    MeshEffect09206 *s = g_scene_work;

    effect_target_get_pos(0, &v0, 0);
    copy_vec(&s->origin, &v0);
    v1.x = 0.0f;
    v1.y = effect_target_get_yaw(0);
    v1.z = 0.0f;
    v1.w = 0.0f;
    copy_vec(&s->poses[0].rotation, &v1);
    copy_vec(&s->poses[0].position, &v0);
    effect_target_set_org_mtx(0, s->transforms[0].r);
    effect_target_make_scale_rot_mtx(0, s->transforms[0].r, &v1);
    copy_vec(&s->transforms[0].r[3].f, &s->poses[0].position);
    copy_vec(&s->poses[1].rotation, &v1);
    copy_vec(&s->poses[1].position, &v0);
    effect_target_set_org_mtx(-1, s->transforms[1].r);
    effect_target_make_scale_rot_mtx(-1, s->transforms[1].r, &v1);
    copy_vec(&s->transforms[1].r[3].f, &s->poses[1].position);
    effect_target_set_visible_appear(-1, 1);
    effect_target_set_visible(-1, 0);
    effect_target_set_effect_level(-1, 0);
    s->heading = v1.y;
    copy_vec(&s->emissionPosition, &s->poses[0].position);
    v2.x = 0.0f;
    v2.y = 0.0f;
    v2.z = 15.0f;
    vec3_add_rotated_offset(&v1, &s->emissionPosition, &v2);
    copy_vec(&s->restorePosition, &s->poses[0].position);
    v2.x = 0.0f;
    v2.y = 0.0f;
    v2.z = 24.0f;
    vec3_add_rotated_offset(&v1, &s->restorePosition, &v2);
    shiva_summon_build_crystal_uvs();
    {
        MotionControl *motion0 = g_yuna_motion_seq;
        MotionControl *motion1 = g_shiva_motion_seq;
        /* DEBT(REG): Keep the third motion address in a2 while clearing rotations. */
        register MotionControl *motion2 __asm__("$6") = g_prop_motion_seq;
        /* DEBT(REG): Reuse v1 for the completion flags. */
        register int enabled __asm__("$3") = 1;
        s->finished = 0;
        s->mesh.rotation.values[0] = 0.0f;
        s->mesh.rotation.values[1] = 0.0f;
        s->mesh.rotation.values[2] = 0.0f;
        s->mesh.rotation.values[3] = 0.0f;
        s->mesh.rotation.values[4] = 0.0f;
        s->mesh.rotation.values[5] = 0.0f;
        s->mesh.rotation.values[6] = 0.0f;
        s->mesh.rotation.values[7] = 0.0f;
        s->mesh.rotation.values[8] = 0.0f;
        s->mesh.rotation.values[9] = 0.0f;
        s->mesh.rotation.values[10] = 0.0f;
        s->mesh.rotation.values[11] = 0.0f;
        s->drawTask = 0;
        motion0->done = enabled;
        s->meshTask = 0;
        motion1->done = enabled;
        motion2->done = enabled;
        g_cloak_motion_seq->done = enabled;
    }
}
