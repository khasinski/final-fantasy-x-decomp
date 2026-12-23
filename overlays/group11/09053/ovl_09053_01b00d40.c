#include "rotating_beam.h"
#include "vu0.h"

#include "ovl_resident.h"
extern float D_01B00558[];
struct Oef2Hdr;
extern struct Oef2Hdr D_01B0B670;

float vec3_distance(void *a0, void *a1);
void mtx_rot_zxy(void *a0, void *a1);
void shape_player_init(ShapePlayer *, ShapeAnimation *);
void animated_trail_init(AnimatedTrail *, ShapeAnimation *, float *);

void lancet_beam_init(float *a0, void *a1, void *a2)
{
    Beam *beam = D_01B05B58;
    BeamSegment *segment;
    ShapeAnimation *segmentData = op_oef2_a_get(&D_01B0B670, 9, 0);
    ShapeAnimation *trailData = op_oef2_a_get(&D_01B0B670, 9, 1);
    int i;

    segment = beam->segments;
    for (i = 0; i < 4; segment++, i++) {
        float *position = segment->position;
        AnimatedTrail *trail = &segment->trail;
        shape_player_init(&segment->player, segmentData);
        MMI_COPY_VEC_A3(position, a0);
        segment->color.rgba[0] = 0x80;
        segment->color.rgba[1] = 0x80;
        segment->color.rgba[2] = 0x80;
        segment->color.rgba[3] = 0x80;
        segment->scale = 0.2f;
        animated_trail_init(trail, trailData, a0);
        trail->startColor.rgba[0] = 0x96;
        trail->startColor.rgba[1] = 0x78;
        trail->startColor.rgba[2] = 0x50;
        trail->startColor.rgba[3] = 0x30;
        trail->endColor.rgba[0] = 0x78;
        trail->endColor.rgba[1] = 0x3C;
        trail->endColor.rgba[2] = 0x64;
        trail->endColor.rgba[3] = 0x08;
        trail->spacing = 0.55f;
        trail->steps = 0x46;
        segment->angle = D_01B00558[i];
    }

    sceVu0UnitMatrix(beam->transform);
    mtx_rot_zxy(beam->transform, a2);
    MMI_COPY_VEC_A3(beam->origin, a0);
    beam->start[0] = 0.0f;
    beam->start[1] = 0.0f;
    beam->start[2] = 0.0f;
    beam->start[3] = 1.0f;
    beam->end[0] = 0.0f;
    beam->end[1] = 0.0f;
    beam->end[2] = vec3_distance(a0, a1);
    beam->end[3] = 1.0f;
    beam->unkA30 = 0;
    beam->unkA34 = 0;
    beam->timer = 0x14;
}
