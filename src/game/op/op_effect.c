/* tu_316 0x2967e8-0x29a8a8: medium; ~op (config/tu_map.tsv) */
/* Bookkeeping of running effect scripts (Opus): it creates the script pool, starts a script from an OEF2 effect
 * resource, signals it and frees it. Tables link each effect with its source and targets and each character with its
 * handle, effect resource and draw-off flags. Battle, field and character code uses it for battle, monster, weapon
 * and status effects and effects bound to a character. It also resets state when an overlay effect starts or ends. */
#if defined(FFX_TARGET_JP) && (defined(_R5900) || defined(__R5900__))
#define FFX_OPU_VOID_CODE_NAME_PRINT
#endif
#include "common.h"
#include "ffx/op_debug.h"
#include "ffx/effect_overlay.h"
#include "ffx/oef2_sound.h"
#include "ffx/opus_operand.h"
#include "ffx/mdc_model.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_light.h"
#include "ffx/particle_vector.h" /* needed by t6.h */
#include "ffx/particle_tables.h"
#include "ffx/op_sif_ext.h"
#include "ffx/particle_work_ext.h"
#include "ffx/sif_rpc.h"
#include "op_vu0.h"
#include "op_bind.h"

/* The bound scripts occupy entries 4..7, even with the debug override. */
enum {
    OP_BIND_ENTRY_FIRST = 4,
    OP_BIND_ENTRY_COUNT = 4,
    OP_AFTERIMAGE_ENTRY = 9,
    OP_BIND2_ENTRY = 0x18,
    OP_WALK_ENTRY = 0x20,
    OP_STATUS_ENTRY = 0x40,
    OP_BIND2_BASE = OP_KEY_BIND2 | (OP_BIND2_ENTRY << 8),
    OP_STATUS_BASE = OP_KEY_STATUS | (OP_STATUS_ENTRY << 8),
    OP_SIGNAL_OFF = 0x4000,
    OP_SIGNAL_FADE = 0x8000
};

enum {
    OP_MAP_CHECK_COUNT = 18,
    OP_OVERLAY_SLOT_LIMIT = 0x01F00000
};

/* Opcode names from g_OpusCommandHandlerTable in opus.c. The logger
 * tests nine bits here, while normal dispatch uses only the low byte. */
enum {
    TRACE_SLOOP = 0x1E, TRACE_DAMAGE = 0x22, TRACE_DEATH = 0x35,
    TRACE_MOTION_ETC = 0x41, TRACE_V_EN_MOVE = 0x48, TRACE_SYS = 0x4F,
    TRACE_V_EN = 0x5F, TRACE_R_EN = 0x72, TRACE_V_ETC = 0x8C,
    TRACE_GROUND = 0x8E, TRACE_EN_ON = 0x97, TRACE_JUMP_ETC = 0xA1,
    TRACE_PART_INIT = 0xDC
};

u8 *MsGetTargetRandomList(int id, int *count, int mode);
u8 *MsGetTargetList(int id, int *count);

extern s8 g_OpuEtInitBusy;
extern u16 g_OpuEtDummyEntryPc[];
extern char g_OpuEtHeapBuf[];
extern char g_OpEtMonsterInitExistFmt[];
extern char g_OpEtMonsterInitEffectFmt[];
extern char g_OpEtMonsterInitEffectExistFmt[];
extern char g_OpusCheckChrStatusEnNoChrMsg[];
extern char g_OpEtBind2OnFmt[];
extern u8 g_OpEtBindEffOff;

OpusPool *opu_init(int poolKind, u16 *entryPc, struct Oef2Hdr *effect, OpusPool *pool, int capacity, int unused, int effectKey);
void *op_heap_init(void *buf, int size);
int op_et_monster_add(struct Oef2Hdr *effect);
int opus_check_chr_status_en(OpCharacterRemap *remap);
void opus_change_chr_status_en(void);
void opus_change_osu_en_by_chr_status(OpusPool *pool);
void op_et_eff_init_all(void);
void opus_change_eff_status_en(void);
void opus_free_eff_status(int key);
void func_002EA328(int code);

extern char g_OpuCodeNameVpEnCenterMsg[];
extern char g_OpuCodeNameVpEnAllMsg[];
extern char g_OpuCodeNameVpEnBaseMsg[];
extern char g_OpuCodeNameVpEnAllExMsg[];
extern char g_OpuCodeNameEnMoveOnMsg[];
extern char g_OpuCodeNameEnMoveOffMsg[];
extern char g_OpuCodeNameEnMoveBaseMsg[];
extern char g_OpuCodeNameMoveNormalTargetMsg[];
extern char g_OpuCodeNameMoveNormalBaseMsg[];
extern char g_OpuCodeNameREnNormalMsg[];
extern char g_OpuCodeNameREnAllGwMsg[];
extern char g_OpuCodeNameREnBaseGwMsg[];
extern char g_OpuCodeNameVpYGroundMsg[];
extern char g_OpuCodeNameVpYFlyMsg[];
extern char g_OpuCodeNameVpMapCenterMsg[];
extern char g_OpuCodeNamePyBleGroundMsg[];
extern char g_OpuCodeNamePyBgeGroundMsg[];
extern char g_OpuCodeNameEffectMsg[];
extern char g_OpuCodeNameEnNoMoveJMsg[];
extern char g_OpuCodeNameEnNoJumpJMsg[];
extern char g_OpuCodeNameSloopDamagecMsg[];
extern char g_OpuCodeNameDamageMsg[];
extern char g_OpuCodeNameDeathMsg[];
extern char g_OpuCodeNamePrimOvlAreaMsg[];
extern char g_OpuCodeNamePrimOvlAreaOffMsg[];
extern char g_OpuCodeNamePartCharaScaleMsg[];
extern char g_OpuCodeNameMotionIdleMsg[];
extern char g_OpuCodeNameMotionIdleDeathMsg[];

/* The original calls OpDebugPrintf here as a function that returns int: as a void function the calls become jumps. The rest of
 * the file sees the void prototype. */
#ifdef FFX_TARGET_JP
#define OPU_PRINT_CODE_NAME OpDebugPrintf
#else
#define OPU_PRINT_CODE_NAME EE_PROTO(int (*)(char *, ...), OpDebugPrintf)
#endif

#ifdef FFX_OPU_VOID_CODE_NAME_PRINT
void opu_code_name_print(void *thread, u16 *pc)
#else
int opu_code_name_print(void *thread, u16 *pc)
#endif
{
    int opcode;
    int option;
    int mode;
    OpDebugControls *hw = &g_OpDebugControls;

    if (g_OpDebugMode != 0 && hw->printCommands != 0) {
        u16 code = *pc;
        option = code & 0xE00;
        opcode = code & 0x1FF;
        mode = (s16)(code & OPUS_MODE_MASK);
        switch (opcode) {
        case TRACE_V_EN:
            switch (mode) {
            case 0x1000:
                OPU_PRINT_CODE_NAME(g_OpuCodeNameVpEnCenterMsg);
                NO_RESULT;
            case 0x2000:
                OPU_PRINT_CODE_NAME(g_OpuCodeNameVpEnAllMsg);
                NO_RESULT;
            case 0x3000:
                OPU_PRINT_CODE_NAME(g_OpuCodeNameVpEnBaseMsg);
                NO_RESULT;
            case 0x5000:
                OPU_PRINT_CODE_NAME(g_OpuCodeNameVpEnAllExMsg);
                NO_RESULT;
            }
        case TRACE_V_EN_MOVE:
            switch (mode) {
            case 0x3000:
                OPU_PRINT_CODE_NAME(g_OpuCodeNameEnMoveOnMsg);
                NO_RESULT;
            case 0x4000:
                OPU_PRINT_CODE_NAME(g_OpuCodeNameEnMoveOffMsg);
                NO_RESULT;
            case 0x5000:
                OPU_PRINT_CODE_NAME(g_OpuCodeNameEnMoveBaseMsg);
                NO_RESULT;
            case 0x6000:
                OPU_PRINT_CODE_NAME(g_OpuCodeNameMoveNormalTargetMsg);
                NO_RESULT;
            case 0x7000:
                OPU_PRINT_CODE_NAME(g_OpuCodeNameMoveNormalBaseMsg);
                NO_RESULT;
            }
        case TRACE_R_EN:
            switch (mode) {
            case 0x3000:
                OPU_PRINT_CODE_NAME(g_OpuCodeNameREnNormalMsg);
                NO_RESULT;
            case 0x4000:
                OPU_PRINT_CODE_NAME(g_OpuCodeNameREnAllGwMsg);
                NO_RESULT;
            case 0x6000:
                OPU_PRINT_CODE_NAME(g_OpuCodeNameREnBaseGwMsg);
                NO_RESULT;
            }
        case TRACE_V_ETC:
            switch (mode) {
            case 0x0000:
                OPU_PRINT_CODE_NAME(g_OpuCodeNameVpYGroundMsg);
                NO_RESULT;
            case 0x4000:
                OPU_PRINT_CODE_NAME(g_OpuCodeNameVpYFlyMsg);
                NO_RESULT;
            case 0x6000:
                OPU_PRINT_CODE_NAME(g_OpuCodeNameVpMapCenterMsg);
                NO_RESULT;
            }
        case TRACE_GROUND:
            switch (mode) {
            case 0x0000:
                OPU_PRINT_CODE_NAME(g_OpuCodeNamePyBleGroundMsg);
                NO_RESULT;
            case 0x1000:
                OPU_PRINT_CODE_NAME(g_OpuCodeNamePyBgeGroundMsg);
                NO_RESULT;
            }
        case TRACE_JUMP_ETC:
            switch (mode) {
            case 0x1000:
            case 0x2000:
                OPU_PRINT_CODE_NAME(g_OpuCodeNameEffectMsg);
                NO_RESULT;
            case 0x3000:
                OPU_PRINT_CODE_NAME(g_OpuCodeNameEnNoMoveJMsg);
                NO_RESULT;
            case 0x4000:
                OPU_PRINT_CODE_NAME(g_OpuCodeNameEnNoJumpJMsg);
                NO_RESULT;
            }
        case TRACE_SLOOP:
            if (option == 0x200) {
                OPU_PRINT_CODE_NAME(g_OpuCodeNameSloopDamagecMsg);
                NO_RESULT;
            }
        case TRACE_DAMAGE:
        case TRACE_EN_ON:
            OPU_PRINT_CODE_NAME(g_OpuCodeNameDamageMsg);
            NO_RESULT;
        case TRACE_DEATH:
            OPU_PRINT_CODE_NAME(g_OpuCodeNameDeathMsg);
            NO_RESULT;
        case TRACE_SYS:
            switch (mode) {
            case 0x0000:
                OPU_PRINT_CODE_NAME(g_OpuCodeNamePrimOvlAreaMsg);
                NO_RESULT;
            case 0x1000:
                OPU_PRINT_CODE_NAME(g_OpuCodeNamePrimOvlAreaOffMsg);
                NO_RESULT;
            }
        case TRACE_PART_INIT:
            switch (mode) {
            case 0x1000:
                OPU_PRINT_CODE_NAME(g_OpuCodeNamePartCharaScaleMsg);
                NO_RESULT;
            }
        case TRACE_MOTION_ETC:
            switch (mode) {
            case 0x1000:
                OPU_PRINT_CODE_NAME(g_OpuCodeNameMotionIdleMsg);
                NO_RESULT;
            case 0x2000:
                OPU_PRINT_CODE_NAME(g_OpuCodeNameMotionIdleDeathMsg);
                NO_RESULT;
            }
        }
    }
    NO_RESULT;
}

