#include "bounce_particle.h"
#include "p8_character_path.h"
#include "common.h"
#include "shape_particle.h"
#include "vu0.h"

#include "ovl_resident.h"
static inline void copy_vec(void *dst, void *src)
{
    /* DEBT(ORDER): Keep lq/sq split so ee-gcc keeps the 240-byte frame and $f20-$f23 saves (merging shifts to $f21-$f24 and a 256B frame). */
    MMI_COPY_LQ_A3(dst, src);
    MMI_COPY_SQ_A3(dst);
}

struct Oef2Hdr;
extern struct Oef2Hdr g_effect_oef2_data;

extern int MsGetChrDir(s32, void *);
extern ShapeParticle *simple_particle_pool_alloc(void);
extern BounceParticle *bounce_particle_pool_alloc(void);
extern void vec3_add_rotated_offset(void *, void *, void *);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);

void thwack_path_debris_cb(P8CharacterPath *arg)
{
    float v00[4];
    float v10[4];
    float v20[4];
    float v30[4];
    s32 i;
    float ang;
    float f10;

    if (arg->remaining >= 19) {
        return;
    }

    MsGetChrPos(arg->characterId, v00);
    v30[0] = 0.0f;
    v30[2] = 0.0f;
    MsGetChrDir(arg->characterId, &v30[1]);
    ang = 4.712389f - v30[1];
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    v30[1] = ang;

    for (i = 0; i < 3; i++) {
        ShapeParticle *p = simple_particle_pool_alloc();
        if (p == 0) {
            return;
        }
        v20[0] = op_random(25.0f);
        v20[1] = 0.0f;
        v20[2] = op_random(5.0f);
        copy_vec(v10, v00);
        vec3_add_rotated_offset(v30, v10, v20);
        shape_player_init(&p->animation, op_oef2_a_get(&g_effect_oef2_data, 9, 0));
        p->position[0] = v10[0];
        p->position[1] = v00[1] - 4.0f;
        p->position[2] = v10[2];
        p->position[3] = 1.0f;
        p->velocity[0] = 0.0f;
        p->velocity[2] = 0.0f;
        p->velocity[1] = -0.2f;
        p->angle = op_random(3.1415927f);
        p->scale = (op_random_p(0.4f) + 1.0f) * 0.6f;
        p->life = 12;
        p->colorDuration = 8;
        p->colorFrame = -4;
        p->startColor.rgba[3] = 0x40;
        p->endColor.rgba[3] = 0;
    }

    {
        float f1 = 1.0f;
        float f2;
        /* DEBT(REG): Keep the frame count in s5 across allocator calls. */
        register s32 six __asm__("$21");
        i = 0;
        f2 = 2.0f;
        /* DEBT(ORDER): Keep floating constants live across the burst loop. */
        __asm__ volatile("" : "+f"(f2));
        six = 6;
        do {
            BounceParticle *p = bounce_particle_pool_alloc();
            if (p == 0) {
                return;
            }
            f10 = 10.0f;
            v20[0] = op_random(20.0f);
            v20[1] = 0.0f;
            v20[2] = op_random(5.0f) - f10;
            copy_vec(v10, v00);
            vec3_add_rotated_offset(v30, v10, v20);
            i++;
            shape_player_init(&p->animation, op_oef2_a_get(&g_effect_oef2_data, 9, 1));
            p->pos.x = v10[0];
            p->update = 0;
            p->pos.y = v00[1] - 4.0f;
            p->pos.z = v10[2];
            p->pos.w = f1;
            p->vx = op_random(f2);
            p->vy = -5.0f;
            p->vz = op_random(f2);
            p->fallSpeed = 0.0f;
            p->gravity = f1;
            p->gravityFactor = f1;
            p->floorY = v00[1];
            p->angle = op_random(3.1415927f);
            p->angularVelocity = 0.0f;
            p->scale = (op_random_p(0.4f) + f1) * 0.006f;
            p->life = six;
            p->colorDuration = six;
            p->colorFrame = 0;
            p->endColor.rgba[3] = 0;
        } while (i < 4);

        {
            float f2_b = f2;
            float f1_b = 1.0f;
            /* DEBT(REG): Preserve the loop constant across random number calls. */
            register float f10_b __asm__("$f21") = f10;
            /* DEBT(REG): Keep the frame count in s5 across allocator calls. */
            /* DEBT(ORDER): Keep floating constants live across the burst loop. */
            __asm__("" : "+f"(f2_b), "+r"(i) : "f"(f1_b));
            i = 0;
            six = 6;
            do {
                ShapeParticle *p = simple_particle_pool_alloc();
                if (p == 0) {
                    return;
                }
                v20[0] = op_random(20.0f);
                v20[1] = 0.0f;
                v20[2] = op_random(5.0f) - f10_b;
                copy_vec(v10, v00);
                vec3_add_rotated_offset(v30, v10, v20);
                i++;
                shape_player_init(&p->animation, op_oef2_a_get(&g_effect_oef2_data, 9, 2));
                {
                    float x10 = v10[0];
                    float f4 = 4.0f;
                    /* DEBT(ORDER): Delay the constant until the particle allocation. */
                    __asm__("" : "+f"(f4), "+f"(x10) : "f"(f10));
                    p->position[0] = x10;
                    p->position[1] = v00[1] - f4;
                }
                p->position[2] = v10[2];
                p->position[3] = f1_b;
                p->velocity[0] = op_random(f2_b);
                p->velocity[1] = -2.0f;
                p->velocity[2] = op_random(f2_b);
                p->angle = op_random(3.1415927f);
                p->scale = (op_random_p(0.4f) + f1_b) * 0.05f;
                p->life = six;
                p->colorDuration = six;
                p->colorFrame = 0;
                p->endColor.rgba[3] = 0;
            } while (i < 3);
        }
    }
}
