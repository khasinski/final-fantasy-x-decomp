#include "transform_node_init.h"
/* EE Battle-Effect Overlay: group 0x11, file 09141
 * .text: 0x01B01778..0x01B019E4 (1 function, 620B).
 */
#include "p6_overlay.h"
#include "ovl_9141_types.h"
#include "externs.h"

typedef struct {
    u8 pad00[0x20];
    u8 b20[0x100];      /* 0x20 */
    u8 b120[0x20];      /* 0x120 */
    u8 b140[0x10];      /* 0x140 */
    u8 b150[0x20];      /* 0x150 */
    float f170;         /* 0x170 */
    float f174;         /* 0x174 */
    float f178;         /* 0x178 */
    float f17C;         /* 0x17C */
    u8 b180[0x150];     /* 0x180 */
    float f2D0;         /* 0x2D0 */
    u16 h2D4;           /* 0x2D4 */
} Ovl9141Eff;

typedef struct {
    void *p0;
    void *p1;
    u32 w2;
    u8 b3;
} Ovl9141Msg3138;

extern u8 D_01B00600[];
extern u8 D_01B008B8[];
extern u8 D_01B00940[];
extern u8 D_01B00B20[];
extern u8 D_01B00B90[];
extern Ovl9141ObjC30 D_01B00C30;
extern u8 D_01B0D800[];
extern void *D_01B0D82C;

extern void ego_multi_hit_strike_damage_fade_task_095s(void *);
extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);
extern void func_01B03138(void *);
extern void func_01B06B90(void *);
extern void func_01B02E98(void *);
extern void func_01B09300(ComponentTransformInit *msg);
extern void func_01B0B460(void *);
extern void func_01B0ABF0(void *);
extern void func_01B0ABB8(void *);
extern void func_01B05ED8(void *);
extern void EgoBgVal_start_fade(void *);

void waterga_uw_start(Ovl9141Eff *eff)
{
    /* DEBT(PADDING): P6 message buffer with overlapping 16(sp) sub-message for 9300 */
    ComponentCommandBuffer message;
    ComponentTransformInit *command;

    message.words[0] = eff;
    message.words[1] = (void *)ego_multi_hit_strike_damage_fade_task_095s;
    message.words[2] = eff;
    EgoTask_init(message.words);

    message.words[0] = D_01B008A0;
    message.words[1] = eff;
    EgoTaskTag_push_back(message.words);

    eff->f2D0 = 0.0f;
    eff->h2D4 = 0;

    ((Ovl9141Msg3138 *)message.words)->p0 = D_01B00B90;
    ((Ovl9141Msg3138 *)message.words)->p1 = D_01B008B8;
    ((Ovl9141Msg3138 *)message.words)->w2 = D_01B004F0;
    ((Ovl9141Msg3138 *)message.words)->b3 = 0;
    func_01B03138(message.words);

    message.words[0] = eff->b120;
    message.words[1] = D_01B008B8;
    func_01B06B90(message.words);

    message.words[0] = D_01B00B90;
    message.words[1] = eff->b140;
    message.words[2] = 0;
    func_01B02E98(message.words);

    message.words[0] = eff->b150;
    message.words[1] = D_01B008B8;
    func_01B06B90(message.words);

    {
        /* DEBT(ORDER): Interleave the unit vector and command stores. */
        float f10 = 1.0f;
        void *p690 = D_01B00690;
        ComponentTransformInit *p16 = &message.setup.transform;
        /* DEBT(REG): Prepare the rotation pointer in a1 before storing the transform components. */
        register void *p940 __asm__("$5") = D_01B00940;
        message.setup.transform.object = (ComponentTransformNode *)eff->b180;
        *(volatile float *)&eff->f17C = f10;
        p16->componentData = p690;
        *(void *volatile *)&message.setup.transform.position = eff->b120;
        p16->rotation = p940;
        *(void *volatile *)&message.setup.transform.scale = eff->b150;
        *(volatile float *)&eff->f170 = f10;
        *(volatile float *)&eff->f174 = f10;
        *(volatile float *)&eff->f178 = f10;
        p16->parent = D_01B008B8;
        command = p16;
    }
    func_01B09300(command);

    message.words[0] = eff->b20;
    message.words[1] = D_01B008D8;
    message.words[2] = eff->b180;
    message.words[3] = D_01B0D82C;
    message.words[4] = D_01B0D800;
    message.words[5] = 0;
    func_01B0B460(message.words);

    message.words[0] = D_01B00B20;
    message.words[1] = D_01B008B8;
    message.words[2] = eff->b180;
    message.words[3] = D_01B00600;
    message.words[4] = D_01B004D8;
    message.words[5] = 0;
    func_01B0ABF0(message.words);

    message.words[0] = D_01B00B20;
    message.words[1] = 0;
    func_01B0ABB8(message.words);

    message.words[0] = D_01B00B20 + 0x38;
    message.words[1] = D_01B008B8;
    message.words[2] = eff->b180;
    message.words[3] = D_01B00600;
    message.words[4] = D_01B004D8;
    message.words[5] = (void *)1;
    func_01B0ABF0(message.words);

    message.words[0] = D_01B00B20 + 0x38;
    message.words[1] = 0;
    func_01B0ABB8(message.words);

    message.words[0] = &D_01B00C30;
    message.words[1] = D_01B008D8;
    func_01B05ED8(message.words);

    {
        float third = 1.0f / 3.0f;
        D_01B00C30.f60 = D_01B00C30.f64 = D_01B00C30.f68 = D_01B00C30.f6C = third;
        D_01B00C30.f34 = D_01B00C30.f38 = third;
        D_01B00C30.f30 = third;
    }
    message.words[0] = &D_01B00C30;
    ((float *)message.words)[2] = 0.1f;
    message.words[1] = 0;
    EgoBgVal_start_fade(message.words);
}
