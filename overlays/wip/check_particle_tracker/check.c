/* Native contract check for both matched path samplers. Build from the root with
 * cc -Iinclude -Ioverlays overlays/wip/check_particle_tracker/check.c \
 * overlays/group11/09199/ovl_09199_01b0f768.c overlays/group11/09622/ovl_09622_01b0d668.c */
#include <assert.h>
#include <stdlib.h>
#include "particle_tracker.h"

void func_01B0F768(ParticlePositionQuery *);
void ovl_09622_d668(ParticlePositionQuery *);

static void check(void (*sample)(ParticlePositionQuery *))
{
    ParticlePathTiming timing = {0};
    ParticleNode particle = {0};
    float position[4] = {19, 20, 21, 22};
    ParticlePositionQuery query = {&particle, position, 0, 37};
    ParticlePath *path = calloc(1, sizeof(*path) + 3 * sizeof(path->samples[0]));
    static const float times[] = {0, 1.99f, 2, 3.99f, 4, 20};
    static const int indices[] = {0, 0, 1, 1, 2, 2};
    int i, j;
    assert(path);
    particle.p40 = &timing;
    timing.samplePeriod = 2;
    sample(&query);
    assert(query.atEnd == 37);
    for (j = 0; j < 4; ++j)
        assert(position[j] == 19 + j);

    particle.pathState.path = path;
    path->lastSample = 2;
    for (i = 0; i < 3; ++i)
        for (j = 0; j < 12; ++j)
            path->samples[i][j] = 100 * i + j;
    for (i = 0; i < 6; ++i) {
        query.sampleTime = times[i];
        query.atEnd = 37;
        sample(&query);
        assert(query.atEnd == (indices[i] == 2));
        for (j = 0; j < 3; ++j)
            assert(position[j] == 100 * indices[i] + j);
        assert(position[3] == 22);
    }
    free(path);
}

int main(void)
{
    check(func_01B0F768);
    check(ovl_09622_d668);
    return 0;
}
