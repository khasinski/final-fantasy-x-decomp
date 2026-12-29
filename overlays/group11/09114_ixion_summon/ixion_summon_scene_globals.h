#ifndef OVL_09114_EXTERNS_H
#define OVL_09114_EXTERNS_H

/* Shared extern declarations for overlay container 09114. */
extern void *g_PppCurrentHeapMgr;
extern unsigned char g_tick_0964;
extern unsigned char g_target_ids;
extern struct HeapMgr g_particle_heap_mgr;
extern void EgdBlur2_detach(void *);
extern void EgoFlash_init(void *);
extern void EgoChr_cloth_reset_thunk(void *);
extern void EgoChr_set_org_mtx_thunk(void *);
extern void EgoVec_init(void *);
extern void EgoIVec_init(void *);
extern void EgoStdMat_visit_thunk(void *);
extern void EgoListItm_unlink(void *);
extern struct EgoTaskTag g_task_tag;
extern struct EgoTaskTag g_precam_task_tag;
extern struct EgoNode g_scene_root;
extern struct EgoNode g_precam_scene_root;
extern struct EgoNode g_precam_effect_root;
extern void *g_refract_cache_start;
extern void *g_packet_buf_start;

#endif /* OVL_09114_EXTERNS_H */
