/* PAL overlay 09307 at 0x01B02F58. */
#include "common.h"
#include "ovl_resident.h"
#include "externs.h"

typedef union {
    void *ptr;
    s32 i;
    float f;
    s16 h[2];
    u8 b[4];
} Word;

typedef struct {
    u8 pad00[0x18];
    u32 state;
    u8 pad1c[0xc];
    s32 frames, ticks;
} Work_09307_01b02f58;

typedef struct {
    void *self;
    Work_09307_01b02f58 *work;
} Task_09307_01b02f58;

typedef struct {
    u8 pad00[0x20];
    float f20, f24, f28, f2C;
} Vec30;

typedef struct ObjCT { u8 dummy; } ObjCT;
typedef struct ObjDT { u8 dummy; } ObjDT;
typedef struct ObjET { u8 dummy; } ObjET;
typedef struct ObjPT { u8 dummy; } ObjPT;

typedef struct MsgCAB8 {
    void *node;
    void *a78;
    ObjCT *p7C0;
    ObjDT *p820;
    ObjET *p7F0;
} MsgCAB8;

typedef struct MsgA2C8 {
    ObjET *obj;
    void *a78;
    ObjCT *p1130;
} MsgA2C8;

typedef struct MsgB200 {
    void *node;
    void *a78;
    void *b850;
    ObjCT *pos;
    ObjDT *rot;
    Vec30 *scale;
} MsgB200;

typedef struct MsgE1D8 {
    ObjET *obj;
    void *a98;
    ObjCT *node;
    ObjPT *p3;
    void *p570;
    s32 flag;
} MsgE1D8;

typedef struct MsgD968 {
    ObjET *obj;
    void *a78;
    ObjCT *node;
    ObjDT *p07C0;
    ObjPT *d690;
    s32 flag;
} MsgD968;

#define FIELD(base, type, off) (*(type *)((u8 *)(base) + (off)))

extern ObjPT *D_01B00690;
extern s32 D_01B0069C;
extern u8 D_01B007E0[];
extern u8 D_01B007F0[];
extern u8 D_01B010A0[];
extern u8 D_01B01130[];
extern u8 D_01B01170[];
extern u8 D_01B01320[];
extern Vec30 D_01B013A0[6];
extern u8 D_01B01580[];
extern u8 D_01B01820[];
extern u8 D_01B01970[];
extern u8 D_01B01C10[];
extern u8 D_01B01D10[];
extern u8 D_01B01E10[];
extern u8 D_01B02010[2][0x38];
extern u8 D_01B02080[];
extern u8 D_01B10570[];
extern ObjPT *D_01B1059C;

extern void func_01B0CAB8(void *);
extern void EgoBonePos_init(void *);
extern void func_01B08DE0(void *);
extern void func_01B0A2C8(void *);
extern void func_01B05010(void *);
extern void func_01B04F68(void *);
extern void func_01B055C0(void *);
extern void ego_regurgitate_spit_start(void *);
extern void EgoChrAng_init(void *);
extern void func_01B0D930(void *);
extern void func_01B0D968(void *);
extern void func_01B08ED8(void *);
extern float Ch_GetDataScale(void *);
extern s32 MsEffectCheckMotion(s32);
extern void MsEffectEndMotion(s32, s32);

static __inline__ void call_8ed8(void *obj) { void *m = obj; func_01B08ED8(&m); }
static __inline__ void call_f230(void *obj) { void *m = obj; EgoListItm_unlink(&m); }

typedef union {
    u8 *p;
    s32 i;
    u32 u;
} Reg2F58; /* DEBT(TYPE): unpinned split shifts $v0/$v1 parity in case 0 and case 10 */

