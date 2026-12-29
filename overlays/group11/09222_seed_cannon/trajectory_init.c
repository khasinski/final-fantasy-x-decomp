#include "ego_trw_gd_hit.h"
#include "shared/battle/effect_api.h"
#include "shared/ego/api.h"

typedef struct {
    float speedY;
    float pad04;
    float time;
    float distance;             /* on the ground */
    float pad10;
    float angle;
} Flight;

extern int ballistic_solve_time(int, float, float, float, float *);

void EgoTrwGdHit_init_base(register EgoTrwGdHitInit *args)
{
    EgoTrwGdHit *throw = args->obj;
    EgoVec *thrown = args->parent;
    u8 pad08[0x40];
    Flight flight;
    float way[4];
    int pad80;
    int i;

    (void)pad08;
    (void)pad80;

    EgoNode_attach(args);
    vu0_vec3_sub(way, args->target, &thrown->v);
    flight.distance = vu0_vec3_length_xz(way);
    flight.angle = -ego_vec_angle_xz(way);
    flight.speedY = 5.0f;

    for (i = 0; i < 32; i++) {
        if (ballistic_solve_time(args->pickLater, way[1], args->gravity, flight.speedY, &flight.time) != 0) {
            if (flight.time > args->minTime) {
                break;
            }
        }
        flight.speedY -= 0.5f;
    }

    if (i == 32) {
        flight.time = 1.0f;
    }

    *args->speed = flight.speedY;
    throw->base.v.x = way[0] / flight.time;
    throw->base.v.z = way[2] / flight.time;
    throw->base.v.y = flight.speedY;
    throw->flightTime = flight.time;
    throw->gravity = args->gravity;
    throw->bounceCount = 0;
    throw->ticks = 0;
    throw->arrived = 0;
    throw->ground = args->ground;
}
