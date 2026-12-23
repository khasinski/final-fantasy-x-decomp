#include "controller.h"

#include "ovl_resident.h"
#include "../../types/CallMsg.h"
#include "externs.h"

extern int D_01B00908;
extern u8 D_01B00AC0[];
extern u8 D_01B00D60[];
extern u8 D_01B06BF0[];
extern u8 D_01B071A0[];
extern u8 D_01B08100[];
typedef struct {
    EgoVec position;
    u8 pad30[4];
    float f34;
    u32 flags;
} MotionNode_09657;

extern MotionNode_09657 D_01B052D0;
extern u8 D_01B05310[];
extern SceneTranslation D_01B071F0[2];
extern u8 D_01B07350[];
extern EgoVec D_01B07440;
extern EgoIVec D_01B077A0;
extern u8 D_01B07FB0[];

extern u8 D_01B07350_b[];
extern u8 D_01B07350_c[];
extern u8 D_01B07770_b[];
extern u8 D_01B07770_c[];
extern u8 D_01B07FB0_b[];
extern u8 D_01B07FB0_c[];
extern u8 D_01B077A0_b[];
extern u8 D_01B077A0_c[];
extern u8 D_01B05450_b[];
extern u8 D_01B05450_c[];
extern u8 D_01B071A0_b[];
extern u8 D_01B08100_d[];
extern float D_01B1B3F8;


extern void EgoGrpPos_init(void *);
extern void EgoTgts_init_special_center(void *);
extern void EgoCam_set_eye_src(void *);
extern void EgoCam_set_target_src(void *);
extern void EgoCam_set_target_damp(void *);
extern void EgoCam_set_eye_damp(void *);
extern void EgoCam_set_roll(void *);
extern void EgoCam_set_screen_offset(void *);
extern void EgoCam_start_depth_ramp(void *);
extern void EgoCam_init(void *);
extern void func_01B0E2D8(void *);
extern void EgoNode_detach(void *);
extern void func_01B10C68(void *);
extern void func_01B10D80(void *);
extern void func_01B10DF0(void *);
extern void func_01B13B90(void *);
extern void EgoBgVal_start_fade(void *);
extern void func_01B14848(void *);
extern void func_01B14D18(void *);
extern void func_01B153B0(void *);
extern void func_01B16068(void *);

