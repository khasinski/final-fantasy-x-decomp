#include "trail_scene.h"
#include "vu0.h"

#include "ovl_resident.h"
extern s32 D_01B00B20[];
extern float D_01B00B38[];
extern void D_01B07978(P8PObj *);

extern s32 func_001C00A0(s32);
extern void func_01B080C8(void *, void *, void *);
extern void func_01B081D0(void *, void *, void *);

void func_01B02830(void) {
    TrailScene *s = D_01B0B398;
    P8PObj *w = &s->objects[16];
    P8Vec *dst;
    P8Vec *src;
    u8 *hi;

    func_01B07360(&D_01B0B2D0, w, 0x10, 0, 0, 0, 0.5f);
    dst = &w->trans;
    src = &s->origin;
    MMI_COPY_VEC_A3(dst, src);
    hi = (u8 *)s + 0x8000;
    *(w->rot.f + 1) = *(float *)(hi + (offsetof(TrailScene, yaw) - 0x8000));
    *(s32 *)(hi + (offsetof(TrailScene, bounce.mode) - 0x8000)) = 0;
}

void func_01B028B0(BounceFlight *arg0, float *arg1) {
    P8PObj *w;
    s32 idx;

    idx = func_001C00A0(func_01B04838(-1)) - 0x4029;
    w = &arg0->impact;
    func_01B07360(&D_01B0B2D0, w, D_01B00B20[idx], 0, 0, D_01B07978, D_01B00B38[idx]);
    MMI_COPY_VEC_A3(&w->trans, &arg0->motion.destination);
    *w->rot.f = arg1[0];
    *(w->rot.f + 1) = arg1[1];
    w->param.chr = func_01B04838(arg0->target);
}

void func_01B02970(P8Task *arg0) {
    float t;
    P9Vec prev;
    BounceFlight *obj;
    TrailScene *s;
    BounceGroup *sub;
    P9Vec *pos;
    P9Vec *vel;
    float floorY;
    float a;
    s32 alpha;

    obj = arg0->arg.work;
    s = D_01B0B398;
    sub = &s->bounce;

    if (obj->remaining > 0 && func_00116068() != 0) {
        obj->remaining--;
    }

    pos = &obj->position;
    MMI_COPY_VEC_A3(&prev, pos);

    vel = &obj->velocity;
    obj->velocity.y += 0.4f;
    __asm__ volatile("lqc2     $vf1, 0(%0)\n"
                     "lqc2     $vf2, 0(%1)\n"
                     "vadd.xyz $vf1, $vf1, $vf2\n"
                     "sqc2     $vf1, 0(%0)"
                     :
                     : "r"(pos), "r"(vel)
                     : "memory");

    floorY = s->origin.v.y - 2.0f;
    if (obj->position.y >= floorY) {
        float len;

        obj->motion.rebound.y = obj->velocity.y * -0.75f;
        obj->motion.rebound.x = obj->velocity.x * 0.95f;
        obj->motion.rebound.z = obj->velocity.z * 0.95f;
        if (obj->motion.rebound.y > 0.0f) {
            obj->motion.rebound.y = 0.0f;
        }
        if (obj->direction.x < 0.0f) {
            if (obj->motion.rebound.x < 0.0f) {
                obj->motion.rebound.x = 0.0f;
            }
        } else {
            if (obj->motion.rebound.x >= 0.0f) {
                obj->motion.rebound.x = 0.0f;
            }
        }
        if (obj->direction.z < 0.0f) {
            if (obj->motion.rebound.z < 0.0f) {
                obj->motion.rebound.z = 0.0f;
            }
        } else {
            if (obj->motion.rebound.z >= 0.0f) {
                obj->motion.rebound.z = 0.0f;
            }
        }

        MMI_COPY_VEC_A3(vel, &obj->motion.rebound);

        if (obj->motion.rebound.y > 0.0f) {
            t = obj->position.y - floorY;
            t /= obj->position.y - prev.y;
            obj->position.x = prev.x + (obj->position.x - prev.x) * t;
            obj->position.z = prev.z + (obj->position.z - prev.z) * t;
        }
        obj->position.y = floorY;

        __asm__ volatile("lqc2     $vf1, 0(%1)\n"
                         "vmul.xyz $vf1, $vf1, $vf1\n"
                         "vaddy.x  $vf1, $vf1, $vf1\n"
                         "vaddz.x  $vf1, $vf1, $vf1\n"
                         "vsqrt    Q, $vf1x\n"
                         "vwaitq\n"
                         "vaddq.x  $vf1, $vf0, Q\n"
                         "qmfc2    $7, $vf1\n"
                         "mtc1     $7, %0"
                         : "=f"(len)
                         : "r"(vel)
                         : "$7", "memory");

        {
            t = len / obj->motion.rebound.w;
            obj->angularVelocity.x *= t;
            obj->angularVelocity.y *= t;
        }
    }

    {
        float d = obj->angularVelocity.x;
        float *p = &obj->angles.x;
        a = *p + d;
        if (a > 3.1415927f) {
            a -= 6.2831855f;
        } else if (a < -3.1415927f) {
            a += 6.2831855f;
        }
        *p = a;
    }

    {
        float d = obj->angularVelocity.z;
        float *p = &obj->angles.y;
        a = *p + d;
        if (a > 3.1415927f) {
            a -= 6.2831855f;
        } else if (a < -3.1415927f) {
            a += 6.2831855f;
        }
        *p = a;
    }

    alpha = 0x80;
    if (obj->remaining < 20) {
        alpha = (obj->remaining * 0x80) / 20;
    }
    func_01B04478(&obj->angles.x, &pos->x, alpha);

    if (obj->remaining <= 0) {
        sub->completed++;
        func_01B07080(arg0);
    }
}

