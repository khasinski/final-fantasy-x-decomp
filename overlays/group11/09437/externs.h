#ifndef OVL_09437_EXTERNS_H
#define OVL_09437_EXTERNS_H

/* Shared extern declarations for overlay container 09437. */
extern unsigned long g_GsEnvInitPacket[];
extern int g_effect_id;
extern unsigned char g_particle_mgr[];
extern unsigned char *g_ppp_packet_buf;
extern unsigned char *g_scene_work;
extern unsigned char *g_shape_packet_buf;
extern int g_limit_draw_hook_id;
extern unsigned char g_effect_oef2_data[];
extern int MsEffectChrGetLoveLoveMax(void);
extern void FlushCache(int);
extern struct Chr *effect_target_get_weapon_handle(int, int);
extern int effect_target_is_flying(int);
extern void effect_target_set_org_mtx(int, void *);
extern void effect_target_make_scale_rot_mtx(int, void *, void *);
extern void particle_mgr_free(void *, void *);
extern void effect_screen_fade_gray_start(void *, int, int, float, float);

#endif /* OVL_09437_EXTERNS_H */
