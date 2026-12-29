/* tu_315 0x294cd8-0x2967e8: medium; ~opus (config/tu_map.tsv) */
/* Interpreter of the effect scripts (opus). The main loop walks one execution list of a pool, runs every task of each
 * script slot up to its next wait through the command table, and then moves the slot by its velocity; op_effect_run.c
 * calls it for lists 0, 1 and 2. The file also has the flow, wait and float commands, the functions that start, stop
 * and find slots, and lookups of monster and weapon effect files and character sizes. */
#include "common.h"
#include "ffx/op_debug.h"
#include "ffx/opus_operand.h"
#include "ffx/opus_commands.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_light.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_work_ext.h"
#include "ffx/op_sif_ext.h"
#include "op_vu0.h"

#include "vu0.h"

extern float g_OpCameraMatrix[];
extern float g_OpScreenMatrix[];

#ifndef FFX_PARTIAL_EE
/* The full PAL link owns the resident dispatch tables. The regional links
 * supply their own callback slices. Unassigned opcode slots are null. */
OpusCommandHandler g_OpusCommandHandlerTable[256] = {
    [0x00] = opu_end,
    [0x01] = opu_end_all,
    [0x02] = opu_jump,
    [0x03] = opu_call,
    [0x04] = opu_ret,
    [0x05] = opu_f,
    [0x09] = opu_wait,
    [0x0A] = opu_v, [0x0B] = opu_v, [0x0C] = opu_v,
    [0x0D] = opu_v, [0x0E] = opu_v, [0x0F] = opu_v,
    [0x12] = opu_vran, [0x13] = opu_vran, [0x14] = opu_vran,
    [0x15] = opu_vran, [0x16] = opu_vran, [0x17] = opu_vran,
    [0x1A] = opu_matrix_chara,
    [0x1D] = opu_end_no,
    [0x1E] = opu_sloop,
    [0x1F] = opu_jloop,
    [0x21] = opu_mem,
    [0x22] = opu_damage,
    [0x23] = opu_alpha,
    [0x24] = ope_anm,
    [0x25] = ope_anm,
    [0x26] = opu_task,
    [0x27] = opu_tc_load,
    [0x28] = opu_clut_load,
    [0x29] = opu_texture_load,
    [0x2A] = opu_task_off,
    [0x2B] = opu_se,
    [0x2E] = opu_fu,
    [0x2F] = opu_f0,
    [0x32] = opu_unit,
    [0x33] = opu_no,
    [0x35] = opu_death,
    [0x36] = opu_v_u2,
    [0x37] = opu_vzero,
    [0x38] = opu_rgba_en,
    [0x39] = opu_camera,
    [0x3A] = ope_dbg_draw,
    [0x3C] = ope_md,
    [0x3D] = opu_dbg,
    [0x3E] = opu_fc,
    [0x3F] = opu_motion,
    [0x40] = opu_rgba,
    [0x41] = opu_motion_etc,
    [0x44] = ope_draw,
    [0x48] = opu_v_en_move,
    [0x4A] = ope_anm_sippo,
    [0x4D] = ope_flash,
    [0x4E] = opu_mimic,
    [0x4F] = opu_sys,
    [0x51] = opu_otz,
    [0x52] = opu_et_etc,
    [0x53] = opu_mfifo,
    [0x54] = opu_mdmap,
    [0x55] = opu_et_eff,
    [0x56] = opu_damage_motion,
    [0x57] = opu_nop,
    [0x5A] = ope_fin,
    [0x5C] = opu_signal,
    [0x5D] = opu_unit_en,
    [0x5F] = opu_v_en,
    [0x61] = opu_v_get,
    [0x63] = opu_length,
    [0x64] = opu_en_lock,
    [0x67] = opu_local_etc,
    [0x68] = opu_local_link,
    [0x6B] = opu_anm_etc,
    [0x6C] = opu_vibration,
    [0x6D] = opu_astatus,
    [0x6E] = opu_r_etc,
    [0x6F] = opu_md_etc,
    [0x70] = opu_level,
    [0x71] = opu_v_2d,
    [0x72] = opu_r_en,
    [0x73] = opu_s_div,
    [0x7D] = opu_unit_max,
    [0x7E] = opu_et_no,
    [0x7F] = opu_et_end,
    [0x80] = opu_unit_etc,
    [0x81] = opu_v_scale,
    [0x82] = opu_mdc_break,
    [0x83] = opu_unit_ex,
    [0x84] = opu_encount,
    [0x85] = opu_weapon_etc,
    [0x86] = opu_spl,
    [0x88] = opu_etc,
    [0x89] = opu_mdc,
    [0x8A] = opu_matrix_etc,
    [0x8C] = opu_v_etc,
    [0x8E] = opu_ground,
    [0x8F] = ope_anmm,
    [0x90] = opu_rgba_map,
    [0x92] = opu_v_lerp,
    [0x96] = ope_blur,
    [0x97] = opu_en_on,
    [0x98] = opu_v_en_bone,
    [0x99] = opu_v_en_bone,
    [0x9C] = opu_float_move,
    [0xA1] = opu_jump_etc,
    [0xA2] = opu_jump_etc2,
    [0xA4] = opu_float_cmp,
    [0xA8] = opu_ffxlight,
    [0xA9] = opu_gw,
    [0xAA] = opu_matrix_bone,
    [0xAB] = opu_gs_etc,
    [0xAC] = opu_vran_etc,
    [0xAD] = opu_gw,
    [0xAF] = opu_gw_etc,
    [0xB0] = opu_wait_cond,
    [0xC0] = opu_ffx,
    [0xC9] = opu_en_etc,
    [0xCA] = opu_r_u,
    [0xD2] = opu_v_rev,
    [0xD3] = opu_situation,
    [0xD4] = opu_bind2,
    [0xD5] = opu_et_ovl,
    [0xD6] = opu_vr, [0xD7] = opu_vr, [0xD8] = opu_vr,
    [0xD9] = opu_vr, [0xDA] = opu_vr, [0xDB] = opu_vr,
    [0xDC] = opu_part_init,
    [0xDD] = opu_part_run,
    [0xDE] = opu_part_kill,
    [0xDF] = opu_file,
    [0xE0] = opu_v_256,
    /* The original empty stub leaves the EE return register untouched. */
    [0xE1] = (OpusCommandHandler)opu_vran_256,
    [0xF2] = opu_fin_type,
    [0xFE] = opu_dvd,
    [0xFF] = opu_world
};

