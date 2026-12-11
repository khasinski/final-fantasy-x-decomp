#include "vu0.h"
#include "blur_node.h"
#include "scene_translation.h"
#include "particle_tracker.h"
#include "camera_commands.h"
#include "target_group.h"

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
extern P6Node D_01B00CF0;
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

extern float func_001ACED8(void);
extern s32 func_001AF358(void);
extern s32 func_001B4E18(s32);
extern void func_001B5810(s32, s32);
extern u8 *func_001E4F58(s32, s32 *);
extern void func_002DCE08(void *, void *, void *);
extern void func_002DCF48(void *, void *);
extern void func_002DD0B0(void *, void *);

extern void func_01B0A898(void *, void *);
extern void func_01B0AD98(void *, void *);
extern void func_01B0E198(TargetGroupInit *);
extern void func_01B0EA28(CameraTarget *);
extern void func_01B0EA48(CameraTarget *);
extern void func_01B0EAC8(CameraValue *);
extern void func_01B0EAE0(CameraValue *);
extern void func_01B0EC88(CameraAngle *);
extern void func_01B0ED18(CameraPosition *);
extern void func_01B0EE68(CameraRange *);
extern void func_01B0EEF8(CameraInit *);
extern void func_01B0F008(void *);
extern void func_01B0F608(void *);
extern void func_01B0FD50(BlurNodeInit *);
extern void func_01B0FDD8(void *);
extern void func_01B103A8(void *);
extern void func_01B10410(ColorAndScalarFade *);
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
extern void func_01B1ADC8(void *);

typedef struct {
    void *p0;
    s32 w4;
} EffectWordMessage;

extern void func_01B116C0(EffectWordMessage *);

typedef struct {
    Obj7750Elem *object;
    void *parent;
} EffectInitMessage;

extern void func_01B160E0(EffectInitMessage *);