#include "vu0.h"
extern int g_OpuLastEffectKey;
extern int g_OpuKind1EffectKey;
extern char g_OpuInitFmt[];
extern ScriptSub *g_OpuCurrentScriptSub;
void opus_osu_init_group(u16 kind, u16 count);

/* After the 256-byte header come three execution lists and one draw list,
 * all filled with -1. Only slot zero is active at startup. */
OpusPool *opu_init(int poolKind, u16 *entryPc, struct Oef2Hdr *effect, OpusPool *pool, int capacity, int unused, int effectKey)
{
    u16 kind = poolKind;
#ifdef FFX_TARGET_JP
    /* DEBT(REG): retain the effect key in s4 until the status lookup. */
    register int effectId EE_ONLY(__asm__("$20")) = effectKey;
#else
    int effectId = effectKey;
#endif
    u16 slotCount = capacity;
    OpusPoolHeader *header = (OpusPoolHeader *)pool;
    u_long128 *quad;
#ifdef FFX_TARGET_JP
    register u8 *list0 EE_ONLY(__asm__("$10")); /* DEBT(REG): first list cursor */
#else
    u8 *list0;
#endif
    register u8 *list1 __asm__("$8"); /* DEBT(REG): cursor of the second list */
    register u8 *list2 __asm__("$7"); /* DEBT(REG): cursor of the third list */
    u8 *drawList;
    register uptr listBytes __asm__("$9"); /* DEBT(REG): list length, then first cursor */
    u32 quadsPerList;
    u32 fillCount;
    int i;
    register u_long128 ones __asm__("$12"); /* DEBT(REG): eight free entries (-1) */
    int resourceIndex;
    ScriptSub *sub;

    g_OpusPools[kind] = pool;
    if (effectId >= 0) {
        g_OpuLastEffectKey = effectId;
    }
    if (kind == OP_POOL_OVERLAY) {
        g_OpuKind1EffectKey = effectId;
    }
    quad = header->clear;
    list0 = (u8 *)(header + 1);
    listBytes = slotCount * sizeof(s16);
    quadsPerList = slotCount / (sizeof(u_long128) / sizeof(s16));
    for (i = sizeof(OpusPoolHeader) / sizeof(u_long128) - 1; i >= 0; i--) {
        *quad++ = 0;
    }
    /* DEBT(ORDER): keep the list offsets after clearing the header. */
    __asm__ volatile("" : "+r"(listBytes), "+r"(quadsPerList));
    list1 = list0 + listBytes;
    fillCount = quadsPerList & 0xFFFF;
    list2 = list1 + listBytes;
    pool->slots.lists[0] = (s16 *)list0;
    drawList = list2 + listBytes;
    pool->slots.lists[1] = (s16 *)list1;
    quad = (u_long128 *)(drawList + listBytes);
    pool->slots.lists[2] = (s16 *)list2;
    pool->slots.subs = (ScriptSub *)quad;
    __asm__ volatile("" : : : "memory"); /* DEBT(ORDER): fill setup follows the slot pointers */
    ones = -1;
    pool->slots.draw_list = (s16 *)drawList;
    i = 0;
    if (fillCount != 0) {
        listBytes = (uptr)list0;
        do {
            OP_FILL4(ones, listBytes, list1, list2, drawList);
            i++;
        } while (i < (int)fillCount);
    }
    {
        int one = 1;
        int firstSerial = -0x8000;
        u_long128 unitVector;
        pool->slots.count = slotCount;
        unitVector = U128(3F8000003F800000, 3F8000003F800000);
        __asm__("" : : "r"(firstSerial), "r"(unitVector)); /* DEBT(ORDER): prepare the counters before storing capacity */
        pool->cur_used = one;
        pool->slots.owner = pool;
        pool->slots.kind = kind;
        pool->slots.max_used = one;
        pool->slots.serial = firstSerial;
        pool->slots.entryPc = entryPc;
        header->clear[offsetof(OpusPool, initialVector) / sizeof(u_long128)] = unitVector;
        resourceIndex = opus_get_resource_index(pool, effect, 1);
    }
    pool->slots.lists[0][0] = 0;
    opus_osu_init_group(kind, slotCount);
    sub = pool->slots.subs;
    opus_osu_init(sub);
    {
        u16 *pc;
        u32 noCharacter;
        OpEffectStatus *status;
        u32 characterId;
        g_OpuCurrentScriptSub = sub;
        pc = pool->slots.entryPc;
        sub->serial = 0;
        sub->resourceIndex = resourceIndex;
        sub->tasks[0] = pc;
        i = opus_get_eff_status_index(effectId, resourceIndex & 0xFF, 1);
        sub->effectIndex = i;
        status = &owu_eff_status[i];
        noCharacter = OP_SCRIPT_NO_CHARACTER;
        characterId = status->targets[0];
        status->sub = sub;
        if (characterId == noCharacter) {
            characterId = status->sources[0];
        }
        sub->characterId = characterId;
    }
    OpDebugPrintf(g_OpuInitFmt, effectId);
    return pool;
}


extern char g_OpuEtUnitFmt[];

/* Start a resident thread. The result combines the resource index and a
 * serial unique to that resource in the two active execution lists. */
u32 opu_et_unit(struct Oef2Hdr *effect, int table, int entry, int effectKey)
{
    OpusPool *pool = g_OpusPools[OP_POOL_RESIDENT];
    int resourceIndex;
    ScriptSub *sub;
    s32 *offsets;
    OpEffectStatus *status;
    u8 character;
    int serial;
    int i;
    s16 slot;

    resourceIndex = opus_get_resource_index(pool, effect, 1);
    if (resourceIndex == OP_NO_RESOURCE) {
        return 0xFFFFFFFFU;
    }
    sub = &pool->slots.subs[opus_prog_on(pool, 0)];
    opus_osu_init(sub);
    g_OpuCurrentScriptSub = sub;
    sub->resourceIndex = resourceIndex;
    offsets = op_oef2_a_get(pool->resources[resourceIndex].effect, OEF2_TABLE_SCRIPTS, table);
    sub->tasks[0] = oef2ObjectAt(offsets, entry);
    i = opus_get_eff_status_index(effectKey, resourceIndex, 1);
    sub->effectIndex = i;
    status = &owu_eff_status[i];
    status->sub = sub;
    if ((effectKey & 0x70000000) != 0) {
        sub->flags.drawOffMask = OP_HIDE_MASK;
    }
    if ((effectKey & 0xFF00) == 0x300) {
        sub->flags.drawOffMask = OP_HIDE_MASK;
    }
    character = status->targets[0];
    if (character == OP_SCRIPT_NO_CHARACTER) {
        character = status->sources[0];
    }
    sub->characterId = character;
    if (effectKey < 0) {
        serial = opus_fullauto_no_get(pool);
    } else {
        serial = (s16)((entry << 8) + 0x10);
        for (;;) {
            /* DEBT(ORDER): direct [list][i] indexing merges the cursor
             * calculations and shortens the search by three instructions. */
            for (i = 0; (slot = *(g_OpusResidentStorage.execution[0] + i)) >= 0; i++) {
                ScriptSub *other = &pool->slots.subs[slot];
                if (other->serial == serial && other->resourceIndex == resourceIndex) {
                    goto bump; /* DEBT(GOTO): search hit: continue the outer loop from the inner scan */
                }
            }
            for (i = 0; (slot = *(g_OpusResidentStorage.execution[1] + i)) >= 0; i++) {
                ScriptSub *other = &pool->slots.subs[slot];
                if (other->serial == serial && other->resourceIndex == resourceIndex) {
                    goto bump; /* DEBT(GOTO): search hit: continue the outer loop from the inner scan */
                }
            }
            break;
        bump:
            serial = (s16)(serial + 0x10);
        }
    }
    sub->serial = serial;
    OpDebugPrintf(g_OpuEtUnitFmt, effect, entry, effectKey);
    return (resourceIndex << 16) | sub->serial;
}

/* DEBT(FAKE): without a distinct alias, GCC merges the entry PC and
 * resource arguments into one load and a register copy. */
extern struct Oef2Hdr _g_OpuEtDummyEntryPc __asm__("g_OpuEtDummyEntryPc");

void opu_et_init(void)
{
    OpusPool *pool;

    g_OpuEtInitBusy = 1;
    pool = &g_OpusResidentStorage.header.pool;
    op_et_eff_init_all();
    pool = opu_init(OP_POOL_RESIDENT, g_OpuEtDummyEntryPc, &_g_OpuEtDummyEntryPc, pool, OPUS_RESIDENT_CAPACITY, 0, -1);
    pool->heap = op_heap_init(g_OpuEtHeapBuf, OPUS_HEAP_SIZE);
    pool->packetBase = 0;
    pool->slots.buffer2C = pool->slots.workBuffer = g_SgPacketPtr;
    g_OpuEtInitBusy = 0;
    opus_prog_off(pool, 0);
    pool->cur_used = 0;
    pool->slots.subs[0].tasks[0] = 0;
}

int opu_et_unit_ofs(u8 *file, int table, int entry, int effectKey)
{
    return opu_et_unit((struct Oef2Hdr *)(file + 0x10), table, entry, effectKey);
}

void opu_unit_free_by_oef2(OpusPool *poolArg, struct Oef2Hdr *effect)
{
    OpusPool *pool = poolArg;
    int resource = opus_get_resource_index(pool, effect, 0);
    OpEffectStatus *status;
    int i;
    s16 *slot;
    int slotIndex;

    if (resource != OP_NO_RESOURCE) {
        status = owu_eff_status;
        for (i = 0; i < OP_EFFECT_STATUS_COUNT; i++, status++) {
            if (status->resourceIndex == resource) {
                opus_free_eff_status(status->key);
            }
        }
        opus_free_resource(pool, effect);
        for (slot = pool->slots.lists[0]; (slotIndex = *slot) >= 0; slot++) {
            if (opusSlotAt(pool, slotIndex)->resourceIndex == resource) {
                opus_prog_off(pool, slotIndex);
                slot--;
                opus_draw_off(&pool->slots, slotIndex);
            }
        }
        for (slot = pool->slots.lists[1]; (slotIndex = *slot) >= 0; slot++) {
            if (opusSlotAt(pool, slotIndex)->resourceIndex == resource) {
                opus_prog_off(pool, slotIndex);
                slot--;
                opus_draw_off(&pool->slots, slotIndex);
            }
        }
        for (slot = pool->slots.lists[2]; (slotIndex = *slot) >= 0; slot++) {
            if (opusSlotAt(pool, slotIndex)->resourceIndex == resource) {
                opus_prog_off(pool, slotIndex);
                slot--;
                opus_draw_off(&pool->slots, slotIndex);
            }
        }
    }
}

