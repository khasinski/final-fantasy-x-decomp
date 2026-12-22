/* tu_003 0x104528-0x104718: low; ~ch (config/tu_map.tsv) */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/chr_fx_slot.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

typedef struct RelEntView {
    u8 pad00[8];
    void *w8;
    void *wC;
} RelEntView;

typedef struct RelObjView {
    s32 w0;
    u16 h4;
    u16 h6;
    u16 h8;
    u16 hA;
    RelEntView *wC;
    RelEntView *w10;
} RelObjView;

void Ch_RelObjRelocate(RelObj *obj, s32 d)
{
    RelObjView *o = (RelObjView *)obj;
    s32 i;
    char buf[0x100];

    if (o != 0) {
        o->wC = (RelEntView *)((s32)o->wC + d);
        o->w10 = (RelEntView *)((s32)o->w10 + d);
        for (i = 0; i < (s16)o->h8; i++) {
            RelEntView *ent = o->wC + i;

            ent->w8 = (void *)((s32)ent->w8 + d);
            ent->wC = (void *)((s32)ent->wC + d);
        }
        for (i = 0; i < (s16)o->hA; i++) {
            RelEntView *ent = o->w10 + i;

            ent->w8 = (void *)((s32)ent->w8 + d);
            ent->wC = (void *)((s32)ent->wC + d);
        }
    }
}

extern char g_ChrChrNameBuf[];
extern char g_ChrFmtNameTypeId[];

int ch_create_chrname(int v)
{
    int k = (v >> 12) & 0xF;
    char *buf = g_ChrChrNameBuf;

    func_002F0008(buf, g_ChrFmtNameTypeId, sg_getdbname(k), sg_getdbtype(k), v & 0xFFF);
    return (int)buf;
}

char *ch_create_name(int v)
{
    int k = (v >> 12) & 0xF;
    char *buf;

    if (v == 0) {
        return g_ChrNameZeroString;
    }
    buf = g_ChrNameBuf;
    func_002F0008(buf, g_ChrFmtTypeId, sg_getdbtype(k), v & 0xFFF);
    return buf;
}

char *ch_create_section(s32 v)
{
    return sg_getdbname((v >> 12) & 0xF);
}

void func_00104710(void) {
}