void ego_regurgitate_scene_task(Task_09307_01b02f58 *task)
{
    register Reg2F58 hv1b __asm__("$3"); /* DEBT(REG): keep D_01B01000/D_01B01360/0xC/0x01B00000 in $v1 to match retail v0/v1 parity in case 0 and case 10 */
    register Reg2F58 r2 __asm__("$2"); /* DEBT(REG): keep D_01B0069C, D_01B01000 base, and state=10 in $v0 to match retail v0/v1 parity */
    Word packet[20];
    Work_09307_01b02f58 *work = task->work;
    Word *p4;

    switch (work->state) {
    case 0: {
        u8 *hv1 = (u8 *)0x01B00000;
        u8 *pA78;
        u8 *h18;
        register u8 *h20 __asm__("$20"); /* DEBT(REG): pin D_01B010A0 high half to $s4 to prevent local-alloc swap with $s3/$s5 */
        register u8 *h19 __asm__("$19"); /* DEBT(REG): pin D_01B01320 high half to $s3 to prevent local-alloc swap with $s4 */
        register u8 *h22 __asm__("$22"); /* DEBT(REG): pin D_01B01130 high half to $s6 to prevent local-alloc swap with p1400 ($s5) */
        u8 *hv0;
        u8 *v0_1000;
        u8 *h16;
        Vec30 *p1490;
        u8 *p1170;
        u8 *p10a0;
        u8 *p1130;
        u8 *p1320;
        Word *a0;
        Vec30 *p1400;
        float f20;
        float scale;
        __asm__ volatile("" : "+r"(hv1)); /* DEBT(ORDER): split D_01B0069C hi/lo so lui v1 precedes lui s1 in case 0 entry */
        r2.i = *(s32 *)(hv1 + 0x69C);
        pA78 = D_01B00A78;
        h18 = (u8 *)0x01B00000;
        h22 = (u8 *)0x01B00000;
        __asm__ volatile("" : "+r"(h18), "+r"(h22)); /* DEBT(ORDER): schedule lui s2/s6 before sw v0,8(sp) */
        packet[2].i = r2.i;
        h20 = (u8 *)0x01B00000;
        hv0 = (u8 *)0x01B00000;
        h19 = (u8 *)0x01B00000;
        __asm__ volatile("" : "+r"(h20), "+r"(hv0), "+r"(h19)); /* DEBT(ORDER): schedule lui s4/v0/s3 before addiu v0,4096 */
        v0_1000 = hv0 + 0x1000;
        h16 = (u8 *)0x01B00000;
        __asm__ volatile("" : "+r"(h16)); /* DEBT(ORDER): keep lui s0 after addiu v0,4096 */
        p1490 = (Vec30 *)(h16 + 0x1490);
        p1170 = h18 + 0x1170;
        p10a0 = h20 + 0x10A0;
        p1130 = h22 + 0x1130;
        p1320 = h19 + 0x1320;
        __asm__("" : "+r"(p1490)); /* DEBT(ORDER): keep addiu s0,5264 before addiu s2/s4/s6/s3 */
        a0 = &packet[0];
        __asm__ volatile("" : "+r"(a0)); /* DEBT(ORDER): place move a0,sp before sw v0,0(sp) and addiu s5,s0,-144 */
        packet[0].ptr = v0_1000;
        p1400 = p1490 - 3;
        packet[1].ptr = pA78;
        packet[3].b[0] = 0;
        func_01B055C0(a0);

        f20 = 1.0f;
        p4 = &packet[4];
        {
            MsgCAB8 *m = (MsgCAB8 *)p4;
            m->a78 = pA78;
            m->p7C0 = (ObjCT *)D_01B007C0;
            m->p820 = (ObjDT *)D_01B00820;
            m->p7F0 = (ObjET *)D_01B007F0;
            ((MsgCAB8 *)&packet[4])->node = p1170;
            func_01B0CAB8(m);
        }

        {
            Word *a0c = &packet[0];
            void *v0c;
            hv1b.p = D_01B01000;
            __asm__("" : "+r"(hv1b)); /* DEBT(ORDER): prevent +0x58 offset folding into lw 4184(v1) */
            v0c = FIELD(hv1b.p, void *, 0x58);
            hv1b.i = 0xC;
            FIELD(p1170, s32, 0x154) = hv1b.i;
            FIELD(p1170, void *, 0x150) = v0c;
            packet[0].ptr = p1490;
            packet[1].ptr = pA78;
            func_01B08360(a0c);
        }

        packet[0].ptr = p1320;
        p1490->f28 = 15.0f;
        packet[2].ptr = p1490;
        *(s32 *)&p1490->f20 = 0;
        *(s32 *)&p1490->f24 = 0;
        __asm__("" : "+f"(f20) : "m"(*(s32 *)&p1490->f20), "m"(*(s32 *)&p1490->f24)); /* DEBT(ORDER): keep swc1 $f20,44(s0) after sw zero,32/36(s0) */
        p1490->f2C = f20;
        packet[1].ptr = pA78;
        packet[3].ptr = p1170;
        func_01B08DE0(&packet[0]);

        {
            u8 *p12d0;
            s32 kC;
            Word *a0h;
            packet[2].ptr = MsGetChrHandle(D_01B0069C);
            p12d0 = D_01B012D0;
            kC = 0xC;
            __asm__(""); /* DEBT(ORDER): keep sw v0,8(sp) and li v0,12 before sw v1,0(sp) and sw v0,12(sp) */
            packet[0].ptr = p12d0;
            a0h = &packet[0];
            packet[3].i = kC;
            packet[1].ptr = pA78;
            EgoBonePos_init(a0h);
        }

        packet[0].ptr = p1130;
        packet[1].ptr = pA78;
        EgoChrAng_init(&packet[0]);

        {
            Word *a0d = &packet[0];
            u8 id = (u8)D_01B0069C;
            MsgA2C8 *m = (MsgA2C8 *)&packet[0];
            __asm__ volatile("" : "+r"(a0d)); /* DEBT(ORDER): place move a0,sp before lbu v0,1692(v1) and sw s6,8(sp) */
            m->p1130 = (ObjCT *)p1130;
            FIELD(p1130, u8, 0x34) = id;
            m->obj = (ObjET *)p10a0;
            m->a78 = pA78;
            func_01B0A2C8(a0d);
        }

        FIELD(p10a0, s32, 0x30) = 0x1555;
        FIELD(p10a0, s32, 0x34) = 0;
        FIELD(p10a0, s32, 0x38) = 0;
        packet[0].ptr = p1400;
        packet[1].ptr = pA78;
        func_01B08360(&packet[0]);

        r2.p = (u8 *)0x01B00000;
        *(s32 *)&p1400->f20 = 0;
        __asm__("" : "+r"(r2)); /* DEBT(ORDER): split D_01B01000 hi/lo around sw zero,32(s5) and prevent +0x58 fold */
        r2.p += 0x1000;
        __asm__("" : : "r"(r2)); /* DEBT(ORDER): keep addiu v0,4096 before sw zero,36(s5) */
        *(s32 *)&p1400->f24 = 0;
        scale = Ch_GetDataScale(FIELD(r2.p, void *, 0x58));

        {
            float q = -15.0f / scale;
            p1400->f2C = f20;
            {
                Word *a0g;
                hv1b.p = D_01B01360;
                packet[0].ptr = hv1b.p;
                packet[1].ptr = pA78;
                a0g = &packet[0];
                packet[2].ptr = p1400;
                __asm__ volatile("" : "+r"(a0g)); /* DEBT(ORDER): order sw s5,8(sp) before sw s2,12(sp) after move a0,sp */
                packet[3].ptr = p1170;
                p1400->f28 = q;
                func_01B08DE0(a0g);
            }
        }

        ego_regurgitate_spit_start(D_01B02080);
        r2.u = 10;
        work->state = r2.u;
        goto case10_body; /* DEBT(GOTO): skip redundant address setup on fallthrough to case 10 */
    }
    case 10:
        p4 = &packet[4];
    case10_body: {
        Word *p8;

        {
            hv1b.p = (u8 *)0x01B00000;
            __asm__("" : "+r"(hv1b)); /* DEBT(ORDER): keep lui v1,0x1b0 before li a1,186 and prevent GCSE hoisting of D_01B00690 */
            MsEffectSetMotion(*(s32 *)(hv1b.p + 0x69C), 0xBA);
        }
        p8 = &packet[8];
        p8[0].ptr = D_01B00AC0;
        p8[2].ptr = D_01B007E0;
        p8[1].ptr = p4;
        effect_calc_target_group_center(p8);

        {
            Word *a0;
            u8 *p1000;
            hv1b.p = (u8 *)0x01B00000;
            a0 = &packet[0];
            __asm__ volatile("" : "+r"(hv1b), "+r"(a0)); /* DEBT(ORDER): keep move a0,sp between lui v1 and addiu v0,v1,4096 before sw s7,8(sp) */
            p1000 = hv1b.p + 0x1000;
            packet[2].ptr = p4;
            hv1b.i = -0x71C;
            packet[0].ptr = p1000;
            packet[3].i = hv1b.i;
            func_01B05010(a0);
        }

        {
            float f0 = 0.0f;
            float f1;
            void *v0;
            float f2;
            register Word *a0 __asm__("$4") = p8; /* DEBT(REG): pin a0=$4 so move a0,s0 issues immediately after mtc1 zero,$f0 */
            f1 = packet[1].f;
            v0 = packet[0].ptr;
            f2 = 0.02f;
            packet[4].f = f0;
            __asm__ volatile("" : "+r"(a0)); /* DEBT(ORDER): place move a0,s0 before lwc1 $f1,4(sp) and lw v0,0(sp) */
            packet[5].f = f1;
            packet[7].f = f0;
            __asm__(""); /* DEBT(ORDER): keep swc1 $f0,28(sp) before swc1 $f0,24(sp) */
            packet[6].f = f0;
            packet[8].ptr = v0;
            p8[2].f = f2;
            p8[1].ptr = p4;
            func_01B04F68(a0);
        }
        work->ticks = 0;
        work->state++;
        /* fall through */
    }
    case 11:
        if (work->ticks >= 5) {
            Vec30 *p13A0 = &D_01B013A0[0];
            Word *p8 = &packet[8];
            u8 *p0A78 = D_01B00A78;
            u8 *p1580 = D_01B01580;
            u8 *p1C10 = D_01B01C10;
            u8 *p12D0 = D_01B012D0;
            u8 *p10A0 = D_01B010A0;

            packet[8].ptr = p13A0;
            p8[1].ptr = p0A78;
            func_01B08360(p8);

            {
                float f0 = 1.0f;
                float f1 = 0.05f;
                MsgB200 *m = (MsgB200 *)&packet[12];
                p13A0->f20 = f0;
                p13A0->f24 = f0;
                p13A0->f28 = f0;
                p13A0->f2C = f1;
                ((MsgB200 *)&packet[12])->node = p1580;
                m->a78 = p0A78;
                m->b850 = D_01B00850;
                ((MsgB200 *)&packet[12])->pos = (ObjCT *)p12D0;
                ((MsgB200 *)&packet[12])->rot = (ObjDT *)p10A0;
                ((MsgB200 *)&packet[12])->scale = p13A0;
                func_01B0B200(m);
            }

            {
                MsgE1D8 *m = (MsgE1D8 *)p8;
                FIELD(p1580, s8, 0x14C) = 1;
                ((MsgE1D8 *)&packet[8])->obj = (ObjET *)p1C10;
                m->a98 = D_01B00A98;
                ((MsgE1D8 *)&packet[8])->node = (ObjCT *)p1580;
                ((MsgE1D8 *)&packet[8])->p3 = D_01B1059C;
                m->p570 = D_01B10570;
                m->flag = 3;
                func_01B0E1D8(m);
            }

            {
                ObjPT *d690 = D_01B00690;
                u8 *p2010 = D_01B02010[0];
                u8 *p07C0 = D_01B007C0;
                u8 *p2048 = p2010 + 0x38;

                packet[8].ptr = p2010;
                packet[12].ptr = d690;
                p8[1].ptr = p0A78;
                packet[10].ptr = p1580;
                p8[3].ptr = p07C0;
                packet[13].i = 0;
                func_01B0D968(p8);

                packet[8].ptr = p2010;
                packet[9].i = 0;
                func_01B0D930(p8);

                {
                    MsgD968 *m = (MsgD968 *)p8;
                    ObjPT *d690b = D_01B00690;
                    ((MsgD968 *)&packet[8])->obj = (ObjET *)p2048;
                    m->a78 = p0A78;
                    ((MsgD968 *)&packet[8])->node = (ObjCT *)p1580;
                    m->p07C0 = (ObjDT *)p07C0;
                    ((MsgD968 *)&packet[8])->d690 = d690b;
                    m->flag = 1;
                    func_01B0D968(m);
                }

                packet[8].ptr = p2048;
                packet[9].i = 0;
                func_01B0D930(p8);
            }

            work->ticks = 0;
            work->state++;
        }
        break;
    case 12:
        if (work->ticks >= 25) {
            work->state = 60;
            work->ticks = 0;
        }
        break;
    case 60:
        if (work->ticks >= 20) {
            Vec30 *p13D0 = &D_01B013A0[1];
            Word *p8 = &packet[8];
            register u8 *p0A78 __asm__("$18") = D_01B00A78; /* DEBT(REG): pin p0A78 to $s2; local-alloc assigns $s2 to p1360 due to shorter live range without pin */
            u8 *p1820 = D_01B01820;
            u8 *p1D10 = D_01B01D10;
            u8 *p1360 = D_01B01360;

            packet[8].ptr = p13D0;
            p8[1].ptr = p0A78;
            func_01B08360(p8);

            {
                float f0 = 1.0f;
                MsgB200 *m = (MsgB200 *)p8;
                p13D0->f20 = f0;
                p13D0->f24 = f0;
                p13D0->f28 = f0;
                p13D0->f2C = f0;
                ((MsgB200 *)&packet[8])->node = p1820;
                m->a78 = p0A78;
                m->b850 = D_01B00850;
                ((MsgB200 *)&packet[8])->pos = (ObjCT *)p1360;
                m->rot = (ObjDT *)D_01B00820;
                ((MsgB200 *)&packet[8])->scale = p13D0;
                func_01B0B200(m);
            }

            {
                MsgE1D8 *m = (MsgE1D8 *)p8;
                FIELD(p1820, s8, 0x14C) = 1;
                ((MsgE1D8 *)&packet[8])->obj = (ObjET *)p1D10;
                m->a98 = D_01B00A98;
                ((MsgE1D8 *)&packet[8])->node = (ObjCT *)p1820;
                ((MsgE1D8 *)&packet[8])->p3 = D_01B1059C;
                m->p570 = D_01B10570;
                ((MsgE1D8 *)&packet[8])->flag = 0;
                func_01B0E1D8(m);
            }

            work->ticks = 0;
            work->state++;
        }
        break;
    case 61:
        if (work->ticks >= 45) {
            Vec30 *p1430 = &D_01B013A0[3];
            Word *p8 = &packet[8];
            register u8 *p0A78 __asm__("$18") = D_01B00A78; /* DEBT(REG): pin p0A78 to $s2; local-alloc assigns $s2/$s3 to p12D0/p10A0 due to shorter live ranges */
            u8 *p1970 = D_01B01970;
            u8 *p1E10 = D_01B01E10;
            u8 *p12D0 = D_01B012D0;
            u8 *p10A0 = D_01B010A0;

            packet[8].ptr = p1430;
            p8[1].ptr = p0A78;
            func_01B08360(p8);

            {
                float f0 = 1.0f;
                float f1 = 0.12f;
                MsgB200 *m = (MsgB200 *)p8;
                p1430->f20 = f0;
                p1430->f24 = f0;
                p1430->f28 = f0;
                p1430->f2C = f1;
                ((MsgB200 *)&packet[8])->node = p1970;
                m->a78 = p0A78;
                m->b850 = D_01B00850;
                ((MsgB200 *)&packet[8])->pos = (ObjCT *)p12D0;
                ((MsgB200 *)&packet[8])->rot = (ObjDT *)p10A0;
                ((MsgB200 *)&packet[8])->scale = p1430;
                func_01B0B200(m);
            }

            {
                MsgE1D8 *m = (MsgE1D8 *)p8;
                FIELD(p1970, s8, 0x14C) = 1;
                ((MsgE1D8 *)&packet[8])->obj = (ObjET *)p1E10;
                m->a98 = D_01B00A98;
                ((MsgE1D8 *)&packet[8])->node = (ObjCT *)p1970;
                ((MsgE1D8 *)&packet[8])->p3 = D_01B1059C;
                m->p570 = D_01B10570;
                m->flag = 1;
                func_01B0E1D8(m);
            }

            *(void **)(p1970 - 0x10) = D_01B01520;
            call_8ed8(D_01B01360);
            work->ticks = 0;
            work->state++;
        }
        break;
    case 62:
        if (work->ticks >= 12)
            work->state = 63;
        break;
    case 63:
        if (MsEffectCheckMotion(D_01B0069C)) {
            MsEffectEndMotion(D_01B0069C, 0);
            work->state = 10000;
        }
        break;
    case 10000:
        call_f230(task->self);
        break;
    }
    work->ticks++;
}