void opu_et_oef2_free(struct Oef2Hdr *effect) {
    opu_unit_free_by_oef2(g_OpusPools[OP_POOL_RESIDENT], effect);
}

void opu_unit_free_by_id(OpusPool *poolArg, int key)
{
    OpusPool *pool = poolArg;
    int index = opus_get_eff_status_index(key, 0, 0);
    s16 *slot;
    int slotIndex;

    if (index >= 0) {
        opus_free_eff_status(key);
        for (slot = pool->slots.lists[0]; (slotIndex = *slot) >= 0; slot++) {
            if (opusSlotAt(pool, slotIndex)->effectIndex == index) {
                opus_prog_off(pool, slotIndex);
                slot--;
                opus_draw_off(&pool->slots, slotIndex);
            }
        }
        for (slot = pool->slots.lists[1]; (slotIndex = *slot) >= 0; slot++) {
            if (opusSlotAt(pool, slotIndex)->effectIndex == index) {
                opus_prog_off(pool, slotIndex);
                slot--;
                opus_draw_off(&pool->slots, slotIndex);
            }
        }
        for (slot = pool->slots.lists[2]; (slotIndex = *slot) >= 0; slot++) {
            if (opusSlotAt(pool, slotIndex)->effectIndex == index) {
                opus_prog_off(pool, slotIndex);
                slot--;
                opus_draw_off(&pool->slots, slotIndex);
            }
        }
    }
}

void opu_et_unit_free_by_id(int key) {
    opu_unit_free_by_id(g_OpusPools[OP_POOL_RESIDENT], key);
}

void opu_et_oef2_start(struct Oef2Hdr *effect) {
    op_oef2_set2(effect);
    opu_et_unit(effect, 0, 0, -1);
}

void op_et_oef2_start(struct Oef2Hdr *effect) {
    opu_et_oef2_start(effect);
}

void op_et_oef2_free(struct Oef2Hdr *effect) {
    opu_et_oef2_free(effect);
}

void op_et_ffx_init(struct Oef2Hdr *effect) {
    OpDebugControls *hw = &g_OpDebugControls;
    struct Oef2Hdr *encounter = effect;

    if (g_OpDebugMode != 0 && (hw->resourceMask & OP_TEST_ENCOUNTER)) {
        encounter = hw->encounter.header;
    }
    g_OpusHandlePool.encounter = encounter;
    opu_et_oef2_start(encounter);
}

void op_et_encount_effect_free(struct Oef2Hdr *unusedEncounter) {
    struct Oef2Hdr *encounter = g_OpusHandlePool.encounter;

    if (encounter != 0) {
        opu_et_oef2_free(encounter);
        g_OpusHandlePool.encounter = 0;
    }
}

void op_et_battle_init(struct Oef2Hdr *effect)
{
    OpDebugControls *hw = &g_OpDebugControls;

    op_et_battle_free();
    if (g_OpDebugMode != 0 && (hw->resourceMask & OP_TEST_BATTLE)) {
        effect = hw->battle.header;
    }
    g_OpusHandlePool.cur = effect;
    opu_et_oef2_start(effect);
}

void op_et_battle_free(void) {
    struct Oef2Hdr *cur = g_OpusHandlePool.cur;

    if (cur != 0) {
        opu_et_oef2_free(cur);
        g_OpusHandlePool.cur = 0;
    }
}

void op_et_monster_init(Chr *chr, int key)
{
    u16 characterIndices[OP_CHARACTER_COUNT];
    int index = opus_get_chr_status_index(chr, 0, 0);
    OpCharacterStatus *status;
    int j;

    if (index >= 0) {
        status = &owu_chr_status[index];
        OpDebugPrintf(g_OpEtMonsterInitExistFmt, status->key, chr);
    } else {
        index = opus_get_chr_status_index(chr, key, 1);
        if (index >= 0) {
            for (j = 0; j < OP_CHARACTER_COUNT; j++) {
                characterIndices[j] = owu_chr_status[j].characterIndex;
            }
            j = 0;
            do {
                if (characterIndices[j] == OP_CHARACTER_UNMAPPED) {
                    goto found; /* DEBT(GOTO): search hit: skip the not-found return */
                }
                j++;
            } while (j < OP_CHARACTER_COUNT);
            return;
found:
            status = &owu_chr_status[index];
            Ch_EffectSetEffectLevel(status->chr, 1);
            j = op_et_monster_add(status->effect);
            switch (j) {
            case 1:
                OpDebugPrintf(g_OpEtMonsterInitEffectFmt, status->key, chr, status->effect);
                break;
            case 0:
                OpDebugPrintf(g_OpEtMonsterInitEffectExistFmt, status->key, chr);
                break;
            case -1:
                break;
            }
        }
    }
}

extern char g_OpEtMonsterFreeNoHandleMsg[];
extern char g_OpEtMonsterFreeDebugModeMsg[];
extern char g_OpEtMonsterFreeFmt[];
extern char g_OpEtMonsterFreeEternalMsg[];
void op_et_bindeff2_off(Chr *chr);
int op_et_chr_count_same_no(Chr *chr);

/* Release per-character state first. A shared monster resource stays in
 * the resident pool when three or more entries still have the same key. */
void op_et_monster_free(Chr *chr)
{
    int index = opus_get_chr_status_index(chr, 0, 0);
    OpCharacterStatus *status;
    int monster;
    OpusPool *pool;
    int resource;
    int mask;
    int j;

    if (index < 0) {
        if (g_OpDebugMode == 0) {
            OpDebugPrintf(g_OpEtMonsterFreeNoHandleMsg);
            func_002EA328(1);
#ifdef FFX_TARGET_JP
            /* DEBT(ORDER): JP calls exit with the frame still active. */
            __asm__("");
#endif
        }
        OpDebugPrintf(g_OpEtMonsterFreeDebugModeMsg);
        return;
    }
    status = &owu_chr_status[index];
    op_et_bindeff_off(status->chr);
    op_et_bindeff2_off(status->chr);
    op_et_astatus_effect_off(status->chr);
    op_mdc_mem_transfer_cue_free(chr);
    OpDebugPrintf(g_OpEtMonsterFreeFmt, status->key, status->chr);
    if (op_et_chr_count_same_no(status->chr) < 3) {
        if (status->effect != 0) {
            monster = opus_get_monster_index(status->effect);
            if (monster < 0) {
                OpDebugPrintf(g_OpEtMonsterFreeEternalMsg);
            } else {
                pool = &g_OpusResidentStorage.header.pool;
                resource = opus_get_resource_index(pool, status->effect, 0);
                mask = OEF2_RESOURCE_MASK_FIRST;
                for (j = 0; j < resource; j++) {
                    mask <<= 1;
                }
                op_oef2_sep_free_all(mask);
                opu_et_oef2_free(g_OpusHandlePool.resources[monster]);
                g_OpusHandlePool.resources[monster] = 0;
                g_OpusHandlePool.textureMask.bits[monster] = 0;
                opus_mdc_free(status->effect, chr, pool->heap);
            }
        }
    }
    op_et_chr_reset(index);
}

void op_et_monster_free_all(void) {
#ifndef FFX_OP_EARLY
    int i;

    for (i = 0; i < OP_CHARACTER_COUNT; i++) {
        if (owu_chr_status[i].chr != 0) {
            op_et_monster_free(owu_chr_status[i].chr);
        }
    }
#endif
}

int op_et_monster_add(struct Oef2Hdr *effect)
{
    int i;

    if (effect == 0) {
        return -1;
    }
    for (i = 0; i < OP_MONSTER_COUNT; i++) {
        if (g_OpusHandlePool.resources[i] == effect) {
            return 0;
        }
    }
    for (i = 0; i < OP_MONSTER_COUNT; i++) {
        if (g_OpusHandlePool.resources[i] == 0) {
            g_OpusHandlePool.resources[i] = effect;
            opu_et_oef2_start(effect);
            return 1;
        }
    }
    NO_RESULT; /* the pool is full: $v0 holds the zero of the loop test */
}

void op_et_weapon_init(struct Oef2Hdr *effect, int flag)
{
    int i;

    for (i = 0; i < OP_WEAPON_COUNT; i++) {
        if (g_OpusHandlePool.weapon[i] == effect) {
            return;
        }
    }
    for (i = 0; i < OP_WEAPON_COUNT; i++) {
        if (g_OpusHandlePool.weapon[i] == 0) {
            g_OpusHandlePool.weapon[i] = effect;
            g_OpusHandlePool.weaponSequence[i] = 0;
            g_OpusHandlePool.weaponLevel[i] = 0;
            g_OpusHandlePool.flags[i] = flag;
            opu_et_oef2_start(effect);
            return;
        }
    }
}

void op_et_weapon_free(struct Oef2Hdr *effect)
{
    int index = opus_get_weapon_index(effect);

    if (index >= 0) {
        OpDebugPrintf(g_OpEtWeaponFreeMsg);
        opu_et_oef2_free(g_OpusHandlePool.weapon[index]);
        g_OpusHandlePool.weapon[index] = 0;
        g_OpusHandlePool.weaponSequence[index] = 0;
        g_OpusHandlePool.weaponLevel[index] = 0;
        g_OpusHandlePool.flags[index] = 0xFF;
    }
}

void op_et_weapon_free_all(void) {
    int i;

    for (i = 0; i < OP_WEAPON_COUNT; i++) {
        if (g_OpusHandlePool.weapon[i] != 0) {
            op_et_weapon_free(g_OpusHandlePool.weapon[i]);
        }
    }
}

void op_et_weapon_effect_on(int actor, float *position, ScriptThread *thread) {
}

int op_et_weapon_afterimage(Chr *chr, int unused1, int unused2, int unused3, int unused4, int unused5, int unused6)
{
    int index = opus_get_chr_status_index(chr, 0, 0);
    OpCharacterStatus *status;
    struct Oef2Hdr *effect;
    int weaponIndex;
    int baseKey;
    int key;

    if (index < 0) {
        return 0;
    }
    status = &owu_chr_status[index];
    effect = opus_get_weapon_a_by_chrid(status->characterIndex);
    if (effect != 0) {
        weaponIndex = opus_get_weapon_index(effect);
    } else {
        effect = status->effect;
        weaponIndex = 0;
    }
    baseKey = index + OP_KEY_WEAPON;
    key = (g_OpusHandlePool.weaponSequence[weaponIndex] << 8) + baseKey;
    g_OpusHandlePool.weaponSequence[weaponIndex]++;
    opu_et_unit(effect, 0, OP_AFTERIMAGE_ENTRY, key);
    return key;
}

void op_et_weapon_afterimage_fade(int key) {
    op_et_eff_send_signal(key, OP_SIGNAL_FADE);
}

