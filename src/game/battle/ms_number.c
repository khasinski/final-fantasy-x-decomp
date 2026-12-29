/* tu_202 0x1d8078-0x1d8c28: low; ~Ms (config/tu_map.tsv) */
/* The numbers over the characters in battle. The damage code (ms_damage_apply.c) registers HP, MP and CTB changes and the
 * Overkill label; each digit is an entry with its own delay, age and color (green for recovery). MsBattleProcess ages
 * the entries every frame, and TODrawBtlWindow has them drawn with the battle windows. The file also projects the
 * cursor and number positions of each character to the screen and draws the Doom countdown. */
#include "common.h"
#include "ffx/battle_core_ext.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_number_event.h"
#include "ffx/menu_screens.h"

enum {
    NUMBER_CAPACITY = 128,
    NUMBER_DIGITS_MAX = 9,
    NUMBER_DIGIT_WIDTH = 12,
    NUMBER_DIGIT_HEIGHT = 16,
    NUMBER_LIFETIME = 30,
    NUMBER_FADE_FRAMES = 4,
    NUMBER_X_MARGIN = 36,
    NUMBER_TOP = 34,
    NUMBER_BOTTOM = MENU_SCREEN_H - 24
};

/* The color index also selects how the glyph moves. */
enum { NUMBER_DAMAGE, NUMBER_RECOVERY, NUMBER_OVERKILL };

extern s8 g_BtlNumberLabelKind3[];
extern s8 g_BtlNumberLabelKind4[];
extern s8 g_BtlNumberLabelKind1[];
extern s8 g_BtlNumberLabelKind5[];
typedef struct NumAnimEntry {
    s8 x;
    s8 y;
    u8 alpha;
} NumAnimEntry;

extern NumAnimEntry g_BtlNumberFrames[];
int MsNumberPut(int character, int index, int glyph, int x, int y, int width, int height, int lifetime, int color, int flags);
int TOBtlSetDamageValue(s16 x, s16 y, int val, u8 r, u8 g, u8 b, u8 a);

void MsNumberInit(void) {
    g_BtlNumbers = 0;
}

void MsNumberGetMem(void) {
    if (g_BtlNumbers == 0) {
        g_BtlNumbers = user_malloc(NUMBER_CAPACITY * sizeof(BattleNumberEvent), 5, g_MsNumberMemLabel, -1);
        MsStructClear(g_BtlNumbers, NUMBER_CAPACITY * sizeof(BattleNumberEvent));
        g_BtlNumberList = 0;
        g_BtlNumberTail = &g_BtlNumberList;
    }
}

void MsNumberFreeMem(void) {
    if (g_BtlNumbers != 0) {
        user_free(g_BtlNumbers, 5);
        g_BtlNumbers = 0;
    }
}

void MsGsPosToScreenPos(int a, int b, int *outa, int *outb)
{
    if (outa != 0) {
        *outa = a / 16 - MENU_ORIGIN_X;
    }
    if (outb != 0) {
        *outb = b / 16 - MENU_ORIGIN_Y;
    }
}

#include "vu0.h"

void MsMulMatrix(void *dst, void *a, void *b);
float MsRotTransPers(void *screen, void *matrix, void *vertex, int mode);
int MsGetChrOrgCenterPos(int id, void *pos);
struct Chr;

