#ifndef OVL_09632_EXTERNS_H
#define OVL_09632_EXTERNS_H

/* Shared extern declarations for overlay container 09632. */
extern int g_effect_id;
extern unsigned char g_particle_mgr[];
extern void *g_ppp_packet_buf;
extern unsigned char *g_shape_packet_buf;
extern void *effect_target_get_handle(int);
extern void effect_target_set_visible(int, int);
extern void effect_target_set_hide_effect(int, int);
extern void effect_task_free(void *);

#endif /* OVL_09632_EXTERNS_H */
