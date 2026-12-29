#ifndef FFX_PPP_PROPERTY_OPS_H
#define FFX_PPP_PROPERTY_OPS_H

#include "ffx/particle_key.h"
#include "ffx/particle_light.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_work_ext.h"

/* _pppInitPdt indexes these records by property number. Some handlers read
 * a specialized event or ignore trailing EE argument registers. Keep their
 * actual prototypes and adapt them only at the dispatch table boundary. */
typedef void (*PppClassCb)(T6_PrCls *, T6_PrDef *, T6_PrEnt *, int);
#define PPP_CLASS(fn)       .runClass   = (PppClassCb)(fn)
#define PPP_FRAME(fn)       .onFrame    = (PropertyFrameCb)(fn)
#define PPP_AFTER_FRAME(fn) .afterFrame = (PropertyFrameCb)(fn)
#define PPP_START(fn)       .onStart    = (PropertyManagerCb)(fn)
#define PPP_BEFORE_STEP(fn) .beforeStep = (PropertyManagerCb)(fn)
#define PPP_AFTER_STEP(fn)  .afterStep  = (PropertyManagerCb)(fn)
#define PPP_CREATE(fn)      .onCreate   = (PropertyObjectCb)(fn)
#define PPP_LOOP(fn)        .onLoop     = (PropertyObjectCb)(fn)
#define PPP_DELETE(fn)      .onDelete   = (PropertyObjectCb)(fn)

#ifdef __R5900__
typedef char PppPropertyStride[sizeof(T6_PrOps) == 0x28 ? 1 : -1];
#endif

/* Vector keyframes and their initialization on entry and loop. */
void pppFloat4KeyAdd(char *, int *, char *);
void pppFloat4KeyClear(char *, char *);
void pppFloat4KeyIntegrate(char *, int *, char *);
void pppFloat4KeyClearRate(char *, char *);
void pppFloat4KeyIntegrateB(char *, int *, char *);
void pppFloat4KeyClearRateB(char *, char *);
void pppInt4KeyAdd(char *, int *, char *);
void pppInt4KeyClear(char *, char *);
void pppInt4KeyIntegrate(char *, int *, char *);
void pppInt4KeyClearRate(char *, char *);
void pppInt4KeyIntegrateB(char *, int *, char *);
void pppInt4KeyClearRateB(char *, char *);
void pppFloat4Key2Add(char *, int *, char *);
void pppFloat4Key2Clear(char *, char *);
void pppFloat4Key2Integrate(char *, int *, char *);
void pppFloat4Key2ClearRate(char *, char *);
void pppFloat4Key2IntegrateB(char *, int *, char *);
void pppFloat4Key2ClearRateB(char *, char *);
void pppShort4KeyAdd(char *, int *, char *);
void pppShort4KeyClear(char *, char *);
void pppShort4KeyIntegrate(char *, int *, char *);
void pppShort4KeyClearRate(char *, char *);
void pppShort4KeyIntegrateB(char *, int *, char *);
void pppShort4KeyClearRateB(char *, char *);

