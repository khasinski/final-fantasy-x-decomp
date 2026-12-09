/* Set up four curved paths from the effect origin to the battle position. */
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

/* Copy one aligned four-component point through the EE integer unit. */
#define COPY_POINT(dst, src) \
    /* DEBT(FAKE): Handwritten template uses lq to control the emitted instructions. */ \
    __asm__ volatile ("lq $7, 0(%1)\n\tsq $7, 0(%0)" \
                      : : "r"(dst), "r"(src) : "$7", "memory")


/* DEBT(REG): The retail VU transfers use alternating integer registers. */
#define INTERPOLATE(out, start, end, weight, reg) do { \
    /* DEBT(REG): Bind factor to the register selected by the macro parameter reg. */ \
    register float factor __asm__(reg); \
    VECTOR_DELTA(out, start, end); \
    /* DEBT(FAKE): The empty template supplies factor through the constrained inputs weight. */ \
    __asm__("" : "=r"(factor) : "0"(weight)); \
    SCALE_VECTOR(out, factor, "memory"); \
    addStart(out, start); \
} while (0)

/* DEBT(ORDER): Keep the floating constants live across the transform calls. */
#define MAKE_PATH(type, sign, narrow, qreg, mreg, treg) do { \
    float *objectPosition; \
    /* DEBT(ORDER): Require 18.0f, 3.0f, 1.0f, 10.0f at this point to constrain instruction scheduling. */ \
    if ((type) == 1) { __asm__("" : : "f"(18.0f), "f"(3.0f), "f"(1.0f), "f"(10.0f)); } \
    if ((type) == 2) quarter = path->spline.control[1]; \
    if ((type) == 2) { \
        /* DEBT(REG): Keep scale in $f12 for the assignment from 0.012f. */ \
        register float scale __asm__("$f12"); \
        u8 *asset; \
        scale = 0.012f; \
        asset = D_01B0A1F8; \
        func_01B061B0(asset, path, 2, 0, 0, 0, scale); \
    } else func_01B061B0(D_01B0A1F8, path, (type), 0, 0, 0, (narrow) ? 0.012f : 0.008f); \
    record->angle = work->angle; \
    if (narrow) { \
        frame.offset.w[0] = 0; \
        frame.offset.f[2] = -20; \
    } else { \
        frame.offset.f[0] = (sign) * 2.0f; \
        frame.offset.f[2] = -18; \
    } \
    func_01B06FE8(rotation, frame.point.f, offset); \
    /* DEBT(ORDER): Require 1.0f at this point to constrain instruction scheduling. */ \
    __asm__("" : : "f"(1.0f)); \
    frame.point.f[1] += 1; \
    objectPosition = path->origin; \
    /* DEBT(FAKE): COPY_POINT supplies the handwritten lq, sq sequence at this use. */ \
    COPY_POINT(objectPosition, frame.point.f); \
    /* DEBT(FAKE): COPY_POINT supplies the handwritten lq, sq sequence at this use. */ \
    COPY_POINT(pathBase, frame.point.f); \
    /* DEBT(FAKE): COPY_POINT supplies the handwritten lq, sq sequence at this use. */ \
    COPY_POINT(spline->control[0], frame.point.f); \
    /* DEBT(FAKE): COPY_POINT supplies the handwritten lq, sq sequence at this use. */ \
    if (!(narrow)) COPY_POINT(quarter, frame.point.f); \
    if (narrow) spline->control[0][1] = work->origin[1] - 18; \
    else ((Vec *)middle)[-2][1] = work->origin[1] - 18; \
    endpoint = end; \
    func_01B03890(0, end, 4); \
    if (narrow) end[1] -= 3; \
    frame.offset.f[0] = (sign) * 3.0f; \
    frame.offset.w[2] = 0; \
    func_01B06FE8(rotation, end, offset); \
    frame.point.w[0] = 0; frame.point.w[1] = 0; frame.point.w[2] = 0; \
    frame.point.f[3] = 1; \
    frame.offset.f[0] = (sign) * ((narrow) ? 10.0f : 20.0f); \
    frame.offset.w[2] = 0; \
    func_01B06FE8(rotation, frame.point.f, offset); \
    INTERPOLATE(quarter, spline->control[0], end, 0.25f, qreg); \
    BEND_POINT(spline->control[1], (narrow) ? 30.0f : 10.0f); \
    INTERPOLATE(middle, spline->control[0], end, 0.5f, mreg); \
    BEND_POINT(spline->control[2], (narrow) ? 10.0f : 5.0f); \
    INTERPOLATE(threeQuarter, spline->control[0], end, 0.75f, treg); \
} while (0)

