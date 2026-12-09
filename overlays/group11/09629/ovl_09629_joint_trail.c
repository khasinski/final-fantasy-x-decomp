/* Joint 250 spawns a trail along its motion. Each particle has a sprite
 * animation, a fixed rotation and a velocity with vertical acceleration. */
#include "common.h"
#include "vu0.h"

typedef struct {
    u16 frame;
    u16 timer;
} AnimSt;

typedef struct {
    s16 off;
    s16 dur;
    u16 pad04;
    u16 pad06;
} AnimFrame;

typedef struct {
    u8 pad00[0x06];
    s16 count;
    u8 pad08[0x08];
    AnimFrame frames[1];
} Anim;

typedef struct {
    u16 h00;
    u16 h02;
    u32 color;
    unsigned long u08;
    void *p10;
    u32 u14;
    u8 b18;
    u8 pad19[0x03];
    void *p1C;
    u8 pad20[0x10];
} Spr;


typedef struct {
    float previous[4];
    float pos[96][4];
    float velocity[96][4];
    u16 angle[96];
    AnimSt frames[96];
    Anim *animation;
    u8 padE54[0x18];
    u32 phase;
    s32 timer, count;
    void *attached;
} Trail;

typedef struct {
    void *owner;
    Trail *trail;
} Update;

typedef struct {
    void *attached;
    int joint;
    void *matrix;
} Query;

extern float D_01B00960[16], D_01B009A0[16], eff_sin_t[4096];
extern u32 D_01B00048;
extern void func_01B05E20(Query *);
extern void func_01B0D0F8(void **), func_01B0D0D0(void **);
extern u32 func_001ACEA0(void);
extern float func_001ACED8(void);
extern void func_002DD038(void *, void *, void *);
extern void func_002DD020(void *, void *, void *);
extern void func_002DD068(void *, void *, float);
extern void func_002DCE08(void *, void *, void *);
extern void func_002DCE38(void *, void *, void *);
extern void func_002DD0B0(void *, void *);
extern u32 func_002CD590(void *, Spr *);

static __inline__ void clear_frame(AnimSt *frame)
{
    frame->frame = 0;
    frame->timer = 0;
}

