#ifndef FFX_09440_PATHS_H
#define FFX_09440_PATHS_H

#include "vu0.h"
#include "shared/battle/effect_types.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/particle/trail/animated_trail.h"
#include "shared/color/color_track.h"
#include "shared/sound/hit_sound.h"
#include "shared/draw/vu0_overlay.h"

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
    AnimatedTrail trail;        /* 0x260 */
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
    P8HitSound sakeSound;
    CurvedPath paths[4];
    float angle;
    int characterKey;
    int ready;
} EffectWork;

extern EffectWork *g_scene_work;
extern P8PppMgr g_particle_mgr;
P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, P8PObjFn);
void effect_screen_fade_gray_start(P8Fade *, float, float, int, int);
void banishing_blade_path_task(P8Task *);
extern void **particle_mgr_get_shape_anim(P8PppMgr *, int);
extern void vec3_add_rotated_offset(void *, void *, void *), effect_target_get_pos(int, void *, int);
extern void animated_trail_init(void *, void *, void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

#endif
