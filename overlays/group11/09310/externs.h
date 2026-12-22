#ifndef OVL_09310_EXTERNS_H
#define OVL_09310_EXTERNS_H

/* Shared extern declarations for overlay container 09310. */
extern unsigned char D_01B07110[];
extern float D_01B07158;
extern int D_01B0715C;
extern int D_01B07160;
extern int D_01B07164;
extern int D_01B07168;
extern int D_01B0716C;
struct Oef2Hdr;
extern struct Oef2Hdr D_01B0CBD0;
extern void effect_target_get_pos(int, float *, int);
extern void effect_target_set_calc_norm(int, int);
extern void effect_target_make_scale_rot_mtx(int, void *, float *);

#endif /* OVL_09310_EXTERNS_H */