/* Motion dispatch ignores the returned PC. Only the spline has a void prototype. */
OpusUpdateHandler jtbl_00373518[12] = {
    [0] = (OpusUpdateHandler)opf_normal,
    [3] = (OpusUpdateHandler)opf_cir,
    [4] = (OpusUpdateHandler)opf_sph,
    [5] = (OpusUpdateHandler)opf_cir_y,
    [6] = (OpusUpdateHandler)opf_rel,
    [7] = (OpusUpdateHandler)opf_cir2,
    [8] = (OpusUpdateHandler)opf_cir_gw,
    [9] = (OpusUpdateHandler)opf_cirz_gw,
    [10] = opf_spl_gw,
    [11] = (OpusUpdateHandler)opf_rel2
};
#endif

/* 4x4 matrix copy with the scratch registers $2..$5: the original keeps both addresses out of them. */
#if VU0_ASM
#define OPUS_COPY_MATRIX(d, s) \
    __asm__ volatile("lq $2, 0x00(%1)\n\tlq $3, 0x10(%1)\n\tlq $4, 0x20(%1)\n\tlq $5, 0x30(%1)\n\t" \
                     "sq $2, 0x00(%0)\n\tsq $3, 0x10(%0)\n\tsq $4, 0x20(%0)\n\tsq $5, 0x30(%0)" \
                     : : "r"(d), "r"(s) : "$2", "$3", "$4", "$5", "memory")
#else
#define OPUS_COPY_MATRIX(d, s) memcpy(d, s, 0x40)
#endif

/* Life of a unit. A unit is one of the 0x100-byte slots of a pool (ScriptSub).
 * Start: opu_init and opu_et_unit (op_effect.c) start the first unit of an effect, opu_unit and its relatives
 *   (opu_unit.c) one that belongs to the running unit. opus_prog_on takes a free slot, opus_osu_init clears it,
 *   opus_osu_copy copies the vectors and the effect of the parent, and task 0 gets the PC of the script. Slot 0 holds the
 *   first unit of the pool; the search functions return it for "no such unit".
 * Lists: the slot number stands in one of three execution lists, which run at different points of a frame: 0 in
 *   op_effect_run_before, 1 in op_effect_run_after, 2 in opu_run_battle_host. A unit that shows something also stands in
 *   the draw list, for opp_main. Every list ends with -1. New numbers go to the end, removed ones leave no gap.
 * Serials: a unit is known to scripts by its serial, which counts only within one effect file (resourceIndex). Those below
 *   0x8000 are chosen when the unit starts, the pool counts from 0x8000 on for the others. opus_no_get has the rules.
 * Tasks: a unit has up to four PCs, each with its own wait counter. Task 0 is the unit: opu_end in it ends all four and
 *   frees the slot, in another task it ends only that task.
 * A tick (opu_main_host): a task whose wait counter is not 0 only counts down. Otherwise it runs commands until one of
 *   them sets yieldTicks to n; it goes on n ticks later. Between the two passes over the list each unit is moved: velocity
 *   += acceleration, params += velocity, pos = params[1] / 16, then the update function of its updateSelector. In a pause
 *   the first pass and the integration stop, the tasks of the second pass go on.
 * End: opus_prog_off takes the number out of its execution list, stops the tasks and frees the work buffer, opus_draw_off
 *   takes it out of the draw list. A slot with an empty task 0 is free. */

/* Runs the unit under the cursor of the active list and calls itself for the next one, until the second walk is over.
 * The labels inner, skip and op_loop are at 4 mod 8 (0x294EBC, 0x294F2C, 0x295034): no loop of the compiler starts there,
 * and real loops move the table addresses into saved registers. A step that calls itself for the next task gives the same
 * code, but not together with this one; for the next command it does not. */
