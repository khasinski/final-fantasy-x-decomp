/* tu_206 0x1dd7b8-0x1df1c0: low; ~Ms (config/tu_map.tsv) */
/* Key items and the names of weapons and armor. The first part loads the key item texts and reads, sets and clears
 * the key item bits in the save. The rest picks the name of a piece of equipment: a fixed priority list tests its
 * flags, abilities and slots and gives a name number, and the name table holds a name and a model for each owner.
 * Used for won and found equipment in ms_reward.c and for the starting equipment in ms_save.c. */
#include "common.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_number_event.h"
#include "ffx/battle_fx_ext.h"

#ifndef FFX_BTL_EARLY
void MsImportantInit(void) {
    g_KernelImportantSize = 0;
    g_KernelImportant = 0;
}
#endif

int MsImportantRead(void) {
#ifdef FFX_BTL_EARLY
    GetCD()->selectGroup(0xD);
    g_KernelImportantSize = GetCD()->fileSize(0x18);
#else
    g_KernelImportantSize = MsGetFileSize(0xD, 7, 0x18);
    if (g_KernelImportant == 0)
#endif
    {
        Sg_MemSetAlign(0x40);
        g_KernelImportant = user_malloc(g_KernelImportantSize, MEM_OWNER_MASA, g_MsImportantTextMemLabel, -1);
        MsMemCheckRegist(g_KernelImportant, g_KernelImportantSize);
    }
    GetCD()->readFile(0x18, g_KernelImportant, 0, 0);
#ifdef FFX_BTL_EARLY
    GetCD()->sync(0);
#endif
    return 0;
}

KeyItemData *MsImportantPtr(int a, u8 **pos) {
    return MsGetExcelData(a & 0xFFF, g_KernelImportant, pos);
}

u8 *MsImportantName(int a) {
    u8 *pos;
    KeyItemData *t = MsGetExcelData(a & 0xFFF, g_KernelImportant, &pos);
    return pos + t->name.parts[MsGetSaveConfigHiragana()].offset;
}

int MsImportantGet(int i) {
    i &= 0xFFF;
    if (i < 0x80) {
        int w = i / 16;
        int m = 1 << (i & 0xF);
        if (g_SaveData.history.keyItems[w] & m) {
            return 1;
        }
    }
    return 0;
}

void MsImportantSet(int i)
{
    i &= 0xFFF;
    if (i < 0x80) {
        g_SaveData.history.keyItems[i / 16] |= 1 << (i & 0xF);
    }
}

void MsImportantReset(int i)
{
    i &= 0xFFF;
    if (i < 0x80) {
        g_SaveData.history.keyItems[i / 16] &= ~(1 << (i & 0xF));
    }
}

int MsImportantFree(void) {
    if (g_KernelImportant != 0) {
        user_free(g_KernelImportant, MEM_OWNER_MASA);
        g_KernelImportant = 0;
    }
    return 0;
}

#ifndef FFX_BTL_EARLY
void MsWeaponNameInit(void) {
    g_WeaponNameTableSize = 0;
    g_WeaponNameTable = 0;
}
#endif

void MsWeaponNameRead(void)
{
    void *value0;

#ifdef FFX_BTL_EARLY
    GetCD()->selectGroup(0xD);
    g_WeaponNameTableSize = GetCD()->fileSize(0x1B);
#else
    g_WeaponNameTableSize = MsGetFileSize(0xD, 7, 0x1B);
    if (g_WeaponNameTable == 0)
#endif
    {
        Sg_MemSetAlign(0x40);
        value0 = user_malloc(g_WeaponNameTableSize, MEM_OWNER_MASA, g_MsWeaponNameMemLabel, -1);
        g_WeaponNameTable = value0;
        MsMemCheckRegist(value0, g_WeaponNameTableSize);
    }
    GetCD()->readFile(0x1B, g_WeaponNameTable, 0, 0);
#ifdef FFX_BTL_EARLY
    GetCD()->sync(0);
#endif
}

