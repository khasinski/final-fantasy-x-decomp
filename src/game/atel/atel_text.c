/* tu_071 0x13a7e0-0x13a940: low; ~TOSetHideSubtitleFlag (config/tu_map.tsv) */
/* Looks up message texts by number in the text tables of the current script controller. Each entry holds the offsets
 * of two strings and an options value; a second table with alternate texts is the one used when the English setting
 * of the save is on. The message natives take the window texts and options from here; without a table the text is a
 * shared empty message. */
#include "common.h"
#include "ffx/atel_expansion.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"

char *AtelGetTextEntryString(AtelTextEntry *p, int i) {
    AtelTextEntry *entry = &p[i];

    return (char *)p + entry->offset;
}

char *AtelGetTextEntryAltString(AtelTextEntry *p, int i) {
    int offset = i * (int)sizeof(*p) | (int)offsetof(AtelTextEntry, secondaryOffset);

    return (char *)p + *(u16 *)((char *)p + offset);
}

int AtelGetTextEntryOptions(AtelTextEntry *p, int i) {
    AtelTextEntry *entry = &p[i];

    return entry->options;
}

#ifdef FFX_TARGET_JP
extern const char g_AtelBrokenTextFmt[];

void func_00139FD0(void) {
}

void AtelTextCheckBroken(int id, int index) {
    if (g_AtelCurCtrlWork->messages && !((s8 *)g_AtelCurCtrlWork->messages)[0xE8]) {
        printf(g_AtelBrokenTextFmt, id, index);
    }
}

void func_0013A010(void) {
}

/* JP selects either string within one table. Later builds can also
 * select a separate table of translated messages. */
char *Msg_Get(int idx, int mode) {
    void *t = AtelGetCurCtrlWork()->messages;
#else
char *Msg_Get(int idx, int mode, int which) {
    EvGameState *g = AtelGetCurCtrlWork();
    void *t = which ? g->alternateMessages : g->messages;
#endif

    if (t != 0) {
        t = mode ? AtelGetTextEntryAltString(t, idx) : AtelGetTextEntryString(t, idx);
    } else {
        t = g_AtelEmptyMessage;
    }
    return t;
}

#ifdef FFX_TARGET_JP
char *Msg_Text(int a) {
    return Msg_Get(a, 0);
}

char *Msg_Text1(int a) {
    return Msg_Get(a, 1);
}

int AtelGetMessageOptions(int i) {
#else
char *Msg_Text(int a) {
    return Msg_Get(a, 0, 0);
}

char *Msg_TextAlt(int a) {
    return Msg_Get(a, 1, 0);
}

char *Msg_Text1(int a) {
    return Msg_Get(a, 0, 1);
}

int AtelGetMessageOptions(int i, int unused) {
#endif
    EvGameState *g = AtelGetCurCtrlWork();

    return g->messages ? AtelGetTextEntryOptions(g->messages, i) : 0;
}
