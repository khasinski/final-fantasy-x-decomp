/* tu_322 0x2a6fe8-0x2ac750: low; ~op_mdc_size_get_main (config/tu_map.tsv) */
/* Commands of the effect script VM in opus.c: sound, rumble, weapon trails, bound effects, character data
 * reads, battle encounter effects and the "mimic" (models of one character on the bones of another). The first part
 * builds draw packets from character models (MDC) and breaks them into triangles for a command in opu_model.c. The
 * encounter code draws a grid of one model, models that fly off, a lit surface and rays from the screen center. */
#include "common.h"
#include "ffx/op_debug.h"
#include "ffx/battle_ids.h"
#include "ffx/effect_overlay.h"
#include "ffx/gs_prim.h"
#include "ffx/gs_values.h"
#include "ffx/gs_regs.h"
#include "../op_bind.h"
#include "ffx/oef2_sound.h"
#include "ffx/opus_operand.h"
#include "ffx/dma_channel.h"
#include "ffx/gs_env.h"
#include "ffx/oef2_range.h"
#include "ffx/model_draw.h"
#include "opu_vu0.h"
#include "ffx/op_trail.h"
#include "ffx/op_packed_resource.h"
#include "ffx/particle_light.h"
#include "ffx/particle_work_ext.h"
#include "ffx/particle_vector.h"
#include "ffx/status_history.h"
#include "ffx/platform_cd.h"

VU0_CHECK_OFFSET(ScriptSub, params, 0x30);
VU0_CHECK_OFFSET(MdcBreakWork, center, 0x10);
VU0_CHECK_OFFSET(ScriptSub, data.draw.color, 0xC8);
VU0_CHECK_OFFSET(ScriptThread, result, 0);
VU0_CHECK_OFFSET(ScriptThread, modelMatrix, 0x80);
VU0_CHECK_OFFSET(MdcBreakPiece, uv0, 0x30);
VU0_CHECK_OFFSET(MdcBreakPiece, centroid, 0x60);
VU0_CHECK_OFFSET(MdcBreakPiece, direction, 0x70);
VU0_CHECK_OFFSET(MdcBreakPiece, distance, 0x7C);
VU0_CHECK_OFFSET(MdcBreakPiece, rotation, 0x90);
VU0_CHECK_OFFSET(MdcBreakPiece, spin, 0xA0);
VU0_CHECK_OFFSET(MdcBreakPiece, xB0, 0xB0);

s8 Ch_ModelGetHide(Chr *chr, int i);
int Ch_ModelCalcSizeEffectPacket(Chr *chr, int i);
OpCharacterStatus *opus_mimic_check(Chr *chr);
int opus_mdc_size_get_mimic(int mode, int skipHidden);

enum {
    MDC_WITH_NORMAL_INDEX = 2,
    MDC_ENTRY_VISIBILITY = 1,
    MDC_BREAK_LIMIT = 0x1000,
    MDC_BREAK_FADE_TICKS = 16,
    MDC_BREAK_PRIM = GS_PRIM_TRIANGLE | GS_PRIM_GOURAUD | GS_PRIM_TEXTURED | GS_PRIM_BLEND
};

/* The map test writes its draw packet above the relocatable model copies. */
enum {
    OP_MAP_TEST_PACKET = 0x01F00000,
    OP_ENCOUNTER_WORK = 0x01F80000,
    OP_MIMIC_BUFFER = 0x01E80000
};

/* Bytes that op_mdc_all_make_main needs. Mode 2 adds room for the normal index of op_md_vn_index. */
int op_mdc_size_get_main(Chr *chr, int mode, int skipHidden, int check_mimic)
{
    int total;
    int modelCount;
    int i;
    int bytes;

    if (check_mimic == 0 || opus_mimic_check(chr) == 0) {
        total = 0;
        modelCount = Ch_GetNbModel(chr);
        if (modelCount == 0) {
            return 0;
        }
        for (i = 0; i < modelCount; i++) {
            u32 size;
            u32 extra;

            if (Ch_ModelGetHide(chr, i) == 0 || skipHidden == 0) {
                size = (Ch_ModelCalcSizeEffectPacket(chr, i) + 0xF) & 0xFFFFFF0;
                extra = 0;
                if (mode == MDC_WITH_NORMAL_INDEX) {
                    extra = (size / sizeof(MdcTriangle) * 3) << 2;
                    extra = (extra + 0xF) & 0xFFFFFF0;
                }
                total = total + size + extra;
            }
        }
        bytes = total + sizeof(MdcHdr);
        return bytes + modelCount * sizeof(MdcModelEntry);
    } else {
        return opus_mdc_size_get_mimic(mode, skipHidden);
    }
}

int op_mdc_size_get(Chr *chr, int mode, int skipHidden)
{
    return op_mdc_size_get_main(chr, mode, skipHidden, 1);
}

void *Ch_ModelGetBaseMatrix(Chr *chr, s32 i, void *dst);
void op_mdc_mem_transfer_cue(Chr *chr, MdcHdr *model);
void opus_mdc_make_mimic(MdcHdr *hdr, int mode, void *work);

/* Builds the draw packets of all models of a character one behind the other, with or without the hidden ones */
void op_mdc_all_make_main(void *buffer, Chr *chr, s32 mode, s32 skipHidden, s32 check_mimic, void *work)
{
    MdcHdr *hdr = buffer;
    MdcModelEntry *entry;
    u8 *dst;
    int modelCount;
    int count;
    int i;

    if (check_mimic == 0 || opus_mimic_check(chr) == 0) {
        entry = &hdr->entries[0];
        modelCount = Ch_GetNbModel(chr);
        i = 0;
        hdr->chr = chr;
        count = 0;
        dst = (u8 *)&hdr->entries[modelCount];
        hdr->mode = mode;
        for (; i < modelCount; i++) {
            u32 size;
            u8 *next;

            if (Ch_ModelGetHide(chr, i) != 0) {
                if (skipHidden != 0) {
                    continue;
                }
            } else {
                entry->flags |= MDC_ENTRY_VISIBILITY;
            }
            entry->pkt = dst;
            entry->mat = Ch_ModelGetBaseMatrix(chr, i, 0);
            entry->model_idx = i;
            size = Ch_ModelCalcSizeEffectPacket(chr, i);
            Ch_ModelCreateEffectPacket(chr, i, (sptr)dst);
            next = dst + ((size + 0xF) & 0xFFFFFF0);
            if (mode == MDC_WITH_NORMAL_INDEX) {
                next = (void *)op_md_vn_index((OmdH *)dst, (MdcNormalIndex *)next, work);
            }
            dst = next;
            entry++;
            count++;
        }
        hdr->count = count;
        op_mdc_mem_transfer_cue(chr, hdr);
    } else {
        opus_mdc_make_mimic(hdr, mode, work);
    }
}

void op_mdc_all_make(void *buffer, Chr *chr, s32 mode, void *work) {
    op_mdc_all_make_main(buffer, chr, mode, 0, 1, work);
}

void op_mdc_all_make_delhide(void *buffer, Chr *chr, s32 mode, void *work) {
    op_mdc_all_make_main(buffer, chr, mode, 1, 1, work);
}

u8 *opus_hd_ptr_get(const MdcHdr *model, s32 index) {
    return model->entries[index].pkt;
}


/* Frees the model copy of a character and gives its textures their own place again. There is one copy for each of two heaps. */
void opus_mdc_free(Oef2Hdr *resource, Chr *chr, void *heap)
{
    int index;
    OpCharacterStatus *status;
    u8 slot;

    if (chr == 0) {
        return;
    }
    index = opus_get_chr_status_index(chr, 0, 0);
    if (index < 0) {
        return;
    }
    status = &owu_chr_status[index];
    if ((sptr)heap < BATTLE_EFFECT_OVERLAY_ADDR) {
        slot = status->mdcSlot[OP_POOL_RESIDENT];
        status->mdcSlot[OP_POOL_RESIDENT] = OP_NO_RESOURCE;
    } else {
        slot = status->mdcSlot[OP_POOL_OVERLAY];
        status->mdcSlot[OP_POOL_OVERLAY] = OP_NO_RESOURCE;
    }
    Ch_TextureSetImageBase(chr, -1, -1);
    Ch_TextureSetClutBase(chr, -1, -1);
    if (slot != OP_NO_RESOURCE) {
        void *model = op_oef2_a_get(resource, OEF2_TABLE_MODELS, slot);

        if (model != 0) {
            op_free(heap, model);
            op_oef2_a_set(resource, OEF2_TABLE_MODELS, slot, 0);
        }
    }
}

static inline MdcTransferCue *opFindTransferCue(Chr *chr)
{
    MdcTransferCue *cue;
    int i;

    cue = g_OpMdcTransferCues;
    for (i = 0; i < MDC_TRANSFER_COUNT; i++, cue++) {
        if (cue->chr == chr) {
            return cue;
        }
    }
    cue = g_OpMdcTransferCues;
    for (i = 0; i < MDC_TRANSFER_COUNT; i++, cue++) {
        if (cue->chr == 0) {
            return cue;
        }
    }
    OpDebugPrintf(g_OpMdcMakeCueOverMsg);
    func_002EA328(1);
    return cue;
}

/* Notes the copy, so that op_mdc_mem_transfer keeps its pointers up to date; not for copies in the upper memory */
void op_mdc_mem_transfer_cue(Chr *chr, MdcHdr *model)
{
    MdcTransferCue *cue;

    if ((sptr)model >= OP_MAP_TEST_PACKET) {
        return;
    }
    cue = opFindTransferCue(chr);
    cue->chr = chr;
    cue->model = model;
}

/* Offset from a model to data outside of it. The field has 32 bits as in the file: a 64-bit host must keep characters and
 * model copies within 2 GB of each other, otherwise it stops here. */
static inline s32 omdOffsetTo(const OmdH *model, sptr address)
{
    sptr offset = address - (sptr)model;

    HOST_ONLY(if (offset != (s32)offset) __builtin_trap();)
    return offset;
}

/* Sets the vertex, normal and matrix pointers of all noted copies to those that the characters have now */
void op_mdc_mem_transfer(void)
{
    MdcTransferCue *cue;
    int i;

    if (g_OpSysFlags.overlayActive == 0) {
        return;
    }
    cue = g_OpMdcTransferCues;
    for (i = 0; i < MDC_TRANSFER_COUNT; cue++, i++) {
        Chr *chr = cue->chr;
        if (chr != 0) {
            MdcHdr *model = cue->model;
            MdcModelEntry *entry = model->entries;
            int j;
            for (j = 0; j < model->count; j++, entry++) {
                OmdH *packet = mdcModel(entry);
                packet->va = omdOffsetTo(packet, Ch_ModelGetVtexPtr(chr, entry->model_idx));
                packet->na = omdOffsetTo(packet, Ch_ModelGetNromPtr(chr, entry->model_idx));
                entry->mat = Ch_ModelGetBaseMatrix(chr, entry->model_idx, 0);
            }
        }
    }
}

void op_mdc_mem_transfer_cue_free_all(void)
{
    MdcTransferCue *cue = g_OpMdcTransferCues;
    int i;

    for (i = MDC_TRANSFER_COUNT - 1; i >= 0; i--) {
        cue->chr = 0;
        cue++;
    }
}

void op_mdc_mem_transfer_cue_free(Chr *chr)
{
    int i;

    for (i = 0; i < MDC_TRANSFER_COUNT; i++) {
        if (g_OpMdcTransferCues[i].chr == chr) {
            g_OpMdcTransferCues[i].chr = 0;
            return;
        }
    }
}

extern char g_OpusMotionSetBattleFmt[];
extern char g_OpusMotionSetExMotionFmt[];
extern char g_OpusMotionSetEventFmt[];
extern char g_OpusMotionSetNoHandleMsg[];

/* Battle: motion number. Field: event sequence. The result is undefined if isSequence does not fit the state of the game. */
int opus_motion_set(int character, int motion, int isSequence)
{
    int frames HOST_ONLY(= 0);
    Chr *chr = (Chr *)owu_chr_hd[character];

    if (MsBattleChrStart() != 0) {
        if (isSequence != 0) {
            NO_RESULT;
        }
        if (character < OP_BATTLE_HANDLES) {
            OpDebugPrintf(g_OpusMotionSetBattleFmt, character, motion);
            frames = MsEffectSetMotion(character, motion);
            goto out; /* DEBT(GOTO): an early return bypasses the common move from s4. */
        } else if (chr != 0) {
            OpDebugPrintf(g_OpusMotionSetExMotionFmt, chr, motion);
            Ch_ResetMotion(chr);
            Ch_SetSysMotion(chr, 1, motion);
        }
    } else {
        if (isSequence == 0) {
            NO_RESULT;
        }
        if (chr != 0) {
            OpDebugPrintf(g_OpusMotionSetEventFmt, chr, motion);
            Ch_ResetMotion(chr);
            Ch_SetSequence(chr, motion);
            frames = Ch_GetSeqFrame(chr);
            goto out; /* DEBT(GOTO): falling through repeats the null check after Ch_SetSequence. */
        }
    }
    if (chr != 0) {
        frames = Ch_GetSeqFrame(chr);
    } else {
        OpDebugPrintf(g_OpusMotionSetNoHandleMsg);
    }
out:
    return frames;
}

/* Makes a piece of each triangle, at most 0xFFF: corners relative to its centre, speeds from the parameters plus a random part.
 * The Japanese assembler leaves a nop after jal. Later builds schedule the int-to-float conversions there. */
