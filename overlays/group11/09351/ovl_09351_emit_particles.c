#include "particle_emit_types.h"

typedef struct {
    u8 pad00[0xC60];
    float origin[4];
    u8 padC70[0xAC0];
    Emitter emitter;
    u8 pad1ED8[0x3A8];
    ColorTrack colors[2];
    u8 pad23C0[0x3C0];
    Burst burst;
} Effect;

typedef struct {
    u8 pad00[0xD0];
    float position[4];
    u8 padE0[0x24];
    void (*update)(void);
    u8 pad108[0x1E], mode;
} Model;

extern Effect *D_01B0E828;
extern u8 D_01B0D6B8[];
extern Model D_01B0D700;
extern struct {
    int unused, count;
} D_01B011F0;
extern void func_002DD128(void *);
extern void func_002DD270(void *, void *, float);
extern void func_002DCE38(void *, void *, void *);
extern void func_002DCE08(void *, void *, void *);
extern void func_002DD998(void *, void *, float);
extern float func_002B3DB0(float);
extern void func_01B08B18(void *, Model *, int, int, int, int, float);
extern void func_01B04ED8(void);
extern void func_01B0C4E0(ColorTrack *, int);
extern void func_01B07588(int, int);
extern void func_01B0D208(Burst *, int);

void func_01B04F20(void) {
    float matrix[4][4], point[4];
    Effect *effect = D_01B0E828;
    Emitter *emitter = &effect->emitter;
    Particle *p;
    /* DEBT(REG): Preserve the emitter transform in s7 across particle helper calls. */
    register float (*transform)[4] __asm__("$23");
    Model *model;
    ColorTrack *first, *second;
    Burst *burst;
    int i;

    {
        /* DEBT(REG): Keep velocity in $3 for the EMITTER_ADD_VECTOR operands. */
        register float *velocity __asm__("$3") = effect->emitter.velocity;
        /* DEBT(REG): Keep accel in $4 for the EMITTER_ADD_VECTOR operands. */
        register float *accel __asm__("$4") = effect->emitter.acceleration;
        /* DEBT(REG): Keep position in $2 for the update position = effect->emitter.position. */
        register float *position __asm__("$2");
        EMITTER_ADD_VECTOR(velocity, accel);
        position = effect->emitter.position;
        EMITTER_ADD_VECTOR(position, velocity);
    }
    func_002DD128(matrix);
    func_002DD270(matrix, matrix, -0.122173056f);
    func_002DCE38(effect->emitter.matrix, effect->emitter.matrix, matrix);
    /* Keep the effect and emitter bases live across the countdown check. */
    /* DEBT(ORDER): Keep effect live across this point. */
    __asm__("" : "+r"(effect));
    /* DEBT(ORDER): Keep effect, emitter live across this point. */
    __asm__("" : "+r"(effect), "+r"(emitter));
    if (--emitter->countdown != 0)
        return;

    transform = effect->emitter.matrix;
    p = emitter->particles;
    for (i = 0; i < 18; i++, p++) {
        func_002DCE08(point, transform, p->offset);
        func_002DD998(point, point, 0.045f);
        p->position[0] = point[0] * 0.2f;
        p->position[1] = point[1] * 0.2f;
        p->position[2] = point[2] * 0.2f;
        p->velocity[0] = point[0] * 0.05f;
        p->velocity[1] = -2.0f + func_002B3DB0(0.5f);
        p->velocity[2] = point[2] * 0.05f;
        p->acceleration[0] = point[0] * 0.001f;
        p->acceleration[1] = 0.3f;
        p->acceleration[2] = point[2] * 0.001f;
        p->acceleration[3] = 0.0f;
        p->spin[0] = func_002B3DB0(0.08726647f);
        p->spin[1] = func_002B3DB0(0.08726647f);
        p->spin[2] = func_002B3DB0(0.08726647f);
    }

    model = &D_01B0D700;
    func_01B08B18(D_01B0D6B8, model, 0, 0, 0, 0, 0.2f);
    {
        /* DEBT(REG): Keep the update routine address in v1 until it is stored in the model. */
        register void (*callback)(void) __asm__("$3") = func_01B04ED8;
        /* DEBT(REG): Keep position in $2 for the update position = model->position. */
        register float *position __asm__("$2");
        /* DEBT(REG): Keep phase in $3 for the assignment from 2. */
        register int phase __asm__("$3");
        {
            /* DEBT(REG): Keep tag in $4 for the assignment to model->mode. */
            register int tag __asm__("$4") = 2;
            /* DEBT(ORDER): Require tag at this point to constrain instruction scheduling. */
            __asm__("" : : "r"(tag));
            model->mode = tag;
        }
        /* DEBT(ORDER): Prevent memory operations from moving across this point. */
        __asm__ volatile("" ::: "memory");
        model->update = callback;
        position = model->position;
        MMI_COPY_LQ_A3(position, effect->origin);
        MMI_COPY_SQ_A3(position);
        phase = 2;
        emitter->phase = phase;
    }

    first = &effect->colors[0];
    first->start[0] = first->start[1] = first->start[2] = 0;
    first->start[3] = 0;
    first->end[0] = first->end[1] = first->end[2] = 255;
    first->end[3] = 128;
    first->opacity = 72;
    first->step = 0;
    first->flags = 29;
    func_01B0C4E0(first, 10);
    first->mode = 4;
    second = &effect->colors[1];
    second->start[0] = second->start[1] = second->start[2] = 255;
    second->start[3] = 128;
    second->end[0] = second->end[1] = second->end[2] = 0;
    second->end[3] = 0;
    second->opacity = 72;
    second->step = 0;
    second->flags = 43;
    func_01B0C4E0(second, 60);

    {
        /* DEBT(REG): Keep object_index in $20 for the test (object_index = 0; (stop = (object_index < D_01B011F0.count)); object_index++). */
        register int object_index __asm__("$20");
        /* DEBT(REG): Keep stop in $2 for the test (object_index = 0; (stop = (object_index < D_01B011F0.count)); object_index++). */
        register int stop __asm__("$2");
        for (object_index = 0; (stop = (object_index < D_01B011F0.count)); object_index++) {
            func_01B07588(object_index, 6);
        }
    }
    burst = &effect->burst;
    burst->color[0] = 128;
    burst->color[1] = 128;
    burst->color[2] = 128;
    burst->color[3] = 64;
    burst->mode = 4;
    burst->phase = 0;
    burst->timer = 0;
    burst->start = 0;
    burst->end = 0;
    burst->scale = 0.05f;
    func_01B0D208(burst, 40);
}
