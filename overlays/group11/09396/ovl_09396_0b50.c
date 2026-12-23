/* EE Battle-Effect Overlay: group 0x11, file 09396 (0x01B00B50..0x01B00C58)
 * Load base: 0x01B00000, .text: 0x01B00B50..0x01B00C58 (1 function)
 */
#include "effect_script.h"
#include "common.h"
#include "ffx/oef2.h"
#include "p8_types.h"

extern u8 D_01B00040[];
extern EffectScriptWord D_01B00608[];
extern P8PppMgr D_01B07AA0;
extern int D_01B07AE0;
extern void *D_01B07AE4;
extern EffectScript D_01B07AE8;
extern void *D_01B07B68;
extern void *D_01B07B6C;
extern Oef2Hdr D_01B0D5C0;
extern u8 D_01B91540[];

extern void mind_blast_script_task(void);
extern void mind_blast_particles_task(void);

void particle_mgr_init(void *, void *, void *, int);
void mind_blast_work_init(void);
void mind_blast_rebind_shatter_tex0(void);
void effect_script_start(EffectScript *, EffectScriptWord *);
void effect_set_map_color_mod(int);
u8 *effect_task_alloc(void *);
void effect_task_enqueue(void *);

int mind_blast_scene_init(void)
{
    u8 *buf = D_01B91540;
    P8PppMgr *mgr = &D_01B07AA0;
    u8 *t;

    D_01B07AE0 = 0;
    D_01B07AE4 = buf + 0x40000;
    D_01B07B6C = buf + 0xE0000;
    D_01B07B68 = buf + 0x148000;
    mgr->cfg = op_oef2_a_get(&D_01B0D5C0, 8, 0);
    particle_mgr_init(mgr, D_01B00040, buf, 0x40000);
    mind_blast_work_init();
    mind_blast_rebind_shatter_tex0();
    effect_script_start(&D_01B07AE8, D_01B00608);
    effect_set_map_color_mod(1);
    t = effect_task_alloc(mind_blast_script_task);
    t[0x18] = 1;
    effect_task_enqueue(t);
    t = effect_task_alloc(mind_blast_particles_task);
    t[0x18] = 2;
    effect_task_enqueue(t);
    return 0;
}
