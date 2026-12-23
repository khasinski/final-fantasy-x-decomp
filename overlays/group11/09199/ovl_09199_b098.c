#include "vu0.h"
#include "blur_node.h"
#include "scene_translation.h"
#include "particle_tracker.h"
#include "camera_commands.h"
#include "target_group.h"

#include "ovl_resident.h"
#include "vu0_overlay.h"
typedef struct {
    u8 pad00[0x18];
    u32 state;      /* 0x18 */
    float f1C;      /* 0x1C */
    float f20;      /* 0x20 */
    float f24;      /* 0x24 */
    u8 pad28[0x0C];
    u32 updateCount; /* 0x34 */
    s32 timer;       /* 0x38 */
    s32 cameraAngle; /* 0x3C */
} ObjB098;

typedef struct {
    void *p0;
    ObjB098 *obj;
} ArgB098;

typedef struct {
    u8 pad00[0x20];
    float coord[4];
} SceneEffectNode;

typedef struct {
    u8 pad00[0x20];
    s32 w20;
    s32 w24;
    s32 w28;
    u8 pad2C[4];
} Obj7750Elem; /* size 0x30 */

typedef struct {
    SceneEffectNode scale;
    u8 pad30[0xC0];
    SceneEffectNode position;
} SceneEffectNodes;

extern s32 D_01B00904;
extern BlurPositionNode D_01B00A20;
extern u8 D_01B00A50[];
extern ComponentTransformNode D_01B00AB0;
extern EgoNode D_01B00CF0;
extern u8 D_01B00D10[];
extern u8 D_01B00D30[];
extern ParticleTracker D_01B052C0;
extern CameraTargetState D_01B05300;
extern TargetGroup D_01B05440;
extern u8 D_01B06DF0[];
extern BlurNode D_01B06EB0;
extern u8 D_01B07090[];
extern SceneTranslation D_01B071D0[2];
extern SceneEffectNodes D_01B07330;
extern Obj7750Elem D_01B07750[2];
/* The first transform's world matrix and the adjacent transform share this address range. */
typedef struct {
    float matrix[4][4];
    u8 pad40[0x70];
    ComponentTransformNode second;
} SceneTransformSpan;
extern SceneTransformSpan D_01B08030;
extern ComponentTransformNode D_01B07F90[2];
extern u8 D_01B09BC8[];
extern u8 D_01B09DC0[];
extern float D_01B1C128;


extern void func_01B0A898(void *, void *);
extern void func_01B0AD98(void *, void *);
extern void func_01B0E198(TargetGroupInit *);
extern void EgoCam_set_eye_src(CameraTarget *);
extern void EgoCam_set_target_src(CameraTarget *);
extern void EgoCam_set_target_damp(CameraValue *);
extern void EgoCam_set_eye_damp(CameraValue *);
extern void EgoCam_set_roll(CameraAngle *);
extern void EgoCam_set_screen_offset(CameraPosition *);
extern void EgoCam_start_depth_ramp(CameraRange *);
extern void EgoCam_init(CameraInit *);
extern void func_01B0F008(void *);
extern void func_01B0F608(void *);
extern void EgdBlur2_init(BlurNodeInit *);
extern void func_01B0FDD8(void *);
extern void func_01B103A8(void *);
extern void ego_color_scalar_fade_start(ColorAndScalarFade *);
typedef struct {
    void *object;
    float *position;
} CharacterPositionMessage;

extern void func_01B11998(CharacterPositionMessage *);
extern void func_01B11AB0(void *);
extern void func_01B11B20(void *);
extern void func_01B15578(void *);
extern void func_01B15A48(SceneTranslationInit *);
typedef struct {
    void *p0;
    void *p4;
    void *p8;
    void *pC;
    void *p10;
    void *p14;
} EffectLinkMessage;

extern void func_01B16D98(EffectLinkMessage *);
extern void EgoListItm_unlink(void *);

typedef struct {
    void *p0;
    s32 w4;
} EffectWordMessage;

extern void func_01B116C0(EffectWordMessage *);

typedef struct {
    Obj7750Elem *object;
    void *parent;
} EffectInitMessage_09199_b098;