void opus_mdc_break_make_VitaSafe(MdcHdr *mdc, MdcBreakWork *work, MdcBreakParams *params, void *placement, u_long128 *center, float ground)
{
    MatrixRows matrix;
    MdcBreakPiece *piece;
    MdcModelEntry *entry;
    int i;

    work->ground = ground;
    work->count = 0;
    work->params = params;
    work->center = *center;
    work->model = mdc;
    OPU_BREAK_SET_CENTER(center);
    piece = work->pieces;
    entry = mdc->entries;
    for (i = 0; i < mdc->count; i++, entry++) {
        OmdH *model;
        s32 offset;
        Vec4 *vertices;
        MdcTriangleGroup *group;
        MdcTriangle *triangle;

        op_mul_m(matrix, placement, entry->mat);
        OPU_BREAK_SET_MATRIX(matrix);
        model = mdcModel(entry);
        offset = model->va;
        /* DEBT(CAST): address arithmetic puts the relative offset first in addu. */
        vertices = (Vec4 *)((sptr)offset + (sptr)model);
        for (group = mdcTriangleGroups(model); group->type != -1; group = (MdcTriangleGroup *)triangle) {
            int added;
            int total;
            int j;

            if (group->type != MDC_TRIANGLE_GROUP) {
                func_002EA328(1);
            }
            added = group->count;
            total = work->count + added;
            triangle = group->triangles;
            if (total >= MDC_BREAK_LIMIT) {
                triangle += added;
            } else {
                work->count = total;
                for (j = 0; j < group->count; piece++) {
                    float base;

                    OPU_BREAK_UNPACK_UV(piece, triangle);
                    {
                        float x0, y0, z0;
                        float x1, y1, z1;
                        float x2, y2, z2;
                        float cx, cy, cz;
                        Vec4 *vertex;
                        int i0 = triangle->vertex[0];
                        int i1 = triangle->vertex[1];
                        int i2 = triangle->vertex[2];
                        vertex = &vertices[i0];
                        x0 = vertex->x;
                        y0 = vertex->y;
                        z0 = vertex->z;
                        vertex = &vertices[i1];
                        x1 = vertex->x;
                        y1 = vertex->y;
                        z1 = vertex->z;
                        vertex = &vertices[i2];
                        x2 = vertex->x;
                        y2 = vertex->y;
                        z2 = vertex->z;
                        cx = (x0 + x1 + x2) / 3.0f;
                        cy = (y0 + y1 + y2) / 3.0f;
                        cz = (z0 + z1 + z2) / 3.0f;
                        piece->centroid[0] = cx;
                        piece->centroid[1] = cy;
                        piece->centroid[2] = cz;
                        piece->vertices[0][0] = x0 - cx;
                        piece->vertices[0][1] = y0 - cy;
                        piece->vertices[0][2] = z0 - cz;
                        piece->vertices[1][0] = x1 - cx;
                        piece->vertices[1][1] = y1 - cy;
                        piece->vertices[1][2] = z1 - cz;
                        piece->vertices[2][0] = x2 - cx;
                        piece->vertices[2][1] = y2 - cy;
                        piece->vertices[2][2] = z2 - cz;
                    }
                    OPU_BREAK_PLACE_PIECE(piece);
                    j++;
                    triangle++;
                    base = params->radialSpeed;
                    piece->radialSpeed = (base + op_random(params->radialSpeedRange)) * (1.0f / 256.0f);
                    base = params->radialAccel;
                    piece->radialAccel = (base + op_random(params->radialAccelRange)) * (1.0f / 256.0f);
                    base = params->verticalSpeed;
                    piece->verticalSpeed = (base + op_random(params->verticalSpeedRange)) * (1.0f / 256.0f);
                    base = params->verticalAccel;
                    piece->verticalAccel = (base + op_random(params->verticalAccelRange)) * (1.0f / 256.0f);
                    piece->spin[0] = op_random(params->spinRange[0]);
                    piece->spin[1] = op_random(params->spinRange[1]);
                    piece->spin[2] = op_random(params->spinRange[2]);
                    piece->framesLeft = params->lifetime + op_irandom_p(params->lifetimeRange) + MDC_BREAK_FADE_TICKS;
                    piece->tex0[0] = group->tex0[0];
                    piece->tex0[1] = group->tex0[1];
                    piece->color = group->color;
                }
            }
        }
    }
}


#include "opu_mdc_break_vu0.h"

void *op_spr_alloc(int size);
void op_spr_free(int size);
void op_rt_m(void *dst, void *src, void *rot, void *pos);

/* Moves and draws the pieces. They fade in their last 16 ticks and turn back at the ground. At the end it sets the flags of the unit. */
void opus_mdc_break_calc_draw(MdcBreakWork *work, ScriptSub *sub, void *local, void *camera, int paused)
{
    MdcBreakScratch *spr;
    MdcBreakContext *ctx;
    void *packet; /* GS setup, then the first free quadword of buffer 0 */
    int alive HOST_ONLY(= 1); /* not set in the original while the effect is paused */
    int i;
    MdcBreakPiece *e;

    spr = op_spr_alloc(sizeof(*spr));
    ctx = &spr->context;
    if (paused == 0) {
        alive = 0;
        for (i = 0, e = work->pieces; i < work->count; i++, e++) {
            s32 frames;

            e->radialSpeed += e->radialAccel;
            e->verticalSpeed += e->verticalAccel;
            e->distance += e->radialSpeed;
            e->verticalOffset += e->verticalSpeed;
            OPU_BREAK_SPIN(e);
            __asm__("" : : "r"(0), "r"(0)); /* DEBT(ORDER): keep a0 at zero and the fade limit in a1. */
            frames = e->framesLeft - 1;
            if (frames <= 0) {
                frames = 0;
            } else {
                alive++;
            }
            e->framesLeft = frames;
            frames <<= 3;
            if (frames >= 0x80) {
                frames = 0x80;
            }
            ((u8 *)&e->color)[3] = frames;
        }
    }

    if (alive == 0) {
        sub->flags.events |= work->params->completionFlags;
    } else {
        /* Quadword loads preserve the order of the GS setup stores. */
        GsEnvPacket *env = &g_GsEnvInitPacket;
        Vec4 *unitMtx = ctx->identity;

        spr->setup.dma[0] = DMA_TAG_END(5);
        spr->setup.gif[0] = SCE_GIF_SET_TAG(1, 1, 1, MDC_BREAK_PRIM, 0, 4);
        spr->setup.gif[1] = GIF_REGS_AD(7);
        spr->setup.alpha.value = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0);
        spr->setup.alpha.high = 0;
        spr->setup.alpha.reg = GS_REG_ALPHA_1;
        spr->setup.test = gsEnvQuad(&env->test);
        spr->setup.zbuf = gsEnvQuad(&env->zbuf);
        spr->setup.clamp.data = 0ULL;
        spr->setup.clamp.reg = GS_REG_CLAMP_1;
        sceGsSyncPath(0, 0);
        packet = &spr->setup;
        sceDmaSend(g_OpDmaGif, DMA_SCRATCHPAD_CHAIN(packet));
        sceGsSyncPath(0, 0);

        spr->pieceTag.ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, MDC_BREAK_PRIM, 0, 10);
        spr->pieceTag.ul64[1] = GIF_REG_AD | (GIF_REGS_TRIANGLE(GIF_REG_ST, GIF_REG_RGBAQ, GIF_REG_XYZF2) << 4);
        op_mul_m(ctx->viewLocal, camera, local);
        op_unit_m(&unitMtx->x);

        OP_MDC_BREAK_INIT_VU0(&g_OpClipBounds, ctx);
        packet = &spr->buffers[0][2];
        ctx->base.pointer = spr;
        ctx->cursor.pointer = packet;
        e = work->pieces;
        ctx->bufferIndex = 0;

        for (i = 0; i < work->count; i++, e++) {
            OPU_BREAK_MOVE(e, work);
            if (e->centroid[1] >= work->ground) {
                e->verticalSpeed = -e->verticalSpeed;
            }
            op_rt_m(ctx->viewPiece, unitMtx, e->rotation, e->centroid);
            op_mul_m(ctx->viewPiece, ctx->viewLocal, ctx->viewPiece);
            OP_MDC_BREAK_DRAW_PIECE(e, ctx, spr);
        }
        g_OpDrawStats.submittedTriangles += ctx->processed;
        g_OpDrawStats.drawnTriangles += ctx->pieces;
    }

    sceGsSyncPath(0, 0);
    op_spr_free(sizeof(*spr));
}

void opus_mdc_rec_init(OpWeaponTrail *trail, int history, int subdivisions, int segments);
int MsDetachWeapon(int character, int mode);

/* The second bone matrix spans the regular modelMatrix and drawMatrix scratch slots. */
typedef struct {
    MatrixRows root;
    MatrixRows first;
    float reserved80[2][4];
    MatrixRows second;
} OpTrailTransforms;

enum {
    TRAIL_HISTORY = 8,
    TRAIL_SUBDIVISIONS = 16,
    TRAIL_REBASE_SAMPLE = 0x1000
};

/* 0: start a trail between two bones, 1: add the points of now, of the weapon if the character id is below 0x14.
 * 2: op_et_weapon_afterimage, 3: fade it. 4 / 5: MsDetachWeapon 0 / 1, characters below 8 only. 6 / 7: MsSetChrShadow 2 / 0. */
u16 *opu_weapon_etc(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;

    switch (((s16)th->flags & OPUS_MODE_MASK) >> 12) {
    case 0: {
        u16 count = (int)sub->params[1].xyz[0];
        int size;
        OpWeaponTrail *trail;

        sub->drawSelector = pc[1];
        sub->data.shadow.count = count;
        size = (count * TRAIL_SUBDIVISIONS * sizeof(OpTrailPair)) | (sizeof(OpWeaponTrail) + TRAIL_HISTORY * sizeof(OpTrailPair));
        sub->data.shadow.firstBone = pc[2];
        sub->data.shadow.secondBone = pc[3];
        pc += 4;
        trail = op_malloc(th->pool.heap, size);
        sub->work.trail = trail;
        opus_mdc_rec_init(trail, TRAIL_HISTORY, TRAIL_SUBDIVISIONS, sub->data.shadow.count);
        opus_draw_on(&th->pool.slots, th->slotIndex);
        break;
    }
    case 1: {
        if (th->updatesPaused == 0) {
            Chr *chr;
            if (sub->characterId < BTL_MON_TOP) {
                chr = MsGetWeaponHandle(sub->characterId, 0);
            } else {
                chr = (Chr *)owu_chr_hd[sub->characterId];
            }
            if (chr != 0) {
                OpTrailTransforms *matrices = (OpTrailTransforms *)th;
                Ch_GetRootGlobalMatrix(chr, matrices->root);
                opus_get_bone_matrix(matrices->first, chr, sub->data.shadow.firstBone);
                opus_get_bone_matrix(matrices->second, chr, sub->data.shadow.secondBone);
                op_mul_m(matrices->first, matrices->root, matrices->first);
                op_mul_m(matrices->second, matrices->root, matrices->second);
                op_2point_shadow(sub->work.trail, matrices->first[3], matrices->second[3]);
            }
        }
        pc += 1;
        break;
    }
    case 2: {
        OpusPool *pool;
        int afterimage = op_et_weapon_afterimage((Chr *)owu_chr_hd[sub->characterId], 0, 0, 0, 0, 0, 0);
        pool = &th->pool;
        {
            int *afterimageId = &sub->scratch.afterimageId;
            *afterimageId = afterimage;
        }
        if (pool->slots.owner == g_OpusPools[OP_POOL_RESIDENT]) {
            pool->cur_used++;
            if (pool->slots.max_used < pool->cur_used) {
                pool->slots.max_used = pool->cur_used;
            }
        }
        pc += 9;
        break;
    }
    case 3:
        op_et_weapon_afterimage_fade(sub->scratch.afterimageId);
        pc += 1;
        break;
    case 4:
        if (sub->characterId < BTL_VALEFOR) {
            MsDetachWeapon(sub->characterId, 0);
        }
        pc += 1;
        break;
    case 5:
        if (sub->characterId < BTL_VALEFOR) {
            MsDetachWeapon(sub->characterId, 1);
        }
        pc += 1;
        break;
    case 6: {
        int flag = 2;
        goto set_shadow; /* DEBT(GOTO): the jump table loads the argument before the shared call. */
    case 7:
        flag = 0;
    set_shadow:
        opu_code_name_print(th, pc);
        pc += 1;
        MsSetChrShadow(sub->characterId, flag);
        break;
    }
    }
    return pc;
}

void opus_mdc_rec_init(OpWeaponTrail *trail, int history, int subdivisions, int segments)
{
    trail->sampleCount = 0;
    trail->historyCapacity = history;
    trail->subdivisions = subdivisions;
    trail->segmentCapacity = segments;
    trail->visiblePairs = 0;
    trail->history = (OpTrailPair *)(trail + 1);
    trail->pairs = trail->history + history;
}

void op_2point_shadow(OpWeaponTrail *trail, void *first, void *second)
{
    OpTrailPair *newest = (OpTrailPair *)(trail + 1);
    s16 capacity = trail->historyCapacity;
    s16 count = trail->sampleCount;

    newest += (s16)(count % capacity);
    OPU_STORE_TRAIL_PAIR(newest, first, second);
    trail->visiblePairs = 0;
    newest->second[3] = 1.0f;
    newest->first[3] = 1.0f;
    if (count != 0) {
        int size = capacity * sizeof(OpTrailPair);
        u_long128 *points = (u_long128 *)op_spr_alloc(size);
        u_long128 *point;
        float *knots;
        float *out;
        float t, dt;
        int n; /* samples in the ring, the new one included */
        int k; /* number of the segment (from 1), at the end the number of finished segments */
        s16 idx; /* a sample of the history ring, then the segment that is written */
        int i;

        knots = (float *)(points + trail->historyCapacity);
        n = trail->sampleCount < trail->historyCapacity ? trail->sampleCount + 1 : trail->historyCapacity;
        if (trail->sampleCount >= trail->segmentCapacity) {
            k = trail->sampleCount % trail->segmentCapacity + 1;
        } else {
            k = 1;
        }
        trail->firstPair = k * trail->subdivisions;
        /* the first edge: ring to points from the oldest sample on, then a spline through it */
        idx = trail->sampleCount - trail->historyCapacity + 1;
        if (idx < 0) {
            idx = 0;
        }
        for (i = 0, point = points; i < trail->historyCapacity; i++, point++) {
            idx %= trail->historyCapacity;
            OPU_COPY_TRAIL_POINT(point, &trail->history[idx], 0);
            idx++;
        }
        op_spline_xyz_table(knots, (float *)points, n);
        idx = trail->sampleCount % trail->segmentCapacity;
        t = knots[n - 2];
        dt = 1.0f - t;
        out = (float *)&trail->pairs[idx * trail->subdivisions];
        if (dt == 0.0f) {
            dt = 1e-11f;
        }
        dt /= trail->subdivisions;
        t += dt;
        for (i = 1; i <= trail->subdivisions; i++) {
            op_spline_xyz(out, t, (float *)points, knots, n);
            t += dt;
            out[3] = 1.0f;
            out += sizeof(OpTrailPair) / sizeof(float);
        }

        /* the second edge */
        idx = trail->sampleCount - trail->historyCapacity + 1;
        if (idx < 0) {
            idx = 0;
        }
        for (i = 0, point = points; i < trail->historyCapacity; i++, point++) {
            idx %= trail->historyCapacity;
            OPU_COPY_TRAIL_POINT(point, &trail->history[idx], 0x10);
            idx++;
        }
        op_spline_xyz_table(knots, (float *)points, n);
        idx = trail->sampleCount % trail->segmentCapacity;
        t = knots[n - 2];
        dt = 1.0f - t;
        out = (float *)&trail->pairs[idx * trail->subdivisions];
        out += sizeof(trail->pairs->first) / sizeof(float);
        if (dt == 0.0f) {
            dt = 1e-11f;
        }
        dt /= trail->subdivisions;
        t += dt;
        for (i = 1; i <= trail->subdivisions; i++) {
            op_spline_xyz(out, t, (float *)points, knots, n);
            t += dt;
            out[3] = 1.0f;
            out += sizeof(OpTrailPair) / sizeof(float);
        }

        if (trail->sampleCount < trail->segmentCapacity) {
            k = trail->sampleCount;
        } else {
            k = trail->segmentCapacity;
        }
        trail->visiblePairs = k * trail->subdivisions;
        op_spr_free(size);
    }
    trail->sampleCount++;
    if (trail->sampleCount >= TRAIL_REBASE_SAMPLE) {
        trail->sampleCount = trail->historyCapacity + trail->sampleCount % trail->historyCapacity;
    }
}


