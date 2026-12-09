/* Set up three curved paths from the effect origin to the battle position. */
#include "vu0.h"

typedef float Vec[4];
typedef struct {
    Vec control[5];
    Vec endCopy[2];
    u8 pad70[0x20];
    int delay, frames, mode, center;
} PathSpline;
typedef struct {
    u8 pad00[0xc4];
    float angle;
    u8 padc8[8];
    Vec origin;
    u8 pade0[0x180];
    u8 sprite[0x210];
    u8 color[4];
    u8 pad474[12];
    float scale;
    u8 pad484[4];
    int intensity, pad48c;
    Vec startCopy;
    PathSpline spline;
} CurvedPath;
typedef struct {
    u8 pad0000[0xbe0];
    Vec origin;
    u8 pad0bf0[0x390];
    CurvedPath paths[4];
    float angle;
} EffectWork;
typedef union { Vec f; u32 w[4]; } ScratchVector;
typedef struct { ScratchVector point, offset, rotation; } PathFrame;
typedef struct {
    u8 pad00[0x14];
    void *work;
} PathTask;

extern u8 *D_01B0A2C0;
extern u8 D_01B0A1F8[];
extern void **func_01B06740(void *, int);
extern void func_01B061B0(void *, void *, int, int, int, void *, float);
extern void func_01B06FE8(void *, void *, void *), func_01B03890(int, void *, int);
extern void func_01B07758(void *, void *, void *), func_01B01FF0(u8 *);
extern PathTask *func_01B05E50(void (*)(u8 *));
extern void func_01B06018(PathTask *);

/* Subtract the start point from the endpoint using VU0 XYZ lanes. */
#define VECTOR_DELTA(out, start, end) \
    __asm__ volatile ("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\t" \
    "vsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" \
    : : "r"(out), "r"(end), "r"(start) : "memory")

/* Scale XYZ by the low lane of the interpolation factor. */
#define SCALE_VECTOR(out, t, clobbers...) \
    __asm__ volatile ("lqc2 $vf1, 0(%0)\n\tqmtc2.ni %1, $vf2\n\t" \
    "vmulx.xyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" \
    : : "r"(out), "r"(t) : clobbers)

static __inline__ void addStart(float *out, float *start)
{
    __asm__ volatile ("lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\t"
                      "vadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
                      : : "r"(out), "r"(start) : "memory");
}

static __inline__ void interpolate(float *out, float *start, float *end, float t)
{
    VECTOR_DELTA(out, start, end);
    /* DEBT(REG): SCALE_VECTOR selects $2 for register operand 1 at this call. */
    /* DEBT(REG): SCALE_VECTOR selects $5 for register operand 2 at this call. */
    SCALE_VECTOR(out, t, "memory", "$2", "$5");
    addStart(out, start);
}

/* DEBT(REG): The two call sites pass 0.75f through different GPRs. */
#define DEFINE_THREE_QUARTER(name, reg) \
static __inline__ void name(float *out, float *start, float *end) \
{ \
    /* DEBT(REG): Bind factor to the register selected by the macro parameter reg. */ \
    register float factor __asm__(reg); \
    VECTOR_DELTA(out, start, end); \
    factor = 0.75f; \
    SCALE_VECTOR(out, factor, "memory"); \
    addStart(out, start); \
}

/* DEBT(REG): DEFINE_THREE_QUARTER selects $3 for register operand 1 at this call. */
DEFINE_THREE_QUARTER(centerThreeQuarter, "$3")
/* DEBT(REG): DEFINE_THREE_QUARTER selects $5 for register operand 1 at this call. */
DEFINE_THREE_QUARTER(sideThreeQuarter, "$5")

static __inline__ void defaultThreeQuarter(float *out, float *start, float *end)
{
    /* DEBT(REG): Keep factor in $3 for the assignment from 0x3f400000. */
    register unsigned int factor __asm__("$3");
    VECTOR_DELTA(out, start, end);
    factor = 0x3f400000;
    SCALE_VECTOR(out, factor, "memory");
    addStart(out, start);
}

/* DEBT(REG): The quarter-point interpolation loads the scalar in the GPR
 * consumed by qmtc2 at each call site. */
