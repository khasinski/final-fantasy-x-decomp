#include "particle_emit_types.h"

typedef struct {
    u8 pad00[0xD0];
    float position[4];
    u8 padE0[0x24];
    void (*update)(void);
    u8 pad108[0x1E], mode, pad127[9];
} Model;

typedef struct {
    u8 before_model[MODEL_OFFSET];
    Model model;
    u8 before_origin[ORIGIN_OFFSET - MODEL_OFFSET - sizeof(Model)];
    float origin[4];
    u8 before_emitter[EMITTER_OFFSET - ORIGIN_OFFSET - sizeof(float[4])];
    Emitter emitter;
    u8 before_colors[COLORS_OFFSET - EMITTER_OFFSET - sizeof(Emitter)];
    ColorTrack colors[2];
    u8 before_burst[BURST_OFFSET - COLORS_OFFSET - sizeof(ColorTrack[2])];
    Burst burst;
} Effect;

extern Effect *EFFECT;
extern u8 RESOURCES[];
extern struct {
    int unused, count;
} OBJECTS;
extern void func_002DD128(void *);
extern void func_002DD270(void *, void *, float);
extern void func_002DCE38(void *, void *, void *);
extern void func_002DCE08(void *, void *, void *);
extern void func_002DD998(void *, void *, float);
extern float func_002B3DB0(float);
extern void INIT_MODEL(void *, Model *, int, int, int, int, float);
extern void MODEL_UPDATE(void);
extern void INIT_COLOR(ColorTrack *, int);
extern void SET_OBJECT(int, int);
extern void INIT_BURST(Burst *, int);

