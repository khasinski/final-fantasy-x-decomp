#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    int active;
    u8 pad04[0x30];
    int w34;
    u8 pad38[0x4C];
    float f84;
    u8 pad88[0x38];
} PtObj_09419_1c68;

typedef struct {
    int count;
    PtObj_09419_1c68 *objs;
} PtPool_09419_1c68;

extern float D_01B00738[];
extern u8 D_01B00FA0;
extern void *D_01B00FD0;
struct Chr;
extern struct Chr *D_01B01054;
extern int D_01B01060;
extern int D_01B01170;
extern char D_01B04078[];

extern void geosgano_escape_spawn_tidus_bubble(void *, void *, float *);
extern void geosgano_escape_spawn_tidus_burst_bubble(void *, void *, float *);
extern void anim_particle_pool_update(void *);
extern int anim_particle_pool_draw(void *, void *, int, float);
struct Chr;
struct Vec4;

int geosgano_escape_tidus_bubble_update(PtPool_09419_1c68 *pool)
{
    float pos[4];
    int i;
    PtObj_09419_1c68 *obj;

    Ch_ElemGetPos(D_01B01054, 1, 0, (struct Vec4 *)pos);
    if (D_01B01060 < 0x50) {
        for (i = 0; i < 12; i++) {
            geosgano_escape_spawn_tidus_bubble(pool, D_01B00FD0, pos);
        }
    }
    if (AtelGetEffectFlag(1) != 0 && D_01B01170 < 0x19) {
        for (i = 0; i < 15; i++) {
            geosgano_escape_spawn_tidus_burst_bubble(pool, D_01B00FD0, pos);
        }
    }
    obj = pool->objs;
    for (i = 0; i < pool->count; i++, obj++) {
        if (obj->active != 0) {
            int idx = 32 - obj->w34;
            obj->f84 = D_01B00738[idx];
            if (idx >= 32) {
                func_01B03438(D_01B04078);
            } else if (idx < 0) {
                func_01B03438(D_01B04078);
            }
        }
    }
    anim_particle_pool_update(pool);
    {
        int prev = D_01B007D0;
        D_01B007D0 = anim_particle_pool_draw(pool, &D_01B00FA0, prev, 50.0f);
    }
    return AtelGetEffectFlag(2) == 0;
}
