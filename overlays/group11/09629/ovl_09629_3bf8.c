/* Group 11 effect 09629 (overdrive Draws Sword of Auron): the scene. */
#include "../../ego_init.h"
#include "ovl_resident.h"

typedef struct SceneWork {
    EgoTask task;
    u32 state;                  /* 0x18 */
    s32 totalFrames;            /* 0x1C */
    s32 frames;                 /* 0x20 left in this state */
    u8 pad24[0xC];
    EgoChr caster;              /* 0x30 */
    EgoVec position;            /* 0xD0 */
    EgoVec scale;               /* 0x100 */
    EgoVec partOffset;          /* 0x130 */
    EgoVec partScale;           /* 0x160 */
    EgoIVec angles;             /* 0x190 */
    EgoIVec partAngles;         /* 0x1C0 */
    EgoStdMat casterMat;        /* 0x1F0 */
    EgoStdMat partMat;          /* 0x340 */
    EgoNdPart part;             /* 0x490 */
    EgoSe se[2];                /* 0x590 */
    u8 trail[0xE6C];            /* 0x600 draws_sword_blade_trail_task */
    s32 trailState;             /* 0x146C */
    u8 pad1470[0x10];
    u8 glow[0x100];             /* 0x1480 draws_sword_chr_glow_task */
    u8 light[0xE0];             /* 0x1580 draws_sword_light_pulse_task */
    u8 fpEnable[8][0x44];       /* 0x1660 draws_sword_fp_enable_task */
    u8 aura[0x40];              /* 0x1880 draws_sword_aura_fp_task */
} SceneWork;

extern struct Oef2Hdr *g_effect_oef2;  /* resources of the effect */
extern int g_caster_id;          /* caster */
extern EgoVec g_root_pos;       /* position 0 */
extern EgoStdMat g_root_mat;    /* world */
extern EgoNode g_scene_root;      /* parent of the positions, matrices and sounds */
extern EgoNode g_effect_root;      /* parent of the particles */
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;
extern u8 g_chr_glow_mdc_buf[];

extern int MsEffectCheckMotion(int);
extern int Ch_SetCalcNorm(struct Chr *chr, int on);
extern u8 *MsGetBattleList(int list, int *count);
extern struct Chr *MsGetChrHandle(int id);
extern int MsSetChrVisible(int id, int visible);

extern void draws_sword_blade_trail_start(void *trail, EgoChr *caster);
extern void draws_sword_fp_enable_start(void *work, int index);
extern void draws_sword_aura_fp_start(void *work);
extern void draws_sword_chr_glow_start(void *work, EgoChr *caster, EgoStdMat *mat, void *a3, int a4);
extern void draws_sword_light_pulse_start(void *work, EgoChr *caster, EgoStdMat *mat);

