/* Unmatched work in progress. ee-gcc2.9-991111-01 -O2. Original 1792 B, compiled 1848 B.
 * Recovered the state machine and argument blocks. Stack layout and scheduling need further comparison.
 */
#include "common.h"
#include "ovl_resident.h"
typedef struct {
    char pad00[0x18];
    u32 state;
    char pad1C[0xC];
    int counter28;
    int counter2C;
    int count;
    u8 **nodes;
} State_09317_32e0;
typedef struct {
    void *vtable;
    State_09317_32e0 *state;
} Context;
typedef struct Args Args;
extern int D_01B005D0;
extern unsigned char D_01B009A8[];
extern unsigned char D_01B00FE0[];
extern unsigned char D_01B01140[];
extern unsigned char D_01B01270[];
extern unsigned char D_01B012A0[];
extern unsigned char D_01B016C0[];
extern unsigned char D_01B01E00[];
extern unsigned char D_01B01140_a[];
void func_01B047A8(Args *);
void func_01B06508(Args *);
void func_01B065E8(Args *);
void func_01B06738(Args *);
void func_01B06818(Args *);
void func_01B068C0(Args *);
void func_01B068F8(Args *);
void func_01B06968(Args *);
void func_01B069D8(Args *);
void func_01B06A10(Args *);
void func_01B06A48(Args *);
void func_01B06AE8(Args *);
void func_01B06BF0(Args *);
void func_01B097E8(Args *);
void func_01B09CB8(Args *);
void func_01B0A970(Args *);
void func_01B0CAD0(Args *);
void func_01B0DB28(Args *);
void func_01B032E0(Context *context);

extern u8 D_01B00F20[];

typedef union {
    void *p;
    int i;
    float f;
    u8 byte[4];
} FrameSlot32E0;

