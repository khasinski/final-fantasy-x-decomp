static inline void advance_mesh_blend(MeshSceneWork *work)
{
    switch (work->blend.stage) {
    case 0:
        {
            s32 fadeInFrames = 160;
            work->blend.remaining--;
            work->blend.overlayWeight = ((fadeInFrames - work->blend.remaining) * 128) / fadeInFrames;
            if (work->blend.remaining == 0) {
                s32 holdFrames = 110;
                s32 fullWeight = 128;
                work->blend.stage = 1;
                work->blend.overlayWeight = fullWeight;
                work->blend.remaining = holdFrames;
                work->blend.finalWeight = 0;
            }
        }
        break;
    case 1:
        work->blend.remaining--;
        if (work->blend.remaining == 0) {
            work->blend.remaining = 32;
            work->blend.stage = 2;
        }
        break;
    case 2:
        {
            s32 crossfadeFrames = 32;
            s32 fadeOutFrames = 32;
            work->blend.remaining--;
            work->blend.finalWeight = ((crossfadeFrames - work->blend.remaining) * 128) / crossfadeFrames;
            work->blend.overlayWeight = (work->blend.remaining * 128) / fadeOutFrames;
            if (work->blend.remaining == 0) {
                work->blend.stage = 3;
                work->blend.overlayWeight = 0;
                work->blend.finalWeight = 128;
            }
        }
        break;
    }
}
