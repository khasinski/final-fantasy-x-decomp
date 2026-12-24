#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"

extern float g_swimsplash_paths[2][2][4];
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_swimsplash_parts[];
extern int g_effect_frame;
extern int g_s3_tt_scene;
extern char g_msg_s3_swimsplash_init[];

int effect_debug_log(char *, ...);

int geosgano_swimsplash_init(Slot80 *p)
{
    effect_debug_log(g_msg_s3_swimsplash_init, g_effect_frame);
    if (p - g_swimsplash_parts == 0) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 15), 1);
        p->pose.position.x = -155.0405579f;
        p->pose.position.y = -121.0739441f;
        p->pose.position.z = 146.0440063f;
        p->pose.position.w = 0.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0x7183;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.1104919985f;
        p->pose.scale[3] = 1.0f;
    } else {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 16), 1);
        p->pose.position.x = -159.4998474f;
        p->pose.position.y = -121.0054626f;
        p->pose.position.z = 137.3176575f;
        p->pose.position.w = 0.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0x6A24;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.1003910005f;
        p->pose.scale[3] = 1.0f;
    }
    return 1;
}

int geosgano_swimsplash_update(Slot80 *p)
{
    float diff[4];
    float scaled[4];
    float t = (float)(g_s3_tt_scene - 0x10A) / 51.0f;

    if (p - g_swimsplash_parts == 0) {
        sceVu0SubVector(diff, g_swimsplash_paths[0][1], g_swimsplash_paths[0][0]);
        sceVu0ScaleVectorXYZ(scaled, diff, t);
        sceVu0AddVector(&p->pose.position.x, g_swimsplash_paths[0][0], scaled);
    } else {
        sceVu0SubVector(diff, g_swimsplash_paths[1][1], g_swimsplash_paths[1][0]);
        sceVu0ScaleVectorXYZ(scaled, diff, t);
        sceVu0AddVector(&p->pose.position.x, g_swimsplash_paths[1][0], scaled);
    }
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}
