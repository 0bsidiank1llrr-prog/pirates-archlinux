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
#include "NiMainPCH.h"

#include "NiMain.h"
#include "NiMainSDM.h"

// Implement constructor.
bool NiMainSDM::ms_bInitialized = false;
NiMainSDM::NiMainSDM()
{
    static int siCounter = 0;
    if (siCounter++ == 0)
    {
        NiStaticDataManager::SetRootLibrary(NiMainSDM::Init,
            NiMainSDM::Shutdown);
    }
}


//---------------------------------------------------------------------------
#ifdef NIMAIN_EXPORT
BOOL APIENTRY DllMain(HANDLE hModule, DWORD ulReason, LPVOID lpReserved) \
{
    switch (ulReason)
    {
        case DLL_PROCESS_ATTACH:
            NiMainSDM::Init();
            break;
        case DLL_PROCESS_DETACH:
            NiMainSDM::Shutdown();
            NiStaticDataManager::SetRootLibrary(NULL, NULL);
            break;
    }
    return TRUE;
}
#endif
//---------------------------------------------------------------------------
void NiMainSDM::Init()
{
    NiImplementSDMInitCheck();

    // init default properties
    NiAlphaProperty::_SDMInit();
    NiDitherProperty::_SDMInit();
    NiFogProperty::_SDMInit();
    NiMaterialProperty::_SDMInit();
    NiRendererSpecificProperty::_SDMInit();
    NiShadeProperty::_SDMInit();
    NiSpecularProperty::_SDMInit();
    NiStencilProperty::_SDMInit();
    NiTexturingProperty::_SDMInit();
    NiVertexColorProperty::_SDMInit();
    NiWireframeProperty::_SDMInit();
    NiZBufferProperty::_SDMInit();

    NiImageConverter::_SDMInit();

    NiStream::_SDMInit();

    NiRegisterStream(NiAlphaAccumulator);
    NiRegisterStream(NiAlphaProperty);
    NiRegisterStream(NiAmbientLight);

    // NiAutoNormalParticles has been removed from the engine
    // Because it never added any data to its base class, we can
    // simply instantiate the base class in streaming.
//    NiRegisterStream(NiAutoNormalParticles);
    NiStream::RegisterLoader("NiAutoNormalParticles", 
        NiParticles::CreateObject);

    // NiAutoNormalParticlesData has been removed from the engine
    // Because it never added any data to its base class, we can
    // simply instantiate the base class in streaming.
//    NiRegisterStream(NiAutoNormalParticlesData);
    NiStream::RegisterLoader("NiAutoNormalParticlesData", 
        NiParticlesData::CreateObject);

    NiRegisterStream(NiBillboardNode);
    NiRegisterStream(NiBinaryExtraData);
    NiRegisterStream(NiBltSource);
    NiRegisterStream(NiBooleanExtraData);
    NiRegisterStream(NiBSPNode);
    NiRegisterStream(NiCamera);
    NiRegisterStream(NiScreenSpaceCamera);

    // NiClusterAccumulator has been removed from the engine
//    NiRegisterStream(NiClusterAccumulator);
    NiStream::RegisterLoader("NiClusterAccumulator", 
        NiAlphaAccumulator::CreateObject);
    
    // NiCollisionSwitch has been removed from the engine
    // Its behavior can be achieved with collision propagation flags
    // in NiAVObject.
//    NiRegisterStream(NiCollisionSwitch);
    NiStream::RegisterLoader("NiCollisionSwitch", NiNode::CreateObject);

    NiRegisterStream(NiColorExtraData);
    NiRegisterStream(NiDefaultAVObjectPalette);
    NiRegisterStream(NiDirectionalLight);
    NiRegisterStream(NiDitherProperty);
    NiRegisterStream(NiExtraData);
    NiRegisterStream(NiFloatExtraData);
    NiRegisterStream(NiFloatsExtraData);
    NiRegisterStream(NiFogProperty);
    NiRegisterStream(NiIntegerExtraData);
    NiRegisterStream(NiIntegersExtraData);
    NiRegisterStream(NiLODNode);
    NiRegisterStream(NiLines);
    NiRegisterStream(NiLinesData);
    NiRegisterStream(NiMaterialProperty);
    NiRegisterStream(NiNode);
    NiRegisterStream(NiPalette);
    NiRegisterStream(NiParticleMeshes);
    NiRegisterStream(NiParticleMeshesData);
    NiRegisterStream(NiParticles);
    NiRegisterStream(NiParticlesData);
    NiRegisterStream(NiPixelData);
    NiRegisterStream(NiPointLight);
    NiRegisterStream(NiRangeLODData);
    NiRegisterStream(NiRendererSpecificProperty);

    // NiRotatingParticles has been removed from the engine
    // Because it never added any data to its base class, we can
    // simply instantiate the base class in streaming.
//    NiRegisterStream(NiRotatingParticles);
    NiStream::RegisterLoader("NiRotatingParticles", 
        NiParticles::CreateObject);

    // We now create an NiParticlesData object when in the old system, we
    // would have created an NiRotatingParticlesData object
    // Because the NiRotatingParticlesData added an optional array of 
    // rotations, we need to flag the new NiParticlesData object inside a
    // new creation function, so that inside of NiParticlesData::LoadBinary,
    // we can look for the optional array of quaternions.
//    NiRegisterStream(NiRotatingParticlesData);
    NiStream::RegisterLoader("NiRotatingParticlesData", 
        NiParticlesData::CreateOldRotatingParticlesObject);

    NiRegisterStream(NiScreenLODData);
    NiRegisterStream(NiScreenGeometry);
    NiRegisterStream(NiScreenGeometryData);
    NiRegisterStream(NiScreenPolygon);
    NiRegisterStream(NiScreenTexture);
    NiRegisterStream(NiShadeProperty);
    NiRegisterStream(NiSkinData);
    NiRegisterStream(NiSkinInstance);
    NiRegisterStream(NiSkinPartition);
    NiRegisterStream(NiSortAdjustNode);
    NiRegisterStream(NiSourceTexture);
    NiRegisterStream(NiSourceCubeMap);
    NiRegisterStream(NiSpecularProperty);
    NiRegisterStream(NiSpotLight);
    NiRegisterStream(NiStencilProperty);
    NiRegisterStream(NiStringExtraData);
    NiRegisterStream(NiStringsExtraData);
    NiRegisterStream(NiSwitchNode);
    NiRegisterStream(NiSwitchStringExtraData);
    NiRegisterStream(NiTextureEffect);
    NiRegisterStream(NiTexturingProperty);
    NiRegisterStream(NiTriShape);
    NiRegisterStream(NiTriShapeData);
    NiRegisterStream(NiTriShapeDynamicData);
    NiRegisterStream(NiTriStrips);
    NiRegisterStream(NiTriStripsData);
    NiRegisterStream(NiVectorExtraData);
    NiRegisterStream(NiVertexColorProperty);
    NiRegisterStream(NiVertWeightsExtraData);
    NiRegisterStream(NiWireframeProperty);
    NiRegisterStream(NiZBufferProperty);

    NiScreenGeometryData::_SDMInit();
    NiTexture::RendererData::_SDMInit();

#ifndef PS2
    NiPoint3::_SDMInit();
#endif // #ifndef PS2

#ifdef WIN32
// identify processor to ensure that optimizations for it are installed
    NiProcessorSpecificCode::OptimizeMainEngineForProcessor(); 
#ifdef _DEBUG
    char pStr[256];
    sprintf(pStr, "Gamebryo Processor Detection:  Processor is: %s\n",
            NiProcessorSpecificCode::GetIdentityString());
    NiOutputDebugString(pStr);
#endif // #ifdef _DEBUG
#endif // #ifdef WIN32
}
//---------------------------------------------------------------------------
void NiMainSDM::Shutdown()
{
    NiImplementSDMShutdownCheck();

    NiUnregisterStream(NiAlphaAccumulator);
    NiUnregisterStream(NiAlphaProperty);
    NiUnregisterStream(NiAmbientLight);
    NiUnregisterStream(NiAutoNormalParticles);
    NiUnregisterStream(NiAutoNormalParticlesData);
    NiUnregisterStream(NiBillboardNode);
    NiUnregisterStream(NiBinaryExtraData);
    NiUnregisterStream(NiBltSource);
    NiUnregisterStream(NiBooleanExtraData);
    NiUnregisterStream(NiBSPNode);
    NiUnregisterStream(NiCamera);
    NiUnregisterStream(NiScreenSpaceCamera);
    NiUnregisterStream(NiClusterAccumulator);
    NiUnregisterStream(NiCollisionSwitch);
    NiUnregisterStream(NiColorExtraData);
    NiUnregisterStream(NiDefaultAVObjectPalette);
    NiUnregisterStream(NiDirectionalLight);
    NiUnregisterStream(NiDitherProperty);
    NiUnregisterStream(NiExtraData);
    NiUnregisterStream(NiFloatExtraData);
    NiUnregisterStream(NiFloatsExtraData);
    NiUnregisterStream(NiFogProperty);
    NiUnregisterStream(NiIntegerExtraData);
    NiUnregisterStream(NiIntegersExtraData);
    NiUnregisterStream(NiLODNode);
    NiUnregisterStream(NiLines);
    NiUnregisterStream(NiLinesData);
    NiUnregisterStream(NiMaterialProperty);
    NiUnregisterStream(NiNode);
    NiUnregisterStream(NiPalette);
    NiUnregisterStream(NiParticleMeshes);
    NiUnregisterStream(NiParticleMeshesData);
    NiUnregisterStream(NiParticles);
    NiUnregisterStream(NiParticlesData);
    NiUnregisterStream(NiPixelData);
    NiUnregisterStream(NiPointLight);
    NiUnregisterStream(NiRangeLODData);
    NiUnregisterStream(NiRendererSpecificProperty);
    NiUnregisterStream(NiRotatingParticles);
    NiUnregisterStream(NiRotatingParticlesData);
    NiUnregisterStream(NiScreenGeometry);
    NiUnregisterStream(NiScreenGeometryData);
    NiUnregisterStream(NiScreenLODData);
    NiUnregisterStream(NiScreenPolygon);
    NiUnregisterStream(NiScreenTexture);
    NiUnregisterStream(NiShadeProperty);
    NiUnregisterStream(NiSkinData);
    NiUnregisterStream(NiSkinInstance);
    NiUnregisterStream(NiSkinPartition);
    NiUnregisterStream(NiSortAdjustNode);
    NiUnregisterStream(NiSourceTexture);
    NiUnregisterStream(NiSpecularProperty);
    NiUnregisterStream(NiSpotLight);
    NiUnregisterStream(NiStencilProperty);
    NiUnregisterStream(NiStringExtraData);
    NiUnregisterStream(NiStringsExtraData);
    NiUnregisterStream(NiSwitchNode);
    NiUnregisterStream(NiSwitchStringExtraData);
    NiUnregisterStream(NiTextureEffect);
    NiUnregisterStream(NiTexturingProperty);
    NiUnregisterStream(NiTriShape);
    NiUnregisterStream(NiTriShapeData);
    NiUnregisterStream(NiTriShapeDynamicData);
    NiUnregisterStream(NiTriStrips);
    NiUnregisterStream(NiTriStripsData);
    NiUnregisterStream(NiVectorExtraData);
    NiUnregisterStream(NiVertexColorProperty);
    NiUnregisterStream(NiVertWeightsExtraData);
    NiUnregisterStream(NiWireframeProperty);
    NiUnregisterStream(NiZBufferProperty);

    NiAlphaProperty::_SDMShutdown();
    NiDitherProperty::_SDMShutdown();
    NiFogProperty::_SDMShutdown();
    NiMaterialProperty::_SDMShutdown();
    NiRendererSpecificProperty::_SDMShutdown();
    NiShadeProperty::_SDMShutdown();
    NiSpecularProperty::_SDMShutdown();
    NiStencilProperty::_SDMShutdown();
    NiTexturingProperty::_SDMShutdown();
    NiVertexColorProperty::_SDMShutdown();
    NiWireframeProperty::_SDMShutdown();
    NiZBufferProperty::_SDMShutdown();

    NiImageConverter::_SDMShutdown();
    NiStream::_SDMShutdown();
    NiRenderer::_SDMShutdown();

    NiScreenGeometryData::_SDMShutdown();
    NiTexture::RendererData::_SDMShutdown();

#ifndef PS2
    NiPoint3::_SDMShutdown();
#endif


    // Shutdown shared memory pool
    NiAllocatorShutdown(unsigned int);
}
//---------------------------------------------------------------------------
