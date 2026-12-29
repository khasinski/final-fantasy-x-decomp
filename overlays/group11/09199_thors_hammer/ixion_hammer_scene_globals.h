#ifndef OVL_09199_EXTERNS_H
#define OVL_09199_EXTERNS_H

/* Shared extern declarations for overlay container 09199. */
extern unsigned char g_root_pos[];
extern unsigned char g_scene_rots[];
extern void EgoVec_init(void *);
extern void EgoListItm_unlink(void *);
extern void EgoChr_restore_thunk(void *);
extern void EgoChr_detach_thunk(void *);
extern void EgoStdMat_detach_thunk(void *);
extern unsigned char g_precam_task_tag[];
extern unsigned char g_task_tag[];

#endif /* OVL_09199_EXTERNS_H */
