#ifndef OVL_09316_EXTERNS_H
#define OVL_09316_EXTERNS_H

/* Shared extern declarations for overlay container 09316. */
extern unsigned char g_root_mat[];
extern unsigned char g_scene_root[];
extern unsigned char g_effect_root[];
extern void *D_01B0E160;
extern void EgoVec_init(void *);
extern void EgoStdMat_init(void *);
struct EgoListItm;
extern void EgoListItm_unlink(struct EgoListItm **);

#endif /* OVL_09316_EXTERNS_H */