typedef union {
    SceneTranslationInit translation;
    CameraInit cameraInit;
    CameraValue cameraValue;
    CameraAngle cameraAngle;
    CameraPosition cameraPosition;
    CameraTarget setTarget;
    EffectInitMessage init;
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

void func_01B0B098(ArgB098 *s0)
{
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
    /* DEBT(REG): Keep the controller in s1 across callbacks and the common timer epilogue. */
    register ObjB098 *s1 __asm__("$17") = s0->obj;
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
            EffectInitMessage *init = &m70.init;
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
        list = func_001E4F58(0x10, &cntA0);
        for (i = 0; i < cntA0; list++, i++) {
            s32 id = *list;
            if (id != D_01B00904) {
                s32 n = p5440->count;
                s32 j;
                for (j = 0; j < n; j++) {
                    if (id == p5440->targets[j].character.id) {
                        goto next_chr;
                    }
                }
                switch (func_001B4E18(id)) {
                case 0x106A:
                case 0x10F8:
                case 0x10FA:
                    break;
                default:
                    func_001B5810(*list, 0);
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
        m->translation.parent = (P6Node *)d10;
        m70.translation.source = p7f90;
        m70.translation.object = p7220;
        func_01B15A48(&m->translation);
        {
            float x = p7420->coord[0];
            float y = p7420->coord[1];
            float z = p7420->coord[2];
            m->translation.parent = (P6Node *)d10;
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
            func_01B0EEF8(&m->cameraInit);
        }
        m70.cameraValue.object = p5300;
        m70.cameraValue.value = 0.0f;
        func_01B0EAC8(&m->cameraValue);
        m70.setTarget.object = p5300;
        m70.setTarget.target = p7220;
        func_01B0EA28(&m->setTarget);
        m70.setTarget.target = p71d0;
        m70.setTarget.object = p5300;
        func_01B0EA48(&m->setTarget);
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
        func_01B0FD50(&m->blur);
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
            func_01B10410(&a0->fade);
            {
                /* DEBT(REG): Keep the reloaded 0.0f x coordinate in f1. */
                register float z __asm__("$f1");
                s32 k1000;
                float fm10;
                /* DEBT(REG): Keep -1.0f in f2 across the vector stores. */
                register float fm1 __asm__("$f2");
                /* DEBT(REG): Keep the initial controller height 60.0 in f3 through the stores. */
                register float f60 __asm__("$f3");
                /* DEBT(REG): Keep the vector address in v1 for the ED18 message. */
                register float *vp __asm__("$3");
                /* DEBT(REG): Use a0 for the ED18 message address while initializing the vectors. */
                register Msg70 *a0b __asm__("$4");
                p7420->coord[0] = 0.0f;
                k1000 = -0x1000;
                /* DEBT(ORDER): Order the -0x1000 rotation constant after clearing the 0x7420 x coordinate. */
                __asm__("" : "+r"(k1000) : "m"(p7420->coord[0]));
                fm10 = -10.0f;
                /* DEBT(ORDER): Order the x-coordinate reload after materializing -10.0f so lui a1 schedules first. */
                __asm__("" : "+f"(fm10) : : "$f1");

                z = p7420->coord[0];
                /* DEBT(ORDER): Materialize -1.0f after reloading the cleared x coordinate. */
                __asm__("" : "+f"(z) : "f"(fm10) : "$f2");

                fm1 = -1.0f;
                /* DEBT(ORDER): Form the vector address after materializing -1.0f. */
                __asm__("" : "+f"(fm1) : : "$3");
                vp = vec40;
                /* DEBT(ORDER): Finish the vector address before storing the height. */
                __asm__("" : "+f"(fm10) : "r"(vp));

                p71d0->translation[2] = fm10;
                /* DEBT(ORDER): Materialize the ED18 message address between the height and vector stores. */
                __asm__("" : "+f"(fm1) : : "$4", "memory");
                a0b = m;
                /* DEBT(ORDER): Keep the message pointer live until the ED18 call. */
                __asm__("" : "+r"(a0b));
                /* DEBT(ORDER): Set up the message pointer before writing target Y. */
                __asm__("" : "+f"(fm1) : "r"(a0b));
                p7220->translation[1] = fm1;
                /* DEBT(ORDER): Write target Z after target Y. */
                __asm__("" : "+f"(fm10) : : "memory");
                p7220->translation[2] = fm10;
                /* DEBT(ORDER): Finish the target before setting effect Y. */
                __asm__("" : "+f"(fm1) : : "memory");
                p7420->coord[1] = fm1;
                /* DEBT(ORDER): Write effect Z after effect Y. */
                __asm__("" : "+f"(fm10) : : "memory");
                p7420->coord[2] = fm10;
                p7220->translation[0] = z;
                /* DEBT(ORDER): Reserve f3 until the target X store completes. */
                __asm__("" : "+f"(z) : : "$f3", "memory");
                f60 = 60.0f;
                /* DEBT(ORDER): Load the camera height before clearing origin X. */
                __asm__("" : "+f"(z) : "f"(f60));
                p71d0->translation[0] = z;
                /* DEBT(ORDER): Clear origin Y after X. */
                __asm__("" : "+f"(z) : : "memory");
                p71d0->translation[1] = z;
                s1->f1C = f60;
                s1->f20 = f1;
                vec40[0] = z;
                p7780->w24 = k1000;
                {
                    float v;
                    v = s1->f1C;
                    p7780->w28 = 0;
                    /* DEBT(ORDER): Clear the last rotation before copying the camera height. */
                    __asm__("" : "+f"(v) : : "memory");
                    vec40[1] = v;
                }
                vec40[2] = z;
                m70.cameraPosition.object = p5300;
                m->cameraPosition.position = vp;
                p7780->w20 = 0;
                func_01B0ED18(&a0b->cameraPosition);
            }
        }
        s1->state++;
        break;
    }
    case 106: {
        float t;
        vec40[0] = 0.0f;
        t = func_001ACED8();
        {
            float f99 = 0.99f;
            /* DEBT(REG): Use a1 for the 0x5300 object pointer while preparing the random displacement. */
            register void *p53 __asm__("$5");
            float f10;
            float f20;
            float f1c;
            /* DEBT(REG): Use v0 as the message base before copying its address to the argument register. */
            register Msg70 *m __asm__("$2");
            float *vp;
            /* DEBT(REG): Use a0 for the ED18 message while writing the displacement vector. */
            register Msg70 *a0 __asm__("$4");

            /* DEBT(FAKE): Split the camera address to load 10.0f after the high half. */
            MIPS_LUI_HI(p53, D_01B05300);
            f10 = 10.0f;
            /* DEBT(FAKE): Complete the camera address before the timer subtraction. */
            MIPS_ADDIU_LO(p53, p53, D_01B05300);
            t = t - f99;
            f20 = s1->f20;
            f1c = s1->f1C;
            m = &m70;
            vp = vec40;
            /* DEBT(ORDER): Tie the vector address to the prepared message base before storing both pointers. */
            __asm__ volatile("" : "+r"(vp) : "r"(m));
            m70.cameraPosition.object = p53;

            t = t * f10;

            m->cameraPosition.position = vp;
            a0 = m;

            vec40[2] = 0.0f;
            /* DEBT(ORDER): Separate the vector z clear from multiplication by the controller scale. */
            __asm__ volatile("");
            t = t * f20;
            /* DEBT(ORDER): Materialize the scaled displacement before adding the controller height. */
            __asm__ volatile("" : "+f"(t));
            f1c = f1c + t;
            vec40[1] = f1c;
            func_01B0ED18(&a0->cameraPosition);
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
            /* DEBT(REG): Use v1 for the -0x800 y rotation stored during state 151 setup. */
            register s32 k800 __asm__("$3") = -0x800;
            float v24 = s1->f24;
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
        func_01B0ED18(&m->cameraPosition);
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
            *(void *volatile *)&m70.cameraAngle.object = p53;
            s1->cameraAngle = (s32)((u32)s1->cameraAngle - 0x10U);
            p71d0->translation[2] = f38;
            m70.cameraAngle.angle = s1->cameraAngle;
            {
                CameraAngle *angle;
                /* DEBT(FAKE): Retail recomputes the message address from $sp here instead of reusing the
                 * register that already holds it. */
                __asm__("addiu %0, $sp, 112" : "=r"(angle));
                func_01B0EC88(angle);
            }
        }
        {
            Msg70 *m = &m70;
            void *p53 = p5300;
            Msg70 *a0;
            float v24;
            vec40[0] = 0.0f;
            *(const float *volatile *)&m->cameraPosition.position = vec40;

            v24 = s1->f24;
            a0 = m;

            m70.cameraPosition.object = p53;
            vec40[1] = v24;
            vec40[2] = 0.0f;
            func_01B0ED18(&a0->cameraPosition);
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
        switch (func_001AF358()) {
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
        __asm__ volatile("");
        {
            /* DEBT(REG): Keep initial height 200.0 in f0 for the controller store. */
            register float f200 __asm__("$f0") = 200.0f;
            s32 k1000 = 0x3E8;
            float f40 = 40.0f;
            float f100;
            float *vp;
            Msg70 *a0;

            /* DEBT(ORDER): Make the integer 1000 depend on the materialized 200.0 height. */
            __asm__("" : "+r"(k1000) : "f"(f200));
            /* DEBT(ORDER): Order the 40.0 scale after the integer 1000. */
            __asm__("" : "+f"(f40) : "r"(k1000));
            m = &m70;
            /* DEBT(ORDER): Form the message address after the 40.0 scale. */
            __asm__("" : "+r"(m) : "f"(f40));
            f100 = 100.0f;

            vp = vec40;
            /* DEBT(ORDER): Form the vector address after the 100.0 height. */
            __asm__("" : "+r"(vp) : "f"(f100));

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
            func_01B0ED18(&a0->cameraPosition);
        }
        m70.cameraAngle.angle = s1->cameraAngle;
        m70.cameraAngle.object = p5300;
        func_01B0EC88(&m->cameraAngle);
        m70.range.object = p5300;
        m->range.distance = 786.0f;
        m70.range.rate = 0.0f;
        m70.range.mode = 0;
        func_01B0EE68(&m->range);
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
        /* DEBT(REG): Use f3 for controller+0x1C through the addition and the x-coordinate store. */
        register float v1c __asm__("$f3") = s1->f1C;
        float v20a = s1->f20;
        float c15 = 1.5f;
        float c10 = 1.0f;
        s32 cameraAngle;
        /* DEBT(REG): Use f0 for the 0.7 decrement shared by the two coordinate updates. */
        register float c07 __asm__("$f0");
        float a2;
        s32 w20;
        float a1;
        s32 w24;
        float v20b;
        /* DEBT(ORDER): Materialize both controller floats before updating either one. */
        __asm__("" : "+f"(v1c), "+f"(v20a));

        v1c = v1c + c15;
        cameraAngle = s1->cameraAngle;
        /* DEBT(ORDER): Keep the loaded controller integer live before reducing the speed. */
        __asm__ volatile("" : "+r"(cameraAngle));
        v20a = v20a - c10;
        c07 = 0.7f;

        cameraAngle = (s32)((u32)cameraAngle - 0x10U);
        /* DEBT(ORDER): Materialize the decremented integer before writing updated controller fields. */
        __asm__ volatile("" : "+r"(cameraAngle));
        *(float volatile *)&s1->f1C = v1c;
        *(float volatile *)&s1->f20 = v20a;
        s1->cameraAngle = cameraAngle;
        a2 = p7220->translation[2];
        w20 = *(s32 volatile *)&p7780->w20;
        a1 = *(float volatile *)&p7220->translation[1];
        a2 = a2 - c07;
        w24 = *(s32 volatile *)&p7780->w24;
        w20 = (s32)((u32)w20 - 1U);
        *(float volatile *)&vec40[0] = v1c;
        /* DEBT(ORDER): Separate the vector x store from the y-coordinate decrement. */
        __asm__ volatile("");
        a1 = a1 - c07;
        w24 = (s32)((u32)w24 + 0x48U);
        /* DEBT(ORDER): Keep the advanced y rotation live before storing the x rotation. */
        __asm__ volatile("" : "+r"(w24));
        *(s32 volatile *)&p7780->w20 = w20;
        v20b = *(float volatile *)&s1->f20;
        *(s32 volatile *)&p7780->w24 = w24;
        *(float volatile *)&p7220->translation[2] = a2;
        *(float volatile *)&vec40[1] = v20b;
        *(float volatile *)&p7220->translation[1] = a1;
        vec40[2] = 0.0f;
        break;
    }

    case 410: {
        Msg70 *m;
        p80e0->state = 0;
        p7220->source = &D_01B00AB0;
        func_002DD0B0(p71d0[1].translation, p52c0->position);
        {
            float fm40 = -40.0f;
            /* DEBT(REG): Use a1 for the vector address stored in the state 410 ED18 message. */
            register float *vp __asm__("$5");
            float fm14;
            s32 k3000;
            /* DEBT(REG): Use v1 for the 0x1000 y rotation in state 410. */
            register s32 k1000 __asm__("$3");
            void *p53;
            Msg70 *a0;

            m = &m70;

            vp = vec40;

            fm14 = -14.0f;

            *(float volatile *)&p71d0->translation[2] = fm40;
            k3000 = -0x3000;

            *(const float *volatile *)&m->cameraPosition.position = vp;
            k1000 = 0x1000;

            *(float volatile *)&p7420->coord[1] = fm14;
            p53 = &D_01B05300;
            *(float volatile *)&p7420->coord[2] = 0.0f;
            *(float volatile *)&p7420->coord[0] = 0.0f;
            a0 = m;

            *(s32 volatile *)&p7780->w20 = k3000;
            *(s32 volatile *)&p7780->w24 = k1000;
            *(s32 volatile *)&p7780->w28 = 0;
            *(float volatile *)p71d0->translation = 0.0f;
            *(float volatile *)&p71d0->translation[1] = 0.0f;
            vec40[0] = 0.0f;
            vec40[1] = 0.0f;
            vec40[2] = 0.0f;

            m70.cameraPosition.object = p53;
            func_01B0ED18(&a0->cameraPosition);
        }
        m70.range.object = p5300;
        m->range.distance = 786.0f;
        m70.range.rate = 0.0f;
        m70.range.mode = 0;
        func_01B0EE68(&m->range);
        m70.cameraAngle.angle = 0;
        m70.cameraAngle.object = p5300;
        func_01B0EC88(&m->cameraAngle);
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
            /* DEBT(REG): Use a1 for the vector address stored in the state 400 ED18 message. */
            register float *vp __asm__("$5");
            float fm14;
            s32 k3000;
            /* DEBT(REG): Use v1 for the 0x1000 y rotation in state 400. */
            register s32 k1000 __asm__("$3");
            void *p53;
            Msg70 *a0;
            /* DEBT(ORDER): Materialize the state 400 message address before preparing the -80.0 displacement. */
            __asm__("" : "+r"(m));
            /* DEBT(ORDER): Tie the -80.0 displacement to the prepared ED18 message address. */
            __asm__("" : "+f"(fm80) : "r"(m));
            vp = vec40;

            fm14 = -14.0f;

            p71d0->translation[2] = fm80;
            k3000 = -0x3000;

            m->cameraPosition.position = vp;
            k1000 = 0x1000;

            *(float volatile *)&p7420->coord[1] = fm14;
            p53 = &D_01B05300;
            *(float volatile *)&p7420->coord[2] = 0.0f;
            *(float volatile *)&p7420->coord[0] = 0.0f;
            a0 = m;

            *(s32 volatile *)&p7780->w20 = k3000;
            *(s32 volatile *)&p7780->w24 = k1000;
            *(s32 volatile *)&p7780->w28 = 0;
            *(float volatile *)p71d0->translation = 0.0f;
            *(float volatile *)&p71d0->translation[1] = 0.0f;
            vec40[0] = 0.0f;
            vec40[1] = 0.0f;
            vec40[2] = 0.0f;

            m70.cameraPosition.object = p53;
            func_01B0ED18(&a0->cameraPosition);
        }
        m70.range.object = p5300;
        m->range.distance = 786.0f;
        m70.range.rate = 0.0f;
        m70.range.mode = 0;
        func_01B0EE68(&m->range);
        m70.cameraAngle.object = p5300;
        m70.cameraAngle.angle = 0;
        func_01B0EC88(&m->cameraAngle);
        m70.setTarget.object = p5300;
        m70.setTarget.target = p52c0;
        func_01B0EA28(&m->setTarget);
        s1->state++;
        break;
    }
    case 401: {
        Msg70 *m = &m70;
        m70.cameraValue.object = p5300;
        m->cameraValue.value = 0.9f;
        func_01B0EAE0(&m->cameraValue);
        s1->state++;
        /* fallthrough */
    }
    case 402:
        p52c0->sampleTime += 7.0f;
        if (p52c0->flags & 1) {
            p7220->source = &D_01B00AB0;
            func_002DD0B0(p7220->translation, p52c0->position);
            m70.setTarget.object = p5300;
            m70.setTarget.target = p7220;
            func_01B0EA28(&m70.setTarget);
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
                func_01B0EAE0(&a->cameraValue);
            } while (0);
        }
        f80 = p71d0[1].translation;
        func_002DD0B0(f80, p6df0 + 0x20);
        {
            Msg70 *m = &m70;
            m70.characterPosition.object = p7090;
            m->characterPosition.position = vec40;
            func_01B11998(&m->characterPosition);
        }
        /* func_01B11998 replaces the character position y with Ch_GetJimen. */
        p7220->translation[1] = vec40[1] - 20.0f;
        func_002DCF48(mat00, D_01B08030.matrix);
        func_002DCE08(p7420->coord, mat00, f80);
        p7780->w20 = 0x2000;
        p7780->w24 = -0x1000;
        p7780->w28 = 0;
        p71d0->translation[2] = 150.0f;
        p71d0->translation[0] = 0.0f;
        s1->state++;
        /* DEBT(ORDER): Separate the state increment from the final y-coordinate clear. */
        __asm__ volatile("");
        p71d0->translation[1] = 0.0f;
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
        func_01B1ADC8(&mB4);
        break;
    }

    s1->timer = (s32)((u32)s1->timer + 1U);
    s1->updateCount++;
}