void op_et_battle_effect_init(void) {
    OpDebugPrintf(g_OpEtBattleEffectInitMsg);
    g_OpBattleEffect = 1;
    op_ovl_effect_free();
    if (g_OpusPools[OP_POOL_RESIDENT] != 0) {
        g_OpusPools[OP_POOL_RESIDENT]->genkoCounter = 0;
    }
}

void op_et_battle_effect_free(void)
{
    struct Oef2Hdr *effect;

    op_et_weapon_free_all();
    effect = g_OpusHandlePool.cur;
    if (effect != 0) {
        op_et_battle_free();
        op_et_battle_init(effect);
    }
    op_oef2_sep_free_all(OEF2_OVERLAY_MASK);
    op_et_astatus_effect_off_all();
    opus_all_clut_dispose();
#ifdef FFX_TARGET_JP
    EE_PROTO(int (*)(void), opus_change_chrhd_battle_to_ffx)();
#else
    opus_change_chrhd_battle_to_ffx();
#endif
    OpDebugPrintf(g_OpEtBattleEffectFreeMsg);
    g_OpBattleEffect = 0;
}

#ifndef FFX_TARGET_JP
void func_00297DA8(void) {
}
#endif

void op_ovl_effect_init(void)
{
    OpDebugPrintf(g_OpOvlEffectInitMsg);
    op_oef2_tex_clut_ovl_clear(OEF2_OVERLAY_MASK);
    op_oef2_sep_free_all(OEF2_OVERLAY_MASK);
    op_mdc_mem_transfer_cue_free_all();
    EE_PROTO(int (*)(void), opus_clip_off_all_in_battle)();
    g_OpSysFlags.overlayActive = 1;
    g_OpSysFlags.cameraLimitScale = 0;
#ifndef FFX_TARGET_JP
    g_OpSysFlags.battleStreamOn = 0;
#endif
}

void op_ovl_effect_free(void)
{
    OpDebugPrintf(g_OpOvlEffectFreeMsg);
    op_oef2_tex_clut_ovl_clear(OEF2_OVERLAY_MASK);
    opus_check_forced_draw();
    opus_ffxfocus_free();
    opus_map_rgba_free();
    op_wot_triger(0);
    op_mdc_mem_transfer_cue_free_all();
    opus_clip_on_all_in_battle();
    TkStopVibrate(7);
    if (g_OpSysFlags.battleActive == 0) {
        op_oef2_sep_free_all(OEF2_OVERLAY_MASK);
    }
    g_OpSysFlags.overlayActive = 0;
    g_OpSysFlags.cameraLimitScale = 0;
    g_OpSysFlags.conditionFlags = 0;
#ifndef FFX_TARGET_JP
    g_OpSysFlags.battleStreamOn = 0;
#endif
}

void op_ovl_effect_forced_free(void) {
    opus_end_all_sub(-1);
    op_ovl_effect_free();
}

void op_fp_effect_init(void) {
    OpDebugPrintf(g_OpFpEffectInitMsg);
    op_oef2_tex_clut_ovl_clear(0x40000000);
}

void op_fp_effect_free(void) {
    OpDebugPrintf(g_OpFpEffectFreeMsg);
    op_oef2_tex_clut_ovl_clear(0x40000000);
}

void op_event_effect_init(void) {
    OpDebugPrintf(g_OpEventEffectInitMsg);
    g_OpEventEffect = 1;
}

void op_event_effect_free(void)
{
    OpDebugPrintf((char *)g_OpEventEffectFreeMsg);
    op_et_bind_default_water();
    g_OpEventEffect = 0;
}

extern int g_OpEtEffLastKey;
extern char g_OpEtEffNoEffectModeMsg[];
extern char g_OpEtEffOef2Fmt[];
extern char g_OpEtEffEtDebugFmt[];
extern char g_OpEtEffEtFmt[];
extern char g_OpEtEffMonsterDebugFmt[];
extern char g_OpEtEffMonsterFmt[];
extern char g_OpEtEffMonsterNoEffectMsg[];
extern char g_OpEtEffWeaponDebugFmt[];
extern char g_OpEtEffWeaponFmt[];
int op_is_not_cur_oef2(struct Oef2Hdr *effect);
int opus_monster_index(struct Oef2Hdr *effect);
int opus_weapon_index(struct Oef2Hdr *effect);

int op_et_eff(struct Oef2Hdr *effect, int table, int entry, int effectKey)
{
    struct Oef2Hdr *selected = effect;
    OpDebugControls *hw = &g_OpDebugControls;

    if (g_OpDebugMode != 0) {
        if (selected == 0) {
            goto monster; /* DEBT(GOTO): shared resource-type tail */
        }
        if (op_is_not_cur_oef2(selected) >= 0) {
            goto battle; /* DEBT(GOTO): shared resource-type tail */
        }
        if (opus_monster_index(selected) >= 0) {
            goto monster; /* DEBT(GOTO): shared resource-type tail */
        }
        if (opus_weapon_index(selected) >= 0) {
            goto weapon; /* DEBT(GOTO): shared resource-type tail */
        }
        if (hw->resourceMask & OP_TEST_BATTLE) {
            goto battle; /* DEBT(GOTO): shared resource-type tail */
        }
        if (hw->resourceMask & OP_TEST_MONSTER) {
            goto monster; /* DEBT(GOTO): shared resource-type tail */
        }
        if (hw->resourceMask & OP_TEST_WEAPON) {
            goto weapon; /* DEBT(GOTO): shared resource-type tail */
        }
        OpDebugPrintf(g_OpEtEffNoEffectModeMsg);
        return -1;
    }
    OpDebugPrintf(g_OpEtEffOef2Fmt, selected, entry, effectKey);
    opu_et_unit(selected, table, entry, effectKey);
    g_OpEtEffLastKey = effectKey;
    return 1;

battle:
    if (hw->resourceMask & OP_TEST_BATTLE) {
        selected = hw->battle.header;
        if (selected == 0) {
            return -1;
        }
        g_OpEtEffLastKey = effectKey;
        if (hw->battleIndex != 0) {
            entry = hw->battleIndex;
        }
        OpDebugPrintf(g_OpEtEffEtDebugFmt, selected, entry, effectKey);
    } else {
        OpDebugPrintf(g_OpEtEffEtFmt, selected, entry, effectKey);
    }
    opu_et_unit(selected, table, entry, effectKey);
    return 1;

monster:
    if (hw->resourceMask & OP_TEST_MONSTER) {
        selected = hw->monster.header;
        if (selected == 0) {
            return -1;
        }
        g_OpEtEffLastKey = effectKey;
        if ((u32)(entry - OP_BIND_ENTRY_FIRST) >= OP_BIND_ENTRY_COUNT) {
            if (hw->monsterIndex != 0) {
                entry = hw->monsterIndex;
            }
        }
        if (opus_get_monster_index(selected) < 0) {
            op_et_monster_init((Chr *)selected, -1);
        }
        OpDebugPrintf(g_OpEtEffMonsterDebugFmt, selected, entry, effectKey);
    } else {
        if (effect == 0) {
            OpDebugPrintf(g_OpEtEffMonsterNoEffectMsg);
            return -1;
        }
        OpDebugPrintf(g_OpEtEffMonsterFmt, effect, entry, effectKey);
    }
    opu_et_unit(selected, table, entry, effectKey);
    return 1;

weapon:
    if (hw->resourceMask & OP_TEST_WEAPON) {
        selected = hw->weapon.header;
        if (selected == 0) {
            return -1;
        }
        g_OpEtEffLastKey = effectKey;
        if (hw->weaponIndex != 0) {
            entry = hw->weaponIndex;
        }
        OpDebugPrintf(g_OpEtEffWeaponDebugFmt, selected, entry, effectKey);
    } else {
        OpDebugPrintf(g_OpEtEffWeaponFmt, selected, entry, effectKey);
    }
    opu_et_unit(selected, table, entry, effectKey);
    return 1;
}

void op_et_eff_off_signal(int key)
{
    int index = opus_get_eff_status_index(key, 0, 0);

    if (index >= 0) {
        OpEffectStatus *status = &owu_eff_status[index];

        status->sub->flags.events |= OP_SIGNAL_OFF;
        OpDebugPrintf(g_OpEtEffOffSignalFmt, key);
    }
}

void op_et_eff_send_signal(int key, int signal)
{
    u16 bits = signal;
    int index = opus_get_eff_status_index(key, 0, 0);

    if (index >= 0) {
        OpEffectStatus *status = &owu_eff_status[index];

        status->sub->flags.events |= bits;
        OpDebugPrintf(g_OpEtEffSendSignalFmt, key, bits);
    }
}

void op_et_eff_send_andsignal(int key, int mask)
{
    u16 bits = mask;
    int index = opus_get_eff_status_index(key, 0, 0);

    if (index >= 0) {
        OpEffectStatus *status = &owu_eff_status[index];

        status->sub->flags.events &= bits;
        OpDebugPrintf(g_OpEtEffSendAndSignalFmt, key, bits);
    }
}

void op_et_eff_send_common_signal(int key, int signal)
{
    int index = opus_get_eff_status_index(key, 0, 0);

    if (index >= 0) {
        OpEffectStatus *status = &owu_eff_status[index];

        status->flags |= signal;
        OpDebugPrintf(g_OpEtEffSendCommonSignalFmt, key, signal);
    }
}

void op_et_eff_send_common_andsignal(int key, int mask)
{
    int index = opus_get_eff_status_index(key, 0, 0);

    if (index >= 0) {
        OpEffectStatus *status = &owu_eff_status[index];

        status->flags &= mask;
        OpDebugPrintf(g_OpEtEffSendCommonAndSignalFmt, key, mask);
    }
}

void func_00298430(void) {
}

int op_et_chr_draw_set(Chr *chr, int off) {
    int index = opus_get_chr_status_index(chr, 0, 0);
    u8 *drawOff;
    int handleIndex;
    int wasDrawn;

    if (index < 0) {
        return 0;
    }
    handleIndex = owu_chr_status[index].characterIndex;
    drawOff = owu_chr_drawoff[handleIndex] ? &owu_chr_drawoff[handleIndex] : &owu_chr_drawoff_back[handleIndex];
    /* DEBT(CAST): EE tests a signed byte, then loads it unsigned to update. */
    wasDrawn = ~*(s8 *)drawOff & OP_HIDE_CHARACTER;
    if (off) {
        *drawOff |= OP_HIDE_CHARACTER;
    } else {
        *drawOff &= ~OP_HIDE_CHARACTER;
    }
    return wasDrawn;
}

int op_et_chr_draw_on(Chr *chr) {
    return op_et_chr_draw_set(chr, 0);
}

int op_et_chr_draw_off(Chr *chr) {
    return op_et_chr_draw_set(chr, 1);
}

