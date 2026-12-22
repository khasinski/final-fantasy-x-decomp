#ifndef FFX_S3_H
#define FFX_S3_H
#include "ffx/types.h"
#include "ffx/battle_excel.h"

extern PlayerCommandData g_MsPlayerCommandData;
u8 *MsImportantName(int a);
void MsSetDamageMotion(int id, int v, int z);
int MsSetChrEffect8();
void MsEffectSignalHit(int id, BtlChr *c);
void MsEffectSignalDamage(int id, BtlChr *c, int a);
void MsEffectSignalMotion(int id, BtlChr *c, int a);
void MsEffectSignalAvoid(int id, BtlChr *c);
void TOBtlCloseSimpleHelpMes(void);
int TOBtlDrawGetLimitTypeMessageWindow(int a, int b);
int TOBtlDrawGetItemMessageWindow(int a, int b);
int TOBtlDrawGetMoneyMessageWindow(int a);
int TOBtlDrawFirstStrikePlayerMessageWindow(void);
int TOBtlDrawFirstStrikeEnemyMessageWindow(void);
int TOBtlDrawLearningMessageWindow(int a, int b);
extern BattleExcelFile g_BtlMenuTextEntry16;
extern BattleExcelFile g_BtlMenuTextEntry14;
extern BattleExcelFile g_BtlMenuTextEntry15;
int MsResetChrPos(int id, BtlChr *c);
int MsEffectResetMotionDisable(BtlChr *c);
s32 msResetHeadTarget(BtlChr *c);

#endif
