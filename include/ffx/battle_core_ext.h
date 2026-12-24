#ifndef FFX_S3_H
#define FFX_S3_H
#include "ffx/types.h"
#include "ffx/battle_excel.h"

extern PlayerCommandData g_MsPlayerCommandData;
void MsSetDamageMotion(int id, int v, int z);
int MsSetChrEffect8(int a, int b, int c, int unused);
void MsEffectSignalHit(int id, BtlChr *c);
void MsEffectSignalDamage(int id, BtlChr *c, int a);
void MsEffectSignalMotion(int id, BtlChr *c, int a);
void MsEffectSignalAvoid(int id, BtlChr *c);
void TOBtlCloseSimpleHelpMes(void);
int TOBtlDrawGetLimitTypeMessageWindow(int chr, int mode);
int TOBtlDrawGetItemMessageWindow(int item, int count);
int TOBtlDrawGetMoneyMessageWindow(int gil);
int TOBtlDrawFirstStrikePlayerMessageWindow(void);
int TOBtlDrawFirstStrikeEnemyMessageWindow(void);
int TOBtlDrawLearningMessageWindow(int chr, int command);
extern BattleExcelFile g_BtlMenuTextEntry16;
extern BattleExcelFile g_BtlMenuTextEntry14;
extern BattleExcelFile g_BtlMenuTextEntry15;
int MsResetChrPos(int id, BtlChr *c);

#endif