/* Scalar and vector random offsets. */
struct FxKey1F;
struct FxKey1W;
struct FxKey1H;
struct FxKey1B;
struct FxKey3I;
void pppRandFloat(ScriptWork *, struct FxKey1F *, T6_PrEnt *);
void pppRandUpFloat(ScriptWork *, struct FxKey1F *, T6_PrEnt *);
void pppRandDownFloat(ScriptWork *, struct FxKey1F *, T6_PrEnt *);
void pppRandInt(ScriptWork *, struct FxKey1W *, T6_PrEnt *);
void pppRandUpInt(ScriptWork *, struct FxKey1W *, T6_PrEnt *);
void pppRandDownInt(ScriptWork *, struct FxKey1W *, T6_PrEnt *);
void pppRandShort(ScriptWork *, struct FxKey1H *, T6_PrEnt *);
void pppRandUpShort(ScriptWork *, struct FxKey1H *, T6_PrEnt *);
void pppRandDownShort(ScriptWork *, struct FxKey1H *, T6_PrEnt *);
void pppRandChar(ScriptWork *, struct FxKey1B *, T6_PrEnt *);
void pppRandUpChar(ScriptWork *, struct FxKey1B *, T6_PrEnt *);
void pppRandDownChar(ScriptWork *, struct FxKey1B *, T6_PrEnt *);
void pppRandIV(ScriptWork *, struct FxKey3I *, T6_PrEnt *);
void pppRandUpIV(ScriptWork *, struct FxKey3I *, T6_PrEnt *);
void pppRandDownIV(ScriptWork *, struct FxKey3I *, T6_PrEnt *);
void pppRandFV(ScriptWork *, ParticleKeyFloat *, T6_PrEnt *);
void pppRandUpFV(ScriptWork *, ParticleKeyFloat *, T6_PrEnt *);
void pppRandDownFV(ScriptWork *, ParticleKeyFloat *, T6_PrEnt *);
void pppRandHCV(ScriptWork *, ParticleKeyHalf *, T6_PrEnt *);
void pppRandUpHCV(ScriptWork *, ParticleKeyHalf *, T6_PrEnt *);
void pppRandDownHCV(ScriptWork *, ParticleKeyHalf *, T6_PrEnt *);
void pppRandCV(ScriptWork *, ParticleKeyByte *, T6_PrEnt *);
void pppRandUpCV(ScriptWork *, ParticleKeyByte *, T6_PrEnt *);
void pppRandDownCV(ScriptWork *, ParticleKeyByte *, T6_PrEnt *);
void pppSRandFV(ScriptWork *, ParticleKeyFloat *, T6_PrEnt *);
void pppSRandUpFV(ScriptWork *, ParticleKeyFloat *, T6_PrEnt *);
void pppSRandDownFV(ScriptWork *, ParticleKeyFloat *, T6_PrEnt *);
void pppSRandHCV(ScriptWork *, ParticleKeyHalf *, T6_PrEnt *);
void pppSRandUpHCV(ScriptWork *, ParticleKeyHalf *, T6_PrEnt *);
void pppSRandDownHCV(ScriptWork *, ParticleKeyHalf *, T6_PrEnt *);
void pppSRandCV(ScriptWork *, ParticleKeyByte *, T6_PrEnt *);
void pppSRandUpCV(ScriptWork *, ParticleKeyByte *, T6_PrEnt *);
void pppSRandDownCV(ScriptWork *, ParticleKeyByte *, T6_PrEnt *);

/* Point selection, spawning and morphing. */
struct ParticleCopyPositionKey;
struct ParticleRadialSpawnKey;
struct VectorSourceEvent;
struct PointMorphKey;
struct P26B218Key;
void pppSpawnChildAtOrigin(ScriptWork *, struct ParticleCopyPositionKey *, T6_PrEnt *);
void pppSpawnChildRadial(ScriptWork *, struct ParticleRadialSpawnKey *, T6_PrEnt *);
void pppCopyVecFromRef(ScriptWork *, struct VectorSourceEvent *, T6_PrEnt *);
void pppCallSlotCallback(ScriptWork *, ParticleCallbackKey *, T6_PrEnt *);
void pppPointGroupPickWorld(ScriptWork *, struct P26B218Key *, T6_PrEnt *);
void pppPointMorphStep(ScriptWork *, struct PointMorphKey *, T6_PrEnt *);
void pppPointMorphInit(ScriptWork *, T6_PrEnt *);
void pppPointMorphReset(ScriptWork *, T6_PrEnt *);
void pppPointMorphFree(ScriptWork *, T6_PrEnt *);
void pppPointSpawnWorldStep(ScriptWork *, EvPointSpawn *, T6_PrEnt *);
void pppPointSpawnWorldInit(ScriptWork *, T6_PrEnt *);
void pppPointSpawnLocalStep(ScriptWork *, EvPointSpawn *, T6_PrEnt *);
void pppPointSpawnLocalInit(ScriptWork *, T6_PrEnt *);
void pppPointSpawnIndexStep(ScriptWork *, EvPointSpawn *, T6_PrEnt *);
void pppPointSpawnIndexInit(ScriptWork *, T6_PrEnt *);
void pppVertexApDisPos(ScriptWork *, EvPointSpawn *, T6_PrEnt *);

