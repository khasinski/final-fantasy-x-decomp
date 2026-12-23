#include "p6_attach.h"

#include "ovl_resident.h"
extern EgoClass D_01B05110; /* EgoMovMat */
extern u8 D_01B008E0[];
extern u8 D_01B00930[];

typedef struct {
    u8 *unk00;
    EgoNode *unk04;
    void *unk08;
    void *unk0C;
    void *unk10;
    void *unk14;
} ArgB280;

void EgoMovMat_init_scaled(ArgB280 *a0) {
    u8 *s1 = a0->unk00;
    EgoNode *parent = a0->unk04;
    EgoNode *node = (EgoNode *)s1;

    EgoAttachNode(node, parent, &D_01B05110);

    {
        void *a3 = a0->unk0C;
        void *a2 = a0->unk10;
        void *a1 = a0->unk08;
        void *v1;
        u8 *s0 = s1 + 0x60;
        *(u8 *)(s1 + 0x14C) = 0;
        *(u8 *)(s1 + 0x14D) = 0;
        v1 = a0->unk14;
        *(s32 *)(s1 + 0xB0) = 0;
        *(s32 *)(s1 + 0xB8) = 0;
        *(s32 *)(s1 + 0xBC) = 0;
        *(s32 *)(s1 + 0x128) = 0;
        *(s32 *)(s1 + 0x124) = 0;
        *(s32 *)(s1 + 0x120) = 0;
        *(void **)(s1 + 0x140) = D_01B008E0;
        *(void **)(s1 + 0x148) = a3;
        *(void **)(s1 + 0x144) = a2;
        *(void **)(s1 + 0x12C) = a1;
        *(void **)(s1 + 0x1BC) = v1;
        *(float *)(s1 + 0x1B0) = 1.0f;
        *(float *)(s1 + 0x1B8) = 1.0f;
        *(float *)(s1 + 0x1B4) = 1.0f;
        *(float *)(s1 + 0xB4) = 1.0f;
        sceVu0UnitMatrix(s1 + 0x160);
        sceVu0UnitMatrix(s0);
        sceVu0CopyMatrix(s1 + 0xE0, s0);
        sceVu0CopyMatrix(s1 + 0x20, s0);
        sceVu0CopyVector(s1 + 0x130, D_01B00930);
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    }
}
