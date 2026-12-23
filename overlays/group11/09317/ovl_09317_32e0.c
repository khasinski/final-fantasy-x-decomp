struct Oef2Hdr;
#include "ego_init.h"
#include "ovl_resident.h"

typedef struct {
    EgoTask task;
    u32 state;
    char pad1C[0xC];
    int counter28;
    int counter2C;
    int count;
    EgoChr **nodes;
} DoubleReaperScene;

extern int g_caster_id;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern u8 g_chr_draw[];
extern EgoIVec g_slash_part_rots[8];
extern EgoChr g_monster1_ego_chr;
extern EgoVec g_targets_center_pos;
extern EgoVec g_slash_part_vecs[8];
extern EgoFloat4 g_monster1_ground_pos_vec;
extern EgoStdMat g_slash_part_mats[8];
extern EgoNdPart g_slash_parts[8];
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern void EgoChrDraw_mark_done(void *);
extern void EgoChr_check_motion_thunk(void *);
extern void EgoChr_play_motion_thunk(void *);
extern void EgoChr_get_center_pos_thunk(void *);
extern void func_01B06818(void *);
extern void func_01B068C0(void *);
extern void EgoChr_start_motion_move_thunk(void *);
extern void EgoChr_face_pos_thunk(void *);
extern void func_01B069D8(void *);
extern void EgoChr_get_yaw16_to_pos_thunk(void *);
extern void func_01B06AE8(void *);
extern void func_01B06BF0(void *);

static __inline__ void call_65e8(EgoChr *chr, s32 motion)
{
    struct { EgoChr *chr; s32 motion; } m;
    m.chr = chr;
    m.motion = motion;
    EgoChr_play_motion_thunk(&m);
}

static __inline__ void call_6738(EgoChr *chr, EgoFloat4 *out)
{
    struct { EgoChr *chr; EgoFloat4 *out; } m;
    m.chr = chr;
    m.out = out;
    EgoChr_get_center_pos_thunk(&m);
}

static __inline__ void call_6818(EgoChr *chr, EgoFloat4 *out)
{
    struct { EgoChr *chr; EgoFloat4 *out; } m;
    m.chr = chr;
    m.out = out;
    func_01B06818(&m);
}

static __inline__ void call_68c0(EgoChr *chr, EgoFloat4 *out)
{
    struct { EgoChr *chr; EgoFloat4 *out; } m;
    m.chr = chr;
    m.out = out;
    func_01B068C0(&m);
}

static __inline__ void call_68f8(EgoChr *chr, s32 motion, EgoFloat4 *pos, float speed)
{
    struct { EgoChr *chr; s32 motion; EgoFloat4 *pos; float speed; } m;
    m.chr = chr;
    m.motion = motion;
    m.pos = pos;
    m.speed = speed;
    EgoChr_start_motion_move_thunk(&m);
}

static __inline__ void call_6968(EgoChr *chr, EgoFloat4 *pos)
{
    struct { EgoChr *chr; EgoFloat4 *pos; } m;
    m.chr = chr;
    m.pos = pos;
    EgoChr_face_pos_thunk(&m);
}

static __inline__ void call_69d8(EgoChr *chr, EgoInt4 *out)
{
    struct { EgoChr *chr; EgoInt4 *out; } m;
    m.chr = chr;
    m.out = out;
    func_01B069D8(&m);
}

static __inline__ void call_6a10(EgoChr *chr, EgoInt4 *out, EgoFloat4 *pos)
{
    struct { EgoChr *chr; EgoInt4 *out; EgoFloat4 *pos; } m;
    m.chr = chr;
    m.out = out;
    m.pos = pos;
    EgoChr_get_yaw16_to_pos_thunk(&m);
}

static __inline__ void call_chr_draw_mark_done(void *p)
{
    void *m = p;
    EgoChrDraw_mark_done(&m);
}

static __inline__ void call_6bf0(EgoChr *p)
{
    EgoChr *m = p;
    func_01B06BF0(&m);
}

static __inline__ void call_6ae8(EgoChr *p)
{
    EgoChr *m = p;
    func_01B06AE8(&m);
}