/* Motion and transforms. */
struct ParentTransformKey;
struct ParticleScaleKey;
struct ConeForceKey;
struct ConeForceEvent;
void pppMatrixXYZ(ScriptWork *, PropertyEvent *, T6_PrEnt *);
void pppMatrixXZY(ScriptWork *, PropertyEvent *, T6_PrEnt *);
void pppMatrixYXZ(ScriptWork *, PropertyEvent *, T6_PrEnt *);
void pppMatrixYZX(ScriptWork *, PropertyEvent *, T6_PrEnt *);
void pppMatrixZXY(ScriptWork *, PropertyEvent *, T6_PrEnt *);
void pppMatrixZYX(ScriptWork *, PropertyEvent *, T6_PrEnt *);
void pppMatrixLoc(ScriptWork *, PropertyEvent *, T6_PrEnt *);
void pppMatrixLoop(ScriptWork *, PropertyEvent *, T6_PrEnt *);
void pppMatrixScl(ScriptWork *, int, T6_PrEnt *);
void pppMatrixParentLoc(ScriptWork *, struct ParentTransformKey *);
void pppChrSclXYZMatrix(ScriptWork *, struct ParticleScaleKey *);
void pppChrSclXZMatrix(ScriptWork *, struct ParticleScaleKey *);
void pppChrSclYMatrix(ScriptWork *, struct ParticleScaleKey *);
void pppChrXSclXYZMatrix(ScriptWork *, struct ParticleScaleKey *);
void pppChrYSclXYZMatrix(ScriptWork *, struct ParticleScaleKey *);
void pppMoveLoop(ScriptWork *, ParticleFloatVectorKey *, T6_PrEnt *);
void pppSclMoveLoop(ScriptWork *, ParticleFloatVectorKey *, T6_PrEnt *);
void pppAngMoveLoop(ScriptWork *, ParticleIntVectorKey *, T6_PrEnt *);
void pppAngleLoop(ScriptWork *, ParticleIntVectorKey *, T6_PrEnt *);
void pppAngleLoopCon2(ScriptWork *, T6_PrEnt *);
void pppPointLoop(ScriptWork *, ParticleFloatVectorKey *, T6_PrEnt *);
void pppPointLoopCon2(ScriptWork *, T6_PrEnt *);
void pppScaleLoop(ScriptWork *, ParticleFloatVectorKey *, T6_PrEnt *);
void pppScaleLoopCon2(ScriptWork *, T6_PrEnt *);
void pppEiWfacc(ScriptWork *, struct ConeForceEvent *, T6_PrEnt *);
void pppEiWindFun(ScriptWork *, struct ConeForceKey *, T6_PrEnt *);
void pppEiWindFunCon(ScriptWork *, T6_PrEnt *);
void KeDirAngle_Step(ScriptWork *, PropertyEvent *, T6_PrEnt *);

/* Ribbons, trails, refraction and lens effects. */
struct TailKey;
struct KeTh4138Ev;
struct HazeKey;
struct RefractEvent;
struct ParticleLensDeltaKey;
void KeThAttr_Step(ScriptWork *, KeThAttrKey *, T6_PrEnt *);
void KeThAttr_Con(ScriptWork *, T6_PrEnt *);
void KeThBPTail_Step(ScriptWork *, struct KeTh4138Ev *, T6_PrEnt *);
void KeShpRibbon_Step(ScriptWork *, struct TailKey *, T6_PrEnt *);
void KeShpRibbon_Draw(ScriptWork *, struct TailKey *, T6_PrEnt *);
void KeShpRibbon_Con(ScriptWork *, T6_PrEnt *);
void KeShpRibbon_Con2(ScriptWork *, T6_PrEnt *);
void KeShpTrail_Record(ScriptWork *, PropertyEvent *, T6_PrEnt *);
void KeShpTrail_Draw(ScriptWork *, ParticleTrailKey *, T6_PrEnt *);
void KeShpTrailGrad_Record(ScriptWork *, PropertyEvent *, T6_PrEnt *);
void KeShpTrailGrad_Draw(ScriptWork *, ParticleGradientKey *, T6_PrEnt *);
void KeHaze_Draw(ScriptWork *, struct HazeKey *, T6_PrEnt *);
void pppRefract_Step(ScriptWork *, struct RefractEvent *, T6_PrEnt *);
void KeLnsLens_DeltaStep(ScriptWork *, struct ParticleLensDeltaKey *, T6_PrEnt *);
void KeLnsAttach_Step(ScriptWork *, ParticleAttachMessage *, T6_PrEnt *);
void KeLnsLine_Step(ScriptWork *, ParticleLineMessage *, T6_PrEnt *);
void KeLnsScale_Step(ScriptWork *, ParticleTimedMessage *, T6_PrEnt *);
void KeLnsStretch_Step(ScriptWork *, ParticleTimedMessage *, T6_PrEnt *);
void KeLnsAttachOt_Update(ScriptWork *, ParticleAttachMessage *, T6_PrEnt *);
void KeLnsLineOt_Update(ScriptWork *, ParticleLineMessage *, T6_PrEnt *);
void KeLnsScaleOt_Update(ScriptWork *, ParticleTimedMessage *, T6_PrEnt *);
void KeLnsStretchOt_Update(ScriptWork *, ParticleTimedMessage *, T6_PrEnt *);