void func_01B032E0(Context *context) {
    register void *a3 __asm__("$7"); /* DEBT(REG): pin to match ee-gcc allocation */
    register s32 a2 __asm__("$6"); /* DEBT(REG): pin to match ee-gcc allocation */
    register u8 *r_5_1 __asm__("$5"); /* DEBT(REG): pin to match ee-gcc allocation */
    register u8 *r_2_1 __asm__("$2"); /* DEBT(REG): pin to match ee-gcc allocation */
    register u8 *ha0 __asm__("$4"); /* DEBT(REG): pin to match ee-gcc allocation */
    register u8 *hv1 __asm__("$3"); /* DEBT(REG): pin to match ee-gcc allocation */
    FrameSlot32E0 frame[28];
    State_09317_32e0 *state;
    s32 index;
    s32 node_index;
    u8 *scale;
    u8 *effect;
    u8 *effect_scale;
    u8 *position;
    u8 *rotation;
    u8 *p1E00;
    u8 *node;

    state = context->state;
loop_1:
    switch (state->state) {
    case 0x0:
        frame[0].p = D_01B01140;
        frame[1].p = D_01B009A8;
        frame[2].i = 0x14;
        frame[3].byte[0] = 0;
        func_01B06A48((Args *)&frame[0]);
        state->counter2C = 0;
        state->state = 0x3C;
        break;
    case 0x3C:
        if (state->counter2C >= 0x1E) {
            state->state = 0x3D;
        }
        break;
    case 0x3D: {
        u8 *p1140 = D_01B01140;
        u8 *p1270 = D_01B01270;
        frame[1].i = 0x68;
        frame[0].p = p1140;
        func_01B065E8((Args *)&frame[0]);
        frame[0].p = p1140;
        frame[1].p = p1270 + 0x20;
        func_01B06968((Args *)&frame[0]);
        state->state++;
        break;
    }
    case 0x3E:
        frame[0].p = D_01B01140;
        func_01B06508((Args *)&frame[0]);
        if (frame[1].i != 0) {
            state->state = 0xA;
            goto loop_1; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        }
        break;
    case 0xA: {
        u8 *a1;
        float f0;
        FrameSlot32E0 *a0;
        r_5_1 = (u8 *)0x01B00000;
        hv1 = D_01B01140;
        r_2_1 = (u8 *)&frame[4];
        __asm__ volatile("" : "+r"(r_5_1), "+r"(r_2_1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        frame[4].p = hv1;
        a1 = r_5_1 + 0x1270;
        a2 = 0xB0;
        f0 = 50.0f;
        __asm__ volatile("" : "+r"(a1) : "r"(a2), "f"(f0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        a1 += 0x20;
        ((FrameSlot32E0 *)r_2_1)[1].i = a2;
        frame[6].p = a1;
        a0 = (FrameSlot32E0 *)r_2_1;
        __asm__ volatile("" : "+r"(a0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        ((FrameSlot32E0 *)r_2_1)[3].f = f0;
        func_01B068F8((Args *)a0);
        state->state++;
        break;
    }
    case 0xB:
        frame[4].p = D_01B01140;
        func_01B06508((Args *)&frame[4]);
        if (frame[5].i != 0) {
            state->state = 0x14;
            goto loop_1; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        }
        break;
    case 0x14:
        r_5_1 = (u8 *)&frame[8];
        frame[8].p = D_01B01140;
        ((FrameSlot32E0 *)r_5_1)[1].i = 0xB1;
        func_01B065E8((Args *)r_5_1);
        state->counter2C = 0;
        state->state++;
        break;
    case 0x15:
        if (state->counter2C >= 5) {
            u8 *p12A0;
            u8 *p09A8;
            FrameSlot32E0 *p8;
            u8 *p0FE0;
            u8 *p16C0;
            u8 *p1140;
            s32 idx;
            u8 *sc;
            float f20;
            {
                p12A0 = D_01B012A0;
                ha0 = D_01B01E00;
                p8 = &frame[8];
                p09A8 = D_01B009A8;
                p1E00 = ha0;
                frame[8].p = p12A0;
                __asm__ volatile("" : "+r"(ha0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                hv1 = D_01B016C0;
                r_2_1 = D_01B00FE0;
                p0FE0 = r_2_1;
                p16C0 = hv1;
                p1140 = D_01B01140_a;
            }
            p8[1].p = p09A8;
            f20 = 1.0f;
            __asm__("" : "+f"(f20)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            func_01B097E8((Args *)p8);
            sc = p12A0 + 0x30;
            __asm__ volatile("" : "+r"(p12A0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            frame[8].p = p1140;
            frame[9].p = p12A0 + 0x20;
            func_01B068C0((Args *)p8);
            idx = 0;
            {
                float f0 = *(float *)(p12A0 + 0x24);
                void *a0;
                float f1;
                a0 = p8;
                f1 = 0.1f;
                *(float *)(p12A0 + 0x2C) = f20;
                f0 -= f1;
                frame[8].p = p0FE0;
                p8[1].p = p09A8;
                *(float *)(p12A0 + 0x24) = f0;
                func_01B09CB8((Args *)a0);
            }
            frame[8].p = p1140;
            frame[9].p = p0FE0 + 0x20;
            func_01B069D8((Args *)p8);
            {
                s32 v0 = *(int *)(p0FE0 + 0x24);
                s32 v1 = 0x8000;
                void *a0;
                frame[8].p = sc;
                a0 = p8;
                v0 += v1;
                p8[1].p = p09A8;
                *(int *)(p0FE0 + 0x24) = v0;
                func_01B097E8((Args *)a0);
            }
            {
                float f2;
                FrameSlot32E0 *a0;
                *(float *)(sc + 0x28) = f20;
                ha0 = (u8 *)0x01B00000;
                f2 = 2.0f;
                r_2_1 = (u8 *)&frame[12];
                frame[12].p = p16C0;
                __asm__ volatile("" : "+r"(ha0), "+r"(r_2_1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                hv1 = ha0 + 0x780;
                *(float *)(sc + 0x20) = f20;
                a0 = (FrameSlot32E0 *)r_2_1;
                __asm__ volatile("" : "+r"(a0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                *(float *)(sc + 0x24) = f20;
                *(float *)(sc + 0x2C) = f2;
                frame[17].p = sc;
                ((FrameSlot32E0 *)r_2_1)[1].p = p09A8;
                sc = p12A0 + 0xF0;
                ((FrameSlot32E0 *)r_2_1)[2].p = hv1;
                frame[15].p = p12A0;
                frame[16].p = p0FE0;
                p12A0 += 0x60;
                func_01B0A970((Args *)a0);
            }
            p0FE0 += 0x30;
            {
                s32 v0 = 1;
                void *a0;
                r_5_1 = (u8 *)0x01B10000;
                a3 = *(void **)(r_5_1 - 0x1164);
                ha0 = (u8 *)0x01B00000;
                __asm__("" : "+r"(r_5_1), "+r"(ha0) : "r"(v0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                *(u8 *)(p16C0 + 0x14C) = v0;
                hv1 = ha0 + 0x9C8;
                p8[1].p = hv1;
                ha0 = (u8 *)0x01B10000;
                __asm__ volatile("" : "+r"(ha0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                frame[11].p = a3;
                a2 = 3;
                p8[5].i = a2;
                r_5_1 = ha0 - 0x1190;
                p8[4].p = r_5_1;
                a0 = p8;
                r_5_1 = p1E00;
                frame[10].p = p16C0;
                frame[8].p = r_5_1;
                p16C0 += 0x150;
                r_5_1 += 0x100;
                __asm__("" : "+r"(a0) : "r"(r_5_1) : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                p1E00 = r_5_1;
                func_01B0CAD0((Args *)a0);
            }
            if (state->count > 0) {
                do {
                    s32 off;
                    frame[8].p = p0FE0;
                    p8[1].p = D_01B009A8;
                    off = idx * 4;
                    func_01B09CB8((Args *)p8);
                    idx++;
                    {
                        u8 *v1 = p0FE0 + 0x20;
                        void *a0;
                        u8 *nd;
                        r_2_1 = (u8 *)state->nodes;
                        frame[9].p = v1;
                        r_5_1 = (u8 *)0x01B00000;
                        /* DEBT(ORDER): pointer indexing swaps s0/s1 and flips addu v0,s0,v0 to addu v0,v0,s1. */
                        r_2_1 = (u8 *)((u32)off + (u32)r_2_1);
                        __asm__("" : "+r"(r_5_1) : "m"(frame[9].p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        a0 = r_5_1 + 0x12C0;
                        nd = *(u8 **)r_2_1;
                        ((void **)p8)[2] = a0;
                        a0 = p8;
                        __asm__ volatile("" : "+r"(a0) : "r"(idx)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        frame[8].p = nd;
                        func_01B06A10((Args *)a0);
                    }
                    frame[8].p = p12A0;
                    p8[1].p = D_01B009A8;
                    func_01B097E8((Args *)p8);
                    {
                        u8 **v1 = state->nodes;
                        u8 *v0 = p12A0 + 0x20;
                        void *a0;
                        u8 *nd;
                        frame[9].p = v0;
                        a0 = p8;
                        off = (s32)((u8 *)off + (u32)v1);
                        nd = *(u8 **)off;
                        frame[8].p = nd;
                        func_01B06738((Args *)a0);
                    }
                    {
                        float f0 = *(float *)(p12A0 + 0x24);
                        void *a0;
                        float f1;
                        a0 = p8;
                        f1 = 10.0f;
                        frame[8].p = sc;
                        f0 += f1;
                        p8[1].p = D_01B009A8;
                        *(float *)(p12A0 + 0x24) = f0;
                        func_01B097E8((Args *)a0);
                    }
                    {
                        float f0 = 1.0f;
                        register float f1 __asm__("$f1"); /* DEBT(REG): pin to match ee-gcc allocation */
                        void *a0;
                        hv1 = (u8 *)0x01B00000;
                        __asm__ volatile("" : "+r"(hv1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        f1 = 1.5f;
                        r_2_1 = hv1 + 0x780;
                        frame[8].p = p16C0;
                        a0 = p8;
                        *(float *)(sc + 0x28) = f0;
                        *(float *)(sc + 0x2C) = f1;
                        __asm__ volatile("" : "+r"(a0) : "m"(*(float *)(sc + 0x2C))); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        *(float *)(sc + 0x24) = f0;
                        *(float *)(sc + 0x20) = f0;
                        p8[1].p = D_01B009A8;
                        p8[2].p = r_2_1;
                        frame[11].p = p12A0;
                        frame[12].p = p0FE0;
                        p12A0 += 0x30;
                        frame[13].p = sc;
                        p0FE0 += 0x30;
                        func_01B0A970((Args *)a0);
                    }
                    sc += 0x30;
                    {
                        s32 v0 = 1;
                        void *a0;
                        ha0 = (u8 *)0x01B10000;
                        a3 = *(void **)(ha0 - 0x1164);
                        r_5_1 = (u8 *)0x01B00000;
                        __asm__("" : "+r"(ha0), "+r"(v0), "+r"(r_5_1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        *(u8 *)(p16C0 + 0x14C) = v0;
                        hv1 = r_5_1 + 0x9C8;
                        p8[1].p = hv1;
                        ha0 = (u8 *)0x01B10000;
                        __asm__ volatile("" : "+r"(ha0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        frame[11].p = a3;
                        a2 = 2;
                        p8[5].i = a2;
                        r_5_1 = ha0 - 0x1190;
                        __asm__("" :  : "r"(idx), "r"(idx), "r"(idx), "r"(r_5_1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        p8[4].p = r_5_1;
                        a0 = p8;
                        r_5_1 = p1E00;
                        frame[10].p = p16C0;
                        frame[8].p = r_5_1;
                        p16C0 += 0x150;
                        r_5_1 += 0x100;
                        __asm__ volatile("" : "+r"(a0) : "r"(idx)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        p1E00 = r_5_1;
                        func_01B0CAD0((Args *)a0);
                    }
                } while (idx < state->count);
            }
            func_001C5E90(D_01B005D0, -5, 2);
            {
                s32 cnt;
                idx = 0;
                cnt = state->count;
                if (cnt > 0) {
                    do {
                        node = state->nodes[idx];
                        *(u16 *)(node + 0x94) &= ~0x100;
                        func_001C69C8(*(int *)(node + 0x54), 0xF, 1);
                        idx++;
                    } while (idx < state->count);
                }
            }
            state->state++;
        }
        break;
    case 0x16:
        frame[8].p = D_01B01140;
        func_01B06508((Args *)&frame[8]);
        if (frame[9].i != 0) {
            state->state = 0x1E;
            goto loop_1; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        }
        break;
    case 0x1E: {
        u8 *p1140 = D_01B01140;
        FrameSlot32E0 *p16 = &frame[16];
        void *p12 = &frame[12];
        FrameSlot32E0 *a0;
        frame[16].p = p1140;
        a0 = p16;
        p16[1].p = p12;
        func_01B06818((Args *)a0);
        frame[16].p = p1140;
        p16[1].i = 0xB2;
        p16[2].p = p12;
        frame[19].i = 0;
        func_01B068F8((Args *)p16);
        state->state++;
        break;
    }
    case 0x1F:
        frame[16].p = D_01B01140;
        func_01B06508((Args *)&frame[16]);
        if (frame[17].i != 0) {
            s32 v1;
            FrameSlot32E0 *a0;
            r_2_1 = (u8 *)&frame[20];
            v1 = 0xB3;
            __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            frame[20].p = D_01B01140;
            a0 = (FrameSlot32E0 *)r_2_1;
            ((FrameSlot32E0 *)r_2_1)[1].i = v1;
            func_01B065E8((Args *)a0);
            state->state++;
        }
        break;
    case 0x20:
        frame[20].p = D_01B01140;
        func_01B06508((Args *)&frame[20]);
        if (frame[21].i != 0) {
            state->state = 0x2710;
            goto loop_1; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        }
        break;
    case 0x2710:
        frame[24].p = D_01B00F20;
        func_01B047A8((Args *)&frame[24]);
        frame[25].p = D_01B01140;
        func_01B06BF0((Args *)&frame[25]);
        frame[26].p = D_01B01140;
        func_01B06AE8((Args *)&frame[26]);
        frame[27].p = context->vtable;
        func_01B0DB28((Args *)&frame[27]);
        break;
    }
    state->counter2C++;
}