void func_01B02CD0(P8Task *arg0) {
    P9Vec pos;
    P9Vec rot;
    P9Vec zero;
    BounceFlight *obj;
    TrailScene *s;
    BounceGroup *sub;
    P9Vec *v270;
    P9Vec *v260;
    P9Vec *anglesPtr;
    float t;
    s32 i;

    obj = arg0->arg.work;
    s = D_01B0B398;
    sub = &s->bounce;

    if (obj->remaining > 0 && func_00116068() != 0) {
        obj->remaining--;
    }

    v270 = &obj->motion.destination;
    anglesPtr = &obj->angles;
    v260 = &obj->position;
    {
        float *dst = &pos.x;
        float *p1 = &v260->x;
        float *p0 = &v270->x;
        t = (float)obj->remaining / (float)obj->duration;
        for (i = 0; i < 3; i++) {
            *dst++ = *p0++ * (1.0f - t) + *p1++ * t;
        }
    }
    pos.w = 1.0f;

    func_01B04478(&anglesPtr->x, &pos.x, 0x80);

    if (obj->remaining <= 0) {
        float len;

        func_01B028B0(obj, &anglesPtr->x);
        MMI_COPY_VEC_A3(v260, &pos);

        zero.x = 0.0f;
        zero.y = 0.0f;
        zero.z = 0.0f;
        zero.w = 1.0f;
        MMI_COPY_VEC_A3(&obj->velocity, &zero);

        pos.x = func_002B3DB0(1.0f);
        pos.y = -(func_002B3DB0(1.0f) + 3.0f);
        t = func_002B3DB0(0.2f) + 0.1f;
        if (t < 0.05f && t > -0.05f) {
            t = 0.1f;
        }
        {
            float pz = t * 6.0f;
            pos.z = -pz;
        }
        pos.w = 1.0f;
        func_01B081D0(anglesPtr, &obj->velocity, &pos);
        func_01B080C8(&rot, &zero, &pos);

        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = -0.7f;
        pos.w = 1.0f;
        MMI_COPY_VEC_A3(&obj->direction, &zero);
        func_01B081D0(&rot, &obj->direction, &pos);

        MMI_COPY_VEC_A3(v270, &obj->velocity);

        __asm__ volatile("lqc2     $vf1, 0(%1)\n"
                         "vmul.xyz $vf1, $vf1, $vf1\n"
                         "vaddy.x  $vf1, $vf1, $vf1\n"
                         "vaddz.x  $vf1, $vf1, $vf1\n"
                         "vsqrt    Q, $vf1x\n"
                         "vwaitq\n"
                         "vaddq.x  $vf1, $vf0, Q\n"
                         "qmfc2    $7, $vf1\n"
                         "mtc1     $7, %0"
                         : "=f"(len)
                         : "r"(&obj->velocity)
                         : "$7", "memory");
        obj->motion.rebound.w = len;

        obj->angularVelocity.x = (func_002B3DB0(0.1f) + 0.05f) * 3.1415927f;
        obj->angularVelocity.y = -(func_002B3DF8(0.1f) + 0.05f) * 3.1415927f;
        obj->angularVelocity.z = 0.0f;
        obj->remaining = 0x28;

        if (sub->mode == 1) {
            TrailFlash *flash = &s->flash;
            flash->drawArgs[0] = 0x48;
            flash->startColor.rgba[3] = 0x80;
            flash->startColor.rgba[2] = 0x80;
            flash->startColor.rgba[1] = 0x80;
            flash->startColor.rgba[0] = 0x80;
            flash->endColor.rgba[0] = 0x80;
            flash->endColor.rgba[1] = 0x80;
            flash->endColor.rgba[2] = 0x80;
            flash->endColor.rgba[3] = 0;
            flash->delay = 0;
            flash->drawArgs[1] = 0;
            func_01B0AAC8(flash, 0x14);
        }

        arg0->top->fn = func_01B02970;
    }
}