void MsWeaponNameFree(void) {
    if (g_WeaponNameTable != 0) {
        user_free(g_WeaponNameTable, MEM_OWNER_MASA);
        g_WeaponNameTable = 0;
    }
}

int MsGearHasAbility(SaveEquipment *r, u16 key)
{
    int i;

    for (i = 0; i < 4; i++) {
        if (r->abilities[i] == key) {
            return 1;
        }
    }
    return 0;
}

int MsWeaponNameNum(SaveEquipment *r)
{
    if (r->kind == 0) {
        return MsWeaponNameNum_Weapon(r);
    }
    return MsWeaponNameNum_Armor(r);
}

u8 *MsWeaponName(int index, int owner, int alt, u16 *nameId) {
    u8 *pos;
    u8 slot = owner;
    WeaponNameEntry *entry = MsGetExcelData(index & 0xFFF, g_WeaponNameTable, &pos);
    if (nameId != 0) {
        *nameId = entry->nameId[slot];
    }
    if (alt != 0) {
        return pos + entry->alternate[slot].offset;
    }
    return pos + entry->primary[slot].offset;
}

int MsWeaponNameNum_Weapon(SaveEquipment *r)
{
    int atk;
    int mag;
    int elem;
    int stat;

    atk = MsGearHasAbility(r, 0x8062);
    atk += MsGearHasAbility(r, 0x8063);
    atk += MsGearHasAbility(r, 0x8064);
    atk += MsGearHasAbility(r, 0x8065);
    mag = MsGearHasAbility(r, 0x8066);
    mag += MsGearHasAbility(r, 0x8067);
    mag += MsGearHasAbility(r, 0x8068);
    mag += MsGearHasAbility(r, 0x8069);
    elem = MsGearHasAbility(r, 0x801E);
    elem += MsGearHasAbility(r, 0x8022);
    elem += MsGearHasAbility(r, 0x8026);
    elem += MsGearHasAbility(r, 0x802A);
    stat = MsGearHasAbility(r, 0x802E);
    stat += MsGearHasAbility(r, 0x8036);
    stat += MsGearHasAbility(r, 0x803A);
    stat += MsGearHasAbility(r, 0x803E);
    stat += MsGearHasAbility(r, 0x8042);
    stat += MsGearHasAbility(r, 0x8046);
    stat += MsGearHasAbility(r, 0x804A);

    if ((((u8 *)r)[3] >> 2) & 1) {
        return 0x5000;
    }
    if ((((u8 *)r)[3] >> 3) & 1) {
        return 0x5001;
    }
    if (MsGearHasAbility(r, 0x807A)) {
        return 0x5002;
    }
    if (elem >= 4) {
        return 0x5003;
    }
    if (MsGearHasAbility(r, 0x8019)) {
        return 0x5004;
    }
    if (MsGearHasAbility(r, 0x800F) && MsGearHasAbility(r, 0x8013) && MsGearHasAbility(r, 0x8011)) {
        return 0x5005;
    }
    if (MsGearHasAbility(r, 0x800F) && MsGearHasAbility(r, 0x8011)) {
        return 0x5006;
    }
    if (MsGearHasAbility(r, 0x800E) && MsGearHasAbility(r, 0x8012)) {
        return 0x5007;
    }
    if (MsGearHasAbility(r, 0x800F)) {
        return 0x5008;
    }
    if (MsGearHasAbility(r, 0x800E)) {
        return 0x5009;
    }
    if (MsGearHasAbility(r, 0x8013)) {
        return 0x500A;
    }
    if (MsGearHasAbility(r, 0x8012)) {
        return 0x500B;
    }
    if (MsGearHasAbility(r, 0x8011)) {
        return 0x500C;
    }
    if (MsGearHasAbility(r, 0x8010)) {
        return 0x500D;
    }
#ifdef FFX_BTL_EARLY
    if (MsGearHasAbility(r, 0x807C) && MsGearHasAbility(r, 0x807D) &&
        MsGearHasAbility(r, 0x807E) && MsGearHasAbility(r, 0x807F)) {
        return 0x500E;
    }
#endif
    if (MsGearHasAbility(r, 0x800D)) {
        return 0x500F;
    }
    if (stat >= 4) {
        return 0x5010;
    }
#ifdef FFX_BTL_EARLY
    if (MsGearHasAbility(r, 0x807C) && MsGearHasAbility(r, 0x807D)) {
        return 0x5011;
    }
    if (MsGearHasAbility(r, 0x807E) && MsGearHasAbility(r, 0x807F)) {
        return 0x5012;
    }
#endif
    if (atk >= 4) {
        return 0x5013;
    }
    if (mag >= 4) {
        return 0x5014;
    }
    if (mag >= 3 && MsGearHasAbility(r, 0x8006)) {
        return 0x5015;
    }
    if (MsGearHasAbility(r, 0x800C)) {
        return 0x5016;
    }
    if (MsGearHasAbility(r, 0x801A)) {
        return 0x5017;
    }
    if (elem >= 3) {
        return 0x5018;
    }
    if (stat >= 3) {
        return 0x5019;
    }
    if ((MsGearHasAbility(r, 0x8003) || MsGearHasAbility(r, 0x8004)) && MsGearHasAbility(r, 0x8005)) {
        return 0x501A;
    }
    if (MsGearHasAbility(r, 0x8003) || MsGearHasAbility(r, 0x8004)) {
        return 0x501B;
    }
#ifdef FFX_BTL_EARLY
    if (MsGearHasAbility(r, 0x807C)) {
        return 0x501C;
    }
    if (MsGearHasAbility(r, 0x807D)) {
        return 0x501D;
    }
    if (MsGearHasAbility(r, 0x807E)) {
        return 0x501E;
    }
    if (MsGearHasAbility(r, 0x807F)) {
        return 0x501F;
    }
#endif
    if (MsGearHasAbility(r, 0x8005)) {
        return 0x5020;
    }
    if (MsGearHasAbility(r, 0x8006)) {
        return 0x5021;
    }
    if (MsGearHasAbility(r, 0x8007)) {
        return 0x5022;
    }
    if (MsGearHasAbility(r, 0x8001)) {
        return 0x5023;
    }
    if (MsGearHasAbility(r, 0x8002)) {
        return 0x5024;
    }
    if (MsGearHasAbility(r, 0x802E)) {
        return 0x5025;
    }
    if (MsGearHasAbility(r, 0x804A)) {
        return 0x5026;
    }
    if (MsGearHasAbility(r, 0x8036)) {
        return 0x5027;
    }
    if (MsGearHasAbility(r, 0x803A)) {
        return 0x5028;
    }
    if (MsGearHasAbility(r, 0x803E)) {
        return 0x5029;
    }
    if (MsGearHasAbility(r, 0x8042)) {
        return 0x502A;
    }
    if (MsGearHasAbility(r, 0x8046)) {
        return 0x502B;
    }
    if (atk >= 3) {
        return 0x502C;
    }
    if (mag >= 3) {
        return 0x502D;
    }
    if (elem >= 2) {
        return 0x502E;
    }
    stat = 0;
    if (MsGearHasAbility(r, 0x802E) || MsGearHasAbility(r, 0x802F)) {
        stat++;
    }
    if (MsGearHasAbility(r, 0x8036) || MsGearHasAbility(r, 0x8037)) {
        stat++;
    }
    if (MsGearHasAbility(r, 0x803A) || MsGearHasAbility(r, 0x803B)) {
        stat++;
    }
    if (MsGearHasAbility(r, 0x803E) || MsGearHasAbility(r, 0x803F)) {
        stat++;
    }
    if (MsGearHasAbility(r, 0x8042) || MsGearHasAbility(r, 0x8043)) {
        stat++;
    }
    if (MsGearHasAbility(r, 0x8046) || MsGearHasAbility(r, 0x8047)) {
        stat++;
    }
    if (MsGearHasAbility(r, 0x804A) || MsGearHasAbility(r, 0x804B)) {
        stat++;
    }
    if (stat >= 2) {
        return 0x502F;
    }
    if (MsGearHasAbility(r, 0x802F)) {
        return 0x5030;
    }
    if (MsGearHasAbility(r, 0x804B)) {
        return 0x5031;
    }
    if (MsGearHasAbility(r, 0x8037)) {
        return 0x5032;
    }
    if (MsGearHasAbility(r, 0x803B)) {
        return 0x5033;
    }
    if (MsGearHasAbility(r, 0x803F)) {
        return 0x5034;
    }
    if (MsGearHasAbility(r, 0x8043)) {
        return 0x5035;
    }
    if (MsGearHasAbility(r, 0x8047)) {
        return 0x5036;
    }
    if (MsGearHasAbility(r, 0x8000)) {
        return 0x5037;
    }
    if (MsGearHasAbility(r, 0x801E)) {
        return 0x5038;
    }
    if (MsGearHasAbility(r, 0x8022)) {
        return 0x5039;
    }
    if (MsGearHasAbility(r, 0x8026)) {
        return 0x503A;
    }
    if (MsGearHasAbility(r, 0x802A)) {
        return 0x503B;
    }
#ifndef FFX_BTL_EARLY
    if (MsGearHasAbility(r, 0x807C)) {
        return 0x501C;
    }
    if (MsGearHasAbility(r, 0x807D)) {
        return 0x501D;
    }
    if (MsGearHasAbility(r, 0x807E)) {
        return 0x501E;
    }
    if (MsGearHasAbility(r, 0x807F)) {
        return 0x501F;
    }
#endif
    if (((u8 *)r)[0xB] >= 4) {
        return 0x503C;
    }
    if (mag > 0 && atk > 0) {
        return 0x503D;
    }
    if (((u8 *)r)[0xB] >= 2) {
        return 0x503E;
    }
    if (MsGearHasAbility(r, 0x8068) || MsGearHasAbility(r, 0x8069)) {
        return 0x503F;
    }
    if (MsGearHasAbility(r, 0x8064) || MsGearHasAbility(r, 0x8065)) {
        return 0x5040;
    }
    if (MsGearHasAbility(r, 0x8067)) {
        return 0x5041;
    }
    if (MsGearHasAbility(r, 0x8066)) {
        return 0x5042;
    }
    if (MsGearHasAbility(r, 0x8063)) {
        return 0x5043;
    }
    if (MsGearHasAbility(r, 0x8062)) {
        return 0x5044;
    }
    if (MsGearHasAbility(r, 0x800B)) {
        return 0x5045;
    }
    return 0x5046;
}

