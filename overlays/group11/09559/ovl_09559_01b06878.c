/* Overlay 09559: rank 512 camera keyframe setter (0x01B06878..0x01B06918). */
#include "common.h"

typedef struct Keyframe {
    void *unk00;
    int unk04;
    void *unk08;
    int unk0C;
    void *unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
    int unk24;
} Keyframe;

void scene_camera_set_eye_table_until(void *, int, int);
void scene_camera_set_eye_table_eased_until(void *, void *, int, int);
void scene_camera_set_ref_table_until(void *, int, int);
void scene_camera_set_ref_table_eased_until(void *, void *, int, int);
void scene_camera_set_depth_table_eased_until(void *, void *, int, int);
void scene_camera_set_depth_lerp_until(float, float, int);
void scene_camera_set_roll_lerp_until(float, float, int);

int scene_camera_apply_keyframe(Keyframe *a0) {
    if (a0->unk10 == 0) {
        scene_camera_set_eye_table_until(a0->unk00, a0->unk04, a0->unk24);
        scene_camera_set_ref_table_until(a0->unk08, a0->unk0C, a0->unk24);
        scene_camera_set_depth_lerp_until(a0->unk14, a0->unk18, a0->unk24);
    } else {
        scene_camera_set_eye_table_eased_until(a0->unk00, a0->unk10, a0->unk04, a0->unk24);
        scene_camera_set_ref_table_eased_until(a0->unk08, a0->unk10, a0->unk0C, a0->unk24);
        scene_camera_set_depth_table_eased_until(&a0->unk14, a0->unk10, 2, a0->unk24);
    }
    scene_camera_set_roll_lerp_until(a0->unk1C, a0->unk20, a0->unk24);
    NO_RESULT;
}
