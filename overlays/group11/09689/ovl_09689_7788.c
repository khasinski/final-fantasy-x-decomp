/* PAL 0x01B07788: particle effect update state machine (1,240 B). */
#include "common.h"

#include "sprite_batch.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    SpriteBatch batch;
    int alpha;
    int fading;
    void *attachment;
} Ovl9689State;

typedef struct {
    void *owner;
    Ovl9689State *st;
} Ovl9689Ctx;

extern void *D_01B00048;
extern float D_01B00920[];
extern float D_01B00960[];


void ego_death_sprite_batch_task(Ovl9689Ctx *a0)
{
    float m0[4][4];
    float m1[4][4];
    float m2[4][4];
    float padC0[4];
    float vec[4];
    u8 padE0[0x10];
    SpriteDraw param;
    void *msg[4];
    void *arg130;
    void *arg134;
    Ovl9689State *st = a0->st;
    int i, idx;
    /* DEBT(REG): Keep the message address in v1 while filling its matrix slot. */
    register void **pmsg __asm__("$3") = msg;
    /* DEBT(REG): Pass the completed request in a0. */
    register void **a0m __asm__("$4");

    pmsg[1] = m1;
    a0m = pmsg;
    /* DEBT(ORDER): Keep the message base live until the attachment store. */
    __asm__("" : : "r"(pmsg));
    msg[0] = st->attachment;
    func_01B0A708(a0m);

loop:
    switch (st->batch.phase) {
    case 0:
        st->batch.timer = 20;
        st->batch.phase = 1;
        /* fallthrough */
    case 1:
        if (st->batch.timer > 0) {
            break;
        }
        st->alpha = 0xFF;
        st->batch.phase = 10;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case 10:
        if (st->alpha <= 0) {
            st->batch.phase = 10000;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        {
            /* DEBT(REG): Preserve the spawn limit in s7 across random samples. */
            register int end __asm__("$23");
            /* DEBT(REG): Carry the next spawn index in s0 across calls. */
            register int next __asm__("$16");
            i = st->batch.count;
            end = i + 1;
            next = end;
            st->batch.count = end;
            if (i < end) {
                int off4;
                float *vptr;
                u8 *fbase = (u8 *)&st->batch.frames[0].timer;
                vptr = vec;
                goto loop_body; /* DEBT(GOTO): rotated loop entry; structured for loop likely original */
            loop_top:
                next = i + 1;
            loop_body:
                {
                u8 *p;
                u8 *cursorBase;
                SpriteFrameCursor *pa;
                float r;
                idx = i % 96;
                i = next;

                off4 = idx * sizeof(SpriteFrameCursor);
                cursorBase = (u8 *)((__SIZE_TYPE__)off4 + (__SIZE_TYPE__)st);
                pa = (SpriteFrameCursor *)(cursorBase + SPRITE_BATCH_OFFSET(frames));
                pa->timer = 0;
                /* DEBT(ORDER): Clear the timer before the frame index. */
                __asm__("" : "+r"(pa));
                pa->frame = 0;
                p = (u8 *)st + idx * 16;
                r = frnd() - 0.99f;
                *(s16 *)(fbase + off4) = MsRnd();
                vec[0] = (0.5f - (frnd() - 0.99f)) * 8.0f * 1000.0f;
                vec[1] = (0.5f - (frnd() - 0.99f)) * 8.0f * 1000.0f;
                vec[2] = 0.0f;
                vec[3] = 1.0f;
                sceVu0ApplyMatrix(st->batch.pos[idx], m1, vptr);
                SPRITE_VELOCITY(p)[0] = 0.5f - (frnd() - 0.99f);
                SPRITE_VELOCITY(p)[1] = 0.5f - (frnd() - 0.99f);
                SPRITE_VELOCITY(p)[2] = 0.5f - (frnd() - 0.99f);
                st->batch.angle[idx] = *(s16 *)(fbase + off4);
                SPRITE_VELOCITY(p)[3] = (r * 0.75f + 0.15f) * 1.6f * 0.5f;
                if (i < end) goto loop_top; /* DEBT(GOTO): rotated loop back-edge; structured for loop likely original */
                }
            }
        }
        /* fallthrough */

    case 11:
        {
            param.field18 = 0;
            param.flags = 0x80;
            param.matrix = m1;
            m0[0][1] = 0.0f;
            m0[0][2] = 0.0f;
            m0[0][3] = 0.0f;
            m0[1][0] = 0.0f;
            m0[1][2] = 0.0f;
            m0[1][3] = 0.0f;
            m0[2][0] = 0.0f;
            m0[2][1] = 0.0f;
            m0[2][3] = 0.0f;
            param.secondMatrix = m2;
            param.packedParams = 0;
            param.packet = D_01B00048;
            param.color = 0x00808080;
            ((u8 *)&param.color)[3] = (u8)st->alpha;

            {
                int lim = 95;
                int cnt;
                idx = 96;
                cnt = st->batch.count;
                if (cnt <= lim) {
                    idx = cnt;
                }
            }
            for (i = 0; i < idx; i++) {
                int off = i * 16;
                int off2;
                float sc;
                sceVu0ApplyMatrix(m0[3], D_01B00920, st->batch.pos[i]);
                off2 = off;
                sc = SPRITE_VELOCITY((u8 *)st + off2)[3];
                m0[2][2] = sc;
                m0[1][1] = sc;
                m0[0][0] = sc;
                sceVu0MulMatrix(m1, D_01B00960, m0);
                sceVu0CopyMatrix(m2, m0);
                m2[3][2] -= 20.0f;
                sceVu0MulMatrix(m2, D_01B00960, m2);

                draw_batch_frame(&st->batch, i * sizeof(SpriteFrameCursor), &param);
                {
                    u8 *p = (u8 *)st + off2;
                    float vy = SPRITE_VELOCITY(p)[1];
                    float px = SPRITE_POSITION(p)[0];
                    float py = SPRITE_POSITION(p)[1];
                    float vx = SPRITE_VELOCITY(p)[0];
                    SPRITE_VELOCITY(p)[1] = vy - 0.05f;
                    SPRITE_POSITION(p)[1] = py + vy;
                    SPRITE_POSITION(p)[0] = px + vx;
                }
            }
            D_01B00048 = param.packet;
            if (st->fading != 0) {
                st->alpha -= 4;
            }
        }
        break;

    case 10000:
        arg130 = a0->owner;
        EgoListItm_unlink(&arg130);
        arg134 = a0->owner;
        func_01B11980(&arg134);
        st->batch.phase = 20000;
        break;
    }

    st->batch.timer--;
}
