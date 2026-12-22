#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern u8 D_01B08A50[];

extern void func_01B02CC0(int);
extern void effect_target_set_org_mtx(int, int);
extern void func_01B03448(int);
extern void effect_motion_seq_end(void *, int);
extern void particle_mgr_free_all(void *);
extern void func_01B06298(void);

void ovl_09644_1478(void)
{
    Ch_Dispose(effect_target_get_handle(2));
    func_01B03448(0x3016);
    effect_target_set_org_mtx(0, 0);
    effect_target_set_org_mtx(-1, 0);
    effect_target_set_org_mtx(1, 0);
    effect_motion_seq_end(D_01B08A50, 0);
    effect_target_set_visible(0, 1);
    func_01B02CC0(1);
    effect_target_set_visible(-1, 1);
    Sg_SetFocus(0, 0);
    Sg_SetFocus(1, 0);
    func_01B06298();
    particle_mgr_free_all(D_01B08948);
}