/* Texture fades, sprites and point lights. */
struct ModelEvent;
struct ModelDrawEvent;
struct ModelScrollEvent;
struct ShapeLightEvent;
struct LightLevelsEvent;
struct PointLightEvent;
void pppTexFade_Step(ScriptWork *, PppTexFadeParam *, T6_PrEnt *);
void pppTexFadeFlag_Step(ScriptWork *, PppTexFadeParam *, T6_PrEnt *);
void pppTexFadeUv_Step(ScriptWork *, PppTexFadeUvParam *, T6_PrEnt *);
void pppTexFadeUv_Con(ScriptWork *, T6_PrEnt *);
void pppTexFadeFlagUv_Step(ScriptWork *, PppTexFadeUvParam *, T6_PrEnt *);
void pppTexFadeFlagUv_Con(ScriptWork *, T6_PrEnt *);
void pppFrameSpriteQueue(void);
void pppFrameSpriteSend(void *, u8 *);
void pppFpPointLight(ScriptWork *, PointLightKey *, T6_PrEnt *);
void pppFpPointLightModel(ScriptWork *, PointLightKey *, T6_PrEnt *);
void pppFpPointLightModelScl(ScriptWork *, PointLightKey *, T6_PrEnt *);
void pppFpPointLightVsf(ScriptWork *, PointLightGroupKey *, T6_PrEnt *);
void pppFpPointLightVsfScl(ScriptWork *, PointLightGroupKey *, T6_PrEnt *);
void pppNeiPointLight(ScriptWork *, const struct PointLightEvent *, T6_PrEnt *);
void pppNeiLightEikyo(ScriptWork *, const struct LightLevelsEvent *, T6_PrEnt *);
void pppNeiLightEikyoCon(ScriptWork *, T6_PrEnt *);
void pppNeiChrPointLightDraw(ScriptWork *, const struct ModelEvent *, T6_PrEnt *);
void pppNeiDrawMdlPointLightDraw(ScriptWork *, const struct ModelEvent *, T6_PrEnt *);
void pppNeiDrawMdlSemiPointLightDraw(ScriptWork *, const struct ModelDrawEvent *, T6_PrEnt *);
void pppNeiDrawMdlTsPointLightCon(ScriptWork *, T6_PrEnt *);
void pppNeiDrawMdlTsPointLightDraw(ScriptWork *, const struct ModelScrollEvent *, T6_PrEnt *);
void pppNeiDrawShapePointLightDraw(ScriptWork *, const struct ShapeLightEvent *, T6_PrEnt *);

