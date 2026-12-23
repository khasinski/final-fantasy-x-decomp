#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    void *task;
    u8 *work;
} TaskArg6888;

extern void *D_01B00668;
extern s32 D_01B00680;
extern u8 D_01B00B20[];
extern u8 D_01B00CB0[];
extern u8 D_01B00F80[];
extern u8 D_01B01000[];
extern u8 D_01B01420[];
extern u8 D_01B01458[];
extern u8 D_01B01490[];
extern u8 D_01B17B58[];

extern void MsEffectEndMotion(s32, s32);
extern void energy_ray_beam_start(void *, void *);
extern void EgoLookAng_init(void *);
extern void func_01B0C990(void *);
extern void func_01B0CA98(void *);
extern void func_01B10EB0(void *);
extern void func_01B12740(void *);
extern void func_01B14E70(void *);
extern void func_01B14EA8(void *);
extern void func_01B15718(void *);

void energy_ray_scene_task(TaskArg6888 *s2)
{
    union {
        void *slots[10];
        struct {
            void *p[5];
            s32 id;
        } msg6;
        struct {
            void *prefix[4];
            void *msg[6];
        } second;
    } packet;
    void *m30[1];
    void *m34[1];
    void *m38[1];
    void *m3C[1];
    void *m40[1];
    u8 *s5 = s2->work;

    *(float *)(s5 + 0x18) += 1.0f / 30.0f;
    switch (*(u8 *)(s5 + 0x1C)) {
    case 0: {
        void *tex;
        if (D_01B011E0 == 1) {
            if (D_01B011E4 == 0x1071) {
                TkSetVibrateStream(7, 0, op_oef2_a_get(D_01B00668, 5, 1));
            } else {
                TkSetVibrateStream(7, 0, op_oef2_a_get(D_01B00668, 5, 2));
            }
        } else {
            TkSetVibrateStream(7, 0, op_oef2_a_get(D_01B00668, 5, 0));
        }
        *(float *)(s5 + 0x18) = 0.0f;
        *(u8 *)(s5 + 0x1C) = 1;
    }
        /* fall through */
    case 1:
        if (*(float *)(s5 + 0x18) < 0.6f) {
            break;
        }
        *(u8 *)(s5 + 0x1C) = 2;
        /* fall through */
    case 2:
        if (*(float *)(s5 + 0x18) > 0.75f) {
            u8 *p390 = s5 + 0x390;
            u8 *p3C0 = s5 + 0x3C0;
            u8 *a78 = D_01B00A78;
            packet.slots[0] = p390;
            packet.slots[1] = a78;
            func_01B10348(packet.slots);

            {
                void **p = packet.second.msg;
                *(volatile void **)&p[3] = D_01B00F80;
                p[0] = p3C0;
                *(volatile float *)(s5 + 0x3B8) = 1.0f;
                *(float *)(s5 + 0x3BC) = 0.6f;
                p[2] = D_01B00830;
                p[4] = D_01B00800;
                *(volatile void **)&packet.second.msg[5] = p390;
                *(float *)(s5 + 0x3B4) = 1.0f;
                *(volatile float *)(s5 + 0x3B0) = 1.0f;
                p[1] = a78;
                func_01B12740(p);
            }
            {
                void **q = packet.slots;
                q[0] = s5 + 0x510;
                q[1] = D_01B00AB8;
                q[2] = p3C0;
                q[3] = D_01B17B84;
                q[4] = D_01B17B58;
                packet.msg6.id = 3;
                func_01B15718(q);
            }
            *(u8 *)(s5 + 0x1C) = 3;

            {
                void **p = packet.slots;
                p[0] = D_01B01420;
                p[1] = a78;
                p[2] = p3C0;
                p[3] = D_01B007A0;
                p[4] = D_01B00668;
                p[5] = 0;
                func_01B14EA8(p);
            }
            packet.slots[0] = D_01B01420;
            packet.slots[1] = 0;
            func_01B14E70(packet.slots);
        }
    case 3:
        sceVu0AddVector(D_01B00B20, D_01B00B20, s5 + 0x610);
        *(float *)(s5 + 0x614) += 0.120000005f;
        if (*(float *)(s5 + 0x614) < 0.0f) {
            break;
        }
        *(u8 *)(s5 + 0x1C) = 4;
        *(float *)(s5 + 0x64) = 0.1f;
        /* fall through */
    case 4: {
        u8 *p110;
        u8 *pE0;
        u8 *p140;
        u8 *a78;
        if (*(float *)(s5 + 0x18) < 1.75f) {
            break;
        }
        a78 = D_01B00A78;
        p110 = s5 + 0x110;
        packet.slots[0] = p110;
        packet.slots[1] = a78;
        func_01B10EB0(packet.slots);

        pE0 = s5 + 0xE0;
        p140 = s5 + 0x140;
        packet.slots[0] = pE0;
        packet.slots[1] = a78;
        func_01B10348(packet.slots);

        *(float *)(s5 + 0x100) = 1.0f;
        *(float *)(s5 + 0x104) = 1.0f;
        *(float *)(s5 + 0x108) = 1.0f;
        *(float *)(s5 + 0x10C) = 0.13f;

        {
            void **p = packet.slots;
            p[0] = p140;
            p[1] = a78;
            p[2] = D_01B00830;
            p[3] = D_01B01000;
            p[4] = p110;
            p[5] = pE0;
            func_01B12740(p);
        }

        *(u8 *)(s5 + 0x28C) = 1;
        {
            void **p = packet.slots;
            p[0] = s5 + 0x290;
            p[1] = D_01B00AB8;
            p[2] = p140;
            p[3] = D_01B17B84;
            p[4] = D_01B17B58;
            p[5] = 0;
            func_01B15718(p);
        }

        packet.slots[0] = s5 + 0x80;
        packet.slots[1] = p110;
        packet.slots[2] = D_01B00CB0;
        packet.slots[3] = D_01B01000;
        EgoLookAng_init(packet.slots);

        {
            void **p = packet.slots;
            void *d668 = D_01B00668;
            u8 *d1458 = D_01B01458;
            u8 *d7A0 = D_01B007A0;
            void **a0_p;
            s32 v1_c;
            *(volatile float *)(s5 + 0xCC) = 1.0f;
            *(volatile float *)(s5 + 0xC4) = 1.0f;
            *(volatile float *)(s5 + 0xC8) = 1.0f;
            v1_c = 1;
            a0_p = p;
            __asm__ volatile("" : "+r"(a0_p) : "r"(v1_c)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            p[1] = a78;
            p[2] = p140;
            p[3] = d7A0;
            p[4] = d668;
            packet.msg6.id = v1_c;
            p[0] = d1458;
            func_01B14EA8(a0_p);
        }
        packet.slots[0] = D_01B01458;
        packet.slots[1] = 0;
        func_01B14E70(packet.slots);
        *(u8 *)(s5 + 0x1C) = 5;
        break;
    }
    case 5: {
        u8 *p140;
        if (*(float *)(s5 + 0x18) < 4.5f) {
            break;
        }
        p140 = s5 + 0x140;
        energy_ray_beam_start(s5 + 0x620, p140);
        {
            void **p = packet.slots;
            p[0] = D_01B01490;
            p[1] = D_01B00A78;
            p[2] = p140;
            p[3] = D_01B007A0;
            p[4] = D_01B00668;
            packet.msg6.id = 2;
            func_01B14EA8(p);
        }
        packet.slots[0] = D_01B01490;
        packet.slots[1] = 0;
        func_01B14E70(packet.slots);
        *(u8 *)(s5 + 0x1C) += 1;
        break;
    }
    case 6: {
        u8 *p0;
        u8 *p1;
        if (MsEffectCheckMotion(D_01B00680) == 0) {
            break;
        }
        MsEffectEndMotion(D_01B00680, 0);
        p0 = D_01B012E0;
        p1 = p0 + 0xA0;
        m30[0] = p0;
        func_01B0CA98(m30);
        m34[0] = p0;
        func_01B0C990(m34);
        m38[0] = p1;
        func_01B0CA98(m38);
        m3C[0] = p1;
        func_01B0C990(m3C);
        m40[0] = s2->task;
        EgoListItm_unlink(m40);
        break;
    }
    }
}
