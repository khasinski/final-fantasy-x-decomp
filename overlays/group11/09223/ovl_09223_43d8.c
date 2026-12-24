#include "common.h"
#include "ego_init.h"
#include "ovl_resident.h"
#include "externs.h"

extern s32 g_miss_result_sent;
extern s32 g_hit_motion_kinds[];

typedef struct {
    u8 pad00[0x18];
    float f18;          /* 0x018 */
    s16 state;          /* 0x01C */
    s16 flag;           /* 0x01E */
    u8 pad20[0x1D0];
    float f1F0;         /* 0x1F0 */
    float f1F4;         /* 0x1F4 */
    float f1F8;         /* 0x1F8 */
    u8 pad1FC[0x14];
    float f210[4];      /* 0x210 */
    EgoNdPart part;     /* 0x220 */
    EgoVec pos;         /* 0x320 (v at 0x340) */
    EgoStdMat mat;      /* 0x350 */
} Obj43D8;

typedef struct {
    EgoTask *unk00;
    Obj43D8 *unk04;
} Arg43D8;

void seed_burst_seed_task(Arg43D8 *a0) {
    u8 pad[0x30];
    Obj43D8 *s4 = a0->unk04;
    (void)pad;

    s4->f18 += 1.0f / 30.0f;
    if (s4->f18 >= 1.0f) {
        s4->state = 1;
    }
    switch (s4->state) {
        case 0:
            if (s4->f18 < 0.02f) {
                break;
            }
            if (s4->flag != 0) {
                if (g_attack_missed == 0) {
                    MsSetDamage(g_caster_id, -5, 0);
                }
            } else if (g_attack_missed != 0) {
                if (g_miss_result_sent == 0) {
                    MsSetDamage(g_caster_id, -5, 0);
                    g_miss_result_sent++;
                }
            } else {
                MsDamageSetMotion(g_target_ids, g_hit_motion_kinds[MsRnd() & 1], 1);
            }
            if (g_attack_missed == 0) {
                ego_vec_init(&s4->pos, (EgoNode *)g_scene_root);
                sceVu0CopyVector(&s4->pos.v.x, s4->f210);
                ego_std_mat_init(
                    &s4->mat, (EgoNode *)g_scene_root, (EgoStdMat *)g_root_mat,
                    &s4->pos, (EgoIVec *)g_hit_effect_rot, (EgoVec *)g_hit_effect_scale
                );
                ego_part_init(
                    &s4->part, (EgoNode *)g_effect_root, &s4->mat,
                    (EgoPartRes *)g_particle_cfg, (struct HeapMgr *)g_particle_heap_mgr, 0
                );
            }
            s4->f1F0 *= -0.01f;
            s4->f1F8 *= -0.01f;
            s4->state = 1;
            /* fallthrough */
        case 1:
            ego_task_unlink(a0->unk00);
            break;
    }
}
