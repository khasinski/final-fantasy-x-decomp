#ifndef OVL_09208_EXTERNS_H
#define OVL_09208_EXTERNS_H

/* Shared extern declarations for overlay container 09208. */
extern unsigned char g_root_pos[];
extern unsigned char g_root_mat[];
extern unsigned char g_scene_root[];
extern unsigned char g_effect_root[];
extern unsigned char g_particle_heap_mgr[];
extern void EgoChr_get_ground_pos_thunk(void *);
extern void EgoStdMat_init(void *);
extern void EgoChr_detach_thunk(void *);
extern void EgoStdMat_detach_thunk(void *);

#endif /* OVL_09208_EXTERNS_H */