/* Save the current hide mask during forced drawing and restore it afterwards. */
int op_et_draw_flags_switch(Chr *chr, int off)
{
    sptr index = opus_get_chr_status_index(chr, 0, 0);
    OpCharacterStatus *status;
    sptr characterIndex;
    u8 *drawOff;
    u8 old;

    if (index < 0) {
        return 0;
    }
    status = owu_chr_status;
    status += index;
    characterIndex = status->characterIndex;
    drawOff = &owu_chr_drawoff[characterIndex];
    old = *drawOff;
    if (off == 0) {
        u8 *back = owu_chr_drawoff_back;
        u8 saved;

        /* DEBT(ORDER): merging the read and clear addresses removes the
         * second address calculation in the original. */
        index = characterIndex;
        characterIndex += (sptr)back;
        index += (sptr)back;
        saved = *(u8 *)characterIndex;
        *(u8 *)index = 0;
        *drawOff = saved | OP_HIDE_SAVED;
    } else {
        u8 *back = owu_chr_drawoff_back;
        u8 flags = old & OP_HIDE_MASK;
        *drawOff = 0;
        back[characterIndex] = flags;
    }
    return old;
}

int op_et_draw_flags_save(Chr *chr) {
    return op_et_draw_flags_switch(chr, 0);
}

int op_et_draw_flags_restore(Chr *chr) {
    return op_et_draw_flags_switch(chr, 1);
}

void opus_check_forced_draw(void)
{
    s8 any = 0;
    int i;

    for (i = 0; i < OP_CHARACTER_COUNT; i++) {
        any |= owu_chr_drawoff[i];
    }
    if (any != 0) {
        OpDebugPrintf(g_OpusForcedDrawShutDownMsg);
        func_002EA328(1);
    }
}

int op_is_not_encount(struct Oef2Hdr *effect) {
    return effect == g_OpusHandlePool.encounter ? 0 : -1;
}

int op_is_not_cur_oef2(struct Oef2Hdr *effect) {
    return effect == g_OpusHandlePool.cur ? 0 : -1;
}

int opus_monster_index(struct Oef2Hdr *effect) {
    int i;

    for (i = 0; i < OP_MONSTER_COUNT; i++) {
        if (effect == g_OpusHandlePool.resources[i]) {
            return i;
        }
    }
    return -1;
}

int opus_weapon_index(struct Oef2Hdr *effect) {
    int i;

    for (i = 0; i < OP_WEAPON_COUNT; i++) {
        if (effect == g_OpusHandlePool.weapon[i]) {
            return i;
        }
    }
    return -1;
}

void op_et_chr_reset_all(void) {
    int i;

    for (i = 0; i < OP_CHARACTER_COUNT; i++) {
        op_et_chr_reset(i);
    }
}

void op_et_chr_reset(s32 index) {
    sptr *handle;
    Chr *chr;
    OpCharacterStatus *status;
    s32 slot;

    /* The original guard also accepts the one-past index. */
    if (index <= OP_CHARACTER_COUNT) {
        status = &owu_chr_status[index];
        chr = status->chr;
        OP_CHR_STATUS_CLEAR(status);
        status->statusFlags = 0;
        status->mdcSlot[0] = 0xFF;
        status->previousFieldMode = 0;
        status->primaryRgba = 0x80808080;
        status->mdcSlot[1] = 0xFF;
        status->secondaryRgba = 0x80808080;
        status->characterIndex = OP_CHARACTER_UNMAPPED;
        if (chr != 0) {
            handle = owu_chr_hd;
            slot = 0;
            do {
                if (*handle == (sptr)chr) {
                    owu_chr_drawoff_back[slot] = 0;
                    owu_chr_drawoff[slot] = 0;
                    *handle = 0;
                }
                slot += 1;
                handle++;
            } while (slot < OP_CHARACTER_COUNT);
        }
    }
}

int opus_get_chr_status_index(Chr *chr, int key, int add)
{
    int i;
    int j;
    struct Oef2Hdr *res;
    OpDebugControls *hw;

    if (chr == 0) {
        return -1;
    }
    for (i = 0; i < OP_CHARACTER_COUNT; i++) {
        if (owu_chr_status[i].chr == chr) {
            return i;
        }
    }
    if (add != 0) {
        if (g_OpDebugMode != 0) {
            hw = &g_OpDebugControls;
            if (hw->resourceMask & OP_TEST_MONSTER) {
                res = hw->monster.header;
            } else {
                res = Ch_EffectGetResidentPtr(chr);
            }
        } else {
            res = Ch_EffectGetResidentPtr(chr);
        }
        for (i = 0; i < OP_CHARACTER_COUNT; i++) {
            if (owu_chr_status[i].chr == 0) {
                for (j = 0; j < OP_CHARACTER_COUNT; j++) {
                    if (owu_chr_hd[j] == (sptr)chr) {
                        goto found; /* DEBT(GOTO): search hit: leave the nested scans */
                    }
                }
                if (res != 0) {
                    j = OP_BATTLE_HANDLES;
                    do {
                        if (owu_chr_hd[j] == 0) {
                            break;
                        }
                        j++;
                        if (j >= OP_CHARACTER_COUNT) {
                            return -1;
                        }
                    } while (1);
                } else {
                    j = OP_CHARACTER_COUNT - 1;
                    do {
                        if (owu_chr_hd[j] == 0) {
                            break;
                        }
                        j--;
                        if (j < OP_BATTLE_HANDLES) {
                            return -1;
                        }
                    } while (1);
                }
                goto found; /* DEBT(GOTO): search hit: leave the nested scans */
            }
        }
    }
    return -1;
found:
    {
        OpCharacterStatus *e = &owu_chr_status[i];
        owu_chr_hd[j] = (sptr)chr;
        e->key = key;
        e->flags = 0;
        e->characterIndex = j;
        owu_chr_drawoff_back[j] = 0;
        owu_chr_drawoff[j] = 0;
        e->chr = chr;
        e->effect = res;
    }
    return i;
}

int op_et_chr_slot(u32 key) {
    OpCharacterStatus *status;
    int i;

    if ((key & OP_KEY_TYPE_MASK) == 0) {
        key &= 0xFF;
        status = owu_chr_status;
        for (i = 0; i < OP_CHARACTER_COUNT; i++, status++) {
            if (status->characterIndex == key) {
                return i;
            }
        }
        status = owu_chr_status;
        for (i = 0; i < OP_CHARACTER_COUNT; i++, status++) {
            if (status->chr != 0) {
                return i;
            }
        }
        return -1;
    }
    return key & 0xFF;
}

int opus_get_chr_status_index_by_chrno(int chrNo) {
    int i;

    for (i = 0; i < OP_EXTRA_HANDLES; i++) {
        if (owu_chr_status[i].key == chrNo) {
            return i;
        }
    }
    return -1;
}

int op_et_chr_count_same_no(Chr *chr)
{
    int index = opus_get_chr_status_index(chr, 0, 0);
    OpCharacterStatus *status;
    int count;
    int j;

    if (index < 0) {
        return 0;
    }
    status = &owu_chr_status[index];
    count = 0;
    for (j = 0; j < OP_CHARACTER_COUNT; j++) {
        if (owu_chr_status[j].key == status->key) {
            count++;
        }
    }
    return count;
}

static inline int opFindCharacterIndex(const OpCharacterStatus *status)
{
    int j;

    j = 0;
    do {
        if ((sptr)status->chr == owu_chr_hd[j]) {
            return j;
        }
        j++;
    } while (j < OP_CHARACTER_COUNT);
    OpDebugPrintf(g_OpusCheckChrStatusEnNoChrMsg);
    func_002EA328(1);
    return j;
}

int opus_check_chr_status_en(OpCharacterRemap *remap)
{
    u16 *map = remap->newIndex;
    int changed = 0;
    int i;
    OpCharacterStatus *status;
    int j;

    for (i = 0; i < OP_CHARACTER_COUNT; i++) {
        map[i] = OP_CHARACTER_UNMAPPED;
    }
    status = owu_chr_status;
    for (i = 0; i < OP_CHARACTER_COUNT; i++, status++) {
        if (status->chr != 0) {
            j = opFindCharacterIndex(status);
            if (status->characterIndex != j) {
                changed++;
            }
            map[status->characterIndex] = j;
        }
    }
    return changed;
}

void opus_change_chr_status_en(void)
{
    OpCharacterRemap map;
    u8 back[OP_CHARACTER_COUNT];
    u8 drawoff[OP_CHARACTER_COUNT];
    int i;

    if (opus_check_chr_status_en(&map) != 0) {
        for (i = 0; i < OP_CHARACTER_COUNT; i++) {
            back[i] = owu_chr_drawoff_back[i];
            drawoff[i] = owu_chr_drawoff[i];
        }
        for (i = 0; i < OP_CHARACTER_COUNT; i++) {
            if (owu_chr_status[i].chr != 0) {
                owu_chr_drawoff_back[i] = back[owu_chr_status[i].characterIndex];
                owu_chr_drawoff[i] = drawoff[owu_chr_status[i].characterIndex];
                owu_chr_status[i].characterIndex = map.newIndex[owu_chr_status[i].characterIndex];
            }
        }
    }
}

void opus_change_chrhd_ffx_to_battle(void)
{
    int i;
    int j;

    for (i = 0; i < OP_BATTLE_HANDLES; i++) {
        owu_chr_hd[i] = (sptr)MsGetChrHandle(i);
    }
    for (i = 0; i < OP_BATTLE_HANDLES; i++) {
        sptr chr = owu_chr_hd[i];

        if (chr != 0) {
            j = 0;
            do {
                if (chr == owu_chr_hd[j + OP_BATTLE_HANDLES]) {
                    owu_chr_hd[j + OP_BATTLE_HANDLES] = 0;
                    break;
                }
                j++;
            } while (j < OP_EXTRA_HANDLES);
        }
    }
    opus_change_osu_en_by_chr_status(g_OpusPools[OP_POOL_RESIDENT]);
    opus_change_eff_status_en();
    opus_change_chr_status_en();
}

void opus_change_chrhd_battle_to_ffx(void)
{
    int i;
    int j;

    for (i = 0; i < OP_BATTLE_HANDLES; i++) {
        sptr chr = owu_chr_hd[i];

        if (chr != 0) {
            owu_chr_hd[i] = 0;
            j = 0;
            do {
                if (owu_chr_hd[j + OP_BATTLE_HANDLES] == 0) {
                    owu_chr_hd[j + OP_BATTLE_HANDLES] = chr;
                    break;
                }
                j++;
            } while (j < OP_EXTRA_HANDLES);
        }
    }
    opus_change_osu_en_by_chr_status(g_OpusPools[OP_POOL_RESIDENT]);
    opus_change_eff_status_en();
    opus_change_chr_status_en();
}

void op_et_chrhd_bind_en(void) {
    opus_change_chrhd_ffx_to_battle();
}

Chr *op_get_chrhd_by_chrno(int chrNo) {
    int index = opus_get_chr_status_index_by_chrno(chrNo);

    if (index < 0) {
        return 0;
    }
    return owu_chr_status[index].chr;
}

