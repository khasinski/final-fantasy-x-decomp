#ifndef OVL_09115_EXTERNS_H
#define OVL_09115_EXTERNS_H

/* Shared extern declarations for overlay container 09115. */
extern void *g_effect_oef2;
extern int g_caster_id;
extern unsigned char g_root_pos[];
extern unsigned char g_root_rot[];
extern unsigned char g_root_mat[];
extern unsigned char g_scene_root[];
extern unsigned char g_particle_heap_mgr[];
extern void *g_particle_cfg;
extern void EgoChr_get_optpos17_thunk(void *);
extern void EgoVec_init(void *);
extern void EgoStdMat_init(void *);
extern void EgoSe_start_thunk(void *);
extern void EgoSe_init(void *);
extern void EgoNdPart_init(void *);
extern void EgoListItm_unlink(void *);

#endif /* OVL_09115_EXTERNS_H */
