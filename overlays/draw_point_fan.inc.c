#include "p6_overlay.h"
#include "vu0.h"
#include "vu0_overlay.h"

extern unsigned char *g_ego_packet_ptr;
extern float g_ego_camera_mtx[][4], g_ego_screen_mtx[][4], FAN_OFFSET_Y;
extern void *Sg_GetDBuffDC(int *);
extern void op_packet_add_ot_model(void *, int, int, int);

typedef struct {
    unsigned long frame;
    u8 pad08[0x170 - 8];
} DrawEnvironment;

typedef struct {
    u8 pad00[0x60];
    DrawEnvironment draw[2];
} DoubleBuffer;

typedef union {
    u_long128 ul128;
    unsigned long ul64[2];
    unsigned int ui32[4];
} FanQw;

typedef struct {
    u8 pad[36];
    EgoFloat4 *points[2];
    u16 count[2];
} PointLists;
typedef struct {
    EgoNode node;
    PointLists *lists;
    u16 radius;
} FanNode;
typedef struct {
    EgoFloat4 position, color;
    u8 pad20[8];
    float (*projection)[4];
    int depth;
    EgoFloat4 offset;
    unsigned long texture;
    float dimensions[2];
    float center[4];
    float (*view)[4];
    u8 *packet;
    u8 clipped;
} FanParams;


void DRAW_FAN(EgoIter *it)
{
    float local[4][4] __attribute__((aligned(16)));
    float projection[4][4] __attribute__((aligned(16)));
    FanParams p;
    int depth[4] __attribute__((aligned(16)));
    EgoNode *parent = it->cur, *child;
    FanNode *node;
    int group, i, db;
    DoubleBuffer *env;
    unsigned long frame;
    if (parent->mark == it->mark) {
        it->done = 0;
    } else {
        for (child = parent->last; child != parent;) {
            it->cur = child;
            child = child->prev;
            it->cur->klass->methods[EGO_NODE_VISIT].visit(it);
        }
        it->cur = parent;
        parent->mark = it->mark;
        it->done = 1;
    }
    if (!(it->done & 1)) return;
    node = (FanNode *)it->cur;
    local[0][1] = 0.0f;
    local[0][2] = 0.0f;
    local[0][3] = 0.0f;
    local[1][0] = 0.0f;
    local[1][2] = 0.0f;
    local[1][3] = 0.0f;
    local[2][0] = 0.0f;
    local[2][1] = 0.0f;
    local[2][3] = 0.0f;
    p.color.x = 160.0f;
    p.color.z = p.color.y = 126.0f;
    p.color.w = 128.0f;
    p.view = p.projection = g_ego_screen_mtx;
    p.center[2] = p.center[3] = (float)node->radius;
    p.center[0] = 1791.5f;
    p.center[1] = 1839.5f;
    p.dimensions[0] = 512.0f;
    p.dimensions[1] = 256.0f;
    env = Sg_GetDBuffDC(&db);
    p.offset.x = 0;
    p.offset.y = FAN_OFFSET_Y;
    p.offset.z = 0;
    frame = (env->draw + (((u32)db + 1) & 1))->frame;
    p.texture = ((frame & 511) << 5) | (((frame >> 16) & 63) << 14) | (((frame >> 24) & 63) << 20) |
        (9UL << 26) | (8UL << 30);
    p.clipped = 0;
    for (group = 0; group < 2; group++) {
        EgoFloat4 *point = node->lists->points[group];
        for (i = 0; i < node->lists->count[group]; i++, point++) {
            u8 *base, *fan;
            int flags;
            int z;
            int *dp;
            sceVu0ApplyMatrix(local[3], g_ego_camera_mtx, point);
            sceVu0CopyVector(&p.position, local[3]);
            local[0][0] = local[1][1] = local[2][2] = 1.0f;
            sceVu0MulMatrix(projection, g_ego_screen_mtx, local);
            base = g_ego_packet_ptr;
            OVL_FAN_SETUP(p.view, p.projection, &p);
            fan = base + 112;
            p.packet = fan;
            OVL_FAN_PROJECT(&p);
            /* DEBT(FAKE): Extra uses keep the depth buffer in s5 and the count offset in s6
             * while preserving the point cursor, index and next group across the packet call. */
            __asm__("" : : "r"(depth), "r"(group + 1), "r"(local[3]), "r"(point), "r"(i));
            OVL_GET_STATUS(flags);
            /* DEBT(FAKE): the address of depth is taken before the branch and copied inside it; the original
             * block computed it unconditionally, which is what lets it be hoisted out of the loop. */
            dp = depth;
            flags &= 0x80;
            if (flags == 0) {
                int *dp2 = dp;
                OVL_PUT_FAN(&p, fan, dp2);
                /* DEBT(FAKE): flags is also an input so that it stays live across the block; otherwise the
                 * second mask below is copied into the delay slot of the branch around it. */
                OVL_CLEAR(flags);
            }
            OVL_AND(flags, 0x80);
            if (!flags) {
                z = depth[2];
                ((FanQw *)base)[7].ul64[0] = 0x302ec0000000800aUL;
                p.packet = base + 608;
                ((FanQw *)fan)->ul64[1] = 0x421;
                p.depth = z;
                flags = 1;
            } else {
                flags = 0;
            }
            if (flags) {
                unsigned long *start = (unsigned long *)g_ego_packet_ptr;
                unsigned long *tag;
                u8 *end = p.packet;
                start[2] = 0x1000000000008005UL;
                tag = start + 2;
                g_ego_packet_ptr = end;
                p.packet = (u8 *)tag;
                tag[1] = 14;
                tag[2] = p.texture;
                tag[3] = 6;
                tag[4] = 0x71001;
                tag[5] = 71;
                tag[6] = 68;
                tag[7] = 66;
                tag[8] = 0x067c017fc01aUL;
                tag[9] = 8;
                tag[10] = 97;
                tag[11] = 20;
                op_packet_add_ot_model(start, (u32)(end - (u8 *)start) >> 4, p.depth / 12288, 0);
            }
        }
    }
}
