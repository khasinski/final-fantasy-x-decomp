#ifndef FFX_SCRIPT_SLOT_H
#define FFX_SCRIPT_SLOT_H

struct ScriptWork;

/* func_0026ABD8 dispatches the active particle table by callbackIndex. */
typedef void (*ScriptSlotCallback)(struct ScriptWork *base, int arg);
extern ScriptSlotCallback *g_pppSlotCallbackTable;

/* The part walker passes the caller's context to each live script. */
struct PppMngFull;
typedef void (*PartCallback)(struct ScriptWork *work, void *context);
void func_00268610(struct PppMngFull *owner, PartCallback *table, void *context);

#endif