void op_rtp_w1(void *dst, void *mat, void *src);
void op_packet_add_ot_model(void *pkt, s32 qwc, s32 pri, s32 flag);
extern MatrixRows g_OpCameraMatrix;
extern MatrixRows g_OpScreenMatrix;

enum {
    TRAIL_PRIM = GS_PRIM_TRIANGLE_STRIP | GS_PRIM_GOURAUD | GS_PRIM_BLEND,
    TRAIL_CLIP_MIN = 0x5000,
    TRAIL_CLIP_SPAN = 0x6000,
    TRAIL_ADC = 0x8000, /* skip the drawing kick across a break in the strip */
    TRAIL_PRIORITY = 0x3FF
};

typedef struct {
    u64 ot[2];
    u64 setupTag;
    u64 setupRegs;
    s16 alphaMode;
    s16 pad22;
    u32 alphaFix;
    u64 alphaReg;
    u64 drawTag;
    u64 drawRegs;
} Shadow2PHdr;

typedef struct {
    u32 rgba0[4];
    u32 xyz0[4];
    u32 rgba1[4];
    u32 xyz1[4];
} Shadow2PPair;

/* Fade the second edge along the ribbon. The first is fully transparent. */
u8 *weaponShadowDraw(OpWeaponTrail *trail, s32 progress, u8 *pkt, u32 lastColor, u32 firstColor, s16 alphaMode)
{
    MatrixRows mat;
    s32 i;
    s32 r, g, a;
    s32 dr, dg, db, da;
    s32 b;
    s32 total;
    s32 offset;
    s32 count;
    s32 idx;
    s32 capacity;
    s32 prev_ok; /* the previous point was drawn, so this one continues the strip */
    u32 x, y;
    u8 *cur;

    if (trail->visiblePairs == 0) {
        return pkt;
    }
    total = (s16)trail->subdivisions * (s16)trail->segmentCapacity;
    r = (firstColor & 0xFF) << 16;
    g = (firstColor & 0xFF00) << 8;
    b = firstColor & 0xFF0000;
    a = (firstColor & 0xFF000000) >> 8;

    {
        s32 nr = r - (s32)((lastColor & 0xFF) << 16);
        s32 ng = g - (s32)((lastColor & 0xFF00) << 8);
        s32 nb = b - (s32)(lastColor & 0xFF0000);
        s32 na = a - (s32)((lastColor & 0xFF000000) >> 8);
        dr = nr / total;
        dg = ng / total;
        db = nb / total;
        da = na / total;
    }

    offset = (total * progress) / 256;
    if (offset <= -total || offset >= total) {
        return pkt;
    }
    if (offset < 0) {
        count = trail->visiblePairs + offset;
        if (count < 2) {
            return pkt;
        }
        idx = trail->firstPair - offset;
    } else {
        count = trail->visiblePairs - offset;
        if (count < 2) {
            return pkt;
        }
        idx = trail->firstPair;
    }

    {
        Shadow2PHdr *hdr;
        s16 *half; /* DEBT(CAST): halfword aliases order the two alpha writes after the setup tag. */
        u64 tag = (s64)((count * 2) | GIF_TAG_EOP) | SCE_GIF_SET_TAG(0, 0, 1, TRAIL_PRIM, 0, 2);
        cur = pkt;
        hdr = (Shadow2PHdr *)cur;
        half = (s16 *)cur;
        hdr->setupTag = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 1);
        hdr->setupRegs = GIF_REG_AD;
        half[offsetof(Shadow2PHdr, alphaMode) / sizeof(*half)] = alphaMode;
        /* Game bug: the FIX write lands at +0x34 instead of +0x24.
         * The next GIF tag overwrites it before the GS sees it. */
        half[offsetof(Shadow2PHdr, drawTag) / sizeof(*half) + 2] = alphaMode >> 8;
        hdr->alphaReg = GS_REG_ALPHA_1;
        hdr->drawTag = tag;
        hdr->drawRegs = GIF_REGS2(GIF_REG_RGBAQ, GIF_REG_XYZF2);
    }
    op_unit_m(mat[0]);
    cur += sizeof(Shadow2PHdr);
    sceVu0MulMatrix(mat, g_OpCameraMatrix, mat);
    sceVu0MulMatrix(mat, g_OpScreenMatrix, mat);

    prev_ok = 0;
    capacity = (s16)trail->subdivisions * (s16)trail->segmentCapacity;
    for (i = 0; i < count; i++, cur += sizeof(Shadow2PPair), idx++) {
        Shadow2PPair *pair = (Shadow2PPair *)cur;
        OpTrailPair *vertex = &trail->pairs[idx % capacity];
        u32 *xyz;

        pair->rgba0[0] = 0;
        pair->rgba0[1] = 0;
        pair->rgba0[2] = 0;
        pair->rgba0[3] = 0;

        pair->rgba1[0] = r >> 16;
        pair->rgba1[1] = g >> 16;
        pair->rgba1[2] = b >> 16;
        pair->rgba1[3] = a >> 16;

        r -= dr;
        g -= dg;
        b -= db;
        a -= da;

        op_rtp_w1(pair->xyz0, mat, vertex->first);
        xyz = pair->xyz0;
        if ((s32)xyz[3] >= 2 && (x = xyz[0], y = xyz[1],
            x - TRAIL_CLIP_MIN <= TRAIL_CLIP_SPAN && y - TRAIL_CLIP_MIN <= TRAIL_CLIP_SPAN)) {
            if (prev_ok != 0) {
                xyz[3] = 0;
            } else {
                xyz[3] = TRAIL_ADC;
            }
            prev_ok = 1;
        } else {
            prev_ok = 0;
            xyz[3] = TRAIL_ADC;
        }

        op_rtp_w1(pair->xyz1, mat, vertex->second);
        xyz = pair->xyz1;
        if ((s32)xyz[3] >= 2 && (x = xyz[0], y = xyz[1],
            x - TRAIL_CLIP_MIN <= TRAIL_CLIP_SPAN && y - TRAIL_CLIP_MIN <= TRAIL_CLIP_SPAN)) {
            if (prev_ok != 0) {
                xyz[3] = 0;
            } else {
                xyz[3] = TRAIL_ADC;
            }
            prev_ok = 1;
        } else {
            prev_ok = 0;
            xyz[3] = TRAIL_ADC;
        }
    }

    op_packet_add_ot_model(pkt, (cur - pkt) / (s32)sizeof(Qword), TRAIL_PRIORITY, 0);
    g_OpDrawStats.submittedQuads += count;
    g_OpDrawStats.drawnQuads += count;
    return cur;
}


/* Short forms end after the opcode or first operand. The interpreter
 * prefetches the cue index even when the opcode consumes no operands. */
typedef struct {
    u16 opcode;
    union {
        u16 cue;
        s16 musicVolume;
    } first;
    union {
        s16 streamChannel;
        s16 fadeDuration;
    } second;
} OpuSoundCommand;

typedef struct {
    u16 opcode;
    s16 bankIndex;
    s16 effect;
} OpuVibrationCommand;

enum {
    OPU_SE_SHARED = 0x800,
    OPU_SE_SHARED_MASK = 8,
    OPU_SE_CUE_LIMIT = 1000,
    OPU_VIBRATION_SLOT = 7
};

/* Sound. 0: play. 0x1000: op_oef2_sound_cue_multi, 0x2000: free, 0x3000: wait for op_oef2_sound_cue_check
 * (0x800: mask 8 instead of the bit of the effect file). 0x4000: play at the unit, 0x5000: move there. 0x6000: stream.
 * 0x7000 / 0x8000: steps of the character on / off, 0x9000 / 0xA000: of all battle characters.
 * 0xB000: fade out. 0xC000: volume of the music. */
u16 *opu_se(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    u8 resourceIndex = sub->resourceIndex;
    OpuSoundCommand *cmd = (OpuSoundCommand *)pc;
    u16 cue = cmd->first.cue;
    Oef2Hdr *resource = th->pool.resources[resourceIndex].effect;
    int mask = OPU_SE_SHARED_MASK;
    int i;

    if (!(th->flags & OPU_SE_SHARED)) {
        mask = OEF2_RESOURCE_MASK_FIRST;
        if (resourceIndex != 0) {
            i = resourceIndex;
            do {
                mask <<= 1;
                i--;
            } while (i != 0);
        }
    }

    switch (th->flags & OPUS_MODE_MASK) {
        case 0x0000:
            pc += 2;
            op_oef2_se_on(op_oef2_a_get(resource, OEF2_TABLE_SOUNDS, cue), CUE_PAN_CENTER, CUE_VOLUME_UNITY);
            break;
        case 0x1000:
            op_oef2_sound_cue_multi(resource, 0, OPU_SE_CUE_LIMIT, mask);
            pc += 1;
            break;
        case 0x2000:
            op_oef2_sep_free_all(mask);
            pc += 1;
            break;
        case 0x3000:
            if (op_oef2_sound_cue_check(mask) == 0) {
                pc += 1;
            } else {
                th->yieldTicks = 1;
            }
            break;
        case 0x4000:
            pc = (u16 *)(cmd + 1);
            op_oef2_se_3d_on(op_oef2_a_get(resource, OEF2_TABLE_SOUNDS, cue), sub->pos, CUE_VOLUME_UNITY);
            break;
        case 0x5000:
            pc = (u16 *)(cmd + 1);
            op_oef2_se_3d_move(op_oef2_a_get(resource, OEF2_TABLE_SOUNDS, cue), sub->pos, CUE_VOLUME_UNITY);
            break;
        case 0x6000:
            op_oef2_stream_cue(op_oef2_a_get(resource, OEF2_TABLE_SOUNDS, cue), cmd->second.streamChannel, mask);
            pc = (u16 *)(cmd + 1);
            break;
        case 0x7000:
            MsChrSEfoot(sub->characterId, 1);
            pc += 1;
            break;
        case 0x8000:
            MsChrSEfoot(sub->characterId, 0);
            pc += 1;
            break;
        case 0x9000:
            for (i = 0; i < OP_BATTLE_HANDLES; i++) {
                if (owu_chr_hd[i] != 0) {
                    MsChrSEfoot(i, 1);
                }
            }
            pc += 1;
            break;
        case 0xA000:
            for (i = 0; i < OP_BATTLE_HANDLES; i++) {
                if (owu_chr_hd[i] != 0) {
                    MsChrSEfoot(i, 0);
                }
            }
            pc += 1;
            break;
        case 0xB000:
            op_oef2_se_fade_out(op_oef2_a_get(resource, OEF2_TABLE_SOUNDS, cue), cmd->second.fadeDuration);
            pc = (u16 *)(cmd + 1);
            break;
        case 0xC000:
            i = SndGetNowPlayMusic();
            if (i >= 0) {
                SndMusicVolumeTranslate(i, cmd->first.musicVolume, 0);
            }
            pc += 2;
            break;
    }
    return pc;
}

u16 *opu_vibration(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    OpuVibrationCommand *cmd = (OpuVibrationCommand *)pc;
    AtelRumbleBank *bank;

    /* DEBT(CAST): these handlers load the flags with lh rather than lhu. */
    if (((s16)th->flags & OPUS_MODE_MASK) == 0) {
        bank = op_oef2_a_get(th->pool.resources[sub->resourceIndex].effect, OEF2_TABLE_VIBRATIONS, cmd->bankIndex);
        TkStopVibrate(OPU_VIBRATION_SLOT);
        TkSetVibrateStream(OPU_VIBRATION_SLOT, cmd->effect, bank);
        pc = (u16 *)(cmd + 1);
    }
    return pc;
}

enum {
    OPU_OVERLAY_DRAW = 11,
    OPU_MIMIC_DRAW = 0x12,
    OPU_GENKO_MAX = 250,
    OPU_GENKO_THRESHOLD = 10,
    OPU_WEAPON_LEVEL_THRESHOLD = 0x21,
    OPU_GROUND_COUNT = 10
};

/* Save the argument and callback target for the overlay draw pass. */
u16 *opu_et_ovl(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    u16 *target = opusJumpAt(pc, 2);
    s16 operand = pc[1];

    switch ((s16)th->flags & OPUS_MODE_MASK) {
    case 0:
        break;
    case 0x1000:
        sub->scratch.h = operand;
        sub->overlayPc = target;
        sub->drawSelector = OPU_OVERLAY_DRAW;
        opus_draw_on(&th->pool.slots, th->slotIndex);
        break;
    }
    return pc + 3;
}

/* 1 / 2: genko counter up (to 250) / down, 3: jump from 10 on. 4: weapon effect at the unit. 5 to 9: bound effect of the character:
 * signal, drawing on, off, end, start. 10 / 11: save / restore the draw flags. 12: hidden by draw-off bits 0 to 6.
 * 13: jump if the weapon has level 0x21 or more. 14 to 18: jump if the character is hidden, unknown or has one of the flags.
 * 19 / 20: jump by bit 1 / 2 of g_OpuEtCondFlags. */
u16 *opu_et_etc(ScriptThread *th, u16 *pc)
{
    OpusPool *pool = &th->pool;
    ScriptSub *sub = th->sub;
    u8 character = sub->characterId;
    Chr *chr = (Chr *)owu_chr_hd[character];
    int index; /* of the weapon or of the character status */
    int mask;

    switch ((s16)(pc[1] - 1)) {
    case 0:
        pool->genkoCounter++;
        if (pool->genkoCounter >= OPU_GENKO_MAX) {
            pool->genkoCounter = OPU_GENKO_MAX;
        }
        pc += 2;
        break;
    case 1:
        if (pool->genkoCounter != 0) {
            pool->genkoCounter--;
        }
        pc += 2;
        break;
    case 2:
        if (pool->genkoCounter >= OPU_GENKO_THRESHOLD) {
            pc = opusJumpAt(pc, 2);
        } else {
            pc += 3;
        }
        break;
    case 3:
        MMI_SQ_ZERO(0, th);
        th->result.vectors[0].y = sub->params[0].xyz[1];
        pc += 2;
        op_et_weapon_effect_on(sub->characterId, sub->pos, th);
        break;
    case 4:
        op_et_bindeff_send_signal(chr, pc[2]);
        pc += 3;
        break;
    case 5:
        op_et_bindeff_draw_on(chr);
        pc += 2;
        break;
    case 6:
        op_et_bindeff_draw_off(chr);
        pc += 2;
        break;
    case 7:
        op_et_bindeff_off(chr);
        pc += 2;
        break;
    case 8:
        op_et_bindeff(chr);
        pc += 2;
        break;
    case 9:
        op_et_draw_flags_save(chr);
        pc += 2;
        break;
    case 10:
        op_et_draw_flags_restore(chr);
        pc += 2;
        break;
    case 11:
        sub->flags.drawOffMask = OP_HIDE_MASK;
        pc += 2;
        break;
    case 12: {
        HandlePool *handles;
        index = opus_get_weapon_index_by_chrid(character);
        handles = &g_OpusHandlePool;
        /* DEBT(CAST): the null test reuses the saved character register (s1). */
        chr = (Chr *)handles->weapon[index];
        if (chr == 0) {
            pc += 3;
        } else {
            if (handles->weaponLevel[index] >= OPU_WEAPON_LEVEL_THRESHOLD) {
                pc = opusJumpAt(pc, 2);
            } else {
                pc += 3;
            }
        }
        break;
    }
    case 13:
        mask = OP_BIND2_WALK_OFF;
        goto check_status; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 14:
        mask = OP_BIND2_BREATH_OFF;
        goto check_status; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 15:
        mask = OP_BIND2_WATER_BIT13;
        goto check_status; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 16:
        mask = OP_BIND2_WATER_BIT12;
        goto check_status; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 17:
        mask = OP_BIND2_FIELD_MODE;
check_status:
        if (Ch_GetHide(chr) != 0) {
            pc = opusJumpAt(pc, 2);
        } else {
            index = opus_get_chr_status_index(chr, 0, 0);
            if (index < 0) {
                pc = opusJumpAt(pc, 2);
            } else {
                OpCharacterStatus *status = &owu_chr_status[index];
                mask |= OP_BIND2_TEST_MASK;
                if ((mask & (status->flags | g_OpEtBindDefaultFlags)) != 0) {
                    pc = opusJumpAt(pc, 2);
                } else {
                    pc += 3;
                }
            }
        }
        break;
    case 18:
        if (g_OpuEtCondFlags & OP_SWORD_ATTRIBUTE_ORIGIN_OFF) {
            pc = opusJumpAt(pc, 2);
        } else {
            pc += 3;
        }
        break;
    case 19:
        if (g_OpuEtCondFlags & OP_NOTICE3_ORIGIN_OFF) {
            pc = opusJumpAt(pc, 2);
        } else {
            pc += 3;
        }
        break;
    }
    return pc;
}