void MsCalcCursorPos(void)
{
    float mat[16];
    float pos40[4];
    float pos50[4];
    s32 out60[4];
    int x;
    int y;
    int limit;
    int i;
    void *scr;
    void *cam;

    scr = MsGetScreenMatrix();
    cam = MsGetCameraMatrix();
    MsMulMatrix(mat, scr, cam);
    for (i = 0; i < BTL_CHR_MAX; i++) {
        BtlChr *c = MsGetChr(i);
        Chr *chr;
        float w;

        if (c->inUse == 0) {
            continue;
        }
        chr = c->chr;
        if (chr != 0) {
            Ch_OptposGet(chr, c->cursorElement, pos50);
        } else {
            MsGetChrCenterPos(i, pos50);
        }
        w = MsRotTransPers(out60, mat, pos50, 1);
        c->projectedCursor.x = out60[0];
        c->projectedCursor.y = out60[1];
        MsGsPosToScreenPos(out60[0], out60[1], &x, &y);
        if (w <= 0.0f) {
            x = -MENU_SCREEN_W;
        }
        c->cursor.x = x;
        c->cursor.y = y;
        {
            u8 opt = c->numberPrintElement;
            if (opt == 0xFF || chr == 0) {
                MsGetChrOrgCenterPos(i, pos40);
            } else {
                Ch_OptposGet(chr, opt, pos40);
            }
        }
        {
            float h = c->damageNumberPos;
            MMI_COPY_VEC_T0(pos50, pos40);
            pos50[1] -= h;
        }
        w = MsRotTransPers(out60, mat, pos50, 1);
        MsGsPosToScreenPos(out60[0], out60[1], &x, &y);
        if (w <= 0.0f) {
            x = -MENU_SCREEN_W;
        }
        c->numberPos.x = x;
        c->numberPos.y = y;
        limit = NUMBER_X_MARGIN;
        if (x < limit) {
            x = limit;
        }
        limit = MENU_SCREEN_W - NUMBER_X_MARGIN;
        if (x > limit) {
            x = limit;
        }
        limit = NUMBER_TOP;
        if (y < limit) {
            y = limit;
        }
        limit = NUMBER_BOTTOM;
        if (y > limit) {
            y = limit;
        }
        c->clampedNumberPos.x = x;
        c->clampedNumberPos.y = y;
    }
}

/* Least significant digit first. A negative value selects a label without digits. */
int MsNumberDigits(int v, u8 **out) {
    int n = 0;
    if (v >= 0) {
        do {
            g_BtlNumberDigits[n++] = v % 10;
            v /= 10;
        } while (v != 0 && n < NUMBER_DIGITS_MAX);
    }
    if (out != 0) {
        *out = g_BtlNumberDigits;
    }
    return n;
}

void MsNumberCalcProcess(void) {
    int c1;
    BattleNumberEvent *e;
    int total;
    BattleNumberEvent **prev;
    int c2;

    prev = &g_BtlNumberList;
    c1 = 0;
    e = g_BtlNumberList;
    c2 = 0;
    total = 0;
    while (e != 0) {
        s8 v6;
        if (e->delay > 0) {
            e->delay--;
        }
        v6 = ++e->age;
        if (e->lifetime < v6) {
            e->flags = 0;
            *prev = e->next;
        } else {
            prev = &e->next;
            switch (e->flags & BTL_NUMBER_WAIT_MASK) {
            case BTL_NUMBER_WAIT_DAMAGE:
                c1++;
                /* fallthrough */
            case BTL_NUMBER_WAIT_END:
                c2++;
                break;
            }
            total++;
        }
        e = e->next;
    }
    g_BtlNumberTail = prev;
    btl.f2103 = c1;
    btl.f2104 = c2;
    btl.numberCount = total;
}

