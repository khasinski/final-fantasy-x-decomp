#ifndef OVL_09630_EXTERNS_H
#define OVL_09630_EXTERNS_H

/* Shared extern declarations for overlay container 09630. */
extern int g_effect_id;
struct Oef2Hdr;
extern struct Oef2Hdr g_effect_oef2_data;
extern void effect_target_make_scale_rot_mtx(int, void *, void *);
extern void vec3_add_rotated_offset(void *, void *, void *);

#endif /* OVL_09630_EXTERNS_H */
