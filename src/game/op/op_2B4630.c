/* tu_329 0x2b4630-0x2b4ff8: low; ~op (config/tu_map.tsv) */
/* DEBT(NAME): module and names guessed: sound/debug dual-output dispatch wrappers (see w10.h). */
#include "common.h"
#include "ffx/disc_ptr.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/op_packed_resource.h"
#include "ffx/oef2.h"

void *op_shape_entry_link(u8 *resource, int index);

extern char g_OpOef2SetAlignErrMsg[];
void DebugPrintf(char *fmt, ...);
void func_002EA328(s32 status) __attribute__((noreturn));

void op_oef2_set(void *a, void *b)
{
    Oef2Hdr *dst = a;
    Oef2Hdr *src = b;
    s32 i;
    u32 *sp;
    u32 *dp;
    Oef2Texture *e2;
    Oef2Clut *e3;

    if (((uptr)src & 0xF) != 0) {
        DebugPrintf(g_OpOef2SetAlignErrMsg);
        func_002EA328(1);
    }
    if (src->cnt[0] != 0) {
        return;
    }
    src->cnt[0] = 1;

    if (src->cnt[1] != 0) {
        sp = (u32 *)(src->off[1] + (uptr)src);
        dp = (u32 *)(dst->off[1] + (uptr)dst);
        for (i = 0; i < src->cnt[1]; i++, sp++, dp++) {
            if (*sp != 0) {
                *dp = *sp + DISC_ADDR(src);
            }
        }
    }
    if (src->cnt[2] != 0) {
        sp = (u32 *)(src->off[2] + (uptr)src);
        e2 = (Oef2Texture *)(dst->off[2] + (uptr)dst);
        for (i = 0; i < src->cnt[2]; i++, e2++) {
            if (*sp != 0) {
                e2->data = *sp + DISC_ADDR(src);
            }
            sp++;
        }
    }
    if (src->cnt[3] != 0) {
        sp = (u32 *)(src->off[3] + (uptr)src);
        e3 = (Oef2Clut *)(dst->off[3] + (uptr)dst);
        for (i = 0; i < src->cnt[3]; i++, e3++) {
            if (*sp != 0) {
                e3->data = *sp + DISC_ADDR(src);
            }
            sp++;
        }
    }
    if (src->cnt[4] != 0) {
        sp = (u32 *)(src->off[4] + (uptr)src);
        dp = (u32 *)(dst->off[4] + (uptr)dst);
        for (i = 0; i < src->cnt[4]; i++, dp++) {
            if (*sp != 0) {
                *dp = *sp + DISC_ADDR(src);
            }
            sp++;
        }
    }
    if (src->cnt[5] != 0) {
        sp = (u32 *)(src->off[5] + (uptr)src);
        dp = (u32 *)(dst->off[5] + (uptr)dst);
        for (i = 0; i < src->cnt[5]; i++, dp++) {
            if (*sp != 0) {
                *dp = *sp + DISC_ADDR(src);
            }
            sp++;
        }
    }
    if (src->cnt[6] != 0) {
        Oef2SoundCue *base;
        Oef2SoundCue *ep;
        sp = (u32 *)(src->off[6] + (uptr)src);
        ep = (Oef2SoundCue *)(dst->off[6] + (uptr)dst);
        for (i = 0; i < src->cnt[6]; i++, sp++, ep++) {
            if (*sp != 0) {
                s32 bankOffset = ep->data.offset;
                if (bankOffset <= 0xFFFFF) {
                    if (ep->type == OEF2_CUE_SEP) {
                        u32 v = *sp + DISC_ADDR(src);
                        s32 bankRef = ep->bankRef.encoded;
                        ep->data.address = v;
                        if (bankRef > 0) {
                            ep->bankRef.address = v + bankOffset;
                        }
                    } else {
                        ep->data.address = *sp + DISC_ADDR(src);
                    }
                }
            }
        }
        base = (Oef2SoundCue *)(dst->off[6] + (uptr)dst);
        ep = base;
        for (i = 0; i < src->cnt[6]; i++, ep++) {
            if (ep->type == OEF2_CUE_SEP) {
                s32 bankRef = ep->bankRef.encoded;
                if (bankRef < 0 && bankRef != (s32)0x80000000) {
                    /* DEBT(CAST): Direct cue indexing reverses the EE address operands. */
                    ep->bankRef.encoded = ((Oef2SoundCue *)((u8 *)base + ((bankRef & 0xFF) << 4)))->bankRef.encoded;
                }
            }
        }
    }
    if (src->cnt[8] != 0) {
        sp = (u32 *)(src->off[8] + (uptr)src);
        dp = (u32 *)(dst->off[8] + (uptr)dst);
        for (i = 0; i < src->cnt[8]; i++, sp++, dp++) {
            if (*sp != 0) {
                *dp = *sp + DISC_ADDR(src);
            }
        }
    }
    if (src->cnt[9] != 0) {
        sp = (u32 *)(src->off[9] + (uptr)src);
        dp = (u32 *)(dst->off[9] + (uptr)dst);
        for (i = 0; i < src->cnt[9]; i++, dp++) {
            if (*sp != 0) {
                *dp = *sp + DISC_ADDR(src);
            }
            sp++;
        }
    }
}