void MsNumberDrawProcess(void)
{
    int i;
    BtlChr *c;
    BattleNumberEvent *e;
    int r, g, b;
    int x, y;
    int state = g_BtlStatus;

    /* Stop drawing Doom during the end delay, Game Over cleanup and final exit. */
    if (state != 0x1F && state != 0x20 && state != 0x21) {
        for (i = 0; i < BTL_CHR_MAX; i++) {
            c = MsGetChr(i);
            if (c->inUse != 0 && c->participation.bytes.active != 0 && ((c->params.statusFlags2 >> BTL_ST2_DOOM) & 1) != 0 && c->shown != 0 && c->opacity != 0.0) {
                u8 *digits;
                u8 cnt = c->params.doomCount;
                u8 spd = c->params.doomDuration;
                float s;
                int n, j, xoff;

                c->countdownPhase += (float)spd / (float)(cnt + 1) * 0.125f;
                s = sinf(c->countdownPhase) + 1.0f;
                r = (u8)(s * 12.0f + 140.0f);
                g = (u8)(s * 12.0f + 50.0f);
                b = (u8)(s * 6.0f + 60.0f);
                n = MsNumberDigits(cnt, &digits);
                xoff = n * (NUMBER_DIGIT_WIDTH / 2);
                for (j = 0; j < n; j++) {
                    xoff -= NUMBER_DIGIT_WIDTH;
                    x = c->cursor.x + xoff;
                    y = c->cursor.y - 18;
                    if (x >= -NUMBER_DIGIT_WIDTH && x <= MENU_SCREEN_W && y >= -NUMBER_DIGIT_HEIGHT && y <= MENU_SCREEN_H) {
                        TOBtlSetDamageValue(x, y, digits[j], r, g, b, 0x80);
                    }
                }
            }
        }
    }

    r = 0;
    g = 0;
    b = 0;
    e = g_BtlNumberList;
    while (e != 0) {
        if (e->delay == 0) {
            int col;
            int t;
            NumAnimEntry *tbl;
            u8 alpha;

            c = MsGetChr(e->character);
            col = e->color;
            t = e->age - 1;
            switch (col) {
            case NUMBER_DAMAGE:
            case NUMBER_OVERKILL:
                r = 0x80;
                g = 0x80;
                b = 0x80;
                break;
            case NUMBER_RECOVERY:
                r = 0x4A;
                g = 0xA0;
                b = 0x58;
                break;
            }
            tbl = &g_BtlNumberFrames[t - e->index];
            alpha = tbl->alpha;
            if (e->lifetime - (NUMBER_FADE_FRAMES + 1) < t) {
                alpha = (e->lifetime - t) * (128 / NUMBER_FADE_FRAMES);
            }
            if (e->flags & BTL_NUMBER_CLAMP) {
                x = c->clampedNumberPos.x;
                y = c->clampedNumberPos.y;
            } else {
                x = c->numberPos.x;
                y = c->numberPos.y;
            }
            switch (col) {
            case NUMBER_DAMAGE:
                x += e->offsetX + tbl->x;
                y += e->offsetY - tbl->y;
                break;
            case NUMBER_RECOVERY:
                x += e->offsetX;
                y += e->offsetY - t / 2;
                break;
            case NUMBER_OVERKILL:
                x += e->offsetX;
                y += e->offsetY - t;
                break;
            }
            if (x + e->width >= 0 && x <= MENU_SCREEN_W && y + e->height >= 0 && y <= MENU_SCREEN_H) {
                TOBtlSetDamageValue(x, y, e->glyph, r, g, b, alpha);
            }
        }
        e = e->next;
    }
}