#define DEFINE_QUARTER(name, reg) \
static __inline__ void name(float *out, float *start, float *end, float weight) \
{ \
    /* DEBT(REG): Bind factor to the register selected by the macro parameter reg. */ \
    register float factor __asm__(reg); \
    VECTOR_DELTA(out, start, end); \
    /* DEBT(FAKE): The empty template supplies factor through the constrained inputs weight. */ \
    __asm__("" : "=r"(factor) : "0"(weight)); \
    SCALE_VECTOR(out, factor, "memory"); \
    addStart(out, start); \
}

/* DEBT(REG): DEFINE_QUARTER selects $5 for register operand 1 at this call. */
DEFINE_QUARTER(centerQuarter, "$5")
/* DEBT(REG): DEFINE_QUARTER selects $2 for register operand 1 at this call. */
DEFINE_QUARTER(sideQuarter, "$2")

static __inline__ void centerMiddle(float *out, float *start, float *end, float unused)
{
    /* DEBT(REG): qmtc2 takes the IEEE-754 bits of 0.5f in v0. */
    /* DEBT(REG): Keep factor in $2 for the assignment from 0x3f000000. */
    register unsigned int factor __asm__("$2");
    VECTOR_DELTA(out, start, end);
    factor = 0x3f000000;
    SCALE_VECTOR(out, factor, "memory");
    addStart(out, start);
}

static __inline__ PathFrame *stackFrame(PathFrame *base)
{
    /* DEBT(ORDER): Require base at this point to constrain instruction scheduling. */
    __asm__("" : : "r"(base));
    return base;
}

/* Copy one aligned four-component point through the EE integer unit. */
#define COPY_POINT(dst, src) \
    /* DEBT(FAKE): Handwritten template uses lq to control the emitted instructions. */ \
    __asm__ volatile ("lq $7, 0(%1)\n\tsq $7, 0(%0)" \
                      : : "r"(dst), "r"(src) : "$7", "memory")

/* DEBT(REG): Keep the rotation and offset in the transform argument registers. */
#define SIDE_PATH(sign, finish, current, qInterp, mInterp) do { \
    PathFrame *scratch = (current); \
    register PathSpline *coords; \
    /* DEBT(REG): Keep dx in $f0 for the assignment to frame.offset.f[0]. */ \
    register float dx __asm__("$f0") = (sign) > 0 ? initialX : -2.0f; \
    /* DEBT(REG): Keep dz in $f1 for the assignment to frame.offset.f[2]. */ \
    register float dz __asm__("$f1") = -18.0f; \
    /* DEBT(REG): Keep rotationArg in $4 for the assignment from (sign) > 0 ? initialRotation : scratch->rotation.f. */ \
    register float *rotationArg __asm__("$4"); \
    /* DEBT(REG): Keep offsetArg in $6 for the assignment from (sign) > 0 ? frame.offset.f : initialOffset. */ \
    register float *offsetArg __asm__("$6"); \
    rotationArg = (sign) > 0 ? initialRotation : scratch->rotation.f; \
    offsetArg = (sign) > 0 ? frame.offset.f : initialOffset; \
    /* DEBT(ORDER): Require offsetArg at this point to constrain instruction scheduling. */ \
    if ((sign) > 0) __asm__("" : : "r"(offsetArg)); \
    /* DEBT(ORDER): Require rotationArg at this point to constrain instruction scheduling. */ \
    if ((sign) < 0) __asm__("" : : "r"(rotationArg)); \
    frame.offset.f[0] = dx; \
    frame.offset.f[2] = dz; \
    func_01B06FE8(rotationArg, frame.point.f, offsetArg); \
    frame.point.f[1] += 1; \
    objectPosition = path->origin; \
    /* DEBT(FAKE): COPY_POINT supplies the handwritten lq, sq sequence at this use. */ \
    COPY_POINT(objectPosition, frame.point.f); \
    /* DEBT(FAKE): COPY_POINT supplies the handwritten lq, sq sequence at this use. */ \
    COPY_POINT(pathBase, frame.point.f); \
    /* DEBT(FAKE): COPY_POINT supplies the handwritten lq, sq sequence at this use. */ \
    COPY_POINT(spline->control[0], frame.point.f); \
    /* DEBT(FAKE): COPY_POINT supplies the handwritten lq, sq sequence at this use. */ \
    COPY_POINT(quarter, frame.point.f); \
    /* DEBT(ORDER): Prevent memory operations from moving across this point. */ \
    __asm__("" ::: "memory"); \
    ((Vec *)middle)[-2][1] = work->origin[1] - 18; \
    endpoint = end; \
    func_01B03890(0, end, 4); \
    frame.offset.f[0] = (sign) * 3.0f; \
    frame.offset.w[2] = 0; \
    func_01B06FE8(scratch->rotation.f, end, scratch->offset.f); \
    frame.point.w[0] = 0; \
    frame.point.w[1] = 0; \
    frame.point.w[2] = 0; \
    frame.point.f[3] = 1; \
    frame.offset.f[0] = (sign) * 20.0f; \
    frame.offset.w[2] = 0; \
    func_01B06FE8(scratch->rotation.f, frame.point.f, scratch->offset.f); \
    qInterp(quarter, spline->control[0], end, 0.25f); \
    coords = spline; \
    { \
        float x = coords->control[1][0], y = coords->control[1][1], z = coords->control[1][2]; \
        coords->control[1][1] = y - 10; \
        coords->control[1][0] = x + frame.point.f[0]; \
        coords->control[1][2] = z + frame.point.f[2]; \
    } \
    /* DEBT(ORDER): Require coords at this point to constrain instruction scheduling. */ \
    __asm__("" : : "r"(coords)); \
    mInterp(middle, spline->control[0], end, 0.5f); \
    coords = spline; \
    coords->control[2][1] -= 5; \
    coords->control[2][0] += frame.point.f[0]; \
    coords->control[2][2] += frame.point.f[2]; \
    /* DEBT(ORDER): Require coords at this point to constrain instruction scheduling. */ \
    __asm__("" : : "r"(coords)); \
    finish(threeQuarter, spline->control[0], end); \
    spline->center = 0; \
} while (0)

