/* Model records and packet storage used by the character loader. */
#include "common.h"
#include "ffx/types.h"
#include "ffx/disc_ptr.h"
#include "vu0.h"
#include "ffx/funcs.h"
#include "ffx/source_lines.h"
#include "ffx/chr_cmd.h"
#include "ffx/chr_misc_ext.h"

void SG_InitBoneIdentity(ChrSlot *slot)
{
    slot->parent = 0;
    sceVu0UnitMatrix(slot->baseMatrix);
    sceVu0UnitMatrix(slot->matrix10);
    slot->rotation[0] = slot->rotation[1] = slot->rotation[2] = slot->rotationW = 0.0f;
    slot->translation[0] = slot->translation[1] = slot->translation[2] = slot->translationW = 0.0f;
    slot->scale[0] = slot->scale[1] = slot->scale[2] = slot->scaleW = 1.0f;
}

/* Model versions from 0x831 up to 0x1313 use records 16 bytes shorter. */
ChrSlotData *Ch_ModelGetData(int index, int models, int version)
{
    if (version >= 0x1314) {
        return DISC_PTR(ChrSlotData, models + index * 0x28);
    }
    if (version >= 0x831) {
        return DISC_PTR(ChrSlotData, models + index * 0x28 - index * 0x10);
    }
    return DISC_PTR(ChrSlotData, models + index * 0x28);
}

#ifdef FFX_TARGET_OPM
extern char g_ChrModelVersionExpr[], g_ChrModelVersionMsg[], g_ChrEnvelopeDataExpr[], g_ChrPacketSource[];
void Sg_AssertMsg(int flag, const char *expr, const char *file, int line, char *fmt, int pc, ...);
#endif

typedef struct ChrModelGroup {
    u8 pad00[8];
    u32 normals;
    u32 positions;
    u8 pad10[3];
    s8 fixedCount;
    u32 data;
    u8 pad18[4];
    s16 vertexCount;
    u16 pad1E;
    u32 extra;
} ChrModelGroup;

/* The same image can move repeatedly when the character heap is packed. */
void Ch_ModelDataMapping(ChrHdr *hdr)
{
    s32 diff;
    s32 i;
    s32 j;
    ChrSlotData *model;
    ChrNormEntry *entry;
    char work[64]; /* Unused in the shipped code, retained in the stack frame. */

#ifdef FFX_TARGET_OPM
    if (hdr->version < 0x1521) {
        s32 ra;
        MIPS_STORE_RA_T7(&ra);
        Sg_AssertMsg(1, g_ChrModelVersionExpr, g_ChrPacketSource, 69, g_ChrModelVersionMsg, ra);
    }
#endif
    diff = DISC_ADDR(hdr) - hdr->mappedBase;
    if (diff == 0) {
        return;
    }
    hdr->models += diff;
    hdr->boneInit += diff;
    hdr->mappedBase = DISC_ADDR(hdr);
    if (DISC_GET(ChrNormEntry, hdr->positionEnvelopes) != 0) {
        DISC_MOVE(ChrNormEntry, hdr->positionEnvelopes, diff);
    }
    if (DISC_GET(ChrNormEntry, hdr->normalEnvelopes) != 0) {
        DISC_MOVE(ChrNormEntry, hdr->normalEnvelopes, diff);
    }
    DISC_MOVE(u32, hdr->materials, diff);
    if (hdr->collisions != 0) {
        hdr->collisions += diff;
    }

    for (i = 0; i < hdr->modelCount; i++) {
        model = Ch_ModelGetData(i, hdr->models, hdr->version);
        model->positions += diff;
        model->normals += diff;
        DISC_MOVE(ChrModelPart, model->parts, diff);
        for (j = 0; j < model->partCount; j++) {
            DISC_GET(ChrModelPart, model->parts)[j].data += diff;
        }
        DISC_MOVE(ChrModelGroup, model->groups, diff);
        for (j = 0; j < model->groupCount; j++) {
            ChrModelGroup *group = &DISC_GET(ChrModelGroup, model->groups)[j];
            group->positions += diff;
            group->normals += diff;
            if (group->data != 0) {
                group->data += diff;
            }
            if (group->extra != 0) {
                group->extra += diff;
            }
        }
    }

    for (i = 0; i < hdr->materialCount; i++) {
        DISC_GET(u32, hdr->materials)[i] += diff;
    }
    entry = DISC_GET(ChrNormEntry, hdr->positionEnvelopes);
    for (i = 0; i < hdr->envelopeCount; i++) {
#ifdef FFX_TARGET_OPM
        if (!entry[i].records) {
            s32 ra;
            MIPS_STORE_RA_T7(&ra);
            Sg_AssertMsg(1, g_ChrEnvelopeDataExpr, g_ChrPacketSource, 110, 0, ra);
        }
#endif
        entry[i].records += diff;
    }
    entry = DISC_GET(ChrNormEntry, hdr->normalEnvelopes);
    for (i = 0; i < hdr->normalEnvelopeCount; i++) {
        if (entry[i].records != 0) {
            entry[i].records += diff;
        }
    }
}

#ifdef FFX_TARGET_OPM
extern char g_ChrFmtPurgePacket[];
#endif

