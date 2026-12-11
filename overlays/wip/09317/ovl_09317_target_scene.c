/* Target scene callback registered by func_01B04440. Unmatched. */
#include "common.h"
#include "../../vector_ops.h"
typedef struct {
    u8 bytes[0x54];
    s32 id;
    u8 rest[0x48];
} Actor;
typedef struct {
    u8 hdr[32];
    Actor actors[8];
    s32 count;
} Collection;
typedef struct {
    u8 pad[24];
    u32 state;
    u8 rest[16];
    u32 frame;
    int count;
    u8 align[12];
    u8 children[3][0xa0];
    Actor *selected[16];
    u8 follow[1];
} Scene;
typedef struct {
    void *node;
    Scene *scene;
} Task;
typedef struct {
    u8 hdr[32];
    float v[4];
} Transform;
typedef struct {
    u8 hdr[0x14c];
    u8 active;
} Emitter;
extern Collection D_01B009F0;
extern Transform D_01B01210, D_01B01240, D_01B01270, D_01B011E0;
extern Emitter D_01B01420, D_01B01570;
extern int D_01B005D0, D_01B005D4;
extern float D_01B005D8, D_01B00710[4];
extern u8 D_01B005E0[];
extern void *D_01B0EE9C, *D_01B005C8;
extern u8 D_01B009A8[], D_01B009C8[], D_01B010A0[], D_01B00F78[], D_01B00F20[], D_01B00F48[], D_01B00FB0[],
    D_01B00FD0[], D_01B02238[], D_01B01D00[], D_01B01C00[], D_01B02200[], D_01B00780[], D_01B0EE70[];
extern u8 *MsGetTargetList(int, int *);
extern int MsEffectGetTargetFlag(int);
extern void MsGetChrBtlPos(int, float *), func_002DD0B0(float *, float *);
extern void func_01B02F70(void *, void *, void *), func_01B039E0(void *, void *, int),
    func_01B03268(void *, void *, int);
/* Messages for the effect command handlers; each call site builds one of the size the handler reads. */
#define MSG(n)                                                                                     \
    union {                                                                                        \
        void *p[n];                                                                                \
        int i[n];                                                                                  \
        float f[n];                                                                                \
        u8 b[4 * (n)];                                                                             \
        u16 h[2 * (n)];                                                                            \
    }
extern void func_01B04B18(void *), func_01B06268(void *), func_01B06A48(void *), func_01B05430(void *),
    func_01B047C0(void *), func_01B04E48(void *), func_01B097E8(void *), func_01B09CB8(void *),
    func_01B069D8(void *), func_01B065E8(void *), func_01B06968(void *), func_01B06508(void *),
    func_01B068F8(void *), func_01B068C0(void *), func_01B0A970(void *), func_01B0CAD0(void *),
    func_01B0C260(void *), func_01B0C228(void *), func_01B04DC8(void *), func_01B06658(void *),
    func_01B06310(void *), func_01B053D0(void *), func_01B06818(void *), func_01B06BF0(void *),
    func_01B06AE8(void *), func_01B0DB28(void *);
