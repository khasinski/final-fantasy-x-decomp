/* Group 11 effect 09208. State controller at 0x01B0DFA0.
 * WIP: the outer dispatch has 33 explicit state values. Call signatures,
 * local variable lifetimes and compiler scheduling still need verification.
 */
#include "common.h"
#include "../../transform_node_init.h"

typedef float f32;
typedef double f64;
typedef struct {
    u8 pad00[0x18];
    u32 state;
    u8 pad1C[0x0C];
    s32 totalFrames;
    s32 stateFrames;
    float position[4];
    float savedVector[4];
} SceneController;

typedef struct {
    void *node;
    SceneController *object;
} EffectUpdate;
#define FIELD(base, type, offset) (*(type)((u8 *)(base) + (offset)))

#ifndef NULL
#define NULL ((void *)0)
#endif

extern void func_0014D3F0(int, int, void *);
extern int func_001AF358(void);
extern int func_001B6790(int, float *);
extern int MsSetChrPos(u8, float *);
extern int func_001C5E90(int, int, int);
extern void func_001CE2F0(int, int);
extern u8 MsGetSummonerNum(u8);
extern void func_00282060(void *, int, int);
extern void *func_002B49A0(int, int, int);
extern void func_002DD020(void *, void *, void *);
extern void func_002DD0B0(void *, void *);
extern void func_01B0CD88(void *);
extern void func_01B0FCC8(void *);
extern void func_01B0FD48(void *);
extern void func_01B0FE70(void *);
extern void func_01B0FED8(void *);
extern void func_01B11A10(void *);
extern void func_01B11AD0(void *);
extern void func_01B11CB8(void *);
extern void func_01B11D20(void *);
extern void func_01B11D90(void *);
extern void func_01B11EE0(void *);
extern void func_01B11F68(void *);
extern void func_01B11FF0(void *);
extern void func_01B125C0(void *);
typedef struct {
    void *object;
    s32 mode;
    float colorRate;
    float scalarRate;
} ColorAndScalarFade;

extern void func_01B12628(ColorAndScalarFade *);
extern void func_01B126B0(void *);
typedef struct {
    void *object;
    float rate;
    int mode;
} ColorFadeSetup;

extern void func_01B128A8(ColorFadeSetup *);
extern void func_01B128F8(ColorFadeSetup *);
extern void func_01B13830(void *);
extern void func_01B13D38(void *);
extern void func_01B13DD8(void *);
extern int func_01B13EE0(void *);
extern void func_01B16AD8(void *);
typedef struct {
    void *object;
    int mode;
    float rate;
} LightFadeSetup;

extern void func_01B16C08(LightFadeSetup *);
typedef struct {
    LightFadeSetup fade;
    float alpha;
} LightFadeWithAlpha;

extern void func_01B16CE8(LightFadeWithAlpha *);
extern int func_01B17790(void *);
extern void func_01B17C60(void *);
extern void func_01B18FB0(void *);
extern void func_01B19000(void *);
extern void func_01B190A8(void *);
extern void func_01B1A868(TransformNodeInit *);
extern void func_01B1B6E0(void *);
extern void func_01B1B718(void *);
extern void func_01B1BF88(void *);
extern void func_01B1BFD8(void *);
extern void func_01B1C0E0(void *);
extern void func_01B1CFE0(void *);
extern unsigned char D_01B09140[];
extern unsigned char D_01B08B40[];
typedef struct {
    u8 pad00[0x20];
    float start[4];
    float end[4];
} SceneFadeColors;

extern SceneFadeColors D_01B08D40;
extern int D_01B00904;
extern unsigned char D_01B00CF0[];
extern unsigned char D_01B08E00[];
extern unsigned char D_01B00D30[];
extern unsigned char D_01B07240[];
extern unsigned char D_01B00910;
extern unsigned char D_01B08C00[];
extern unsigned char D_01B00A50[];
extern unsigned char D_01B00A20[];
extern unsigned char D_01B089E0[];
extern unsigned char D_01B09560[];
extern unsigned char D_01B08EA0[];
extern unsigned char D_01B08F40[];
extern unsigned char D_01B08F90[];
extern unsigned char D_01B06FE0[];
extern unsigned char D_01B07030[];
extern unsigned char D_01B00D70[];
extern unsigned char D_01B025D0[];
extern unsigned char D_01B06F20[];
extern unsigned char D_01B00860[];
extern unsigned char D_01B06F80[];
extern unsigned char D_01B008B0[];
extern unsigned char D_01B07080[];
extern unsigned char D_01B070C0[];
extern unsigned char D_01B0BC08[];
extern int D_01B00848;
extern unsigned char D_01B00AB0[];
extern unsigned char D_01B0B8C0[];
extern int D_01B0B9F0;
extern unsigned char D_01B09080[];
extern unsigned char D_01B095C0[];
extern unsigned char D_01B0AAC0[];
extern int D_01B1E36C;
extern unsigned char D_01B1E340[];
extern unsigned char D_01B091A0[];
extern int D_01B00854;
extern unsigned char D_01B09B00[];
extern unsigned char D_01B0AEC0[];
extern unsigned char D_01B09170[];
extern int D_01B00850;
extern unsigned char D_01B099B0[];
extern unsigned char D_01B0ADC0[];
extern int D_01B0BC68;
extern unsigned char D_01B090B0[];
extern unsigned char D_01B09710[];
extern unsigned char D_01B0ABC0[];
extern unsigned char D_01B090E0[];
extern unsigned char D_01B09110[];
extern unsigned char D_01B09860[];
extern unsigned char D_01B0ACC0[];
extern unsigned char D_01B0B8F8[];
extern int D_01B0BC20;
extern unsigned char D_01B09200[];
extern unsigned char D_01B09C50[];
extern unsigned char D_01B0AFC0[];
extern int D_01B0BA28;
extern unsigned char D_01B0B930[];
extern unsigned char D_01B0B9A0[];
extern unsigned char D_01B0B968[];
extern unsigned char D_01B08C40[];