/* Release each model's drawing buffers once. A positive level also frees its work area. */
int Ch_ModelPurgePacket(Chr *chr, int level)
{
    s32 i;
    s32 size;

    if ((s32)((u64)chr->flags.raw >> CHR_FLAG_PACKET_FREED) & 1) {
        return 0;
    }
    chr->flags.raw |= (u64)1 << CHR_FLAG_PACKET_FREED;
    size = 0;
    for (i = 0; i < chr->hdr->modelCount; i++) {
        ChrEnt *entry = &chr->ents[i];

        size += Sg_MemGetSize((u8 *)entry->positions);
        size += Sg_MemGetSize((u8 *)entry->normals);
        user_free(entry->positions, MEM_OWNER_SUGI);
        entry->positions = 0;
        user_free(entry->normals, MEM_OWNER_SUGI);
        entry->normals = 0;
        if (level > 0) {
            size += Sg_MemGetSize(entry->work0C);
            user_free(entry->work0C, MEM_OWNER_SUGI);
            entry->work0C = 0;
        }
    }
    Ch_MemMoveSetTrigger();
#ifdef FFX_TARGET_OPM
    DebugPrintf(g_ChrFmtPurgePacket, chr->name, level, size);
#endif
    return size;
}

extern char g_ChrFmtVtexBlock[]; /* "%s:vtex" */
extern char g_ChrFmtNormBlock[]; /* "%s:norm" */
extern char g_ChrFmtPhysicsBlock[]; /* "%s:physics" */

#ifdef FFX_TARGET_OPM
#define CHR_PACKET_FILE g_ChrPacketSource
extern char g_ChrPacketTrace[];
extern char g_ChrPacketVertexCheck[];
#else
#define CHR_PACKET_FILE g_ChrEmptyString
#endif

#ifdef FFX_TARGET_JP
enum { CHR_VERTEX_LINE = 0xAA, CHR_NORMAL_LINE = 0xB9, CHR_PHYSICS_LINE = 0xCF };
#else
enum {
    CHR_VERTEX_LINE = 0xA5 + CHR_INIT_LINE,
    CHR_NORMAL_LINE = 0xB3 + CHR_INIT_LINE,
    CHR_PHYSICS_LINE = 0xC8 + CHR_INIT_LINE
};
#endif

typedef struct ChrPackedVector {
    s16 x, y, z;
} ChrPackedVector;

/* Expand the packed mesh for animation and reserve three vectors per cloth vertex. */
void Ch_ModelCreatePacket(Chr *chr)
{
    char buf[0x20];
    int i, j;
    int reset = 0;

#ifdef FFX_TARGET_OPM
    if ((s32)((u64)chr->flags.raw >> CHR_FLAG_PACKET_FREED) & 1) {
        DebugPrintf(g_ChrPacketTrace, chr->name);
    }
#endif
    chr->flags.raw |= 1ULL << CHR_FLAG_MAKING_PACKET;
    for (i = 0; i < chr->hdr->modelCount; i++) {
        ChrEnt *entry = &chr->ents[i];
        ChrPackedVector *src;

        if (entry->positions == 0) {
#ifdef FFX_TARGET_OPM
            if (entry->data->vertexCount == 0) {
                int ra;
                MIPS_STORE_RA_T7(&ra);
                Sg_AssertMsg(1, g_ChrPacketVertexCheck, CHR_PACKET_FILE, 0xA5, 0, ra);
            }
#endif
            entry->positions = user_malloc(entry->data->vertexCount * sizeof(Vec4), MEM_OWNER_SUGI, CHR_PACKET_FILE, CHR_VERTEX_LINE);
            src = DISC_GET(ChrPackedVector, entry->data->positions);
            for (j = 0; j < entry->data->vertexCount; j++, src++) {
                entry->positions[j].x = src->x;
                entry->positions[j].y = src->y;
                entry->positions[j].z = src->z;
                entry->positions[j].w = 1.0f;
            }
            sprintf(buf, g_ChrFmtVtexBlock, chr->name);
            Sg_MemSetStr(entry->positions, buf, i);
            Sg_MemSetType(entry->positions, MEM_SUGI_CHR_WORK);
        }
        if (entry->normals == 0) {
            entry->normals = user_malloc(entry->data->normalCount * sizeof(Vec4), MEM_OWNER_SUGI, CHR_PACKET_FILE, CHR_NORMAL_LINE);
            src = DISC_GET(ChrPackedVector, entry->data->normals);
            for (j = 0; j < entry->data->normalCount; j++, src++) {
                entry->normals[j].x = src->x;
                entry->normals[j].y = src->y;
                entry->normals[j].z = src->z;
                entry->normals[j].w = 1.0f;
                sceVu0Normalize(&entry->normals[j], &entry->normals[j]);
            }
            sprintf(buf, g_ChrFmtNormBlock, chr->name);
            Sg_MemSetStr(entry->normals, buf, i);
            Sg_MemSetType(entry->normals, MEM_SUGI_CHR_WORK);
        }
        if (entry->work0C == 0 && entry->data->groupCount != 0) {
            int k;
            int count = 0;

            for (k = 0; k < entry->data->groupCount; k++) {
                ChrModelGroup *groups = DISC_GET(ChrModelGroup, entry->data->groups);
                count += groups[k].vertexCount + groups[k].fixedCount;
            }
            entry->clothVertexCount = count;
            entry->work0C = user_malloc(count * 3 * sizeof(Vec4), MEM_OWNER_SUGI, CHR_PACKET_FILE, CHR_PHYSICS_LINE);
            sprintf(buf, g_ChrFmtPhysicsBlock, chr->name);
            Sg_MemSetStr(entry->work0C, buf, i);
            Sg_MemSetType(entry->work0C, MEM_SUGI_CHR_WORK);
            reset = 1;
        }
    }
    if (((s32)((u64)chr->flags.raw >> CHR_FLAG_PACKET_FREED) & 1) && reset) {
        Ch_ClothReset(chr);
    }
    FLAGS_SET(chr, CHR_FLAG_MAKING_PACKET, 0);
    FLAGS_SET(chr, CHR_FLAG_PACKET_FREED, 0);
}
