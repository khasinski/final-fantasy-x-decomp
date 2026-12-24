/* Battle-effect overlay 09709: 0x01B00BB8..0x01B00D30 */
#include "particle_runtime.h"

#include "ovl_resident.h"
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern int g_effect_frame;
extern char g_msg_s1_splash_hand_init[];

void chr_get_elem_mtx_normalized(void *, int, float (*)[4]);
void mtx_look_dir(float (*)[4], float *);
void mtx_make_scale_uniform(float (*)[4], float);
int effect_debug_log(char *, ...);

void lake_build_surface_mtx_bone(float (*out)[4], void *chr, int bone, float y, float s)
{
    float m0[4][4];
    float m1[4][4];
    float m2[4][4];
    float v[4];

    chr_get_elem_mtx_normalized(chr, bone, m1);
    sceVu0CopyVector(v, m1[1]);
    v[1] = 0.0f;
    mtx_look_dir(m0, v);
    sceVu0CopyVector(m0[3], m1[3]);
    m0[3][1] = y;
    mtx_make_scale_uniform(m2, s);
    sceVu0MulMatrix(out, m0, m2);
}

int macalania_spring2_hand_splash_init(Slot80 *p)
{
    effect_debug_log(g_msg_s1_splash_hand_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 11), 1);
    p->pose.position.x = 1.90999699f;
    p->pose.position.y = -0.00999999978f;
    p->pose.position.z = -4.17999887f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0x4AA6;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.00545400009f;
    p->pose.scale[3] = 1.0f;
    return 1;
}
