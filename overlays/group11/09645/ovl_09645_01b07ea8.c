#include "anima_summon.h"

extern int g_caster_id;
extern void *g_anima_chr;
extern struct Chr *g_caster_chr;
extern struct Chr *g_target_chr;
extern EgoCamMat g_camera_mat;

void ChN_DataDispose(s32, s32);
void Ch_Dispose(void *);
void ChN_DisposeSystemMGRP(s32, s32);
void Ch_SetOrgMatrix(struct Chr *, float *);
void Sg_AccSetClear(s32, s32, s32, s32);
void MsEffectEndMotion(s32, s32);
void MsEffectSetMotionFlag(s32);
void EgoCamMat_free(void *);

static __inline__ void ego_cam_mat_free(EgoCamMat *camera)
{
    EgoCamMat *m = camera;
    EgoCamMat_free(&m);
}

s32 unused_anima_summon_cleanup(void)
{
    Sg_AccSetClear(0, 0, 0, 0);
    Ch_Dispose(g_anima_chr);
    ChN_DataDispose(0x300F, 0);
    ChN_DisposeSystemMGRP(0x300F, 1);
    Ch_SetOrgMatrix(g_caster_chr, 0);
    Ch_SetOrgMatrix(g_target_chr, 0);
    ego_cam_mat_free(&g_camera_mat);
    MsEffectSetMotionFlag(g_caster_id);
    MsEffectEndMotion(g_caster_id, 0);
    return 0;
}
