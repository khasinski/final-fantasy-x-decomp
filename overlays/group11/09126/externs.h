#ifndef OVL_09126_EXTERNS_H
#define OVL_09126_EXTERNS_H

/* Shared extern declarations for overlay container 09126. */
extern int g_caster_id;
extern unsigned char g_root_mat[];
extern unsigned char g_scene_root[];
extern unsigned char g_effect_root[];
extern unsigned char g_target_ang[];
extern unsigned char g_target_ego_chr[];
extern unsigned char g_particle_heap_mgr[];
extern int g_particle_cfg;
extern void EgoChr_get_optpos17_grounded_thunk(void *);
extern void EgoBgVal_start_fade_with_threshold(void *);
extern void EgoVec_init(void *);
extern void EgoStdMat_init(void *);
extern void EgoNdPart_init(void *);
extern void EgoListItm_unlink(void *);

#endif /* OVL_09126_EXTERNS_H */
