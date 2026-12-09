#include "vu0.h"

typedef struct {
    u8 pad00[0xC0];
    float angle, heading;
    u8 padC8[8];
    float pos[4], rot[4];
    u8 padF0[0x20];
    void *model;
    u8 pad114[12];
    int handle;
    u8 pad124[12];
} Effect;

typedef struct Burst {
    Effect effect;
    u8 particle[0x213], mode;
    u8 pad344[4];
    float sizeX, sizeY, sizeZ;
    int pad354, duration, pad35C;
    float target[4];
    u8 pad370[0x10];
    void *manager;
    void (*callback)(struct Burst *);
    int w388, pad38C;
    float rate;
    int w394, index;
    short h39C;
    u8 pad39E[2];
} Burst;

typedef struct {
    u8 pad00[0x20];
    int index, delay, done;
    short phase;
} Sequence;

extern Sequence D_01B06108;
extern int D_01B005DC;
extern u8 D_01B00580[], D_01B00588[], D_01B09348[];
extern Effect D_01B06140[], D_01B06AC0[];
extern Burst D_01B07440[];
extern u8 D_01B09140[][64], D_01B0EBC0[], D_01B00568[];
extern void func_01B02938(int, int, int);
extern void func_01B03010(int, Sequence *, void *);
extern void func_01B03F48(void *, void *, int, int, int, void (*)(Effect *), float);
extern void func_01B01628(int, float *, int);
extern float func_01B01500(int);
extern int func_01B013D8(int);
extern void func_01B036D0(void *, void *, void *);
extern void func_01B04C78(float *, float *, float *);
extern void func_01B04D80(float *, float *, float *);
extern void func_01B01038(Burst *);
extern void func_01B04508(Effect *);
extern void **func_01B044D8(void *, int);
extern void func_01B054F0(void *, void *, float *);
extern void func_01B05980(Burst *, int, float);
extern void func_002DD038(float *, float *, float *);

void ovl_09215_sequence(void)
{
    Sequence *state = &D_01B06108;
    int index, frames;
    /* DEBT(REG): Keep bits in $7 for the assignment to : ". */
    register int bits __asm__("$7");
    float delta[4] __attribute__((aligned(16)));
    float distance;
    Effect *effect;
    Burst *burst;
    void *model;

    if (state->delay > 0)
        state->delay--;
    if (state->delay != 0)
        return;

    switch (state->phase) {
    case 0:
        if (state->index < D_01B005DC) {
            func_01B02938(state->index, 2, 11);
            state->index++;
            state->delay = 15;
            state->phase = 1;
        } else {
            state->done = 1;
            state->phase = 3;
        }
        break;
    case 1:
        if (state->index < D_01B005DC)
            func_01B03010(-1, state, D_01B00580);
        else
            func_01B03010(-1, state, D_01B00588);
        state->delay = 14;
        state->phase = 2;
        break;
    case 2:
        index = state->index - 1;
        effect = &D_01B06140[index];
        func_01B03F48(D_01B09348, effect, 2, 0, 0, 0, 0.1f);
        func_01B01628(-1, effect->pos, 2);
        effect->heading = func_01B01500(-1);
        effect->pos[1] += 11.0f;
        effect->rot[2] -= 17.0f;

        burst = &D_01B07440[index];
        func_01B03F48(D_01B09348, burst, 0, 0, 0, 0, 0.11f);
        func_01B01628(-1, burst->effect.pos, 2);
        func_01B01628(index, burst->target, 1);
        model = D_01B09140[index];
        func_01B036D0(model, D_01B0EBC0, D_01B00568);
        burst->effect.model = model;
        func_01B04C78(&burst->effect.angle, burst->effect.pos, burst->target);
        burst->effect.angle = 0.0f;
        delta[2] = -17.0f;
        delta[0] = 0.0f;
        delta[1] = 0.0f;
        func_01B04D80(&burst->effect.angle, burst->effect.pos, delta);
        burst->effect.pos[1] += 11.0f;
        burst->callback = func_01B01038;
        burst->w394 = -1;
        burst->h39C = 1;
        burst->rate = 0.11f;
        burst->manager = D_01B09348;
        burst->w388 = 0;
        burst->index = index;
        func_01B054F0(burst->particle, *func_01B044D8(D_01B09348, 0), burst->effect.pos);
        burst->duration = 56;
        burst->sizeZ = 0.8f;
        burst->mode = 16;
        burst->sizeX = 1.4f;
        burst->sizeY = 0.5f;
        func_01B05980(burst, 1, 6.0f);

        func_002DD038(delta, burst->effect.pos, burst->target);
        __asm__ volatile(
            "lqc2 $vf1, 0(%1)\n\t"
            "vmul.xyz $vf1, $vf1, $vf1\n\t"
            "vaddy.x $vf1, $vf1, $vf1\n\t"
            "vaddz.x $vf1, $vf1, $vf1\n\t"
            "vsqrt Q, $vf1x\n\t"
            "vwaitq\n\t"
            "vaddq.x $vf1, $vf0, Q\n\t"
            "qmfc2 %0, $vf1"
            : "=&r"(bits)
            : "r"(delta) : "memory");
        /* DEBT(FAKE): Handwritten template uses mtc1 to control the emitted instructions. */
        __asm__ volatile("mtc1 %1, %0" : "=f"(distance) : "r"(bits));
        frames = (int)(distance / 6.0f);
        if (frames >= 2)
            frames--;
        effect = &D_01B06AC0[index];
        func_01B03F48(D_01B09348, effect, 1, frames, 0, func_01B04508, 0.14f);
        func_01B01628(index, effect->pos, 1);
        effect->heading = func_01B01500(index);
        effect->handle = func_01B013D8(index);
        state->phase = 0;
        break;
    }
}