int op_get_chrhd_all_list(Chr **out) {
    int count = 0;
    int i;

    for (i = 0; i < OP_EXTRA_HANDLES; i++) {
        if (owu_chr_status[i].chr != 0) {
            *out++ = owu_chr_status[i].chr;
            count++;
        }
    }
    return count;
}

void op_chr_status_reset_exception(Chr *chr) {
    opus_get_chr_status_index(chr, 0, 0);
    op_et_astatus_effect_off(chr);
}

#ifndef FFX_TARGET_JP
void op_chr_status_reset_exception_wrap(Chr *chr) {
    ScriptThread *active = g_OpActiveThread;

    if (active != 0 && (sptr)active->pool.slots.subs >= BATTLE_EFFECT_OVERLAY_ADDR) {
        g_OpActiveThread = 0;
    }
    op_chr_status_reset_exception(chr);
    g_OpActiveThread = active;
}
#endif

extern char g_OpEtBindDebugModeFalseMsg[];
extern char g_OpEtBindCantBindFmt[];
extern char g_OpEtBindOnFmt[];

/* Attach the four resident monster scripts. A debug override only applies
 * during startup, so the caller's resource mask is restored afterwards. */
void op_et_bindeff(Chr *chr)
{
    OpDebugControls *hw = &g_OpDebugControls;
    int index;
    OpCharacterStatus *status;
    struct Oef2Hdr *effect;
    u16 resourceMask;
    s16 savedMask;
    int key;

    if (g_OpEtBindEffOff != 0) {
        return;
    }
    if (chr != 0) {
        index = opus_get_chr_status_index(chr, 0, 0);
        if (index < 0) {
            return;
        }
        status = &owu_chr_status[index];
        if (status->flags & OP_BIND_ACTIVE) {
            return;
        }
        effect = status->effect;
        if (effect == 0) {
            return;
        }
    }
    if (g_OpRuntimeState.mirror != 0) {
        resourceMask = hw->resourceMask;
        savedMask = hw->resourceMask;
        if (chr == 0) {
            chr = (Chr *)opd_target_handle_by_index(0);
            index = opus_get_chr_status_index(chr, 0, 0);
            /* The original debug path does not reload status after this lookup. */
            effect = status->effect;
            if (op_et_monster_add(effect) < 0) {
                OpDebugPrintf(g_OpEtBindDebugModeFalseMsg);
                return;
            }
            resourceMask = hw->resourceMask;
        }
        if ((resourceMask & OP_TEST_MONSTER) && (uptr)effect < OP_EE_RAM_SIZE) {
            effect = hw->monster.header;
            goto attach; /* DEBT(GOTO): skip resource validation for debug headers */
        }
        if (resourceMask != 0) {
            if (effect == 0) {
                return;
            }
            hw->resourceMask = 0;
        }
    }
    if (opus_get_monster_index(effect) < 0) {
        OpDebugPrintf(g_OpEtBindCantBindFmt, status->key, chr, effect);
        if (g_OpRuntimeState.mirror != 0) {
            hw->resourceMask = savedMask;
        }
        return;
    }
attach:
    OpDebugPrintf(g_OpEtBindOnFmt, status->key, chr, effect);
    key = index + OP_KEY_BIND;
    op_et_eff(effect, 0, 4, key + (4 << 8));
    op_et_eff(effect, 0, 5, key + (5 << 8));
    op_et_eff(effect, 0, 6, key + (6 << 8));
    op_et_eff(effect, 0, 7, key + (7 << 8));
    status->flags = (status->flags | OP_BIND_ACTIVE) & 0xFFFD;
    if (g_OpRuntimeState.mirror != 0) {
        hw->resourceMask = savedMask;
    }
}

void op_et_bindeff_off(Chr *chr)
{
    int index = opus_get_chr_status_index(chr, 0, 0);
    OpCharacterStatus *status;
    int key;

    if (index >= 0) {
        status = &owu_chr_status[index];
        status->flags &= ~OP_BIND_STATE_MASK;
        OpDebugPrintf(g_OpEtBindOffFmt, status->key, chr);
        key = index + OP_KEY_BIND;
        opu_et_unit_free_by_id(key + 0x400);
        opu_et_unit_free_by_id(key + 0x500);
        opu_et_unit_free_by_id(key + 0x600);
        opu_et_unit_free_by_id(key + 0x700);
    }
}

void op_et_bindeff_off_signal(Chr *chr)
{
    int index = opus_get_chr_status_index(chr, 0, 0);
    int key;

    if (index >= 0) {
        owu_chr_status[index].flags &= ~OP_BIND_STATE_MASK;
        OpDebugPrintf(g_OpEtBindOffSignalFmt, chr);
        key = index + OP_KEY_BIND;
        op_et_eff_off_signal(key + 0x400);
        op_et_eff_off_signal(key + 0x500);
        op_et_eff_off_signal(key + 0x600);
        op_et_eff_off_signal(key + 0x700);
    }
}

void op_et_bindeff_send_signal(Chr *chr, u16 signal)
{
    int index = opus_get_chr_status_index(chr, 0, 0);
    int key;

    if (index >= 0) {
        OpDebugPrintf(g_OpEtBindSendSignalFmt, chr, signal);
        key = index + OP_KEY_BIND;
        op_et_eff_send_signal(key + 0x400, signal);
        op_et_eff_send_signal(key + 0x500, signal);
        op_et_eff_send_signal(key + 0x600, signal);
        op_et_eff_send_signal(key + 0x700, signal);
    }
}

void op_et_bindeff_send_common_signal(void *chr, int signal)
{
    int index = opus_get_chr_status_index(chr, 0, 0);
    int key;

    if (index >= 0) {
        OpDebugPrintf(g_OpEtBindSendCommonSignalFmt, chr, signal);
        key = index + OP_KEY_BIND;
        op_et_eff_send_common_signal(key + 0x400, signal);
        op_et_eff_send_common_signal(key + 0x500, signal);
        op_et_eff_send_common_signal(key + 0x600, signal);
        op_et_eff_send_common_signal(key + 0x700, signal);
    }
}

int op_et_bindeff_draw_set(Chr *chr, int off) {
    int index = opus_get_chr_status_index(chr, 0, 0);
    OpCharacterStatus *status;
    u8 *drawOff;
    int wasDrawn;

    if (index < 0) {
        return 0;
    }
    status = &owu_chr_status[index];
    if (!(status->flags & OP_BIND_ACTIVE)) {
        return 0;
    }
    drawOff = owu_chr_drawoff[status->characterIndex] ?
              &owu_chr_drawoff[status->characterIndex] : &owu_chr_drawoff_back[status->characterIndex];
    wasDrawn = ~*(s8 *)drawOff & OP_HIDE_BIND;
    if (off) {
        *drawOff |= OP_HIDE_BIND;
    } else {
        *drawOff &= ~OP_HIDE_BIND;
    }
    return wasDrawn;
}

int op_et_bindeff_draw_on(Chr *chr) {
    return op_et_bindeff_draw_set(chr, 0);
}

int op_et_bindeff_draw_off(Chr *chr) {
    return op_et_bindeff_draw_set(chr, 1);
}

void op_et_bindeff_on_all(void) {
    int i;

    if (g_OpSysFlags.b[OP_SYS_BIND_DISABLED] != 0) {
        g_OpSysFlags.b[OP_SYS_BIND_DISABLED] = 0;
        for (i = 0; i < OP_EXTRA_HANDLES - 1; i++) {
            if (owu_chr_status[i].chr != 0) {
                op_et_bindeff(owu_chr_status[i].chr);
            }
        }
    }
}

void op_et_bindeff_off_all(void) {
    int i;

    g_OpSysFlags.b[OP_SYS_BIND_DISABLED] = 1;
    for (i = 0; i < OP_EXTRA_HANDLES - 1; i++) {
        if (owu_chr_status[i].chr != 0) {
            op_et_bindeff_off(owu_chr_status[i].chr);
        }
    }
}


void op_et_bindeff2(Chr *chr)
{
    struct Oef2Hdr *effect;
    int resourceIndex;
    int index;
    int key;
    OpCharacterStatus *status;

    if (g_OpEtBindEffOff == 0) {
        effect = g_OpEtEncountOef2Hdr;
        resourceIndex = opus_get_resource_index(g_OpusPools[OP_POOL_RESIDENT], effect, 1);
        if (resourceIndex != OP_NO_RESOURCE) {
            index = opus_get_chr_status_index(chr, 0, 0);
            if (index >= 0) {
                key = index + OP_BIND2_BASE;
                if (opus_get_eff_status_index(key, 0, 0) <= 0) {
                    if (opus_get_eff_status_index(key, resourceIndex, 1) > 0) {
                        status = &owu_chr_status[index];
                        OpDebugPrintf(g_OpEtBind2OnFmt, status->key, chr);
                        opu_et_unit(effect, 0, OP_BIND2_ENTRY, key);
                        status->flags |= OP_BIND2_ACTIVE;
                        op_et_bindeff2_walk_on(chr);
                        op_et_bindeff2_breath_off(chr);
                        EE_PROTO(int (*)(Chr *), op_et_bindeff2_water_off)(chr);
                    }
                }
            }
        }
    }
}

void op_et_bindeff2_off(Chr *chr)
{
    int index = opus_get_chr_status_index(chr, 0, 0);
    OpCharacterStatus *status;

    if (index >= 0) {
        status = &owu_chr_status[index];
        status->flags &= 0xF8CF;
        OpDebugPrintf(g_OpEtBindOffFmt, status->key, chr);
        opu_et_unit_free_by_id(index + OP_BIND2_BASE);
    }
}

int op_et_bindeff2_draw_set(Chr *chr, int off) {
    int index = opus_get_chr_status_index(chr, 0, 0);
    OpCharacterStatus *status;
    u8 *drawOff;
    int wasDrawn;

    if (index < 0) {
        return 0;
    }
    status = &owu_chr_status[index];
    if (!(status->flags & OP_BIND2_ACTIVE)) {
        return 0;
    }
    drawOff = owu_chr_drawoff[status->characterIndex] ?
              &owu_chr_drawoff[status->characterIndex] : &owu_chr_drawoff_back[status->characterIndex];
    wasDrawn = ~*(s8 *)drawOff & OP_HIDE_BIND2;
    if (off) {
        *drawOff |= OP_HIDE_BIND2;
    } else {
        *drawOff &= ~OP_HIDE_BIND2;
    }
    return wasDrawn;
}

int op_et_bindeff2_draw_on(Chr *chr) {
    return op_et_bindeff2_draw_set(chr, 0);
}

int op_et_bindeff2_draw_off(Chr *chr) {
    return op_et_bindeff2_draw_set(chr, 1);
}

