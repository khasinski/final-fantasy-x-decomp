#include "shared/draw/packet/gs_packet.h"
#include "shared/math/effect_interpolation.h"
#include "ffx/gs_psm.h"
#include "vu0.h"

#include "shared/camera/scene_camera.h"
#include "shared/draw/vu0_overlay.h"
extern int g_camera_marker_enabled;
extern float g_camera_marker_triangle[3][4], g_camera_marker_yaw;
extern void effect_copy_screen_camera_mtx(void *, void *);
extern SceneCamera *scene_camera_get_slot(int);
extern int sceVu0ClipScreen3(void *, void *, void *);

#define MARKER_PRIM (3 | 8)     /* a triangle with smooth colours */

/* Transform a homogeneous point and divide xyz by its projected w. */
static inline void project_point(float *dst, void *m, float *src)
{
    OVL_PROJECT_POINT(dst, m, src);
}

/* Convert projected coordinates to GS XYZ fixed-point representation. */
static inline void pack_xyz(Qword *dst, float *src)
{
    OVL_FTOI4XY(dst, src);
}

void effect_camera_draw_debug_marker(void) {
    float local[4][4], projection[4][4], view[4][4], screen[3][4];
    Qword *p;
    DmaChannel *channel;
    SceneCamera *camera;
    int i;
    if (!g_camera_marker_enabled)
        return;
    sceGsSyncPath(0, 0);
    channel = sceDmaGetChan(2);
    effect_copy_screen_camera_mtx(projection, view);
    camera = scene_camera_get_slot(-1);
    /* Two registers, then three times colour and corner. */
    p = GS_PACKET;
    p->q = 0;
    p->w[0] = 0x70000000 | (1 + 2 + 3 * 2);
    p++;
    p->q = 0;
    p->d[0] = SCE_GIF_SET_TAG(1, 1, 1, MARKER_PRIM, 0, 8);
    p->d[1] = 0x515151EE;
    p++;
    GS_PACKET_ADD(p, SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 3), GS_REG_TEST_1);
    GS_PACKET_ADD(p, SCE_GS_SET_ZBUF(0x108, SCE_GS_PSMZ24, 0), GS_REG_ZBUF_1);
    g_camera_marker_yaw = wrapped_angle(g_camera_marker_yaw + 0.1f);
    sceVu0UnitMatrix(local);
    sceVu0RotMatrixY(local, local, g_camera_marker_yaw);
    MMI_COPY_VEC_A3(local[3], camera->ref);
    if (camera->useMatrix == 1)
        sceVu0ApplyMatrix(local[3], camera->transform, local[3]);
    sceVu0MulMatrix(local, view, local);
    sceVu0MulMatrix(local, projection, local);
    for (i = 0; i < 3; i++) {
        p->w[2] = p->w[1] = p->w[0] = 192;
        p->w[3] = 128;
        p++;
        project_point(screen[i], local, g_camera_marker_triangle[i]);
        pack_xyz(p, screen[i]);
        p++;
    }
    if (!sceVu0ClipScreen3(screen[0], screen[1], screen[2])) {
        GS_PACKET_SEND(channel);
    }
}
