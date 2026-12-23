#ifndef OVL_09522_EXTERNS_H
#define OVL_09522_EXTERNS_H

/* Shared extern declarations for overlay container 09522. */
extern void EgoChr_get_yaw16_thunk(void *);
extern void EgoVec_init(void *);
extern void EgoIVec_init(void *);
extern void EgoStdMat_init(void *);
extern void EgoTask_init(void *);
extern void EgoListItm_unlink(void *);
extern void EgoTaskTag_push_back(void *);
extern int g_caster_id;
extern unsigned char g_root_mat[];
extern unsigned char g_task_tag[];
extern unsigned char g_scene_root[];
extern unsigned char g_effect_root[];
extern unsigned char g_particle_heap_mgr[];

#endif /* OVL_09522_EXTERNS_H */