void thors_hammer_uw_camera_task(ControllerTask *a0)
{
    register union { int i; u8 *p; } r2_2_1 __asm__("$2"); /* DEBT(TYPE): unpinned u8* in case 700 changes regalloc on pinned $2 */
    register float r2_f0_1 __asm__("$f0"); /* DEBT(REG): keeps float store temps in $f0 across case 410/700 */
    register u8 *r2_3_1 __asm__("$3"); /* DEBT(REG): keeps pointer temps in v1 across case 410/700 */
    register u8 *r2_6_1 __asm__("$6"); /* DEBT(REG): keeps address temps in a2 across case 410/700 */
    register u8 *r2_5_1 __asm__("$5"); /* DEBT(REG): keeps address temps in a1 across case 410 */
    register void *r2_4_1 __asm__("$4"); /* DEBT(REG): keeps call arg/address temps in a0 across case 410/400/700 */
    struct {
        float mtx[16];
        float vec[4];
        u8 pad50[0x20];
        union {
            CallMsg m0;
            struct {
                u8 pad[0x10];
                CallMsg m1;
            } s;
            u8 pad_all[0x30];
        } u;
        int count;
        void *m2;
        void *m3;
        void *m4;
    } frame;
    SceneTranslation *first = &D_01B071F0[0];
    EgoChr *actor = &D_01B070B0;
    EgoVec *position = &D_01B07440;
    ModelLight *light = &D_01B06D50;
    u8 *camera = D_01B05310;
    MotionNode_09657 *motion = &D_01B052D0;
    TargetGroup *group = &D_01B05450;
    SceneController *obj = a0->obj;
    SceneTranslation *second = &D_01B071F0[1];
    u8 *p7770 = D_01B07770;

    switch (obj->state) {
    case 0:
        obj->state = 1;
        break;
    case 1:
        break;
    case 410: {
        u8 *p;
        int i;
        int j;
        int n;

        {
            CallMsg *m;
            float f20;
            float f21;
            u8 *c_r2;
            {
                u8 *v1 = (u8 *)0x01B00000;
                void *arg0;
                __asm__("" : "+r"(v1)); /* DEBT(ORDER): prevents folding 0x01B00000+0x908 so CSE does not hoist D_01B00908 */
                c_r2 = (u8 *)0x01B00000;
                m = &frame.u.m0;
                __asm__ volatile("" : "+r"(c_r2), "+r"(m)); /* DEBT(ORDER): keeps lui s2,0x1b0 and addiu s0,sp,112 ordered before +0xD20 */
                c_r2 = c_r2 + 0xD20;
                __asm__(""); /* DEBT(ORDER): keeps addiu s2,3360 before lw v0,2312(v1) */
                r2_2_1.i = *(int *)(v1 + 0x908);
                arg0 = m;
                m->p[1] = c_r2;
                frame.u.m0.p[0] = actor;
                frame.u.m0.w[2] = r2_2_1.i;
                frame.u.m0.b[12] = 0;
                func_01B10DF0(arg0);
            }

            f20 = 1.0f;
            f21 = -40.0f;
            thors_hammer_uw_caster_start(&D_01B09BE8, actor);

            {
                r2_4_1 = D_01B07350;
                frame.u.m0.p[0] = r2_4_1;
                r2_4_1 = (u8 *)m;
                __asm__(""); /* DEBT(ORDER): orders move a0,s0 before sw s2,4(s0) */
                m->p[1] = c_r2;
                func_01B14848(r2_4_1);
            }

            {
                /* Position vector of D_01B07350 relative to the cached node address. */
                EgoFloat4 *v0 = (EgoFloat4 *)((u8 *)position - 0xD0);
                frame.u.m0.p[0] = actor;
                __asm__(""); /* DEBT(ORDER): orders sw s3,112(sp) before move a0,s0 */
                r2_4_1 = (u8 *)m;
                __asm__(""); /* DEBT(ORDER): orders move a0,s0 before sw v0,116(sp) */
                frame.u.m0.p[1] = v0;
                func_01B10C68(r2_4_1);
            }

            {
                r2_5_1 = D_01B07350_b;
                r2_6_1 = D_01B07770_b;
                __asm__("" :  : "r"(r2_6_1)); /* DEBT(ORDER): keeps D_01B07770_b load live in a2 before f20 store */
                ((EgoVec *)r2_5_1)->v.w = f20;
                frame.u.m0.p[0] = r2_6_1;
                m->p[1] = c_r2;
                func_01B153B0(m);
            }

            frame.u.m0.p[0] = actor;
            frame.u.m0.p[1] = p7770 + 0x20;
            func_01B10D80(m);

            {
                u8 *c_r3;
                {
                    CallMsg *m1;
                    r2_4_1 = D_01B07350_c;
                    r2_5_1 = D_01B07FB0_c;
                    r2_3_1 = (u8 *)0x01B00000;
                    __asm__("" : "+r"(r2_3_1) : "r"(r2_5_1)); /* DEBT(ORDER): splits D_01B00AC0 lui/addiu around sw a0,140(sp) */
                    frame.u.s.m1.p[3] = r2_4_1;
                    __asm__(""); /* DEBT(ORDER): orders sw a0,140(sp) before addiu v0,sp,128 */
                    m1 = &frame.u.s.m1;
                    frame.u.s.m1.p[0] = r2_5_1;
                    r2_3_1 += 0xAC0;
                    m1->p[2] = r2_3_1;
                    r2_6_1 = D_01B07770_c;
                    c_r3 = D_01B00A60;
                    frame.u.s.m1.p[4] = r2_6_1;
                    r2_4_1 = (u8 *)m1;
                    m1->p[1] = c_r2;
                    m1->p[5] = c_r3;
                    func_01B16068(r2_4_1);
                }

            frame.u.m0.p[0] = light;
            m->p[1] = D_01B00D60;
            func_01B13B90(m);

            {
                float fhalf = 0.5f;
                r2_4_1 = m;
                frame.u.m0.p[0] = light;
                light->factors[3] = fhalf;
                light->factors[2] = fhalf;
                light->factors[1] = fhalf;
                light->factors[0] = fhalf;
                light->color[2] = fhalf;
                light->color[1] = fhalf;
                light->color[0] = fhalf;
                frame.u.m0.p[1] = 0;
                m->f[2] = f20;
                EgoBgVal_start_fade(r2_4_1);
            }

            {
                u8 *c_r1;
                {
                    u8 *ta0;
                    r2_4_1 = D_01B05450_b;
                    r2_2_1.i = D_01B00908;
                    c_r1 = D_01B00D00;
                    frame.u.m0.p[0] = r2_4_1;
                    m->p[1] = c_r1;
                    ta0 = (u8 *)m;
                    frame.u.m0.w[2] = r2_2_1.i;
                    frame.u.m0.w[3] = 0;
                    frame.u.m0.b[16] = 0;
                    EgoTgts_init_special_center(ta0);
                }

                {
                    r2_5_1 = D_01B06E10;
                    r2_6_1 = D_01B05450_c;
                    frame.u.m0.p[0] = r2_5_1;
                    m->p[1] = c_r2;
                    frame.u.m0.p[2] = r2_6_1;
                    EgoGrpPos_init(m);
                }

                {
                    u8 *tv0 = D_01B06BF0;
                    u8 *tv1 = D_01B071A0;
                    m->p[1] = c_r1;
                    r2_4_1 = m;
                    __asm__("" : "+r"(r2_4_1)); /* DEBT(ORDER): keeps move a0,s0 before D_01B06BF0/D_01B071A0 stores */
                    frame.u.m0.p[2] = tv0;
                    frame.u.m0.p[0] = tv1;
                    func_01B14D18(r2_4_1);
                }
            }

            {
                r2_5_1 = D_01B071A0_b;
                ((SceneTranslation *)r2_5_1)->translation[0] = -0.55f;
                ((SceneTranslation *)r2_5_1)->translation[1] = 15.0f;
                ((SceneTranslation *)r2_5_1)->translation[2] = -0.1f;
                frame.u.m0.p[0] = position;
                m->p[1] = c_r2;
                func_01B14848(m);
            }

            {
                float fx = -10.0f;
                float fz = D_01B1B3F8;
                r2_6_1 = (u8 *)&D_01B077A0;
                r2_f0_1 = -18.0f;
                position->v.x = fx;
                position->v.y = r2_f0_1;
                position->v.z = fz;
                position->v.w = f20;
                frame.u.m0.p[0] = r2_6_1;
                m->p[1] = c_r2;
                func_01B153B0(m);
            }

            {
                int tv0;
                void *arg0;
                r2_3_1 = D_01B077A0_b;
                frame.u.m0.p[3] = position;
                __asm__(""); /* DEBT(ORDER): orders sw s6,124(sp) before tv0/-0x2000 and lui a1,0x1b1 */
                tv0 = -0x2000;
                r2_5_1 = (u8 *)0x01B10000;
                __asm__("" : "+r"(r2_5_1) : "r"(tv0)); /* DEBT(ORDER): splits D_01B08100 lui/addiu around m->p[5] and v.y stores */
                m->p[5] = c_r3;
                ((EgoIVec *)r2_3_1)->v.y = tv0;
                r2_5_1 -= 0x7F00;
                ((EgoIVec *)r2_3_1)->v.x = 0;
                r2_6_1 = D_01B07FB0;
                ((EgoIVec *)r2_3_1)->v.z = 0;
                frame.u.m0.p[0] = r2_5_1;
                arg0 = m;
                m->p[1] = c_r2;
                frame.u.m0.p[2] = r2_6_1;
                frame.u.m0.p[4] = r2_3_1;
                func_01B16068(arg0);
            }
            }

            {
                u8 *tv0;
                frame.u.m0.p[0] = second;
                tv0 = (u8 *)0x01B00000;
                m->p[1] = c_r2;
                __asm__ volatile("" : "+r"(tv0)); /* DEBT(ORDER): Preserve scheduling after `frame.u.m0.p[0] = second`. */
                tv0 += 0x7FB0;
                r2_4_1 = m;
                frame.u.m0.p[2] = tv0;
                func_01B14D18(r2_4_1);
            }

            {
                float f2 = position->v.x;
                float fz;
                r2_3_1 = D_01B08100;
                r2_f0_1 = position->v.y;
                fz = position->v.z;
                second->translation[0] = f2;
                second->translation[1] = r2_f0_1;
                second->translation[2] = fz;
                frame.u.m0.p[0] = first;
                m->p[1] = c_r2;
                frame.u.m0.p[2] = r2_3_1;
                func_01B14D18(m);
            }

            {
                float f786 = 786.0f;
                void *arg0;
                arg0 = m;
                m->p[1] = c_r2;
                m->f[2] = f786;
                first->translation[0] = 0.0f;
                first->translation[1] = 0.0f;
                first->translation[2] = f21;
                frame.u.m0.p[0] = camera;
                EgoCam_init(arg0);
            }

            {
                r2_4_1 = m;
                frame.u.m0.p[0] = camera;
                frame.u.m0.p[1] = 0;
                EgoCam_set_target_damp(r2_4_1);
            }

            {
                r2_4_1 = m;
                frame.u.m0.p[0] = camera;
                frame.u.m0.p[1] = second;
                EgoCam_set_eye_src(r2_4_1);
            }

            {
                r2_4_1 = m;
                frame.u.m0.p[0] = camera;
                frame.u.m0.p[1] = first;
                EgoCam_set_target_src(r2_4_1);
            }

            {
                float f3;
                int tv1;
                int tv0;
                int arg0;
                int *arg1;
                float f1;
                float f2;
                r2_f0_1 = 11.155029296875f;
                r2_6_1 = D_01B08100_d;
                second->translation[2] = r2_f0_1;
                f3 = -2.0453100204467773f;
                tv1 = -0x3000;
                ((EgoStdMat *)r2_6_1)->order = 0;
                tv0 = 0x1000;
                f1 = -35.29838562011719f;
                __asm__("" :  : "r"(r2_6_1), "r"(tv0), "f"(f1)); /* DEBT(ORDER): keeps r2_6_1/tv0/f1 live before D_01B07FB0_b load */
                r2_6_1 = D_01B07FB0_b;
                f2 = -14.0f;
                __asm__("" :  : "f"(r2_f0_1)); /* DEBT(ORDER): preserves float reg/sched ordering before translation stores */
                second->translation[0] = f3;
                position->v.x = 0.0f;
                second->translation[1] = f1;
                arg1 = &frame.count;
                position->v.y = f2;
                position->v.z = 0.0f;
                second->source = (ComponentTransformNode *)r2_6_1;
                first->translation[2] = f21;
                r2_6_1 = D_01B077A0_c;
                arg0 = 16;
                ((EgoIVec *)r2_6_1)->v.x = tv1;
                ((EgoIVec *)r2_6_1)->v.y = tv0;
                ((EgoIVec *)r2_6_1)->v.z = 0;
                first->translation[0] = 0.0f;
                first->translation[1] = 0.0f;
                p = MsGetBattleList(arg0, arg1);
            }
        }
        for (i = 0; i < frame.count; p++, i++) {
            int id = *p;
            r2_5_1 = (u8 *)0x01B00000;
            __asm__("" : "+r"(r2_5_1)); /* DEBT(ORDER): Keep r2_5_1 live in a register at this instruction boundary. */
            if (id != *(int *)(r2_5_1 + 0x908)) {
                n = group->count;
                for (j = 0; j < n; j++) {
                    if (id == group->targets[j].character.id) {
                        goto next_i; /* DEBT(GOTO): preserve ee-gcc CFG */
                    }
                }
                switch (MsGetChrModelID(id)) {
                case 4202:
                case 4344:
                case 4346:
                    break;
                default:
                    MsSetChrVisible(*p, 0);
                    break;
                }
            }
        next_i:;
        }
        obj->state++;
    }
    case 411:
        obj->stateFrames = 0;
        obj->state++;
    case 412:
        first->translation[2] -= 1.0f;
        if (obj->stateFrames >= 40) {
            obj->state++;
        }
        break;
    case 413:
        break;
    case 400: {
        CallMsg *m;
        int id;
        {
            r2_2_1.i = -0x3000;
            r2_4_1 = &D_01B077A0;
            ((EgoIVec *)r2_4_1)->v.x = r2_2_1.i;
            ((EgoIVec *)r2_4_1)->v.y = 0x1000;
            ((EgoIVec *)r2_4_1)->v.z = 0;
        }
        id = MsGetBattleScene();
        if (id == 0x024B0005 || id == 0x024F000A) {
            m = &frame.u.m0;
            position->v.x = 0.0f;
            position->v.y = -14.0f;
            position->v.z = 0.0f;
            first->translation[0] = 0.0f;
            first->translation[1] = 0.0f;
            first->translation[2] = -40.0f;
            m->f[1] = 400.0f;
            frame.u.m0.p[0] = camera;
            frame.u.m0.w[2] = 0;
            frame.u.m0.w[3] = 0;
            EgoCam_start_depth_ramp(m);
        } else {
            float f1;
            float f0;
            void *arg0;
            m = &frame.u.m0;
            position->v.x = 0.0f;
            position->v.y = -14.0f;
            position->v.z = 0.0f;
            first->translation[0] = 0.0f;
            first->translation[1] = 0.0f;
            first->translation[2] = -80.0f;
            m->f[1] = 786.0f;
            frame.u.m0.p[0] = camera;
            frame.u.m0.w[2] = 0;
            frame.u.m0.w[3] = 0;
            EgoCam_start_depth_ramp(m);
        }
        {
            float *vp = frame.vec;
            void *arg0;
            frame.vec[0] = 0.0f;
            m->p[1] = vp;
            arg0 = m;
            frame.vec[1] = 0.0f;
            frame.vec[2] = 0.0f;
            frame.u.m0.p[0] = camera;
            EgoCam_set_screen_offset(arg0);
        }

        frame.u.m0.p[0] = camera;
        frame.u.m0.p[1] = 0;
        EgoCam_set_roll(m);

        frame.u.m0.p[0] = camera;
        frame.u.m0.p[1] = motion;
        EgoCam_set_eye_src(m);

        obj->state++;
        break;
    }
    case 401: {
        CallMsg *m = &frame.u.m0;
        m->p[0] = camera;
        m->f[1] = 0.9f;
        EgoCam_set_eye_damp(m);
        obj->state++;
    }
    case 402:
        motion->f34 += 7.0f;
        if (motion->flags & 1) {
            second->source = (ComponentTransformNode *)D_01B00AC0;
            sceVu0CopyVector(second->translation, &motion->position.v);
            frame.u.m0.p[0] = camera;
            frame.u.m0.p[1] = second;
            EgoCam_set_eye_src(&frame.u.m0);
            obj->state++;
        }
        break;
    case 403:
        break;
    case 700: {
        float *translation;
        float f50;
        u8 *c_r1;
        frame.u.m0.p[0] = camera;
        frame.u.m0.p[1] = 0;
        {
            CallMsg *m_first = &frame.u.m0;
            EgoCam_set_eye_damp(m_first);
            __asm__("" : "+r"(m_first) :  : "memory"); /* DEBT(ORDER): blocks hoisting case 700 loads across EgoCam_set_eye_damp */
        }

        translation = second->translation;
        f50 = 50.0f;
        {
            r2_6_1 = D_01B06E10;
            sceVu0CopyVector(translation, r2_6_1 + 0x20);

            c_r1 = (u8 *)&frame.u.m0;
            {
                float *vp = frame.vec;
                frame.u.m0.p[0] = actor;
                ((CallMsg *)c_r1)->p[1] = vp;
                func_01B10C68(c_r1);
            }

            {
                float fv = frame.vec[1];
                r2_2_1.p = D_01B08100;
                second->translation[1] = fv - 20.0f;
                sceVu0InversMatrix(frame.mtx, r2_2_1.p - 0xB0);
            }
            {
                void *arg2 = translation;
                __asm__("" : "+r"(arg2)); /* DEBT(ORDER): preserves arg2 copy scheduling for sceVu0ApplyMatrix */
                sceVu0ApplyMatrix(&position->v, frame.mtx, arg2);
            }

            {
                r2_4_1 = D_01B07FB0;
                r2_f0_1 = -400.0f;
                __asm__(""); /* DEBT(ORDER): orders -400.0f load before D_01B077A0 address load */
                r2_3_1 = (u8 *)&D_01B077A0;
                __asm__(""); /* DEBT(ORDER): orders D_01B077A0 load before first->source store */
                first->source = (ComponentTransformNode *)r2_4_1;
                ((EgoIVec *)r2_3_1)->v.z = 0;
                __asm__(""); /* DEBT(ORDER): separates first->source/v.z stores from second->translation stores */
                second->translation[2] = r2_f0_1;
                second->source = (ComponentTransformNode *)r2_4_1;
                second->translation[1] = 0.0f;
                second->translation[0] = f50;
                ((EgoIVec *)r2_3_1)->v.x = 0;
                __asm__(""); /* DEBT(ORDER): orders v.x=0 before v.y=0 in sched2 */
                ((EgoIVec *)r2_3_1)->v.y = 0;
            }
        }

        switch (MsGetBattleScene()) {
        case 0x02370000:
            first->translation[0] = -20.0f;
            first->translation[1] = -100.0f;
            first->translation[2] = 200.0f;
            break;
        case 0x02380000:
            first->translation[0] = -200.0f;
            first->translation[1] = -100.0f;
            first->translation[2] = 200.0f;
            break;
        case 0x024F000A:
            first->translation[0] = -20.0f;
            first->translation[1] = -50.0f;
            first->translation[2] = f50;
            break;
        default:
            first->translation[0] = -20.0f;
            first->translation[1] = -50.0f;
            first->translation[2] = 100.0f;
            break;
        }

        if (MsGetBattleScene() == 0x02380000) {
            int val = 2048;
            frame.u.m0.p[0] = camera;
            ((CallMsg *)c_r1)->w[1] = val;
            EgoCam_set_roll(c_r1);
        } else {
            int val = 512;
            frame.u.m0.p[0] = camera;
            ((CallMsg *)c_r1)->w[1] = val;
            EgoCam_set_roll(c_r1);
        }
        obj->state++;
        break;
    }
    case 701:
        break;
    case 10000:
        frame.m2 = camera;
        EgoNode_detach(&frame.m2);
        frame.m3 = camera;
        func_01B0E2D8(&frame.m3);
        frame.m4 = a0->task;
        EgoListItm_unlink(&frame.m4);
        break;
    }

    obj->stateFrames++;
    obj->totalFrames++;
}
