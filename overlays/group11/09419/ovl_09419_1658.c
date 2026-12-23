#include "common.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x10];
    float f10, f14, f18;
    u8 pad1C[0x04];
    float f20, f24, f28;
    int w2C;
    u8 pad30[0x04];
    int w34;
    u8 pad38[0x38];
    float f70;
    float f74;
    int w78, w7C, w80;
    u8 pad84[0x3C];
} PtObj_09419;

extern char D_01B04028[];

extern int func_01B03408(char *, ...);
extern PtObj_09419 *anim_particle_pool_alloc(void *, void *);

PtObj_09419 *geosgano_escape_spawn_tidus_bubble(void *pool, void *tex, float *pos)
{
    PtObj_09419 *p = anim_particle_pool_alloc(pool, tex);
    if (p == 0) {
        func_01B03408(D_01B04028);
        return 0;
    }
    p->w34 = 32;
    p->f10 = pos[0] + (((float)(func_002EFD78() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f) * 7.5;
    p->f14 = pos[1] + (((float)(func_002EFD78() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f) * 7.5;
    p->f18 = pos[2] + (((float)(func_002EFD78() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f) * 7.5;
    p->f20 = -0.04906800017f;
    p->f24 = 0.0f;
    p->f28 = 0.9987949729f;
    p->w2C = 0;
    sceVu0ScaleVectorXYZ(&p->f20, &p->f20, 0.5f);
    p->f74 = TkDegtoRad(((float)(func_002EFD78() & 0x7FFF) / 32767.0f) * 360.0f);
    p->f70 = ((float)(func_002EFD78() & 0x7FFF) / 32767.0f) * 0.005625 + 0.001;
    p->w78 = 0x80;
    p->w7C = 0x80;
    p->w80 = 0x80;
    return p;
}

PtObj_09419 *geosgano_escape_spawn_tidus_burst_bubble(void *pool, void *tex, float *pos)
{
    PtObj_09419 *p = anim_particle_pool_alloc(pool, tex);
    if (p == 0) {
        func_01B03408(D_01B04028);
        return 0;
    }
    p->w34 = 32;
    p->f10 = pos[0] + (((float)(func_002EFD78() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f) * 4.549999833106995;
    p->f14 = pos[1] + (((float)(func_002EFD78() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f) * 4.549999833106995;
    p->f18 = pos[2] + (((float)(func_002EFD78() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f) * 4.549999833106995;
    p->f20 = -0.04906800017f;
    p->f24 = 0.0f;
    p->f28 = 0.9987949729f;
    p->w2C = 0;
    sceVu0ScaleVectorXYZ(&p->f20, &p->f20, 0.5f);
    p->f20 += (((float)(func_002EFD78() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f) * 0.5f;
    p->f24 += (((float)(func_002EFD78() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f) * 0.5f;
    p->f28 += (((float)(func_002EFD78() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f) * 0.5f;
    p->f74 = TkDegtoRad(((float)(func_002EFD78() & 0x7FFF) / 32767.0f) * 360.0f);
    p->f70 = ((float)(func_002EFD78() & 0x7FFF) / 32767.0f) * 0.005 + 0.001;
    p->w78 = 0x80;
    p->w7C = 0x80;
    p->w80 = 0x80;
    return p;
}
