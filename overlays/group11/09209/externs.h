#ifndef OVL_09209_EXTERNS_H
#define OVL_09209_EXTERNS_H

#include "p8_api.h"

/* Shared extern declarations for overlay container 09209. */
extern int g_effect_id;
extern unsigned char g_particle_mgr[];
extern unsigned char *g_ppp_packet_buf;
extern unsigned char *g_scene_work;
extern unsigned char g_effect_oef2_data[];

extern void diamond_dust_focus_to_cam_local(void *out);
extern void diamond_dust_get_hand_pos(void *out);

#endif /* OVL_09209_EXTERNS_H */
