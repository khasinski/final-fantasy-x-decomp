#ifndef OVL_09647_EXTERNS_H
#define OVL_09647_EXTERNS_H

/* Shared extern declarations for overlay container 09647. */
extern void *g_PppCurrentHeapMgr;
extern int g_start_state;
extern void *g_packet_buf_start;
extern int g_effect_id;
extern unsigned char g_root_pos[];
extern unsigned char g_root_rot[];
extern unsigned char D_01B00830[];
extern unsigned char g_precam_task_tag[];
extern unsigned char g_ego_visit_mark;
extern unsigned char D_01B00A78[];
extern unsigned char g_precam_effect_root[];
extern unsigned char g_particle_heap_mgr[];
extern void EgoCtrl_visit(void *);
extern void EgoTaskTag_run_tasks(void *);
extern unsigned char g_sym_0830[];
extern unsigned char g_sym_0a78[];
extern unsigned char g_target_center[];

#endif /* OVL_09647_EXTERNS_H */