void ovl_09208_dfa0(EffectUpdate *update)
{
    union {
        union {
            void *pointer;
            u32 word;
            s32 integer;
            u8 byte;
        } slots[8];
        ColorAndScalarFade colorAndScalar;
        ColorFadeSetup color;
        LightFadeSetup light;
        LightFadeWithAlpha lightAlpha;
        TransformNodeInit transform;
    } command __attribute__((aligned(16)));
    void *nodeArgs[28] __attribute__((aligned(16)));
    s32 temp_2;
    s32 var_2;
    s32 var_4;
    u32 state;
    u8 *temp_30;
    SceneController *object;

    temp_30 = D_01B09140 + 0x90;
    object = update->object;
loop_1:
    state = object->state;
    switch (state) {
    default:
        var_4 = object->stateFrames;
        break;
    case 0x0:
        if (MsGetSummonerNum(D_01B00904) == 0xFF) {
            command.slots[1].pointer = D_01B00CF0;
            command.slots[2].integer = 1;
            command.slots[0].pointer = D_01B08E00;
            command.slots[3].byte = 0;
            func_01B13D38(&command);
        } else {
            temp_2 = MsGetSummonerNum(D_01B00904);
            command.slots[1].pointer = D_01B00CF0;
            command.slots[2].word = temp_2;
            command.slots[0].pointer = D_01B08E00;
            command.slots[3].byte = 0;
            func_01B13D38(&command);
        }
        command.slots[0].pointer = D_01B08B40;
        command.slots[1].pointer = D_01B00D30;
        func_01B16AD8(&command);
        FIELD(D_01B08B40, f32 *, 0x30) = 0.3f;
        FIELD(D_01B08B40, f32 *, 0x6C) = 0.3f;
        FIELD(D_01B08B40, f32 *, 0x68) = 0.3f;
        FIELD(D_01B08B40, f32 *, 0x64) = 0.3f;
        FIELD(D_01B08B40, f32 *, 0x60) = 0.3f;
        FIELD(D_01B08B40, f32 *, 0x38) = 0.3f;
        FIELD(D_01B08B40, f32 *, 0x34) = 0.3f;
        {
            command.light.rate = 0.02f;
            command.light.object = D_01B08B40;
            command.light.mode = 0;
            func_01B16C08(&command.light);
        }
        {
            float offset[4] __attribute__((aligned(16)));
            float adjusted[4] __attribute__((aligned(16)));
            void *effectVector = D_01B07240 + 0x16B0;

            offset[0] = 0.0f;
            offset[1] = 0.0f;
            offset[2] = 0.0f;
            offset[3] = 0.0f;
            func_001B6790(D_01B00910, object->position);
            func_002DD0B0(object->savedVector, effectVector);
            if (func_001AF358() == 0x01590000) {
                offset[2] += 80.0f;
                func_002DD020(adjusted, object->position, offset);
                MsSetChrPos(D_01B00910, adjusted);
                func_002DD020(effectVector, effectVector, offset);
            }
        }
        command.slots[0].pointer = D_01B08C00;
        command.slots[1].pointer = D_01B00CF0;
        command.slots[2].pointer = D_01B07240;
        func_01B0FED8(&command);
        {
            command.transform.scale = D_01B00A50;
            command.transform.parent = D_01B00CF0;
            command.transform.position = D_01B00A20;
            command.transform.object = D_01B089E0;
            command.transform.rotation = D_01B09560;
            func_01B1A868(&command.transform);
        }
        command.slots[1].pointer = D_01B00CF0;
        FIELD(D_01B089E0, s32 *, 0x150) = (s32)FIELD(D_01B08EA0, s32 *, 0x58);
        FIELD(D_01B089E0, s32 *, 0x154) = 0x72;
        command.slots[2].pointer = D_01B089E0;
        command.slots[0].pointer = D_01B08F40;
        func_01B17C60(&command);
        command.slots[1].pointer = D_01B00CF0;
        FIELD(D_01B08F40, f32 *, 0x30) = -0.05f;
        FIELD(D_01B08F40, f32 *, 0x34) = 3.8f;
        FIELD(D_01B08F40, f32 *, 0x38) = -0.1f;
        command.slots[0].pointer = D_01B08F90;
        command.slots[2].pointer = D_01B089E0;
        func_01B17C60(&command);
        command.slots[1].pointer = D_01B00CF0;
        FIELD(D_01B08F90, f32 *, 0x30) = -0.55f;
        FIELD(D_01B08F90, f32 *, 0x34) = 15.0f;
        FIELD(D_01B08F90, f32 *, 0x38) = -0.1f;
        command.slots[0].pointer = D_01B06FE0;
        command.slots[2].pointer = D_01B08C00;
        command.slots[3].word = 0;
        func_01B11D20(&command);
        command.slots[1].pointer = D_01B00CF0;
        command.slots[0].pointer = D_01B07030;
        command.slots[2].pointer = D_01B08F90;
        command.slots[3].pointer = D_01B06FE0;
        func_01B11D20(&command);
        func_00282060(D_01B00D70, 1, 0x80);
        func_00282060(D_01B025D0, 4, 0x60);
        command.slots[1].pointer = D_01B00D30;
        command.slots[0].pointer = D_01B06F20;
        command.slots[2].pointer = D_01B07030;
        command.slots[3].pointer = D_01B08F40;
        command.slots[4].pointer = D_01B00D70;
        command.slots[5].pointer = D_01B00860;
        command.slots[6].pointer = D_01B089E0;
        func_01B11A10(&command);
        command.slots[1].pointer = D_01B00D30;
        command.slots[0].pointer = D_01B06F80;
        command.slots[2].pointer = D_01B07030;
        command.slots[3].pointer = D_01B08F40;
        command.slots[4].pointer = D_01B025D0;
        command.slots[5].pointer = D_01B008B0;
        command.slots[6].pointer = D_01B089E0;
        func_01B11A10(&command);
        command.slots[1].pointer = D_01B00D30;
        command.slots[0].pointer = D_01B07080;
        command.slots[2].pointer = D_01B06F20;
        func_01B0FCC8(&command);
        command.slots[1].pointer = D_01B00D30;
        command.slots[0].pointer = D_01B070C0;
        command.slots[2].pointer = D_01B06F20;
        func_01B0FCC8(&command);
        func_01B0CD88(D_01B0BC08);
        command.slots[1].pointer = D_01B00CF0;
        command.slots[2].pointer = D_01B00AB0;
        command.slots[4].word = (u32)D_01B00848;
        command.slots[0].pointer = D_01B0B8C0;
        command.slots[3].pointer = D_01B09140;
        command.slots[5].pointer = NULL;
        func_01B1B718(&command);
        command.slots[0].pointer = D_01B0B8C0;
        command.slots[1].word = 0;
        func_01B1B6E0(&command);
        D_01B0B9F0 = 0xA;
        object->state = 0xAU;
        object->stateFrames = 0;
        goto loop_1;
    case 0xA:
        var_4 = object->stateFrames;
        if (var_4 >= 0xF) {
            func_0014D3F0(7, 0, func_002B49A0(D_01B00848, 5, 0));
        block_97:
            var_4 = object->stateFrames;
        block_98:
            object->state = (u32)(object->state + 1);
        }
        break;
    case 0xB:
        var_4 = object->stateFrames;
        if (var_4 >= 0x19) {
            command.slots[0].pointer = D_01B09080;
            command.slots[1].pointer = D_01B00CF0;
            func_01B17790(&command);
            command.slots[0].pointer = D_01B095C0;
            command.slots[2].pointer = D_01B00AB0;
            FIELD(D_01B09080, f32 *, 0x28) = 1.0f;
            FIELD(D_01B09080, f32 *, 0x2C) = 0.080000006f;
            command.slots[1].pointer = D_01B00CF0;
            command.slots[3].pointer = D_01B08F40;
            command.slots[4].pointer = D_01B09560;
            command.slots[5].pointer = D_01B09080;
            FIELD(D_01B09080, f32 *, 0x20) = 1.0f;
            FIELD(D_01B09080, f32 *, 0x24) = 1.0f;
            func_01B18FB0(&command);
            command.slots[0].pointer = D_01B0AAC0;
            command.slots[1].pointer = D_01B00D30;
            command.slots[3].word = (u32)D_01B1E36C;
            command.slots[2].pointer = D_01B095C0;
            command.slots[4].pointer = D_01B1E340;
            command.slots[5].integer = 5;
            func_01B1BF88(&command);
            goto block_97;
        }
        break;
    case 0xC:
        var_4 = object->stateFrames;
        if (var_4 >= 0x35) {
            command.slots[0].pointer = temp_30;
            command.slots[1].pointer = D_01B00CF0;
            func_01B17790(&command);
            FIELD(temp_30, f32 *, 0x20) = 1.0f;
            FIELD(temp_30, f32 *, 0x2C) = 0.05f;
            FIELD(temp_30, f32 *, 0x24) = 1.0f;
            FIELD(temp_30, f32 *, 0x28) = 1.0f;
            command.slots[0].pointer = D_01B091A0;
            command.slots[1].pointer = D_01B00CF0;
            func_01B17790(&command);
            command.slots[0].pointer = D_01B08EA0;
            command.slots[1].word = (u32)D_01B00854;
            command.slots[2].pointer = D_01B091A0 + 0x20;
            func_01B13830(&command);
            command.slots[0].pointer = D_01B09B00;
            command.slots[2].pointer = D_01B00AB0;
            FIELD(D_01B091A0, f32 *, 0x2C) = 1.0f;
            command.slots[1].pointer = D_01B00CF0;
            command.slots[3].pointer = D_01B091A0;
            command.slots[4].pointer = D_01B09560;
            command.slots[5].pointer = temp_30;
            func_01B18FB0(&command);
            command.slots[0].pointer = D_01B0AEC0;
            command.slots[1].pointer = D_01B00D30;
            command.slots[3].word = (u32)D_01B1E36C;
            command.slots[2].pointer = D_01B09B00;
            command.slots[4].pointer = D_01B1E340;
            command.slots[5].integer = 8;
            func_01B1BF88(&command);
            goto block_97;
        }
        break;
    case 0xD:
        var_4 = object->stateFrames;
        if (var_4 >= 0x36) {
            command.slots[0].pointer = D_01B09170;
            command.slots[1].pointer = D_01B00CF0;
            func_01B17790(&command);
            command.slots[1].word = (u32)D_01B00850;
            command.slots[2].pointer = D_01B09170 + 0x20;
            command.slots[0].pointer = D_01B08EA0;
            func_01B13830(&command);
            command.slots[0].pointer = D_01B099B0;
            command.slots[2].pointer = D_01B00AB0;
            command.slots[1].pointer = D_01B00CF0;
            FIELD(D_01B09170, f32 *, 0x2C) = 1.0f;
            command.slots[3].pointer = D_01B09170;
            command.slots[4].pointer = D_01B09560;
            command.slots[5].pointer = temp_30;
            func_01B18FB0(&command);
            command.slots[1].pointer = D_01B00D30;
            command.slots[3].word = (u32)D_01B1E36C;
            command.slots[4].pointer = D_01B1E340;
            command.slots[5].integer = 8;
            command.slots[0].pointer = D_01B0ADC0;
            command.slots[2].pointer = D_01B099B0;
            func_01B1BF88(&command);
            object->state = 0x14U;
            goto loop_1;
        }
        break;
    case 0x14:
        object->stateFrames = 0;
        object->state = 0x15U;
    block_52:
        var_4 = object->stateFrames;
        if (var_4 >= 0xF) {
            D_01B0BC68 = 0x96;
            goto block_97;
        }
        break;
    case 0x15:
        goto block_52;
    case 0x16:
        var_4 = object->stateFrames;
        if (var_4 >= 0x14) {
            command.slots[0].pointer = D_01B090B0;
            command.slots[1].pointer = D_01B00CF0;
            func_01B17790(&command);
            command.slots[0].pointer = D_01B09710;
            command.slots[2].pointer = D_01B00AB0;
            FIELD(D_01B090B0, f32 *, 0x28) = 1.0f;
            FIELD(D_01B090B0, f32 *, 0x2C) = 0.03f;
            command.slots[1].pointer = D_01B00CF0;
            command.slots[3].pointer = D_01B08F40;
            command.slots[4].pointer = D_01B09560;
            command.slots[5].pointer = D_01B090B0;
            FIELD(D_01B090B0, f32 *, 0x20) = 1.0f;
            FIELD(D_01B090B0, f32 *, 0x24) = 1.0f;
            func_01B18FB0(&command);
            command.slots[0].pointer = D_01B0ABC0;
            command.slots[1].pointer = D_01B00D30;
            command.slots[3].word = (u32)D_01B1E36C;
            command.slots[2].pointer = D_01B09710;
            command.slots[4].pointer = D_01B1E340;
            command.slots[5].integer = 7;
            func_01B1BF88(&command);
            var_4 = 0;
            object->stateFrames = 0;
            goto block_98;
        }
        break;
    case 0x17:
        var_4 = object->stateFrames;
        if (var_4 >= 0x1E) {
            object->state = (u32)(state + 1);
        }
        break;
    case 0x18:
        var_4 = object->stateFrames;
        if (var_4 >= 0x49) {
            object->state = 0x1EU;
            goto loop_1;
        }
        break;
    case 0x1E:
        object->state = 0x1FU;
        object->stateFrames = 0;
    block_61:
        var_4 = object->stateFrames;
        if (var_4 >= 5) {
            D_01B0B9F0 = 0x1E;
            var_4 = 0;
            object->stateFrames = 0;
            goto block_98;
        }
        break;
    case 0x1F:
        goto block_61;
    case 0x20:
        var_4 = object->stateFrames;
        if (var_4 >= 9) {
            command.slots[0].pointer = &D_01B08D40;
            command.slots[1].pointer = D_01B00D30;
            func_01B126B0(&command);
            D_01B08D40.end[0] = 255.0f;
            D_01B08D40.start[3] = 128.0f;
            command.color.object = &D_01B08D40;
            command.color.rate = 1.0f / 24.0f;
            D_01B08D40.start[2] = 255.0f;
            D_01B08D40.start[1] = 255.0f;
            D_01B08D40.start[0] = 255.0f;
            D_01B08D40.end[2] = 255.0f;
            D_01B08D40.end[1] = 255.0f;
            D_01B08D40.end[3] = 0.0f;
            command.color.mode = 1;
            func_01B128A8(&command.color);
            command.slots[0].pointer = D_01B090E0;
            command.slots[1].pointer = D_01B00CF0;
            func_01B17790(&command);
            func_002DD0B0(D_01B090E0 + 0x20, D_01B08F40 + 0x20);
            command.slots[0].pointer = D_01B09110;
            command.slots[1].pointer = D_01B00CF0;
            func_01B17790(&command);
            command.slots[0].pointer = D_01B09860;
            FIELD(D_01B09110, f32 *, 0x2C) = 0.048f;
            command.slots[4].pointer = D_01B09560;
            command.slots[5].pointer = D_01B09110;
            FIELD(D_01B09110, f32 *, 0x20) = 1.0f;
            FIELD(D_01B09110, f32 *, 0x24) = 1.0f;
            FIELD(D_01B09110, f32 *, 0x28) = 1.0f;
            command.slots[1].pointer = D_01B00CF0;
            command.slots[2].pointer = D_01B00AB0;
            command.slots[3].pointer = D_01B08F40;
            func_01B18FB0(&command);
            command.slots[0].pointer = D_01B0ACC0;
            command.slots[2].pointer = D_01B09860;
            command.slots[3].word = (u32)D_01B1E36C;
            command.slots[4].pointer = D_01B1E340;
            command.slots[5].integer = 2;
            command.slots[1].pointer = D_01B00D30;
            func_01B1BF88(&command);
            FIELD(temp_30, f32 *, 0x28) = 1.0f;
            FIELD(temp_30, f32 *, 0x2C) = 0.4f;
            FIELD(temp_30, f32 *, 0x20) = 1.0f;
            FIELD(temp_30, f32 *, 0x24) = 1.0f;
            FIELD(D_01B099B0, u8 **, 0x140) = D_01B08F40;
            nodeArgs[0] = D_01B0ADC0;
            func_01B1BFD8(&nodeArgs[0]);
            command.slots[0].pointer = D_01B0ADC0;
            command.slots[1].pointer = D_01B00D30;
            command.slots[2].pointer = D_01B099B0;
            command.slots[3].word = (u32)D_01B1E36C;
            command.slots[4].pointer = D_01B1E340;
            command.slots[5].integer = 9;
            func_01B1BF88(&command);
            command.slots[1].pointer = D_01B00CF0;
            command.slots[2].pointer = D_01B00AB0;
            command.slots[3].pointer = D_01B08F40;
            command.slots[4].word = (u32)D_01B00848;
            command.slots[5].integer = 1;
            command.slots[0].pointer = D_01B0B8F8;
            func_01B1B718(&command);
            command.slots[0].pointer = D_01B0B8F8;
            command.slots[1].word = 0;
            func_01B1B6E0(&command);
            D_01B0BC20 = 0xA;
            var_4 = 0;
            object->stateFrames = 0;
            goto block_98;
        }
        break;
    case 0x21:
        var_4 = object->stateFrames;
        if (var_4 >= 0xF) {
            object->state = 0x28U;
            goto loop_1;
        }
        break;
    case 0x28:
        command.slots[0].pointer = D_01B09200;
        command.slots[1].pointer = D_01B00CF0;
        func_01B17790(&command);
        command.slots[0].pointer = D_01B09C50;
        command.slots[2].pointer = D_01B00AB0;
        FIELD(D_01B09200, f32 *, 0x28) = 1.0f;
        FIELD(D_01B09200, f32 *, 0x2C) = 0.12f;
        command.slots[1].pointer = D_01B00CF0;
        command.slots[3].pointer = D_01B08C00;
        command.slots[4].pointer = D_01B09560;
        command.slots[5].pointer = D_01B09200;
        FIELD(D_01B09200, f32 *, 0x20) = 1.0f;
        FIELD(D_01B09200, f32 *, 0x24) = 1.0f;
        func_01B18FB0(&command);
        command.slots[0].pointer = D_01B0AFC0;
        command.slots[1].pointer = D_01B00D30;
        command.slots[3].word = (u32)D_01B1E36C;
        command.slots[2].pointer = D_01B09C50;
        command.slots[4].pointer = D_01B1E340;
        command.slots[5].integer = 3;
        func_01B1BF88(&command);
        D_01B0BA28 = 0x1E;
        var_4 = 0;
        object->stateFrames = 0;
        goto block_98;
    case 0x29:
        var_4 = object->stateFrames;
        if (var_4 >= 0x1E) {
            D_01B0BC68 = 0xC8;
            goto block_97;
        }
        break;
    case 0x2A:
        var_4 = object->stateFrames;
        if (var_4 >= 0x32) {
            D_01B0B9F0 = 0x32;
            goto block_97;
        }
        break;
    case 0x2B:
        var_4 = object->stateFrames;
        if (var_4 >= 0x46) {
            D_01B0BA28 = 0xA;
            D_01B0BC68 = 0xB4;
            var_4 = 0;
            object->stateFrames = 0;
            goto block_98;
        }
        break;
    case 0x2C:
        var_4 = object->stateFrames;
        if (var_4 >= 0x78) {
            object->state = 0x32U;
            goto loop_1;
        }
        break;
    case 0x32:
        object->state = 0x33U;
    block_76:
        func_0014D3F0(7, 1, func_002B49A0(D_01B00848, 5, 0));
        D_01B0BC68 = 0x19A;
        FIELD(D_01B09080, f32 *, 0x28) = 1.0f;
        FIELD(D_01B09080, f32 *, 0x2C) = 0.0385f;
        FIELD(D_01B09080, f32 *, 0x20) = 1.0f;
        FIELD(D_01B09080, f32 *, 0x24) = 1.0f;
        nodeArgs[1] = D_01B0AAC0;
        func_01B1BFD8(&nodeArgs[1]);
        command.slots[0].pointer = D_01B0AAC0;
        command.slots[1].pointer = D_01B00D30;
        command.slots[3].word = (u32)D_01B1E36C;
        command.slots[2].pointer = D_01B095C0;
        command.slots[4].pointer = D_01B1E340;
        command.slots[5].integer = 4;
        func_01B1BF88(&command);
        command.slots[1].pointer = D_01B00CF0;
        command.slots[2].pointer = D_01B00AB0;
        command.slots[3].pointer = D_01B08F40;
        command.slots[4].word = (u32)D_01B00848;
        command.slots[5].integer = 2;
        command.slots[0].pointer = D_01B0B930;
        func_01B1B718(&command);
        command.slots[0].pointer = D_01B0B930;
        command.slots[1].word = 0;
        func_01B1B6E0(&command);
        var_4 = 0;
        object->stateFrames = 0;
        goto block_98;
    case 0x33:
        goto block_76;
    case 0x34:
        if (FIELD(D_01B09110, f32 *, 0x2C) > 0.03f) {
            FIELD(D_01B09110, f32 *, 0x2C) = (f32)(FIELD(D_01B09110, f32 *, 0x2C) - 0.001f);
        }
        var_4 = object->stateFrames;
        if (var_4 >= 0x43) {
            D_01B0BC20 = 0x1E;
            D_01B0BC68 = 0x190;
            D_01B0B9F0 = 0x3C;
            FIELD(temp_30, f32 *, 0x28) = 1.0f;
            FIELD(temp_30, f32 *, 0x2C) = 0.044999998f;
            FIELD(temp_30, f32 *, 0x20) = 1.0f;
            FIELD(temp_30, f32 *, 0x24) = 1.0f;
            FIELD(D_01B09B00, u8 **, 0x140) = D_01B07080;
            nodeArgs[2] = D_01B0AEC0;
            func_01B1BFD8(&nodeArgs[2]);
            command.slots[0].pointer = D_01B0AEC0;
            command.slots[1].pointer = D_01B00D30;
            command.slots[3].word = (u32)D_01B1E36C;
            command.slots[2].pointer = D_01B09B00;
            command.slots[4].pointer = D_01B1E340;
            command.slots[5].integer = 6;
            func_01B1BF88(&command);
            command.slots[1].pointer = D_01B00CF0;
            command.slots[2].pointer = D_01B00AB0;
            command.slots[3].pointer = D_01B07080;
            command.slots[4].word = (u32)D_01B00848;
            command.slots[5].integer = 5;
            command.slots[0].pointer = D_01B0B9A0;
            func_01B1B718(&command);
            command.slots[0].pointer = D_01B0B9A0;
            command.slots[1].word = 0;
            func_01B1B6E0(&command);
            goto block_97;
        }
        break;
    case 0x35:
        if (FIELD(D_01B07080, s32 *, 0x38) & 1) {
            nodeArgs[3] = D_01B0AEC0;
            func_01B1C0E0(&nodeArgs[3]);
            nodeArgs[4] = D_01B0AEC0;
            func_01B1BFD8(&nodeArgs[4]);
            nodeArgs[5] = D_01B09B00;
            func_01B190A8(&nodeArgs[5]);
            nodeArgs[6] = D_01B09B00;
            func_01B19000(&nodeArgs[6]);
            object->state = 0x3CU;
            goto loop_1;
        }
    block_102:
        var_4 = object->stateFrames;
        break;
    case 0x3C:
        object->state = 0x3DU;
    block_83:
        FIELD(temp_30, f32 *, 0x28) = 1.0f;
        FIELD(temp_30, f32 *, 0x2C) = 0.28f;
        FIELD(temp_30, f32 *, 0x20) = 1.0f;
        FIELD(temp_30, f32 *, 0x24) = 1.0f;
        func_002DD0B0(D_01B09170 + 0x20, D_01B07080 + 0x20);
        FIELD(D_01B099B0, u8 **, 0x140) = D_01B09170;
        nodeArgs[7] = D_01B0ADC0;
        func_01B1BFD8(&nodeArgs[7]);
        command.slots[0].pointer = D_01B0ADC0;
        command.slots[1].pointer = D_01B00D30;
        command.slots[3].word = (u32)D_01B1E36C;
        command.slots[4].pointer = D_01B1E340;
        command.slots[5].pointer = NULL;
        command.slots[2].pointer = D_01B099B0;
        func_01B1BF88(&command);
        command.slots[1].pointer = D_01B00CF0;
        command.slots[2].pointer = D_01B099B0;
        command.slots[3].pointer = D_01B00A20;
        command.slots[4].word = (u32)D_01B00848;
        command.slots[5].integer = 3;
        command.slots[0].pointer = D_01B0B968;
        func_01B1B718(&command);
        command.slots[0].pointer = D_01B0B968;
        command.slots[1].word = 0;
        func_01B1B6E0(&command);
        var_4 = 0;
        object->stateFrames = 0;
        goto block_98;
    case 0x3D:
        goto block_83;
    case 0x3E:
        var_4 = object->stateFrames;
        var_2 = var_4 < 0x1E;
        if (var_4 >= 8) {
            command.slots[2].pointer = D_01B09170;
            command.slots[1].pointer = D_01B00D30;
            command.slots[3].pointer = D_01B00AB0;
            command.slots[0].pointer = D_01B08C40;
            func_01B11F68(&command);
            FIELD(D_01B08C40, f32 *, 0x30) = 128.0f;
            FIELD(D_01B08C40, f32 *, 0x3C) = 64.0f;
            FIELD(D_01B08C40, f32 *, 0x60) = 1.0f;
            FIELD(D_01B08C40, f32 *, 0x64) = 0.9f;
            command.colorAndScalar.object = D_01B08C40;
            command.colorAndScalar.scalarRate = 1.0f / 29.0f;
            FIELD(D_01B08C40, f32 *, 0x28) = 64.0f;
            FIELD(D_01B08C40, f32 *, 0x24) = 64.0f;
            FIELD(D_01B08C40, f32 *, 0x20) = 64.0f;
            FIELD(D_01B08C40, s32 *, 0x2C) = 0;
            FIELD(D_01B08C40, f32 *, 0x38) = 128.0f;
            FIELD(D_01B08C40, f32 *, 0x34) = 128.0f;
            command.colorAndScalar.mode = 0;
            command.colorAndScalar.colorRate = 1.0f / 29.0f;
            func_01B12628(&command.colorAndScalar);
            var_4 = 0;
            object->stateFrames = 0;
            object->state = (u32)(object->state + 1);
        block_87:
            var_2 = var_4 < 0x1E;
        }
        if (var_2 == 0) {
            D_01B08D40.end[0] = 255.0f;
            D_01B08D40.end[3] = 128.0f;
            command.color.object = &D_01B08D40;
            command.color.rate = 1.0f / 30.0f;
            command.color.mode = 1;
            D_01B08D40.start[2] = 255.0f;
            D_01B08D40.start[1] = 255.0f;
            D_01B08D40.start[0] = 255.0f;
            D_01B08D40.start[3] = 0.0f;
            D_01B08D40.end[2] = 255.0f;
            D_01B08D40.end[1] = 255.0f;
            func_01B128F8(&command.color);
            goto block_97;
        }
        break;
    case 0x3F:
        var_4 = object->stateFrames;
        goto block_87;
    case 0x40:
        var_4 = object->stateFrames;
        if (var_4 >= 0x3A) {
            MsSetChrPos(D_01B00910, object->position);
            func_002DD0B0(D_01B07240 + 0x16B0, object->savedVector);
            object->state = 0x46U;
            goto loop_1;
        }
        break;
    case 0x46:
        func_001CE2F0(FIELD(D_01B08EA0, s32 *, 0x54), 0);
        D_01B0BA28 = 0x14;
        D_01B0BC68 = 0x2BC;
        var_4 = 0;
        object->stateFrames = 0;
        goto block_98;
    case 0x47:
        var_4 = object->stateFrames;
        if (var_4 > 0) {
            nodeArgs[8] = D_01B08C40;
            func_01B125C0(&nodeArgs[8]);
            nodeArgs[9] = D_01B08C40;
            func_01B11FF0(&nodeArgs[9]);
            nodeArgs[10] = D_01B0AFC0;
            func_01B1C0E0(&nodeArgs[10]);
            nodeArgs[11] = D_01B0AFC0;
            func_01B1BFD8(&nodeArgs[11]);
            nodeArgs[12] = D_01B0ADC0;
            func_01B1C0E0(&nodeArgs[12]);
            nodeArgs[13] = D_01B0ADC0;
            func_01B1BFD8(&nodeArgs[13]);
            nodeArgs[14] = D_01B07080;
            func_01B0FE70(&nodeArgs[14]);
            nodeArgs[15] = D_01B07080;
            func_01B0FD48(&nodeArgs[15]);
            nodeArgs[16] = D_01B070C0;
            func_01B0FE70(&nodeArgs[16]);
            nodeArgs[17] = D_01B070C0;
            func_01B0FD48(&nodeArgs[17]);
            nodeArgs[18] = D_01B06F20;
            func_01B11CB8(&nodeArgs[18]);
            nodeArgs[19] = D_01B06F20;
            func_01B11AD0(&nodeArgs[19]);
            nodeArgs[20] = D_01B06F80;
            func_01B11CB8(&nodeArgs[20]);
            nodeArgs[21] = D_01B06F80;
            func_01B11AD0(&nodeArgs[21]);
            nodeArgs[22] = D_01B06FE0;
            func_01B11EE0(&nodeArgs[22]);
            nodeArgs[23] = D_01B06FE0;
            func_01B11D90(&nodeArgs[23]);
            nodeArgs[24] = D_01B07030;
            func_01B11EE0(&nodeArgs[24]);
            nodeArgs[25] = D_01B07030;
            func_01B11D90(&nodeArgs[25]);
            goto block_97;
        }
        break;
    case 0x48:
        var_4 = object->stateFrames;
        if (var_4 >= 2) {
            D_01B08D40.end[0] = 255.0f;
            D_01B08D40.start[3] = 128.0f;
            command.color.object = &D_01B08D40;
            command.color.rate = 0.1f;
            command.color.mode = 1;
            D_01B08D40.start[2] = 255.0f;
            D_01B08D40.start[1] = 255.0f;
            D_01B08D40.start[0] = 255.0f;
            D_01B08D40.end[2] = 255.0f;
            D_01B08D40.end[1] = 255.0f;
            D_01B08D40.end[3] = 0.0f;
            func_01B128F8(&command.color);
            func_001C5E90(D_01B00904, -5, 0);
            command.lightAlpha.fade.object = D_01B08B40;
            command.lightAlpha.fade.rate = 0.02f;
            command.lightAlpha.alpha = 1.0f;
            FIELD(D_01B08B40, f32 *, 0x6C) = 1.0f;
            FIELD(D_01B08B40, f32 *, 0x68) = 1.0f;
            FIELD(D_01B08B40, f32 *, 0x64) = 1.0f;
            FIELD(D_01B08B40, f32 *, 0x60) = 1.0f;
            FIELD(D_01B08B40, f32 *, 0x38) = 1.0f;
            FIELD(D_01B08B40, f32 *, 0x34) = 1.0f;
            FIELD(D_01B08B40, f32 *, 0x30) = 1.0f;
            command.lightAlpha.fade.mode = 0;
            func_01B16CE8(&command.lightAlpha);
            goto block_97;
        }
        break;
    case 0x49:
        var_4 = object->stateFrames;
        if (var_4 >= 0x32) {
            object->state = 0x2710U;
            goto loop_1;
        }
        break;
    case 0x2710:
        D_01B0BA28 = (s32)state;
        D_01B0BC68 = (s32)state;
        D_01B0B9F0 = (s32)state;
        D_01B0BC20 = (s32)state;
        nodeArgs[26] = D_01B08E00;
        func_01B13EE0(&nodeArgs[26]);
        nodeArgs[27] = D_01B08E00;
        func_01B13DD8(&nodeArgs[27]);
        {
            void *link = update->node;
            func_01B1CFE0(&link);
        }
        goto block_102;
    }
    object->stateFrames = (s32)(var_4 + 1);
    object->totalFrames = (s32)(object->totalFrames + 1);
}