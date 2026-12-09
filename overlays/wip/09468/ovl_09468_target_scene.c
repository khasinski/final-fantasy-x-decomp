#include "vector_ops.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;
    int frame;
    u8 pad20[8];
    u16 hidden[32], hiddenCount;
    u8 pad6a[2], first[0x38], second[0x38];
} Scene;

typedef struct {
    void *handle;
    Scene *scene;
} Task;

typedef union {
    void *p[8];
    int i[8];
    float f[8];
    u8 b[32];
} Args;

typedef struct {
    u8 pad00[0x74];
    int actor;
    u8 pad78[0x28];
} Target;

typedef struct {
    Target targets[8];
    u8 pad500[0x20];
    int count;
} TargetGroup;

extern TargetGroup D_01B00C20;
extern int D_01B00734, D_01B00738, D_01B0073C;
extern u8 D_01B00748[], D_01B008C0[], D_01B008F0[], D_01B00B18[], D_01B00B38[];
extern u8 D_01B01220[], D_01B01470[], D_01B0C5E0[];
extern void *D_01B00730, *D_01B0C60C;
extern float D_01B00880[], D_01B01160[], D_01B01180[], D_01B00B60[];
extern void func_002B2C50(int), func_00118058(int);
extern void func_002DD0B0(void *, void *), func_001E4C30(int, float);
extern int MsEffectGetTargetFlag(int);
extern void MsGetChrBtlPos(int, float *);
extern u8 *MsGetBattleList(int, int *);
extern void MsSetChrTransparent(int, int, float);
extern void func_001C5E90(int, int, int);
extern void func_01B02D68(void *), func_01B07D70(void *), func_01B070B8(void *),
    func_01B0A7E8(void *), func_01B0A7B0(void *), func_01B08EF8(void *),
    func_01B02AC8(void *), func_01B071E8(void *), func_01B072C8(void *), func_01B0B2A0(void *);

static __inline__ void fadeColor(float value)
{
    /* DEBT(ORDER): Preserve the compiler-visible volatile access at this point. */
    volatile float *color = D_01B00B60;
    color[0x6c / 4] = value;
    color[0x68 / 4] = value;
    color[0x64 / 4] = value;
    color[0x60 / 4] = value;
    color[0x38 / 4] = value;
    color[0x34 / 4] = value;
    color[0x30 / 4] = value;
}