void func_01B03A58(Task *task)
{
    Collection *c = &D_01B009F0;
    Scene *w = task->scene;
    int i;
again:
    switch (w->state) {
    case 0: {
        MSG(4) m;
        float pos[4] __attribute__((aligned(16))), sum[4] __attribute__((aligned(16))),
            origin[4] __attribute__((aligned(16))), unused[4] __attribute__((aligned(16)));
        int count;
        int j, valid;
        u8 *list;
        m.p[0] = c;
        m.p[1] = D_01B009A8;
        m.i[2] = D_01B005D0;
        m.i[3] = 16;
        func_01B04B18(&m);
        list = MsGetTargetList(D_01B005D0, &count);
        w->count = 0;
        for (i = 0; i < c->count; i++) {
            m.p[0] = &c->actors[i];
            m.b[4] = 255;
            func_01B06268(&m);
            /* The scan compares every slot against the cursor's byte, and the cursor moves once per actor. */
            for (j = 0; j < count; j++) {
                if (c->actors[i].id == *list) {
                    w->selected[w->count++] = &c->actors[i];
                    break;
                }
            }
            list++;
        }
        m.p[0] = D_01B010A0;
        m.p[1] = D_01B009A8;
        m.i[2] = 21;
        m.b[12] = 0;
        func_01B06A48(&m);
        m.p[0] = D_01B00F78;
        m.p[1] = D_01B009A8;
        func_01B05430(&m);
        m.p[0] = D_01B00F20;
        m.p[1] = D_01B009C8;
        m.p[2] = c;
        m.i[3] = 255;
        func_01B047C0(&m);
        m.p[0] = D_01B00F48;
        m.p[1] = D_01B009C8;
        func_01B04E48(&m);
        m.p[0] = &D_01B01270;
        m.p[1] = D_01B009A8;
        func_01B097E8(&m);
        func_002DD0B0(origin, D_01B00710);
        sum[0] = sum[1] = sum[2] = 0.0f;
        sum[3] = 1.0f;
        valid = 0;
        for (i = 0; i < D_01B005D4; i++)
            if (MsEffectGetTargetFlag(D_01B005E0[i])) {
                MsGetChrBtlPos(D_01B005E0[i], pos);
                OVL_VEC3_OP("vsub", pos, pos, origin);
                OVL_VEC3_OP("vadd", sum, sum, pos);
                valid++;
            }
        {
            float f = 1.f / valid;
            union {
                float f;
                u32 bits;
            } u;
            u.f = f;
            VU0_LQC2(31, 0, sum);
            VU0_LQC2(29, 0, pos);
            VU0_QMTC2(30, u.bits);
            VU0_OP("vmulx.xyz $vf29, $vf31, $vf30x");
            VU0_SQC2(29, 0, pos);
        }
        OVL_VEC3_OP("vadd", D_01B01270.v, origin, pos);
        D_01B01270.v[3] = 1.f;
        D_01B01270.v[1] = D_01B005D8;
        m.p[0] = D_01B00FB0;
        m.p[1] = D_01B009A8;
        func_01B09CB8(&m);
        m.p[0] = D_01B010A0;
        m.p[1] = D_01B00FD0;
        func_01B069D8(&m);
        func_01B02F70(w->follow, &D_01B01270, D_01B00FB0);
        w->state = 10;
        break;
    }
    case 10: {
        MSG(2) m;
        m.p[0] = D_01B010A0;
        m.i[1] = 184;
        func_01B065E8(&m);
        m.p[0] = D_01B010A0;
        m.p[1] = D_01B01270.v;
        func_01B06968(&m);
        func_01B039E0(D_01B02238, w->selected, w->count);
        w->state++;
        break;
    }
    case 11: {
        MSG(2) poll;
        MSG(6) m;
        poll.p[0] = D_01B010A0;
        func_01B06508(&poll);
        if (!poll.i[1])
            break;
        m.p[0] = D_01B010A0;
        m.i[1] = 185;
        m.p[2] = D_01B01270.v;
        m.f[3] = 20.f;
        func_01B068F8(&m);
        m.p[0] = &D_01B01240;
        m.p[1] = D_01B009A8;
        func_01B097E8(&m);
        m.p[0] = D_01B010A0;
        m.p[1] = D_01B01240.v;
        func_01B068C0(&m);
        D_01B01240.v[1] -= .1f;
        D_01B01240.v[3] = 1.f;
        m.p[0] = &D_01B01210;
        m.p[1] = D_01B009A8;
        func_01B097E8(&m);
        for (i = 0; i < 4; i++)
            D_01B01210.v[i] = 1.f;
        m.p[0] = &D_01B01570;
        m.p[1] = D_01B009A8;
        m.p[2] = D_01B00780;
        m.p[3] = &D_01B01240;
        m.p[4] = D_01B00FB0;
        m.p[5] = &D_01B01210;
        func_01B0A970(&m);
        D_01B01570.active = 1;
        m.p[0] = D_01B01D00;
        m.p[1] = D_01B009C8;
        m.p[2] = &D_01B01570;
        m.p[3] = D_01B0EE9C;
        m.p[4] = D_01B0EE70;
        m.i[5] = 0;
        func_01B0CAD0(&m);
        m.p[0] = D_01B02200;
        m.p[1] = D_01B009A8;
        m.p[2] = D_01B00780;
        m.p[3] = &D_01B01270;
        m.p[4] = D_01B005C8;
        m.i[5] = 0;
        func_01B0C260(&m);
        m.p[0] = D_01B02200;
        m.p[1] = 0;
        func_01B0C228(&m);
        w->state++;
        break;
    }
    case 12: {
        MSG(2) poll;
        poll.p[0] = D_01B010A0;
        func_01B06508(&poll);
        if (poll.i[1]) {
            w->state = 20;
            goto again;
        }
        break;
    }
    case 20: {
        MSG(5) m;
        m.p[0] = D_01B010A0;
        m.i[1] = 186;
        func_01B065E8(&m);
        m.p[0] = D_01B00F48;
        m.b[4] = 64;
        m.f[2] = 1.f;
        m.h[6] = 10;
        m.h[7] = 60;
        m.h[8] = 10;
        m.b[18] = 1;
        func_01B04DC8(&m);
        w->frame = 0;
        w->state++;
        break;
    }
    case 21: {
        MSG(7) m;
        if ((s32)w->frame < 5)
            break;
        m.p[0] = &D_01B011E0;
        m.p[1] = D_01B009A8;
        func_01B097E8(&m);
        D_01B011E0.v[0] = D_01B011E0.v[1] = D_01B011E0.v[2] = 1.f;
        D_01B011E0.v[3] = .08f;
        m.p[0] = &D_01B01420;
        m.p[1] = D_01B009A8;
        m.p[2] = D_01B00780;
        m.p[3] = &D_01B01270;
        m.p[4] = D_01B00FB0;
        m.p[5] = &D_01B011E0;
        func_01B0A970(&m);
        D_01B01420.active = 1;
        m.p[0] = D_01B01C00;
        m.p[1] = D_01B009C8;
        m.p[2] = &D_01B01420;
        m.p[3] = D_01B0EE9C;
        m.p[4] = D_01B0EE70;
        m.i[5] = 1;
        func_01B0CAD0(&m);
        for (i = 0; i < w->count; i++) {
            m.p[0] = w->selected[i];
            m.i[1] = 72;
            m.i[2] = 73;
            func_01B06658(&m);
            m.p[0] = w->selected[i];
            m.f[1] = 20.f;
            m.f[2] = .065f;
            m.f[3] = .25f;
            m.b[16] = 1;
            m.f[5] = .4f;
            func_01B06310(&m);
            func_01B03268(w->children[i], w->selected[i], w->count);
        }
        m.p[0] = D_01B00F78;
        m.i[1] = 0;
        m.f[2] = 1.f;
        m.f[3] = .3f;
        m.f[4] = 10.f;
        m.f[5] = 20.f;
        m.i[6] = 1;
        func_01B053D0(&m);
        w->state++;
        break;
    }
    case 22:
        w->state = 30;
        goto again;
    case 30: {
        float pos[4] __attribute__((aligned(16)));
        MSG(4) m;
        m.p[0] = D_01B010A0;
        m.p[1] = pos;
        func_01B06818(&m);
        m.p[0] = D_01B010A0;
        m.i[1] = 187;
        m.p[2] = pos;
        m.f[3] = 0;
        func_01B068F8(&m);
        w->state++;
        break;
    }
    case 31: {
        MSG(2) poll, m;
        poll.p[0] = D_01B010A0;
        func_01B06508(&poll);
        if (!poll.i[1])
            break;
        m.p[0] = D_01B010A0;
        m.i[1] = 188;
        func_01B065E8(&m);
        w->state++;
        break;
    }
    case 32: {
        MSG(2) poll;
        poll.p[0] = D_01B010A0;
        func_01B06508(&poll);
        if (!poll.i[1])
            break;
        w->state = 10000;
        goto again;
    }
    case 10000: {
        MSG(1) a, b, n;
        a.p[0] = D_01B010A0;
        func_01B06BF0(&a);
        b.p[0] = D_01B010A0;
        func_01B06AE8(&b);
        n.p[0] = task->node;
        func_01B0DB28(&n);
        break;
    }
    }
    w->frame++;
}