/* Jumps through a table with an entry for each kind of ground under the character */
u16 *opu_bind2(ScriptThread *th, u16 *pc)
{
    Chr *chr = (Chr *)owu_chr_hd[th->sub->characterId];
    int ground;
    u16 *entry;

    if (((s16)th->flags & OPUS_MODE_MASK) == 0) {
        ground = Ch_IdGetEffectTable(chr);
        if (ground >= OPU_GROUND_COUNT) {
            OpDebugPrintf(g_OpuBind2NoGroundIdFmt, ground);
            func_002EA328(1);
        }
        entry = opusJumpAt(pc, 1) + ground;
        pc = (u16 *)((s16)*entry + (sptr)entry); /* DEBT(CAST): signed displacement first in addu. */
    }
    return pc;
}

/* Marks the character as stone, or not (0x1000) */
u16 *opu_astatus(ScriptThread *th, u16 *pc)
{
    Chr *chr = (Chr *)owu_chr_hd[th->sub->characterId];
    OpCharacterStatus *status = &owu_chr_status[opus_get_chr_status_index(chr, 0, 0)];

    switch ((s16)th->flags & OPUS_MODE_MASK) {
    case 0:
        status->statusFlags |= OP_STATUS_STONE;
        pc += 2;
        break;
    case 0x1000:
        status->statusFlags &= ~OP_STATUS_STONE;
        pc += 2;
        break;
    }
    return pc;
}

/* 0: yiDObjToOMD to a fixed address. 0x1000: draw the model that is there with the matrix of the unit. */
u16 *opu_mdmap(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;

    switch ((s16)th->flags & OPUS_MODE_MASK) {
    case 0:
        yiDObjToOMD(OP_DEV_MODEL_BASE, 0);
        pc += 1;
        break;
    case 0x1000:
        pc += 1;
        op_unit_m_scale(th->modelMatrix, sub->params[0].w * (1.0f / 1024));
        op_rt_m(th->modelMatrix, th->modelMatrix, sub->params[0].xyz, sub->pos);
        op_mul_m(th->modelMatrix, opus_local_get(th, sub), th->modelMatrix);
        op_mul_m(th->drawMatrix, th->screenMatrix, th->modelMatrix);
        op_md_draw_map_test((OmdH *)OP_DEV_MODEL_BASE, th->drawMatrix, (void *)OP_MAP_TEST_PACKET);
        break;
    case 0x2000:
        break;
    }
    return pc;
}

typedef struct EncGridCell {
    float position[4];
    float rotation[4];
} EncGridCell;

enum {
    ENC_GRID_SIDE = 12,
    ENC_GRID_STEP = 64,
    ENC_GRID_MAKE = 0, ENC_GRID_DRAW = 1, ENC_WAVE_DRAW = 2,
    ENC_WAIT_BATTLE = 4,
    ENC_MODELS_MAKE = 8, ENC_MODELS_UPDATE = 9,
    ENC_MODELS_DRAW = 10, ENC_MODELS_REFLECT = 11,
    ENC_RAYS_MAKE = 12, ENC_RAYS_DRAW = 13
};
typedef struct EncGrid {
    s16 h0;
    u16 width, height, depth;
    OmdH *model;
    u8 pad0C[0x14];
    float v20[3];
    u32 pad2C;
    EncGridCell cells[ENC_GRID_SIDE * ENC_GRID_SIDE * ENC_GRID_SIDE];
} EncGrid;

void opus_encount0_init(EncGrid *grid);
void opus_encount0_draw(ScriptThread *th, ScriptSub *sub, EncGrid *grid);
void op_ota_encount1_draw(void *work, void *slot);
int MsBattleStartReady(void);
/* Commands 8 and 10/11 each occupy five halfwords. The lighting
 * argument displacement is in bytes from the start of the command. */
typedef struct EncModelInitCommand {
    s16 opcode, operation;
    s16 firstModel, count, mode;
} EncModelInitCommand;

typedef struct EncModelDrawCommand {
    s16 opcode, operation;
    s16 slot, lightOffset;
    s16 x08; /* counted in the command length, never read here */
} EncModelDrawCommand;

enum {
    ENC_MODEL_MOVING = 1,
    ENC_MODELS_START = 1, ENC_MODELS_DONE = 0x8000, /* ScriptSub.flags.events */
    ENC_SURFACE_FLAGS = MODEL_REQ_FLOAT_VERTICES | MODEL_REQ_POINT_LIGHTS | MODEL_REQ_MODEL_ZBUF | MODEL_REQ_PATH3,
    ENC_MODEL_FLAGS = ENC_SURFACE_FLAGS | MODEL_REQ_CULL_BACK
};

typedef struct EncModel {
    u8 active, flags;
    u16 age;
    OmdH *model;
    Vec4 *vertices;
    Vec4 *normals;
    float position[4];
    Vec4 displacement;
    Vec4 velocity;
    Vec4 acceleration;
    float spin[4];
    float radius, angle, initialY;
    u32 pad6C;
} EncModel;

/* Entries are followed by the expanded vertex and normal rows. */
typedef struct EncModels {
    s32 mode;
    u16 first, count;
    u8 pad08[8];
    OpusPool *pool;
    ScriptSub *sub;
    u8 pad18[0x48];
    MatrixRows local;
    u8 padA0[0x40];
    Vec4 upper, lower;
    float maxRadius;
    u8 pad104[0xC];
    EncModel entries[0];
} EncModels;

int opus_encount4_size_get(Oef2Hdr *resource, int index, int count);
void opus_encount4_init(EncModels *models, Oef2Hdr *resource, OpusPool *pool, ScriptSub *sub, EncModelInitCommand *command);
int opus_encount4_calc(EncModels *models, ScriptThread *th, OpusPool *pool, ScriptSub *sub, ScriptSub *slot, s16 *pc);
void opus_encount4_draw(void *models, void *command);
void opus_encount4_ref_draw(void *models, void *command);
/* One ray per pixel along the 512 by 416 viewport perimeter.
   The final edge writes its UVs after advancing to the next record. */
enum {
    ENC_WIDTH = 512, ENC_HEIGHT = 416,
    ENC_ORIGIN_X = 2048 - ENC_WIDTH / 2, ENC_ORIGIN_Y = 2048 - ENC_HEIGHT / 2,
    ENC_TEXELS = 512, ENC_UV_SCALE = ENC_TEXELS * 16,
    ENC_RAYS = 2 * (ENC_WIDTH + ENC_HEIGHT), ENC_RAY_FADE_TICKS = 16,
    ENC_RAY_Z = 0xFFFFFF,
    ENC_RAY_PRIM = GS_PRIM_LINE | GS_PRIM_GOURAUD | GS_PRIM_TEXTURED | GS_PRIM_BLEND
};
typedef struct EncRay {
    float center[4], edge[4];
    u32 colors[2];
    u8 pad28[7], alpha;
    float centerUV[2], edgeUV[2];
    float f40, f44;
    float centerPhase, centerStep;
    float edgePhase, edgeStep;
} EncRay;

typedef struct EncRayWork {
    int w00;
    u8 pad04[0x1C];
    EncRay rays[ENC_RAYS + 1];  /* includes the final UV write */
} EncRayWork;

typedef struct EncRayVertex {
    float stq[3];
    u32 pad0C;
    s32 rgba[4];
    s32 x, y;
    u32 z, adc;
} EncRayVertex;

typedef struct EncRayPair {
    EncRayVertex center, edge;
} EncRayPair;

typedef struct EncRayPacket {
    s64 dmaTag;
    u64 pad08;
    u64 setupTag, setupRegs;
    u64 test, testReg;
    u64 texa, texaReg;
    u64 clamp, clampReg;
    u64 tex0, tex0Reg;
    u32 alphaLow, alphaHigh, alphaReg, pad6C;
    u64 drawTag, drawRegs;
    EncRayPair rays[ENC_RAYS];
} EncRayPacket;

void opus_encount5_make(EncRayWork *work, float *center);
void opus_encount5_draw(ScriptThread *th, ScriptSub *sub, EncRayWork *work, float *pos, EncRayPacket *pkt);

typedef struct EncSurfaceCommand {
    s16 opcode, operation;
    s16 targetSlot, texture;
    s16 lights[5];
} EncSurfaceCommand;

typedef struct EncWork {
    OpusPool *pool;
    ScriptSub *sub;
    ScriptSub *target;
    Oef2Hdr *resource;
    EncSurfaceCommand *command;
    u8 pad14[0xC];
    MatrixRows scale;
    MatrixRows local;
    MatrixRows projection;
} EncWork;

/* Effects at the start of a battle. The ray list reuses the global packet buffer. */
u16 *opu_encount(ScriptThread *th, u16 *instruction)
{
    s16 *pc = (s16 *)instruction;
    ScriptSub *sub = th->sub;
    s16 mode = pc[1];
    Oef2Hdr *resource = th->pool.resources[sub->resourceIndex].effect;
    u8 unused[0x20]; /* DEBT(PADDING): preserve the 160-byte frame. */
    EncGrid *grid;

    switch (mode) {
    case ENC_GRID_MAKE: {
        EncGrid *created = op_malloc(th->pool.heap, sizeof(EncGrid));
        EncGrid **slot = &sub->work.grid; /* typed pointer: a store through the union would order all later accesses behind it */

        *slot = created;
        grid = created;
        grid->width = ENC_GRID_SIDE;
        grid->height = ENC_GRID_SIDE;
        grid->depth = ENC_GRID_SIDE;
        grid->model = op_oef2_a_get(resource, OEF2_TABLE_MODELS, pc[2]);
        pc += 3;
        opus_encount0_init(grid);
        break;
    }
    case ENC_GRID_DRAW:
        grid = sub->work.grid;
        opus_encount0_draw(th, sub, grid);
        pc += 2;
        break;
    case ENC_WAVE_DRAW: {
        EncWork *p = sub->work.surface;
        void *local;
        if (p == 0) {
            EncWork *surface = op_malloc(th->pool.heap, sizeof(EncWork));
            sub->work.surface = surface;
            p = surface;
        }
        p->pool = th->pool.slots.owner;
        p->sub = sub;
        p->target = opus_no_get(&th->pool, sub, pc[2]);
        p->resource = resource;
        p->command = (EncSurfaceCommand *)pc;
        pc += sizeof(EncSurfaceCommand) / sizeof(*pc);
        op_unit_m_scale(p->scale, 1.0f / 16.0f);
        local = opus_local_get(th, sub);
        op_m_copy(p->local, local);
        sceVu0ViewScreenMatrix(p->projection, 512.0f, 0.8f, 0.87285f,
                      sub->params[1].xyz[0] + 2048.0f,
                      sub->params[1].xyz[1] + 2048.0f,
                      1.0f, 16777215.0f, 1.0f, 65536.0f);
        op_func_after_ot3d_set(op_ota_encount1_draw, p, (void *)(sptr)th->slotIndex, 1);
        break;
    }
    case ENC_WAIT_BATTLE:
        if (MsBattleStartReady() != 0) {
            pc += 2;
        } else {
            th->yieldTicks = 1;
        }
        break;
    case ENC_MODELS_MAKE: {
        EncModels *models = op_malloc(th->pool.heap, opus_encount4_size_get(resource, pc[2], pc[3]));
        EncModelInitCommand *command = (EncModelInitCommand *)pc;
        EncModels **slot = &sub->work.models;

        *slot = models;
        pc += sizeof(*command) / sizeof(*pc);
        opus_encount4_init(models, resource, th->pool.slots.owner, sub, command);
        break;
    }
    case ENC_MODELS_UPDATE: {
        OpusPool *pool = &th->pool;
        ScriptSub *target = opus_no_get(pool, sub, pc[2]);
        if (opus_encount4_calc(sub->work.models, th, pool, sub, target, pc) == 0) {
            sub->flags.events |= ENC_MODELS_DONE;
        }
        pc += 3;
        break;
    }
    case ENC_MODELS_DRAW:
    case ENC_MODELS_REFLECT: {
        EncModels *p = sub->work.models;
        void *local = opus_local_get(th, sub);
        op_m_copy(p->local, local);
        if (mode == ENC_MODELS_DRAW) {
            op_func_final_set(opus_encount4_draw, p, pc, 1);
        } else {
            op_func_final_set(opus_encount4_ref_draw, p, pc, 1);
        }
        pc += sizeof(EncModelDrawCommand) / sizeof(*pc);
        break;
    }
    case ENC_RAYS_MAKE:
        MMI_SQ_ZERO(0, th);
        th->result.words[0] = 0;
        th->result.words[1] = 0;
        opus_encount5_make((EncRayWork *)OP_GLOBAL_PACKET_BASE, th->result.values[0]);
        pc += 1;
        break;
    case ENC_RAYS_DRAW:
        MMI_SQ_ZERO(0, th);
        th->result.vectors[0].x = 2048.0f;
        th->result.vectors[0].y = 2048.0f;
        opus_encount5_draw(th, sub, (EncRayWork *)OP_GLOBAL_PACKET_BASE, sub->pos, th->pool.slots.workBuffer);
        pc += 1;
        break;
    }
    return (u16 *)pc;
}

