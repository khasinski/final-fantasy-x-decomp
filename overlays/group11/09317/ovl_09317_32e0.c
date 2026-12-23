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

extern int D_01B005D0;
extern EgoStdMat D_01B00780;
extern EgoNode D_01B009A8;
extern EgoNode D_01B009C8;
extern u8 D_01B00F20[];
extern EgoIVec D_01B00FE0[8];
extern EgoChr D_01B01140;
extern EgoVec D_01B01270;
extern EgoVec D_01B012A0[8];
extern EgoFloat4 D_01B012C0;
extern EgoStdMat D_01B016C0[8];
extern EgoNdPart D_01B01E00[8];
extern struct HeapMgr D_01B0EE70;
extern EgoPartRes *D_01B0EE9C;

extern void EgoChrDraw_mark_done(void *);
extern void func_01B06508(void *);
extern void func_01B065E8(void *);
extern void func_01B06738(void *);
extern void func_01B06818(void *);
extern void func_01B068C0(void *);
extern void func_01B068F8(void *);
extern void func_01B06968(void *);
extern void func_01B069D8(void *);
extern void func_01B06A10(void *);
extern void func_01B06AE8(void *);
extern void func_01B06BF0(void *);

static __inline__ void call_65e8(EgoChr *chr, s32 motion)
{
    struct { EgoChr *chr; s32 motion; } m;
    m.chr = chr;
    m.motion = motion;
    func_01B065E8(&m);
}

static __inline__ void call_6738(EgoChr *chr, EgoFloat4 *out)
{
    struct { EgoChr *chr; EgoFloat4 *out; } m;
    m.chr = chr;
    m.out = out;
    func_01B06738(&m);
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
    func_01B068F8(&m);
}

static __inline__ void call_6968(EgoChr *chr, EgoFloat4 *pos)
{
    struct { EgoChr *chr; EgoFloat4 *pos; } m;
    m.chr = chr;
    m.pos = pos;
    func_01B06968(&m);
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
    func_01B06A10(&m);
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
        ego_chr_init(&D_01B01140, &D_01B009A8, 0x14, 0);
        state->counter2C = 0;
        state->state = 0x3C;
        break;

    case 0x3C:
        if (state->counter2C >= 0x1E) {
            state->state = 0x3D;
        }
        break;

    case 0x3D: {
        EgoChr *p1140 = &D_01B01140;
        EgoVec *p1270 = &D_01B01270;
        call_65e8(p1140, 0x68);
        call_6968(p1140, &p1270->v);
        state->state++;
        break;
    }

    case 0x3E: {
        struct { EgoChr *chr; int ret; } m;
        m.chr = &D_01B01140;
        func_01B06508(&m);
        if (m.ret != 0) {
            state->state = 0xA;
            goto loop_1; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    }

    case 0xA: {
        EgoVec *p1270 = &D_01B01270;
        call_68f8(&D_01B01140, 0xB0, &p1270->v, 50.0f);
        state->state++;
        break;
    }

    case 0xB: {
        struct { EgoChr *chr; int ret; } m;
        m.chr = &D_01B01140;
        func_01B06508(&m);
        if (m.ret != 0) {
            state->state = 0x14;
            goto loop_1; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    }

    case 0x14:
        call_65e8(&D_01B01140, 0xB1);
        state->counter2C = 0;
        state->state++;
        break;

    case 0x15:
        if (state->counter2C >= 5) {
            EgoVec *p12A0 = D_01B012A0;
            EgoNdPart *p1E00 = D_01B01E00;
            EgoStdMat *p16C0 = D_01B016C0;
            EgoIVec *p0FE0 = D_01B00FE0;
            EgoChr *p1140 = &D_01B01140;
            EgoVec *sc;
            s32 idx;

            ego_vec_init(p12A0, &D_01B009A8);
            sc = p12A0 + 1;
            call_68c0(p1140, &p12A0->v);
            p12A0->v.w = 1.0f;
            p12A0->v.y -= 0.1f;

            ego_ivec_init(p0FE0, &D_01B009A8);
            call_69d8(p1140, &p0FE0->v);
            p0FE0->v.y += 0x8000;

            ego_vec_init(sc, &D_01B009A8);
            sc->v.x = 1.0f;
            sc->v.y = 1.0f;
            sc->v.z = 1.0f;
            sc->v.w = 2.0f;

            ego_std_mat_init(p16C0, &D_01B009A8, &D_01B00780, p12A0, p0FE0, sc);
            sc = p12A0 + 5;
            p12A0 += 2;
            p0FE0++;

            p16C0->order = 1;
            ego_part_init(p1E00, &D_01B009C8, p16C0, D_01B0EE9C, &D_01B0EE70, 3);
            p16C0++;
            p1E00++;

            for (idx = 0; idx < state->count; idx++) {
                ego_ivec_init(p0FE0, &D_01B009A8);
                call_6a10(state->nodes[idx], &p0FE0->v, &D_01B012C0);

                ego_vec_init(p12A0, &D_01B009A8);
                call_6738(state->nodes[idx], &p12A0->v);
                p12A0->v.y += 10.0f;

                ego_vec_init(sc, &D_01B009A8);
                sc->v.x = 1.0f;
                sc->v.y = 1.0f;
                sc->v.z = 1.0f;
                sc->v.w = 1.5f;

                ego_std_mat_init(p16C0, &D_01B009A8, &D_01B00780, p12A0, p0FE0, sc);
                p12A0++;
                p0FE0++;
                sc++;

                p16C0->order = 1;
                ego_part_init(p1E00, &D_01B009C8, p16C0, D_01B0EE9C, &D_01B0EE70, 2);
                p16C0++;
                p1E00++;
            }

            MsSetDamage(D_01B005D0, -5, 2);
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
        m.chr = &D_01B01140;
        func_01B06508(&m);
        if (m.ret != 0) {
            state->state = 0x1E;
            goto loop_1; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    }

    case 0x1E: {
        EgoChr *p1140 = &D_01B01140;
        EgoFloat4 vec;
        call_6818(p1140, &vec);
        call_68f8(p1140, 0xB2, &vec, 0.0f);
        state->state++;
        break;
    }

    case 0x1F: {
        struct { EgoChr *chr; int ret; } m;
        m.chr = &D_01B01140;
        func_01B06508(&m);
        if (m.ret != 0) {
            call_65e8(&D_01B01140, 0xB3);
            state->state++;
        }
        break;
    }

    case 0x20: {
        struct { EgoChr *chr; int ret; } m;
        m.chr = &D_01B01140;
        func_01B06508(&m);
        if (m.ret != 0) {
            state->state = 0x2710;
            goto loop_1; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    }

    case 0x2710:
        call_chr_draw_mark_done(D_01B00F20);
        call_6bf0(&D_01B01140);
        call_6ae8(&D_01B01140);
        ego_task_unlink(call->task);
        break;
    }

    state->counter2C++;
}
