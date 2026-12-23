/* tu_003 0x104528-0x104718: low; ~ch (config/tu_map.tsv) */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/chr_fx_slot.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

void Ch_RelObjRelocate(ChrVmRes *o, s32 d)
{
    s32 i;
    char buf[0x100];

    if (o != 0) {
        DISC_MOVE(ChrVmHdr, o->entries, d);
        DISC_MOVE(ChrVmRec, o->recs, d);
        for (i = 0; i < o->sequenceCount; i++) {
            ChrVmHdr *ent = DISC_GET(ChrVmHdr, o->entries) + i;

            DISC_MOVE(s16, ent->ofs, d);
            DISC_MOVE(s8, ent->base, d);
        }
        for (i = 0; i < o->recCount; i++) {
            ChrVmRec *ent = DISC_GET(ChrVmRec, o->recs) + i;

            DISC_MOVE(s16, ent->tab, d);
            DISC_MOVE(void, ent->arg, d);
        }
    }
}

extern char g_ChrChrNameBuf[];
extern char g_ChrFmtNameTypeId[];

char *ch_create_chrname(int v)
{
    int k = (v >> 12) & 0xF;
    char *buf = g_ChrChrNameBuf;

    func_002F0008(buf, g_ChrFmtNameTypeId, sg_getdbname(k), sg_getdbtype(k), v & 0xFFF);
    return buf;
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
