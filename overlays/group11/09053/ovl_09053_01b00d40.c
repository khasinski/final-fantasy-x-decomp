#include "rotating_beam.h"
#include "vu0.h"

#include "ovl_resident.h"
extern float D_01B00558[];
extern u8 D_01B0B670[];

float func_01B04FE0(void *a0, void *a1);
void func_01B05060(void *a0, void *a1);
void func_01B054D0(ShapePlayer *, ShapeAnimation *);
void func_01B056B0(AnimatedTrail *, ShapeAnimation *, float *);

void func_01B00D40(float *a0, void *a1, void *a2)
{
    Beam *beam = D_01B05B58;
    BeamSegment *segment;
    ShapeAnimation *segmentData = func_002B49A0(D_01B0B670, 9, 0);
    ShapeAnimation *trailData = func_002B49A0(D_01B0B670, 9, 1);
    int i;

    segment = beam->segments;
    for (i = 0; i < 4; segment++, i++) {
        float *position = segment->position;
        AnimatedTrail *trail = &segment->trail;
        func_01B054D0(&segment->player, segmentData);
        MMI_COPY_LQ_A3(position, a0);
        MMI_COPY_SQ_A3(position);
        segment->color.rgba[0] = 0x80;
        segment->color.rgba[1] = 0x80;
        segment->color.rgba[2] = 0x80;
        segment->color.rgba[3] = 0x80;
        segment->scale = 0.2f;
        func_01B056B0(trail, trailData, a0);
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

    func_002DD128(beam->transform);
    func_01B05060(beam->transform, a2);
    MMI_COPY_LQ_A3(beam->origin, a0);
    MMI_COPY_SQ_A3(beam->origin);
    beam->start[0] = 0.0f;
    beam->start[1] = 0.0f;
    beam->start[2] = 0.0f;
    beam->start[3] = 1.0f;
    beam->end[0] = 0.0f;
    beam->end[1] = 0.0f;
    beam->end[2] = func_01B04FE0(a0, a1);
    beam->end[3] = 1.0f;
    beam->unkA30 = 0;
    beam->unkA34 = 0;
    beam->timer = 0x14;
}