void func_01B01CA8(Task *incoming)
{
    /* DEBT(REG): Keep task in $17 for the assignment to Scene *scene. */
    register Task *task __asm__("$17") = incoming;
    struct {
        Args args;
        float position[4], sum[4], origin[4];
    } frame;
    /* DEBT(REG): Keep group in $22 for the assignment to frame.args.p[0]. */
    register TargetGroup *group __asm__("$22") = &D_01B00C20;
    int listCount;
    void *handle;
    Scene *scene = task->scene;
    int i, j;
dispatch:
    switch (scene->state) {
    case 0: {
        /* DEBT(REG): Keep count in $21 for the assignment to reciprocal. */
        register int count __asm__("$21") = 0;
        /* DEBT(REG): Keep i in $19 for the assignment from D_01B00734. */
        register int i __asm__("$19");
        float reciprocal;
        /* DEBT(REG): Keep base in $29 for the MsGetChrBtlPos operands. */
        register u8 *base __asm__("$29") = (u8 *)&frame;
        /* DEBT(REG): Keep pos in $18 for the OVL_VEC3_OP operands. */
        register float *pos __asm__("$18") = frame.position;
        func_002B2C50(1);
        func_00118058(0);
        frame.args.p[0] = group;
        frame.args.p[1] = D_01B00B18;
        frame.args.i[2] = D_01B00734;
        frame.args.i[3] = 0;
        frame.args.b[16] = 1;
        func_01B02D68(&frame.args);
        frame.args.p[0] = D_01B01160;
        frame.args.p[1] = D_01B00B18;
        func_01B07D70(&frame.args);
        /* DEBT(ORDER): Keep base live across this point. */
        __asm__("" : "+r"(base));
        func_002DD0B0(frame.origin, D_01B00880);
        frame.sum[0] = 0;
        frame.sum[1] = 0;
        frame.sum[2] = 0;
        frame.sum[3] = 1;
        for (i = 0; i < D_01B0073C; i++) {
            u8 *actor = &D_01B00748[i];
            if (MsEffectGetTargetFlag(*actor)) {
                MsGetChrBtlPos(*actor, (float *)(base + 32));
                OVL_VEC3_OP("vsub", pos, pos, (float *)(base + 64));
                OVL_VEC3_OP("vadd", frame.sum, frame.sum, pos);
                count++;
            }
        }
        reciprocal = 1.0f / count;
        VU0_LQC2(31, 0, frame.sum);
        VU0_LQC2(29, 0, pos);
        VU0_QMTC2(30, reciprocal);
        VU0_OP("vmulx.xyz $vf29, $vf31, $vf30x");
        VU0_SQC2(29, 0, pos);
        OVL_VEC3_OP("vadd", D_01B01180, frame.origin, pos);
        D_01B01180[3] = 1;
        D_01B01160[9] -= 10;
        func_001E4C30(0, D_01B01160[8]);
        func_001E4C30(1, D_01B01160[9]);
        func_001E4C30(2, D_01B01160[10]);
        frame.args.p[0] = D_01B00B60;
        frame.args.p[1] = D_01B00B38;
        func_01B070B8(&frame.args);
        D_01B00B60[8] = 1;
        D_01B00B60[15] = D_01B00B60[14] = D_01B00B60[13] = D_01B00B60[12] =
            D_01B00B60[11] = D_01B00B60[10] = D_01B00B60[9] = 1;
        frame.args.p[0] = scene->first;
        frame.args.p[1] = D_01B00B18;
        frame.args.p[2] = D_01B008F0;
        frame.args.p[3] = D_01B01160;
        frame.args.p[4] = D_01B00730;
        frame.args.i[5] = 0;
        func_01B0A7E8(&frame.args);
        frame.args.p[0] = scene->first;
        frame.args.p[1] = 0;
        func_01B0A7B0(&frame.args);
        scene->state = 70;
    }
    case 70:
        frame.args.p[0] = (D_01B01160 + 12);
        frame.args.p[1] = D_01B00B18;
        func_01B07D70(&frame.args);
        (D_01B01160 + 12)[10] = 1;
        (D_01B01160 + 12)[8] = 1;
        (D_01B01160 + 12)[9] = 1;
        (D_01B01160 + 12)[11] = 0.56f;
        frame.args.p[0] = D_01B01220;
        frame.args.p[1] = D_01B00B18;
        frame.args.p[2] = D_01B008F0;
        frame.args.p[3] = D_01B01160;
        frame.args.p[4] = D_01B008C0;
        frame.args.p[5] = (D_01B01160 + 12);
        func_01B08EF8(&frame.args);
        frame.args.p[0] = D_01B01470;
        frame.args.p[1] = D_01B00B38;
        frame.args.p[2] = D_01B01220;
        frame.args.p[3] = D_01B0C60C;
        frame.args.p[4] = D_01B0C5E0;
        frame.args.p[5] = 0;
        func_01B02AC8(&frame.args);
        frame.args.p[0] = D_01B00B60;
        frame.args.p[1] = 0;
        frame.args.f[2] = 0.0133333337f;
        fadeColor(0);
        func_01B071E8(&frame.args);
        scene->state++;
        scene->frame = 0;
        break;
    case 71:
        if (scene->frame >= 50) {
            u8 *list;
            /* DEBT(REG): Keep i in $3 for the test (i = 0; i < listCount;). */
            register int i __asm__("$3");
            scene->hiddenCount = 0;
            list = MsGetBattleList(16, &listCount);
            for (i = 0; i < listCount;) {
                int next = i + 1;
                /* DEBT(REG): Keep nextActorPtr in $17 for the assignment to list. */
                register u8 *nextActorPtr __asm__("$17") = list + 1;
                for (j = 0; j < group->count; j++)
                    if (group->targets[j].actor == *list)
                        goto nextActor;
                MsSetChrTransparent(*list, 25, 0.0f);
                scene->hidden[scene->hiddenCount] = *list;
                scene->hiddenCount++;
nextActor:
                list = nextActorPtr;
                i = next;
            }
            scene->state++;
            scene->frame = 0;
        }
        break;
    case 72:
        if (scene->frame >= 4) {
            scene->state = 80;
            goto dispatch;
        }
        break;
    case 80:
        scene->state = 81;
        scene->frame = 0;
        break;
    case 81:
        if (scene->frame >= 82) {
            frame.args.p[0] = scene->second;
            frame.args.p[1] = D_01B00B18;
            frame.args.p[2] = D_01B008F0;
            frame.args.p[3] = D_01B01160;
            frame.args.p[4] = D_01B00730;
            frame.args.i[5] = 1;
            func_01B0A7E8(&frame.args);
            frame.args.p[0] = scene->second;
            frame.args.p[1] = 0;
            func_01B0A7B0(&frame.args);
            scene->state = 60;
            goto dispatch;
        }
        break;
    case 60:
        scene->state = 61;
        scene->frame = 0;
        break;
    case 61:
        if (scene->frame >= 80) {
            for (i = 0; i < scene->hiddenCount; i++)
                MsSetChrTransparent(scene->hidden[i], 15, 1.0f);
            func_001C5E90(D_01B00738, -5, 0);
            scene->state++;
            scene->frame = 0;
        }
        break;
    case 62:
        if (scene->frame >= 15) {
            frame.args.p[0] = D_01B00B60;
            frame.args.p[1] = 0;
            frame.args.f[2] = 0.05f;
            frame.args.f[3] = 1;
            fadeColor(1);
            func_01B072C8(&frame.args);
            scene->state = 10000;
            goto dispatch;
        }
        break;
    case 10000:
        func_002B2C50(0);
        handle = task->handle;
        func_01B0B2A0(&handle);
        break;
    }
    scene->frame++;
}