void op_et_bindeff2_walk(Chr *chr, float *position, int unused1, int unused2)
{
    int index;
    int effectIndex;
    ScriptSub *walk;

    if (g_OpEventEffect != 0) {
        index = opus_get_chr_status_index(chr, 0, 0);
        if (index >= 0) {
            effectIndex = opus_get_eff_status_index(index + OP_BIND2_BASE, 0, 0);
            if (effectIndex > 0) {
                OpEffectStatus *status = &owu_eff_status[effectIndex];

                walk = opus_osu_set(g_OpusPools[OP_POOL_RESIDENT], status->sub,
                                    op_oef2_obj_a_get(g_OpEtEncountOef2Hdr, 0, OP_WALK_ENTRY), 1);
                if (walk != 0) {
                    op_xyz_scale(walk->params[1].xyz, position, 16.0f);
                }
            }
        }
    }
}

void op_et_bindeff2_walk_off(Chr *chr) {
    int index = opus_get_chr_status_index(chr, 0, 0);

    if (index >= 0) {
        owu_chr_status[index].flags |= OP_BIND2_WALK_OFF;
    }
}

void op_et_bindeff2_walk_on(Chr *chr) {
    int index = opus_get_chr_status_index(chr, 0, 0);

    if (index >= 0) {
        owu_chr_status[index].flags &= ~OP_BIND2_WALK_OFF;
    }
}

void op_et_bindeff2_breath_off(Chr *chr) {
    int index = opus_get_chr_status_index(chr, 0, 0);

    if (index >= 0) {
        owu_chr_status[index].flags |= OP_BIND2_BREATH_OFF;
    }
}

void op_et_bindeff2_breath_on(Chr *chr) {
    int index = opus_get_chr_status_index(chr, 0, 0);

    if (index >= 0) {
        owu_chr_status[index].flags &= ~OP_BIND2_BREATH_OFF;
    }
}

void op_et_bindeff2_water_off(Chr *chr) {
    int index = opus_get_chr_status_index(chr, 0, 0);

    if (index >= 0) {
        owu_chr_status[index].flags |= OP_BIND2_WATER_OFF;
    }
}

void op_et_bindeff2_water_on(Chr *chr) {
    int index = opus_get_chr_status_index(chr, 0, 0);

    if (index >= 0) {
        owu_chr_status[index].flags &= ~OP_BIND2_WATER_OFF;
    }
}

int op_et_bind_default_water(void) {
    g_OpSysFlags.bindDefaultFlags = (g_OpSysFlags.bindDefaultFlags & ~OP_BIND2_DEFAULT_MASK) | OP_BIND2_FIELD_MODE;
    NO_RESULT;
}

void EtBindDefault_setFieldModeOnly(void) {
    g_OpSysFlags.bindDefaultFlags = (g_OpSysFlags.bindDefaultFlags & ~OP_BIND2_DEFAULT_MASK) | OP_BIND2_FIELD_MODE;
}

void EtBindDefault_setAll(void) {
    g_OpSysFlags.bindDefaultFlags |= OP_BIND2_DEFAULT_MASK;
}

void op_et_chr_field_mode_update(void) {
    g_OpSysFlags.bindDefaultFlags &= ~OP_BIND2_FIELD_MODE;
    op_et_chr_field_mode_save();
}

void EtBindDefault_setFieldMode(void) {
    g_OpSysFlags.bindDefaultFlags |= OP_BIND2_FIELD_MODE;
}

void EtBindDefault_clearBit12(void) {
    g_OpSysFlags.bindDefaultFlags &= ~OP_BIND2_WATER_BIT12;
}

void EtBindDefault_setBit12(void) {
    g_OpSysFlags.bindDefaultFlags |= OP_BIND2_WATER_BIT12;
}

void EtBindDefault_clearBit13(void) {
    g_OpSysFlags.bindDefaultFlags &= ~OP_BIND2_WATER_BIT13;
}

void EtBindDefault_setBit13(void) {
    g_OpSysFlags.bindDefaultFlags |= OP_BIND2_WATER_BIT13;
}

int op_et_bindeff2_ripple_check(Chr *chr)
{
    int mapIndex = yiGetLoadedMapIndex();
    int i;
    OpCharacterStatus *status;

    i = 0;
    do {
        if (g_OpMapIndexCheckList[i] == mapIndex) {
            break;
        }
        i++;
    } while (i < OP_MAP_CHECK_COUNT);
    i = opus_get_chr_status_index(chr, 0, 0);
    if (i < 0) {
        return 0;
    }
    status = &owu_chr_status[i];
    if (status->flags & OP_BIND2_ACTIVE) {
        status->flags |= OP_BIND2_RIPPLE_OFF;
    }
    return 0;
}

void op_et_bindeff2_ripple_check_all(void)
{
    int found = 0;
    int i;

    for (i = 0; i < OP_EXTRA_HANDLES; i++) {
        if (owu_chr_status[i].chr != 0) {
            found |= op_et_bindeff2_ripple_check(owu_chr_status[i].chr);
        }
    }
    if (found) {
        OpDebugPrintf(g_OpRippleOnMsg);
    } else {
        OpDebugPrintf(g_OpRippleOffMsg);
    }
}

void op_et_chr_field_mode_save(void) {
    int i;

    for (i = 0; i < OP_EXTRA_HANDLES; i++) {
        Chr *chr = owu_chr_status[i].chr;

        if (chr != 0) {
            owu_chr_status[i].previousFieldMode = Ch_GetFieldMode(chr);
        }
    }
}

void opus_change_osu_en_by_chr_status(OpusPool *poolArg)
{
    OpusPool *pool = poolArg;
    OpCharacterRemap map;
    s16 *slot;
    int slotIndex;
    ScriptSub *sub;
    u32 characterId;

    if (opus_check_chr_status_en(&map) != 0) {
        for (slot = pool->slots.lists[0]; (slotIndex = *slot) >= 0; slot++) {
            sub = &pool->slots.subs[slotIndex];
            characterId = map.newIndex[sub->characterId];
            if (characterId >= OP_SCRIPT_NO_CHARACTER) {
                characterId = OP_SCRIPT_NO_CHARACTER;
            }
            sub->characterId = characterId;
        }
        for (slot = pool->slots.lists[1]; (slotIndex = *slot) >= 0; slot++) {
            sub = &pool->slots.subs[slotIndex];
            characterId = map.newIndex[sub->characterId];
            if (characterId >= OP_SCRIPT_NO_CHARACTER) {
                characterId = OP_SCRIPT_NO_CHARACTER;
            }
            sub->characterId = characterId;
        }
        for (slot = pool->slots.lists[2]; (slotIndex = *slot) >= 0; slot++) {
            sub = &pool->slots.subs[slotIndex];
            characterId = map.newIndex[sub->characterId];
            if (characterId >= OP_SCRIPT_NO_CHARACTER) {
                characterId = OP_SCRIPT_NO_CHARACTER;
            }
            sub->characterId = characterId;
        }
    }
}

void func_00299E60(void) {
}

u8 opus_get_resource_index(OpusPool *pool, struct Oef2Hdr *effect, int add)
{
    int i;

    if (effect == 0) {
        return OP_NO_RESOURCE;
    }
    for (i = 0; i < OP_RESOURCE_COUNT; i++) {
        if (pool->resources[i].effect == effect) {
            return i;
        }
    }
    if (!add) {
        return OP_NO_RESOURCE;
    }
    for (i = 0; i < OP_RESOURCE_COUNT; i++) {
        if (pool->resources[i].effect == 0) {
            pool->resources[i].effect = effect;
            return i;
        }
    }
    return OP_NO_RESOURCE;
}

void opus_free_resource(OpusPool *pool, struct Oef2Hdr *effect) {
    OpusResource *resource = pool->resources;
    int i;

    for (i = OP_RESOURCE_COUNT - 1; i >= 0; i--) {
        if (resource->effect == effect) {
            resource->effect = 0;
        }
        resource++;
    }
}

int opus_get_eff_status_index(int key, int resourceIndex, int add)
{
    OpCharacterStatus *status;
    u8 resource = resourceIndex;
    int i;
    int j;
    int count;
    u8 *list;

    for (i = 0; i < OP_EFFECT_STATUS_COUNT; i++) {
        if (owu_eff_status[i].key == key) {
            return i;
        }
    }
    if (add == 0) {
        return -1;
    }
    if (key == -1) {
        return 0;
    }
    for (i = 1; i < OP_EFFECT_STATUS_COUNT; i++) {
        if (owu_eff_status[i].key == -1) {
            OpEffectStatus *effectStatus = &owu_eff_status[i];
            owu_eff_status[i].resourceIndex = resource;
            owu_eff_status[i].key = key;
            owu_eff_status[i].terminationSent = 0;
            owu_eff_status[i].flags = 0;
            if (MsBattleGetStatus() != 0) {
                if (key >= 0) {
                    if ((key & OP_KEY_TYPE_MASK) == 0) {
                        int magic = MsEffectGetLastMagicNum2(key);
                        if ((u32)(magic - 0x88) < 8) {
                            list = MsGetTargetRandomList(key, &count, 0);
                        } else {
                            list = MsGetTargetList(key, &count);
                        }
                        owu_eff_status[i].targetCount = count;
                        for (j = 0; j < effectStatus->targetCount; j++) {
                            effectStatus->targets[j] = list[j];
                        }
                        effectStatus->sources[0] = MsGetEff2Chr(key);
                        effectStatus->sourceCount = 1;
                    } else {
                        status = &owu_chr_status[op_et_chr_slot(key)];
                        effectStatus->targetCount = 1;
                        effectStatus->targets[0] = status->characterIndex;
                        effectStatus->sourceCount = 1;
                        effectStatus->sources[0] = status->characterIndex;
                    }
                } else {
                    effectStatus->targetCount = 1;
                    effectStatus->targets[0] = 0;
                    effectStatus->sourceCount = 1;
                    effectStatus->sources[0] = 0;
                }
                return i;
            } else {
                status = &owu_chr_status[op_et_chr_slot(key)];
                effectStatus->targetCount = 1;
                effectStatus->targets[0] = status->characterIndex;
                effectStatus->sourceCount = 1;
                effectStatus->sources[0] = status->characterIndex;
                return i;
            }
        }
    }
    return -1;
}

int op_et_eff_index(int key) {
    int i;

    for (i = 0; i < OP_EFFECT_STATUS_COUNT; i++) {
        if (owu_eff_status[i].key == key) {
            return i;
        }
    }
    return -1;
}

void opus_free_eff_status(int key) {
    int i;

    if (key == -1) {
        return;
    }
    for (i = 0; i < OP_EFFECT_STATUS_COUNT; i++) {
        if (owu_eff_status[i].key == key) {
            owu_eff_status[i].key = -1;
            owu_eff_status[i].sub = 0;
            owu_eff_status[i].targetCount = 1;
            owu_eff_status[i].sourceCount = 1;
            owu_eff_status[i].flags = 0;
            owu_eff_status[i].targets[0] = 0;
            owu_eff_status[i].sources[0] = 0;
            owu_eff_status[i].resourceIndex = OP_NO_RESOURCE;
            owu_eff_status[i].terminationSent = 0;
        }
    }
}

