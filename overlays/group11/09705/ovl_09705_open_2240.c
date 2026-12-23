/* Battle-effect overlay 09705: 0x01B02240..0x01B025B4 */
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct SlotPair {
    int a;
    int b;
} SlotPair;

typedef struct TtTask_09705_open_2240 {
    u8 pad[0x110];
} TtTask_09705_open_2240;

extern int D_01B006A8;
extern float D_01B008B0[][4];
extern float D_01B00990[][4];
extern HeapCfg *D_01B01064;
extern HeapMgr D_01B01068;
extern Slot80 D_01B011A0[];
extern int D_01B012A8[28];
extern int D_01B01318[14];
extern int D_01B01350;
extern TtTask_09705_open_2240 D_01B01358[14];
extern char D_01B03AE0[];
extern char D_01B03AF8[];
extern char D_01B03B10[];

void Sg_Flash(int, int, int, int);
int func_01B03748(char *, ...);
void func_01B03778(char *);
void timed_effect_ring_update(void *);
int timed_effect_ring_end(void *);

int celestial_mirror_find_active_slot(void)
{
    int i;
    for (i = 0; i < 14; i++) {
        if (D_01B012A8[i * 2] == 1 && D_01B012A8[i * 2 + 1] == 0) {
            return i;
        }
    }
    return -1;
}

void celestial_mirror_update_weapon_rings(void)
{
    int i, k;

    for (i = 0; i < 28; i++) {
        D_01B012A8[i] = AtelGetEffectFlag(i);
    }
    for (i = 0, k = 0; i < 14; i++, k += 2) {
        if (D_01B012A8[k] != 0 && D_01B01318[i] == 0) {
            timed_effect_ring_update(&D_01B01358[i]);
        }
    }
    for (i = 0, k = 0; i < 14; i++, k += 2) {
        if (D_01B012A8[k + 1] != 0 && D_01B01318[i] == 0) {
            timed_effect_ring_end(&D_01B01358[i]);
            D_01B01318[i]++;
        }
    }
    D_01B006A8 = celestial_mirror_find_active_slot();
}

int celestial_mirror_fill_flash_init(void)
{
    func_01B03748(D_01B03AE0, D_01B012A0);
    D_01B01350 = 0x80;
    Sg_Flash(0x2C, 0xDC, 0xF2, 0xFF);
    return 1;
}

int celestial_mirror_fill_flash_update(void)
{
    u32 *p = (u32 *)&D_01B01350; /* DEBT(CAST): u32 alias forces reload of D_01B01350 */

    D_01B01350 -= 2;
    *p = (D_01B01350 < 0) ? 0 : (D_01B01350 > 0x80) ? 0x80 : D_01B01350;
    return D_01B01350 != 0;
}

int celestial_mirror_fill_flash_close(void)
{
    func_01B03748(D_01B03AF8, D_01B012A0);
    return 1;
}

int celestial_mirror_sparkle2_init(Slot80 *p)
{
    int idx;
    int slot;

    func_01B03748(D_01B03B10, D_01B012A0);
    idx = p - D_01B011A0;
    slot = celestial_mirror_find_active_slot();
    if (slot == -1) {
        func_01B03778(D_01B03B28);
    }
    g_PppCurrentHeapMgr = &D_01B01068;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B01064->parts, 5), 1);
    if (idx == 0) {
        sceVu0CopyVector(&p->pose.position.x, D_01B008B0[slot]);
    } else {
        sceVu0CopyVector(&p->pose.position.x, D_01B00990[slot]);
    }
    if ((u32)(slot - 2) < 4) {
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = -0x4000;
        p->pose.angles[3] = 1;
    } else {
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
    }
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.127597004f;
    p->pose.scale[3] = 1.0f;
    return 1;
}
