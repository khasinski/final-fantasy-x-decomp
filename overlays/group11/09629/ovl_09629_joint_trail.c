/* Joint 250 spawns a trail along its motion. Each particle has a sprite
 * animation, a fixed rotation and a velocity with vertical acceleration. */
#include "common.h"
#include "vu0.h"

#include "sprite_batch.h"

#include "ovl_resident.h"
typedef struct {
    SpriteBatch batch;
    void *attached;
} Trail_09629;

typedef struct {
    void *owner;
    Trail_09629 *trail;
} Update_09629;

typedef struct {
    void *attached;
    int joint;
    void *matrix;
} Query_09629;

extern float D_01B00960[16], D_01B009A0[16], eff_sin_t[4096];
extern void *D_01B00048;
extern void func_01B05E20(Query_09629 *);
extern void func_01B0D0F8(void **), func_01B0D0D0(void **);

static __inline__ void clear_frame(SpriteFrameCursor *frame)
{
    frame->frame = 0;
    frame->timer = 0;
}

void func_01B02A78(Update_09629 *arg)
{
    float mat[4][4], mtx[4][4], current[4], offset[4], sc[4];
    SpriteDraw spr;
    Query_09629 query;
    void *disable, *remove;
    Trail_09629 *st = arg->trail;
    int i, remaining;
    int end;
    /* DEBT(REG): Keep angles in $23 for the assignment from st->batch.angle. */
    register u16 *angles __asm__("$23");
    Query_09629 *request = &query;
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
    switch (st->batch.phase) {
    case 0:
        st->batch.timer = 242;
        st->batch.phase = 1;
        /* fall through */
    case 1:
        if (st->batch.timer <= 0) {
            st->batch.phase = 10;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 10:
        remaining = (func_001ACEA0() & 3) + 5;
        i = st->batch.count;
        end = i + remaining;
        if (end <= 96) {
            func_002DD038(mat[0], st->batch.previous, current);
            func_002DD068(mat[0], mat[0], 1.0f / remaining);
            st->batch.count += remaining;
            if (i < end) {
                u8 *timer_base = (u8 *)&st->batch.frames[0].timer;
                float *m1 = mat[1];
                angles = st->batch.angle;
                do {
                    int offset16 = i * 16;
                    u8 *slot = (u8 *)st + offset16;
                    float jitter;
                    u16 *timer = (u16 *)(timer_base + i * 4);
                    clear_frame(&st->batch.frames[i]);
                    jitter = func_001ACED8() - 0.99f;
                    *timer = func_001ACEA0();
                    SPRITE_VELOCITY(slot)[0] = offset[0] * jitter * ((func_001ACED8() - 0.99f) * 0.5f + 0.8f) * 0.7f * 0.25f;
                    SPRITE_VELOCITY(slot)[1] = offset[1] * jitter * ((func_001ACED8() - 0.99f) * 0.5f + 0.8f) * 0.7f * 0.25f;
                    SPRITE_VELOCITY(slot)[2] = offset[2] * jitter * ((func_001ACED8() - 0.99f) * 0.5f + 0.8f) * 0.7f * 0.25f;
                    SPRITE_VELOCITY(slot)[3] = (jitter * 0.75f + 0.15f) * 1.6f * 0.5f;
                    func_002DD068(m1, mat[0], (float)remaining);
                    func_002DD020(st->batch.pos[i], current, m1);
                    {
                        /* DEBT(REG): Keep off2 in $2 for the value i * 2. */
                        register int off2 __asm__("$2") = i * 2;
                        *(u16 *)((u8 *)angles + off2) = *timer;
                    }
                    SPRITE_POSITION(slot)[3] = 1.0f;
                    i++;
                    remaining--;
                } while (i < end);
            }
        }
        /* fall through */
    case 11:
        spr.field18 = 0;
        spr.flags = 0x80;
        mat[0][1] = 0.0f;
        mat[0][2] = 0.0f;
        mat[0][3] = 0.0f;
        mat[1][0] = 0.0f;
        mat[1][2] = 0.0f;
        mat[1][3] = 0.0f;
        mat[2][0] = 0.0f;
        mat[2][1] = 0.0f;
        mat[2][3] = 0.0f;
        spr.matrix = spr.secondMatrix = mtx;
        spr.packedParams = 0;
        spr.packet = D_01B00048;
        spr.color = 0x80808000;
        i = 0;
        if (st->batch.count > 0) {
            angles = st->batch.angle;
            do {
                int offset16 = i * 16;
                u8 *slot;
                /* DEBT(REG): Keep ap in $4 for the assignment from angles + i. */
                register u16 *ap __asm__("$4");
                int cont;
                u32 angle;
                u32 sine_angle;
                /* DEBT(REG): Keep sines in $6 for the assignment from eff_sin_t. */
                register volatile float *sines __asm__("$6");
                float size;
                func_002DCE08(mat[3], D_01B00960, st->batch.pos[i]);
                ap = angles + i;
                sines = eff_sin_t;
                /* DEBT(ORDER): Keep ap live across this point with sines available. */
                __asm__("" : "+r"(ap) : "r"(sines));
                angle = *ap;
                /* DEBT(ORDER): Keep offset16 live across this point with angle available. */
                __asm__("" : "+r"(offset16), "+r"(angle));
                slot = (u8 *)st + offset16;
                /* DEBT(ORDER): Keep slot live across this point. */
                size = SPRITE_VELOCITY(slot)[3];
                /* DEBT(ORDER): Keep angle live across this point with size available. */
                __asm__("" : "+r"(angle), "+r"(offset16) : "r"(ap));
                sine_angle = angle;
                /* DEBT(ORDER): Keep sine_angle live across this point with sines available. */
                __asm__("" : "+r"(sine_angle));
                {
                    float sine = sines[sine_angle >> 4];
                    float cosine = sines[((angle + 0x4000) >> 4) & 0xFFF];
                    mat[2][2] = size;
                    mat[1][1] = size;
                    mat[0][0] = size;
                    sc[0] = sine;
                    sc[1] = cosine;
                }
                __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                                 "lqc2     $vf30, 0(%1)\n"
                                 "lqc2     $vf29, 0x10(%1)\n"
                                 "vmove.xyzw $vf28, $vf30\n"
                                 "vmulay.xyzw ACC, $vf30, $vf31y\n"
                                 "vmaddx.xyzw $vf30, $vf29, $vf31x\n"
                                 "sqc2     $vf30, 0(%1)\n"
                                 "vmulay.xyzw ACC, $vf29, $vf31y\n"
                                 "vmsubx.xyzw $vf29, $vf28, $vf31x\n"
                                 "sqc2     $vf29, 0x10(%1)"
                                 :
                                 : "r"(sc), "r"(mat)
                                 : "memory");
                func_002DCE38(mtx, D_01B009A0, mat);
                draw_batch_frame(&st->batch, i * sizeof(SpriteFrameCursor), &spr);
                {
                    u8 *motion = (u8 *)st + offset16;
                    float vy = SPRITE_VELOCITY(motion)[1];
                    float px = SPRITE_POSITION(motion)[0];
                    float py = SPRITE_POSITION(motion)[1];
                    float pz = SPRITE_POSITION(motion)[2];
                    float vx = SPRITE_VELOCITY(motion)[0];
                    float vz = SPRITE_VELOCITY(motion)[2];
                    SPRITE_VELOCITY(motion)[1] = vy + 0.03f;
                    SPRITE_POSITION(motion)[1] = py + vy;
                    SPRITE_POSITION(motion)[0] = px + vx;
                    SPRITE_POSITION(motion)[2] = pz + vz;
                    i++;
                    cont = i < st->batch.count;
                }
                if (!cont) {
                    break;
                }
            } while (1);
        }
        D_01B00048 = spr.packet;
        break;
    case 10000:
        disable = arg->owner;
        func_01B0D0F8(&disable);
        remove = arg->owner;
        func_01B0D0D0(&remove);
        st->batch.phase = 20000;
        break;
    }
    func_002DD0B0(st->batch.previous, current);
    st->batch.timer--;
}