void op_et_eff_init_all(void) {
    int i;

    for (i = 0; i < OP_EFFECT_STATUS_COUNT; i++) {
        owu_eff_status[i].key = -1;
        owu_eff_status[i].targetCount = 1;
        owu_eff_status[i].flags = 0;
        owu_eff_status[i].targets[0] = 0;
        owu_eff_status[i].sourceCount = 1;
        owu_eff_status[i].sources[0] = 0;
        owu_eff_status[i].resourceIndex = OP_NO_RESOURCE;
        owu_eff_status[i].terminationSent = 0;
    }
}

void opus_change_eff_status_en(void)
{
    OpCharacterRemap map;
    OpEffectStatus *status;
    int i;
    int j;

    if (opus_check_chr_status_en(&map) != 0) {
        status = owu_eff_status;
        for (i = 0; i < OP_EFFECT_STATUS_COUNT; status++, i++) {
            if (status->key != 0xFFFFFFFF) {
                for (j = 0; j < status->targetCount; j++) {
                    status->targets[j] = map.newIndex[status->targets[j]];
                }
                for (j = 0; j < status->sourceCount; j++) {
                    status->sources[j] = map.newIndex[status->sources[j]];
                }
            }
        }
    }
}

void opus_chr_handles_reset(void)
{
    int i;

    /* The original disposal loop scans 16 slots beyond the handle table. */
    for (i = OP_BATTLE_HANDLES; i < 0x100; i++) {
        if (owu_chr_hd[i] != 0) {
            Ch_Dispose((Chr *)owu_chr_hd[i]);
        }
    }
    for (i = 0; i < OP_BATTLE_HANDLES; i++) {
        owu_chr_hd[i] = 0;
    }
    if (MsBattleGetStatus() != 0) {
        for (i = 0; i < OP_BATTLE_HANDLES; i++) {
            owu_chr_hd[i] = (sptr)MsGetChrHandle(i);
        }
    }
}

void opus_chr_handles_clear(void) {
    int i;

    for (i = OP_CHARACTER_COUNT - 1; i >= 0; i--) {
        owu_chr_hd[i] = 0;
    }
}

u16 *opu_end_all(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub;

    th->listCursor = 0;
    sub = th->sub;
    th->slotIndex = 0;
    opusClearTasks(sub);
    th->yieldTicks = 1;
    opus_end_all_sub(sub->effectIndex);
    return 0;
}

extern char g_OpuEndAllErrMsg[];
extern char g_OpuEndAllOvlTerminateFmt[];

/* Clear the overlay's three run lists and draw list, then notify battle
 * of the terminated effect. A negative index searches by slot address. */
void opus_end_all_sub(int effectIndex)
{
    OpusPool *pool = g_OpusPools[OP_POOL_OVERLAY];
    OpEffectStatus *status;
    uptr slotAddress;

    if (pool != 0) {
        u32 quadCount = pool->slots.count;
        long i = 0;
#ifdef FFX_TARGET_JP
        register u_long128 ones EE_ONLY(__asm__("$10")) = -1; /* DEBT(REG): without t2 the fill value takes t1 */
#else
        register u_long128 ones __asm__("$11") = -1; /* DEBT(REG): otherwise the fill value takes t2 from i */
#endif
        __asm__("" : : "r"(ones)); /* DEBT(ORDER): keep fill initialization ahead of the empty-list test */
        quadCount /= sizeof(u_long128) / sizeof(s16);
        if (i < quadCount) {
            u8 *list0 = (u8 *)pool->slots.lists[0];
            u8 *list1 = (u8 *)pool->slots.lists[1];
            u8 *list2 = (u8 *)pool->slots.lists[2];
            u8 *drawList = (u8 *)pool->slots.draw_list;

            do {
                OP_FILL4(ones, list0, list1, list2, drawList);
                i++;
            } while (i < quadCount);
        }
    }
    if (effectIndex >= 0) {
        status = &owu_eff_status[effectIndex];
        slotAddress = (uptr)status->sub;
    } else {
        long j;
        status = owu_eff_status;
        for (j = 0; j < OP_EFFECT_STATUS_COUNT; j++, status++) {
            if (status->key != 0) {
                slotAddress = (uptr)status->sub;
                if (slotAddress >= BATTLE_EFFECT_OVERLAY_ADDR) {
                    goto found; /* DEBT(GOTO): search hit: skip the not-found error report */
                }
            }
        }
        OpDebugPrintf(g_OpuEndAllErrMsg);
        return;
    }
found:
    if (slotAddress >= BATTLE_EFFECT_OVERLAY_ADDR && slotAddress <= OP_OVERLAY_SLOT_LIMIT) {
        int key = status->key;
        opus_free_eff_status(key);
        OpDebugPrintf(g_OpuEndAllOvlTerminateFmt, key, status);
        MsEffectTerminate(key);
    }
}


extern char g_OpEtAstatusChangeFmt[];

/* MsGetColorStatus also reports Haste and Slow. The status script only
 * receives these four bits and has a separate entry point for Stone. */
enum {
    COLOR_ZOMBIE = 1, COLOR_STONE = 2, COLOR_BERSERK = 4, COLOR_CURSE = 0x20,
    TINT_BERSERK = 1, TINT_ZOMBIE = 2, TINT_CURSE = 4, TINT_STONE = 8,
    TINT_MASK = TINT_BERSERK | TINT_ZOMBIE | TINT_CURSE | TINT_STONE
};

void op_et_astatus_effect_change(Chr *chr, int colorStatus)
{
    int index = opus_get_chr_status_index(chr, 0, 0);
    int key;
    int effectIndex;
    ScriptSub *sub;
    u16 bits;
    s16 *entry;

    if (index >= 0) {
        OpCharacterStatus *status = &owu_chr_status[index];

        key = index + OP_STATUS_BASE;
        OpDebugPrintf(g_OpEtAstatusChangeFmt, status->key, chr, colorStatus);
        effectIndex = opus_get_eff_status_index(key, 0, 0);
        if (effectIndex <= 0) {
            opu_et_unit(g_OpusHandlePool.cur, 0, OP_STATUS_ENTRY, key);
            sub = g_OpuCurrentScriptSub;
        } else {
            OpEffectStatus *effect = &owu_eff_status[effectIndex];
            sub = effect->sub;
        }
        bits = (colorStatus & COLOR_ZOMBIE) << 1;
        if (colorStatus & COLOR_BERSERK) {
            bits |= TINT_BERSERK;
        }
        if (colorStatus & COLOR_CURSE) {
            bits |= TINT_CURSE;
        }
        if (colorStatus & COLOR_STONE) {
            bits |= TINT_STONE;
        }
        entry = op_oef2_obj_a_get(g_OpusHandlePool.cur, 0, OP_STATUS_ENTRY);
        if (!(bits & TINT_STONE)) {
            if (!(sub->flags.events & TINT_MASK)) {
                OPUS_RESET_TASKS(sub);
                sub->tasks[0] = OPUS_HALFWORDS_AT(entry, *entry);
            }
        } else {
            if (!(sub->flags.events & TINT_STONE)) {
                entry++;
                OPUS_RESET_TASKS(sub);
                sub->tasks[0] = OPUS_HALFWORDS_AT(entry, *entry);
            }
        }
        sub->flags.events = bits;
    }
}

void op_et_astatus_effect_off(Chr *chr)
{
    int index = opus_get_chr_status_index(chr, 0, 0);
    OpCharacterStatus *status;
    int inBattle;

    if (index < 0) {
        return;
    }
    status = &owu_chr_status[index];
    OpDebugPrintf(&g_OpEtAstatusChangeOffFmt, status->key, chr);
    opu_et_unit_free_by_id(index + OP_STATUS_BASE);
    inBattle = MsBattleChrStart() != 0;
    status->primaryRgba = 0x80808080;
    status->secondaryRgba = 0x80808080;
    opus_chara_rgba_set(chr, 0x80808080, inBattle);
    opus_chara_status_rgb_set(chr, inBattle);
    if (status->statusFlags & OP_STATUS_STONE) {
        status->statusFlags &= ~OP_STATUS_STONE;
        Ch_ClutDispose(status->chr);
    }
    status->statusFlags = 0;
}

void op_et_astatus_effect_off_all(void) {
    int i;

    for (i = 0; i < OP_CHARACTER_COUNT; i++) {
        if (owu_chr_status[i].chr != 0) {
            op_et_astatus_effect_off(owu_chr_status[i].chr);
        }
    }
}

int op_get_chr_status_stone(Chr *chr) {
    int index = opus_get_chr_status_index(chr, 0, 0);

    return owu_chr_status[index].statusFlags & OP_STATUS_STONE;
}

void op_et_sword_attribute_origin_off(void *unused) {
    g_OpSysFlags.conditionFlags |= OP_SWORD_ATTRIBUTE_ORIGIN_OFF;
}

void op_et_sword_attribute_origin_on(void) {
    g_OpSysFlags.conditionFlags &= ~OP_SWORD_ATTRIBUTE_ORIGIN_OFF;
}

void op_et_notice3_origin_off(void) {
    g_OpSysFlags.conditionFlags |= OP_NOTICE3_ORIGIN_OFF;
}

void op_et_notice3_origin_on(void) {
    g_OpSysFlags.conditionFlags &= ~OP_NOTICE3_ORIGIN_OFF;
}

#ifndef FFX_PARTIAL_EE
/* The effect loader records the last key on each successful path. */
int g_OpEtEffLastKey PAL_DATA("op_last_key") = -1;

/* The map-index scan visits all 18 slots, including the second 38. */
int g_OpMapIndexCheckList[OP_MAP_CHECK_COUNT] PAL_DATA("op_map_checks") = {
    30, 32, 33, 38, 50, 65, 66, 38, 106, 226, 254, 313, 322, 334, 350, 410, 491, 492
};
#endif

#ifndef FFX_PARTIAL_EE
/* The character scans cover both the battle and extra handles. The
 * effect loop in opu_unit_free_by_oef2 has its own independent slot bound. */
OpCharacterStatus owu_chr_status[OP_CHARACTER_COUNT] PAL_DATA("op_chr_status") = { 0 };
OpEffectStatus owu_eff_status[OP_EFFECT_STATUS_COUNT] PAL_DATA("op_eff_status") = { 0 };
sptr owu_chr_hd[OP_CHARACTER_COUNT] PAL_DATA("op_chr_handles") = { 0 };
u8 owu_chr_drawoff_back[OP_CHARACTER_COUNT] PAL_DATA("op_hide_back") = { 0 };
u8 owu_chr_drawoff[OP_CHARACTER_COUNT] PAL_DATA("op_hide") = { 0 };

/* opu_init and the effect entry path store just one pointer here. */
ScriptSub *g_OpuCurrentScriptSub PAL_DATA("op_current_sub") = 0;
#endif

#ifndef FFX_PARTIAL_EE
/* opu_init installs the resident pool at index 0 and the overlay pool at
 * index 1. The latter is also addressed by name from the effect files. */
ScriptThread *g_OpActiveThread PAL_DATA("op_active_thread") = 0;
OpusPool *g_OpusPools[2] PAL_DATA("op_pool_pointers") = { 0 };
#endif
