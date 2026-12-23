// NUMERICAL DESIGN LIMITED PROPRIETARY INFORMATION
//
// This software is supplied under the terms of a license agreement or
// nondisclosure agreement with Numerical Design Limited and may not 
// be copied or disclosed except in accordance with the terms of that 
// agreement.
//
//      Copyright (c) 1996-2005 Numerical Design Limited.
//      All Rights Reserved.
//
// Numerical Design Limited, Chapel Hill, North Carolina 27514
// http://www.ndl.com

// Precompiled Header
#include "NiAnimationPCH.h"

#include "NiAnimation.h"
#include "NiAnimationSDM.h"

NiImplementSDMConstructor(NiAnimation);

#ifdef NIANIMATION_EXPORT
NiImplementDllMain(NiAnimation);
#endif

//---------------------------------------------------------------------------
void NiAnimationSDM::Init()
{
    NiImplementSDMInitCheck();

    NiRegisterStream(NiAlphaController);
    NiRegisterStream(NiBlendAccumTransformInterpolator);
    NiRegisterStream(NiBlendBoolInterpolator);
    NiRegisterStream(NiBlendColorInterpolator);
    NiRegisterStream(NiBlendFloatInterpolator);
    NiRegisterStream(NiBlendPoint3Interpolator);
    NiRegisterStream(NiBlendQuaternionInterpolator);
    NiRegisterStream(NiBlendTransformInterpolator);
    NiRegisterStream(NiBoneLODController);
    NiRegisterStream(NiBoolData);
    NiRegisterStream(NiBoolInterpolator);
    NiRegisterStream(NiBoolTimelineInterpolator);
    NiRegisterStream(NiBSplineBasisData);
    NiRegisterStream(NiBSplineData);
    NiRegisterStream(NiBSplineColorInterpolator);
    NiRegisterStream(NiBSplineCompColorInterpolator);
    NiRegisterStream(NiBSplineCompFloatInterpolator);
    NiRegisterStream(NiBSplineCompPoint3Interpolator);
    NiRegisterStream(NiBSplineCompTransformInterpolator);
    NiRegisterStream(NiBSplineFloatInterpolator);
    NiRegisterStream(NiBSplinePoint3Interpolator);
    NiRegisterStream(NiBSplineTransformInterpolator);
    NiRegisterStream(NiColorData);
    NiRegisterStream(NiColorExtraDataController);
    NiRegisterStream(NiColorInterpolator);
    NiRegisterStream(NiControllerManager);
    NiRegisterStream(NiControllerSequence);
    NiRegisterStream(NiFlipController);
    NiRegisterStream(NiFloatData);
    NiRegisterStream(NiFloatExtraDataController);
    NiRegisterStream(NiFloatInterpolator);
    NiRegisterStream(NiFloatsExtraDataController);
    NiRegisterStream(NiGeomMorpherController);

    // In Gamebryo 1.2, NiKeyframeController was deprecated.
    // NiTransformController took its place.
    NiStream::RegisterLoader("NiKeyframeController", 
        NiTransformController::CreateObject);

    // In Gamebryo 1.2, NiKeyframeData was renamed NiTransformData.
    NiStream::RegisterLoader("NiKeyframeData",
        NiTransformData::CreateObject);

    NiRegisterStream(NiKeyframeManager);
    NiRegisterStream(NiLightColorController);
    NiRegisterStream(NiLookAtController);
    NiRegisterStream(NiLookAtInterpolator);
    NiRegisterStream(NiMaterialColorController);
    NiRegisterStream(NiMorphData);
    NiRegisterStream(NiMultiTargetTransformController);
    NiRegisterStream(NiPathController);
    NiRegisterStream(NiPathInterpolator);
    NiRegisterStream(NiPoint3Interpolator);
    NiRegisterStream(NiPosData);
    NiRegisterStream(NiQuaternionInterpolator);
    NiRegisterStream(NiRollController);
    NiRegisterStream(NiRotData);
    NiRegisterStream(NiSequence);
    NiRegisterStream(NiSequenceStreamHelper);
    NiRegisterStream(NiStringPalette);
    NiRegisterStream(NiTextKeyExtraData);
    NiRegisterStream(NiTextureTransformController);
    NiRegisterStream(NiTransformController);
    NiRegisterStream(NiTransformData);
    NiRegisterStream(NiTransformInterpolator);
    NiRegisterStream(NiUVController);
    NiRegisterStream(NiUVData);
    NiRegisterStream(NiVisController);

    // In Gamebryo 1.2, NiVisData was deprecated.
    // NiBoolData took its place.
    NiStream::RegisterLoader("NiVisData", 
        NiBoolData::CreateObject);

    NiStream::RegisterPostProcessFunction(NiOldAnimationConverter::Convert);
}
//---------------------------------------------------------------------------
void NiAnimationSDM::Shutdown()
{
    NiImplementSDMShutdownCheck();

    NiUnregisterStream(NiAlphaController);
    NiUnregisterStream(NiBlendAccumTransformInterpolator);
    NiUnregisterStream(NiBlendBoolInterpolator);
    NiUnregisterStream(NiBlendColorInterpolator);
    NiUnregisterStream(NiBlendFloatInterpolator);
    NiUnregisterStream(NiBlendPoint3Interpolator);
    NiUnregisterStream(NiBlendQuaternionInterpolator);
    NiUnregisterStream(NiBlendTransformInterpolator);
    NiUnregisterStream(NiBoneLODController);
    NiUnregisterStream(NiBoolData);
    NiUnregisterStream(NiBoolInterpolator);
    NiUnregisterStream(NiBoolTimelineInterpolator);
    NiUnregisterStream(NiBSplineBasisData);
    NiUnregisterStream(NiBSplineData);
    NiUnregisterStream(NiBSplineColorInterpolator);
    NiUnregisterStream(NiBSplineCompColorInterpolator);
    NiUnregisterStream(NiBSplineCompFloatInterpolator);
    NiUnregisterStream(NiBSplineCompPoint3Interpolator);
    NiUnregisterStream(NiBSplineCompTransformInterpolator);
    NiUnregisterStream(NiBSplineFloatInterpolator);
    NiUnregisterStream(NiBSplinePoint3Interpolator);
    NiUnregisterStream(NiBSplineTransformInterpolator);
    NiUnregisterStream(NiColorData);
    NiUnregisterStream(NiColorExtraDataController);
    NiUnregisterStream(NiColorInterpolator);
    NiUnregisterStream(NiControllerManager);
    NiUnregisterStream(NiControllerSequence);
    NiUnregisterStream(NiFlipController);
    NiUnregisterStream(NiFloatData);
    NiUnregisterStream(NiFloatExtraDataController);
    NiUnregisterStream(NiFloatInterpolator);
    NiUnregisterStream(NiFloatsExtraDataController);
    NiUnregisterStream(NiGeomMorpherController);

    // In Gamebryo 1.2, NiKeyframeController was deprecated.
    // NiTransformController took its place.
    NiUnregisterStream(NiKeyframeController);

    // In Gamebryo 1.2, NiKeyframeData was renamed NiTransformData.
    NiUnregisterStream(NiKeyframeData);

    NiUnregisterStream(NiKeyframeManager);
    NiUnregisterStream(NiLightColorController);
    NiUnregisterStream(NiLookAtController);
    NiUnregisterStream(NiLookAtInterpolator);
    NiUnregisterStream(NiMaterialColorController);
    NiUnregisterStream(NiMorphData);
    NiUnregisterStream(NiMultiTargetTransformController);
    NiUnregisterStream(NiPathController);
    NiUnregisterStream(NiPathInterpolator);
    NiUnregisterStream(NiPoint3Interpolator);
    NiUnregisterStream(NiPosData);
    NiUnregisterStream(NiQuaternionInterpolator);
    NiUnregisterStream(NiRollController);
    NiUnregisterStream(NiRotData);
    NiUnregisterStream(NiSequence);
    NiUnregisterStream(NiSequenceStreamHelper);
    NiUnregisterStream(NiStringPalette);
    NiUnregisterStream(NiTextKeyExtraData);
    NiUnregisterStream(NiTextureTransformController);
    NiUnregisterStream(NiTransformController);
    NiUnregisterStream(NiTransformData);
    NiUnregisterStream(NiTransformInterpolator);
    NiUnregisterStream(NiUVController);
    NiUnregisterStream(NiUVData);
    NiUnregisterStream(NiVisController);

    // In Gamebryo 1.2, NiVisData was deprecated.
    // NiBoolData took its place.
    NiUnregisterStream(NiVisData);

    NiStream::UnregisterPostProcessFunction(NiOldAnimationConverter::Convert);

    NiAllocatorShutdown(NiActorManager::TimelineData);
}
//---------------------------------------------------------------------------