int MsWeaponNameNum_Armor(SaveEquipment *r)
{
    int v_8008;
    int elem_eat;
    int elem_proof;
    int auto_buf;
    int stat_proof;
    int def_up;
    int mdef_up;
    int hp_up;
    int mp_up;
    int sos_buf;
    int auto_buf2;
    int n;

    v_8008 = MsGearHasAbility(r, 0x8008);
    v_8008 += MsGearHasAbility(r, 0x8009);
    v_8008 += MsGearHasAbility(r, 0x800A);
    elem_eat = MsGearHasAbility(r, 0x8021);
    elem_eat += MsGearHasAbility(r, 0x8025);
    elem_eat += MsGearHasAbility(r, 0x8029);
    elem_eat += MsGearHasAbility(r, 0x802D);
    elem_proof = MsGearHasAbility(r, 0x8020);
    elem_proof += MsGearHasAbility(r, 0x8024);
    elem_proof += MsGearHasAbility(r, 0x8028);
    elem_proof += MsGearHasAbility(r, 0x802C);
    auto_buf = MsGearHasAbility(r, 0x8054);
    auto_buf += MsGearHasAbility(r, 0x8055);
    auto_buf += MsGearHasAbility(r, 0x8057);
    auto_buf += MsGearHasAbility(r, 0x8058);
    stat_proof = MsGearHasAbility(r, 0x8030);
    stat_proof += MsGearHasAbility(r, 0x8034);
    stat_proof += MsGearHasAbility(r, 0x8038);
    stat_proof += MsGearHasAbility(r, 0x803C);
    stat_proof += MsGearHasAbility(r, 0x8040);
    stat_proof += MsGearHasAbility(r, 0x8044);
    stat_proof += MsGearHasAbility(r, 0x8048);
    stat_proof += MsGearHasAbility(r, 0x804C);
    stat_proof += MsGearHasAbility(r, 0x804E);
    stat_proof += MsGearHasAbility(r, 0x8050);
    stat_proof += MsGearHasAbility(r, 0x8052);
    def_up = MsGearHasAbility(r, 0x806A);
    def_up += MsGearHasAbility(r, 0x806B);
    def_up += MsGearHasAbility(r, 0x806C);
    def_up += MsGearHasAbility(r, 0x806D);
    mdef_up = MsGearHasAbility(r, 0x806E);
    mdef_up += MsGearHasAbility(r, 0x806F);
    mdef_up += MsGearHasAbility(r, 0x8070);
    mdef_up += MsGearHasAbility(r, 0x8071);
    hp_up = MsGearHasAbility(r, 0x8072);
    hp_up += MsGearHasAbility(r, 0x8073);
    hp_up += MsGearHasAbility(r, 0x8074);
    hp_up += MsGearHasAbility(r, 0x8075);
    mp_up = MsGearHasAbility(r, 0x8076);
    mp_up += MsGearHasAbility(r, 0x8077);
    mp_up += MsGearHasAbility(r, 0x8078);
    mp_up += MsGearHasAbility(r, 0x8079);
    sos_buf = MsGearHasAbility(r, 0x805E);
    sos_buf += MsGearHasAbility(r, 0x805F);
    sos_buf += MsGearHasAbility(r, 0x8060);
    sos_buf += MsGearHasAbility(r, 0x8061);
    auto_buf2 = MsGearHasAbility(r, 0x8059);
    auto_buf2 += MsGearHasAbility(r, 0x805A);
    auto_buf2 += MsGearHasAbility(r, 0x805B);
    auto_buf2 += MsGearHasAbility(r, 0x805C);
    auto_buf2 += MsGearHasAbility(r, 0x805D);

    if (MsGearHasAbility(r, 0x8017) && MsGearHasAbility(r, 0x8018)) {
        return 0x504A;
    }
#if !defined(FFX_BTL_EARLY)
    if (MsGearHasAbility(r, 0x8080)) {
        return 0x509E;
    }
#endif
    if (MsGearHasAbility(r, 0x8017)) {
        return 0x504B;
    }
    if (MsGearHasAbility(r, 0x8018)) {
        return 0x504C;
    }
    if (elem_eat >= 4) {
        return 0x504D;
    }
    if (elem_proof >= 4) {
        return 0x504E;
    }
    if (auto_buf >= 4) {
        return 0x504F;
    }
    if (v_8008 >= 3) {
        return 0x5050;
    }
    if (MsGearHasAbility(r, 0x8008) && MsGearHasAbility(r, 0x8009)) {
        return 0x5051;
    }
    if (stat_proof >= 4) {
        return 0x5052;
    }
    if (def_up >= 4) {
        return 0x5053;
    }
    if (mdef_up >= 4) {
        return 0x5054;
    }
    if (hp_up >= 4) {
        return 0x5055;
    }
    if (mp_up >= 4) {
        return 0x5056;
    }
    if (MsGearHasAbility(r, 0x8016)) {
        return 0x5057;
    }
    if (MsGearHasAbility(r, 0x8015)) {
        return 0x5058;
    }
    if (MsGearHasAbility(r, 0x801B) && MsGearHasAbility(r, 0x801C)) {
        return 0x5059;
    }
    n = auto_buf + MsGearHasAbility(r, 0x8056);
    if (n >= 3) {
        return 0x505A;
    }
    if (elem_eat >= 3) {
        return 0x505B;
    }
    if (MsGearHasAbility(r, 0x801B)) {
        return 0x505C;
    }
    if (MsGearHasAbility(r, 0x801C)) {
        return 0x505D;
    }
    if (MsGearHasAbility(r, 0x800A)) {
        return 0x505E;
    }
    if (MsGearHasAbility(r, 0x8009)) {
        return 0x505F;
    }
    if (sos_buf >= 4) {
        return 0x5060;
    }
    if (sos_buf + auto_buf2 >= 4) {
        return 0x5061;
    }
    if (stat_proof >= 3) {
        return 0x5062;
    }
    if (MsGearHasAbility(r, 0x801D)) {
        return 0x5063;
    }
    if (MsGearHasAbility(r, 0x8008)) {
        return 0x5064;
    }
    if (elem_proof >= 3) {
        return 0x5065;
    }
    if (sos_buf + auto_buf2 >= 3) {
        return 0x5066;
    }
    n = auto_buf + MsGearHasAbility(r, 0x8056);
    if (n >= 2) {
        return 0x5067;
    }
    if (sos_buf + auto_buf2 >= 2) {
        return 0x5068;
    }
    if (MsGearHasAbility(r, 0x8057) || MsGearHasAbility(r, 0x805C)) {
        return 0x5069;
    }
    if (MsGearHasAbility(r, 0x8056) || MsGearHasAbility(r, 0x805B)) {
        return 0x506A;
    }
    if (MsGearHasAbility(r, 0x8058) || MsGearHasAbility(r, 0x805D)) {
        return 0x506B;
    }
    if (MsGearHasAbility(r, 0x8054) || MsGearHasAbility(r, 0x8059)) {
        return 0x506C;
    }
    if (MsGearHasAbility(r, 0x8055) || MsGearHasAbility(r, 0x805A)) {
        return 0x506D;
    }
    if (MsGearHasAbility(r, 0x8007)) {
        return 0x506E;
    }
    if (def_up >= 3) {
        return 0x506F;
    }
    if (mdef_up >= 3) {
        return 0x5070;
    }
    if (hp_up >= 3) {
        return 0x5071;
    }
    if (mp_up >= 3) {
        return 0x5072;
    }
    n = 0;
    if (MsGearHasAbility(r, 0x8021) || MsGearHasAbility(r, 0x8020)) {
        n++;
    }
    if (MsGearHasAbility(r, 0x8025) || MsGearHasAbility(r, 0x8024)) {
        n++;
    }
    if (MsGearHasAbility(r, 0x8029) || MsGearHasAbility(r, 0x8028)) {
        n++;
    }
    if (MsGearHasAbility(r, 0x802D) || MsGearHasAbility(r, 0x802C)) {
        n++;
    }
    if (n >= 2) {
        return 0x5073;
    }
    if (stat_proof >= 2) {
        return 0x5074;
    }
    if (MsGearHasAbility(r, 0x8021)) {
        return 0x5075;
    }
    if (MsGearHasAbility(r, 0x8025)) {
        return 0x5076;
    }
    if (MsGearHasAbility(r, 0x8029)) {
        return 0x5077;
    }
    if (MsGearHasAbility(r, 0x802D)) {
        return 0x5078;
    }
    if (MsGearHasAbility(r, 0x8052) || MsGearHasAbility(r, 0x8053)) {
        return 0x5079;
    }
    if (MsGearHasAbility(r, 0x804E) || MsGearHasAbility(r, 0x804F)) {
        return 0x507A;
    }
    if (MsGearHasAbility(r, 0x8050) || MsGearHasAbility(r, 0x8051)) {
        return 0x507B;
    }
    if (MsGearHasAbility(r, 0x804C) || MsGearHasAbility(r, 0x804D)) {
        return 0x507C;
    }
    if (MsGearHasAbility(r, 0x8030) || MsGearHasAbility(r, 0x8031)) {
        return 0x507D;
    }
    if (MsGearHasAbility(r, 0x8034) || MsGearHasAbility(r, 0x8035)) {
        return 0x507E;
    }
    if (MsGearHasAbility(r, 0x8038) || MsGearHasAbility(r, 0x8039)) {
        return 0x507F;
    }
    if (MsGearHasAbility(r, 0x803C) || MsGearHasAbility(r, 0x803D)) {
        return 0x5080;
    }
    if (MsGearHasAbility(r, 0x8040) || MsGearHasAbility(r, 0x8041)) {
        return 0x5081;
    }
    if (MsGearHasAbility(r, 0x8044) || MsGearHasAbility(r, 0x8045)) {
        return 0x5082;
    }
    if (MsGearHasAbility(r, 0x8048) || MsGearHasAbility(r, 0x8049)) {
        return 0x5083;
    }
    if (MsGearHasAbility(r, 0x8020) || MsGearHasAbility(r, 0x801F)) {
        return 0x5084;
    }
    if (MsGearHasAbility(r, 0x8024) || MsGearHasAbility(r, 0x8023)) {
        return 0x5085;
    }
    if (MsGearHasAbility(r, 0x8028) || MsGearHasAbility(r, 0x8027)) {
        return 0x5086;
    }
    if (MsGearHasAbility(r, 0x802C) || MsGearHasAbility(r, 0x802B)) {
        return 0x5087;
    }
    if (MsGearHasAbility(r, 0x805E)) {
        return 0x5088;
    }
    if (MsGearHasAbility(r, 0x8061)) {
        return 0x5089;
    }
    if (MsGearHasAbility(r, 0x8060)) {
        return 0x508A;
    }
    if (MsGearHasAbility(r, 0x805F)) {
        return 0x508B;
    }
    if (hp_up + mp_up >= 4) {
        return 0x508C;
    }
    if (r->slots >= 4) {
        return 0x508D;
    }
    if (def_up > 0 && mdef_up > 0) {
        return 0x508E;
    }
    if (def_up >= 2) {
        return 0x508F;
    }
    if (mdef_up >= 2) {
        return 0x5090;
    }
    if (hp_up >= 2) {
        return 0x5091;
    }
    if (mp_up >= 2) {
        return 0x5092;
    }
    if (MsGearHasAbility(r, 0x806C) || MsGearHasAbility(r, 0x806D)) {
        return 0x5093;
    }
    if (MsGearHasAbility(r, 0x8070) || MsGearHasAbility(r, 0x8071)) {
        return 0x5094;
    }
    if (MsGearHasAbility(r, 0x8078) || MsGearHasAbility(r, 0x8079)) {
        return 0x5095;
    }
    if (MsGearHasAbility(r, 0x8074) || MsGearHasAbility(r, 0x8075)) {
        return 0x5096;
    }
    if (r->slots >= 3) {
        return 0x5097;
    }
    if (MsGearHasAbility(r, 0x806A) || MsGearHasAbility(r, 0x806B)) {
        return 0x5098;
    }
    if (MsGearHasAbility(r, 0x806E) || MsGearHasAbility(r, 0x806F)) {
        return 0x5099;
    }
    if (MsGearHasAbility(r, 0x8076) || MsGearHasAbility(r, 0x8077)) {
        return 0x509A;
    }
    if (MsGearHasAbility(r, 0x8072) || MsGearHasAbility(r, 0x8073)) {
        return 0x509B;
    }
    if (r->slots >= 2) {
        return 0x509C;
    }
    return 0x509D;
}