void func_01B02A78(Update *arg)
{
    float mat[4][4], mtx[4][4], current[4], offset[4], sc[4];
    Spr spr;
    Query query;
    void *disable, *remove;
    Trail *st = arg->trail;
    /* DEBT(REG): Keep i in $20 for the assignment from st->count. */
    /* DEBT(REG): Keep remaining in $21 for the assignment from (func_001ACEA0() & 3) + 5. */
    register int i __asm__("$20"), remaining __asm__("$21");
    int end;
    /* DEBT(REG): Keep angles in $23 for the assignment from st->angle. */
    register u16 *angles __asm__("$23");
    Query *request = &query;
    request->joint = 250;
    query.attached = st->attached;
    query.matrix = mat;
    func_01B05E20(request);
    offset[0] = 0.0f;
    offset[1] = 10.0f;
    offset[2] = 0.0f;
    offset[3] = 1.0f;
    func_002DCE08(current, mat, offset);
again:
    switch (st->phase) {
    case 0:
        st->timer = 242;
        st->phase = 1;
        /* fall through */
    case 1:
        if (st->timer <= 0) {
            st->phase = 10;
            goto again;
        }
        break;
    case 10:
        remaining = (func_001ACEA0() & 3) + 5;
        i = st->count;
        end = i + remaining;
        if (end <= 96) {
            func_002DD038(mat[0], st->previous, current);
            func_002DD068(mat[0], mat[0], 1.0f / remaining);
            st->count += remaining;
            {
                /* DEBT(REG): Keep has_particles in $3 for the test (has_particles). */
                register int has_particles __asm__("$3") = i < end;
                if (has_particles) {
                    u8 *timer_base;
                    /* DEBT(ORDER): Keep st live across this point with has_particles available. */
                    __asm__ volatile("" : "+r"(st) : "r"(has_particles));
                    timer_base = (u8 *)&st->frames[0].timer;
                    angles = st->angle;
                    do {
                        /* DEBT(REG): Keep offset16 in $18 for the assignment from 16. */
                        register int offset16 __asm__("$18") = i * 16;
                        /* DEBT(REG): Keep slot in $16 for the assignment from offset[0] * jitter * ((func_001ACED8() - 0.99f) * 0.5f + 0.8f) * 0.7f * 0.25f. */
                        register Trail *slot __asm__("$16") = (Trail *)((u8 *)st + offset16);
                        float jitter;
                        /* DEBT(REG): Keep timer in $17 for the value (u16 *)((u32)timer_base + i * 4). */
                        register u16 *timer __asm__("$17") = (u16 *)((u32)timer_base + i * 4);
                        /* DEBT(ORDER): Keep slot, offset16 live across this point. */
                        __asm__("" : "+r"(slot), "+r"(offset16));
                        clear_frame(&st->frames[i]);
                        jitter = func_001ACED8() - 0.99f;
                        *timer = func_001ACEA0();
                        slot->velocity[0][0] = offset[0] * jitter * ((func_001ACED8() - 0.99f) * 0.5f + 0.8f) * 0.7f * 0.25f;
                        slot->velocity[0][1] = offset[1] * jitter * ((func_001ACED8() - 0.99f) * 0.5f + 0.8f) * 0.7f * 0.25f;
                        slot->velocity[0][2] = offset[2] * jitter * ((func_001ACED8() - 0.99f) * 0.5f + 0.8f) * 0.7f * 0.25f;
                        slot->velocity[0][3] = (jitter * 0.75f + 0.15f) * 1.6f * 0.5f;
                        func_002DD068(mat[1], mat[0], (float)remaining);
                        /* DEBT(ORDER): Keep offset16 live across this point with mat[1][0] available. */
                        __asm__("" : "+r"(offset16) : "m"(mat[1][0]));
                        offset16 += 16;
                        /* DEBT(ORDER): Require offset16 at this point to constrain instruction scheduling. */
                        __asm__("" : : "r"(offset16));
                        func_002DD020((u8 *)st + offset16, current, mat[1]);
                        {
                            /* DEBT(REG): Keep off2 in $2 for the value i * 2. */
                            register int off2 __asm__("$2") = i * 2;
                            *(u16 *)((u32)angles + (u32)off2) = *timer;
                        }
                        slot->pos[0][3] = 1.0f;
                        i++;
                        remaining--;
                    } while (i < end);
                }
            }
        }
        /* fall through */
    case 11:
        spr.b18 = 0;
        spr.h02 = 0x80;
        mat[0][1] = 0.0f;
        mat[0][2] = 0.0f;
        mat[0][3] = 0.0f;
        mat[1][0] = 0.0f;
        mat[1][2] = 0.0f;
        mat[1][3] = 0.0f;
        mat[2][0] = 0.0f;
        mat[2][1] = 0.0f;
        mat[2][3] = 0.0f;
        spr.p10 = spr.p1C = mtx;
        spr.u08 = 0;
        spr.u14 = D_01B00048;
        spr.color = 0x80808000;
        i = 0;
        if (st->count > 0) {
            angles = st->angle;
            do {
                /* DEBT(REG): Keep offset16 in $18 for the func_002DCE08 operands. */
                register int offset16 __asm__("$18") = i * 16;
                /* DEBT(REG): Keep slot in $5 for the assignment from (Trail *)((u8 *)st + offset16). */
                register Trail *slot __asm__("$5");
                /* DEBT(REG): Keep ap in $4 for the assignment from angles + i. */
                register u16 *ap __asm__("$4");
                /* DEBT(REG): Keep cont in $3 for the assignment from i < st->count. */
                register int cont __asm__("$3");
                /* DEBT(REG): Keep angle in $2 for the assignment from *ap. */
                register u32 angle __asm__("$2");
                /* DEBT(REG): Keep sine_angle in $3 for the assignment from angle. */
                register u32 sine_angle __asm__("$3");
                /* DEBT(REG): Keep sines in $6 for the assignment from eff_sin_t. */
                register volatile float *sines __asm__("$6");
                AnimSt *frame;
                Anim *anim;
                float size;
                func_002DCE08(mat[3], D_01B00960, (u8 *)st + (offset16 + 16));
                /* DEBT(ORDER): Keep angles live across this point. */
                __asm__("" : "+r"(angles));
                ap = angles + i;
                sines = eff_sin_t;
                /* DEBT(ORDER): Keep ap live across this point with sines available. */
                __asm__("" : "+r"(ap) : "r"(sines));
                angle = *ap;
                /* DEBT(ORDER): Keep offset16 live across this point with angle available. */
                __asm__("" : "+r"(offset16) : "r"(angle));
                slot = (Trail *)((u8 *)st + offset16);
                /* DEBT(ORDER): Keep slot live across this point. */
                __asm__("" : "+r"(slot));
                size = slot->velocity[0][3];
                /* DEBT(ORDER): Keep angle live across this point with size available. */
                __asm__("" : "+r"(angle) : "f"(size));
                sine_angle = angle;
                /* DEBT(ORDER): Keep sine_angle live across this point with sines available. */
                __asm__("" : "+r"(sine_angle) : "r"(sines));
                {
                    float sine = sines[sine_angle >> 4];
                    float cosine = sines[((angle + 0x4000) >> 4) & 0xFFF];
                    mat[2][2] = size;
                    mat[1][1] = size;
                    mat[0][0] = size;
                    sc[0] = sine;
                    sc[1] = cosine;
                }
                VU0_LQC2(31, 0, sc);
                VU0_LQC2(30, 0, mat);
                VU0_LQC2(29, 0x10, mat);
                VU0_OP("vmove.xyzw $vf28, $vf30");
                VU0_OP("vmulay.xyzw ACC, $vf30, $vf31y");
                VU0_OP("vmaddx.xyzw $vf30, $vf29, $vf31x");
                VU0_SQC2(30, 0, mat);
                VU0_OP("vmulay.xyzw ACC, $vf29, $vf31y");
                VU0_OP("vmsubx.xyzw $vf29, $vf28, $vf31x");
                VU0_SQC2(29, 0x10, mat);
                /* DEBT(ORDER): Keep offset16 live across this point with st available. */
                __asm__("" : "+r"(offset16) : "r"(st));
                func_002DCE38(mtx, D_01B009A0, mat);
                {
                    /* DEBT(REG): Keep off4 in $2 for the value i * 4. */
                    register int off4 __asm__("$2") = i * 4;
                    /* DEBT(REG): Keep hdr in $3 for the assignment to anim. */
                    register Anim *hdr __asm__("$3") = st->animation;
                    /* DEBT(REG): Keep ptr in $17 for the assignment to frame. */
                    register u8 *ptr __asm__("$17") = (u8 *)((u32)off4 + (u32)st);
                    s16 count;
                    /* DEBT(ORDER): Keep ptr live across this point. */
                    __asm__("" : "+r"(ptr));
                    frame = (AnimSt *)(ptr + 0xCD0);
                    /* DEBT(ORDER): Keep frame live across this point. */
                    __asm__ volatile("" : "+r"(frame));
                    anim = hdr;
                    count = anim->count;
                    /* DEBT(ORDER): Keep count live across this point. */
                    __asm__ volatile("" : "+r"(count));
                    if (frame->frame < count) {
                        AnimFrame *f = &anim->frames[frame->frame];
                        spr.u14 = func_002CD590((u8 *)anim + f->off, &spr);
                        frame->timer += 0x100;
                        if ((int)frame->timer >= f->dur) {
                            frame->timer -= f->dur;
                            frame->frame++;
                        }
                    }
                }
                {
                    /* DEBT(REG): Keep motion in $2 for the assignment from (Trail *)((u8 *)st + offset16). */
                    register Trail *motion __asm__("$2");
                    /* DEBT(REG): Keep accel in $f4 for the assignment from 0.03f. */
                    /* DEBT(REG): Keep x in $f5 for the assignment from motion->pos[0][0]. */
                    register float accel __asm__("$f4"), x __asm__("$f5");

                    motion = (Trail *)((u8 *)st + offset16);
                    accel = 0.03f;
                    /* DEBT(ORDER): Require accel at this point to constrain instruction scheduling. */
                    __asm__("" : : "f"(accel));
                    x = motion->pos[0][0];
                    /* DEBT(ORDER): Keep x live across this point. */
                    __asm__("" : "+f"(x));
                    {
                        /* DEBT(REG): Keep vy in $f6 for the assignment to ny. */
                        register float vy __asm__("$f6") = motion->velocity[0][1];
                        /* DEBT(REG): Keep ny in $f2 for the assignment from motion->pos[0][1] + vy. */
                        register float ny __asm__("$f2");
                        /* DEBT(ORDER): Keep x live across this point with vy available. */
                        __asm__("" : "+f"(x) : "f"(vy));
                        ny = motion->pos[0][1] + vy;
                        motion->pos[0][0] = x + motion->velocity[0][0];
                        motion->pos[0][2] += motion->velocity[0][2];
                        /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to ((volatile Trail *)motion)->velocity[0][1]. */
                        ((volatile Trail *)motion)->velocity[0][1] = vy + accel;
                        /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to ((volatile Trail *)motion)->pos[0][1]. */
                        ((volatile Trail *)motion)->pos[0][1] = ny;
                        /* DEBT(ORDER): Keep ny live across this point. */
                        __asm__("" : "+f"(ny));
                    }
                    i++;
                    cont = i < st->count;
                    /* DEBT(ORDER): Keep cont live across this point with motion, motion->pos[0][1] available. */
                    __asm__("" : "+r"(cont) : "r"(motion), "m"(motion->pos[0][1]));
                }
                if (!cont) {
                    break;
                }
            } while (1);
        }
        D_01B00048 = spr.u14;
        break;
    case 10000:
        disable = arg->owner;
        func_01B0D0F8(&disable);
        remove = arg->owner;
        func_01B0D0D0(&remove);
        st->phase = 20000;
        break;
    }
    func_002DD0B0(st->previous, current);
    st->timer--;
}
