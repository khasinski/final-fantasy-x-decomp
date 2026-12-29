#include "shared/ego/node/short_visit.h"
#include "shared/ego/camera/screen_blur.h"
#include "shared/draw/blur/blur_pkt.h"

extern u8 *g_ego_packet_ptr;

void *Sg_GetDBuffDC(s32 *p);
void op_packet_add_ot_model(void *pkt, u32 qwc, s32 pri, s32 flag);

void EgdBlur_visit(EgoShortVisit *visit) {
    BlurPktParams p;
    s32 dbIdx;
    EgdBlur *blur;
    u8 *dbuf;
    u8 *base;

    EgoVisitShortChildren(visit);

    blur = (EgdBlur *)visit->cur;
    if (blur->alpha != 0) {
        dbuf = (u8 *)Sg_GetDBuffDC(&dbIdx);
        blur = (EgdBlur *)visit->cur;
        base = g_ego_packet_ptr;
        p.frame = *(unsigned long *)(dbuf + ((dbIdx + blur->bufferOffset) & 1) * 40 + 16);
        p.pkt = base + 16;
        p.xyoff = *(unsigned long *)(dbuf + 128);
        p.ctx = 0;
        p.alpha = 68;
        p.pos.x = 255.5f;
        p.pos.y = 111.5f;
        p.col[0] = 128;
        p.col[1] = 128;
        p.col[2] = 128;
        p.col[3] = blur->alpha;
        p.zoom = blur->zoom;
        build_blur_pkt(&p);
        op_packet_add_ot_model(base, (u32)(p.pkt - base) >> 4, 4096, 0);
        g_ego_packet_ptr = p.pkt;
    }
}