void opus_encount0_init(EncGrid *grid)
{
    int i;
    int j;
    int k;
    EncGridCell *cell;
    float rotationX;
    float positionZ;
    float positionY;
    float positionX;
    float rotationY;
    float rotationZ;
    float step;

    cell = grid->cells;
    grid->v20[2] = 0.0f;
    rotationX = grid->v20[2];
    rotationY = rotationX;
    grid->v20[0] = 16.0f;
    rotationZ = rotationY;
    positionZ = rotationY;
    grid->v20[1] = 32.0f;
    step = ENC_GRID_STEP;
    rotationX = 2112.0f;
    for (k = 0; k < grid->depth; k++) {
        positionY = 0.0f;
        for (j = 0; j < grid->height; j++) {
            positionX = 0.0f;
            for (i = 0; i < grid->width; i++) {
                cell->position[0] = positionX;
                cell->position[1] = positionY;
                cell->position[2] = positionZ;
                cell->position[3] = 1.0f;
                cell->rotation[0] = rotationX;
                cell->rotation[1] = rotationY;
                cell->rotation[2] = rotationZ;
                cell->rotation[3] = 1.0f;
                positionX -= step;
                rotationX += 64.0f;
                cell++;
            }
            positionY -= step;
        }
        positionZ -= step;
    }
}

/* Each axis wraps independently into a cube centred at the script origin. */
void opus_encount0_draw(ScriptThread *th, ScriptSub *sub, EncGrid *grid)
{
    OpusPool *pool = &th->pool;
    void *drawMatrix;
    void *scaleMatrix;
    OpMdDrawReq *ctx = &th->scratch.draw;
    EncGridCell *p = grid->cells;
    float dx = sub->velocity[1].xyz[0];
    float dy = sub->velocity[1].xyz[1];
    float dz = sub->velocity[1].xyz[2];
    float rx = sub->velocity[0].xyz[0];
    float ry = sub->velocity[0].xyz[1];
    float rz;
    float f; /* the scale of the slot, then the wrapped coordinates */
    s32 span;
    s32 halfSpan;
    s32 x, r; /* wrapped coordinate, and its signed remainder */
    s32 i;

    {
        float unit;
        uptr value; /* DEBT(TYPE): one register for the blend mode, then the address of the work buffer. */
        u32 word; /* the texture offsets, then the draw parameters */
        u32 flags;
        const s32 *params = &sub->data.draw.params.word;
        ctx->color.packed = 0x80808080;
        drawMatrix = th->drawMatrix;
        scaleMatrix = th->workMatrix.values;
        value = sub->data.draw.mode.alphaBlend;
        ctx->alphaBlend = value;
        *(u64 *)&ctx->uv.packed = 0; /* DEBT(CAST): keep the UV clear after the ID store. */
        f = sub->params[0].w;
        unit = f * (1.0f / 2097152.0f);
        rz = sub->velocity[0].xyz[2];
        flags = sub->data.draw.flags;
        th->scratch.draw.flags = flags;
        value = (uptr)pool->slots.workBuffer;
        word = sub->data.draw.textureOffsets.packed;
        ctx->specular = 0;
        ctx->textureOffsets.packed = word;
        MODEL_GEOMETRY_CLEAR(&ctx->geometry);
        ctx->secondMatrix = 0;
        word = *params;
        ctx->drawParams = word;
        ctx->matrix = drawMatrix;
        ctx->workBuffer = (u8 *)value;
        op_unit_m_scale(scaleMatrix, unit);
    }
    th->workMatrix.values[1][1] *= sub->params[1].w * (1.0f / 256.0f);

    span = grid->width * ENC_GRID_STEP;
    halfSpan = (u32)span >> 1;
    for (i = 0; i < grid->width * grid->height * grid->depth; i++, p++) {
        if (th->updatesPaused == 0) {
            p->position[0] += dx;
            p->position[1] += dy;
            p->position[2] += dz;
            p->rotation[0] += rx;
            p->rotation[1] += ry;
            p->rotation[2] += rz;
        }
        x = (s32)p->position[0];
        r = x % span;
        x = r >= 0 ? r : r + span;
        x -= halfSpan;
        f = (float)x;
        th->result.vectors[0].x = f;
        x = (s32)p->position[1];
        r = x % span;
        x = r >= 0 ? r : r + span;
        x -= halfSpan;
        f = (float)x;
        th->result.vectors[0].y = f;
        x = (s32)p->position[2];
        r = x % span;
        x = r >= 0 ? r : r + span;
        x -= halfSpan;
        f = (float)x;
        th->result.vectors[0].z = f;
        th->result.vectors[0].w = 1.0f;

        op_rt_m(th->modelMatrix, scaleMatrix, p->rotation, th);
        op_mul_m(th->modelMatrix, opus_local_get(th, sub), th->modelMatrix);
        op_mul_m(drawMatrix, th->screenMatrix, th->modelMatrix);
        ctx->viewMatrix = th->modelMatrix;
        ctx->packet = pool->packetCursor;
        pool->packetCursor = op1_md_draw(grid->model, ctx);
    }
}

void *op_spr_alloc(int);
void op_spr_free(int);
enum {
    ENC_SECTORS = 16,
    ENC_TURN = 4096,
    ENC_ANGLE_MASK = ENC_TURN - 1,
    ENC_SECTOR_ANGLE = ENC_TURN / ENC_SECTORS,
    ENC_SURFACE_SCRATCH = 0x400,
    ENC_SEGMENTS = 24,
    ENC_RING_POINTS = ENC_SEGMENTS + 1,
    ENC_POINT_COUNT = (ENC_SECTORS + 1) * ENC_RING_POINTS,
    ENC_QUAD_COUNT = ENC_SECTORS * ENC_SEGMENTS
};

/* The last angular row duplicates the first to close the seam.
 * The first primitive header is part of OmdH. */
typedef struct EncSurface {
    OmdH model;
    OmdGT4L quads[ENC_QUAD_COUNT];
    OmdPrimH end;
    Vec4 vertices[ENC_POINT_COUNT];
    Vec4 normals[ENC_POINT_COUNT];
} EncSurface;

void *op_ota_encount1_surface_make(ScriptSub *shape, ScriptSub *wave, Oef2TextureHeader *src, EncSurface *surface, EncWork *work);
void op_zbuf_fill(s32);

/* The last lane of a parameter vector is a float here and a packed word elsewhere (opp_model.c reads it as u32). */
typedef union OpusParameterWord {
    float value;
    u32 word;
} OpusParameterWord;

/* Generate the lit wave in the pool buffer, then draw it over a cleared depth buffer. */
void op_ota_encount1_draw(void *work, void *slot)
{
    EncWork *w = work;
    Oef2TextureCopy buf;
    EncSurface *surface;
    ScriptThread *mem = op_spr_alloc(ENC_SURFACE_SCRATCH);
    EncSurfaceCommand *command = w->command;
    OpMdDrawReq *request = &mem->scratch.draw;
    ScriptSub *source = w->sub;
    OpusPool *pool = w->pool;
    ScriptSub *target = w->target;
    float light;

    op_oef2_tex0_get(w->resource, command->texture, &buf);
    surface = pool->slots.workBuffer;
    op_ota_encount1_surface_make(source, target, &buf.packed, surface, w);
    opps_md_init_notc(request, mem, pool, source, -1);
    mem->scratch.draw.flags = ENC_SURFACE_FLAGS;
    request->specular = 0;
    request->workBuffer = (void *)OP_ENCOUNTER_WORK;
    opps_md_point4_init(request, mem, pool, source, command->lights);
    request->baseLevel = (s32)(source->params[0].w * 0.5f);
    light = ((OpusParameterWord *)&source->params[1].w)->value; /* DEBT(TYPE): load before writing clip bounds. */
    request->left = 1;
    request->right = ENC_WIDTH - 1;
    request->top = 1;
    request->bottom = ENC_HEIGHT - 1;
    request->lightLevel = (s32)(light * 0.5f);
    op_m_copy(mem->modelMatrix, w->scale);
    op_mul_m(mem->drawMatrix, w->local, mem->modelMatrix);
    op_mul_m(mem->drawMatrix, w->projection, mem->drawMatrix);
    op_zbuf_fill(0);
    op1_md_draw(&surface->model, request);
    op_spr_free(ENC_SURFACE_SCRATCH);
}

/* Builds the wavy disc of encounter effect 1: ENC_SECTORS sectors with ENC_RING_POINTS points each, from the centre
 * outwards. shape->params[0] holds the first step of the radius and its growth. The wave is a sine over the distance
 * from the centre: wave->params[0] holds its angle, wave->params[1] its height, each with a step and the growth of
 * the step. The normals follow the slope of the wave. The texture coordinates are the places of the points on the
 * screen before the wave moves them, and the opacity falls from the centre to the edge.
 * The empty `__asm__` statements at the quad colour emit no instruction: they give the registers and the order of
 * the original there. */
extern float eff_sin_t[];

#define ENC_VERTICES(omd) ((Vec4 *)((u8 *)(omd) + (omd)->va))
#define ENC_NORMALS(omd) ((Vec4 *)((u8 *)(omd) + (omd)->na))

void *op_ota_encount1_surface_make(ScriptSub *shape, ScriptSub *wave, Oef2TextureHeader *src, EncSurface *surface, EncWork *work)
{
    OmdH *model = &surface->model;
    OmdPrimH *group = model->prim;
    void *scale, *local, *projection;
    OmdGT4L *quads = surface->quads;
    OmdGT4L *quad;
    MatrixRows mtx;
    s32 screen[4];
    float vec[4];
    Vec4 *vertex;
    Vec4 *normal;
    int n;     /* a table index, then the first point of a row of quads */
    int i, j;
    int index; /* a table index, then a point, then the opacity */
    int angle, cosAngle;
    int prev; /* direction of the segment before */
    float turn; /* the wave, then the direction of a segment */
    float turnStep;
    float size, sizeStep; /* the distance from the centre, or the height of the wave */
    float height;
    float radius;
    float xCentre, yCentre; /* centre of the texture */
    float xScale, yScale;   /* texture units for one unit of length */
    float xOther, yOther;   /* the scales to the other side */
    float y;
    u32 bits;

    model->flag = OMD_REGION_CLAMP;
    model->pa = offsetof(OmdH, prim);
    model->va = offsetof(EncSurface, vertices);
    model->na = offsetof(EncSurface, normals);
    model->pc = ENC_QUAD_COUNT;
    model->vc = ENC_POINT_COUNT;
    model->nc = ENC_POINT_COUNT;
    local = work->local;
    scale = work->scale;
    projection = work->projection;
    group->ptype = OMD_GT4L;
    group->pc = model->pc;
    *(u64 *)&group->tex0 = src->tex0; /* DEBT(CAST): aligned TEX0 store */

    vertex = ENC_VERTICES(model);
    normal = ENC_NORMALS(model);
    for (i = 0; i <= ENC_SECTORS; i++) {
        angle = i * ENC_SECTOR_ANGLE;
        cosAngle = (angle + ENC_TURN / 4) & ENC_ANGLE_MASK;
        size = 0.0f;
        sizeStep = shape->params[0].xyz[0];
        for (j = 0; j < ENC_RING_POINTS; j++) {
            float x;

            normal->x = eff_sin_t[cosAngle];
            normal->y = eff_sin_t[angle];
            normal++;
            x = eff_sin_t[cosAngle] * size;
            y = eff_sin_t[angle] * size;
            vertex->x = x;
            vertex->y = y;
            vertex++;
            sizeStep += shape->params[0].xyz[1];
            size += sizeStep;
        }
    }

    size = wave->params[1].xyz[0];
    sizeStep = wave->params[1].xyz[1];
    turn = wave->params[0].xyz[0];
    turnStep = wave->params[0].xyz[1];
    for (i = 0; i < ENC_RING_POINTS; i++) {
        index = (s32)turn;
        index &= ENC_ANGLE_MASK;
        height = eff_sin_t[index] * size;
        vertex = ENC_VERTICES(model) + i;
        if (index < ENC_TURN / 2) {
            n = index / 2;
            n += ENC_TURN / 8;
        } else {
            n = index - ENC_TURN / 2;
            n = n / 2;
            n += ENC_TURN / 8;
        }
        y = eff_sin_t[n];
        /* DEBT(FAKE): the square root is moved to $f5 and never read; one instruction, no C equivalent */
        OPU_UNUSED_SQRT(y * y, bits);
        for (j = 0; j <= ENC_SECTORS; j++) {
            vertex->z = height;
            vertex->w = 1.0f;
            vertex += ENC_RING_POINTS;
        }
        sizeStep += wave->params[1].xyz[2];
        size += sizeStep;
        turnStep += wave->params[0].xyz[2];
        turn += turnStep;
    }

    vertex = ENC_VERTICES(model);
    turn = op_deg_get(0, vertex->x, vertex->z, vertex[1].x, vertex[1].z);
    prev = (s32)turn;
    prev = (prev - ENC_TURN / 4) & ENC_ANGLE_MASK;
    for (i = 0; i < ENC_RING_POINTS; i++) {
        if (i == 0) {
            index = prev;
        } else {
            if (i == ENC_SEGMENTS) {
                /* there is no next point: the direction of the last segment stays */
                vertex = ENC_VERTICES(model) + i; /* DEBT(FAKE): not read afterwards; the original has it */
            } else {
                vertex = ENC_VERTICES(model) + i;
                turn = op_deg_get(0, vertex->x, vertex->z, vertex[1].x, vertex[1].z);
            }
            index = (s32)turn;
            index = (index - ENC_TURN / 4) & ENC_ANGLE_MASK;
        }
        if (index >= ENC_TURN / 2) {
            index -= ENC_TURN;
        }
        if (prev >= ENC_TURN / 2) {
            prev -= ENC_TURN;
        }
        prev = ((index + prev) / 2) & ENC_ANGLE_MASK;
        normal = ENC_NORMALS(model) + i;
        xOther = eff_sin_t[prev];
        y = eff_sin_t[(prev + ENC_TURN / 4) & ENC_ANGLE_MASK];
        for (j = 0; j <= ENC_SECTORS; j++) {
            normal->x *= xOther;
            normal->y *= xOther;
            normal->z = y;
            normal += ENC_RING_POINTS;
        }
    }

    radius = 0.0f;
    sizeStep = shape->params[0].xyz[0];
    for (i = 0; i < ENC_RING_POINTS; i++) {
        sizeStep += shape->params[0].xyz[1];
        radius += sizeStep;
    }
    op_mul_m(mtx, local, scale);
    op_mul_m(mtx, projection, mtx);
    MMI_SQ_ZERO(0, vec);
    op_rtp_w1(screen, mtx, vec);
    xCentre = (float)(screen[0] - ENC_ORIGIN_X * 16) / ENC_UV_SCALE;
    yCentre = (float)(screen[1] - ENC_ORIGIN_Y * 16) / ENC_UV_SCALE;
    vec[0] = radius;
    op_rtp_w1(screen, mtx, vec);
    xScale = (float)(screen[0] - ENC_ORIGIN_X * 16) / ENC_UV_SCALE;
    vec[0] = -radius;
    op_rtp_w1(screen, mtx, vec);
    xOther = (float)(screen[0] - ENC_ORIGIN_X * 16) / ENC_UV_SCALE;
    MMI_SQ_ZERO(0, vec);
    vec[1] = radius;
    op_rtp_w1(screen, mtx, vec);
    yScale = (float)(screen[1] - ENC_ORIGIN_Y * 16) / ENC_UV_SCALE;
    vec[1] = -radius;
    op_rtp_w1(screen, mtx, vec);
    yOther = (float)(screen[1] - ENC_ORIGIN_Y * 16) / ENC_UV_SCALE;
    xScale -= xCentre;
    if (xScale < 0.0f) {
        xScale = 0.0f - xScale;
    }
    xOther -= xCentre;
    if (xOther < 0.0f) {
        xOther = 0.0f - xOther;
    }
    yScale -= yCentre;
    if (yScale < 0.0f) {
        yScale = 0.0f - yScale;
    }
    yOther -= yCentre;
    if (yOther < 0.0f) {
        yOther = 0.0f - yOther;
    }
    xScale = (xScale + xOther) / (radius + radius);
    yScale = (yScale + yOther) / (radius + radius);

    quad = quads;
    for (i = 0; i < ENC_SECTORS; i++) {
        angle = i * ENC_SECTOR_ANGLE;
        cosAngle = (angle + ENC_TURN / 4) & ENC_ANGLE_MASK;
        n = i * ENC_RING_POINTS;
        sizeStep = shape->params[0].xyz[0];
        size = 0.0f;
        for (j = 0; j < ENC_SEGMENTS; j++) {
            u64 color;
            register u64 alpha __asm__("$6"); /* DEBT(REG): opacity stays in the register of index. */
            float x00, y00, x01, y01, x10, y10, x11, y11;
            float x;

            index = n + j;
            quad->normal[0] = index;
            quad->vertex[0] = index;
            quad->normal[1] = index + 1;
            quad->normal[2] = index + ENC_RING_POINTS;
            quad->normal[3] = index + ENC_RING_POINTS + 1;
            quad->vertex[1] = index + 1;
            quad->vertex[2] = index + ENC_RING_POINTS;
            quad->vertex[3] = index + ENC_RING_POINTS + 1;
            index = 0x80 - (j << 7) / ENC_SEGMENTS;
            __asm__ volatile("" : "=r"(alpha) : "0"(index)); /* DEBT(REG): alpha = index, without a register preference */
            alpha = (alpha & 0xFF) << 24;
            __asm__ volatile("" : : "r"(n)); /* DEBT(REG): one more use of n, which gives it $10 before j */
            color = 0x808080;
            __asm__ volatile("" : "+r"(color)); /* DEBT(ORDER): load the constant here, for every quad */
            color |= alpha;
            MIPS_FILL_4W(quad, color);
            x = eff_sin_t[cosAngle] * size;
            y = eff_sin_t[angle] * size;
            x00 = x * xScale;
            y00 = y * yScale;
            x = eff_sin_t[(cosAngle + ENC_SECTOR_ANGLE) & ENC_ANGLE_MASK] * size;
            y = eff_sin_t[(angle + ENC_SECTOR_ANGLE) & ENC_ANGLE_MASK] * size;
            x10 = x * xScale;
            y10 = y * yScale;
            sizeStep += shape->params[0].xyz[1];
            size += sizeStep;
            x = eff_sin_t[cosAngle] * size;
            y = eff_sin_t[angle] * size;
            x01 = x * xScale;
            y01 = y * yScale;
            x = eff_sin_t[(cosAngle + ENC_SECTOR_ANGLE) & ENC_ANGLE_MASK] * size;
            y = eff_sin_t[(angle + ENC_SECTOR_ANGLE) & ENC_ANGLE_MASK] * size;
            x11 = x * xScale;
            y11 = y * yScale;
            quad->uv[0].u = (s32)((x00 + xCentre) * 4096.0f);
            quad->uv[0].v = (s32)((y00 + yCentre) * 4096.0f);
            quad->uv[2].u = (s32)((x10 + xCentre) * 4096.0f);
            quad->uv[2].v = (s32)((y10 + yCentre) * 4096.0f);
            quad->uv[1].u = (s32)((x01 + xCentre) * 4096.0f);
            quad->uv[1].v = (s32)((y01 + yCentre) * 4096.0f);
            quad->uv[3].u = (s32)((x11 + xCentre) * 4096.0f);
            quad->uv[3].v = (s32)((y11 + yCentre) * 4096.0f);
            quad++;
        }
    }
    ((OmdPrimH *)quad)->ptype = OMD_PRIM_END;
    return ENC_NORMALS(model) + model->nc;
}



