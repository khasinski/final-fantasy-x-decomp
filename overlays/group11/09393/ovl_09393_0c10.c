/* EE Battle-Effect Overlay: group 0x11, file 09393 (shared 0x01B00C10..0x01B00DB4, also in 09635)
 * Load base: 0x01B00000, .text: 0x01B00C10..0x01B00DB4 (3 functions)
 */
#include "effect_script.h"
#include "common.h"
#include "ffx/oef2.h"
#include "p8_types.h"

typedef struct Cfg09393_09393_0c10 {
    int unk00;
    int count;
    u8 pad08[0x0C];
    u8 ids[0xB0];
    void *chrs[3];
} Cfg09393_09393_0c10;

extern u8 D_01B00040[];
extern EffectScriptWord D_01B00678[];
extern Cfg09393_09393_0c10 D_01B00740;
extern P8PppMgr D_01B07AE8;
extern int D_01B07B28;
extern void *D_01B07B2C;
extern EffectScript D_01B07B30;
extern void *D_01B07C10;
extern Oef2Hdr D_01B0DB50;
extern u8 D_01B93700[];


void hellbiter_script_task(void *a0);
void hellbiter_particles_task(void);
void hellbiter_work_init(void);
void effect_chr_load_start(int id);
int effect_chr_load_poll(int id);
void effect_set_map_color_mod(int a0);
u8 *effect_task_alloc(void *fn);
void effect_task_enqueue(void *p);
void particle_mgr_init(void *a0, void *a1, void *a2, int a3);
void effect_script_start(EffectScript *, EffectScriptWord *);

void hellbiter_load_head_chr_start(void)
{
    effect_chr_load_start(0x10AF);
}

int hellbiter_load_head_chr_poll(void)
{
    return effect_chr_load_poll(0x10AF) == 1;
}

int hellbiter_scene_init(void)
{
    Cfg09393_09393_0c10 *p = &D_01B00740;
    u8 *buf = D_01B93700;
    P8PppMgr *mgr;
    int i;
    u8 *t;

    D_01B07B28 = 0;
    D_01B07B2C = buf + 0x40000;
    D_01B07C10 = buf + 0x140000;
    for (i = p->count - 1; i >= 0; i--) {
        p->ids[i + 3] = p->ids[i];
    }
    p->count += 3;
    mgr = &D_01B07AE8;
    mgr->cfg = op_oef2_a_get(&D_01B0DB50, 8, 0);
    particle_mgr_init(mgr, D_01B00040, buf, 0x40000);
    hellbiter_work_init();
    effect_script_start(&D_01B07B30, D_01B00678);
    effect_set_map_color_mod(1);
    t = effect_task_alloc(hellbiter_script_task);
    t[0x18] = 1;
    effect_task_enqueue(t);
    t = effect_task_alloc(hellbiter_particles_task);
    t[0x18] = 2;
    effect_task_enqueue(t);
    return 0;
}
