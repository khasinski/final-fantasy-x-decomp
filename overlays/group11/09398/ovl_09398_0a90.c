#include "vu0.h"
#include "p8_character_path.h"
#include "ffx/oef2.h"
#include "p8_effects.h"

#define VEC_COPY(dst, src) MMI_COPY_VEC_A3(dst, src)

extern u8 D_01B00040[];
extern u8 D_01B005E0[];
extern u8 D_01B005F8[];
extern const P8MotCmd D_01B00610[];
extern void shape_draw_work_reset_packet(P8Task *);
extern void bulldoze_main_task(P8Task *);
extern void bulldoze_path_dust_cb(P8CharacterPath *);
extern u8 effect_apply_damage_all[];
extern P8Motion D_01B06338;
extern P8CharacterPath D_01B06360;
extern P8SoundFollower D_01B06420;
extern s32 D_01B06480;
extern s32 D_01B06484;
extern u8 *D_01B06488;
extern P8PppMgr D_01B06490;
extern P8PObj D_01B06600;
extern P8PObj D_01B06730;
extern u8 *D_01B06860;
extern u8 *D_01B06864;
extern Oef2Hdr D_01B0BF40;
extern u8 D_01BA7F40[];

extern void effect_target_get_pos(int, P8Vec *, int);
extern void effect_target_get_btl_pos(int, P8Vec *);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void effect_sound_seq_init(void *, void *, void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(P8PppMgr *, void *, void *, int);
extern void particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, void *);
extern void vec3_dir_to_pitch_yaw(P8Vec *, P8Vec *, P8Vec *);
extern float vec3_distance(P8Vec *, P8Vec *);
extern void effect_chr_path_start(P8CharacterPath *, int, P8Vec *, float, float, float, int);
extern void animated_particle_pool_init(void *, int);
extern void effect_sound_follower_start(P8SoundFollower *, void *, void *, int);

int bulldoze_scene_init(void)
{
    P8Vec v0;
    P8Vec v1;
    P8Vec v2;
    u8 *heap = D_01BA7F40;
    P8PppMgr *mgr;
    P8CharacterPath *o6360;
    P8PObj *eff;
    P8Task *t;
    s32 s0;
    u8 *q;
    float ang;

    D_01B06864 = heap + 0x40000;
    D_01B06488 = heap + 0x140000;
    D_01B06860 = heap;
    mgr = &D_01B06490;
    mgr->cfg = op_oef2_a_get(&D_01B0BF40, 8, 0);
    particle_mgr_init(mgr, D_01B00040, D_01B06860, 0x40000);
    effect_target_get_pos(-1, &v0, 0);
    effect_target_get_btl_pos(-1, &v1);
    v1.v.y = v0.v.y;
    s0 = (s32)(vec3_distance(&v0, &v1) / 5.0f);
    o6360 = &D_01B06360;
    effect_chr_path_start(o6360, -1, &v1, 0.2f, 1.1f, 1.0f, s0);
    o6360->motion.done = 1;
    o6360->onStep = bulldoze_path_dust_cb;
    vec3_dir_to_pitch_yaw(&v2, &v0, &v1);
    v2.v.x = 0.0f;
    D_01B06480 = s0 - 20;
    if (D_01B06480 <= 0) {
        D_01B06480 = 1;
    }
    D_01B06484 = 0;
    eff = &D_01B06730;
    particle_mgr_start(mgr, eff, 2, 0.1f, 10, 0, effect_apply_damage_all);
    effect_target_get_pos(0, &eff->trans, 0);
    eff->trans.v.y -= 15.0f;
    ang = v2.v.y + 3.1415927f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    eff->rot.v.y = ang;
    q = heap + 0x170000;
    effect_sound_seq_init(q, &D_01B0BF40, D_01B005F8);
    eff->attachment = q;
    eff = &D_01B06600;
    particle_mgr_start(mgr, eff, 1, 0.15f, D_01B06480 + 4, 0, 0);
    effect_target_get_pos(0, &eff->trans, 0);
    VEC_COPY(&eff->trans, &v1);
    {
        float f1 = eff->trans.v.y;
        P8SoundFollower *o6420 = &D_01B06420;
        f1 -= 0.5f;
        eff->trans.v.y = f1;
        eff->rot.v.y = v2.v.y;
        effect_sound_follower_start(o6420, &D_01B0BF40, D_01B005E0, 1);
        o6420->target = -1;
    }
    effect_motion_seq_init(-1, &D_01B06338, D_01B00610);
    t = effect_task_alloc(shape_draw_work_reset_packet);
    t->group = 1;
    effect_task_enqueue(t);
    animated_particle_pool_init(heap + 0x160000, 512);
    t = effect_task_alloc(bulldoze_main_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}
