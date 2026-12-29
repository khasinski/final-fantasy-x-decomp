#include "character_overlay.h"
#include "shared/character/chr_vu0.h"
#include "shared/ego/node/short_visit.h"

#include "shared/battle/resident_api.h"

typedef struct {
    unsigned long a, b;
} VecCopy;

typedef union {
    VecCopy copy;
    float values[4];
} Vec;

extern unsigned long g_GsEnvZbufEntry;
extern float g_ego_world_screen_mtx[4][4];  /* camera matrix */
extern VecCopy g_vec4_ones;

extern void Sg_LightGetDir(s32, float *);
extern void Sg_LightGetColor(s32, float *);
extern float Ch_GetDataScale(Chr *);
extern void Ch_TextureLoadImage(Chr *, int);
extern void Ch_TextureLoadClut(Chr *, int);

extern void EgoChrOvr_draw_mdc(ChrDrawCtx *);

/* Vector helpers; each returns the vector that was written. */
static __inline__ float *vec_normalize(float *v)
{
    sceVu0Normalize(v, v);
    return v;
}

static __inline__ float *vec_scale(float *v, float factor)
{
    sceVu0ScaleVector(v, v, factor);
    return v;
}

static __inline__ float *vec_transform(float *v, float (*matrix)[4])
{
    sceVu0ApplyMatrix(v, matrix, v);
    return v;
}

static __inline__ float *light_get_color(int index, float *color)
{
    Sg_LightGetColor(index, color);
    return color;
}

static __inline__ float *light_get_dir(int index, float *direction)
{
    Sg_LightGetDir(index, direction);
    direction[3] = 0.0f;
    return direction;
}

/* Visit method: draws the model of the character once more with the texture that fades in from `height` on. */
void EgoChrOvr_visit(EgoShortVisit *visit)
{
    float matrix[4][4];
    float unused[4]; /* DEBT(PADDING): the original reserves it and never uses it */
    ChrDrawCtx ctx;
    float lightColors[4][4];
    float lightDirections[3][4];
    Vec color;
    Vec scale;
    EgoChrOvr *ovr;
    float dataScale;

    EgoVisitShortChildren(visit);
    if ((visit->done & 1) == 0) {
        return;
    }

    ovr = (EgoChrOvr *)visit->cur;
    if (ovr->delay-- > 0) {
        return;
    }
    if ((ovr->flags & CHR_OVR_ENABLED) == 0) {
        return;
    }
    if (ovr->model == 0) {
        return;
    }

    color.copy = g_vec4_ones;
    scale.copy = g_vec4_ones;

    if (ovr->flags & CHR_OVR_LOAD_TEXTURE) {
        Ch_TextureLoadImage(((EgoChr *)ovr->source)->chr, -1);
        Ch_TextureLoadClut(((EgoChr *)ovr->source)->chr, -1);
    }

    light_get_color(0, lightColors[0]);
    light_get_color(1, lightColors[1]);
    light_get_color(2, lightColors[2]);
    light_get_color(3, lightColors[3]);
    light_get_dir(0, lightDirections[0]);
    light_get_dir(1, lightDirections[1]);
    light_get_dir(2, lightDirections[2]);

    /* Light directions in the space of the model. */
    sceVu0InversMatrix(matrix, ovr->transform->worldMatrix);
    vec_scale(vec_normalize(matrix[0]), -1.0f);
    vec_scale(vec_normalize(matrix[1]), -1.0f);
    vec_scale(vec_normalize(matrix[2]), -1.0f);
    vec_transform(lightDirections[0], matrix);
    vec_transform(lightDirections[1], matrix);
    vec_transform(lightDirections[2], matrix);

    sceVu0MulMatrix(matrix, g_ego_world_screen_mtx, ovr->transform->worldMatrix);

    dataScale = Ch_GetDataScale(((EgoChr *)ovr->source)->chr);
    scale.values[3] = dataScale;

    ctx.tex0 = *(unsigned long *)ovr->tex0;
    ctx.payload = (ChrPayload *)ovr->model;
    ctx.zbuf = g_GsEnvZbufEntry;
    ctx.color = &color;
    ctx.fogEdgeY = ovr->height * dataScale * 10.0f;
    ctx.scale = &scale;
    ctx.light_colors = lightColors;
    ctx.light_directions = lightDirections;
    ctx.matrix = matrix;
    ctx.fogFullY = ctx.fogEdgeY + ovr->blend * dataScale * 10.0f;
    EgoChrOvr_draw_mdc(&ctx);
    if (ovr->flags & CHR_OVR_DONE) {
        ego_node_detach(&ovr->node);
        ego_chr_ovr_cleanup(ovr);
    }
}
