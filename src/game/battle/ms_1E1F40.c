/* tu_210 0x1e1f40-0x1e2360: low; ~Ms (config/tu_map.tsv) */
#include "common.h"
#include "ffx/battle_menu_ext.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_number_event.h"

void MsSEP3Dinit(void) {
    D_00662FF0 = 0;
    MsStructClear(D_00663000, 0x200);
}

void func_001E1F58(int mode, int a, float *pos)
{
    int kind = mode & 0xFFFFFEFF;

    switch (kind) {
    case 1:
        func_001B6790(a, pos);
        break;
    case 2:
        MsGetChrTopPos(a, pos);
        break;
    case 3:
        MsGetChrCenterPos(a, pos);
        break;
    case 4:
        MsGetChrBottomPos(a, pos);
        break;
    }
}

Q4Node *func_001E1FD0(int key) {
    Q4Node *r = 0;
    Q4Node *n;
    for (n = D_00662FF0; n != 0; n = n->next) {
        if (n->key == key) {
            r = n;
            break;
        }
    }
    return r;
}

extern s8 D_00319422;

int MsSEP3Dregist(int mode, int id, int key, int flag, int pos)
{
    Q4Node *node;
    Q4Node *found;
    Q4Node **prev;
    int vol;
    int pan;
    int i;

    if (D_00319422 != 0) {
        return 0;
    }
    found = 0;
    prev = &D_00662FF0;
    for (node = D_00662FF0; node != 0; node = node->next) {
        if (node->key == key && found == 0) {
            found = node;
        }
        prev = &node->next;
    }
    if (found == 0) {
        for (i = 0; i < 16; i++) {
            if (((Q4Node *)D_00663000)[i].b0 == 0) {
                found = &((Q4Node *)D_00663000)[i];
                *prev = found;
                found->next = 0;
                break;
            }
        }
    } else if (flag != 0) {
        return 1;
    }
    if (found != 0) {
        vol = 0x7F;
        pan = 0x3F;
        if (id != 0xFF) {
            found->b0 = 1;
            found->b2 = id;
            found->b3 = 1;
            found->key = key;
            found->h4 = 0;
            found->h6 = 0;
            if (mode == 0 && pos != 0) {
                __asm__ volatile("lq       $8, 0(%1)\n"
                                 "sq       $8, 0(%0)"
                                 :
                                 : "r"(found->pos), "r"(pos)
                                 : "$8", "memory");
            } else {
                func_001E1F58(mode, id, found->pos);
            }
            if (mode & 0x100) {
                found->b1 = mode;
            } else {
                found->b1 = 0;
            }
            pan = op_3d_vol_pan_get(found->pos, 0x100, &vol);
        }
        SndSepPlay(key, pan, vol);
        return 0;
    }
    return 1;
}

int MsSEP3Dprocess(void) {
    Q4Node *node = D_00662FF0;
    Q4Node **prev = &D_00662FF0;
    int n = 0;
    int h;
    int d;
    int scale;
    int r;
    int out;

    while (node != 0) {
        if (node->b3 != 0) {
            node->b3--;
            prev = &node->next;
        } else {
            h = node->key;
            if (!SndIsSepPlay(h)) {
                node->b0 = 0;
                *prev = node->next;
            } else {
                d = node->h4;
                scale = 0x100;
                if (d != 0) {
                    if (--node->h6 > 0) {
                        scale = (node->h6 << 8) / d;
                    } else {
                        scale = 0;
                        SndSepStop(h);
                    }
                }
                func_001E1F58(node->b1, node->b2, node->pos);
                prev = &node->next;
                r = op_3d_vol_pan_get(node->pos, scale, &out);
                SndSepVolumeDirect(h, out);
                SndSepPanDirect(h, r);
            }
        }
        node = node->next;
        n++;
    }
    return n;
}

int MsSEP3DfadeOut(u32 a, int val)
{
    int r = 0;
    Q4Node *m = func_001E1FD0(a);

    if (m != 0 && m->h4 == 0) {
        m->h4 = val;
        r = 1;
        m->h6 = val;
    }
    return r;
}

int MsSEP3DfadeOutAll(int v) {
    Q4Node *n;
    int cnt = 0;
    for (n = D_00662FF0; n != 0; n = n->next) {
        if (n->h4 == 0) {
            n->h4 = v;
            n->h6 = v;
            cnt++;
        }
    }
    return cnt;
}
