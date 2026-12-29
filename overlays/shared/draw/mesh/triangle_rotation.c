/* Shared 09128-family VU0 renderer state helpers (264 B). */

#include "shared/math/vector_types.h"
#include "shared/math/effect_interpolation.h"

extern Vec4 g_rot_vec;
extern void *g_pkt_base;
extern void *g_env_tri_packet_ptr;

void vu0_env_tri_set_pkt_buf(void *pkt)
{
    g_pkt_base = pkt;
    g_env_tri_packet_ptr = pkt;
}

void vu0_env_tri_set_rot(float x, float y)
{
    g_rot_vec.x = x;
    g_rot_vec.y = y;
    g_rot_vec.z = 0.0f;
    g_rot_vec.w = 0.0f;
}

void vu0_env_tri_add_rot(float dx, float dy)
{
    g_rot_vec.x = wrapped_angle(g_rot_vec.x + dx);
    g_rot_vec.y = wrapped_angle(g_rot_vec.y + dy);
}