void func_01B02D18(void)
{
    PathFrame frame;
    /* DEBT(REG): The work pointer and path cursors span the three path cases. */
    /* DEBT(REG): Keep work in $23 for the assignment to angle. */
    register EffectWork *work __asm__("$23") = (EffectWork *)D_01B0A2C0;
    /* DEBT(FAKE): Keep the quarter-point address live across the dispatch. */
    int quarterIndex;
    void *shape = *func_01B06740(D_01B0A1F8, 3);
    float angle;
    /* DEBT(REG): Keep path in $22 for the assignment from work->paths. */
    register CurvedPath *path __asm__("$22");
    register PathSpline *spline;
    CurvedPath *record;
    /* DEBT(REG): Keep pathBase in $21 for the assignment from &path->startCopy. */
    register Vec *pathBase __asm__("$21");
    float *quarterPoint;
    register float *middle;
    CurvedPath *middlePath;
    float *threeQuarter;
    register float *end;
    int delay, i;
    float *originAddress;

    frame.rotation.w[0] = 0;
    angle = work->angle - 0.31415927f;
    if (angle > 3.1415927f)
        angle -= 6.2831855f;
    else if (angle < -3.1415927f)
        angle += 6.2831855f;
    /* DEBT(ORDER): Initialize the path cursor before the two loop counters. */
    path = work->paths;
    delay = 0;
    i = 0;
    originAddress = work->origin;
    frame.rotation.f[1] = angle;
    frame.rotation.w[2] = 0;
    frame.rotation.w[3] = 0;
    frame.offset.w[1] = 0;
    frame.offset.f[3] = 1;
    record = work->paths;

    threeQuarter = work->paths[0].spline.control[3];
    end = work->paths[0].spline.control[4];
    middlePath = work->paths;
    for (; i < 3; path++) {
        /* DEBT(REG): Keep quarter in $17 for the assignment from quarterPoint. */
        register float *quarter __asm__("$17");
        Vec *points = path->spline.control;
        float *objectPosition;
        float *endpoint;
        /* DEBT(REG): Keep initialX in $f0 for the assignment from 2.0f. */
        register float initialX __asm__("$f0");
        /* DEBT(REG): Keep initialRotation in $4 for the assignment from frame.rotation.f. */
        register float *initialRotation __asm__("$4");
        /* DEBT(REG): Keep initialOffset in $6 for the assignment from frame.offset.f. */
        register float *initialOffset __asm__("$6");
        PathTask *task;

        spline = &record->spline;
        /* DEBT(FAKE): COPY_POINT supplies the handwritten lq, sq sequence at this use. */
        COPY_POINT(frame.point.f, originAddress);
        /* DEBT(ORDER): Prevent memory operations from moving across this point. */
        __asm__("" ::: "memory");
        func_01B061B0(D_01B0A1F8, path, 0, 0, 0, 0, 0.008f);
        record->angle = work->angle;
        pathBase = &path->startCopy;
        middle = middlePath->spline.control[2];
        quarterIndex = 1;
        quarterPoint = points[quarterIndex];
        quarter = quarterPoint;
        switch (i) {
        case 0:
            frame.offset.w[0] = 0;
            frame.offset.f[2] = -20;
            func_01B06FE8(frame.rotation.f, frame.point.f, frame.offset.f);
            frame.point.f[1] += 1;
            objectPosition = path->origin;
            /* DEBT(FAKE): COPY_POINT supplies the handwritten lq, sq sequence at this use. */
            COPY_POINT(objectPosition, frame.point.f);
            /* DEBT(FAKE): COPY_POINT supplies the handwritten lq, sq sequence at this use. */
            COPY_POINT(pathBase, frame.point.f);
            /* DEBT(FAKE): COPY_POINT supplies the handwritten lq, sq sequence at this use. */
            COPY_POINT(spline->control[0], frame.point.f);
            /* DEBT(ORDER): Prevent memory operations from moving across this point. */
            __asm__("" ::: "memory");
            spline->control[0][1] = work->origin[1] - 18;
            endpoint = end;
            func_01B03890(0, end, 4);
            {
                /* DEBT(REG): Keep y in $f0 for the assignment to end[1]. */
                register float y __asm__("$f0") = end[1];
                /* DEBT(ORDER): Keep y live across this point. */
                __asm__("" : "+f"(y));
                end[1] = y - 3;
            }
            centerQuarter(quarter, spline->control[0], end, 0.25f);
            spline->control[1][1] -= 30;
            centerMiddle(middle, spline->control[0], end, 0.5f);
            spline->control[2][1] -= 10;
            centerThreeQuarter(threeQuarter, spline->control[0], end);
            {
                /* DEBT(REG): Keep flag in $5 for the assignment to spline->center. */
                register int flag __asm__("$5") = 1;
                /* DEBT(ORDER): Require flag at this point to constrain instruction scheduling. */
                __asm__("" : : "r"(flag));
                spline->center = flag;
            }
            break;
        case 1:
            initialX = 2.0f;
            initialRotation = frame.rotation.f;
            initialOffset = frame.offset.f;
            SIDE_PATH(1, sideThreeQuarter, &frame, sideQuarter, interpolate);
            break;
        default:
            initialRotation = frame.rotation.f;
            initialOffset = frame.offset.f;
            SIDE_PATH(-1, defaultThreeQuarter, stackFrame(&frame), centerQuarter, centerMiddle);
            break;
        }
        /* DEBT(FAKE): COPY_POINT supplies the handwritten lq, sq sequence at this use. */
        COPY_POINT(path->spline.endCopy[0], endpoint);
        /* DEBT(FAKE): COPY_POINT supplies the handwritten lq, sq sequence at this use. */
        COPY_POINT(path->spline.endCopy[1], endpoint);
        i++;
        threeQuarter = (void *)((u8 *)threeQuarter + sizeof(CurvedPath));
        end = (float *)((u8 *)end + sizeof(CurvedPath));
        middlePath++;
        func_01B07758(path->sprite, shape, pathBase);
        record->intensity = 64;
        record->spline.delay = delay;
        record->scale = 0.5f;
        record->color[0] = record->color[1] = record->color[2] = record->color[3] = 64;
        delay += 6;
        record->spline.frames = 50;
        record->spline.mode = 2;
        task = func_01B05E50(func_01B01FF0);
        record++;
        task->work = path;
        func_01B06018(task);
    }
}
