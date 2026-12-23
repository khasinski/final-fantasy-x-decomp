#include "p8_particle_setup.h"
#include "p8_motion.h"
#include "p8_effects.h"
#include "externs.h"

extern unsigned char g_ovl_buf[];
extern unsigned char g_ovl_dat_0040[];
extern unsigned char g_ovl_dat_0568[];
extern unsigned char g_ovl_dat_0590[];
extern const P8MotCmd g_ovl_dat_05a8[];
extern unsigned char effect_apply_damage_all[];
extern P8Motion g_ovl_dat_5048;
extern P8PObj g_ovl_obj_5070;
extern P8SoundFollower g_ovl_cam;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_ovl_objs[];
extern unsigned char *g_ovl_ptr_5970;
extern unsigned char *g_ovl_ptr_5974;
extern unsigned char g_ovl_res[];

extern void sceVu0InterVectorXYZ(P8Vec *, P8Vec *, P8Vec *, float);
extern void sonic_wings_main_task(P8Task *);
extern void effect_target_get_pos(int, P8Vec *, int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void effect_sound_seq_init(void *, void *, void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(P8PppMgr *, void *, void *, int);
extern void particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, void *);
extern void vec3_dir_to_pitch_yaw(P8Vec *, P8Vec *, P8Vec *);
extern void effect_sound_follower_start(P8SoundFollower *, void *, void *, int);

int sonic_wings_scene_init(void) {
    P8Vec ang;
    P8Vec pos2;
    unsigned char *p;
    P8PppMgr *mgr;
    P8PObj *obj;
    P8SoundFollower *cam;
    void *slot;
    float a;

    p = g_ovl_buf;
    g_ovl_ptr_5970 = p;
    g_ovl_ptr_5974 = p + 0x80000;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_5970, 0x80000);

    obj = &g_ovl_objs[3];
    particle_mgr_start(mgr, obj, 3, 0.06f, 38, 0, 0);
    effect_target_get_pos(-1, &obj->trans, 1);
    effect_target_get_pos(0, &pos2, 1);
    vec3_dir_to_pitch_yaw(&ang, &obj->trans, &pos2);
    obj->rot.v.x = ang.v.x;
    obj->rot.v.y = ang.v.y;
    obj->offset.v.z = -8.0f;

    cam = &g_ovl_cam;
    effect_sound_follower_start(cam, g_ovl_res, g_ovl_dat_0568, 1);
    cam->target = -1;

    obj--;
    particle_mgr_start(mgr, obj, 2, 0.06f, 48, 2, effect_apply_damage_all);
    effect_target_get_pos(0, &obj->trans, 1);
    {
        float a1 = ang.v.x + 3.1415927f;
        if (a1 > 3.1415927f) {
            a1 -= 6.2831855f;
        } else if (a1 < -3.1415927f) {
            a1 += 6.2831855f;
        }
        obj->rot.v.x = a1;
    }
    obj->rot.v.y = ang.v.y;
    obj->offset.v.z = -10.0f;
    slot = p + 0x180040;
    effect_sound_seq_init(slot, g_ovl_res, g_ovl_dat_0590);
    obj->attachment = slot;

    obj = &g_ovl_objs[0];
    particle_mgr_start(mgr, obj, 0, 0.04f, 48, 0, 0);
    effect_target_get_pos(0, &obj->trans, 3);
    obj->rot.v.x = 1.5707964f;
    a = ang.v.y + 3.1415927f;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    obj->rot.v.y = a;
    obj->trans.v.y -= 12.0f;
    obj->offset.v.y = -15.0f;

    obj = &g_ovl_obj_5070;
    particle_mgr_start(mgr, obj, 1, 0.04f, 43, 0, 0);
    obj->rot.v.x = ang.v.x;
    obj->rot.v.y = ang.v.y;
    sceVu0InterVectorXYZ(&obj->trans, &g_ovl_objs[3].trans, &g_ovl_objs[2].trans, 0.5f);

    g_ovl_t0 = 25;
    g_ovl_t1 = 48;
    effect_motion_seq_init(-1, &g_ovl_dat_5048, g_ovl_dat_05a8);
    effect_task_enqueue(effect_task_alloc(sonic_wings_main_task));
    return 0;
}