int opus_encount4_size_get(Oef2Hdr *resource, int index, int count)
{
    int total = 0;
    int i;

    for (i = 0; i < count; i++) {
        total += ((OmdH *)op_oef2_a_get(resource, OEF2_TABLE_MODELS, index++))->vc;
    }
    /* The original allocation counts only vertices, even though the
     * initializer also advances the buffer for normals. */
    return total * sizeof(Vec4) + (sizeof(EncModels) + count * sizeof(EncModel));
}

float op_random_min_ratio(float, float);

void opus_encount4_init(EncModels *models, Oef2Hdr *resource, OpusPool *pool, ScriptSub *sub, EncModelInitCommand *command)
{
    EncModel *model = models->entries;
    Vec4 *output;
    int i, j;
    int index;
    int coordinate; /* coordinate of a vertex or a normal */
    float x, y, z;

    models->mode = command->mode;
    models->first = command->firstModel;
    models->count = command->count;
    models->upper.x = models->upper.y = models->upper.z = -65536.0f;
    models->lower.x = models->lower.y = models->lower.z = 65536.0f;
    models->pool = pool;
    models->sub = sub;
    models->maxRadius = 0.0f;

    output = (Vec4 *)(model + models->count);
    index = models->first;
    for (i = 0; i < models->count; i++) {
        OmdH *omd;
        T6_LtPt *vertex, *normal;
        Vec4 *dst;
        float cx, cy, cz;

        model->active = 1;
        model->flags = 0;
        model->age = 0;
        omd = op_oef2_a_get(resource, OEF2_TABLE_MODELS, index);
        model->model = omd;
        x = y = z = 0.0f;
        vertex = (T6_LtPt *)((u8 *)omd + omd->va);
        for (j = 0; j < omd->vc; j++, vertex++) {
            coordinate = vertex->x;
            x += (float)coordinate;
            coordinate = vertex->y;
            y += (float)coordinate;
            coordinate = vertex->z;
            z += (float)coordinate;
        }
        cx = x / omd->vc;
        cy = y / omd->vc;
        cz = z / omd->vc;
        model->position[0] = cx;
        model->position[1] = model->initialY = cy;
        model->position[2] = cz;

        /* The original compares all three components against the X bound. */
        if (models->upper.x < cx) {
            models->upper.x = cx;
        }
        if (models->upper.x < cy) {
            models->upper.y = cy;
        }
        if (models->upper.x < cz) {
            models->upper.z = cz;
        }
        if (models->lower.x > cx) {
            models->lower.x = cx;
        }
        if (models->lower.x > cy) {
            models->lower.y = cy;
        }
        if (models->lower.x > cz) {
            models->lower.z = cz;
        }

        model->angle = op_deg_get(&model->radius, 0.0f, 0.0f, cx, cz);
        if (models->maxRadius < model->radius) {
            models->maxRadius = model->radius;
        }

        model->vertices = output;
        vertex = (T6_LtPt *)((u8 *)omd + omd->va);
        for (j = 0; j < omd->vc; j++, vertex++, output++) {
            coordinate = vertex->x;
            x = (float)coordinate;
            coordinate = vertex->y;
            y = (float)coordinate;
            coordinate = vertex->z;
            z = (float)coordinate;
            output->x = x - cx;
            output->y = y - cy;
            output->z = z - cz;
            output->w = 1.0f;
        }

        dst = output;
        model->normals = dst;
        normal = (T6_LtPt *)((u8 *)omd + omd->na);
        for (j = 0; j < omd->nc; j++, normal++, dst++) {
            coordinate = normal->x;
            x = (float)coordinate;
            coordinate = normal->y;
            y = (float)coordinate;
            coordinate = normal->z;
            z = (float)coordinate;
            dst->x = x * (1.0f / 4096.0f);
            dst->y = y * (1.0f / 4096.0f);
            dst->z = z * (1.0f / 4096.0f);
            dst->w = 1.0f;
        }
        output = dst;

        MMI_ZERO_3Q(&model->displacement, &model->velocity, &model->acceleration);
        model->spin[0] = op_random_min_ratio(16.0f, 0.5f);
        model->spin[1] = op_random_min_ratio(16.0f, 0.5f);
        model->spin[2] = op_random_min_ratio(16.0f, 0.5f);
        model++;
        index++;
    }
}


/* Models start to fly when the edge that params[1].x of the target moves reaches them. Result 0: all have gone. */
int opus_encount4_calc(EncModels *models, ScriptThread *th, OpusPool *pool, ScriptSub *sub, ScriptSub *slot, s16 *pc)
{
    MatrixRows unusedMatrix; /* DEBT(PADDING): preserve the 192-byte frame. */
    EncModel *model;
    int i;
    int anyActive;
    int count;
    float distance; /* width of the group, then the distance of a model from the axis */

    (void)unusedMatrix;
    if ((sub->flags.events & ENC_MODELS_START) != 0 && th->updatesPaused == 0) {
        float left = models->lower.x * 1.2f;
        float right = models->upper.x * 1.2f;
        u32 mode = models->mode;

        distance = right - left;
        if (mode < 2) {
            right = left + distance * slot->params[1].xyz[0] * (1.0f / 256.0f);
        }
        if (mode - 2 < 2) {
            left = right - distance * slot->params[1].xyz[0] * (1.0f / 256.0f);
        }
        model = models->entries;
        for (i = 0; i < models->count; i++, model++) {
            if (model->active != 0) {
                if ((model->flags & ENC_MODEL_MOVING) == 0) {
                    float x = model->position[0];
                    if (x >= left && x <= right) {
                        switch (models->mode) {
                        case 0:
                        case 2:
                            model->flags |= ENC_MODEL_MOVING;
                            model->acceleration.x = -48.0f;
                            model->acceleration.x += op_random(16.0f);
                            model->velocity.y = -512.0f;
                            model->velocity.y += op_random(128.0f);
                            model->velocity.z = op_random(64.0f);
                            break;
                        case 1:
                        case 3:
                            model->flags |= ENC_MODEL_MOVING;
                            model->acceleration.x = 48.0f;
                            model->acceleration.x += op_random(16.0f);
                            model->velocity.y = -512.0f;
                            model->velocity.y += op_random(128.0f);
                            model->velocity.z = op_random(64.0f);
                            break;
                        }
                    }
                }
                if ((model->flags & ENC_MODEL_MOVING) != 0) {
                    model->velocity.x += model->acceleration.x;
                    model->velocity.y += model->acceleration.y;
                    model->velocity.z += model->acceleration.z;
                    model->displacement.x += model->velocity.x;
                    model->displacement.y += model->velocity.y;
                    model->displacement.z += model->velocity.z;
                    model->age += 1;
                }
            }
        }
    }
    model = models->entries;
    for (i = 0; i < models->count; i++, model++) {
        int angle = (int)model->angle & 0x3FFF;
        float radius = model->radius;

        distance = eff_sin_t[angle] * radius;
        model->position[0] = distance * slot->params[0].w * (1.0f / 4096.0f);
        distance = eff_sin_t[(angle + ENC_TURN / 4) & ENC_ANGLE_MASK] * radius;
        model->position[2] = distance * slot->params[0].w * (1.0f / 4096.0f);
        model->position[1] = model->initialY + model->displacement.y;
        model->position[0] += model->displacement.x;
        model->position[2] += model->displacement.z;
        if (model->position[0] > 20000.0f || model->position[0] < -20000.0f) {
            model->active = 0;
        }
    }
    model = models->entries;
    count = models->count;
    anyActive = 0;
    for (i = 0; i < count; i++, model++) {
        anyActive |= model->active;
    }
    return anyActive;
}

void opus_view_screen_matrix(void *);
void op_unit_m_scale2(void *, void *);

void opus_encount4_draw(void *models, void *command)
{
    EncModelDrawCommand *drawCommand = command;
    float scale[4];
    Matrix4 camera;
    ModelLightTable lightColors;
    ModelLightTable lightPositions;
    Matrix4 local;
    Matrix4 projected;
    OpMdDrawBlock block;
    float rotation[4];
    float position[4];
    EncModels *group = models;
    EncModel *model = group->entries;
    OpusPool *pool = group->pool;
    ScriptSub *source = group->sub;
    ScriptSub *slot;
    int i;
    float modelScale = 1.0f / 512.0f;
    OpMdDrawReq *request;
    Vec4 *projectedMatrix;
    Vec4 *localMatrix;
    void *workBuffer;
    u16 *alphaBlend;
    s16 *lightArgs;

    slot = opus_no_get(pool, source, drawCommand->slot);
    opus_view_screen_matrix(camera.rows);

    workBuffer = pool->slots.workBuffer;
    alphaBlend = &slot->data.draw.mode.alphaBlend;
    block.request.flags = ENC_MODEL_FLAGS;
    request = &block.request;
    request->workBuffer = workBuffer;
    request->alphaBlend = *alphaBlend;
    request->textureOffsets.packed = 0;
    request->uv.packed = 0;
    request->color.packed = 0x80808080;
    request->specular = slot->data.draw.color.word;
    localMatrix = local.rows;
    projectedMatrix = projected.rows;
    request->lightColors = lightColors.vectors;
    request->lightPositions = lightPositions.vectors;
    request->matrix = projectedMatrix;
    request->localMatrix = localMatrix;
    request->secondMatrix = 0;
    lightArgs = (s16 *)((u8 *)drawCommand + drawCommand->lightOffset) - 1;
    opps_md_point4_init(request, 0, pool, source, lightArgs);

    {
        int n = group->count;
        for (i = 0; i < n; i++, model++) {
            if (model->active != 0) {
                op_xyz_scale(position, model->position, 1.0f / 512.0f);
                op_xyz_scale(rotation, model->spin,
                              (slot->params[0].w - 4096.0f) * (1.0f / 64.0f) + (float)model->age * 4.0f);
                scale[0] = modelScale;
                scale[1] = modelScale * 0.5f;
                scale[2] = modelScale;
                op_unit_m_scale2(localMatrix, scale);
                op_rt_m(localMatrix, localMatrix, rotation, position);
                op_mul_m(projectedMatrix, camera.rows, group->local);
                op_mul_m(projectedMatrix, projectedMatrix, localMatrix);
                request->geometry.points = model->vertices;
                request->geometry.normals = model->normals;
                op1_md_draw(model->model, request);
                n = group->count;
            }
        }
    }
}


