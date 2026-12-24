#ifndef OVL_09614_EXTERNS_H
#define OVL_09614_EXTERNS_H

/* Shared extern declarations for overlay container 09614. */
extern unsigned char g_target_ids;
extern unsigned char g_ego_visit_mark;
extern unsigned char g_effect_root[];
extern void EgoFlash_init(void *);
extern void EgoChr_get_scale_thunk(void *);
extern void EgoChr_set_org_mtx_thunk(void *);
extern void EgoChr_set_pos_thunk(void *);
extern void EgoChr_get_ground_pos_thunk(void *);
extern void EgoVec_init(void *);
extern void EgoIVec_init(void *);
extern void EgoStdMat_visit_thunk(void *);
extern void EgoListItm_unlink(void *);

#endif /* OVL_09614_EXTERNS_H */
