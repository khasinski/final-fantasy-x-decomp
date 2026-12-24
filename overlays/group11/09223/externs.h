#ifndef OVL_09223_EXTERNS_H
#define OVL_09223_EXTERNS_H

/* Shared extern declarations for overlay container 09223. */
extern int g_caster_id;
extern unsigned char g_target_ids;
extern unsigned char g_root_mat[];
extern unsigned char g_task_tag[];
extern unsigned char g_scene_root[];
extern unsigned char g_effect_root[];
extern unsigned char g_caster_ang[];
extern unsigned char g_target_mat[];
extern unsigned char g_seed_scale[];
extern unsigned char g_seed_rot[];
extern unsigned char g_hit_effect_scale[];
extern unsigned char g_hit_effect_rot[];
extern int g_attack_missed;
extern unsigned char g_particle_heap_mgr[];
extern void *g_particle_cfg;
extern void func_01B05C60(void *);
extern void func_01B08CB0(void *);
extern void func_01B0AE10(void *);
extern void EgoTask_init(void *);
extern void EgoListItm_unlink(void *);
extern void EgoTaskTag_push_back(void *);

#endif /* OVL_09223_EXTERNS_H */
