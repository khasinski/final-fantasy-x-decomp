/* Attached particle update at 0x01B04380. Emission samples joint 50, rotates a
 * ten-unit offset, and draws particles until both animation batches finish.
 */
#include "sprite_ring.h"
#include "effect_character.h"
#include "vu0.h"

typedef struct {
    SpriteRing ring;
    u8 pad38[8];
    float v40[4];
    P5Chr *attached;
    SpriteAnimation *anims[2];
    s32 live;
    u32 cooldown, finished;
} State;

extern void *D_01B00048;
extern float D_01B00810[16];
extern float D_01B00850[16];
extern float eff_sin_t[4096];

extern u32 func_001ACEA0(void);
extern float func_001ACED8(void);
extern void func_01B041C8(SpriteSpawnBatch *arg);
extern void func_01B04B40(P6Node **arg);
extern void func_002DCE08(void *dst, void *m, void *v);

/* 05AB8 forwards this record to 07D88, which requests the joint origin from character->chr. */
typedef struct {
    P5Chr *character;
    int joint;
    P5Vec *out;
} JointPosition;
extern void func_002DD128(float matrix[][4]);
extern void func_002DD020(void *, void *, void *);
extern void func_01B05AB8(JointPosition *);
extern void func_01B04BA8(float dst[][4], float left[][4], float right[][4]);

static inline void joint_position(P5Chr *character, int joint, P5Vec *out)
{
    JointPosition query;
    query.character = character;
    query.joint = joint;
    query.out = out;
    func_01B05AB8(&query);
}

static inline void rotate_scale(float m[4][4], u32 rot)
{
    float sc[4];
    sc[0] = eff_sin_t[(rot >> 4) & 0xFFF];
    sc[1] = eff_sin_t[((rot + 0x4000) >> 4) & 0xFFF];
    VU0_LQC2(31, 0, sc);
    VU0_LQC2(30, 0, m);
    VU0_LQC2(29, 0x10, m);
    VU0_OP("vmove.xyzw $vf28, $vf30");
    VU0_OP("vmulay.xyzw ACC, $vf30, $vf31y");
    VU0_OP("vmaddx.xyzw $vf30, $vf29, $vf31x");
    VU0_SQC2(30, 0, m);
    VU0_OP("vmulay.xyzw ACC, $vf29, $vf31y");
    VU0_OP("vmsubx.xyzw $vf29, $vf28, $vf31x");
    VU0_SQC2(29, 0x10, m);
}

static inline void place(float *pos, float m[4][4], float *offset, P5Vec *origin)
{
    func_002DCE08(pos, m, offset);
    func_002DD020(pos, origin, pos);
    pos[3] = 1.0f;
}

static inline void rotation_zyx(float m[4][4], u32 *angles)
{
    float a[4][4], b[4][4];
    float sn, cs;

    sn = eff_sin_t[(int)angles[2] >> 4];
    cs = eff_sin_t[(int)(angles[2] + 16384) >> 4];
    a[0][0] = cs;
    a[0][1] = sn;
    a[0][2] = 0;
    a[0][3] = 0;
    a[1][0] = -sn;
    a[1][1] = cs;
    a[1][2] = 0;
    a[1][3] = 0;
    a[2][0] = 0;
    a[2][1] = 0;
    a[2][2] = 1;
    a[2][3] = 0;
    a[3][0] = 0;
    a[3][1] = 0;
    a[3][2] = 0;
    a[3][3] = 1;
    sn = eff_sin_t[(angles[1] >> 4) & 4095];
    cs = eff_sin_t[((angles[1] + 16384) >> 4) & 4095];
    b[0][0] = cs;
    b[0][1] = 0;
    b[0][2] = -sn;
    b[0][3] = 0;
    b[1][0] = 0;
    b[1][1] = 1;
    b[1][2] = 0;
    b[1][3] = 0;
    b[2][0] = sn;
    b[2][1] = 0;
    b[2][2] = cs;
    b[2][3] = 0;
    b[3][0] = 0;
    b[3][1] = 0;
    b[3][2] = 0;
    b[3][3] = 1;
    func_01B04BA8(b, b, a);
    sn = eff_sin_t[(angles[0] >> 4) & 4095];
    cs = eff_sin_t[((angles[0] + 16384) >> 4) & 4095];
    a[0][0] = 1;
    a[0][1] = 0;
    a[0][2] = 0;
    a[0][3] = 0;
    a[1][0] = 0;
    a[1][1] = cs;
    a[1][2] = sn;
    a[1][3] = 0;
    a[2][0] = 0;
    a[2][1] = -sn;
    a[2][2] = cs;
    a[2][3] = 0;
    func_01B04BA8(m, a, b);
}

static inline int to_screen(float out[4][4], float m[4][4])
{
    func_002DCE38(out, D_01B00850, m);
    return 0;
}

static inline void sprite_matrix(float out[4][4], float m[4][4], SpriteParticle *p)
{
    float scale;
    func_002DCE08(m[3], D_01B00810, p->pos);
    scale = p->baseScale * p->growth;
    m[2][2] = scale;
    m[1][1] = scale;
    m[0][0] = scale;
    rotate_scale(m, p->rot);
    func_002DCE38(out, D_01B00850, m);
}