void op_oef2_set2(void *a) {
    Oef2Hdr *h = a;

    op_oef2_set(h, (u8 *)h + h->off[15]);
}

void op_oef2_set2_16(char *a) {
    Oef2Hdr *h = (Oef2Hdr *)(a + 0x10);
    op_oef2_set(h, (u8 *)h + h->off[15]);
}


void *op_oef2_a_get(Oef2Hdr *base, int b, int c)
{
    u32 idx = c & 0xFF;
    register u32 off __asm__("$2");

    switch (b) {
    case 2: {
        Oef2Texture *p = (Oef2Texture *)(base->off[2] + (uptr)base) + idx;
        if (p->size != 0) {
            return p;
        }
        return 0;
    }
    case 3: {
        Oef2Clut *p = (Oef2Clut *)(base->off[3] + (uptr)base) + idx;
        if (p->size16 != 0) {
            return p;
        }
        return 0;
    }
    case 6: {
        Oef2SoundCue *p;
        off = 0xFFFFF;
        p = (Oef2SoundCue *)(base->off[6] + (uptr)base) + idx;
        if (p->data.offset <= (s32)off) {
            p = 0;
        }
        return p;
    }
    default: {
        off = b << 2;
        off = *(u32 *)((u8 *)base + off);
        return DISC_PTR(void, ((u32 *)(off + (uptr)base))[idx]);
    }
    }
}

u8 *op_oef2_category_a_get(Oef2Hdr *base, int kind)
{
    int i;

    switch (kind) {
    case 2: {
        Oef2Texture *p = (Oef2Texture *)(base->off[2] + (uptr)base);
        for (i = 0; i < base->cnt[2]; i++, p++) {
            if (p->size != 0) {
                return DISC_PTR(u8, p->data);
            }
        }
        break;
    }
    case 3: {
        Oef2Clut *p = (Oef2Clut *)(base->off[3] + (uptr)base);
        for (i = 0; i < base->cnt[3]; i++, p++) {
            if (p->size16 != 0) {
                return DISC_PTR(u8, p->data);
            }
        }
        break;
    }
    case 6:
        break;
    }
    return 0;
}

void *op_oef2_obj_a_get(Oef2Hdr *resource, int table, int index)
{
    s32 *offsets = op_oef2_a_get(resource, 1, table);

    return oef2ObjectAt(offsets, index);
}