void opus_encount4_ref_draw(void *models, void *command)
{
    EncModelDrawCommand *drawCommand = command;
    float scale[4];
    Matrix4 camera;
    ModelLightTable lightColors;
    ModelLightTable lightPositions;
    Matrix4 local;
    Matrix4 projected;
    OpMdDrawBlock block;
    float rotation[4];
    float position[4];
    EncModels *group = models;
    EncModel *model = group->entries;
    OpusPool *pool = group->pool;
    ScriptSub *source = group->sub;
    ScriptSub *slot;
    const Oef2Texture *texture;
    int i = 0;
    float modelScale = 1.0f / 512.0f;
    OpMdDrawReq *request;
    Vec4 *projectedMatrix;
    Vec4 *localMatrix;
    u16 *alphaBlend;
    s16 *lightArgs;

    slot = opus_no_get(pool, source, drawCommand->slot);
    opus_view_screen_matrix(camera.rows);

    {
        alphaBlend = &slot->data.draw.mode.alphaBlend;
        block.request.flags = ENC_MODEL_FLAGS;
        request = &block.request;
        request->workBuffer = pool->slots.workBuffer;
        request->alphaBlend = *alphaBlend;
        /* DEBT(CAST): word stores keep the UV loads after the scale constant. */
        *(u32 *)&request->textureOffsets = 0;
        ((s32 *)&request->uv)[0] = (s32)(slot->params[0].xyz[0] * 65536.0f);
        ((s32 *)&request->uv)[1] = (s32)(slot->params[0].xyz[1] * 65536.0f);
        *(u32 *)&request->color = slot->data.draw.color.word;
        request->specular = 0;
        localMatrix = local.rows;
        projectedMatrix = projected.rows;
        request->lightColors = lightColors.vectors;
        request->lightPositions = lightPositions.vectors;
        request->matrix = projectedMatrix;
        request->localMatrix = localMatrix;
        request->secondMatrix = 0;
    }
    lightArgs = (s16 *)((u8 *)drawCommand + drawCommand->lightOffset) - 1;
    opps_md_point4_init(request, 0, pool, source, lightArgs);

    {
        int n;

        n = source->resourceIndex;
        n *= sizeof(pool->resources[0]);
        /* DEBT(CAST): the byte offset and count share v1. */
        texture = op_oef2_a_get(((OpusPool *)((u8 *)pool + n))->resources[0].effect, OEF2_TABLE_TEXTURES, 1);
        n = group->count;
        if (n != 0) {
            do {
                if (model->active != 0) {
                    op_xyz_scale(position, model->position, 1.0f / 512.0f);
                    op_xyz_scale(rotation, model->spin,
                                  (slot->params[0].w - 4096.0f) * (1.0f / 64.0f) + (float)model->age * 4.0f);
                    scale[0] = modelScale;
                    scale[1] = modelScale * 0.5f;
                    scale[2] = modelScale;
                    op_unit_m_scale2(localMatrix, scale);
                    op_rt_m(localMatrix, localMatrix, rotation, position);
                    op_mul_m(projectedMatrix, camera.rows, group->local);
                    op_mul_m(projectedMatrix, projectedMatrix, localMatrix);
                    {
                        float f = slot->params[1].w * 16.0f;
                        request->geometry.points = model->vertices;
                        request->geometry.normals = model->normals;
                        op_md_ref_nolight(model->model, request, texture, f);
                    }
                    n = group->count;
                }
                i++;
                model++;
            } while (i < (u16)n);
        }
    }
}

float op_random_p(float a);

void opus_encount5_make(EncRayWork *work, float *center)
{
    EncRay *rays = work->rays;
    EncRay *ray = rays;
    float centerX = center[0] + 2048.0f;
    float centerY = center[1] + 2048.0f;
    int i;

    work->w00 = 0;
    for (i = 0; i < ENC_WIDTH; i++, ray++) {
        ray->edge[0] = (centerX - 256.0f) + (float)i;
        ray->edge[1] = centerY - 208.0f;
        ray->edge[2] = 0.0f;
        ray->edgeUV[0] = (float)i * (1.0f / 512.0f);
        ray->edgeUV[1] = 0.0f;
    }
    for (i = 0; i < ENC_HEIGHT; i++, ray++) {
        ray->edge[0] = centerX + 256.0f;
        ray->edge[1] = (centerY - 208.0f) + (float)i;
        ray->edge[2] = 0.0f;
        ray->edgeUV[0] = 1.0f;
        ray->edgeUV[1] = (float)i * (1.0f / 512.0f);
    }
    for (i = ENC_WIDTH - 1; i >= 0; i--, ray++) {
        ray->edge[0] = (centerX - 256.0f) + (float)i;
        ray->edge[1] = centerY + 208.0f;
        ray->edge[2] = 0.0f;
        ray->edgeUV[0] = (float)i * (1.0f / 512.0f);
        ray->edgeUV[1] = 0.8125f;
    }
    for (i = ENC_HEIGHT - 1; i >= 0; i--) {
        ray->edge[0] = centerX - 256.0f;
        ray->edge[2] = 0.0f;
        ray->edge[1] = (centerY - 208.0f) + (float)i;
        ray++;
        ray->edgeUV[1] = (float)i * (1.0f / 512.0f);
        ray->edgeUV[0] = 0.0f;
    }
    ray = rays;
    for (i = 0; i < ENC_RAYS; i++, ray++) {
        ray->center[0] = centerX;
        ray->center[1] = centerY;
        ray->center[2] = 0.0f;
        ray->centerUV[0] = (centerX - ENC_ORIGIN_X) * (1.0f / ENC_TEXELS);
        ray->centerUV[1] = (centerY - ENC_ORIGIN_Y) * (1.0f / ENC_TEXELS);
        ray->colors[0] = 0x80808080;
        ray->colors[1] = 0x80808080;
        ray->f40 = 0.0f;
        ray->f44 = 0.0f;
        ray->centerPhase = 0.0f;
        ray->centerStep = 0.0f;
        ray->edgePhase = 0.0f;
        ray->edgeStep = op_random_p(0.001f) + 0.002f;
    }
}

void FlushCache(int);

/* Each ray draws a two-vertex line textured from the copied frame. */
void opus_encount5_draw(ScriptThread *th, ScriptSub *source, EncRayWork *work, float *pos, EncRayPacket *pkt)
{
    EncRay *ray = work->rays;
    EncRayPair *out = pkt->rays;
    s8 *color = (s8 *)source->data.draw.color.channel;
    float offsetX = pos[0];
    float offsetY = pos[1];
    s32 centerAlpha;
    s32 edgeAlpha;
    s32 i; /* ray, then the number of quadwords and of rays in the packet */
    s32 v; /* age of the ray, then the Y coordinate of its edge */

    pkt->setupTag = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 5);
    pkt->setupRegs = GIF_REGS_AD(5);
    pkt->texa = source->data.draw.color.channel[3];
    pkt->texaReg = GS_REG_TEXA;
    pkt->clamp = SCE_GS_SET_CLAMP(1, 1, 0, 0, 0, 0);
    pkt->clampReg = GS_REG_CLAMP_1;
    pkt->test = SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 3);
    pkt->testReg = GS_REG_TEST_1;
    pkt->alphaLow = source->data.draw.mode.alpha.low;
    pkt->alphaHigh = source->data.draw.mode.alpha.high;
    pkt->alphaReg = GS_REG_ALPHA_1;
    pkt->tex0 = SCE_GS_SET_TEX0(OP_FRAME_COPY_BASE, 8, SCE_GS_PSMCT16S, 9, 9, 0, 0, 0, 0, 0, 0, 0);
    pkt->tex0Reg = GS_REG_TEX0_1;

    centerAlpha = (s32)source->params[1].xyz[2];
    edgeAlpha = (s32)source->params[1].w;

    for (i = 0; i < ENC_RAYS; i++, ray++, out++) {
        if (th->updatesPaused == 0) {
            ray->centerPhase += ray->centerStep;
            if (ray->centerPhase >= 1.0f) {
                ray->centerPhase = 1.0f;
            }
            ray->edgePhase += ray->edgeStep;
        }
        if (ray->edgePhase >= 0.3f) {
            v = (s32)((ray->edgePhase - 0.3f) / ray->edgeStep);
            if (v >= ENC_RAY_FADE_TICKS) {
                ray->edgePhase = 0.0f;
                ray->alpha = 0;
            } else {
                ray->alpha = 0x80 - v * 8;
            }
        } else {
            v = (s32)(ray->edgePhase / ray->edgeStep);
            if (v >= ENC_RAY_FADE_TICKS) {
                ray->alpha = 0x80;
            } else {
                ray->alpha = v * 8;
            }
        }

        out->center.stq[0] = (ray->edgeUV[0] - ray->centerUV[0]) * ray->centerPhase + ray->centerUV[0];
        out->center.stq[1] = (ray->edgeUV[1] - ray->centerUV[1]) * ray->centerPhase + ray->centerUV[1];
        out->center.stq[2] = 1.0f;
        out->center.x = (s32)(ray->center[0] + offsetX) << 4;
        out->center.y = (s32)(ray->center[1] + offsetY) << 4;
        out->center.z = ENC_RAY_Z;
        out->center.adc = 0;
        out->center.rgba[0] = (s8)source->data.draw.color.channel[0];
        out->center.rgba[1] = color[1];
        out->center.rgba[2] = color[2];
        out->center.rgba[3] = (centerAlpha * (s32)ray->alpha) / 128;

        out->edge.stq[0] = ray->edgeUV[0] - (ray->edgeUV[0] - ray->centerUV[0]) * ray->edgePhase;
        out->edge.stq[1] = ray->edgeUV[1] - (ray->edgeUV[1] - ray->centerUV[1]) * ray->edgePhase;
        out->edge.stq[2] = 1.0f;
        out->edge.x = (s32)ray->edge[0] << 4;
        v = (s32)ray->edge[1];
        v <<= 4;
        out->edge.y = v;
        out->edge.z = ENC_RAY_Z;
        out->edge.adc = 0;
        out->edge.rgba[0] = (s8)source->data.draw.color.channel[0];
        out->edge.rgba[1] = color[1];
        out->edge.rgba[2] = color[2];
        out->edge.rgba[3] = (edgeAlpha * (s32)ray->alpha) / 128;
    }

    i = (u8 *)out - (u8 *)pkt;
    i >>= 4;
    i += (s32)DMA_TAG_END(0) - 1; /* QWC excludes the DMA tag itself. */
    pkt->dmaTag = i;
    i &= 0xFFFF;
    i -= offsetof(EncRayPacket, rays) / sizeof(Qword) - 1;
    i /= (s32)(sizeof(EncRayPair) / sizeof(Qword));
    pkt->drawTag = (u64)(i | GIF_TAG_EOP) | SCE_GIF_SET_TAG(0, 0, 1, ENC_RAY_PRIM, 0, 6);
    pkt->drawRegs = GIF_REGS3(GIF_REG_ST, GIF_REG_RGBAQ, GIF_REG_XYZF2) |
                    (GIF_REGS3(GIF_REG_ST, GIF_REG_RGBAQ, GIF_REG_XYZF2) << 12);
    sceGsSyncPath(0, 0);
    FlushCache(0);
    sceDmaSend(g_OpDmaGif, pkt);
    sceGsSyncPath(0, 0);
}

typedef struct {
    u16 opcode;
    s16 operation;
    s16 id;
    s16 group;
} OpuDiscCommand;

enum {
    OPU_READ_CHARACTER = 0, OPU_WAIT_CHARACTER = 1,
    OPU_READ_MOTION_GROUP = 2, OPU_WAIT_MOTION_GROUP = 3,
    OPU_ALLOCATE_CHARACTER = 4, OPU_DISPOSE_CHARACTER = 5
};