void draws_sword_scene_task(EgoTaskCall *call)
{
    EgoFloat4 vector;           /* not used */
    SceneWork *work = call->context;

retry:
    switch (work->state) {
    case 0:
        ego_chr_init(&work->caster, &g_scene_root, g_caster_id, 0);
        ego_vec_init(&work->position, &g_scene_root);
        ego_chr_get_pos(&work->caster, &work->position.v);
        work->position.v.w = 1.0f;
        ego_ivec_init(&work->angles, &g_scene_root);
        ego_chr_get_yaw16(&work->caster, &work->angles.v);
        ego_vec_init(&work->scale, &g_scene_root);
        ego_chr_get_scale(&work->caster, &work->scale.v);
        ego_std_mat_init(&work->casterMat, &g_scene_root, &g_root_mat, &work->position, &work->angles, &work->scale);

        ego_vec_init(&work->partOffset, &g_scene_root);
        work->partOffset.v.x = 0.0f;
        work->partOffset.v.y = -30.0f;
        work->partOffset.v.z = 5.0f;
        work->partOffset.v.w = 1.0f;
        ego_ivec_init(&work->partAngles, &g_scene_root);
        work->partAngles.v.x = 0;
        work->partAngles.v.y = 0;
        work->partAngles.v.z = 0;
        ego_vec_init(&work->partScale, &g_scene_root);
        work->partScale.v.x = 1.0f;
        work->partScale.v.y = 1.0f;
        work->partScale.v.z = 1.0f;
        work->partScale.v.w = 8.0f;
        ego_se_init(&work->se[0], &g_scene_root, &g_root_mat, &g_root_pos, g_effect_oef2, 0);
        work->se[0].flags |= 6;
        ego_se_start(&work->se[0], 0);
        ego_std_mat_init(&work->partMat, &g_scene_root, &work->casterMat, &work->partOffset, &work->partAngles,
                         &work->partScale);
        {
            int count;
            u8 *id = MsGetBattleList(11, &count);
            int i;

            for (i = 0; i < count; i++)
                Ch_SetCalcNorm(MsGetChrHandle(*id++), 1);
        }
        work->state = 40;
        goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case 40:
        draws_sword_fp_enable_start(work->fpEnable[0], 0);
        work->frames = 30;
        work->state++;
        break;
    case 41:
        if (work->frames <= 0) {
            draws_sword_fp_enable_start(work->fpEnable[1], 1);
            work->frames = 30;
            work->state++;
        }
        break;
    case 42:
        if (work->frames <= 0) {
            draws_sword_fp_enable_start(work->fpEnable[2], 2);
            work->frames = 30;
            work->state++;
        }
        break;
    case 43:
        if (work->frames <= 0) {
            draws_sword_fp_enable_start(work->fpEnable[3], 3);
            work->frames = 30;
            work->state++;
        }
        break;
    case 44:
        if (work->frames <= 0) {
            draws_sword_fp_enable_start(work->fpEnable[4], 4);
            work->frames = 30;
            work->state++;
        }
        break;
    case 45:
        if (work->frames <= 0) {
            draws_sword_fp_enable_start(work->fpEnable[5], 5);
            work->frames = 30;
            work->state++;
        }
        break;
    case 46:
        if (work->frames <= 0) {
            draws_sword_fp_enable_start(work->fpEnable[6], 6);
            work->frames = 30;
            work->state++;
        }
        break;
    case 47:
        if (work->frames <= 0) {
            draws_sword_fp_enable_start(work->fpEnable[7], 7);
            work->frames = 50;
            work->state++;
        }
        break;
    case 48:
        if (work->frames <= 0) {
            draws_sword_aura_fp_start(work->aura);
            work->frames = 70;
            work->state = 10;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 10:
        if (work->frames <= 0) {
            int count;
            u8 *id;
            int i;

            draws_sword_chr_glow_start(work->glow, &work->caster, &work->casterMat, g_chr_glow_mdc_buf, 0x60000);
            draws_sword_light_pulse_start(work->light, &work->caster, &work->casterMat);
            id = MsGetBattleList(9, &count);
            for (i = 0; i < count; i++)
                MsSetChrVisible(*id++, 0);
            MsEffectSetMotion(g_caster_id, 218);
            work->frames = 100;
            work->state++;
        }
        /* fallthrough */
    case 11:
        if (work->frames <= 0) {
            ego_se_init(&work->se[1], &g_scene_root, &work->partMat, &g_root_pos, g_effect_oef2, 2);
            ego_se_start(&work->se[1], 0);
            ego_part_init(&work->part, &g_effect_root, &work->partMat, g_particle_cfg, &g_particle_heap_mgr, 0);
            draws_sword_blade_trail_start(work->trail, &work->caster);
            work->frames = 120;
            work->state++;
        }
        break;
    case 12:
        if (work->frames <= 0) {
            work->state = 10000;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 10000:
        if (MsEffectCheckMotion(g_caster_id) != 0) {
            work->trailState = 10000;
            {
                int count;
                u8 *id = MsGetBattleList(9, &count);
                int i;

                for (i = 0; i < count; i++)
                    MsSetChrVisible(*id++, 1);
            }
            {
                int count;
                u8 *id = MsGetBattleList(11, &count);
                int i;

                for (i = 0; i < count; i++)
                    Ch_SetCalcNorm(MsGetChrHandle(*id++), 0);
            }
            ego_chr_detach(&work->caster);
            ego_chr_restore(&work->caster);
            ego_task_unlink(call->task);
        }
        break;
    }

    work->frames--;
    work->totalFrames++;
}
