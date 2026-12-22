#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
struct Chr;
extern struct Chr *D_01B00450;
extern int D_01B00458;
extern HeapCfg *D_01B00474;
extern HeapMgr D_01B00478;
extern Slot80 D_01B006B0;
extern float D_01B00BE0[4];
extern char D_01B02B60[];


extern int func_01B01EB0(char *, ...);
struct Chr;
struct Vec4;
extern void func_00107428(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);

int func_01B016E8(void)
{
    func_01B01EB0(D_01B02B60, D_01B00458);
    D_006A3924 = &D_01B00478;
    func_00267658(&D_01B006B0, 0x1000, D_01B00474->parts[1], 1);
    D_01B006B0.pose.position.x = 0.0f;
    D_01B006B0.pose.position.y = 0.0f;
    D_01B006B0.pose.position.z = 0.0f;
    D_01B006B0.pose.position.w = 1.0f;
    D_01B006B0.pose.angles[0] = 0;
    D_01B006B0.pose.angles[1] = 0;
    D_01B006B0.pose.angles[2] = 0;
    D_01B006B0.pose.angles[3] = 1;
    D_01B006B0.pose.scale[2] = D_01B006B0.pose.scale[1] = D_01B006B0.pose.scale[0] = 0.125f;
    D_01B006B0.pose.scale[3] = 1.0f;
    return 1;
}

int func_01B01798(void)
{
    D_006A3924 = &D_01B00478;
    func_001AACA0(&D_006A3A70);
    func_001A9EE0(&D_006A3970);
    func_00107428(D_01B00450, 0xB, 0, (struct Vec4 *)D_01B00BE0);
    D_01B006B0.pose.position.x = D_01B00BE0[0];
    D_01B006B0.pose.position.y = D_01B00BE0[1];
    D_01B006B0.pose.position.z = D_01B00BE0[2];
    func_002675B0(&D_01B006B0);
    func_002DCE38(&D_006A39B0, &D_006A3970, &D_006A3930);
    func_002DCE38(&D_006A3AB0, &D_006A3A70, &D_006A39B0);
    D_006A3924 = &D_01B00478;
    return func_00267FA0(&D_01B006B0, PARTICLE_STEP_CALLBACKS) == 0;
}
