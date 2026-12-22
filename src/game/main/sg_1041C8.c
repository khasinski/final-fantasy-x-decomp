/* tu_002 0x1041c8-0x104528: low; ~Sg (config/tu_map.tsv) */
#define func_00104358 _hdr_func_00104358
#include "common.h"
#include "ffx/gs_image.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/chr_fx_slot.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"
#undef func_00104358

s32 func_001041C8(int i, int v)
{
    RegEntry *e = &D_00303558[i];

    switch (e->kind) {
    case 1:
        D_0057D690[e->off] = v;
        break;
    case 2:
        D_0057D690[e->off] = v;
        D_0057D690[e->off + 1] = v >> 8;
        break;
    }
    return D_0057DA90 = 1;
}

void func_00104248(int idx, char *str)
{
    if ((u32)func_002F0840(str) < D_00303558[idx].kind) {
        func_002F072C((char *)D_0057D690 + D_00303558[idx].off, str);
        D_0057DA90 = 1;
    }
}

u8 *func_001042C0(s32 idx)
{
    return D_0057D690 + D_00303558[idx].off;
}

int func_001042E8(int i, int def)
{
    RegEntry *e = &D_00303558[i];

    switch (e->kind) {
    case 1:
        return D_0057D690[D_00303558[i].off];
    case 2:
        return (D_0057D690[e->off + 1] << 8) | D_0057D690[e->off];
    default:
        return def;
    }
}

void func_00104358(void) {
    GsLoadImage sp;
    if ((D_0057D690[0] != 0x29) || (D_0057D690[1] != 0xFF)) {
        CALL_func_002ED0E0_INT(D_0057D690, 0x400);
        D_0057D690[0] = 0x29;
        D_0057D690[1] = 0xFFU;
    }
    sceGsSetDefLoadImage(&sp, 0x2EFC, 1, 0, 0, 0, 0x10, 0x10);
    FlushCache(0);
    sceGsExecLoadImage(&sp, D_0057D690);
    func_002DA610(0, 0);
}

void Sg_LoadVramResource(void)
{
    GsStoreImage ctx;
    u32 i;
    s32 off = 2;

    for (i = 0; i < 20; i++) {
        D_00303558[i].off = off;
        off += D_00303558[i].kind;
    }
    sceGsSetDefStoreImage(&ctx, 0x2EFC, 1, 0, 0, 0, 0x10, 0x10);
    FlushCache(0);
    sceGsExecStoreImage(&ctx, D_0057D690);
    func_002DA610(0, 0);
    FlushCache(0);
    if (D_0057D690[0] != 0x29 || D_0057D690[1] != 0xFF) {
        func_00104358();
    }
}

void func_001044D8(void)
{
    if (D_0057DA90 != 0) {
        D_0057DA94 = 30;
    }
    D_0057DA90 = 0;
    if (D_0057DA94 != 0) {
        D_0057DA94--;
        if (D_0057DA94 == 0) {
            func_00104358();
        }
    }
}

void func_00104518(int a)
{
    func_001041C8(9, 1 - a);
}
