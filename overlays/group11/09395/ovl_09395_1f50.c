#include "particle_runtime.h"
#include "ovl_resident.h"

extern Slot80 D_01B00C90[];
extern s32 D_01B00F58;
extern s32 D_01B00F60[];

extern HeapMgr D_01B009D8;
extern u8 *D_01B00F54;
struct Chr;
extern void Ch_OptposGet(struct Chr *chr, int index, void *dst);

extern float D_01B00958;
extern const float D_01B00964;
extern struct PtrHolder8 *D_01B009C8;
extern HeapCfg *D_01B009D0;

extern float D_01B01020[][4], D_01B01010[4], D_01B01110[][4][4], D_01B01050[][4][4];
extern float D_01B011D0[], D_01B011E0[];
extern void mega_death_build_jittered_path(float *, float *, float *, int);
extern void op_spline_xyz_table(float *, float *, int);
extern void op_spline_xyz(float *, float, float *, float *, int);
struct PtrHolder8;
extern int op_oef2_se_3d_on(struct PtrHolder8 *ent, const float *a, int b);

int mega_death_soul_spline_init(Slot80 *obj)
{
    int index = obj - D_01B00C90;
    void *actor;

    if (D_01B00F58 - 1 < index)
        return 1;
    if (!D_01B00F60[index])
        return 1;

    actor = MsGetChrHandle(D_01B00F54[index]);
    {
        HeapMgr **slot = &g_PppCurrentHeapMgr;
        HeapCfg *cfg = D_01B009D0;
        DISC_WORD(PppPdt) *args = DISC_PTR(DISC_WORD(PppPdt), cfg->parts);
        *slot = &D_01B009D8;
        _pppStartPart(obj, 0x1000, DISC_PTR(PppPdt, args[3]), 1);
    }
    Ch_OptposGet(actor, 16, &obj->pose.position.x);

    {
        float scale;
        ((Slot80 *)obj)->pose.angles[0] = 0;
        scale = D_01B00958;
        obj->pose.angles[3] = 1;
        obj->pose.scale[0] = scale;
        obj->pose.scale[1] = scale;
        obj->pose.scale[2] = scale;
        obj->pose.angles[1] = 0;
        obj->pose.angles[2] = 0;
        obj->pose.scale[3] = 1.0f;
    }

    sceVu0CopyVector(D_01B01020[index], &obj->pose.position.x);
    mega_death_build_jittered_path(D_01B01020[index], D_01B01010, D_01B01110[index][0], 4);
    op_spline_xyz_table(D_01B01050[index][0], D_01B01110[index][0], 4);

    D_01B011D0[index] = 0.0f;
    D_01B011E0[index] = 1.0f / D_01B00964;
    op_spline_xyz(D_01B01020[index], D_01B011D0[index], D_01B01110[index][0], D_01B01050[index][0], 4);

    {
        struct PtrHolder8 **psound = &D_01B009C8;
        D_01B01020[index][3] = 1.0f;
        op_oef2_se_3d_on(*psound, D_01B01020[index], 0x100);
    }
    return 1;
}
