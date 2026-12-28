/* tu_290 0x26ac38-0x26b218: low; unk_26AC38 (config/tu_map.tsv) */
/* Particle programs that animate a value of four numbers in the work area of an object, as floats, 32-bit or 16-bit
 * integers. When the time of an event comes, its numbers are added to the value, or to a rate that is added to the
 * value every frame. The matching clear functions reset the value or the rate. */
#include "common.h"
#include "vu0.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_work_ext.h"

void pppFloat4KeyAdd(char *a0, int *a1, char *a2) {
    char *p;
    int *q;
    int off;

    if (g_pppUpdatePaused == 0 && a1[0] == *(int *)(a0 + 0xC)) {
        q = a1 + 4;
        off = **(int **)(a2 + 0xC) + 0xA0;
        p = a0 + off;
        VU0_ADD_XYZW_VF10(p, p, q);
    }
}

void pppFloat4KeyClear(char *a0, char *a1) {
    a0 += **(int **)(a1 + 0xC) + 0xA0;
    VU0_STORE_UNIT_W_NOP(a0);
}

void pppFloat4KeyIntegrate(char *a0, int *a1, char *a2) {
    int *offs = *(int **)(a2 + 0xC);
    char *p0 = a0 + (offs[0] + 0xA0);
    char *p1 = a0 + (offs[1] + 0xA0);

    if (g_pppUpdatePaused == 0) {
        if (a1[0] == *(int *)(a0 + 0xC)) {
            int *q = a1 + 4;
            VU0_ADD_XYZW_VF10(p1, p1, q);
        }
        VU0_ADD_XYZW_VF10(p0, p0, p1);
    }
}

void pppFloat4KeyClearRate(char *a0, char *a1) {
    a0 += (*(int **)(a1 + 0xC))[1] + 0xA0;
    VU0_STORE_UNIT_W_NOP(a0);
}

void pppFloat4KeyIntegrateB(char *a0, int *a1, char *a2) {
    int *offs = *(int **)(a2 + 0xC);
    char *p0 = a0 + (offs[0] + 0xA0);
    char *p1 = a0 + (offs[1] + 0xA0);

    if (g_pppUpdatePaused == 0) {
        if (a1[0] == *(int *)(a0 + 0xC)) {
            int *q = a1 + 4;
            VU0_ADD_XYZW_VF10(p1, p1, q);
        }
        VU0_ADD_XYZW_VF10(p0, p0, p1);
    }
}

void pppFloat4KeyClearRateB(char *a0, char *a1) {
    a0 += (*(int **)(a1 + 0xC))[1] + 0xA0;
    VU0_STORE_UNIT_W_NOP(a0);
}

void pppInt4KeyAdd(char *a0, int *a1, char *a2) {
    char *p;
    int *q;
    int off;

    if (g_pppUpdatePaused == 0 && a1[0] == *(int *)(a0 + 0xC)) {
        q = a1 + 4;
        off = **(int **)(a2 + 0xC) + 0xA0;
        p = a0 + off;
        mmi_add_s32x4(p, p, q);
    }
}

void pppInt4KeyClear(char *a0, char *a1) {
    a0 += **(int **)(a1 + 0xC) + 0xA0;
    MMI_SQ_ZERO(0, a0);
}

void pppInt4KeyIntegrate(char *a0, int *a1, char *a2) {
    int *offs = *(int **)(a2 + 0xC);
    char *p0 = a0 + (offs[0] + 0xA0);
    char *p1 = a0 + (offs[1] + 0xA0);

    if (g_pppUpdatePaused == 0) {
        if (a1[0] == *(int *)(a0 + 0xC)) {
            int *q = a1 + 4;
            mmi_add_s32x4(p1, p1, q);
        }
        mmi_add_s32x4(p0, p0, p1);
    }
}

void pppInt4KeyClearRate(char *a0, char *a1) {
    a0 += (*(int **)(a1 + 0xC))[1] + 0xA0;
    MMI_SQ_ZERO(0, a0);
}

void pppInt4KeyIntegrateB(char *a0, int *a1, char *a2) {
    int *offs = *(int **)(a2 + 0xC);
    char *p0 = a0 + (offs[0] + 0xA0);
    char *p1 = a0 + (offs[1] + 0xA0);

    if (g_pppUpdatePaused == 0) {
        if (a1[0] == *(int *)(a0 + 0xC)) {
            int *q = a1 + 4;
            mmi_add_s32x4(p1, p1, q);
        }
        mmi_add_s32x4(p0, p0, p1);
    }
}

