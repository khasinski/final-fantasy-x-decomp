#ifndef OVL_09708_EXTERNS_H
#define OVL_09708_EXTERNS_H

/* Shared extern declarations for overlay container 09708. */
struct Chr;
extern void *D_01B00664;
extern int D_01B00668;
extern int D_01B00C30;
extern struct Chr *D_01B00C34;
extern struct Chr *D_01B00C38;
extern unsigned char D_01B00D50;
extern void lake_build_surface_mtx_bone3(void *, struct Chr *, float, float);
extern void chr_get_elem_mtx_normalized(struct Chr *, int, void *);
extern void mtx_make_scale_uniform(void *, float);
extern void mtx_look_dir(void *, void *);

#endif /* OVL_09708_EXTERNS_H */
