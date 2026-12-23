#ifndef OVL_09199_EXTERNS_H
#define OVL_09199_EXTERNS_H

/* Shared extern declarations for overlay container 09199. */
extern unsigned char g_root_pos[];
extern unsigned char g_root_mat[];
extern unsigned char D_01B00CF0[];
extern unsigned char D_01B00D30[];
extern unsigned char g_scene_rots[];
extern void *D_01B1C15C;
extern void EgoVec_init(void *);
extern void EgoListItm_unlink(void *);
extern void EgoChr_restore_thunk(void *);
extern void EgoChr_detach_thunk(void *);
extern void EgoStdMat_detach_thunk(void *);
extern unsigned char g_fn_cb[];
extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);
extern unsigned char g_precam_task_tag[];
extern unsigned char g_task_tag[];

#endif /* OVL_09199_EXTERNS_H */