/* DEBT(REG): The scalar bend uses f2, f1 and f3 for X, Y and Z. */
#define BEND_GENERAL(control, drop) do { \
    /* DEBT(REG): Keep x in $f2 for the assignment from (control)[0]. */ \
    /* DEBT(REG): Keep y in $f1 for the assignment from (control)[1]. */ \
    /* DEBT(REG): Keep z in $f3 for the assignment from (control)[2]. */ \
    register float x __asm__("$f2"), y __asm__("$f1"), z __asm__("$f3"); \
    y = (control)[1]; \
    z = (control)[2]; \
    x = (control)[0]; \
    y -= (drop); \
    (control)[1] = y; \
    (control)[0] = x + frame.point.f[0]; \
    (control)[2] = z + frame.point.f[2]; \
} while (0)

/* DEBT(ORDER): The ten-unit bend reads Z after subtracting the height. */
#define BEND_TEN(control) do { \
    /* DEBT(REG): Keep x in $f2 for the assignment from (control)[0]. */ \
    /* DEBT(REG): Keep y in $f1 for the assignment from (control)[1]. */ \
    /* DEBT(REG): Keep z in $f3 for the assignment from (control)[2]. */ \
    register float x __asm__("$f2"), y __asm__("$f1"), z __asm__("$f3"); \
    y = (control)[1]; \
    x = (control)[0]; \
    /* DEBT(ORDER): Keep x, y live across this point. The memory clobber also constrains loads and stores. */ \
    __asm__("" : "+f"(x), "+f"(y) : : "memory"); \
    y -= 10.0f; \
    /* DEBT(ORDER): Keep y live across this point. */ \
    __asm__("" : "+f"(y)); \
    z = (control)[2]; \
    (control)[1] = y; \
    (control)[0] = x + frame.point.f[0]; \
    (control)[2] = z + frame.point.f[2]; \
} while (0)

#define BEND_POINT(control, drop) do { if ((drop) == 10.0f) BEND_TEN(control); else BEND_GENERAL(control, drop); } while (0)