void EMIT_PARTICLES(void) {
    float matrix[4][4], point[4];
    /* DEBT(REG): Keep effect in $17 for the assignment to Emitter *emitter. */
    register Effect *effect __asm__("$17") = EFFECT;
    Emitter *emitter = &effect->emitter;
    /* DEBT(REG): Keep p in $16 for the assignment from emitter->particles. */
    register Particle *p __asm__("$16");
    float *dst, *src;
    float *refs[2];
    /* DEBT(REG): Keep burst in $22 for the update burst = &effect->burst. */
    register Burst *burst __asm__("$22");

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
    func_002DD270(matrix, matrix, ROTATION);
    func_002DCE38(effect->emitter.matrix, effect->emitter.matrix, matrix);
    /* DEBT(ORDER): Keep effect live across this point. */
    __asm__("" : "+r"(effect));
    /* DEBT(ORDER): Keep effect, emitter live across this point. */
    __asm__("" : "+r"(effect), "+r"(emitter));
    if (--emitter->countdown == 0) {
        /* DEBT(REG): Keep position_scale in $f21 for the assignment from 0.2f. */
        register float position_scale __asm__("$f21");
        int i;
        /* DEBT(REG): Keep point_buffer in $17 for the assignment from point. */
        register float *point_buffer __asm__("$17");
        /* DEBT(REG): Keep first in $19 for the assignment from &effect->colors[0]. */
        /* DEBT(REG): Keep second in $20 for the assignment from &effect->colors[1]. */
        register ColorTrack *first __asm__("$19"), *second __asm__("$20");
        /* DEBT(REG): Keep model in $18 for the assignment to dst. */
        register Model *model __asm__("$18");
        /* DEBT(REG): Preserve the emitter matrix in s8 across point-transform calls. */
        register float (*transform)[4] __asm__("$30");
        dst = effect->model.position;
        transform = effect->emitter.matrix;
        model = &effect->model;
        src = effect->origin;
        first = &effect->colors[0];
        second = &effect->colors[1];
        burst = &effect->burst;
        position_scale = 0.2f;
        /* DEBT(ORDER): Keep effect live across this point with position_scale available. */
        __asm__("" : "+r"(effect) : "f"(position_scale));
        /* DEBT(ORDER): Require burst, transform, model, second at this point to constrain instruction scheduling. */
        __asm__("" : : "r"(burst), "r"(transform), "r"(model), "r"(second));
        refs[0] = dst;
        refs[1] = src;
        p = emitter->particles;
        point_buffer = point;
        for (i = 0; i < 18; i++, p++) {
            /* Keep the transform arguments live independently at the loop entry. */
            /* DEBT(ORDER): Require point_buffer at this point to constrain instruction scheduling. */
            __asm__("" : : "r"(point_buffer));
            /* DEBT(ORDER): Require transform at this point to constrain instruction scheduling. */
            __asm__("" : : "r"(transform));
            /* DEBT(ORDER): Require p at this point to constrain instruction scheduling. */
            __asm__("" : : "r"(p));
            func_002DCE08(point_buffer, transform, p->offset);
            func_002DD998(point_buffer, point_buffer, 0.045f);
            p->position[0] = point[0] * position_scale;
            p->position[1] = point[1] * position_scale;
            p->position[2] = point[2] * position_scale;
            p->velocity[0] = point[0] * HORIZONTAL_SPEED;
            p->velocity[1] = VERTICAL_SPEED + func_002B3DB0(VERTICAL_JITTER);
            p->velocity[2] = point[2] * HORIZONTAL_SPEED;
            p->acceleration[0] = point[0] * 0.001f;
            p->acceleration[1] = 0.3f;
            p->acceleration[2] = point[2] * 0.001f;
            p->acceleration[3] = 0.0f;
            p->spin[0] = func_002B3DB0(0.08726647f);
            p->spin[1] = func_002B3DB0(0.08726647f);
            p->spin[2] = func_002B3DB0(0.08726647f);
        }

        INIT_MODEL(RESOURCES, model, MODEL_ID, 0, 0, 0, 0.2f);
        {
            /* DEBT(REG): Carry MODEL_UPDATE in v1 until the store to the model callback. */
            register void (*callback)(void) __asm__("$3") = MODEL_UPDATE;
            /* DEBT(REG): Keep position in $2 for the assignment from refs[0]. */
            register float *position __asm__("$2");
            /* DEBT(REG): Keep phase in $2 for the assignment from 2. */
            register int phase __asm__("$2");
            {
                /* DEBT(REG): Keep tag in $2 for the assignment to model->mode. */
                register int tag __asm__("$2") = 2;
                /* DEBT(ORDER): Require tag at this point to constrain instruction scheduling. */
                __asm__("" : : "r"(tag));
                model->mode = tag;
            }
            /* DEBT(ORDER): Prevent memory operations from moving across this point. */
            __asm__ volatile("" ::: "memory");
            model->update = callback;
            position = refs[0];
            MMI_COPY_LQ_A3(position, refs[1]);
            MMI_COPY_SQ_A3(position);
            phase = 2;
            emitter->phase = phase;
        }

        first->start[0] = first->start[1] = first->start[2] = 0;
        first->start[3] = 0;
        first->end[0] = first->end[1] = first->end[2] = 255;
        first->end[3] = 128;
        first->opacity = 72;
        first->step = 0;
        first->flags = 29;
        INIT_COLOR(first, 10);
        first->mode = 4;
        second->start[0] = second->start[1] = second->start[2] = 255;
        second->start[3] = 128;
        second->end[0] = second->end[1] = second->end[2] = 0;
        second->end[3] = 0;
        second->opacity = 72;
        second->step = 0;
        second->flags = 43;
        INIT_COLOR(second, 60);

        {
            /* DEBT(REG): Keep object_index in $21 for the test (object_index = 0; (stop = (object_index < OBJECTS.count)); object_index++). */
            register int object_index __asm__("$21");
            /* DEBT(REG): Keep stop in $2 for the test (object_index = 0; (stop = (object_index < OBJECTS.count)); object_index++). */
            register int stop __asm__("$2");
            for (object_index = 0; (stop = (object_index < OBJECTS.count)); object_index++) {
                SET_OBJECT(object_index, 6);
            }
        }
        {
            /* DEBT(REG): Keep base in $23 for the value emitter. */
            register Emitter *base __asm__("$23") = emitter;
            /* DEBT(ORDER): Require base at this point to constrain instruction scheduling. */
            __asm__("" : : "r"(base));
        }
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
        INIT_BURST(burst, 40);
    }
}
