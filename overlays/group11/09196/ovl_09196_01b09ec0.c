#include "common.h"
#include "externs.h"

struct Chr;
extern struct Chr *g_prop_chr;
extern struct Chr *g_prop_pair_chrs[2];
extern u8 g_camera_mat[];

void ChN_DataDispose(s32, s32);
void Ch_Dispose(struct Chr *);
void ChN_DisposeSystemMGRP(s32, s32);
void Ch_SetOrgMatrix(struct Chr *, float *);
void Sg_AccSetClear(s32, s32, s32, s32);
void MsEffectEndMotion(s32, s32);
void MsEffectSetMotionFlag(s32);
void EgoCamMat_free(void *);

s32 anima_summon_cleanup(void)
{
    void *args[1];

    Sg_AccSetClear(0, 0, 0, 0);
    Ch_Dispose(g_prop_chr);
    ChN_DataDispose(0x300F, 0);
    ChN_DisposeSystemMGRP(0x300F, 1);
    Ch_Dispose(g_prop_pair_chrs[0]);
    Ch_Dispose(g_prop_pair_chrs[1]);
    ChN_DataDispose(0x3010, 0);
    ChN_DisposeSystemMGRP(0x3010, 1);
    Ch_SetOrgMatrix(g_caster_chr, 0);
    Ch_SetOrgMatrix(g_target_chr, 0);
    args[0] = g_camera_mat;
    EgoCamMat_free(args);
    MsEffectSetMotionFlag(g_caster_id);
    MsEffectEndMotion(g_caster_id, 0);
    return 0;
}