/* Character-only commands omit the motion group halfword. Disposal frees both. */
u16 *opu_dvd(ScriptThread *th, u16 *pc)
{
    const OpuDiscCommand *cmd = (const OpuDiscCommand *)pc;
    int id;
    int i;

    switch (cmd->operation) {
    case OPU_READ_CHARACTER:
        Ch_DataRead(cmd->id);
        pc += 3;
        break;
    case OPU_WAIT_CHARACTER:
        if (Ch_DataReadSync(cmd->id) == 1) {
            th->yieldTicks = 1;
            break;
        }
        pc += 3;
        break;
    case OPU_READ_MOTION_GROUP:
        ChN_ReadSystemMGRPstart(cmd->id, cmd->group);
        pc += 4;
        break;
    case OPU_WAIT_MOTION_GROUP:
        if (ChN_ReadSystemMGRPsync(cmd->id, cmd->group) == 1) {
            th->yieldTicks = 1;
            break;
        }
        ChN_ReadSystemMGRP(cmd->id, cmd->group);
        pc += 4;
        break;
    case OPU_ALLOCATE_CHARACTER:
        id = cmd->id;
        pc += 3;
        Ch_Allocate(id);
        opus_get_chr_status_index_by_chrno(id);
        break;
    case OPU_DISPOSE_CHARACTER:
        id = cmd->id;
        i = opus_get_chr_status_index_by_chrno(id);
#ifdef FFX_OP_EARLY
        if (owu_chr_status[i].chr != 0) {
#else
        if (i >= 0) {
            if (owu_chr_status[i].chr == 0) {
                pc += 4;
                break;
            }
#endif
            Ch_Dispose(owu_chr_status[i].chr);
            ChN_DataDispose(id, 1);
            ChN_DisposeSystemMGRP(id, cmd->group);
        }
        pc += 4;
        break;
    }
    return pc;
}

extern char g_OpuFileTcWriteFmt[];
extern char g_OpuFileTexCountChangeFmt[];
extern char g_OpuFileTexCountFmt[];
extern char g_OpuFileTexWriteFmt[];
extern char g_OpuFileTexPathFmt[];
extern char g_OpuFileClutCountChangeFmt[];
extern char g_OpuFileClutCountFmt[];
extern char g_OpuFileClutWriteFmt[];
extern char g_OpuFileClutPathFmt[];

typedef struct {
    u16 opcode;
    s16 operation;
    s16 characterNumber;
    s16 imageCount;
    s16 clutCount;
} OpuFileCommand;

enum { OPU_OPEN_TEXTURE_DUMP = 0x602 }; /* write-only, create, truncate */

/* Writes the textures and palettes of a character to files on the development host */
u16 *opu_file(ScriptThread *th, u16 *pc)
{
    const OpuFileCommand *cmd = (const OpuFileCommand *)pc;
    char path[0x200];
    int width;
    int height;
    int clutColors;
    int characterNumber;
    Chr *chr;
    int expectedImages;
    int expectedCluts;
    int count;
    int clutCount;
    int i;
    void *pixels;
    int fd;

    if (cmd->operation == 0) {
        characterNumber = cmd->characterNumber;
        i = opus_get_chr_status_index_by_chrno(characterNumber);
        if (i >= 0) {
            chr = owu_chr_status[i].chr;
            if (chr != 0) {
                expectedImages = cmd->imageCount;
                expectedCluts = cmd->clutCount;
                OpDebugPrintf(g_OpuFileTcWriteFmt, characterNumber);
                count = Ch_TextureGetNbImage(chr);
                if (count != expectedImages) {
                    OpDebugPrintf(g_OpuFileTexCountChangeFmt, count);
                } else {
                    OpDebugPrintf(g_OpuFileTexCountFmt, count);
                }
                for (i = 0; i < count; i++) {
                    pixels = Ch_TextureGetImagePtr(chr, i, &width, &height);
                    OpDebugPrintf(g_OpuFileTexWriteFmt, i, width * height);
                    sprintf(path, g_OpuFileTexPathFmt, characterNumber, i);
                    fd = sceOpen(path, OPU_OPEN_TEXTURE_DUMP);
                    if (fd >= 0) {
                        sceWrite(fd, pixels, width * height);
                        sceClose(fd);
                    }
                }
                clutCount = Ch_TextureGetNbClut(chr);
                if (clutCount != expectedCluts) {
                    OpDebugPrintf(g_OpuFileClutCountChangeFmt, clutCount);
                } else {
                    OpDebugPrintf(g_OpuFileClutCountFmt, clutCount);
                }
                for (i = 0; i < clutCount; i++) {
                    pixels = Ch_TextureGetClutPtr(chr, i, &clutColors);
                    OpDebugPrintf(g_OpuFileClutWriteFmt, i, clutColors);
                    sprintf(path, g_OpuFileClutPathFmt, characterNumber, i);
                    fd = sceOpen(path, OPU_OPEN_TEXTURE_DUMP);
                    if (fd >= 0) {
                        sceWrite(fd, pixels, clutColors * 4);
                        sceClose(fd);
                    }
                }
            }
        }
        pc += sizeof(*cmd) / sizeof(*pc);
    }
    return pc;
}

enum {
    MIMIC_IMAGE_BASE = 0x3C00,
    MIMIC_CLUT_BASE = 0x2EE0,
    MIMIC_MODEL_CAPACITY = 32
};

typedef struct MimicPart {
    ScriptSub *sub;
    u16 modelIdx;
    u16 boneIdx;
    u8 pad8[8];
    float pos[4];               /* w stores the position multiplier while motion is paused */
    MatrixRows mat;
} MimicPart;
VU0_CHECK_OFFSET(MimicPart, pos, 0x10);

typedef struct OpuMimicWork {
    OpCharacterStatus *srcEntry;
    OpCharacterStatus *dstEntry;
    void *mdcBuf;                 /* EE address returned by MsGetEffectMemory */
    s16 maxParts;
    u16 numParts;
    u8 paused;
    u8 pad11[0xF];
    sptr positionBases[MIMIC_MODEL_CAPACITY];
    sptr normalBases[MIMIC_MODEL_CAPACITY];
    MimicPart parts[0];
} OpuMimicWork;

ScriptSub *opus_get_osu_by_draw(OpusPool *pool, ScriptSub *sub, u8 type, int any);

extern char g_OpuMdcMakeMallocErrMsg[];
extern char g_OpuMdcMakeMallocFallbackMsg[];

/* Models of one character on the bones of another. 0: start, with the numbers of both characters. 0x1000: params[1] of this unit
 * is a part: position, model (x) and bone (w). 0x2000: make the model copy. */
u16 *opu_mimic(ScriptThread *th, u16 *instruction)
{
    s16 *pc = (s16 *)instruction;
    ScriptSub *sub = th->sub;
    OpuMimicWork *mimic;
    s32 i;

    switch ((s16)th->flags & OPUS_MODE_MASK) {
    case 0: {
        i = pc[1];
        sub->work.mimic = op_malloc(th->pool.heap, i * sizeof(MimicPart) + sizeof(OpuMimicWork));
        mimic = sub->work.mimic;
        mimic->maxParts = i;
        mimic->numParts = 0;
        mimic->paused = 0;
        mimic->srcEntry = &owu_chr_status[opus_get_chr_status_index_by_chrno(pc[2])];
        mimic->dstEntry = &owu_chr_status[opus_get_chr_status_index_by_chrno(pc[3])];
        pc += 4;
        sub->drawSelector = OPU_MIMIC_DRAW;
        opus_draw_on(&th->pool.slots, th->slotIndex);
        break;
    }
    case 0x1000: {
        MimicPart *parts;
        s32 index;
        u_long128 quad;

        mimic = opus_no_get(&th->pool, sub, pc[1])->work.mimic;
        parts = mimic->parts;
        index = mimic->numParts;
        parts[index].modelIdx = (s32)sub->params[1].xyz[0];
        parts[index].boneIdx = (s32)sub->params[1].w;
        parts[index].sub = sub;
        OPU_COPY_PARAM_TO_PART(&parts[index], sub, quad);
        parts[index].pos[3] = 0.0f;
        mimic->numParts++;
        pc += 2;
        break;
    }
    case 0x2000: {
        void *buffer;
        s32 modelCount;
        Chr *chr;

        mimic = opus_get_osu_by_draw(0, 0, OPU_MIMIC_DRAW, 1)->work.mimic;
        chr = mimic->dstEntry->chr;
        Ch_TextureSetImageBase(chr, -1, MIMIC_IMAGE_BASE);
        Ch_TextureSetClutBase(chr, -1, MIMIC_CLUT_BASE);
        if (op_mdc_size_get_main(chr, MDC_WITH_NORMAL_INDEX, 1, 0) == 0) {
            return (u16 *)(pc + 3);
        }
        buffer = (void *)MsGetEffectMemory(0);
        if (buffer == 0) {
            if (g_OpDebugMode == 0) {
                OpDebugPrintf(g_OpuMdcMakeMallocErrMsg);
                func_002EA328(1);
            }
            OpDebugPrintf(g_OpuMdcMakeMallocFallbackMsg);
            buffer = (void *)OP_MIMIC_BUFFER;
        }
        mimic->mdcBuf = buffer;
        op_mdc_all_make_main(buffer, chr, MDC_WITH_NORMAL_INDEX, 0, 0, th->pool.slots.workBuffer);
        op_mdc_mem_transfer_cue_free(chr);
        modelCount = Ch_GetNbModel(chr);
        for (i = 0; i < modelCount; i++) {
            mimic->positionBases[i] = Ch_ModelGetVtexPtr(chr, i);
            mimic->normalBases[i] = Ch_ModelGetNromPtr(chr, i);
        }
        pc += 1;
        break;
    }
    }
    return (u16 *)pc;
}

void op_xyzw_scale(Vec4 *dst, const Vec4 *src, float scale);
void opus_chara_root_m_get(void *dst, Chr *chr);

/* a macro body with its own scope; the plain statement would let the store sink into the delay slot of the next call */
#define OPU_COPY_QUAD(dst, src) do { *(u_long128 *)(dst) = *(const u_long128 *)(src); } while (0)

/* Take motion, shade and textures from the source character. Each part
 * places one model from the destination at a source bone's translation. */
void opp_mimic(ScriptThread *thread, OpusPool *drawPool)
{
    s16 lights[16];
    float pad[4]; /* DEBT(PADDING): preserve the 16-byte gap before the root matrix. */
    Matrix4 root;
    OpusPool *pool;
    ScriptSub *sub;
    float (*modelMatrix)[4];
    float (*drawMatrix)[4];
    OpMdDrawReq *req;
    OpuMimicWork *work;
    Chr *source;
    Chr *destination;
    Vec4 *rootMatrix;
    MdcHdr *mdc;
    MdcModelEntry *entry;
    MimicPart *part;
    ScriptSub *partSub;
    int i; /* the slot, in between the number of models */
    int k;
    u32 color;
    MdcHdr *header;
    u_long128 translation; /* the row that op_unit_m clears */

    sub = thread->sub;
    pool = &thread->pool;
    modelMatrix = thread->modelMatrix;
    drawMatrix = thread->drawMatrix;
    req = &thread->scratch.draw;
    work = sub->work.mimic;
    source = work->srcEntry->chr;
    destination = work->dstEntry->chr;
    if (Ch_GetMotionSpeed(source) != 0) {
        work->paused = 0;
    } else {
        work->paused = 1;
    }
    part = work->parts;
    for (i = 0; i < work->numParts; i++, part++) {
        partSub = part->sub;
        if (work->paused != 0) {
            partSub->params[0].xyz[1] = part->pos[3];
        } else {
            part->pos[3] = partSub->params[0].xyz[1];
        }
        opus_get_bone_matrix(modelMatrix, work->srcEntry->chr, part->boneIdx);
        OPU_COPY_QUAD(thread->workMatrix.values[3], thread->modelMatrix[3]);
        op_unit_m(modelMatrix[0]);
        translation = *(const u_long128 *)thread->workMatrix.values[3];
        MMI_SQV(translation, 0xB0, thread); /* modelMatrix[3] */
        op_xyz_scale(thread->workMatrix.values[0], part->pos, part->pos[3]);
        MMI_SQ_ZERO(0x50, thread);
        op_unit_m_scale(thread, partSub->params[0].w * (1.0f / 256.0f));
        op_rt_m(drawMatrix, thread, thread->workMatrix.values[0], thread->workMatrix.values[1]);
        op_mul_m(part->mat, modelMatrix, drawMatrix);
    }
    if (Ch_GetHide(work->srcEntry->chr) != 0) {
        return;
    }
    if (Ch_DrawGetModelAlpha(source, -1) <= 0.0f) {
        return;
    }
    Ch_TextureSetImageBase(work->srcEntry->chr, -1, MIMIC_IMAGE_BASE);
    Ch_TextureSetClutBase(work->srcEntry->chr, -1, MIMIC_CLUT_BASE);
    Ch_TextureLoadImage(work->srcEntry->chr, -1);
    Ch_TextureLoadClut(work->srcEntry->chr, -1);
    Ch_DrawCalcShade(source, &thread->result.vectors[0].x, &thread->result.vectors[0].y, &thread->result.vectors[0].z);
    thread->result.vectors[0].w = Ch_DrawGetModelAlpha(source, -1);
    op_xyzw_scale(&thread->result.vectors[0], &thread->result.vectors[0], 128.0f);
    OPU_COLOR_PACK_RESULT(thread, sub);
    mdc = work->mdcBuf;
    rootMatrix = root.rows;
    for (k = 0; k < 16; k++) {
        lights[k] = 0;
    }
    header = work->mdcBuf; /* a second read of the field; a copy of mdc gets another register */
    entry = header->entries;
    i = Ch_GetNbModel(destination);
    for (k = 0; k < i; k++, entry++) {
        OmdH *model = mdcModel(entry);

        model->va = omdOffsetTo(model, Ch_ModelGetVtexPtr(destination, k));
        model->na = omdOffsetTo(model, Ch_ModelGetNromPtr(destination, k));
    }
    opus_chara_root_m_get(rootMatrix, source);
    part = work->parts;
    for (i = 0; i < work->numParts; i++, part++) {
        partSub = part->sub;
        opps_mdc_init_notc(req, thread, pool, partSub, -1);
        opps_mdc_point4_init(req, thread, pool, partSub, lights);
        req->flags = MODEL_REQ_FOG_VALUE | MODEL_REQ_CULL_BACK | MODEL_REQ_MODEL_ZBUF | MODEL_REQ_PATH3;
        color = sub->data.draw.color.word;
        req->baseLevel = 0x80;
        req->lightLevel = 0;
        req->specular = 0;
        req->matrix = drawMatrix;
        entry = &mdc->entries[part->modelIdx];
        req->color.packed = color;
        req->localMatrix = modelMatrix;
        op_mul_m(drawMatrix, rootMatrix, part->mat);
        op_mul_m(drawMatrix, thread->localMatrix, drawMatrix);
        op_mul_m(drawMatrix, thread->screenMatrix, drawMatrix);
        op_md_chara_path3(mdcModel(entry), req);
    }
}

#undef OPU_COPY_QUAD

/* Status of the character if it is one of the four that mimic is used for */
OpCharacterStatus *opus_mimic_check(Chr *chr)
{
    OpCharacterStatus *status = &owu_chr_status[opus_get_chr_status_index(chr, 0, 0)];

    if (status->key == 0x10FB) {
        return status;
    }
    if (status->key == 0x10FC) {
        return status;
    }
    if (status->key == 0x10FD) {
        return status;
    }
    if (status->key == 0x1100) {
        return status;
    }
    return 0;
}

/* The scripted part list determines allocation even when skipHidden is set. */
int opus_mdc_size_get_mimic(int mode, int skipHidden)
{
    ScriptSub *unit = opus_get_osu_by_draw(0, 0, OPU_MIMIC_DRAW, 1);
    OpuMimicWork *mimic;
    int i;
    int total;
    Chr *chr;
    MimicPart *part;

    if (unit == 0) {
        return 0;
    }
    mimic = unit->work.mimic;
    chr = mimic->dstEntry->chr;
    part = &mimic->parts[0];
    total = 0;
    for (i = 0; i < mimic->numParts; i++, part++) {
        u32 size = (Ch_ModelCalcSizeEffectPacket(chr, part->modelIdx) + 0xF) & 0xFFFFFF0;
        u32 extra = 0;

        if (mode == MDC_WITH_NORMAL_INDEX) {
            extra = size / sizeof(MdcTriangle) * 3;
            extra <<= 2;
            extra = (extra + 0xF) & 0xFFFFFF0;
        }
        total = total + size + extra;
    }
    return total;
}

void opus_mdc_make_mimic(MdcHdr *hdr, int mode, void *work)
{
    ScriptSub *unit = opus_get_osu_by_draw(0, 0, OPU_MIMIC_DRAW, 1);
    MdcModelEntry *entry;
    OpuMimicWork *mimic;
    MimicPart *part;
    Chr *chr;
    u8 *packet;
    int count;
    int i;

    if (unit == 0) {
        return;
    }
    entry = hdr->entries;
    mimic = unit->work.mimic;
    count = 0;
    part = &mimic->parts[0];
    {
        Chr *owner = mimic->srcEntry->chr;
        chr = mimic->dstEntry->chr;
        hdr->mode = mode;
        hdr->chr = owner;
    }
    packet = (u8 *)&entry[mimic->numParts];
    for (i = 0; i < mimic->numParts; i++, part++, entry++, count++) {
        u32 size;
        u8 *next;
        /* The mimic path reverses the hide test used by op_mdc_all_make_main. */
        if (Ch_ModelGetHide(chr, part->modelIdx) != 0) {
            entry->flags |= MDC_ENTRY_VISIBILITY;
        }
        entry->pkt = packet;
        entry->mat = part->mat;
        size = Ch_ModelCalcSizeEffectPacket(chr, part->modelIdx);
        Ch_ModelCreateEffectPacket(chr, part->modelIdx, (sptr)packet);
        next = packet + ((size + 0xF) & 0xFFFFFF0);
        if (mode == MDC_WITH_NORMAL_INDEX) {
            next = (void *)op_md_vn_index((OmdH *)packet, (MdcNormalIndex *)next, work);
        }
        packet = next;
    }
    hdr->count = count;
}