extern void func_01B160E0(EffectInitMessage_09199_b098 *);

typedef union {
    SceneTranslationInit translation;
    CameraInit cameraInit;
    CameraValue cameraValue;
    CameraAngle cameraAngle;
    CameraPosition cameraPosition;
    CameraTarget setTarget;
    EffectInitMessage_09199_b098 init;
    CharacterPositionMessage characterPosition;
    EffectLinkMessage p;
    EffectWordMessage w1;
    struct {
        void *p0;
        void *p4;
        s32 w8;
        u8 bC;
    } c1;
    TargetGroupInit targetInit;
    struct {
        void *p0;
        void *p4;
        float f8;
    } f1;
    CameraRange range;
    BlurNodeInit blur;
    ColorAndScalarFade fade;
    struct {
        u8 pad00[0x10];
        EffectLinkMessage link;
    } m80;
} Msg70;

void ixion_thors_hammer_camera_task(ArgB098 *s0)
{
    register float *r_5_1 __asm__("$5");
    register float rf3 __asm__("$f3");
    s32 k800;
    float mat00[16];
    float vec40[4];
    u8 pad50[0x20];
    Msg70 m70;
    s32 cntA0;
    void *mA4;
    void *mA8;
    void *mAC;
    void *mB0;
    void *mB4;
    SceneTranslation *p71d0 = D_01B071D0;
    SceneEffectNode *p7420 = &D_01B07330.position;
    TargetGroup *p5440 = &D_01B05440;
    ComponentTransformNode *p7f90 = D_01B07F90;
    Obj7750Elem *p7750 = &D_01B07750[0];
    u8 *p7090 = D_01B07090;
    CameraTargetState *p5300 = &D_01B05300;
    ObjB098 *s1 = s0->obj;
    BlurNode *p6eb0 = &D_01B06EB0;
    u8 *p6df0 = D_01B06DF0;
    ParticleTracker *p52c0 = &D_01B052C0;
    SceneTranslation *p7220 = p71d0 + 1;
    SceneEffectNode *p7330 = &D_01B07330.scale;
    ComponentTransformNode *p80e0 = &D_01B08030.second;
    Obj7750Elem *p7780 = p7750 + 1;

    switch (s1->state) {
    case 0:
        s1->state++;
        break;
    case 1:
        break;

    case 100: {
        Msg70 *m = &m70;
        u8 *d10 = D_01B00D10;
        u8 *list;
        s32 i;
        m->c1.p4 = d10;
        m70.c1.w8 = D_01B00904;
        m70.c1.p0 = p7090;
        m70.c1.bC = 0;
        func_01B11B20(m);
        func_01B0A898(D_01B09DC0, p7090);
        m->p.p4 = d10;
        m70.p.p0 = p7330;
        func_01B15578(m);
        m70.characterPosition.object = p7090;
        m70.characterPosition.position = p7330->coord;
        func_01B11998(&m->characterPosition);
        {
            EffectInitMessage_09199_b098 *init = &m70.init;
            init->parent = d10;
            p7330->coord[3] = 1.0f;
            init->object = p7750;
            func_01B160E0(init);
        }
        m70.p.p0 = p7090;
        m70.p.p4 = &p7750->w20;
        func_01B11AB0(m);
        {
            EffectLinkMessage *link = &m70.m80.link;
            m70.m80.link.pC = p7330;
            m70.m80.link.p0 = p7f90;
            link->p4 = d10;
            link->p8 = &D_01B00AB0;
            m70.m80.link.p10 = p7750;
            link->p14 = D_01B00A50;
            func_01B16D98(link);
        }
        {
            EffectWordMessage *message = &m70.w1;
            message->p0 = p7090;
            message->w4 = 0xB8;
            func_01B116C0(message);
        }
        {
            s32 character = D_01B00904;
            m70.targetInit.group = p5440;
            m->targetInit.parent = &D_01B00CF0;
            m70.targetInit.sourceId = character;
            m70.targetInit.w0C = 0;
            m70.targetInit.flags = 0;
            func_01B0E198(&m->targetInit);
        }
        func_01B0AD98(D_01B09BC8, p5440);
        list = MsGetBattleList(0x10, &cntA0);
        for (i = 0; i < cntA0; list++, i++) {
            s32 id = *list;
            if (id != D_01B00904) {
                s32 n = p5440->count;
                s32 j;
                for (j = 0; j < n; j++) {
                    if (id == p5440->targets[j].character.id) {
                        goto next_chr; /* DEBT(GOTO): preserve ee-gcc CFG */
                    }
                }
                switch (MsGetChrModelID(id)) {
                case 0x106A:
                case 0x10F8:
                case 0x10FA:
                    break;
                default:
                    MsSetChrVisible(*list, 0);
                    break;
                }
            }
next_chr:
            ;
        }
        s1->state++;
        /* fallthrough */
    }
    case 101: {
        Msg70 *m = &m70;
        u8 *d10 = D_01B00D10;
        m70.p.p0 = p7420;
        m->p.p4 = d10;
        func_01B15578(m);
        m->init.parent = d10;
        p7420->coord[0] = -10.0f;
        p7420->coord[1] = -18.0f;
        p7420->coord[2] = D_01B1C128;
        p7420->coord[3] = 1.0f;
        m70.init.object = p7780;
        func_01B160E0(&m->init);
        {
            void *a50 = D_01B00A50;
            s32 k2000 = -0x2000;
            m70.p.pC = p7420;
            /* DEBT(ORDER): Keep the 0x0A50 pointer live through the message's +4 store. */
            __asm__("" : "+r"(a50));
            m->p.p4 = d10;
            /* DEBT(ORDER): Order the -0x2000 rotation constant after materializing the 0x0A50 pointer. */
            __asm__("" : "+r"(k2000) : "r"(a50));
            p7780->w24 = k2000;

            m70.p.p10 = p7780;
            m->p.p14 = a50;
            p7780->w28 = 0;
            p7780->w20 = 0;
            m70.p.p0 = p80e0;
            m70.p.p8 = p7f90;
            func_01B16D98(&m->p);
        }
        m->translation.parent = (EgoNode *)d10;
        m70.translation.source = p7f90;
        m70.translation.object = p7220;
        func_01B15A48(&m->translation);
        {
            float x = p7420->coord[0];
            float y = p7420->coord[1];
            float z = p7420->coord[2];
            m->translation.parent = (EgoNode *)d10;
            p7220->translation[0] = x;
            p7220->translation[1] = y;
            p7220->translation[2] = z;
            m70.translation.source = p80e0;
            m70.translation.object = p71d0;
            func_01B15A48(&m->translation);
        }
        {
            void *p53 = p5300;

            p71d0->translation[2] = -40.0f;
            p71d0->translation[0] = 0.0f;
            p71d0->translation[1] = 0.0f;
            m->cameraInit.parent = d10;
            m->cameraInit.distance = 600.0f;
            m70.cameraInit.object = p53;
            EgoCam_init(&m->cameraInit);
        }
        m70.cameraValue.object = p5300;
        m70.cameraValue.value = 0.0f;
        EgoCam_set_target_damp(&m->cameraValue);
        m70.setTarget.object = p5300;
        m70.setTarget.target = p7220;
        EgoCam_set_eye_src(&m->setTarget);
        m70.setTarget.target = p71d0;
        m70.setTarget.object = p5300;
        EgoCam_set_target_src(&m->setTarget);
        s1->timer = 0;
        s1->state++;
        /* fallthrough */
    }
    case 102:
        if (s1->timer >= 16) {
            s1->f1C = p71d0->translation[2];
            s1->f24 = 10.0f;
            s1->f20 = 10.0f;
            s1->state++;
            s1->timer = 0;
        }
        break;
    case 103:
        p7220->translation[1] -= 1.0f;
        p71d0->translation[2] = (s1->f1C - s1->f20) + s1->f24;
        s1->f24 *= 0.9f;
        if (s1->timer >= 20) {
            s1->timer = 0;
            s1->state = 104;
        }
        break;
    case 104:
        if (s1->timer >= 10) {
            s1->timer = 0;
            s1->state++;
        }
        break;
    case 105: {
        Msg70 *m = &m70;
        m70.blur.object = p6eb0;
        m->blur.parent = D_01B00D30;
        m->blur.position = &D_01B00A20;
        m->blur.transform = &D_01B00AB0;
        EgdBlur2_init(&m->blur);
        {
            /* DEBT(ORDER): Keep the color and zoom stores interleaved with the fade message as in retail. */
            volatile BlurNode *initial = p6eb0;
            float f1 = 1.0f;
            float f128 = 128.0f;
            Msg70 *a0;
            float f96 = 96.0f;
            float f29 = 1.0f / 29.0f;

            a0 = m;

            initial->fade.targetColor[0] = f128;
            initial->fade.currentColor[3] = f96;

            m70.fade.object = p6eb0;
            /* DEBT(ORDER): Store the scalar rate before the remaining channel values. */
            *(float volatile *)&m->fade.scalarRate = f29;
            initial->fade.currentColor[2] = f128;
            initial->fade.currentColor[1] = f128;
            initial->fade.currentColor[0] = f128;
            initial->fade.targetColor[2] = f128;
            initial->fade.targetColor[1] = f128;
            initial->fade.targetColor[3] = 0.0f;
            initial->fade.currentScalar = f1;
            initial->fade.targetScalar = f1;
            /* DEBT(ORDER): Write the mode after the target zoom and before the color rate. */
            *(s32 volatile *)&m70.fade.mode = 0;
            m->fade.colorRate = f29;
            ego_color_scalar_fade_start(&a0->fade);
            {
                float z;
                s32 k1000;
                float fm10;
                float fm1;
                float *vp;
                Msg70 *a0b;
                p7420->coord[0] = 0.0f;
                k1000 = -0x1000;
                fm1 = -1.0f;
                fm10 = -10.0f;

                z = p7420->coord[0];

                vp = vec40;
                p71d0->translation[2] = fm10;
                a0b = m;
                p7220->translation[1] = fm1;
                p7220->translation[2] = fm10;
                p7420->coord[1] = fm1;
                /* DEBT(ORDER): Write effect Z after effect Y. */
                __asm__("" : "+f"(fm10) : "f"(fm1) : "memory");
                p7420->coord[2] = fm10;
                p7220->translation[0] = z;
                /* DEBT(ORDER): Reserve f3 until the target X store completes. */
                __asm__("" : "+f"(z) : : "$f3", "memory");
                rf3 = 60.0f;
                p71d0->translation[1] = z;
                p71d0->translation[0] = z;
                s1->f1C = rf3;
                s1->f20 = f1;
                vec40[0] = z;
                p7780->w24 = k1000;
                {
                    float v;
                    v = s1->f1C;
                    p7780->w28 = 0;
                    __asm__("" : "+f"(v) : : "memory");
                    vec40[1] = v;
                }
                vec40[2] = z;
                m70.cameraPosition.object = p5300;
                m->cameraPosition.position = vp;
                p7780->w20 = 0;
                EgoCam_set_screen_offset(&a0b->cameraPosition);
            }
        }
        s1->state++;
        break;
    }
    case 106: {
        float t;
        vec40[0] = 0.0f;
        t = frnd();
        {
            float f99 = 0.99f;
            void *p53 = p5300;
            float f10 = 10.0f;
            float f20;
            float f1c;
            Msg70 *m;
            float *vp;

            t = t - f99;
            f20 = s1->f20;
            f1c = s1->f1C;
            m = &m70;
            vp = vec40;
            m70.cameraPosition.object = p53;
            t = t * f10;
            m->cameraPosition.position = vp;
            vec40[2] = 0.0f;
            t = t * f20;
            f1c = f1c + t;
            vec40[1] = f1c;
            EgoCam_set_screen_offset(&m->cameraPosition);
        }
        s1->f20 *= 0.98f;
        break;
    }

    case 150:
        s1->state = 151;
        /* fallthrough */
    case 151: {
        Msg70 *m = &m70;
        float fm20;
        float f15, fm1, fm50;
        p80e0->state = 1;
        fm20 = -20.0f;
        f15 = 15.0f;
        fm1 = -1.0f;
        fm50 = -50.0f;
        p7220->translation[1] = fm20;
        p7220->translation[0] = 0.0f;
        p7220->translation[2] = 0.0f;
        p71d0->translation[0] = 0.0f;
        p71d0->translation[1] = 0.0f;
        p7420->coord[0] = f15;
        p7420->coord[1] = fm1;
        p7420->coord[2] = 0.0f;
        p71d0->translation[2] = fm50;
        s1->f24 = 0.0f;
        vec40[0] = 0.0f;
        m->cameraPosition.position = vec40;
        {
            float v24 = s1->f24;
            k800 = -0x800;
            /* DEBT(ORDER): Keep the rotation update after the f24 reset. */
            __asm__("" : "+r"(k800) : "m"(s1->f24));
            p7780->w24 = k800;
            /* DEBT(ORDER): Store the vector height before clearing both rotations. */
            *(float volatile *)&vec40[1] = v24;
            *(s32 volatile *)&p7780->w20 = 0;
            *(s32 volatile *)&p7780->w28 = 0;
            vec40[2] = 0.0f;
        }
        m70.cameraPosition.object = p5300;
        EgoCam_set_screen_offset(&m->cameraPosition);
        s1->cameraAngle = 0;
        s1->state++;
        /* fallthrough */
    }
    case 152: {
        {
            s32 w20 = p7780->w20;
            s32 w24 = p7780->w24;
            float f38 = p71d0->translation[2];
            float f03;
            void *p53;

            p7780->w20 = (s32)((u32)w20 - 0x14U);
            p7780->w24 = (s32)((u32)w24 + 0x80U);
            p53 = p5300;

            f03 = 0.3f;

            f38 = f38 - f03;
            *(void **)&m70.cameraAngle.object = p53;
            s1->cameraAngle = (s32)((u32)s1->cameraAngle - 0x10U);
            p71d0->translation[2] = f38;
            m70.cameraAngle.angle = s1->cameraAngle;
            {
                CameraAngle *angle;
                /* DEBT(FAKE): Retail recomputes the message address from $sp here instead of reusing the
                 * register that already holds it. */
                OVL_STACK_ADDRESS(angle, 112, &m70.cameraAngle);
                EgoCam_set_roll(angle);
            }
        }
        {
            Msg70 *m = &m70;
            void *p53 = p5300;
            Msg70 *a0;
            float v24;
            vec40[0] = 0.0f;
            *(const float **)&m->cameraPosition.position = vec40;

            v24 = s1->f24;
            a0 = m;

            m70.cameraPosition.object = p53;
            vec40[1] = v24;
            vec40[2] = 0.0f;
            EgoCam_set_screen_offset(&a0->cameraPosition);
        }
        break;
    }

    case 160:
        s1->state = 161;
        /* fallthrough */
    case 161:
        s1->state++;
        break;
    case 162:
        break;

    case 200: {
        Msg70 *m;
        *(float volatile *)&p7220->translation[2] = 0.0f;
        *(float volatile *)&p7420->coord[1] = -2.0f;
        *(float volatile *)&p7420->coord[2] = 0.0f;
        *(float volatile *)&p7220->translation[0] = 0.0f;
        *(float volatile *)&p7220->translation[1] = 0.0f;
        *(s32 volatile *)&p7780->w20 = 0x800;
        *(s32 volatile *)&p7780->w28 = 0;
        *(s32 volatile *)&p7780->w24 = 0;

        p7420->coord[0] = 0.0f;
        switch (MsGetBattleScene()) {
        case 0x016B0000:
        case 0x016B0001:
        case 0x016B0002:
        case 0x016B0003:
            p71d0->translation[0] = 0.0f;
            p71d0->translation[2] = 65.0f;
            break;
        default:
            p71d0->translation[0] = 0.0f;
            p71d0->translation[2] = 80.0f;
            break;
        }
        p71d0->translation[1] = 0.0f;
        /* DEBT(ORDER): Separate the last position clear from loading the state 200 initialization constants. */
        __asm__("");
        {
            float f200 = 200.0f;
            s32 k1000 = 0x3E8;
            float f40 = 40.0f;
            float f100;
            float *vp;
            Msg70 *a0;

            /* DEBT(ORDER): Make the integer 1000 depend on the materialized 200.0 height. */
            m = &m70;
            f100 = 100.0f;

            vp = vec40;
            /* DEBT(ORDER): Form the vector address after the 100.0 height. */
            __asm__ volatile("" : "+f"(f200), "+f"(f40) : "r"(vp), "f"(f100), "r"(k1000), "r"(m));

            s1->cameraAngle = k1000;
            a0 = m;
            /* DEBT(ORDER): Materialize the callback argument after storing the controller's integer value. */
            __asm__ volatile("" : "+r"(a0));
            s1->f1C = f200;

            s1->f20 = f40;
            vec40[1] = f100;
            m->cameraPosition.position = vp;
            vec40[0] = 0.0f;
            vec40[2] = 0.0f;
            m70.cameraPosition.object = p5300;
            EgoCam_set_screen_offset(&a0->cameraPosition);
        }
        m70.cameraAngle.angle = s1->cameraAngle;
        m70.cameraAngle.object = p5300;
        EgoCam_set_roll(&m->cameraAngle);
        m70.range.object = p5300;
        m->range.distance = 786.0f;
        m70.range.rate = 0.0f;
        m70.range.mode = 0;
        EgoCam_start_depth_ramp(&m->range);
        s1->timer = 0;
        s1->state++;
        break;
    }
    case 201:
        p7780->w20 = (s32)((u32)p7780->w20 - 1U);
        p7780->w24 = (s32)((u32)p7780->w24 + 0x48U);
        break;
    case 202:
        break;

    case 180:
        s1->state = 181;
        /* fallthrough */
    case 181: {
        s1->f1C += 1.5f;
        s1->f20 -= 1.0f;
        s1->cameraAngle -= 0x10;
        vec40[0] = s1->f1C;
        vec40[1] = s1->f20;
        vec40[2] = 0.0f;
        p7220->translation[1] -= 0.7f;
        p7220->translation[2] -= 0.7f;
        p7780->w20 -= 1;
        p7780->w24 += 0x48;
        break;
    }

    case 410: {
        Msg70 *m;
        p80e0->state = 0;
        p7220->source = &D_01B00AB0;
        sceVu0CopyVector(p71d0[1].translation, p52c0->position);
        {
            float fm40 = -40.0f;
            float fm14;
            s32 k3000;
            void *p53;
            Msg70 *a0;

            m = &m70;

            r_5_1 = vec40;

            fm14 = -14.0f;

            *(float volatile *)&p71d0->translation[2] = fm40;
            k3000 = -0x3000;

            *(const float *volatile *)&m->cameraPosition.position = r_5_1;
            k800 = 0x1000;

            *(float volatile *)&p7420->coord[1] = fm14;
            p53 = &D_01B05300;
            *(float volatile *)&p7420->coord[2] = 0.0f;
            *(float volatile *)&p7420->coord[0] = 0.0f;
            a0 = m;

            p7780->w20 = k3000;
            p7780->w24 = k800;
            p7780->w28 = 0;
            p71d0->translation[1] = 0.0f;
            p71d0->translation[0] = 0.0f;
            vec40[0] = 0.0f;
            vec40[1] = 0.0f;
            vec40[2] = 0.0f;

            m70.cameraPosition.object = p53;
            EgoCam_set_screen_offset(&a0->cameraPosition);
        }
        m70.range.object = p5300;
        m->range.distance = 786.0f;
        m70.range.rate = 0.0f;
        m70.range.mode = 0;
        EgoCam_start_depth_ramp(&m->range);
        m70.cameraAngle.angle = 0;
        m70.cameraAngle.object = p5300;
        EgoCam_set_roll(&m->cameraAngle);
        s1->state++;
        break;
    }
    case 411:
        s1->timer = 0;
        s1->state = 412;
        /* fallthrough */
    case 412:
        p71d0->translation[2] -= 1.0f;
        if (s1->timer >= 40) {
            s1->state++;
        }
        break;
    case 413:
        break;

    case 400: {
        Msg70 *m = &m70;
        {
            float fm80 = -80.0f;
            float fm14;
            s32 k3000;
            void *p53;
            Msg70 *a0;
            /* DEBT(ORDER): Materialize the state 400 message address before preparing the -80.0 displacement. */
            __asm__("" : "+r"(m));
            /* DEBT(ORDER): Tie the -80.0 displacement to the prepared ED18 message address. */
            __asm__("" : "+f"(fm80) : "r"(m));
            r_5_1 = vec40;

            fm14 = -14.0f;

            p71d0->translation[2] = fm80;
            k3000 = -0x3000;

            m->cameraPosition.position = r_5_1;
            k800 = 0x1000;

            *(float volatile *)&p7420->coord[1] = fm14;
            p53 = &D_01B05300;
            *(float volatile *)&p7420->coord[2] = 0.0f;
            *(float volatile *)&p7420->coord[0] = 0.0f;
            a0 = m;

            p7780->w20 = k3000;
            p7780->w24 = k800;
            p7780->w28 = 0;
            p71d0->translation[1] = 0.0f;
            p71d0->translation[0] = 0.0f;
            vec40[0] = 0.0f;
            vec40[1] = 0.0f;
            vec40[2] = 0.0f;

            m70.cameraPosition.object = p53;
            EgoCam_set_screen_offset(&a0->cameraPosition);
        }
        m70.range.object = p5300;
        m->range.distance = 786.0f;
        m70.range.rate = 0.0f;
        m70.range.mode = 0;
        EgoCam_start_depth_ramp(&m->range);
        m70.cameraAngle.object = p5300;
        m70.cameraAngle.angle = 0;
        EgoCam_set_roll(&m->cameraAngle);
        m70.setTarget.object = p5300;
        m70.setTarget.target = p52c0;
        EgoCam_set_eye_src(&m->setTarget);
        s1->state++;
        break;
    }
    case 401: {
        Msg70 *m = &m70;
        m70.cameraValue.object = p5300;
        m->cameraValue.value = 0.9f;
        EgoCam_set_eye_damp(&m->cameraValue);
        s1->state++;
        /* fallthrough */
    }
    case 402:
        p52c0->sampleTime += 7.0f;
        if (p52c0->flags & 1) {
            p7220->source = &D_01B00AB0;
            sceVu0CopyVector(p7220->translation, p52c0->position);
            m70.setTarget.object = p5300;
            m70.setTarget.target = p7220;
            EgoCam_set_eye_src(&m70.setTarget);
            s1->state++;
        }
        break;
    case 403:
        break;

    case 700: {
        float *f80;
        m70.cameraValue.object = p5300;
        m70.cameraValue.value = 0.0f;
        {
            Msg70 *a = &m70;
            /* DEBT(ORDER): Materialize the scalar message address for the zero-value EAE0 call. */
            /* DEBT(ORDER): The do-while(0) scope keeps the call in its own block, which orders the
             * value store before the object store as in retail. */
            do {
                __asm__("" : "+r"(a));
                EgoCam_set_eye_damp(&a->cameraValue);
            } while (0);
        }
        f80 = p71d0[1].translation;
        sceVu0CopyVector(f80, p6df0 + 0x20);
        {
            Msg70 *m = &m70;
            m70.characterPosition.object = p7090;
            m->characterPosition.position = vec40;
            func_01B11998(&m->characterPosition);
        }
        /* func_01B11998 replaces the character position y with Ch_GetJimen. */
        p7220->translation[1] = vec40[1] - 20.0f;
        sceVu0InversMatrix(mat00, D_01B08030.matrix);
        sceVu0ApplyMatrix(p7420->coord, mat00, f80);
        p7780->w20 = 0x2000;
        p7780->w24 = -0x1000;
        p7780->w28 = 0;
        p71d0->translation[2] = 150.0f;
        p71d0->translation[1] = 0.0f;
        p71d0->translation[0] = 0.0f;
        s1->state++;
        break;
    }
    case 701:
        break;

    case 10000:
        mA4 = p6eb0;
        func_01B103A8(&mA4);
        mA8 = p6eb0;
        func_01B0FDD8(&mA8);
        mAC = p5300;
        func_01B0F608(&mAC);
        mB0 = p5300;
        func_01B0F008(&mB0);
        mB4 = s0->p0;
        EgoListItm_unlink(&mB4);
        break;
    }

    s1->timer = (s32)((u32)s1->timer + 1U);
    s1->updateCount++;
}