/* Matrix, model and sprite rendering. */
union ScriptWorkRows;
struct ParticleTransformKey;
struct ParticleScrollKey;
struct TextureMotionKey;
struct YanagiMotionKey;
struct YanagiGridKey;
struct YanagiWaveKey;
struct SimulationEvent;
void pppDrawMatrix(ScriptWork *);
void pppDrawMatrixFront(ScriptWork *);
void pppDrawMatrixLoop(ScriptWork *);
void pppDrawMatrixNoRot(ScriptWork *);
void pppDrawMatrixSclLoc(ScriptWork *, struct ParticleTransformKey *, T6_PrEnt *);
void pppDrawMatrixWood(union ScriptWorkRows *);
void pppDrawMatrixWoodSta(void);
void pppDrawMdlDraw(ScriptWork *, ParticleModelKey *, T6_PrEnt *);
void pppDrawMdl2Draw(ScriptWork *, ParticleModelKey *, T6_PrEnt *);
void pppDrawMdl3Draw(ScriptWork *, ParticleModelKey *, T6_PrEnt *);
void pppDrawMdlSemiDraw(ScriptWork *, ParticleDrawIdKey *, T6_PrEnt *);
void pppDrawMdlSemi2Draw(ScriptWork *, ParticleDrawIdKey *, T6_PrEnt *);
void pppDrawMdlSemi3Draw(ScriptWork *, ParticleDrawIdKey *, T6_PrEnt *);
void pppDrawMdlRevDraw(ScriptWork *, ParticleModelKey *, T6_PrEnt *);
void pppDrawMdlTsCon(ScriptWork *, T6_PrEnt *);
void pppDrawMdlTsDraw(ScriptWork *, const ParticleModelUv *, T6_PrEnt *);
void pppDrawMdlTs2Con(ScriptWork *, T6_PrEnt *);
void pppDrawMdlTs2Draw(ScriptWork *, const ParticleUvKey *, T6_PrEnt *);
void pppDrawMdlTs3Con(ScriptWork *, T6_PrEnt *);
void pppDrawMdlTs3Draw(ScriptWork *, const ParticleUvKey *, T6_PrEnt *);
void pppDrawMdlLoopDraw(ScriptWork *, const struct ParticleScrollKey *, T6_PrEnt *);
void pppDrawMdlLoopZDraw(ScriptWork *, const struct ParticleScrollKey *, T6_PrEnt *);
void pppDrawMdlLoopDisPosDraw(ScriptWork *, const struct ParticleScrollKey *, T6_PrEnt *);
void pppDrawMdlCameraCon2(ScriptWork *, T6_PrEnt *);
void pppDrawMdlCameraDraw(ScriptWork *, struct YanagiMotionKey *, T6_PrEnt *);
void pppDrawMdlCameraLoopDraw(ScriptWork *, const struct TextureMotionKey *, T6_PrEnt *);
void pppDrawMdlInfCon(ScriptWork *, T6_PrEnt *);
void pppDrawMdlInfCon2(ScriptWork *, T6_PrEnt *);
void pppDrawMdlInfDes(ScriptWork *, T6_PrEnt *);
void pppDrawMdlInfDraw(ScriptWork *, struct YanagiGridKey *, T6_PrEnt *);
void pppDrawMdlSeaCon(ScriptWork *, T6_PrEnt *);
void pppDrawMdlSeaCon2(ScriptWork *, T6_PrEnt *);
void pppDrawMdlSeaDes(ScriptWork *, T6_PrEnt *);
void pppDrawMdlSeaDraw(ScriptWork *, struct YanagiWaveKey *, T6_PrEnt *);
void pppDrawMdlPSimCon(ScriptWork *, T6_PrEnt *);
void pppDrawMdlPSimCon2(ScriptWork *, T6_PrEnt *);
void pppDrawMdlPSimDes(ScriptWork *, T6_PrEnt *);
void pppDrawMdlPSimDraw(ScriptWork *, struct SimulationEvent *, T6_PrEnt *);
void pppDrawFilterDraw(ScriptWork *, U4WrapKey *, T6_PrEnt *);
void pppDrawRainCon(ScriptWork *, T6_PrEnt *);
void pppDrawRainDes(ScriptWork *, T6_PrEnt *);
void pppDrawRainDraw(ScriptWork *, YanagiFieldKey *, T6_PrEnt *);
s32 pppDrawSprite(ScriptWork *, PropertyEvent *, T6_PrEnt *);

/* Shape classes and field emitters. */
struct P26List;
struct P26Arg1;
struct P26Arg2;
struct P28List;
struct P28Arg1;
struct P28Arg2;
struct ParticleAccelKey;
struct ParticleTrackKey;
void pppDrawShape(struct P26List *, struct P26Arg1 *, struct P26Arg2 *, int);
void pppDrawShapeCon(ScriptWork *, T6_PrEnt *);
void pppDrawShapeX(struct P28List *, struct P28Arg1 *, struct P28Arg2 *, s32);
void pppDrawShapeRevDraw(ScriptWork *, ParticleShapeKey *, T6_PrEnt *);
void pppDrawShapeFieldCon(ScriptWork *, T6_PrEnt *);
void pppDrawShapeFieldDes(ScriptWork *, T6_PrEnt *);
void pppDrawShapeFieldDraw(ScriptWork *, PtEmitter *, T6_PrEnt *);
void pppDrawShapeFieldRevCon(ScriptWork *, T6_PrEnt *);
void pppDrawShapeFieldRevDes(ScriptWork *, T6_PrEnt *);
void pppDrawShapeFieldRevDraw(ScriptWork *, PtEmitter *, T6_PrEnt *);
void pppDrawShapeFieldCameraCon(ScriptWork *, T6_PrEnt *);
void pppDrawShapeFieldCameraDes(ScriptWork *, T6_PrEnt *);
void pppDrawShapeFieldCameraDraw(ScriptWork *, PtEmitterB *, T6_PrEnt *);
void pppDrawShapeCameraDisPosCon(ScriptWork *, T6_PrEnt *);
void pppDrawShapeCameraDisPosDes(ScriptWork *, T6_PrEnt *);
void pppDrawShapeCameraDisPosDraw(ScriptWork *, PtEmitterB *, T6_PrEnt *);
void pppDrawShapeFieldGlobalCon(ScriptWork *, T6_PrEnt *);
void pppDrawShapeFieldGlobalDes(ScriptWork *, T6_PrEnt *);
void pppDrawShapeFieldGlobalDraw(ScriptWork *, struct ParticleAccelKey *, T6_PrEnt *);
void pppDrawShapeFieldSpdCon(ScriptWork *, T6_PrEnt *);
void pppDrawShapeFieldSpdDes(ScriptWork *, T6_PrEnt *);
void pppDrawShapeFieldSpdDraw(ScriptWork *, struct ParticleTrackKey *, T6_PrEnt *);

