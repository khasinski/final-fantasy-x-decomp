/* tu_210 0x1e1f40-0x1e2360: low; ~Ms (config/tu_map.tsv) */
/* Positional sound effects of the battle. Up to 16 playing sounds are kept in a list; the battle main loop calls the
 * update every frame, which sets volume and pan of each sound from its position, runs fade-outs and drops sounds that
 * have ended. The position is the center of the character at the start of the sound; following the character is
 * possible, but no caller uses it. New sounds come mostly from the character sound functions in ms_chr_sound.c. */
#include "common.h"
#include "ffx/battle_menu_ext.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_number_event.h"
#include "vu0.h"

void MsSEP3Dinit(void) {
    g_Sep3dList = 0;
    MsStructClear(g_MsSEP3DNodeTable, sizeof(g_MsSEP3DNodeTable));
}

void MsSEP3DPos(int mode, int a, float *pos)
{
    int kind = mode & 0xFFFFFEFF;

    switch (kind) {
    case 1:
        MsGetChrPos(a, pos);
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

Sep3dNode *MsSEP3DFind(int key) {
    Sep3dNode *r = 0;
    Sep3dNode *n;
    for (n = g_Sep3dList; n != 0; n = n->next) {
        if (n->key == key) {
            r = n;
            break;
        }
    }
    return r;
}

extern s8 g_BtlSep3dOff;

int MsSEP3Dregist(int mode, int id, int key, int flag, float *pos)
{
    Sep3dNode *node;
    Sep3dNode *found;
    Sep3dNode **prev;
    int vol;
    int pan;
    int i;

    if (g_BtlSep3dOff != 0) {
        return 0;
    }
    found = 0;
    prev = &g_Sep3dList;
    for (node = g_Sep3dList; node != 0; node = node->next) {
        if (node->key == key && found == 0) {
            found = node;
        }
        prev = &node->next;
    }
    if (found == 0) {
        for (i = 0; i < 16; i++) {
            if (g_MsSEP3DNodeTable[i].used == 0) {
                found = &g_MsSEP3DNodeTable[i];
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
            found->used = 1;
            found->chrId = id;
            found->delay = 1;
            found->key = key;
            found->fadeFrames = 0;
            found->fadeLeft = 0;
            if (mode == 0 && pos != 0) {
                MMI_COPY_VEC_T0(found->pos, pos);
            } else {
                MsSEP3DPos(mode, id, found->pos);
            }
            if (mode & 0x100) {
                found->posMode = mode;
            } else {
                found->posMode = 0;
            }
            pan = op_3d_vol_pan_get(found->pos, 0x100, &vol);
        }
        SndSepPlay(key, pan, vol);
        return 0;
    }
    return 1;
}

int MsSEP3Dprocess(void) {
    Sep3dNode *node = g_Sep3dList;
    Sep3dNode **prev = &g_Sep3dList;
    int n = 0;
    int h;
    int d;
    int scale;
    int r;
    int out;

    while (node != 0) {
        if (node->delay != 0) {
            node->delay--;
            prev = &node->next;
        } else {
            h = node->key;
            if (!SndIsSepPlay(h)) {
                node->used = 0;
                *prev = node->next;
            } else {
                d = node->fadeFrames;
                scale = 0x100;
                if (d != 0) {
                    if (--node->fadeLeft > 0) {
                        scale = (node->fadeLeft << 8) / d;
                    } else {
                        scale = 0;
                        SndSepStop(h);
                    }
                }
                MsSEP3DPos(node->posMode, node->chrId, node->pos);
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
    Sep3dNode *m = MsSEP3DFind(a);

    if (m != 0 && m->fadeFrames == 0) {
        m->fadeFrames = val;
        r = 1;
        m->fadeLeft = val;
    }
    return r;
}

int MsSEP3DfadeOutAll(int v) {
    Sep3dNode *n;
    int cnt = 0;
    for (n = g_Sep3dList; n != 0; n = n->next) {
        if (n->fadeFrames == 0) {
            n->fadeFrames = v;
            n->fadeLeft = v;
            cnt++;
        }
    }
    return cnt;
}
