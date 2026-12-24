#ifndef OVL_09713_EXTERNS_H
#define OVL_09713_EXTERNS_H

/* Shared extern declarations for overlay container 09713. */
extern void *g_PppCurrentHeapMgr;
extern unsigned char g_particle_heap_mgr[];
extern unsigned char *g_anim_particle_packet_buf;
extern void *g_effect_oef2;
extern int g_effect_frame;
extern void *g_tail_red_shape_anim;
extern void *g_tail_white_shape_anim;
extern unsigned char g_tail_particle_pool[];
struct PppMngFull;
extern void _pppAllFreePObject(struct PppMngFull *);
extern int effect_debug_log(char *, ...);

#endif /* OVL_09713_EXTERNS_H */
