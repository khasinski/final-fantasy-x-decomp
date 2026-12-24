/* Effect 09190 (Holy, Blessed Gem): task that drives the scene. It dims the map, fades out all characters who are not
 * targets and plays three particle parts; with the third the map turns black. Then it starts eight bolts one by one,
 * which come down from high above the target (ovl_09190_1ee8.c, the eighth hit applies the damage). At the end the
 * hidden characters and the map light return. */
#include "ovl_resident.h"
#include "externs.h"
#include "scene.h"
#include "model_light_fade.h"

typedef struct {
    EgoTask task;
    unsigned int state;
    u8 pad1C[0xC];
    int boltDelay;
    int frame;
    int boltIndex;
    u16 hidden[32];
    u16 hiddenCount;
} HolyScene;

typedef struct {
    void *p00;
    void *p04;
    union {
        void *p;
        int w;
        float f;
    } u08;
    union {
        void *p;
        int w;
        float f;
    } u0C;
    union {
        void *p;
        int w;
        u8 b;
    } u10;
    union {
        void *p;
        int w;
    } u14;
} OvlArgs24;

typedef struct {
    union {
        OvlArgs24 args;
        HolyTargetsInit targets;
    } message;
    int pad18[2];
    int count;
    EgoTask *task;
} OvlStack;

extern int g_effect_oef2;
extern u8 g_effect_root[];
extern HolyTargets g_target_group;
extern ModelLight g_bg_light;
extern u8 g_intro_part_scale[];
extern u8 g_blackout_part_scale[];
extern u8 g_intro_part_mat[];
extern u8 g_blackout_part_mat[];
extern u8 g_blackout_part[];
extern u8 g_intro_part[];
extern u8 g_intro_world_part[];
extern u8 g_intro_sound[];
extern u8 g_bolts_sound[];
extern HolyBolt g_bolt_tasks[8];

extern int MsGetChrModelID(int);
extern int MsSetChrTransparent(int, float, int);
extern int MsSetChrShadow(int, int);
extern void ego_effect_start_task(void *);
extern void EgoChr_get_optpos17_thunk(void *);
extern void EgoBgVal_init(void *);
extern void EgoBgVal_start_fade(void *);
extern void EgoBgVal_start_fade_with_threshold(void *);
extern void EgoOfsVec_init(void *);
extern void EgoSe_start_thunk(void *);
extern void EgoSe_init(void *);

static inline void hide_bystander(HolyScene *st, HolyTargets *node, u8 *p)
{
    int j;

    for (j = 0; j < node->count; j++) {
        if (node->slots[j].character.id == *p) {
            return;
        }
    }
    MsSetChrTransparent(*p, 0.0f, 10);
    st->hidden[st->hiddenCount] = *p;
    st->hiddenCount++;
}

