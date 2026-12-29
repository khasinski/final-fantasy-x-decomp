#ifndef FFX_P1_OVERLAY_H
#define FFX_P1_OVERLAY_H

#include "common.h"
#include "ffx/model_work.h"

struct Chr;
struct MdcHdr;
struct OpusOrbitPool;

extern struct Chr *owu_chr_hd[];

void *op_malloc(void *heap, int size);
void op_unit_m(void *m);
void op_unit_m_scale2(void *m, void *scale);
void op_trans_m(void *dst, void *src, void *translation);
void op_mul_m(void *dst, const void *a, const void *b);   /* matrix multiply */
int Ch_TextureSetImageBase(struct Chr *chr, int v, int w);
int Ch_TextureSetClutBase(struct Chr *chr, int v, int w);
void Ch_TextureLoadImage(struct Chr *chr, int v);
void Ch_TextureLoadClut(struct Chr *chr, int v);
void Sg_FadeOutW(int v);

/* overlay-internal (other p1 units) */
int opus_subdiv_mesh_size(struct MdcHdr *model);
void opus_orbit_particles_init(struct OpusOrbitPool *list, u32 n);

#endif
