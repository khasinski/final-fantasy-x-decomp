#include "particle_step.h"
/* Battle-effect overlay 09584: 0x01B010D8..0x01B01554 */
#include "particle_runtime.h"
#include "ffx/chr_shade.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"

extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_seymour_parts[];
extern char g_msg_s1_chrfadeout_init[];
extern char g_msg_s1_dark_init[];
extern char g_msg_s1_bghide_close[];
extern char g_msg_s1_dark_close[];
extern char g_msg_s1_seymour_init[];

int effect_debug_log(char *, ...);
void timed_effect_ring_update(void *);

void seymour_pyrefly_chr_fadeout_init(struct Chr **p)
{
    effect_debug_log(g_msg_s1_chrfadeout_init, g_effect_frame);
    Ch_SetTransparent(*p, 0.0f, 0x14);
}

int seymour_pyrefly_bghide_init(void)
{
    effect_debug_log(g_msg_s1_dark_init, g_effect_frame);
    yiRenderDisable(1);
    return 1;
}

int seymour_pyrefly_bghide_update(void)
{
    return 1;
}

int seymour_pyrefly_bghide_close(void)
{
    effect_debug_log(g_msg_s1_bghide_close, g_effect_frame);
    yiRenderEnable(1);
    return 1;
}

void seymour_pyrefly_before_ot_cb(void *arg0, void *arg1)
{
    g_pppPacketPtr = g_ppp_packet_buf;
    timed_effect_ring_update(g_dark_tt_scene);
}

int seymour_pyrefly_dark_init(Slot80 *p)
{
    int i;

    effect_debug_log(g_msg_s1_dark_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 6), 1);
    p->pose.position.x = 0.200000003f;
    p->pose.position.y = -30.3999977f;
    p->pose.position.z = 139.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.175595999f;
    p->pose.scale[3] = 1.0f;
    for (i = 0; i < 9; i++) {
        Ch_DrawSetSituation(g_scene_chrs[i], 1);
    }
    return 1;
}

int seymour_pyrefly_dark_update(Slot80 *p)
{
    func_002DA610(0, 0);
    op_zbuf_fill(0);
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    if (_pppRunPart(p, PARTICLE_STEP_CALLBACKS) != 0) {
        Ch_DrawMainSituation(1);
        return 0;
    }
    Ch_DrawMainSituation(1);
    return 1;
}

int seymour_pyrefly_dark_close(Slot80 *p)
{
    int i;

    effect_debug_log(g_msg_s1_dark_close, g_effect_frame);
    for (i = 0; i < 9; i++) {
        Ch_DrawSetSituation(g_scene_chrs[i], 0);
    }
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(p);
    return 1;
}

int seymour_pyrefly_seymour_init(Slot80 *p)
{
    effect_debug_log(g_msg_s1_seymour_init, g_effect_frame);
    if (p - g_seymour_parts == 0) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 3), 1);
        p->pose.position.x = -0.799998999f;
        p->pose.position.y = -1.99999702f;
        p->pose.position.z = 135.0f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.0985959992f;
        p->pose.scale[3] = 1.0f;
    } else {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 4), 1);
        p->pose.position.x = -0.799998999f;
        p->pose.position.y = -35.3996506f;
        p->pose.position.z = 135.0f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.0795959979f;
        p->pose.scale[3] = 1.0f;
    }
    return 1;
}