/* Particle transforms, hit events, trails and textures. */
struct KeOfsPtKey;
struct KeThEv;
struct Ke3BA0Key;
struct KeBumpEvent;
struct TailMatrixKey;
struct TailHazeKey;
void pppKeDMatDraw(ScriptWork *, PropertyEvent *, T6_PrEnt *);
void pppKeDMatFrDraw(ScriptWork *, PropertyEvent *, T6_PrEnt *);
void pppKeDMatPhtDraw(ScriptWork *, PropertyEvent *, T6_PrEnt *);
void pppKeDMatPhtFrDraw(ScriptWork *, PropertyEvent *, T6_PrEnt *);
void pppKeMatPht(ScriptWork *, PropertyEvent *, T6_PrEnt *);
void pppKeParMatR(ScriptWork *);
void pppKeOfsPt(ScriptWork *, struct KeOfsPtKey *, T6_PrEnt *);
void pppKeOfsMatXYZ(ScriptWork *, PropertyEvent *, T6_PrEnt *);
void pppKeHitBornStep(ScriptWork *, ParticleHitMessage *, T6_PrEnt *);
void pppKeHitChkPxB(ScriptWork *, ParticleHitMessage *, T6_PrEnt *);
void pppKeLnsLpTDraw(ScriptWork *, ParticleLensSampleMessage *, T6_PrEnt *);
void pppKeMdlBmpBuild(ScriptWork *, struct KeBumpEvent *, T6_PrEnt *);
void pppKeMdlTfd3Draw(ScriptWork *, PppTexFadeParam *, T6_PrEnt *);
void pppKeMdlTfdUv3Con(ScriptWork *, T6_PrEnt *);
void pppKeMdlTfdUv3Draw(ScriptWork *, PppTexFadeUvParam *, T6_PrEnt *);
void pppKeShpTailX(ScriptWork *, PropertyEvent *, T6_PrEnt *);
void pppKeShpTailXDraw(ScriptWork *, ParticleTrailKey *, T6_PrEnt *);
void pppKeShpTail2X(ScriptWork *, PropertyEvent *, T6_PrEnt *);
void pppKeShpTail2XDraw(ScriptWork *, ParticleGradientKey *, T6_PrEnt *);
void pppKeShpTail3X(ScriptWork *, struct TailKey *, T6_PrEnt *);
void pppKeShpTail3XCon(ScriptWork *, T6_PrEnt *);
void pppKeShpTail3XCon2(ScriptWork *, T6_PrEnt *);
void pppKeShpTail3XDraw(ScriptWork *, struct TailMatrixKey *, T6_PrEnt *);
void pppKeShpTailPht(ScriptWork *, struct TailHazeKey *, T6_PrEnt *);
void pppKeShpTailPhtCon(ScriptWork *, T6_PrEnt *);
void pppKeShpTailPhtCon2(ScriptWork *, T6_PrEnt *);
void pppKeShpTailPhtDraw(ScriptWork *, struct TailHazeKey *, T6_PrEnt *);
void pppKeTh(u8 *, struct KeThEv *, T6_PrEnt *);
void pppKeThCon(ScriptWork *, T6_PrEnt *);
void pppKeThCon2(ScriptWork *, T6_PrEnt *);
void pppKeThDraw(char *, u8 *, T6_PrEnt *);
void pppKeThPath(ScriptWork *, struct Ke3BA0Key *, T6_PrEnt *);
void pppKeThPathLeaveRadiusCon(ScriptWork *, T6_PrEnt *);
void pppKeTkFadeDraw(ScriptWork *, ParticleClutKey *, T6_PrEnt *);
void pppKeZCrctDraw(u8 *, u8 *, T6_PrEnt *);
void pppKeZCrctShpDraw(u8 *, u8 *, T6_PrEnt *);

#endif
