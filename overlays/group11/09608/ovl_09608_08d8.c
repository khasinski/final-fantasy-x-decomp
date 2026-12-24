#include "p8_motion.h"
#include "p8_particle_setup.h"
#include "ovl_resident.h"
/* Battle-effect overlay 09608: 0x01B008D8..0x01B00C60 */

typedef struct {
    u8 pad00[0x04];
    u32 unk04;
    u8 pad08[0x0C];
    u8 b14;
    u8 b15;
    u8 pad16[0x2E];
    void *arr44[8];
} Obj04E0;


extern s32 g_withdraw_target_ids[];
extern u8 g_particle_prop_ops[];
extern u32 g_hide_delay_frames[];
extern const P8MotCmd g_withdraw_motion_cmds[];
extern Obj04E0 g_targets;
extern void party_withdraw_main_task(P8Task *);
extern P8Motion g_motion_seqs[];
extern u32 g_hide_countdowns[];
extern P8PppMgr g_particle_mgr;
extern P8PObj g_target0_particle[];
extern P8PObj g_caster_particles[];
extern P8PObj g_target1_particle[];
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];

extern s32 MsGetChrStatDeath(s32);

extern s32 effect_target_get_chr_id(s32);
extern float effect_target_get_yaw(s32);
extern void effect_target_get_pos(s32, float *, int);
extern s32 effect_target_is_party(s32);
extern void effect_target_set_transparent(s32, int, float);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void effect_se_play(void *, int, int, int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(void *, void *, void *, int);
extern void particle_mgr_start(void *, void *, int, float, int, int, void *);

int party_withdraw_scene_init(void)
{
    u8 *base;
    Obj04E0 *obj;
    P8PppMgr *mgr;
    s32 idx;
    s32 who;
    int i;
    P8PObj *s;

    base = g_work_mem;
    g_particle_heap_buf = base;
    g_ppp_packet_buf = base + 0x40000;

    obj = &g_targets;
    idx = effect_target_get_chr_id(-1);
    if (effect_target_is_party(-1) == 1) {
        idx += 1;
        obj->b14 = idx;
        obj->arr44[idx] = MsGetChrHandle(idx);
        idx += 1;
        obj->b15 = idx;
        obj->arr44[idx] = MsGetChrHandle(idx);
    } else {
        idx -= 1;
        obj->b14 = idx;
        obj->arr44[idx] = MsGetChrHandle(idx);
        idx -= 1;
        obj->b15 = idx;
        obj->arr44[idx] = MsGetChrHandle(idx);
    }
    obj->unk04 = 2;

    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    for (i = 0; i < 3; i++) {
        who = g_withdraw_target_ids[i];
        if (MsGetChrStatDeath(effect_target_get_chr_id(who)) == 0) {
            g_hide_countdowns[i] = g_hide_delay_frames[i];
            effect_motion_seq_init(who, &g_motion_seqs[i], g_withdraw_motion_cmds);
            switch (who) {
            case -1:
                s = g_caster_particles;
                particle_mgr_start(mgr, s, 1, 0.3f, 0xB, 0, 0);
                effect_target_get_pos(-1, s->trans.f, 3);
                s->rot.v.y = effect_target_get_yaw(-1);
                s->trans.f[1] -= 0.5f;
                s++;
                particle_mgr_start(mgr, s, 2, 0.3f, 0x27, 0, 0);
                effect_target_get_pos(-1, s->trans.f, 3);
                s->rot.v.y = effect_target_get_yaw(-1);
                s->trans.f[1] -= 0.5f;
                break;
            case 0:
                s = g_target0_particle;
                particle_mgr_start(mgr, s, 0, 0.3f, 8, 0, 0);
                effect_target_get_pos(0, s->trans.f, 3);
                s->rot.v.y = effect_target_get_yaw(0);
                s->trans.f[1] -= 0.5f;
                break;
            case 1:
                s = g_target1_particle;
                particle_mgr_start(mgr, s, 3, 0.3f, 8, 0, 0);
                effect_target_get_pos(1, s->trans.f, 3);
                s->rot.v.y = effect_target_get_yaw(1);
                s->trans.f[1] -= 0.5f;
                break;
            }
        } else {
            effect_target_set_transparent(who, 0x1E, 0.0f);
            g_motion_seqs[i].done = 1;
            g_hide_countdowns[i] = 0;
        }
    }

    /* DEBT(REG): Keep who live across the loop so it does not coalesce with s in s0. */
    __asm__("" : : "r"(who));
    effect_se_play(g_effect_oef2_data, 0, 0x40, 0x100);
    effect_task_enqueue(effect_task_alloc(party_withdraw_main_task));
    return 0;
}