void func_01B02280(void)
{
    PathFrame frame;
    EffectWork *work = (EffectWork *)D_01B0A2C0;
    void *shape = *func_01B06740(D_01B0A1F8, 3);
    float angle;
    CurvedPath *cursor;
    /* DEBT(REG): Retain the EE register assignments for path and mode operands. */
    /* DEBT(REG): Keep pathBase in $22 for the assignment from &path->startCopy. */
    register Vec *pathBase __asm__("$22");
    register PathSpline *spline;
    register float *rotation;
    register float *offset;
    /* DEBT(REG): Keep quarter in $17 for the assignment from path->spline.control[1]. */
    register float *quarter __asm__("$17");
    register float *middle;
    unsigned int middleOffset;
    register float *threeQuarter;
    register float *end;
    int delay, i;
    float *endpoint, *originAddress;
    CurvedPath *record;
    unsigned int recordOffset;

    frame.rotation.w[0] = 0;
    angle = work->angle - 0.31415927f;
    if (angle > 3.1415927f)
        angle -= 6.2831855f;
    else if (angle < -3.1415927f)
        angle += 6.2831855f;
    cursor = work->paths;
    delay = 0;
    i = 0;
    originAddress = work->origin;
    frame.rotation.f[1] = angle;
    frame.rotation.w[2] = 0;
    frame.rotation.w[3] = 0;
    threeQuarter = work->paths[0].spline.control[3];
    frame.offset.w[1] = 0;
    rotation = frame.rotation.f;
    end = work->paths[0].spline.control[4];
    recordOffset = (unsigned int)&((EffectWork *)0)->paths[0];
    middleOffset = (unsigned int)&((EffectWork *)0)->paths[0].spline.control[2];
    offset = frame.offset.f;
    frame.offset.f[3] = 1;
    for (; i < 4; cursor++) {
        CurvedPath *path;
        int dispatch;
        /* DEBT(REG): Keep mode in $2 for the assignment from 0. */
        register int mode __asm__("$2");
        /* DEBT(REG): Keep currentMode in $2 for the assignment from spline->mode. */
        register int currentMode __asm__("$2");
        /* DEBT(REG): Keep expectedMode in $3 for the assignment from 2. */
        register int expectedMode __asm__("$3");
        PathTask *task;
        middle = (float *)((u8 *)work + middleOffset);
        path = cursor;
        /* DEBT(FAKE): COPY_POINT supplies the handwritten lq, sq sequence at this use. */
        COPY_POINT(frame.point.f, originAddress);
        record = (CurvedPath *)((u8 *)work + recordOffset);
        spline = &record->spline;
        pathBase = &path->startCopy;
        /* DEBT(ORDER): Keep the case dispatch separate from the delayed quarter-point address. */
        dispatch = i;
        /* DEBT(ORDER): Keep dispatch live across this point. */
        __asm__("" : "+r"(dispatch));
        if (dispatch != 1)
            quarter = path->spline.control[1];
        switch (dispatch) {
        case 0:
            /* DEBT(REG): MAKE_PATH selects $2 for register operand 1 at this call. */
            /* DEBT(REG): MAKE_PATH selects $3 for register operand 2 at this call. */
            /* DEBT(REG): MAKE_PATH selects $2 for register operand 3 at this call. */
            MAKE_PATH(1, 1, 1, "$2", "$3", "$2");
            {
                /* DEBT(REG): Keep flag in $3 for the assignment to spline->center. */
                register int flag __asm__("$3") = 1;
                /* DEBT(ORDER): Require flag at this point to constrain instruction scheduling. */
                __asm__("" : : "r"(flag));
                spline->mode = 0;
                /* DEBT(ORDER): Require spline->mode at this point to constrain instruction scheduling. */
                __asm__("" : : "m"(spline->mode));
                spline->center = flag;
            }
            break;
        case 1:
            /* DEBT(REG): MAKE_PATH selects $3 for register operand 1 at this call. */
            /* DEBT(REG): MAKE_PATH selects $2 for register operand 2 at this call. */
            /* DEBT(REG): MAKE_PATH selects $3 for register operand 3 at this call. */
            MAKE_PATH(2, -1, 1, "$3", "$2", "$3");
            mode = i;
            goto writeMode;
        case 2:
            /* DEBT(REG): MAKE_PATH selects $2 for register operand 1 at this call. */
            /* DEBT(REG): MAKE_PATH selects $3 for register operand 2 at this call. */
            /* DEBT(REG): MAKE_PATH selects $2 for register operand 3 at this call. */
            MAKE_PATH(0, 1, 0, "$2", "$3", "$2");
            {
                /* DEBT(REG): Keep mode in $3 for the update spline->mode = mode. */
                register int mode __asm__("$3") = i;
                /* DEBT(ORDER): Require mode at this point to constrain instruction scheduling. */
                __asm__("" : : "r"(mode));
                spline->center = 0;
                /* DEBT(ORDER): Require spline->center at this point to constrain instruction scheduling. */
                __asm__("" : : "m"(spline->center));
                spline->mode = mode;
            }
            break;
        default:
            /* DEBT(REG): MAKE_PATH selects $3 for register operand 1 at this call. */
            /* DEBT(REG): MAKE_PATH selects $2 for register operand 2 at this call. */
            /* DEBT(REG): MAKE_PATH selects $3 for register operand 3 at this call. */
            MAKE_PATH(0, -1, 0, "$3", "$2", "$3");
            mode = 2;
        writeMode:
            spline->center = 0;
            /* DEBT(ORDER): Require spline->center at this point to constrain instruction scheduling. */
            __asm__("" : : "m"(spline->center));
            spline->mode = mode;
            break;
        }
        /* DEBT(FAKE): COPY_POINT supplies the handwritten lq, sq sequence at this use. */
        COPY_POINT(path->spline.endCopy[0], endpoint);
        /* DEBT(FAKE): COPY_POINT supplies the handwritten lq, sq sequence at this use. */
        COPY_POINT(path->spline.endCopy[1], endpoint);
        currentMode = spline->mode;
        expectedMode = 2;
        /* DEBT(ORDER): Require currentMode, expectedMode at this point to constrain instruction scheduling. */
        __asm__("" : : "r"(currentMode), "r"(expectedMode));
        if (currentMode == expectedMode) {
            func_01B07758(path->sprite, shape, pathBase);
            record->scale = 0.5f;
            record->intensity = 64;
            record->color[0] = record->color[1] = record->color[2] = record->color[3] = 64;
        }
        spline->delay = delay;
        spline->frames = 50;
        threeQuarter = (void *)((u8 *)threeQuarter + sizeof(CurvedPath));
        end = (void *)((u8 *)end + sizeof(CurvedPath));
        middleOffset += sizeof(CurvedPath);
        task = func_01B05E50(func_01B01FF0);
        recordOffset += sizeof(CurvedPath);
        task->work = path;
        i++;
        func_01B06018(task);
        delay += 5;
    }
}
