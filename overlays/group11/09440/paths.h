#ifndef FFX_09440_PATHS_H
#define FFX_09440_PATHS_H

#include "vu0.h"
#include "p8_types.h"
#include "p8_effects.h"
#include "color_track.h"
#include "vu0_overlay.h"

typedef float Vec[4];

/* INLINE_ASM: The EE copies one aligned XYZW point through a3 in both path builders.
 * DEBT(FAKE): Keep the handwritten lq/sq pair together. Separate loads and stores
 * change address scheduling at the control points. */
static __inline__ void copyPathPoint(Vec dst, const Vec src)
{
    MMI_COPY_VEC_A3(dst, src);
}

static __inline__ void vec_sub(float *out, float *a, float *b)
{
    OVL_SUB_XYZ(out, a, b);
}

static __inline__ void vec_scale(float *v, float scale)
{
    OVL_SCALE_XYZ_INPLACE(v, scale);
}

static __inline__ void vec_add(float *out, float *a, float *b)
{
    VU0_ADD_XYZ(out, a, b);
}

/* out = start + (end - start) * t. A macro, because an inline function would copy each address into
 * a variable of its own. The names of the four helpers are guessed. */
#define path_lerp(out, start, end, t) \
    { \
        vec_sub(out, end, start); \
        vec_scale(out, t); \
        vec_add(out, out, start); \
    }

typedef struct {
    Vec control[5];
    Vec endCopy[2];
    u8 pad70[0x20];
    int delay, frames, mode, center;
} PathSpline;

typedef struct {
    P8PObj moving, impact;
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
    P8PObj objects[10];
    Vec origin;
    u8 padBF0[0x10];
    ColorTrack flash;           /* 0xC00 */
    u8 padCA0[0x180];
    P8Fade tracks[3];
    u8 padEE0[0x60];
    u8 attachment[0x40];
    CurvedPath paths[4];
    float angle;
    int characterKey;
    int ready;
} EffectWork;

typedef struct {
    u8 pad00[0x14];
    CurvedPath *work;
} PathTask;

extern EffectWork *g_scene_work;
extern P8PppMgr g_particle_mgr;
void particle_mgr_start(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
void effect_screen_fade_gray_start(P8Fade *, float, float, int, int);
void banishing_blade_path_task(PathTask *);
extern void **particle_mgr_get_shape_anim(P8PppMgr *, int);
extern void vec3_add_rotated_offset(void *, void *, void *), effect_target_get_pos(int, void *, int);
extern void animated_trail_init(void *, void *, void *);
extern PathTask *effect_task_alloc(void (*)(PathTask *));
extern void effect_task_enqueue(PathTask *);

#endif
