/* Battle-effect overlay 09345: 0x01B00648..0x01B00A20 */
#include "rcef_overlay.h"
#include "vu0.h"

extern float g_projectile_landing_positions[4][4];
extern int g_volley_target_ids[2];

void rcefGetChrElemOff(int chr, int bone, float *out);
float rcVec3fLength(Vec4 *v);
void rcefGetChrMatrixOpt(int chr, int idx, float *out_mat);
int rand(void);

void all_attack_ready_seq(W3Task *t);

#define VEC3_ADD(d, a, b) RC_VEC3_ADD(d, a, b)

#define VEC3_SCALE_BITS(d, s, bits) \
    __asm__ volatile("lqc2 $vf31, 0(%1)\n\tqmtc2 %2, $vf30\n\tvmulx.xyz $vf31, $vf31, $vf30\n\tsqc2 $vf31, 0(%0)" \
                     : : "r"(d), "r"(s), "r"(bits) : "memory")

#define RAND_SCALE() ((float)rand() * 4.6566128730773926e-10f * 0.4f + 1.0f)

void all_attack_init_targets_seq(W3Task *t)
{
    float p0[4];
    float p1[4];
    float vx[4];
    float vx2[4];
    float vz[4];
    float vz2[4];
    float mat[4][4];
    int caster = g_RcefMainCtx.caster;
    int t0 = g_RcefMainCtx.targets[0];
    int t1 = g_RcefMainCtx.targets[g_RcefMainCtx.target_count - 1];
    float half_len;
    float r;

    rcefGetChrElemOff(caster, 0x18, p0);
    rcefGetChrElemOff(caster, 0x25, p1);
    VEC3_SUB(p0, p0, p1);
    half_len = rcVec3fLength((Vec4 *)p0) * 0.5f;

    rcefGetChrMatrixOpt(t0, 0, &mat[0][0]);
    g_volley_target_ids[0] = t0;
    VEC3_SCALE(vx, mat[0], half_len);
    VEC3_SCALE(vz, mat[2], -20.0f);
    r = RAND_SCALE();
    VEC3_SCALE(vx2, vx, r);
    r = RAND_SCALE();
    VEC3_SCALE(vx, vx, r);
    r = RAND_SCALE();
    VEC3_SCALE(vz2, vz, r);
    r = RAND_SCALE();
    VEC3_SCALE(vz, vz, r);
    VEC3_ADD(g_projectile_landing_positions[0], vz, mat[3]);
    VEC3_SUB(g_projectile_landing_positions[0], g_projectile_landing_positions[0], vx);
    VEC3_ADD(g_projectile_landing_positions[1], vx2, vz2);
    VEC3_ADD(g_projectile_landing_positions[1], g_projectile_landing_positions[1], mat[3]);

    rcefGetChrMatrixOpt(t1, 0, &mat[0][0]);
    g_volley_target_ids[1] = t1;
    VEC3_SCALE(vx, mat[0], half_len);
    VEC3_SCALE(vz, mat[2], -20.0f);
    r = RAND_SCALE();
    VEC3_SCALE(vx2, vx, r);
    r = RAND_SCALE();
    VEC3_SCALE(vx, vx, r);
    r = RAND_SCALE();
    VEC3_SCALE(vz2, vz, r);
    r = RAND_SCALE();
    VEC3_SCALE(vz, vz, r);
    VEC3_ADD(g_projectile_landing_positions[2], vz, mat[3]);
    VEC3_SUB(g_projectile_landing_positions[2], g_projectile_landing_positions[2], vx);
    VEC3_ADD(g_projectile_landing_positions[3], vx2, vz2);
    VEC3_ADD(g_projectile_landing_positions[3], g_projectile_landing_positions[3], mat[3]);

    rcefTaskSetSeq(t, all_attack_ready_seq);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}
