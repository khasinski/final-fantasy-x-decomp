#include "p8_motion.h"
#include "effect_script.h"
#include "p8_effects.h"
#include "p8_particle_setup.h"

#include "ovl_vec.h"
typedef struct {
    s32 w00;
    s32 w04;
} Pair7E8;

typedef struct {
    u8 pad00[0xD0];
    u8 vecD0[0x10];
} Obj8000;

typedef struct {
    u8 pad00[0x50];
    float f50;
    float f54;
    float f58;
    u8 pad5C[0x4];
    float f60;
    float f64;
    float f68;
} CamObj_09347_0ce0;

extern s32 D_01B07D10;
extern Pair7E8 D_01B007E8;
extern u8 D_01B92C00[];
extern u8 *D_01B08130;
extern u8 *D_01B08134;
extern u8 *D_01B07E80;
extern u8 D_01B0D6B0[];
extern P8PppMgr D_01B07E88;
extern u8 D_01B00040[];
extern Obj8000 D_01B08000;
extern P8Motion D_01B07DD8;
extern const P8MotCmd D_01B00790[];
extern EffectScript D_01B07D18;
extern EffectScriptWord D_01B00720[];
extern EffectScript D_01B07D78;
extern EffectScriptWord D_01B00748[];
extern P8SoundFollower D_01B07E20;
extern u8 D_01B00680[];
extern void shape_draw_work_reset_packet(P8Task *);
extern void float_death_main_task(P8Task *);
extern s32 D_01B07E84;

extern void effect_targets_init_field(s32);
extern void particle_mgr_init(void *, void *, void *, s32);
extern void particle_mgr_start(void *, void *, s32, s32, s32, s32, float);
extern void effect_target_get_pos(s32, void *, s32);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void effect_camera_init(s32);
extern void effect_camera_set_active(s32);
extern CamObj_09347_0ce0 *effect_camera_get_slot(s32);
extern void effect_sound_follower_start(P8SoundFollower *, void *, void *, s32);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void simple_particle_pool_init(void *, s32);

s32 float_death_scene_init(void)
{
    Vec4 v;
    u8 *s3 = D_01B92C00;
    u8 *s2;
    P8PppMgr *s1;
    CamObj_09347_0ce0 *cam;
    P8Task *n;

    D_01B08130 = s3;
    D_01B08134 = s3 + 0x40000;
    D_01B07E80 = s3 + 0x140000;
    D_01B007E8.w00 = 20;
    D_01B007E8.w04 = 0;
    effect_targets_init_field(D_01B07D10);

    s2 = D_01B0D6B0;
    s1 = &D_01B07E88;
    s1->cfg = P8ParticleConfig(s2, 0);
    particle_mgr_init(s1, D_01B00040, D_01B08130, 0x40000);
    particle_mgr_start(s1, &D_01B08000, 1, 0, 0, 0, 0.4f);
    effect_target_get_pos(-1, D_01B08000.vecD0, 1);
    effect_motion_seq_init(-1, &D_01B07DD8, D_01B00790);
    effect_script_start(&D_01B07D18, D_01B00720);
    effect_script_start(&D_01B07D78, D_01B00748);
    effect_camera_init(1);
    effect_target_get_pos(-1, &v, 1);
    effect_camera_set_active(0);
    cam = effect_camera_get_slot(0);
    cam->f50 = -88.7f;
    cam->f54 = 5.0f;
    cam->f58 = 54.73f;
    {
        float x = v.x;
        float y = v.y;
        float z = v.z;
        cam->f60 = x;
        cam->f64 = y;
        cam->f68 = z;
    }
    effect_sound_follower_start(&D_01B07E20, s2, D_01B00680, 1);
    D_01B07E20.target = -1;
    n = effect_task_alloc(shape_draw_work_reset_packet);
    n->group = 1;
    effect_task_enqueue(n);
    simple_particle_pool_init(s3 + 0x160000, 512);
    n = effect_task_alloc(float_death_main_task);
    n->group = 2;
    effect_task_enqueue(n);
    D_01B07E84 = 0;
    return 0;
}
