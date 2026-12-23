#include "ovl_resident.h"
#include "externs.h"
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 pad00[0x18];
    unsigned int state;
    u8 pad1C[0xC];
    int w28;
    int frame;
    int w30;
    u16 arr34[32];
    u16 h74;
} Ovl22f8State;

typedef struct {
    int w00;
    void *p04;
} OvlTask_09190_22f8;

typedef struct {
    u8 pad00[0x20];
    struct {
        u8 pad00[0x54];
        int w54;
        u8 pad58[0x48];
    } arr20[8];
    u8 pad520[4];
    int w524;
} OvlNode2eb0;

typedef struct {
    u8 pad00[0x30];
    float f30;
    float f34;
    float f38;
    u8 pad3C[0x24];
    float f60;
    float f64;
    float f68;
    float f6C;
} Ovl1060;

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
    OvlArgs24 args;
    int pad18[2];
    int count;
    int sp24;
} OvlStack;

extern int g_effect_oef2;
extern u8 g_effect_root[];
extern OvlNode2eb0 g_target_group;
extern Ovl1060 g_bg_light;
extern u8 g_intro_part_scale[];
extern u8 g_blackout_part_scale[];
extern u8 g_intro_part_mat[];
extern u8 g_blackout_part_mat[];
extern u8 g_blackout_part[];
extern u8 g_intro_part[];
extern u8 g_intro_world_part[];
extern u8 g_intro_sound[];
extern u8 g_bolts_sound[];
extern u8 g_bolt_tasks[];

extern int MsGetChrModelID(int);
extern int MsSetChrTransparent(int, int, float);
extern int MsSetChrShadow(int, int);
extern void ego_effect_start_task(void *);
extern void EgoTgts_init_link_list(void *);
extern void EgoChr_get_optpos17_thunk(void *);
extern void EgoBgVal_init(void *);
extern void EgoBgVal_start_fade(void *);
extern void EgoBgVal_start_fade_with_threshold(void *);
extern void EgoOfsVec_init(void *);
extern void EgoSe_start_thunk(void *);
extern void EgoSe_init(void *);

static inline void hide_bystander(Ovl22f8State *st, OvlNode2eb0 *node, u8 *p)
{
    int j;

    for (j = 0; j < node->w524; j++) {
        if (*(int *)((u8 *)node + j * 0xA0 + 0x74) == *p) {
            return;
        }
    }
    MsSetChrTransparent(*p, 10, 0.0f);
    st->arr34[st->h74] = *p;
    st->h74++;
}

