#ifndef OVL_09311_EXTERNS_H
#define OVL_09311_EXTERNS_H

/* Shared extern declarations for overlay container 09311. */
extern unsigned char g_caster_sound_seq[];
extern float g_orb_scale;
extern int g_orb_alpha;
extern void *g_ppp_packet_buf;
struct Oef2Hdr;
extern struct Oef2Hdr g_effect_oef2_data;
extern void effect_target_get_pos(int, void *, int);
extern void effect_target_set_org_mtx(int, void *);

#endif /* OVL_09311_EXTERNS_H */
