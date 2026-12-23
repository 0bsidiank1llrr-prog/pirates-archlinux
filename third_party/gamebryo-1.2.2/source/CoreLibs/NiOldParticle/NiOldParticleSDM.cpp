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
#include "NiOldParticlePCH.h"

#include "NiOldParticleSDM.h"
#include "NiOldParticle.h"

NiImplementSDMConstructor(NiOldParticle);

#ifdef NIOLDPARTICLE_EXPORT
NiImplementDllMain(NiOldParticle);
#endif

//---------------------------------------------------------------------------
void NiOldParticleSDM::Init()
{
    NiImplementSDMInitCheck();

    NiRegisterStream(NiGravity);
    NiRegisterStream(NiParticleBomb);
    NiRegisterStream(NiParticleColorModifier);
    NiRegisterStream(NiParticleGrowFade);
    NiRegisterStream(NiParticleMeshModifier);
    NiRegisterStream(NiParticleRotation);
    NiRegisterStream(NiParticleSystemController);
    NiRegisterStream(NiPlanarCollider);
    NiRegisterStream(NiSphericalCollider);
}
//---------------------------------------------------------------------------
void NiOldParticleSDM::Shutdown()
{
    NiImplementSDMShutdownCheck();

    NiUnregisterStream(NiGravity);
    NiUnregisterStream(NiParticleBomb);
    NiUnregisterStream(NiParticleColorModifier);
    NiUnregisterStream(NiParticleGrowFade);
    NiUnregisterStream(NiParticleMeshModifier);
    NiUnregisterStream(NiParticleRotation);
    NiUnregisterStream(NiParticleSystemController);
    NiUnregisterStream(NiPlanarCollider);
    NiUnregisterStream(NiSphericalCollider);
}
//---------------------------------------------------------------------------
