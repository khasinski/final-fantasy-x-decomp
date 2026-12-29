#include "shared/ego/character/power_character_overlay.h"
#include "ffx/model_draw_types.h"
#include "shared/battle/resident_api.h"
#include "shared/ego/node/short_visit.h"

/* An OpMdDrawReq, with the plain members that this function sets. */
typedef struct {
    s32 flags;
    void *workBuffer;
    u16 alphaBlend;
    u8 pad0A[2];
    u32 textureOffsets;
    s32 u, v;                   /* 0x10 16.16 */
    u32 color;                  /* 0x18 */
    u32 specular;
    EgoFloat4 *matrix;          /* 0x20 */
    EgoFloat4 *lightColors, *lightPositions;
    EgoFloat4 *localMatrix;
    void *viewMatrix;           /* 0x30 */
    u8 *packet;
    void *points, *normals;     /* 0x38 */
    u32 drawParams;                  /* 0x40 */
    EgoFloat4 *secondMatrix;
    u8 pad48[0x28];
} ChrOvrDraw;

extern void *g_SgPacketPtr;                   /* scratch memory for the model */
extern u8 *g_ego_packet_ptr;                  /* next packet */
extern EgoFloat4 g_ego_world_screen_mtx[];

extern sptr op1_mdc_ref_nolight(void *model, OpMdDrawReq *req, void *matrix, void *camera, void *screen,
                                const Oef2Texture *texture, float scale, void *localMatrix);
extern void EgoChrOvr_free(void *);

static __inline__ void ego_chr_ovr_free(EgoChrOvr *overlay)
{
    EgoChrOvr *m = overlay;
    EgoChrOvr_free(&m);
}

/* Version of the class that takes the world matrix for the reflection too, see 09622_01b0d1c8. */
void EgoChrOvr_visit(EgoShortVisit *visit)
{
    EgoFloat4 matrix[4];
    EgoFloat4 unused; /* DEBT(PADDING): 16 bytes of the stack, nothing uses them */
    ChrOvrDraw request;

    EgoVisitShortChildren(visit);
    if (visit->done & 1) {
        EgoChrOvr *overlay = (EgoChrOvr *)visit->cur;

        if (overlay->delay-- <= 0) {
            if (((u8 *)&overlay->color)[3] != 0) {
                request.flags = 0x1C;
                request.specular = 0;
                request.textureOffsets = 0;
                request.alphaBlend = 0x48;
                request.u = overlay->offsetU;
                request.workBuffer = g_SgPacketPtr;
                request.v = overlay->offsetV;
                request.points = 0;
                request.color = overlay->color;
                request.normals = 0;
                request.drawParams = 0;
                sceVu0MulMatrix(matrix, g_ego_world_screen_mtx, overlay->transform->worldMatrix);

                request.packet = g_ego_packet_ptr;
                request.matrix = matrix;
                request.secondMatrix = 0;
                request.lightColors = matrix;
                request.lightPositions = matrix;
                request.localMatrix = matrix;
                g_ego_packet_ptr = (u8 *)op1_mdc_ref_nolight(overlay->model, (OpMdDrawReq *)&request, overlay->transform->worldMatrix, 0, 0,
                                                             overlay->texture, 0.0f, overlay->transform->worldMatrix);
            }
            if (overlay->flags & 0x10) {
                ego_node_detach(&overlay->node);
                ego_chr_ovr_free(overlay);
            }
        }
    }
}