void pppInt4KeyClearRateB(char *a0, char *a1) {
    a0 += (*(int **)(a1 + 0xC))[1] + 0xA0;
    MMI_SQ_ZERO(0, a0);
}

void pppFloat4Key2Add(char *a0, int *a1, char *a2) {
    char *p;
    int *q;
    int off;

    if (g_pppUpdatePaused == 0 && a1[0] == *(int *)(a0 + 0xC)) {
        q = a1 + 4;
        off = **(int **)(a2 + 0xC) + 0xA0;
        p = a0 + off;
        VU0_ADD_XYZW_VF10(p, p, q);
    }
}

void pppFloat4Key2Clear(char *a0, char *a1) {
    a0 += **(int **)(a1 + 0xC) + 0xA0;
    VU0_STORE_UNIT_W_NOP(a0);
}

void pppFloat4Key2Integrate(char *a0, int *a1, char *a2) {
    int *offs = *(int **)(a2 + 0xC);
    char *p0 = a0 + (offs[0] + 0xA0);
    char *p1 = a0 + (offs[1] + 0xA0);

    if (g_pppUpdatePaused == 0) {
        if (a1[0] == *(int *)(a0 + 0xC)) {
            int *q = a1 + 4;
            VU0_ADD_XYZW_VF10(p1, p1, q);
        }
        VU0_ADD_XYZW_VF10(p0, p0, p1);
    }
}

void pppFloat4Key2ClearRate(char *a0, char *a1) {
    a0 += (*(int **)(a1 + 0xC))[1] + 0xA0;
    VU0_STORE_UNIT_W_NOP(a0);
}

void pppFloat4Key2IntegrateB(char *a0, int *a1, char *a2) {
    int *offs = *(int **)(a2 + 0xC);
    char *p0 = a0 + (offs[0] + 0xA0);
    char *p1 = a0 + (offs[1] + 0xA0);

    if (g_pppUpdatePaused == 0) {
        if (a1[0] == *(int *)(a0 + 0xC)) {
            int *q = a1 + 4;
            VU0_ADD_XYZW_VF10(p1, p1, q);
        }
        VU0_ADD_XYZW_VF10(p0, p0, p1);
    }
}

void pppFloat4Key2ClearRateB(char *a0, char *a1) {
    a0 += (*(int **)(a1 + 0xC))[1] + 0xA0;
    VU0_STORE_UNIT_W_NOP(a0);
}

void pppShort4KeyAdd(char *a0, int *a1, char *a2) {
    char *p;
    int *q;
    int off;

    if (g_pppUpdatePaused == 0 && a1[0] == *(int *)(a0 + 0xC)) {
        q = a1 + 2;
        off = **(int **)(a2 + 0xC) + 0xA0;
        p = a0 + off;
        mmi_add_s16x4(p, p, q);
    }
}

void pppShort4KeyClear(char *a0, char *a1) {
    a0 += **(int **)(a1 + 0xC) + 0xA0;
    MMI_SD_ZERO_NOP(a0);
}

void pppShort4KeyIntegrate(char *a0, int *a1, char *a2) {
    int *offs = *(int **)(a2 + 0xC);
    char *p0 = a0 + (offs[0] + 0xA0);
    char *p1 = a0 + (offs[1] + 0xA0);

    if (g_pppUpdatePaused == 0) {
        if (a1[0] == *(int *)(a0 + 0xC)) {
            int *q = a1 + 2;
            mmi_add_s16x4(p1, p1, q);
        }
        mmi_add_s16x4(p0, p0, p1);
    }
}

void pppShort4KeyClearRate(char *a0, char *a1) {
    a0 += (*(int **)(a1 + 0xC))[1] + 0xA0;
    MMI_SD_ZERO_NOP(a0);
}

void pppShort4KeyIntegrateB(char *a0, int *a1, char *a2) {
    int *offs = *(int **)(a2 + 0xC);
    char *p0 = a0 + (offs[0] + 0xA0);
    char *p1 = a0 + (offs[1] + 0xA0);

    if (g_pppUpdatePaused == 0) {
        if (a1[0] == *(int *)(a0 + 0xC)) {
            int *q = a1 + 2;
            mmi_add_s16x4(p1, p1, q);
        }
        mmi_add_s16x4(p0, p0, p1);
    }
}

void pppShort4KeyClearRateB(char *a0, char *a1) {
    a0 += (*(int **)(a1 + 0xC))[1] + 0xA0;
    MMI_SD_ZERO_NOP(a0);
}