void double_reaper_slash_task(EgoTaskCall *call)
{
    DoubleReaperScene *state = call->context;

loop_1:
    switch (state->state) {
    case 0x0:
        ego_chr_init(&g_monster1_ego_chr, &g_scene_root, 0x14, 0);
        state->counter2C = 0;
        state->state = 0x3C;
        break;

    case 0x3C:
        if (state->counter2C >= 0x1E) {
            state->state = 0x3D;
        }
        break;

    case 0x3D: {
        EgoChr *p1140 = &g_monster1_ego_chr;
        EgoVec *p1270 = &g_targets_center_pos;
        call_65e8(p1140, 0x68);
        call_6968(p1140, &p1270->v);
        state->state++;
        break;
    }

    case 0x3E: {
        struct { EgoChr *chr; int ret; } m;
        m.chr = &g_monster1_ego_chr;
        EgoChr_check_motion_thunk(&m);
        if (m.ret != 0) {
            state->state = 0xA;
            goto loop_1; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    }

    case 0xA: {
        EgoVec *p1270 = &g_targets_center_pos;
        call_68f8(&g_monster1_ego_chr, 0xB0, &p1270->v, 50.0f);
        state->state++;
        break;
    }

    case 0xB: {
        struct { EgoChr *chr; int ret; } m;
        m.chr = &g_monster1_ego_chr;
        EgoChr_check_motion_thunk(&m);
        if (m.ret != 0) {
            state->state = 0x14;
            goto loop_1; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    }

    case 0x14:
        call_65e8(&g_monster1_ego_chr, 0xB1);
        state->counter2C = 0;
        state->state++;
        break;

    case 0x15:
        if (state->counter2C >= 5) {
            EgoVec *p12A0 = g_slash_part_vecs;
            EgoNdPart *p1E00 = g_slash_parts;
            EgoStdMat *p16C0 = g_slash_part_mats;
            EgoIVec *p0FE0 = g_slash_part_rots;
            EgoChr *p1140 = &g_monster1_ego_chr;
            EgoVec *sc;
            s32 idx;

            ego_vec_init(p12A0, &g_scene_root);
            sc = p12A0 + 1;
            call_68c0(p1140, &p12A0->v);
            p12A0->v.w = 1.0f;
            p12A0->v.y -= 0.1f;

            ego_ivec_init(p0FE0, &g_scene_root);
            call_69d8(p1140, &p0FE0->v);
            p0FE0->v.y += 0x8000;

            ego_vec_init(sc, &g_scene_root);
            sc->v.x = 1.0f;
            sc->v.y = 1.0f;
            sc->v.z = 1.0f;
            sc->v.w = 2.0f;

            ego_std_mat_init(p16C0, &g_scene_root, &g_root_mat, p12A0, p0FE0, sc);
            sc = p12A0 + 5;
            p12A0 += 2;
            p0FE0++;

            p16C0->order = 1;
            ego_part_init(p1E00, &g_effect_root, p16C0, g_particle_cfg, &g_particle_heap_mgr, 3);
            p16C0++;
            p1E00++;

            for (idx = 0; idx < state->count; idx++) {
                ego_ivec_init(p0FE0, &g_scene_root);
                call_6a10(state->nodes[idx], &p0FE0->v, &g_monster1_ground_pos_vec);

                ego_vec_init(p12A0, &g_scene_root);
                call_6738(state->nodes[idx], &p12A0->v);
                p12A0->v.y += 10.0f;

                ego_vec_init(sc, &g_scene_root);
                sc->v.x = 1.0f;
                sc->v.y = 1.0f;
                sc->v.z = 1.0f;
                sc->v.w = 1.5f;

                ego_std_mat_init(p16C0, &g_scene_root, &g_root_mat, p12A0, p0FE0, sc);
                p12A0++;
                p0FE0++;
                sc++;

                p16C0->order = 1;
                ego_part_init(p1E00, &g_effect_root, p16C0, g_particle_cfg, &g_particle_heap_mgr, 2);
                p16C0++;
                p1E00++;
            }

            MsSetDamage(g_caster_id, -5, 2);
            for (idx = 0; idx < state->count; idx++) {
                EgoChr *node = state->nodes[idx];
                *(u16 *)((u8 *)node + 0x94) &= ~0x100;
                MsDamageSetMotion(node->id, 0xF, 1);
            }
            state->state++;
        }
        break;

    case 0x16: {
        struct { EgoChr *chr; int ret; } m;
        m.chr = &g_monster1_ego_chr;
        EgoChr_check_motion_thunk(&m);
        if (m.ret != 0) {
            state->state = 0x1E;
            goto loop_1; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    }

    case 0x1E: {
        EgoChr *p1140 = &g_monster1_ego_chr;
        EgoFloat4 vec;
        call_6818(p1140, &vec);
        call_68f8(p1140, 0xB2, &vec, 0.0f);
        state->state++;
        break;
    }

    case 0x1F: {
        struct { EgoChr *chr; int ret; } m;
        m.chr = &g_monster1_ego_chr;
        EgoChr_check_motion_thunk(&m);
        if (m.ret != 0) {
            call_65e8(&g_monster1_ego_chr, 0xB3);
            state->state++;
        }
        break;
    }

    case 0x20: {
        struct { EgoChr *chr; int ret; } m;
        m.chr = &g_monster1_ego_chr;
        EgoChr_check_motion_thunk(&m);
        if (m.ret != 0) {
            state->state = 0x2710;
            goto loop_1; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    }

    case 0x2710:
        call_chr_draw_mark_done(g_chr_draw);
        call_6bf0(&g_monster1_ego_chr);
        call_6ae8(&g_monster1_ego_chr);
        ego_task_unlink(call->task);
        break;
    }

    state->counter2C++;
}