void holy_scene_task(OvlTask_09190_22f8 *task)
{
    OvlStack sk;
    Ovl22f8State *st = (Ovl22f8State *)task->p04;

retry:
    switch (st->state) {
    case 0:
        sk.args.p00 = &g_target_group;
        sk.args.p04 = g_scene_root;
        sk.args.u08.w = g_effect_id;
        sk.args.u0C.w = 0;
        sk.args.u10.b = 1;
        EgoTgts_init_link_list(&sk.args);

        sk.args.p00 = g_target_pos;
        sk.args.p04 = g_scene_root;
        EgoVec_init(&sk.args);

        sk.args.p00 = g_target_group.arr20;
        sk.args.p04 = g_target_pos + 0x20;
        EgoChr_get_optpos17_thunk(&sk.args);

        *(float *)(g_target_pos + 0x2C) = 1.0f;
        sk.args.p00 = g_intro_sound;
        sk.args.p04 = g_scene_root;
        sk.args.u08.p = g_root_mat;
        sk.args.u0C.p = g_target_pos;
        sk.args.u10.w = g_effect_oef2;
        sk.args.u14.w = 0;
        EgoSe_init(&sk.args);

        sk.args.p00 = g_intro_sound;
        sk.args.p04 = 0;
        EgoSe_start_thunk(&sk.args);

        sk.args.p00 = &g_bg_light;
        sk.args.p04 = g_effect_root;
        EgoBgVal_init(&sk.args);

        st->state = 10;
        /* fallthrough */
    case 10:
        {
            OvlNode2eb0 *node = &g_target_group;
            u8 *p;
            int i;

            g_bg_light.f30 = g_bg_light.f34 = g_bg_light.f38 =
                g_bg_light.f60 = g_bg_light.f64 = g_bg_light.f68 = g_bg_light.f6C = 0.5f;
            sk.args.p00 = &g_bg_light;
            sk.args.u08.f = 0.05f;
            sk.args.p04 = 0;
            EgoBgVal_start_fade(&sk.args);

            st->h74 = 0;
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
            u8 *pa98 = g_scene_root;
            u8 *p11b0 = g_intro_part_mat;
            u8 *p1550 = g_intro_part;

            sk.args.p00 = p1120;
            sk.args.p04 = pa98;
            EgoVec_init(&sk.args);

            *(float *)(p1120 + 0x20) = 1.0f;
            *(float *)(p1120 + 0x24) = 1.0f;
            *(float *)(p1120 + 0x28) = 1.0f;
            *(float *)(p1120 + 0x2C) = 0.7f;
            sk.args.p00 = p11b0;
            sk.args.p04 = pa98;
            sk.args.u08.p = g_root_mat;
            sk.args.u0C.p = p1120 + 0x60;
            sk.args.u10.p = g_root_rot;
            sk.args.u14.p = p1120;
            EgoStdMat_init(&sk.args);

            sk.args.p00 = p1550;
            sk.args.p04 = g_effect_root;
            sk.args.u08.p = p11b0;
            sk.args.u0C.p = g_particle_cfg;
            sk.args.u10.p = g_particle_heap_mgr;
            sk.args.u14.w = 1;
            EgoNdPart_init(&sk.args);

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
            sk.args.p00 = g_intro_world_part;
            sk.args.p04 = g_effect_root;
            sk.args.u08.p = g_root_mat;
            sk.args.u0C.p = g_particle_cfg;
            sk.args.u10.p = g_particle_heap_mgr;
            sk.args.u14.w = 3;
            EgoNdPart_init(&sk.args);

            st->frame = 0;
            st->state++;
        }
        break;
    case 42:
        if (st->frame >= 5) {
            int m;

            g_bg_light.f30 = g_bg_light.f34 = g_bg_light.f38 =
                g_bg_light.f60 = g_bg_light.f64 = g_bg_light.f68 = g_bg_light.f6C = 0.0f;
            sk.args.p00 = &g_bg_light;
            sk.args.p04 = 0;
            sk.args.u08.f = 1.0f;
            EgoBgVal_start_fade(&sk.args);

            {
                u8 *p1150 = g_blackout_part_scale;
                u8 *p1300 = g_blackout_part_mat;
                u8 *p1450 = g_blackout_part;
                int c;

                sk.args.p04 = g_scene_root;
                sk.args.p00 = p1150;
                EgoVec_init(&sk.args);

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

                sk.args.p00 = p1300;
                sk.args.p04 = g_scene_root;
                sk.args.u08.p = g_root_mat;
                sk.args.u0C.p = g_target_pos;
                sk.args.u10.p = g_root_rot;
                sk.args.u14.p = p1150;
                EgoStdMat_init(&sk.args);

                sk.args.p00 = p1450;
                sk.args.p04 = g_effect_root;
                sk.args.u08.p = p1300;
                sk.args.u0C.p = g_particle_cfg;
                sk.args.u10.p = g_particle_heap_mgr;
                sk.args.u14.w = 0;
                EgoNdPart_init(&sk.args);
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
        sk.args.p00 = g_bolt_origin_pos;
        sk.args.p04 = g_scene_root;
        sk.args.u08.p = g_target_pos;
        EgoOfsVec_init(&sk.args);

        *(float *)(g_bolt_origin_pos + 0x34) = -300.0f;
        sk.args.p00 = g_bolts_sound;
        sk.args.p04 = g_scene_root;
        sk.args.u08.p = g_root_mat;
        sk.args.u0C.p = g_target_pos;
        sk.args.u10.w = g_effect_oef2;
        sk.args.u14.w = 1;
        EgoSe_init(&sk.args);

        sk.args.p00 = g_bolts_sound;
        sk.args.p04 = 0;
        EgoSe_start_thunk(&sk.args);

        st->w28 = 0;
        st->w30 = 0;
        st->state++;
        break;
    case 31:
        {
            int t = st->w28;
            int prev = t;
            t = t - 1;
            st->w28 = t;
            if (prev != 0) {
                break;
            }
        }
        ego_effect_start_task(g_bolt_tasks + st->w30 * 0x1020);
        if (++st->w30 >= 8) {
            st->state = 50;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        st->w28 = (MsRnd() & 3) + 2;
        break;
    case 50:
        st->frame = 0;
        st->state = 51;
        break;
    case 51:
        if (st->frame >= 25) {
            int i;
            for (i = 0; i < st->h74; i++) {
                MsSetChrVisible(st->arr34[i], 1);
                MsSetChrTransparent(st->arr34[i], 15, 1.0f);
            }
            st->state++;
            st->frame = 0;
        }
        break;
    case 52:
        if (st->frame >= 15) {
            g_bg_light.f30 = g_bg_light.f34 = g_bg_light.f38 =
                g_bg_light.f60 = g_bg_light.f64 = g_bg_light.f68 = g_bg_light.f6C = 1.0f;
            sk.args.p00 = &g_bg_light;
            sk.args.u08.f = 0.05f;
            sk.args.u0C.f = 1.0f;
            sk.args.p04 = 0;
            EgoBgVal_start_fade_with_threshold(&sk.args);

            st->state = 10000;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10000:
        sk.sp24 = task->w00;
        EgoListItm_unlink(&sk.sp24);
        break;
    }

    st->frame++;
}
