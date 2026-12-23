#ifndef FFX_W10_H

#define FFX_W10_H

#include "common.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"

#define GS_CSR (*(volatile s64 *)0x12001000) /* volatile: GS CSR (HW MMIO) */

/* ---- c_2D1D68: EE kernel thread/semaphore wrappers (SDK layouts) ---- */
/* clamp a mode index into 0..2 */
#define W10_CLAMP_IDX(a) ((a) < 0 ? 0 : ((a) < 3 ? (a) : 2))

typedef struct W10AnimHdr {
    s16 count;
    s16 ids[15];
    u8 data[1];
} W10AnimHdr;

struct HeapCfg;
/* Shape of a model resource. The table and its shapes are addresses, or offsets from the header before the file is relocated. */
void *op_oef2_entry_link(struct HeapCfg *resource, int index);

int op_file_read(const char *path, void *buffer);

/* Interrupt handler registration. */
extern int g_TkVsyncHandlerId;
int DisableIntc(int irq);
void RemoveIntcHandler(int irq, int handler_id);
int EnableIntc(int irq);
int AddIntcHandler(int irq, void (*handler)(void), int priority);

#endif