void holy_scene_task(EgoTaskCall *task)
{
    OvlStack sk;
    HolyScene *st = task->context;

retry:
    switch (st->state) {
    case 0:
        sk.message.targets.group = &g_target_group;
        sk.message.targets.parent = &g_scene_root;
        sk.message.targets.sourceId = g_effect_id;
        sk.message.targets.context = 0;
        sk.message.targets.flags = 1;
        EgoTgts_init_link_list(&sk.message.targets);

        sk.message.args.p00 = g_target_pos;
        sk.message.args.p04 = &g_scene_root;
        EgoVec_init(&sk.message.args);

        sk.message.args.p00 = g_target_group.slots;
        sk.message.args.p04 = g_target_pos + 0x20;
        EgoChr_get_optpos17_thunk(&sk.message.args);

        *(float *)(g_target_pos + 0x2C) = 1.0f;
        sk.message.args.p00 = g_intro_sound;
        sk.message.args.p04 = &g_scene_root;
        sk.message.args.u08.p = g_root_mat;
        sk.message.args.u0C.p = g_target_pos;
        sk.message.args.u10.w = g_effect_oef2;
        sk.message.args.u14.w = 0;
        EgoSe_init(&sk.message.args);

        sk.message.args.p00 = g_intro_sound;
        sk.message.args.p04 = 0;
        EgoSe_start_thunk(&sk.message.args);

        sk.message.args.p00 = &g_bg_light;
        sk.message.args.p04 = g_effect_root;
        EgoBgVal_init(&sk.message.args);

        st->state = 10;
        /* fallthrough */
    case 10:
        {
            HolyTargets *node = &g_target_group;
            u8 *p;
            int i;

            g_bg_light.color[0] = g_bg_light.color[1] = g_bg_light.color[2] =
                g_bg_light.factors[0] = g_bg_light.factors[1] = g_bg_light.factors[2] = g_bg_light.factors[3] = 0.5f;
            sk.message.args.p00 = &g_bg_light;
            sk.message.args.u08.f = 0.05f;
            sk.message.args.p04 = 0;
            EgoBgVal_start_fade(&sk.message.args);

            st->hiddenCount = 0;
            p = MsGetBattleList(16, &sk.count);
            for (i = 0; i < sk.count; i++, p++) {
                hide_bystander(st, node, p);
            }
            st->state = 20;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
    case 20:
        st->frame = 0;
        st->state = 21;
        break;
    case 21:
        if (st->frame >= 15) {
            u8 *p1120 = g_intro_part_scale;
            EgoNode *pa98 = &g_scene_root;
            u8 *p11b0 = g_intro_part_mat;
            u8 *p1550 = g_intro_part;

            sk.message.args.p00 = p1120;
            sk.message.args.p04 = pa98;
            EgoVec_init(&sk.message.args);

            *(float *)(p1120 + 0x20) = 1.0f;
            *(float *)(p1120 + 0x24) = 1.0f;
            *(float *)(p1120 + 0x28) = 1.0f;
            *(float *)(p1120 + 0x2C) = 0.7f;
            sk.message.args.p00 = p11b0;
            sk.message.args.p04 = pa98;
            sk.message.args.u08.p = g_root_mat;
            sk.message.args.u0C.p = p1120 + 0x60;
            sk.message.args.u10.p = g_root_rot;
            sk.message.args.u14.p = p1120;
            EgoStdMat_init(&sk.message.args);

            sk.message.args.p00 = p1550;
            sk.message.args.p04 = g_effect_root;
            sk.message.args.u08.p = p11b0;
            sk.message.args.u0C.p = g_particle_cfg;
            sk.message.args.u10.p = g_particle_heap_mgr;
            sk.message.args.u14.w = 1;
            EgoNdPart_init(&sk.message.args);

            st->state = 40;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 40:
        st->frame = 0;
        st->state = 41;
        break;
    case 41:
        if (st->frame >= 30) {
            sk.message.args.p00 = g_intro_world_part;
            sk.message.args.p04 = g_effect_root;
            sk.message.args.u08.p = g_root_mat;
            sk.message.args.u0C.p = g_particle_cfg;
            sk.message.args.u10.p = g_particle_heap_mgr;
            sk.message.args.u14.w = 3;
            EgoNdPart_init(&sk.message.args);

            st->frame = 0;
            st->state++;
        }
        break;
    case 42:
        if (st->frame >= 5) {
            int m;

            g_bg_light.color[0] = g_bg_light.color[1] = g_bg_light.color[2] =
                g_bg_light.factors[0] = g_bg_light.factors[1] = g_bg_light.factors[2] = g_bg_light.factors[3] = 0.0f;
            sk.message.args.p00 = &g_bg_light;
            sk.message.args.p04 = 0;
            sk.message.args.u08.f = 1.0f;
            EgoBgVal_start_fade(&sk.message.args);

            {
                u8 *p1150 = g_blackout_part_scale;
                u8 *p1300 = g_blackout_part_mat;
                u8 *p1450 = g_blackout_part;
                int c;

                sk.message.args.p04 = &g_scene_root;
                sk.message.args.p00 = p1150;
                EgoVec_init(&sk.message.args);

                c = g_target_ids;
                *(float *)(p1150 + 0x20) = 1.0f;
                *(float *)(p1150 + 0x24) = 1.0f;
                *(float *)(p1150 + 0x28) = 1.0f;
                m = MsGetChrModelID(c);
                switch (m) {
                case 4232:
                case 4233:
                case 4236:
                    *(float *)(p1150 + 0x2C) = 4.0f;
                    break;
                default:
                    {
                        float one = 1.0f;
                        *(float *)(p1150 + 0x2C) = one;
                    }
                    break;
                }

                sk.message.args.p00 = p1300;
                sk.message.args.p04 = &g_scene_root;
                sk.message.args.u08.p = g_root_mat;
                sk.message.args.u0C.p = g_target_pos;
                sk.message.args.u10.p = g_root_rot;
                sk.message.args.u14.p = p1150;
                EgoStdMat_init(&sk.message.args);

                sk.message.args.p00 = p1450;
                sk.message.args.p04 = g_effect_root;
                sk.message.args.u08.p = p1300;
                sk.message.args.u0C.p = g_particle_cfg;
                sk.message.args.u10.p = g_particle_heap_mgr;
                sk.message.args.u14.w = 0;
                EgoNdPart_init(&sk.message.args);
            }

            MsSetChrShadow(g_target_ids, 0);
            st->frame = 0;
            st->state++;
        }
        break;
    case 43:
        if (st->frame >= 50) {
            st->state = 30;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 30:
        sk.message.args.p00 = &g_bolt_origin_pos;
        sk.message.args.p04 = &g_scene_root;
        sk.message.args.u08.p = g_target_pos;
        EgoOfsVec_init(&sk.message.args);

        g_bolt_origin_pos.offset[1] = -300.0f;
        sk.message.args.p00 = g_bolts_sound;
        sk.message.args.p04 = &g_scene_root;
        sk.message.args.u08.p = g_root_mat;
        sk.message.args.u0C.p = g_target_pos;
        sk.message.args.u10.w = g_effect_oef2;
        sk.message.args.u14.w = 1;
        EgoSe_init(&sk.message.args);

        sk.message.args.p00 = g_bolts_sound;
        sk.message.args.p04 = 0;
        EgoSe_start_thunk(&sk.message.args);

        st->boltDelay = 0;
        st->boltIndex = 0;
        st->state++;
        break;
    case 31:
        {
            int t = st->boltDelay;
            int prev = t;
            t = t - 1;
            st->boltDelay = t;
            if (prev != 0) {
                break;
            }
        }
        ego_effect_start_task(&g_bolt_tasks[st->boltIndex]);
        if (++st->boltIndex >= 8) {
            st->state = 50;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        st->boltDelay = (MsRnd() & 3) + 2;
        break;
    case 50:
        st->frame = 0;
        st->state = 51;
        break;
    case 51:
        if (st->frame >= 25) {
            int i;
            for (i = 0; i < st->hiddenCount; i++) {
                MsSetChrVisible(st->hidden[i], 1);
                MsSetChrTransparent(st->hidden[i], 1.0f, 15);
            }
            st->state++;
            st->frame = 0;
        }
        break;
    case 52:
        if (st->frame >= 15) {
            g_bg_light.color[0] = g_bg_light.color[1] = g_bg_light.color[2] =
                g_bg_light.factors[0] = g_bg_light.factors[1] = g_bg_light.factors[2] = g_bg_light.factors[3] = 1.0f;
            sk.message.args.p00 = &g_bg_light;
            sk.message.args.u08.f = 0.05f;
            sk.message.args.u0C.f = 1.0f;
            sk.message.args.p04 = 0;
            EgoBgVal_start_fade_with_threshold(&sk.message.args);

            st->state = 10000;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10000:
        sk.task = task->task;
        EgoListItm_unlink(&sk.task);
        break;
    }

    st->frame++;
}