/* DEBT(CAST): Byte offsets preserve the EE address calculation order for counts and pointer slots. */
s32 op_oef2_a_set(Oef2Hdr *base_, s32 kind_, s32 idx, void *val)
{
    Oef2Hdr *base = base_;
    s32 kind = kind_;
    s32 ret;
    register u32 off __asm__("$2");
    register u8 *p __asm__("$5");

    switch (kind) {
    case 2:
        ret = 0;
        break;
    case 3:
        ret = 0;
        break;
    case 6:
        ret = 0;
        break;
    default: {
        off = kind << 1;
        p = (u8 *)base + off;
        __asm__("" :  : "r"(p));
        off = *(s16 *)(p + offsetof(Oef2Hdr, cnt));
        if ((s32)off != 0) {
            register s32 ok __asm__("$3") = idx < (((s32)off + 3) & 0xFC);
            if (ok) {
                goto set; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
        ret = 0;
        break;
    }
    }
    return ret;
set: {
    u32 ioff = idx * sizeof(u32);
    s32 one;
    off = kind * sizeof(base->off[0]);
    p = (u8 *)base->off + off;
    __asm__("" :  : "r"(p));
    p = (u8 *)(*(u32 *)p + (uptr)base);
    one = 1;
    p += ioff;
    *(u32 *)p = DISC_ADDR(val);
    return one;
}
}

void op_oef2_tex0_remap(Oef2Hdr *base, int a1, int a2, int a3, int a4)
{
    int i;
    int j;
    HeapCfg *p;
    void *q;

    a1 = (u16)a1;
    a2 = (u16)a2;
    a3 = (u16)a3;
    a4 = (u16)a4;
    if (base == 0) {
        return;
    }
    for (i = 0; i < base->cnt[8]; i++) {
        p = op_oef2_a_get(base, 8, i);
        if (p != 0) {
            for (j = 0; j < p->resourceCount; j++) {
                q = op_oef2_entry_link((void *)p, j);
                if (q != 0) {
                    EE_PROTO(int (*)(), op_md_tex0_remap)(q, a1, a2, a3, a4);
                }
            }
            for (j = 0; j < p->animationCount; j++) {
                q = op_shape_entry_link((u8 *)p, j);
                if (q != 0) {
                    EE_PROTO(int (*)(), op_shape_tex0_remap)(q, a1, a2, a3, a4);
                }
            }
        }
    }
    for (i = 0; i < base->cnt[4]; i++) {
        u8 *r = op_oef2_a_get(base, 4, i);
        if (r != 0) {
            if (*(s8 *)r == 0x46) {
                EE_PROTO(int (*)(), op_shape_tex0_remap)(r, a1, a2, a3, a4);
            } else {
                EE_PROTO(int (*)(), op_md_tex0_remap)(r, a1, a2, a3, a4);
            }
        }
    }
}

void op_oef2_address_change(Oef2Hdr *old_base, Oef2Hdr *new_base)
{
    Oef2Hdr *hdr = (Oef2Hdr *)((u8 *)new_base + new_base->off[15]);
    s32 diff = DISC_ADDR(new_base) - DISC_ADDR(old_base);
    s32 i;
    u32 *sp;
    Oef2Texture *e2;
    Oef2Clut *e3;

    if (hdr->cnt[0] == 0) {
        return;
    }
    if (hdr->cnt[1] != 0) {
        sp = (u32 *)(new_base->off[1] + (uptr)new_base);
        for (i = 0; i < hdr->cnt[1]; i++, sp++) {
            if (*sp != 0) {
                *sp += diff;
            }
        }
    }
    if (hdr->cnt[2] != 0) {
        sp = (u32 *)(new_base->off[2] + (uptr)new_base);
        e2 = (Oef2Texture *)sp;
        for (i = 0; i < hdr->cnt[2]; i++, e2++) {
            if (*sp++ != 0) {
                e2->data += diff;
            }
        }
    }
    if (hdr->cnt[3] != 0) {
        sp = (u32 *)(new_base->off[3] + (uptr)new_base);
        e3 = (Oef2Clut *)sp;
        for (i = 0; i < hdr->cnt[3]; i++, e3++) {
            if (*sp++ != 0) {
                e3->data += diff;
            }
        }
    }
    if (hdr->cnt[4] != 0) {
        sp = (u32 *)(new_base->off[4] + (uptr)new_base);
        for (i = 0; i < hdr->cnt[4]; i++, sp++) {
            if (*sp != 0) {
                *sp += diff;
            }
        }
    }
    if (hdr->cnt[5] != 0) {
        sp = (u32 *)(new_base->off[5] + (uptr)new_base);
        for (i = 0; i < hdr->cnt[5]; i++, sp++) {
            if (*sp != 0) {
                *sp += diff;
            }
        }
    }
    if (hdr->cnt[6] != 0) {
        Oef2SoundCue *ep;
        sp = (u32 *)(new_base->off[6] + (uptr)new_base);
        ep = (Oef2SoundCue *)sp;
        for (i = 0; i < hdr->cnt[6]; i++, sp++, ep++) {
            if (*sp != 0) {
                if (ep->type == OEF2_CUE_SEP) {
                    s32 bankRef = ep->bankRef.encoded;
                    ep->data.address += diff;
                    if (bankRef > 0) {
                        ep->bankRef.encoded = bankRef + diff;
                    }
                } else {
                    ep->data.address += diff;
                }
            }
        }
    }
    if (hdr->cnt[8] != 0) {
        sp = (u32 *)(new_base->off[8] + (uptr)new_base);
        for (i = 0; i < hdr->cnt[8]; i++, sp++) {
            if (*sp != 0) {
                *sp += diff;
            }
        }
    }
    if (hdr->cnt[9] != 0) {
        sp = (u32 *)(new_base->off[9] + (uptr)new_base);
        for (i = 0; i < hdr->cnt[9]; i++, sp++) {
            if (*sp != 0) {
                *sp += diff;
            }
        }
    }
}
