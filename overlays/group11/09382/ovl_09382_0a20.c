/* Effect 09382 (Curse, Pharaoh's Curse, Calamity): init of the scene. Two particle objects start at the first target;
 * one carries the sound and applies the result of the command. The other one lets drops fall: a callback in
 * ovl_09382_0bf0.c removes each drop that reaches the ground below the target and starts a splash there, from a pool
 * of 32 particle objects. */
#include "p8_particle_setup.h"

extern unsigned char g_ovl_buf[];
extern unsigned char *g_particle_heap_buf;
extern unsigned char *g_ppp_packet_buf;
extern unsigned char g_particle_prop_ops[];
extern PartCallback g_droplet_part_callbacks[];
extern unsigned char g_sound_cmds[];
extern unsigned char effect_apply_damage_all[];
extern float g_target_ground_y;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_particles[];
extern unsigned char g_effect_oef2_data[];

extern void effect_poll_particles_and_terminate(P8Task *);
extern void curse_droplet_floor_hit_cb(struct ScriptWork *, void *);
extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, P8Vec *, int);
extern float effect_target_get_ground_y(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(P8PppMgr *, void *, void *, int);
extern void particle_mgr_start(P8PppMgr *, P8PObj *, int, int, int, void *, float);
extern void particle_obj_pool_init(void *, int);

int curse_scene_init(void) {
    unsigned char *p;
    P8PppMgr *mgr;
    P8PObj *obj;
    void *slot;
    P8Task *t;

    p = g_ovl_buf;
    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x40000;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    obj = &g_particles[1];
    particle_mgr_start(mgr, obj, 1, 0, 40, effect_apply_damage_all, 0.07f);
    effect_target_get_pos(0, &obj->trans, 2);
    *(obj->rot.f + 1) = effect_target_get_yaw(0);
    obj->trans.f[1] += 6.0f;
    slot = p + 0x102800;
    effect_sound_seq_init(slot, g_effect_oef2_data, g_sound_cmds);
    obj->attachment = slot;

    obj--;
    particle_mgr_start(mgr, obj, 0, 20, 0, 0, 0.03f);
    effect_target_get_pos(0, &obj->trans, 2);
    *(obj->rot.f + 1) = effect_target_get_yaw(0);
    obj->trans.f[1] += 6.0f;
    g_droplet_part_callbacks[2] = curse_droplet_floor_hit_cb;
    obj->partCallbacks = g_droplet_part_callbacks;

    g_target_ground_y = effect_target_get_ground_y(0);
    particle_obj_pool_init(p + 0x100000, 32);
    t = effect_task_alloc(effect_poll_particles_and_terminate);
    effect_task_enqueue(t);
    return 0;
}