static inline void opus_run_list(ScriptThread *th, OpusPool *original)
{
    ScriptSub *sub;
    u16 *pc;
    s32 slot;
    u8 *waitTicks;
    u8 value; /* wait or yield ticks, a flag of the slot, or its update selector */

    slot = th->activeList[th->listCursor];
    if (slot == -1) {
        if (th->secondPass) {
            return;
        }
        th->secondPass = -1;
        th->listCursor = 0;
    } else {
        th->slotIndex = slot;
        sub = &th->pool.slots.subs[slot];
        th->taskIndex = 0;
        th->sub = sub;
    inner:
        if (th->skipFirstPass == 0 || th->secondPass) {
            pc = sub->tasks[th->taskIndex];
            if (pc != 0) {
                if (!th->secondPass) {
                    if ((sptr)pc <= 0 || th->updatesPaused != 0) {
                        goto skip; /* DEBT(GOTO): preserve ee-gcc CFG */
                    }
                } else {
                    if ((sptr)pc >= 0) {
                        goto skip; /* DEBT(GOTO): preserve ee-gcc CFG */
                    }
                    pc = (u16 *)((uptr)pc & ~OPUS_PC_SECOND_PASS);
                }
                goto run; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        skip:
            th->taskIndex++;
            if (th->taskIndex < OPUS_TASK_COUNT) {
                goto inner; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
        if (!th->secondPass) {
            /* DEBT(REG): the original is one asm block with branches and the scratch registers $2..$4 from the first
             * flag test to the stored positions, see the three registers and two barriers here. */
            register OpusParameterVector *params __asm__("$7");
            register u8 *mode __asm__("$5"); /* DEBT(REG): address operand of the same block */

            params = sub->params;
            mode = &sub->flags.mode;
            /* DEBT(ORDER): the block takes the address, the compiler would fold it into the load */
            __asm__ volatile("" : "+r"(mode));
            {
                u32 flags = *mode;
                register u32 scale __asm__("$2") = 0x3D800000; /* 1.0f / 16.0f; DEBT(REG): scratch register of the block */
                u32 skipIntegration;

                OPUS_MOTION_LOAD_POSITION(params);
                skipIntegration = flags & OPUS_SKIP_INTEGRATION;
                OPUS_MOTION_SET_SCALE(scale);
                if (skipIntegration == 0) {
                    u32 paused = (u16)th->updatesPaused;

                    OPUS_MOTION_LOAD_VELOCITY(params);
                    if (paused == 0) {
                        OPUS_MOTION_INTEGRATE(params);
                    }
                }
            }
            /* DEBT(ORDER): keeps the compiler from pulling the next load into the delay slots of the branches above */
            __asm__("");
            value = sub->flags.mode;
            value &= OPUS_SKIP_POSITION_UPDATE;
            if (value == 0) {
                OPUS_MOTION_STORE_POS(params);
                value |= sub->updateSelector; /* value is 0 here; the original has the OR */
                if (value != 0) {
                    jtbl_00373518[sub->updateSelector](th, pc);
                }
            }
        }
        th->listCursor++;
    }
    opus_run_list(th, original);
    return;

run:
    waitTicks = sub->waitTicks;
    value = waitTicks[th->taskIndex];
    if (value != 0) {
        waitTicks[th->taskIndex] = value - 1;
    } else {
    op_loop:
        {
            s16 opcode = *pc;

            th->flags = opcode;
            if (opcode & 0x100) { /* a command of the overlay */
                pc = original->callbacks->commands[opcode & 0xFF](th, pc);
            } else {
                pc = g_OpusCommandHandlerTable[opcode & 0xFF](th, pc);
            }
        }
        if (th->yieldTicks == 0) {
            goto op_loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        value = th->yieldTicks;
        value--;
        waitTicks[th->taskIndex] += value;
        th->yieldTicks = 0;
        if (pc != 0 && th->secondPass) {
            pc = (u16 *)((uptr)pc | OPUS_PC_SECOND_PASS);
        }
        sub->tasks[th->taskIndex] = pc;
    }
    goto skip; /* DEBT(GOTO): preserve ee-gcc CFG */
}

/* Runs one slot list of a pool for one tick, on a copy of the pool in the scratchpad. The list is walked twice: first the
 * tasks with a plain PC and the motion of every slot, then the tasks whose PC has OPUS_PC_SECOND_PASS. */
void opu_main_host(int poolIndex_, int list_)
{
    u16 poolIndex = poolIndex_;
    u8 list = list_;
    ScriptThread *th = op_spr_alloc(OPUS_THREAD_SIZE);
    OpusPool *original;
    OpusPool *pool;

    g_OpActiveThread = th;
    original = g_OpusPools[poolIndex]; /* the original of the copy in th->pool */
    OPUS_COPY_MATRIX(th->localMatrix, g_OpCameraMatrix);
    OPUS_COPY_MATRIX(th->screenMatrix, g_OpScreenMatrix);
    pool = &th->pool;
    OPUS_POOL_COPY(pool, original);
    MMI_SQ_ZERO(0, &th->yieldTicks);
    th->listIndex = list;
    th->activeList = th->pool.slots.lists[list];
    if (MsBattleChrStart()) {
        th->inBattle = 1;
    }
    if (Sg_GetCurExecFrames() == 0 || (g_OpRuntimeState.pauseMasks[0] & g_OpRuntimeState.pauseMasks[1])) {
        th->updatesPaused = 1;
        th->skipFirstPass = -1;
    } else {
        th->updatesPaused = 0;
    }
    opus_run_list(th, original);
    OPUS_POOL_COPY(original, pool);
    g_OpActiveThread = 0;
    op_spr_free(OPUS_THREAD_SIZE);
}

/* The types of an effect key, in its top four bits. DEBT(NAME): from the messages of opu_et_end. */
#define EFFECT_KEY_TYPE 0xF0000000
#define EFFECT_KEY_WEAPON 0x30000000
#define EFFECT_KEY_BIND 0x40000000
#define EFFECT_KEY_BIND2 0x50000000

/* Ends the task, with task 0 the whole unit. The first unit of a bind effect stays: it stops its tasks and comes back
 * to this command every 120 ticks. */
u16 *opu_end(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    OpEffectStatus *status;

    if (th->taskIndex == 0) {
        opusClearTasks(sub);
        status = &owu_eff_status[sub->effectIndex];
        if (status->sub == sub && (status->key & EFFECT_KEY_TYPE) == EFFECT_KEY_BIND) {
            th->yieldTicks = 120;
            return pc;
        }
        opus_prog_off(&th->pool, th->slotIndex);
        opus_draw_off(&th->pool.slots, th->slotIndex);
        if (g_OpDebugMode) {
            func_2069EB8(th->slotIndex);
        }
        th->listCursor--;
    }
    th->yieldTicks = 1;
    return 0;
}

/* Tells the battle, once, that the effect of the unit is over, and ends the unit; with a value in the top four bits of the
 * opcode the unit goes on. */
u16 *opu_et_end(ScriptThread *th, u16 *pc)
{
    OpEffectStatus *status = &owu_eff_status[th->sub->effectIndex];
    int key = status->key;
    int type;

    if (key >= 0 && status->terminationSent == 0) {
        type = key & EFFECT_KEY_TYPE;
        if (type == 0) {
            status->terminationSent = 1;
            OpDebugPrintf(g_OpuEtEndEffectTerminateFmt, key);
            MsEffectTerminate(key);
        } else {
            if (type == EFFECT_KEY_BIND) {
                OpDebugPrintf(g_OpuEtEndBindTerminateFmt, key);
            }
            if (type == EFFECT_KEY_BIND2) {
                OpDebugPrintf(g_OpuEtEndBind2TerminateFmt, key);
            }
            if (type == EFFECT_KEY_WEAPON) {
                OpDebugPrintf(g_OpuEtEndWeaponTerminateFmt, key);
            }
        }
    }
    if (((s16)th->flags & 0xF000) != 0) {
        return pc + 2;
    }
    opus_free_eff_status(key);
    return opu_end(th, pc);
}

/* Waits until another unit is gone, then ends. */
u16 *opu_end_no(ScriptThread *th, u16 *pc)
{
    OpusPool *pool = &th->pool;

    if (opus_no_get(pool, th->sub, (s16)pc[1]) == pool->slots.subs) {
        return opu_end(th, pc);
    }
    th->yieldTicks = 1;
    return pc;
}

u16 *opu_wait(ScriptThread *th, u16 *pc) {
    th->yieldTicks = th->flags >> 9;
    return pc + 1;
}

/* Waits for a time that is random, by the number of the target or from a float slot, or for an event. */
u16 *opu_wait_cond(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;

    switch ((s16)th->flags & 0xF000) {
    case 0:
        th->yieldTicks = op_irandom_p((s16)pc[1]);
        pc += 2;
        break;
    case 0x1000:
        th->yieldTicks = (s16)pc[1] * opus_en_index(sub);
        pc += 2;
        break;
    case 0x2000:
        th->yieldTicks = *OPUS_FLOAT_AT(sub, (s16)pc[1]);
        pc += 2;
        break;
    case 0x3000: /* until the character has a status record */
        if (opus_get_chr_status_index_by_chrno((s16)pc[1]) < 0) {
            th->yieldTicks = 1;
        } else {
            pc += 2;
        }
        break;
    case 0x8000: /* until the unit is gone */
        if (opus_no_get(&th->pool, sub, (s16)pc[1]) == th->pool.slots.subs) {
            pc += 2;
        } else {
            th->yieldTicks = 1;
        }
        break;
    case 0x9000:
        if (g_OpEventEffect) {
            pc += 1;
        } else {
            th->yieldTicks = 1;
        }
        break;
    }
    return pc;
}

/* Copy, swap or negate float slots. Except in the immediate form, one halfword packs the byte offsets of both slots.
 * 0x400: the number of another unit follows the opcode. 0x200: run the update function of the unit afterwards. */
u16 *opu_float_move(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ScriptSub *target;
    u16 flags = th->flags;
    s16 packed;
    s16 immediate;
    u8 high;
    u8 low;
    float *src;
    float *dst;
    float value;

    if (flags & 0x400) {
        target = opus_no_get(&th->pool, sub, (s16)pc[1]);
        pc += 1;
        flags = th->flags;
    } else {
        target = sub;
    }
    packed = pc[1];
    immediate = pc[2];
    switch (flags & 0xF000) {
    case 0x0000: /* slot = immediate */
        value = (float)immediate;
        *OPUS_FLOAT_AT(target, packed) = value;
        pc += 3;
        break;
    case 0x1000: /* copy within the unit */
        high = packed >> 8;
        low = packed;
        *OPUS_FLOAT_AT(target, low) = *OPUS_FLOAT_AT(target, high);
        pc += 2;
        break;
    case 0x2000: /* swap within the unit */
        high = packed >> 8;
        low = packed;
        src = OPUS_FLOAT_AT(target, high);
        dst = OPUS_FLOAT_AT(target, low);
        value = *dst;
        *dst = *src;
        *src = value;
        pc += 2;
        break;
    case 0x3000: /* copy from the other unit */
        high = packed >> 8;
        low = packed;
        *OPUS_FLOAT_AT(sub, low) = *OPUS_FLOAT_AT(target, high);
        pc += 2;
        break;
    case 0x4000: /* copy to the other unit */
        low = packed;
        high = packed >> 8;
        dst = OPUS_FLOAT_AT(target, high);
        *dst = *OPUS_FLOAT_AT(sub, low);
        pc += 2;
        break;
    case 0x5000: /* to the other unit, same slot, negated */
        low = packed;
        dst = OPUS_FLOAT_AT(target, low);
        *dst = -*OPUS_FLOAT_AT(sub, low);
        pc += 2;
        break;
    }
    if (flags & 0x200) {
        jtbl_00373518[target->updateSelector](th, pc);
    }
    return pc;
}

/* Arithmetic on two float slots, or on a slot and an immediate; the result goes to a slot.
 * 0x800: two slots. 0x400: the number of another unit follows the opcode; opcode 0xA9 works on that unit alone, 0xAD reads
 * from it and writes to its own. 0x200: run the update function afterwards. */
u16 *opu_gw(ScriptThread *th, u16 *pc)
{
    u16 flags = th->flags;
    u8 *operands;
    int resultOffset;
    int operandOffset;
    ScriptSub *src;
    ScriptSub *dst;
    float left;
    float right;
    float *result;

    if (flags & 0x400) {
        src = opus_no_get(&th->pool, th->sub, (s16)pc[1]);
        flags = th->flags;
        if ((flags & 0xFF) == 0xA9) {
            dst = src;
        } else {
            dst = th->sub;
        }
        pc += 1;
    } else {
        dst = th->sub;
        src = dst;
    }
    operands = (u8 *)pc;
    if (flags & 0x800) {
        resultOffset = operands[2];
        operandOffset = operands[3];
        left = *OPUS_FLOAT_AT(dst, operandOffset);
        right = *OPUS_FLOAT_AT(src, operands[4]);
        result = OPUS_FLOAT_AT(dst, resultOffset);
    } else {
        right = (float)(s16)pc[1];
        resultOffset = operands[4];
        operandOffset = operands[5];
        left = *OPUS_FLOAT_AT(src, operandOffset);
        result = OPUS_FLOAT_AT(dst, resultOffset);
    }
    switch (flags & 0xF000) {
    case 0x0000:
        *result = left + right;
        break;
    case 0x1000:
        *result = left - right;
        break;
    case 0x2000:
        *result = left * right;
        break;
    case 0x3000:
        if (right == 0.0f) {
            *result = 0.0f;
        } else {
            *result = left / right;
        }
        break;
    }
    pc += 3;
    if (flags & 0x200) {
        jtbl_00373518[dst->updateSelector](th, pc);
    }
    return pc;
}

/* An empty statement between equal returns: without it the compiler joins them into one, which the original does not do.
 * One jump to a common return at the end (goto) gives the same code. */
#define OPUS_SEPARATE_RETURN() __asm__("")

/* Compares two float slots, or a slot and an immediate. The result decides between the next instruction and a jump by
 * the offset in the second halfword, which counts from the start of the instruction. */
u16 *opu_float_cmp(ScriptThread *th, u16 *pc)
{
    int flags = th->flags;
    u16 *start = pc;
    ScriptSub *sub;
    int step; /* length of the instruction without the slot number, in bytes */
    float left;
    float right;

    if (flags & 0x400) {
        s16 no = pc[2];

        pc += 1;
        sub = opus_no_get(&th->pool, th->sub, no);
        flags = th->flags;
    } else {
        sub = th->sub;
    }
    if (flags & 0x800) {
        step = 6;
        left = *OPUS_FLOAT_AT(sub, ((u8 *)pc)[4]);
        right = *OPUS_FLOAT_AT(sub, ((u8 *)pc)[5]);
    } else {
        step = 8;
        right = (float)(s16)pc[3];
        left = *OPUS_FLOAT_AT(sub, pc[2]);
    }
    switch (flags & 0xF000) {
    case 0x0000:
        if (left != right) {
            break;
        }
        return (u16 *)((u8 *)pc + step);
    case 0x1000:
        if (left == right) {
            break;
        }
        OPUS_SEPARATE_RETURN(); /* DEBT(ORDER): keeps this return apart from the other cases */
        return (u16 *)((u8 *)pc + step);
    case 0x2000:
        if (left <= right) {
            break;
        }
        OPUS_SEPARATE_RETURN(); /* DEBT(ORDER): keeps this return apart from the other cases */
        return (u16 *)((u8 *)pc + step);
    case 0x3000:
        if (left < right) {
            break;
        }
        OPUS_SEPARATE_RETURN(); /* DEBT(ORDER): keeps this return apart from the other cases */
        return (u16 *)((u8 *)pc + step);
    case 0x4000:
        if (left >= right) {
            break;
        }
        OPUS_SEPARATE_RETURN(); /* DEBT(ORDER): keeps this return apart from the other cases */
        return (u16 *)((u8 *)pc + step);
    case 0x5000:
        if (left > right) {
            break;
        }
        return (u16 *)((u8 *)pc + step);
    }
    {
        int moved = flags & 0x400;

        if (flags & 0x200) {
            th->yieldTicks = 1;
            if (moved) {
                return pc - 1;
            }
            return pc;
        }
    }
    pc = (u16 *)((u8 *)start + (s16)start[1]);
    return pc;
}

int MsGetDamageInfo(int effectKey, int characterId, int *outA, int *outB, int *outC);

u16 *opu_gw_etc(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    s32 op = (s16)th->flags & 0xF000;
    OpEffectStatus *status = &owu_eff_status[sub->effectIndex];
    s32 offset = ((u8 *)pc)[2];
    float *destination = OPUS_FLOAT_AT(sub, offset);
    s32 result;
    float value;
    float lower;
    float range; /* 0x1000: the random range; 0x4000: the upper bound */

    switch (op) {
    case 0x0000: {
        offset = status->targetCount;
        pc += 2;
        *destination = (float)offset;
        break;
    }
    case 0x1000: {
        range = (float)(s16)pc[2];
        pc += 3;
        *destination += op_random(range * 0.00390625f);
        break;
    }
    case 0x2000:
    case 0x3000:
        if (op == 0x2000) {
            result = MsGetDamageInfo(status->key, sub->characterId, 0, 0, 0);
            pc += 2;
        } else {
            u8 *choices = (u8 *)pc + (s16)pc[2];
            s16 count = *(s16 *)choices;
            s16 index = op_irandom_p(count);
            if (index >= count) {
                index = count - 1;
            }
            pc += 3;
            choices += (index + 1) * 2;
            result = *(s16 *)choices;
        }
        *destination = (float)result;
        break;
    case 0x4000:
        value = *destination;
        lower = (s16)pc[2];
        range = (s16)pc[3];
        if (value < lower) {
            value = lower;
        }
        if (value > range) {
            value = range;
        }
        *destination = value;
        pc += 4;
        break;
    }
    return pc;
}

/* Marks the first count slots of a pool as free. */
void opus_osu_init_group(u16 kind, u16 count) {
    ScriptSub *subs = g_OpusPools[kind]->slots.subs;
    int i;

    for (i = 0; i < count; i++) {
        opusClearTasks(&subs[i]);
    }
}

/* Clears a slot. The quadword stores take $zero itself, an instruction that gcc never writes (docs/ASM_POLICY.md, sq-zero). */
int opus_osu_init(ScriptSub *sub) {
    OPUS_SLOT_CLEAR(sub);
    sub->data.draw.color.word = 0x80808080;
    NO_RESULT;
}

/* What a new unit takes from the unit that starts it.
 * DEBT(CAST): copy each vector and its fourth component with a single quadword load and store. */
void opus_osu_copy(OpusPool *pool, ScriptSub *sub, ScriptSub *parent)
{
    OPUS_PARAM_QUAD(sub->params[0]) = OPUS_PARAM_QUAD(parent->params[0]);
    sub->parentIndex = (u32)((u8 *)parent - (u8 *)pool->slots.subs) / sizeof(*parent);
    OPUS_PARAM_QUAD(sub->params[1]) = OPUS_PARAM_QUAD(parent->params[1]);
    *(u_long128 *)sub->pos = *(u_long128 *)parent->pos;
    sub->resourceIndex = parent->resourceIndex;
    sub->effectIndex = parent->effectIndex;
    sub->characterId = parent->characterId;
    sub->updateSelector = parent->updateSelector;
    sub->flags.drawOffMask = parent->flags.drawOffMask;
}

void opus_copy_1k_save(u_long128 *source, u_long128 *saved)
{
    int i = 63;

    do {
        *saved++ = *source++;
    } while (--i >= 0);
}

void opus_copy_1k_restore(u_long128 *target, u_long128 *saved)
{
    int i = 63;

    do {
        *target++ = *saved++;
    } while (--i >= 0);
}

/* A free entry of a list */
static inline int opSlotFree(const s16 *entry)
{
    return *entry < 0;
}

/* Takes a free slot and enters it at the end of an execution list. Returns its number, or -1 if there is no room. */
int opus_prog_on(OpusPool *pool, int listIndex)
{
    u16 last = pool->slots.count - 1;
    s16 *list = pool->slots.lists[listIndex];
    s16 entry;
    s16 slot;

    for (entry = 0; entry < last; entry++) {
        if (opSlotFree(&list[entry])) {
            goto found_slot; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
    }
    return -1;
found_slot:
    for (slot = 0; slot < last; slot++) {
        if (opusSlotAt(pool, slot)->tasks[0] == 0) {
            goto found_blk; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
    }
    return -1;
found_blk:
    list[entry] = slot;
    pool->cur_used++;
    if (pool->slots.max_used < pool->cur_used) {
        pool->slots.max_used = pool->cur_used;
    }
    return slot;
}

/* Enters a slot in use at the end of an execution list: opu_unit_etc moves a unit from list 0 to 1 with it. */
int opus_prog_on_id(OpusPool *pool, s16 slot, int listIndex)
{
    u16 last = pool->slots.count - 1;
    s16 *list = pool->slots.lists[listIndex];
    s16 entry;
    s16 j;

    for (entry = 0; entry < last; entry++) {
        if (opSlotFree(&list[entry])) {
            goto found_slot; /* DEBT(GOTO): it jumps past a return. With the tail right behind the loop gcc computes &list[entry] again */
        }
    }
    return -1;
found_slot:
    list[entry] = slot;
    pool->cur_used++;
    if (pool->slots.max_used < pool->cur_used) {
        pool->slots.max_used = pool->cur_used;
    }
    /* DEBT(FAKE): j is never assigned. On this path the original returns whatever $t2 happens to hold, so the
       result has no defined value. Returning an unassigned local reproduces that code, but in C it is undefined
       behaviour: it matches the bytes, it does not define a result, and a native build must not rely on it. */
    HOST_ONLY(j = entry;)
    return j;
}

/* Load the work pointer before testing which release path owns it. */
static inline void *slotWorkPointer(ScriptSub *sub)
{
    void **ptr = &sub->work.ptr;
    return *ptr;
}

/* Ends the unit of a slot: takes it out of its execution list, stops its tasks and frees its work buffer. While
 * opu_main_host runs, the pool is the copy in the thread. */
void opus_prog_off(OpusPool *pool, s16 slot)
{
    OpusPool *current;
    s16 *entry;
    int value;

    if (g_OpActiveThread != 0) {
        current = &g_OpActiveThread->pool;
    } else {
        current = pool;
    }
    entry = current->slots.lists[1];
    while ((value = *entry) >= 0) {
        if (value == slot) {
            goto found; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        entry++;
    }
    entry = current->slots.lists[0];
    while ((value = *entry) >= 0) {
        if (value == slot) {
            goto found; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        entry++;
    }
    entry = current->slots.lists[2];
    while ((value = *entry) >= 0) {
        if (value == slot) {
            goto found; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        entry++;
    }
    return;
found:
    {
        ScriptSub *sub;
        while ((value = entry[1]) >= 0) {
            *entry = value;
            entry++;
        }
        *entry = -1;
        sub = &current->slots.subs[slot];
        opusClearTasks(sub);
        if (slotWorkPointer(sub) != 0) {
            if (sub->drawSelector != OPUS_PARTICLE_DRAW) {
                op_free(current->heap, sub->work.ptr);
                sub->work.ptr = 0;
            } else {
                current->callbacks->pool.releaseSub(sub);
            }
            sub->work.ptr = 0;
        }
    }
    current->cur_used--;
}

/* Enters a slot in the draw list, unless it is there. */
void opus_draw_on(IdList *slots, s16 slot)
{
    u16 last = slots->count - 1;
    s16 *list = slots->draw_list;
    int i = 0;

    if (i < last) {
        do {
            if (list[i] < 0) {
                break;
            }
            if (list[i] == slot) {
                return;
            }
            i++;
        } while (i < last);
    }
    list[i] = slot;
}

void opus_draw_off(IdList *slots, s16 slot)
{
    s16 *entry = slots->draw_list;
    int value;

    while ((value = *entry) >= 0) {
        if (value != slot) {
            entry++;
            continue;
        }
        while ((value = entry[1]) >= 0) {
            *entry = value;
            entry++;
        }
        value = -1;
        *entry = value;
        return;
    }
}

/* The unit that a script means by a number, or slot 0 if there is none:
 *   0 or more           the unit with this serial and the resource of sub
 *   -1, -2 ...          the parent of sub, its parent ...
 *   -0x100              sub itself
 *   -0x200 to -0x101    in the group of the first unit of the effect (serials with the same upper bits), the low four bits
 *   -0x4FFF to -0x3001  the serial of sub + number + 0x4000
 * A serial of 0x8000 or more never compares equal, id is signed. */
ScriptSub *opus_no_get(OpusPool *pool, ScriptSub *sub, s16 id)
{
    ScriptSub *unit;
    s16 *entry;
    int slot;

    if (id >= 0) {
    search:
        for (entry = pool->slots.lists[1]; (slot = *entry) >= 0; entry++) {
            unit = &pool->slots.subs[slot];
            if (unit->serial == id && unit->resourceIndex == sub->resourceIndex) {
                return unit;
            }
        }
        for (entry = pool->slots.lists[0]; (slot = *entry) >= 0; entry++) {
            unit = &pool->slots.subs[slot];
            if (unit->serial == id && unit->resourceIndex == sub->resourceIndex) {
                return unit;
            }
        }
        for (entry = pool->slots.lists[2]; (slot = *entry) >= 0; entry++) {
            unit = &pool->slots.subs[slot];
            if (unit->serial == id && unit->resourceIndex == sub->resourceIndex) {
                return unit;
            }
        }
        return pool->slots.subs;
    }
    if (id == -0x100) {
        return sub;
    }
    if (id == -1) {
        unit = &pool->slots.subs[sub->parentIndex];
    } else {
        if (id < -0x3000) {
            if (id >= -0x4FFF) {
                id += (s16)(sub->serial + 0x4000);
                goto search; /* DEBT(GOTO): jumps back to positive-id search */
            }
        }
        if ((id & 0xFF00) == 0xFE00) {
            OpEffectStatus *table = owu_eff_status;
            unit = table[sub->effectIndex].sub;
            id = (unit->serial & 0x7FF0) | (id & 0xF);
            goto search; /* DEBT(GOTO): jumps back to positive-id search */
        }
        unit = sub;
        while (id < 0) {
            unit = &pool->slots.subs[unit->parentIndex];
            id++;
        }
    }
    if (unit->tasks[0] != 0) {
        return unit;
    }
    return pool->slots.subs;
}

/* The first unit in the draw list with this draw selector, of the effect of sub or of any. Without a pool: of any effect
 * in pool 0. */
ScriptSub *opus_get_osu_by_draw(OpusPool *pool, ScriptSub *sub, u8 type, int any)
{
    s16 *entry;
    ScriptSub *unit;
    int slot;
    u8 resourceIndex;

    if (pool == 0) {
        pool = g_OpusPools[0];
        any = 1;
        sub = pool->slots.subs;
        entry = pool->slots.draw_list;
    } else {
        entry = pool->slots.draw_list;
    }
    resourceIndex = sub->resourceIndex;
    for (; (slot = *entry) >= 0; entry++) {
        unit = &pool->slots.subs[slot];
        if (unit->drawSelector == type) {
            if (any != 0) {
                return unit;
            }
            if (unit->resourceIndex == resourceIndex) {
                return unit;
            }
        }
    }
    return 0;
}

/* Number of the target that a unit stands for: opu_unit_en puts it into the low bits of the serial. If it is too large, the
 * place of the character of the unit among the targets. DEBT(NAME) */
int opus_en_index(ScriptSub *sub) {
    OpEffectStatus *status = &owu_eff_status[sub->effectIndex];
    int number = sub->serial & 7;
    int i;

    if (number < status->targetCount) {
        return number;
    }
    for (i = 0; i < status->targetCount; i++) {
        if (status->targets[i] == sub->characterId) {
            return (u8)i;
        }
    }
    return 0;
}

/* Place of an effect file among the eight loaded for monsters */
int opus_get_monster_index(struct Oef2Hdr *effect) {
    int i;

    if (effect == 0) {
        return -1;
    }
    for (i = 0; i < 8; i++) {
        if (g_OpusHandlePool.resources[i] == effect) {
            return i;
        }
    }
    return -1;
}

/* GS address for the textures of a monster: 0x3F40 if bit 0 of its mask is set, 0x3FC0 for another mask, 0 for none. The
 * loop tests the same bit again and does not look at bit 1. opus_get_monster_gsclut: 0x3FC0 or 0x3FD0 for the palettes. */
int opus_get_monster_gstex(int monster) {
    int mask = g_OpusHandlePool.textureMask.bits[monster];
    int flag;
    int i;

    if (mask == 0) {
        return 0;
    }
    flag = mask & 1;
    for (i = 0; ; ) {
        if (flag) {
            break;
        }
        i++;
        if (i >= 2) {
            break;
        }
    }
    return ((i << 6) + 0x3F40) & 0xFFC0;
}

int opus_get_monster_gsclut(int monster) {
    int mask = g_OpusHandlePool.textureMask.bits[monster];
    int flag;
    int i;

    if (mask == 0) {
        return 0;
    }
    flag = mask & 1;
    for (i = 0; ; ) {
        if (flag) {
            break;
        }
        i++;
        if (i >= 2) {
            break;
        }
    }
    return ((i << 3) + 0x3FC0) & 0xFFF8;
}

/* The effect files of the four weapons: place of a file, place and file by character */
int opus_get_weapon_index(struct Oef2Hdr *effect) {
    int i;

    for (i = 0; i < 4; i++) {
        if (g_OpusHandlePool.weapon[i] == effect) {
            return i;
        }
    }
    return -1;
}

int opus_get_weapon_index_by_chrid(int characterId) {
    int i;

    for (i = 0; i < 4; i++) {
        if (g_OpusHandlePool.flags[i] == characterId) {
            return i;
        }
    }
    return -1;
}

struct Oef2Hdr *opus_get_weapon_a_by_chrid(int characterId) {
    int i;

    for (i = 0; i < 4; i++) {
        if (g_OpusHandlePool.flags[i] == characterId) {
            return g_OpusHandlePool.weapon[i];
        }
    }
    return 0;
}

/* The next serial of the pool; opu_et_unit takes it for an effect with a negative key. */
int opus_fullauto_no_get(OpusPool *pool) {
    int serial = pool->slots.serial;

    pool->slots.serial = serial + 1;
    return serial;
}

/* DEBT(TYPE): Ch_GetThickness returns float, but this TU compiled without its prototype (implicit int return converted to float) */

/* The height of the model. Both callers have 16 bytes in their frame that nothing uses, the functions for the width have not,
 * so the bytes probably belong to a helper around this call (its name is ours).
 * DEBT(PADDING): the original frame has an unused 16-byte local */
static inline float opus_fix_height(Chr *chr)
{
    u8 unused[0x10];

    return T6_INTCALL(Ch_GetFixHeight, chr);
}

float opus_cscale_get(int id, int inBattle)
{
    Chr *chr = owu_chr_hd[id];
    float height;
    float width;
    float larger;

    if (inBattle) {
        height = MsGetChrHeight(id);
        width = MsGetChrWidth(id);
    } else {
        height = opus_fix_height(chr);
        width = EE_PROTO(int (*)(Chr *), Ch_GetThickness)(chr);
    }
    larger = height < width ? width : height;
    return larger / 18.0f;
}

/* Height and width of a character: from the battle data, or from the model */
float opus_cheight_get(int id, int inBattle)
{
    if (inBattle) {
        return MsGetChrHeight(id);
    }
    return opus_fix_height(owu_chr_hd[id]);
}

float opus_cwidth_get(int id, int inBattle)
{
    if (inBattle) {
        return MsGetChrWidth(id);
    } else {
        return EE_PROTO(int (*)(Chr *), Ch_GetThickness)(owu_chr_hd[id]);
    }
}

float opus_cwidth_scale_get(int id, int inBattle)
{
    float width;

    if (inBattle) {
        width = MsGetChrWidth(id);
    } else {
        width = EE_PROTO(int (*)(Chr *), Ch_GetThickness)(owu_chr_hd[id]);
    }
    return width / 6.0f;
}

/* In a battle: does the character fly, or is the battle in water? The callers pass only the id; inBattle is what $5 holds. */
int opus_chara_center_check(int id, int inBattle) {
    if (inBattle != 0 && (MsGetChrFly(id) || MsBattleWater())) {
        return 1;
    }
    return 0;
}

void opus_clip_off_all_in_battle(void) {
    int i;

    if (MsBattleChrStart()) {
        for (i = 0; i < OP_BATTLE_HANDLES; i++) {
            if (owu_chr_hd[i] != 0) {
                Ch_EnClip(owu_chr_hd[i], 0);
            }
        }
    }
}

void opus_clip_on_all_in_battle(void) {
    int i;

    if (MsBattleChrStart()) {
        for (i = 0; i < OP_BATTLE_HANDLES; i++) {
            if (owu_chr_hd[i] != 0) {
                Ch_EnClip(owu_chr_hd[i], 1);
            }
        }
    }
}
