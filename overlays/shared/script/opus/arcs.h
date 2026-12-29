#ifndef FFX_OPUS_ARCS_H
#define FFX_OPUS_ARCS_H

#include "lists_draw.h"
#include "ffx/types.h"

/* One arc of opus_arcs_draw. */
typedef struct OpusArc {
    float x;
    float y;
    float z;
    float scale;
    s16 phase;                  /* angle, 0x1000 = full turn */
    s16 phaseStep;
    s16 sweep;                  /* length of the arc as an angle */
    s16 lifetime;
    OppAnimColor color;
    u8 fadeIn;                  /* frames left of the fade in */
    u8 pad1D[3];
} OpusArc;

typedef struct OpusArcList {
    u32 count;
    u32 head;                   /* number of arcs emitted so far */
    u8 pad08[8];
    OpusArc arcs[1];
} OpusArcList;

ScriptSub *opus_no_get(OpusPool *pool, ScriptSub *sub, short id);
void *opus_local_get(ScriptThread *th, ScriptSub *sub);
void opus_rt_m_chara(ScriptThread *th, int chr, float scale, float *angles, float *position, int inBattle);
void opus_arc_emit(OpusArcList *list, ScriptSub *sub);
void opus_arcs_draw(void *work, ScriptSub *sub, ScriptThread *th, int paused);
void opus_subdiv_mesh_build(void *work, u8 *model, ScriptThread *th);
void opus_subdiv_mesh_draw(void *work, ScriptSub *sub, ScriptSub *other, ScriptThread *th, void *localMatrix, void *screenMatrix);
void opus_orbit_particles_draw(struct OpusOrbitPool *work, void *other_work, ScriptSub *sub, ScriptSub *other, ScriptThread *th, void *matrix, int paused);

#endif