void func_01B04380(P6Iter *arg)
{
    float mat[4][4];
    float mtx[4][4];
    SpriteSpawnBatch spawn;
    SpriteDraw spr;
    P6Iter child;
    P5Vec origin;
    float offset[4];
    u32 angles[4];
    union {
        JointPosition query;
        float sc[4];
    } work;
    P6Node *kill_arg;
    u16 *counts;
    SpriteParticle **parts;
    P6Node *node;
    State *st;
    s32 k;
    s32 i;

    node = arg->cur;
    if (node->mark == arg->mark) {
        arg->done = 0;
    } else {
        P6Node *cur = node->last;
        if (cur != node) {
            do {
                arg->cur = cur;
                cur = cur->prev;
                arg->cur->vt->fn[7](arg);
            } while (cur != node);
        }
        arg->cur = node;
        node->mark = arg->mark;
        arg->done = 1;
    }

    if (!(arg->done & 1)) {
        return;
    }

    st = (State *)arg->cur;
    {
        P5Chr *attached = st->attached;
        child.mark = arg->mark;
        child.cur = (P6Node *)attached;
        ((P6NodeVt *)attached->p00)->fn[7](&child);
    }

    if (!st->finished) {
        /* DEBT(REG): retail keeps the random word in v1 and shifts it into v0. */
        register s32 random __asm__("$3");
        float center, amplitude;
        /* DEBT(REG): retail ranks the size factor above the centre and keeps it in f23. */
        register float sizeFactor __asm__("$f23");

        if (--st->cooldown != (u32)-1)
            goto draw;
        random = func_001ACEA0();
        spawn.n = ((random >> 2) & 3) + 2;
        st->cooldown = (random & 3) + 1;
        spawn.ring = &st->ring;
        func_01B041C8(&spawn);
        center = 0.99f;
        amplitude = 0.05f;
        {
            JointPosition *q = &work.query;
            q->character = st->attached;
            q->joint = 50;
            q->out = &origin;
            func_01B05AB8(q);
        }
        sizeFactor = 0.6f;
        func_002DD128(mat);
        offset[2] = 0;
        offset[1] = 0;
        offset[3] = 1;
        angles[0] = 0;
        counts = spawn.out_n;
        for (k = 0; k < 2; k++) {
            SpriteParticle *p = spawn.out_p[k];

            for (i = 0; i < (s32)counts[k]; i++, p++) {
                float r, size;
                /* DEBT(REG): retail keeps the random word in v1 and tests it from v0. */
                register u32 rnd __asm__("$3");

                p->anim.frame = 0;
                p->anim.timer = 0;
                r = func_001ACED8() - center;
                rnd = func_001ACEA0();
                p->anim.timer = rnd;
                p->animationIndex = ((rnd & 3) == 0);
                if (p->animationIndex) {
                    size = r * 0.1f + amplitude;
                    p->c.color = 0x80808080;
                    p->rot = 0;
                } else {
                    size = r * 0.75f + 0.15f;
                    p->c.color = 0x80808080;
                    p->rot = p->anim.timer;
                }
                p->baseScale = (size * amplitude + amplitude) * sizeFactor;
                /* DEBT(ORDER): retail stores the base scale before the growth and active flags. */
                __asm__("" : : "m"(p->baseScale));
                p->growth = 0.0f;
                p->active = 1;
                p->vy = (func_001ACED8() - center) * 0.5f;
                angles[1] = func_001ACEA0();
                angles[2] = func_001ACEA0() & 0x7fff;

                rotation_zyx(mat, angles);
                offset[0] = 10.0f;
                place(p->pos, mat, offset, &origin);
            }
        }
    } else if (st->live == 0) {
        kill_arg = &st->ring.node;
        func_01B04B40(&kill_arg);
        return;
    }

draw:
    spr.h02 = 0x80;
    spr.b18 = 0;
    mat[0][1] = 0.0f;
    mat[0][2] = 0.0f;
    mat[0][3] = 0.0f;
    mat[1][0] = 0.0f;
    mat[1][2] = 0.0f;
    mat[1][3] = 0.0f;
    mat[2][0] = 0.0f;
    mat[2][1] = 0.0f;
    mat[2][3] = 0.0f;
    spr.p1C = mtx;
    spr.p10 = mtx;
    spr.u08 = 0;
    spr.packet = D_01B00048;
    st->live = 0;

    for (k = 0; k < 2; k++) {
        SpriteParticle *p = st->ring.p[k];
        for (i = 0; i < (s32)st->ring.n[k]; i++, p++) {
            if (p->active) {
                float scale;
                u32 rot;

                func_002DCE08(mat[3], D_01B00810, p->pos);
                rot = p->rot;
                scale = p->baseScale * p->growth;
                mat[2][2] = scale;
                mat[1][1] = scale;
                mat[0][0] = scale;
                work.sc[0] = eff_sin_t[(rot >> 4) & 0xFFF];
                work.sc[1] = eff_sin_t[((rot + 0x4000) >> 4) & 0xFFF];
                VU0_LQC2(31, 0, work.sc);
                VU0_LQC2(30, 0, mat);
                VU0_LQC2(29, 0x10, mat);
                VU0_OP("vmove.xyzw $vf28, $vf30");
                VU0_OP("vmulay.xyzw ACC, $vf30, $vf31y");
                VU0_OP("vmaddx.xyzw $vf30, $vf29, $vf31x");
                VU0_SQC2(30, 0, mat);
                VU0_OP("vmulay.xyzw ACC, $vf29, $vf31y");
                VU0_OP("vmsubx.xyzw $vf29, $vf28, $vf31x");
                VU0_SQC2(29, 0x10, mat);
                to_screen(mtx, mat);
                if (p->growth < 0.7f) {
                    p->growth += 0.07f;
                    if (p->growth > 1.0f) {
                        p->growth = 0.7f;
                    }
                }
                spr.color = p->c.color;
                p->active = step_sprite_animation(&p->anim, st->anims[p->animationIndex], &spr);
                p->pos[1] += p->vy;
                p->vy += 0.03f;
                st->live++;
            }
        }
    }

    D_01B00048 = spr.packet;
}