int MsNumberRegist(int chr, int kind, int val, int flag, int unused, int a5, int a6)
{
    u8 *digits;
    int color = NUMBER_DAMAGE;
    int w;
    int h;
    int yoff;
    int dy;
    int n;
    int x;
    int i;
    s8 *str;

    if (val < 0) {
        color = NUMBER_RECOVERY;
        val = -val;
    }
    if (val == 0) {
        if (flag < 0) {
            color = NUMBER_RECOVERY;
        }
    }
    str = 0;
    w = 0;
    h = 0;
    yoff = 0;
    dy = 0;
    switch (kind) {
    case BTL_NUMBER_MP:
        str = g_BtlNumberLabelKind1;
        yoff = (a5 & BTL_DAMAGE_HP) ? 0xE : 0;
        w = 0x2D;
        h = 0xA;
        dy = 4;
        break;
    case BTL_NUMBER_MISS:
        str = g_BtlNumberLabelKind3;
        w = 0x61;
        val = -1;
        h = 0xE;
        break;
    case BTL_NUMBER_BLOCK:
        str = g_BtlNumberLabelKind4;
        yoff = a5 ? -0x1A : 0;
        w = 0x43;
        h = 0x16;
        val = -1;
        break;
    case BTL_NUMBER_OVERKILL:
        str = g_BtlNumberLabelKind5;
        color = NUMBER_OVERKILL;
        w = 0xA4;
        h = 0x11;
        val = -1;
        break;
    }
    switch (a6 & BTL_NUMBER_WAIT_MASK) {
    case BTL_NUMBER_WAIT_DAMAGE:
        btl.f2103 = 1;
        /* fallthrough */
    case BTL_NUMBER_WAIT_END:
        btl.f2104 = 1;
        break;
    }
    btl.numberCount = 1;
    n = MsNumberDigits(val, &digits);
    x = (n * NUMBER_DIGIT_WIDTH + w) / 2;
    for (i = 0; i < n; i++) {
        x -= NUMBER_DIGIT_WIDTH;
        if (MsNumberPut(chr, i, digits[i], x, yoff, NUMBER_DIGIT_WIDTH, NUMBER_DIGIT_HEIGHT, NUMBER_LIFETIME, color, a6) == 0) {
            return -1;
        }
    }
    if (str != 0) {
        x -= w;
        while (*str != 0) {
            if (MsNumberPut(chr, n, *str, x, yoff + dy, w, h, NUMBER_LIFETIME, color, a6) == 0) {
                return -1;
            }
            str++;
        }
    }
    return 0;
}

int MsNumberPut(int character, int index, int glyph, int x, int y, int width, int height, int lifetime, int color, int flags) {
    BattleNumberEvent *e = g_BtlNumbers;
    int i;
    for (i = 0; i < NUMBER_CAPACITY; i++, e++) {
        if (e->flags == 0) {
            *g_BtlNumberTail = e;
            e->flags = flags;
            e->color = color;
            e->character = character;
            e->index = index;
            e->glyph = glyph;
            e->delay = index + 1;
            e->age = 0;
            e->lifetime = lifetime;
            e->offsetX = x;
            e->offsetY = y;
            e->width = width;
            e->height = height;
            g_BtlNumberTail = &e->next;
            e->next = 0;
            return 1;
        }
    }
    return 0;
}

#ifndef FFX_PARTIAL_EE
/* MsNumberRegist walks a zero-terminated glyph list for each label. */
s8 g_BtlNumberLabelKind3[] PAL_DATA("btl_number_label3") = { 0x3b, 0 };
s8 g_BtlNumberLabelKind4[] PAL_DATA("btl_number_label4") = { 0x3c, 0 };
s8 g_BtlNumberLabelKind1[] PAL_DATA("btl_number_label1") = { 0x3a, 0 };
s8 g_BtlNumberLabelKind5[] PAL_DATA("btl_number_label5") = { 0x3d, 0 };

/* X offset, upward displacement and alpha for successive frames of one
 * glyph. MsNumberDrawProcess applies the fade-out separately. */
NumAnimEntry g_BtlNumberFrames[32] PAL_DATA("btl_number_frames") = {
    { 0,  0,  32 }, { 0,  3,  60 }, { 0,  6,  84 }, { 0,  8, 104 },
    { 0, 10, 120 }, { 0, 11, 128 }, { 0, 12, 128 }, { 0, 11, 128 },
    { 0, 10, 128 }, { 0,  8, 128 }, { 0,  6, 128 }, { 0,  3, 128 },
    { 0,  0, 128 }, { 0,  2, 128 }, { 0,  3, 128 }, { 0,  2, 128 },
    { 0,  0, 128 }, { 0,  1, 128 }, { 0,  0, 128 }, { 0,  0, 128 },
    { 0,  0, 128 }, { 0,  0, 128 }, { 0,  0, 128 }, { 0,  0, 128 },
    { 0,  0, 128 }, { 0,  0, 128 }, { 0,  0, 128 }, { 0,  0, 128 },
    { 0,  0, 128 }, { 0,  0, 128 }, { 0,  0, 128 }, { 0,  0, 128 },
};
#endif
