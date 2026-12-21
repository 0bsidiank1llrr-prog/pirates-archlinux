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

#include "NiParticleSystemController.h"
#include "NiEmitterModifier.h"
#include "NiParticleCollider.h"
#include "NiParticleRotation.h"
#include <NiCloningProcess.h>
#include <NiParticleMeshes.h>
#include <NiParticleMeshesData.h>
#include <NiParticles.h>
#include <NiParticlesData.h>
#include <NiVersion.h>

//---------------------------------------------------------------------------
// The following copyright notice may not be removed.
static char NDLCopyRight[] NI_UNUSED = 
    "Copyright 2005 Numerical Design, Ltd.";
//---------------------------------------------------------------------------
static char acGamebryoVersion[] NI_UNUSED = 
    GAMEBRYO_MODULE_VERSION_STRING(NiOldParticle);
//---------------------------------------------------------------------------

NiImplementRTTI(NiParticleSystemController, NiTimeController);

const float NiParticleSystemController::ms_fEpsilon = 0.0001f;

//---------------------------------------------------------------------------
NiParticleSystemController::NiParticleSystemController()
{
    m_fScaledLastTime = 0.0f;

    m_fSpeed = 0.0f;
    m_fSpeedVar = 0.0f;
    m_fDirDeclination = 0.0f;
    m_fDirDeclinationVar = 0.0f;
    m_fDirPlanarAngle = 0.0f;
    m_fDirPlanarAngleVar = 0.0f;
    
    m_kInitialNormal = NiPoint3::UNIT_X;
    m_kInitialColor = NiColorA::WHITE;
    m_fInitialSize = 1.0f;

    m_fEmitStart = 0.0f;
    m_fEmitStop = 0.0f;
    m_bReset = false;

    m_fBirthRate = 0.0f;
    m_fLifeSpan = 0.0f;
    m_fLifeSpanVar = 0.0f;
    m_bUseBirthRate = false;
    m_bSpawnOnDeath = false;

    m_fEmitterWidth = 0.0f;
    m_fEmitterHeight = 0.0f;
    m_fEmitterDepth = 0.0f;

    m_pkEmitter = 0;

    m_usNumGenerations = 1;
    m_fPercentageSpawned = 1.0f;
    m_usMultiplier = 0;
    m_fSpeedChaos = 0.0f;
    m_fDirChaos = 0.0f;

    m_usNumParticles = 0;
    m_usNumActiveParticles = 0;
    m_usCurrentParticle = 0;
    m_pkParticles = 0;

    m_spEmitterModifiers = 0;

    m_spParticleModifiers = 0;
    m_spParticleColliders = 0;

    m_bStaticBound = (NiBool) true;
    m_kStaticModelBound.SetCenter(NiPoint3::ZERO);
    m_kStaticModelBound.SetRadius(0.0f);

    m_bFirstTime = true;
    m_fLastEmit = 0.0f;
}
//---------------------------------------------------------------------------
NiParticleSystemController::~NiParticleSystemController()
{
    delete[] m_pkParticles;

    m_spEmitterModifiers = 0;
    m_spParticleModifiers = 0;
    m_spParticleColliders = 0;
}
//---------------------------------------------------------------------------
void NiParticleSystemController::Reset()
{
    m_usNumActiveParticles = 0;
    ((NiParticles*)m_pTarget)->SetActiveVertexCount(0);
    m_bFirstTime = true;
}
//---------------------------------------------------------------------------
void NiParticleSystemController::Update(float fTime) 
{
    if (DontDoUpdate(fTime))
        return;

    if (m_fScaledTime < m_fScaledLastTime && m_bReset)
    {
        Reset();
    }

    if (m_spEmitterModifiers)
    {
        m_spEmitterModifiers->Update(m_fScaledTime);
    }

    // Special case for first update - perform run-up
    if (m_bFirstTime)
    {
        float fSampleTime = m_fScaledLastTime = m_fEmitStart;
        while (m_fScaledTime - fSampleTime > ms_fEpsilon)
        {
            UpdateParticles(fSampleTime);

            // Sample at 30 fps
            fSampleTime += 0.0333333333f;
        }
    }

    UpdateParticles(m_fScaledTime);

    assert(((NiParticles*)m_pTarget)->GetModelData());
    ((NiParticles*)m_pTarget)->GetModelData()->MarkAsChanged(
        NiGeometryData::VERTEX_MASK | NiGeometryData::NORMAL_MASK | 
        NiGeometryData::COLOR_MASK);
}
//---------------------------------------------------------------------------
void NiParticleSystemController::UpdateParticles(float fTime)
{
    assert(m_pTarget && NiIsKindOf(NiParticles, m_pTarget));
    NiParticles* pkParticles = (NiParticles*) m_pTarget;

    NiParticlesData* pkParticlesData = 
        (NiParticlesData*)pkParticles->GetModelData();

    // Keeps track of new particles to prevent droughts, bursts
    if (m_bFirstTime)
        m_fLastEmit = m_fScaledLastTime = fTime;

    // Check for loops
    float fTimeModifier = 0.0f;
    if (fTime < m_fScaledLastTime)
    {
        // Loop - modify times of death
        // assert not REVERSE?
        fTimeModifier = (m_fHiKeyTime - m_fLoKeyTime) * m_fFrequency;

        if (m_bReset)
        {
            m_fScaledLastTime = m_fLastEmit = 0.0f;
            pkParticlesData->SetActiveVertexCount(0);
            m_usNumActiveParticles = 0;
        }
        else
        {
            m_fScaledLastTime -= fTimeModifier;
        }
    }

    // Iterate over all particles
    NiPerParticleData* pkCurrentParticle = GetFirstParticle();
    while (pkCurrentParticle)
    {
        ParticleUpdate(fTime, fTimeModifier, pkCurrentParticle, 
            pkParticlesData);
        pkCurrentParticle = GetNextParticle();
    }

    // Create new particles
    float fRate;
    if (m_bUseBirthRate)
    {
        fRate = m_fBirthRate;
    }
    else
    {
        // If particles live longer than one loop cycle, make sure they
        //   are all created in the emit time allotted.
        if (m_fLifeSpan >= (m_fHiKeyTime - m_fLoKeyTime))
            fRate = (float)(m_usNumParticles) / (m_fEmitStop - m_fEmitStart);
        else
            fRate = (float)(m_usNumParticles) / m_fLifeSpan;
    }

    // Make sure emitting doesn't suffer from excessive frame rate
    unsigned short usNewParticles = 0;
    float fNewEmitTime = m_fLastEmit;
    if (fTime >= m_fEmitStart)
    {
        float fEmitStart = m_fEmitStart;
        if (m_fLastEmit > fEmitStart)
            fEmitStart = m_fLastEmit;

        float fEmitStop = fTime;
        if (fTime > m_fEmitStop)
            fEmitStop = m_fEmitStop;

        if (fEmitStop > fEmitStart)
        {
            usNewParticles = (unsigned short)(fRate * 
                (fEmitStop - fEmitStart));

            fNewEmitTime += (float)usNewParticles / fRate;
        }
        else
        {
            // Emit off - reset Emit time
            fNewEmitTime = fTime;
        }
    }
    else
    {
        // Emit off - reset Emit time
        fNewEmitTime = fTime;
    }

    NiPoint3 kTargetAccum = NiPoint3::ZERO;
    NiMatrix3 kTargetToEmitterRotate = NiMatrix3::IDENTITY; 
    if (m_pkEmitter)
    {
        // Target will not yet have been updated
        // Emitter may not have been - must assume that it was.
        NiAVObject* pkTargetParent = pkParticles->GetParent();
        NiMatrix3 kTargetRotate = pkTargetParent->GetWorldRotate() * 
            pkParticles->GetRotate();
        NiMatrix3 kEmitterRotate = m_pkEmitter->GetWorldRotate();
        
        kTargetToEmitterRotate = kTargetRotate.TransposeTimes(
            kEmitterRotate);

        kTargetAccum = kTargetRotate.Transpose() * 
            (m_pkEmitter->GetWorldTranslate() - 
            pkTargetParent->GetWorldTranslate()) - 
            pkParticles->GetRotate().Transpose() * pkParticles->GetTranslate();
    }

    while (usNewParticles-- > 0 && 
        m_usNumActiveParticles + 1 < m_usNumParticles)
    {
        NiPerParticleData* pkNewParticle = AddNewParticle(fTime, 
            m_fLastEmit, kTargetToEmitterRotate, kTargetAccum);
        ParticleUpdate(fTime, 0.0f, pkNewParticle, pkParticlesData, true);
    }

    m_fLastEmit = fNewEmitTime;


    if (!m_bStaticBound)
    {
        pkParticles->GetModelBound().ComputeFromData(
            pkParticlesData->GetActiveVertexCount(), 
            pkParticlesData->GetVertices());
    }
    else
    {
        // Push a new model-space bound down to the particle system
        pkParticles->GetModelBound().SetRadius(
            m_kStaticModelBound.GetRadius());

        pkParticles->GetModelBound().SetCenter(
            m_kStaticModelBound.GetCenter() + kTargetAccum);
    }

    m_fScaledLastTime = fTime;
    m_bFirstTime = false;
}
//---------------------------------------------------------------------------
void NiParticleSystemController::ParticleUpdate(float fTime, 
    float fTimeModifier, NiPerParticleData* pkCurrentParticle,
    NiParticlesData* pkParticlesData, bool bNewParticle)
{
    // Update age
    float fTimeStepStart = m_fScaledLastTime;
    if (bNewParticle)
    {
        // Age already updated - reset beginning of timestep
        fTimeStepStart = fTime - pkCurrentParticle->m_fAge;
    }
    else
    {
        pkCurrentParticle->m_fAge += fTime - fTimeStepStart;
    }

    // Update position and death - could be particle modifiers, but
    //   since these are always applicable, this is not necessary

    // Update death
    if (pkCurrentParticle->m_fAge > pkCurrentParticle->m_fLifeSpan)
    {
        if (m_bSpawnOnDeath)
        {
            SpawnParticles(fTime, fTime + pkCurrentParticle->m_fLifeSpan - 
                pkCurrentParticle->m_fAge - fTimeModifier, 
                pkCurrentParticle);
        }

        RemoveParticle(pkCurrentParticle);

        return;
    }

    // Update non-collision particle modifiers
    if (m_spParticleModifiers)
    {
        m_spParticleModifiers->Update(fTime + fTimeModifier, 
            pkCurrentParticle);
    }

    // Determine first collision, if it exists
    NiParticleCollider* pkFirstCollision = 0;
    float fCollisionTime = fTime;

    if (m_spParticleColliders)
    {
        pkFirstCollision = m_spParticleColliders->Resolve(
            fTimeStepStart, fCollisionTime, pkCurrentParticle);

        // Potential for multiple collisions?
    }

    // Update collision modifier
    if (pkFirstCollision)
    {
        if (!pkFirstCollision->Update(fTime + fTimeModifier, 
            pkCurrentParticle))
        {
            // Collision killed particle
            return;
        }
    }
    else
    {
        fCollisionTime = fTimeStepStart;
    }

    // Update position based on any collision
    NiPoint3 kDeltaPosition = pkCurrentParticle->m_kVelocity * 
        (fTime - fCollisionTime);
    pkParticlesData->GetVertices()[pkCurrentParticle->m_usIndex] += 
        kDeltaPosition;

    pkCurrentParticle->m_fLastUpdate = fTime;
}
//---------------------------------------------------------------------------
void NiParticleSystemController::SetTarget(NiObjectNET* pkTarget)
{
    NiTimeController::SetTarget(pkTarget);

    if (m_pTarget)
    {
        assert(NiIsKindOf(NiParticles, m_pTarget));
        NiParticles* pkParticles = (NiParticles*) m_pTarget;

        delete[] m_pkParticles;

        m_usNumParticles = pkParticles->GetVertexCount();
        pkParticles->SetActiveVertexCount(0);
        m_usNumActiveParticles = m_usCurrentParticle = 0;

        m_pkParticles = new NiPerParticleData[m_usNumParticles];
        // No need to initialize; data will be set before use        
    }
}
//---------------------------------------------------------------------------
void NiParticleSystemController::ComputeStaticTargetBound()
{
    const float fDelta = 0.10f;
    const float fOversize = 1.05f;
    float fBegin = GetBeginKeyTime();
    float fEnd = GetEndKeyTime();
    unsigned int uiNumSamples =
        (int) ((fEnd - fBegin) / fDelta) + 1;

    NiParticles* pkParticles = NiDynamicCast(NiParticles, m_pTarget);
    assert(pkParticles);
    NiTArray<const NiBound*> kBounds(uiNumSamples);

    // store the "first call" flag to reset for the first "real" call to Update
    bool bFirst = m_bFirstTime;

    // store the active flag
    bool bActive = GetActive();
    SetActive(true);

    m_bStaticBound = false;
    float fTime = fBegin;
    unsigned int i = 0;
    for ( ; fTime <= fEnd && i < uiNumSamples; fTime += fDelta, i++)
    {
        NiBound* pB = new NiBound;
        assert(pB);

        // Update particle system and store bound for that update
        Update(fTime);
        *pB = pkParticles->GetModelBound();
        kBounds.SetAt(i, pB);
    }

    m_kStaticModelBound.ComputeMinimalBound(kBounds);

    // Inflate bounding volume slightly for safety
    m_kStaticModelBound.SetRadius(m_kStaticModelBound.GetRadius() * fOversize);
    pkParticles->SetModelBound(m_kStaticModelBound);
    m_bStaticBound = true;
    SetActive(bActive);

    // Clean up
    for (unsigned int j = 0; j < i; j++)
    {
        NiBound* pB = (NiBound*)kBounds.RemoveAt(j);
        delete pB;
    }

    m_bFirstTime = bFirst;
}
//---------------------------------------------------------------------------
NiPerParticleData* NiParticleSystemController::GetFirstParticle()
{
    m_usCurrentParticle = 0;
    if (m_usNumActiveParticles)
        return m_pkParticles + m_usCurrentParticle++;
    else
        return NULL;
}
//---------------------------------------------------------------------------
NiPerParticleData* NiParticleSystemController::GetNextParticle()
{
    if (m_usCurrentParticle < m_usNumActiveParticles)
        return m_pkParticles + m_usCurrentParticle++;
    else
        return NULL;
}
//---------------------------------------------------------------------------
void NiParticleSystemController::RemoveParticle(
    NiPerParticleData* pkOldParticle)
{
    if (m_usNumActiveParticles == 0)
        return;

    m_usNumActiveParticles--;
    NiParticlesData* pkParticlesData = (NiParticlesData*)
        ((NiParticles*)m_pTarget)->GetModelData();
    
    pkParticlesData->RemoveParticle(pkOldParticle->m_usIndex);

    // Copy last particle's data to current particle
    NiPerParticleData* pkLastParticle = m_pkParticles + m_usNumActiveParticles;

    if (pkLastParticle != pkOldParticle)
    {
        pkOldParticle->m_kVelocity = pkLastParticle->m_kVelocity;
        pkOldParticle->m_fAge = pkLastParticle->m_fAge;
        pkOldParticle->m_fLifeSpan = pkLastParticle->m_fLifeSpan;
        pkOldParticle->m_usGeneration = pkLastParticle->m_usGeneration;
        // m_usIndex will stay the same
    }

    // Reset current particle
    m_usCurrentParticle--;
}
//---------------------------------------------------------------------------
void NiParticleSystemController::SpawnParticles(float fCurrentTime, 
    float fSpawnTime, NiPerParticleData* pkOldParticle)
{
    if (pkOldParticle->m_usGeneration >= m_usNumGenerations ||
        NiUnitRandom() > m_fPercentageSpawned)
    {
        return;
    }

    unsigned short usNewParticles = m_usMultiplier;
    if (m_usNumParticles < usNewParticles + m_usNumActiveParticles)
    {
        usNewParticles = m_usNumParticles - m_usNumActiveParticles;
    }

    NiMatrix3 kTargetToEmitterRotate;
    NiPoint3 kTargetAccum;

    if (m_pkEmitter)
    {
        // Target will not yet have been updated
        // Emitter may not have been - must assume that it was.
        NiAVObject* pkTarget = (NiAVObject*)m_pTarget;
        NiAVObject* pkTargetParent = pkTarget->GetParent();
        NiMatrix3 kTargetRotate = pkTargetParent->GetWorldRotate() * 
            pkTarget->GetRotate();
        NiMatrix3 kEmitterRotate = m_pkEmitter->GetWorldRotate();
        kTargetToEmitterRotate = 
            kTargetRotate.TransposeTimes(kEmitterRotate);

        kTargetAccum = kTargetRotate.Transpose() * 
            (m_pkEmitter->GetWorldTranslate() - 
            pkTargetParent->GetWorldTranslate()) - 
            pkTarget->GetRotate().Transpose() * pkTarget->GetTranslate();
    }

    for (unsigned short usI = 0; usI < usNewParticles; usI++)
    {
        AddNewParticle(fCurrentTime, fSpawnTime, kTargetToEmitterRotate, 
            kTargetAccum, pkOldParticle);
    }
}
//---------------------------------------------------------------------------
NiPerParticleData* NiParticleSystemController::AddNewParticle(float fTime, 
    float fLastTime, const NiMatrix3& kTargetToEmitterRotate, 
    const NiPoint3& kTargetAccum, NiPerParticleData* pkOldParticle)
{
    if (fLastTime > fTime)
    {
        fLastTime -= (m_fHiKeyTime - m_fLoKeyTime) * m_fFrequency;
    }

    assert(m_pTarget && NiIsKindOf(NiParticles, m_pTarget));
    NiParticles* pkParticles = (NiParticles*) m_pTarget;

    NiParticlesData* pkParticlesData = 
        (NiParticlesData*)pkParticles->GetModelData();

    NiPerParticleData* pkNewParticle = m_pkParticles + 
        m_usNumActiveParticles;

    // Record new particle
    unsigned short usNumActive = pkParticlesData->GetActiveVertexCount();
    pkNewParticle->m_usIndex = usNumActive;
    pkParticlesData->SetActiveVertexCount(usNumActive + 1);
    m_usNumActiveParticles++;

    NiPoint3* pkVertex = pkParticlesData->GetVertices();
    NiPoint3* pkNormal = pkParticlesData->GetNormals();
    NiColorA* pkColor = pkParticlesData->GetColors();
    float* pfRadii = pkParticlesData->GetRadii();
    float* pfSize = pkParticlesData->GetSizes();

    if (pkOldParticle)
    {
        // Calculate age - not random, but based on spawn time
        float fAge = (fTime - fLastTime);

        // Calculate new velocity based on original and speed, direction chaos
        float fOrigSpeed = pkOldParticle->m_kVelocity.Length();

        float fDeltaSpeedFactor = m_fSpeedChaos * NiUnitRandom();

        // Add or subtract based on speed up/slow down factor
        float fNewSpeed = (1.0f + fDeltaSpeedFactor) * fOrigSpeed;

        // Calculate directional chaos
        float fDecChaos = NiUnitRandom() * m_fDirChaos * NI_PI;
        float fPlanChaos = NiUnitRandom() * NI_TWO_PI;

        float fSinDecChaos = NiSin(fDecChaos);
        NiPoint3 kDirChaos(fSinDecChaos * NiCos(fPlanChaos),
            fSinDecChaos * NiSin(fPlanChaos), NiCos(fDecChaos));

        // Rotate directional chaos to line up with original direction
        // Original direction = (x,y,z), length = l;
        // Rotation: angle = acos(z/l), axis = (y,-x,0)
        float fX = pkOldParticle->m_kVelocity.x;
        float fY = pkOldParticle->m_kVelocity.y;
        NiMatrix3 kS(NiPoint3(0.0f,0.0f,fX),NiPoint3(0.0f,0.0f,fY),
            NiPoint3(-fX,-fY,0.0f));

        float fTestVal = (kDirChaos.Cross(pkOldParticle->m_kVelocity))
            * NiPoint3(fY, -fX, 0.0f);
        NiMatrix3 kRot = NiMatrix3::IDENTITY;
        if (fTestVal > ms_fEpsilon)
        {
            // fX or fY != 0
            kRot = kRot + kS * (kRot + kS *
                ((fOrigSpeed - pkOldParticle->m_kVelocity.z) / 
                (fX * fX + fY * fY))) * (1.0f / fOrigSpeed);
        }
        else if (-fTestVal > ms_fEpsilon)
        {
            // fX or fY != 0
            kRot = kRot - kS * (kRot - kS *
                ((fOrigSpeed - pkOldParticle->m_kVelocity.z) / 
                (fX * fX + fY * fY))) * (1.0f / fOrigSpeed);
        }
        else // fX and fY == 0.0f
        {
            if (pkOldParticle->m_kVelocity.z < 0.0f)
            {
                kRot = NiMatrix3(NiPoint3(-1.0f, 0.0f, 0.0f),
                    NiPoint3(0.0f, -1.0f, 0.0f), NiPoint3(0.0f, 0.0f, -1.0f));
            }
        }

        NiMatrix3 kTempMat = kRot * fNewSpeed;
        pkNewParticle->m_kVelocity = kTempMat * kDirChaos;

        // Various other initializations
        pkNewParticle->m_fAge = fAge;
        pkNewParticle->m_fLifeSpan = m_fLifeSpan + m_fLifeSpanVar * 
            (NiUnitRandom() - 0.5f);
        pkNewParticle->m_usGeneration = pkOldParticle->m_usGeneration + 1;
        pkNewParticle->m_kRotationAxis = pkOldParticle->m_kRotationAxis;

        unsigned short usOldIndex = pkOldParticle->m_usIndex;

        // pVertex must exist
        pkVertex[usNumActive] = pkVertex[usOldIndex];

        if (pkNormal)
            pkNormal[usNumActive] = pkNormal[usOldIndex];
        if (pkColor)
            pkColor[usNumActive] = pkColor[usOldIndex];
        if (pfRadii)
            pfRadii[usNumActive] = pfRadii[usOldIndex];
        if (pfSize)
            pfSize[usNumActive] = pfSize[usOldIndex];
    }
    else
    {
        // Calculate random age
        float fAge = NiUnitRandom() * (fTime - fLastTime);

        // Calculate new speed
        float fSpeed = m_fSpeed + m_fSpeedVar * (NiUnitRandom() - 0.5f);

        // Calculate new direction
        float fDec = m_fDirDeclination + 
            m_fDirDeclinationVar * NiSymmetricRandom();
        float fPlan = m_fDirPlanarAngle + 
            m_fDirPlanarAngleVar * NiSymmetricRandom();

        float fSinDec = NiSin(fDec);
        NiPoint3 kDir(fSinDec * NiCos(fPlan), fSinDec * NiSin(fPlan), 
            NiCos(fDec));

        pkNewParticle->m_kVelocity = fSpeed * kDir;

        // Various other initializations
        pkNewParticle->m_fAge = fAge;
        pkNewParticle->m_fLifeSpan = m_fLifeSpan + m_fLifeSpanVar * 
            (NiUnitRandom() - 0.5f);
        pkNewParticle->m_usGeneration = 0;
        pkNewParticle->m_kRotationAxis = NiPoint3::UNIT_X;

        pkVertex[usNumActive] = NiPoint3(
            m_fEmitterWidth * (NiUnitRandom() - 0.5f),
            m_fEmitterHeight * (NiUnitRandom() - 0.5f),
            m_fEmitterDepth * (NiUnitRandom() - 0.5f));
        if (m_pkEmitter)
        {
            // Update initial velocity
            pkNewParticle->m_kVelocity = kTargetToEmitterRotate * 
                pkNewParticle->m_kVelocity;

            // Update initial position
            pkVertex[usNumActive] = 
                kTargetToEmitterRotate * pkVertex[usNumActive] +
                kTargetAccum;
        }

        if (pkNormal)
            pkNormal[usNumActive] = m_kInitialNormal;
        if (pkColor)
            pkColor[usNumActive] = m_kInitialColor;
        if (pfRadii)
            pfRadii[usNumActive] = m_fInitialSize;
        if (pfSize)
            pfSize[usNumActive] = 1.0f;
    }

    pkNewParticle->m_fLastUpdate = fTime - pkNewParticle->m_fAge;

    if (m_spParticleModifiers)
        m_spParticleModifiers->Initialize(pkNewParticle);

    return pkNewParticle;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiParticleSystemController::CreateClone(
    NiCloningProcess& kCloning)
{
    NiParticleSystemController* pkCtrl = new NiParticleSystemController;
    CopyMembers(pkCtrl, kCloning);

    if (m_pTarget && ((NiParticles*)m_pTarget)->GetModelData())
    {
        NiParticlesData* pkData =
            (NiParticlesData*)((NiParticles*)m_pTarget)->GetModelData();

        unsigned short usVertices = pkData->GetVertexCount();
        NiPoint3* pkVertex = new NiPoint3[usVertices];
        memcpy(pkVertex, pkData->GetVertices(),
            usVertices * sizeof(*pkVertex));

        NiColorA* pkColor = 0;
        if (pkData->GetColors())
        {
            pkColor = new NiColorA[usVertices];
            memcpy(pkColor, pkData->GetColors(),
                usVertices * sizeof(*pkColor));
        }

        NiParticlesData* pkNewData = 0;

        NiPoint3* pkNormal = 0;
        if (pkData->GetNormals())
        {
            pkNormal = new NiPoint3[usVertices];
            memcpy(pkNormal, pkData->GetNormals(),
                usVertices * sizeof(*pkNormal));
        }

        NiQuaternion* pkRot = 0;
        if (pkData->GetRotations())
        {
            pkRot = new NiQuaternion[usVertices];
            memcpy(pkRot, pkData->GetRotations(),
                usVertices * sizeof(*pkRot));
        }

        if (NiIsKindOf(NiParticleMeshesData, pkData))
        {
            NiParticleMeshesData* pkMeshData =
                (NiParticleMeshesData*)pkData;

            NiParticleMeshesData* pkNewMeshData =
                new NiParticleMeshesData(usVertices, pkVertex, pkNormal,
                pkColor, pkRot);

            unsigned int uiNumMeshes =
                pkMeshData->GetContainerNode()->GetArrayCount();
            for (unsigned int i = 0; i < uiNumMeshes; i++)
            {
                NiAVObject* pkMesh = pkMeshData->GetMeshAt(i);
                if (pkMesh)
                {
                    pkNewMeshData->SetMeshAt(i,
                        (NiAVObject*) pkMesh->CreateClone(kCloning));
                }
            }

            pkNewData = pkNewMeshData;
        }
        else // non-mesh Particles
        {
            pkNewData = new NiParticlesData(usVertices, pkVertex,
                pkNormal, pkColor, pkRot);
        }

        if (pkNewData)
        {
            float* pfRadii = new float[usVertices];
            memcpy(pfRadii, pkData->GetRadii(),
                usVertices * sizeof(*pfRadii));
            pkNewData->ReplaceRadii(pfRadii);

            pkNewData->SetActiveVertexCount(
                pkData->GetActiveVertexCount());

            float* pfSizes = new float[usVertices];
            memcpy(pfSizes, pkData->GetSizes(),
                usVertices * sizeof(*pfSizes));
            pkNewData->ReplaceSizes(pfSizes);

            ((NiParticles*)m_pTarget)->SetModelData(pkNewData);
        }
    }

    return pkCtrl;
}
//---------------------------------------------------------------------------
void NiParticleSystemController::CopyMembers(
    NiParticleSystemController* pkDest,
    NiCloningProcess& kCloning)
{
    NiTimeController::CopyMembers(pkDest, kCloning);

    pkDest->m_fSpeed = m_fSpeed;
    pkDest->m_fSpeedVar = m_fSpeedVar;
    pkDest->m_fDirDeclination = m_fDirDeclination;
    pkDest->m_fDirDeclinationVar = m_fDirDeclinationVar;
    pkDest->m_fDirPlanarAngle = m_fDirPlanarAngle;
    pkDest->m_fDirPlanarAngleVar = m_fDirPlanarAngleVar;

    pkDest->m_kInitialNormal = m_kInitialNormal;
    pkDest->m_kInitialColor = m_kInitialColor;
    pkDest->m_fInitialSize = m_fInitialSize;

    pkDest->m_fEmitStart = m_fEmitStart;
    pkDest->m_fEmitStop = m_fEmitStop;
    pkDest->m_bReset = m_bReset;

    pkDest->m_fBirthRate = m_fBirthRate;
    pkDest->m_fLifeSpan = m_fLifeSpan;
    pkDest->m_fLifeSpanVar = m_fLifeSpanVar;
    pkDest->m_bUseBirthRate = m_bUseBirthRate;
    pkDest->m_bSpawnOnDeath = m_bSpawnOnDeath;

    pkDest->m_fEmitterWidth = m_fEmitterWidth;
    pkDest->m_fEmitterHeight = m_fEmitterHeight;
    pkDest->m_fEmitterDepth = m_fEmitterDepth;

    // Spawn variables
    pkDest->m_usNumGenerations = m_usNumGenerations;
    pkDest->m_fPercentageSpawned = m_fPercentageSpawned;
    pkDest->m_usMultiplier = m_usMultiplier;
    pkDest->m_fSpeedChaos = m_fSpeedChaos;
    pkDest->m_fDirChaos = m_fDirChaos;

    pkDest->m_usNumParticles = m_usNumParticles;
    pkDest->m_usNumActiveParticles = m_usNumActiveParticles;
    pkDest->m_usCurrentParticle = m_usCurrentParticle;

    pkDest->m_pkParticles = new NiPerParticleData[m_usNumParticles];
    for (unsigned int i = 0; i < m_usNumActiveParticles; i++)
    {
        pkDest->m_pkParticles[i].m_fAge = m_pkParticles[i].m_fAge;
        pkDest->m_pkParticles[i].m_fLastUpdate = 
            m_pkParticles[i].m_fLastUpdate;
        pkDest->m_pkParticles[i].m_fLifeSpan = m_pkParticles[i].m_fLifeSpan;
        pkDest->m_pkParticles[i].m_kRotationAxis = 
            m_pkParticles[i].m_kRotationAxis;
        pkDest->m_pkParticles[i].m_kVelocity = m_pkParticles[i].m_kVelocity;
        pkDest->m_pkParticles[i].m_usGeneration = 
            m_pkParticles[i].m_usGeneration;
        pkDest->m_pkParticles[i].m_usIndex = m_pkParticles[i].m_usIndex;
    }
    
    if (m_spEmitterModifiers)
    {
        pkDest->m_spEmitterModifiers = 
            (NiEmitterModifier*)m_spEmitterModifiers->CreateClone(kCloning);
    }
    else
    {
        pkDest->m_spEmitterModifiers = 0;
    }

    if (m_spParticleModifiers)
    {
        pkDest->m_spParticleModifiers = 
            (NiParticleModifier*)m_spParticleModifiers->CreateClone(
                kCloning);
    }
    else
    {
        pkDest->m_spParticleModifiers = 0;
    }

    if (m_spParticleColliders)
    {
        pkDest->m_spParticleColliders = 
            (NiParticleCollider*)m_spParticleColliders->CreateClone(
                kCloning);
    }
    else
    {
        pkDest->m_spParticleColliders = 0;
    }

    pkDest->m_bStaticBound = m_bStaticBound;
    pkDest->m_kStaticModelBound = m_kStaticModelBound;
}
//---------------------------------------------------------------------------
void NiParticleSystemController::ProcessClone(
    NiCloningProcess& kCloning)
{
    NiTimeController::ProcessClone(kCloning);

    NiObject* pkDest;
    bool bCloned = kCloning.m_pkCloneMap->GetAt(this, pkDest);
    assert (bCloned);
    NiParticleSystemController* pkController = 
        (NiParticleSystemController*)pkDest;

    if (m_pkEmitter)
    {
        NiObject* pkClone;
        bCloned = kCloning.m_pkCloneMap->GetAt(m_pkEmitter, pkClone);
        if (bCloned)
        {
            assert (m_pkEmitter->GetRTTI() == pkClone->GetRTTI());
            pkController->m_pkEmitter = (NiAVObject*) pkClone;
        }
        else
        {
            pkController->m_pkEmitter = m_pkEmitter;
        }
    }

    // Only a NiParticleMeshModifier uses this call
    if (m_spParticleModifiers)
    {
        m_spParticleModifiers->ProcessClone(kCloning);
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiParticleSystemController::CreateObject()
{
    return new NiParticleSystemController;
}
//---------------------------------------------------------------------------
void NiParticleSystemController::LoadBinary(NiStream& kStream)
{
    NiTimeController::LoadBinary(kStream);

    NiStreamLoadBinary(kStream,m_fSpeed);
    NiStreamLoadBinary(kStream,m_fSpeedVar);
    NiStreamLoadBinary(kStream,m_fDirDeclination);
    NiStreamLoadBinary(kStream,m_fDirDeclinationVar);
    NiStreamLoadBinary(kStream,m_fDirPlanarAngle);
    NiStreamLoadBinary(kStream,m_fDirPlanarAngleVar);

    m_kInitialNormal.LoadBinary(kStream);
    m_kInitialColor.LoadBinary(kStream);
    NiStreamLoadBinary(kStream,m_fInitialSize);

    NiStreamLoadBinary(kStream,m_fEmitStart);
    NiStreamLoadBinary(kStream,m_fEmitStop);
    NiBool bReset;
    NiStreamLoadBinary(kStream,bReset);
    m_bReset = (bReset != 0);

    NiStreamLoadBinary(kStream,m_fBirthRate);
    NiStreamLoadBinary(kStream,m_fLifeSpan);
    NiStreamLoadBinary(kStream,m_fLifeSpanVar);
    NiBool bUseBirthRate, bSpawnOnDeath;
    NiStreamLoadBinary(kStream,bUseBirthRate);
    NiStreamLoadBinary(kStream,bSpawnOnDeath);
    m_bUseBirthRate = (bUseBirthRate != 0);
    m_bSpawnOnDeath = (bSpawnOnDeath != 0);

    NiStreamLoadBinary(kStream,m_fEmitterWidth);
    NiStreamLoadBinary(kStream,m_fEmitterHeight);
    NiStreamLoadBinary(kStream,m_fEmitterDepth);

    kStream.ReadLinkID();   // m_pkEmitter

    NiStreamLoadBinary(kStream,m_usNumGenerations);
    NiStreamLoadBinary(kStream,m_fPercentageSpawned);
    NiStreamLoadBinary(kStream,m_usMultiplier);
    NiStreamLoadBinary(kStream,m_fSpeedChaos);
    NiStreamLoadBinary(kStream,m_fDirChaos);

    NiStreamLoadBinary(kStream,m_usNumParticles);
    NiStreamLoadBinary(kStream,m_usNumActiveParticles);
    m_pkParticles = new NiPerParticleData[m_usNumParticles];
    for (unsigned int i = 0; i < m_usNumParticles; i++)
    {
        m_pkParticles[i].m_kVelocity.LoadBinary(kStream);
        m_pkParticles[i].m_kRotationAxis.LoadBinary(kStream);

        NiStreamLoadBinary(kStream,m_pkParticles[i].m_fAge);
        NiStreamLoadBinary(kStream,m_pkParticles[i].m_fLifeSpan);

        NiStreamLoadBinary(kStream,m_pkParticles[i].m_fLastUpdate);

        NiStreamLoadBinary(kStream,m_pkParticles[i].m_usGeneration);
        NiStreamLoadBinary(kStream,m_pkParticles[i].m_usIndex);
    }

    kStream.ReadLinkID();   // m_spEmitterModifiers
    kStream.ReadLinkID();   // m_spParticleModifiers
    kStream.ReadLinkID();   // m_spParticleColliders

    if (kStream.GetFileVersion() >= NiStream::GetVersion(3, 3, 0, 15))
    {
        NiBool bStaticBound;
        NiStreamLoadBinary(kStream, bStaticBound);
        m_bStaticBound = (bStaticBound != 0);
    }
}
//---------------------------------------------------------------------------
void NiParticleSystemController::LinkObject(NiStream& kStream)
{
    // Before linking, check to make sure m_pkTarget points to an NiParticles?

    NiTimeController::LinkObject(kStream);

    assert(m_pTarget && NiIsKindOf(NiParticles, m_pTarget));
    NiParticles* pkTarget = (NiParticles*) m_pTarget;
    if (pkTarget->GetVertexCount() != m_usNumParticles)
    {
        // m_pkParticles array is invalid
        delete[] m_pkParticles;

        m_usNumParticles = pkTarget->GetVertexCount();

        // No need to initialize; data will be set before use        
        m_pkParticles = new NiPerParticleData[m_usNumParticles];

        m_usNumActiveParticles = 0;
    }
    pkTarget->SetActiveVertexCount(m_usNumActiveParticles);

    m_pkEmitter = (NiAVObject*) kStream.GetObjectFromLinkID();
    
    m_spEmitterModifiers = 
        (NiEmitterModifier*) kStream.GetObjectFromLinkID();
    
    m_spParticleModifiers =
        (NiParticleModifier*) kStream.GetObjectFromLinkID();

    m_spParticleColliders = 
        (NiParticleCollider*) kStream.GetObjectFromLinkID();
}
//---------------------------------------------------------------------------
void NiParticleSystemController::PostLinkObject(NiStream& kStream)
{
#define REMOVE_UNUSED_ROTATIONS
#ifdef REMOVE_UNUSED_ROTATIONS 
    // This code should remove any NiParticleRotation modifiers from 
    // non mesh targets.  Non-mesh particle rotation is not supported
    // by any renderer at this point (Ni4.0 final release, 4/30/2001, 
    // for billboard/point particles).  Should this change, 
    // undefine REMOVE_UNUSED_ROTATIONS to enable this code.
    if (!NiIsExactKindOf(NiParticleMeshes, m_pTarget))
    {
        NiParticleModifier* pkMod = (NiParticleModifier*)m_spParticleModifiers;
        while (pkMod)
        {
            if (NiIsKindOf(NiParticleRotation, pkMod))
            {
                pkMod->RemoveFromTarget(this);
            }

            pkMod = pkMod->GetNext();
        }
    }
#endif

    if (m_bStaticBound && m_pTarget && 
        (((NiParticles*)m_pTarget)->GetModelBound().GetRadius() == 0.0f))
    {
        ComputeStaticTargetBound();
    }
    else
    {
        m_kStaticModelBound = ((NiParticles*)m_pTarget)->GetModelBound();
    }
}
//---------------------------------------------------------------------------
bool NiParticleSystemController::RegisterStreamables(NiStream& kStream)
{
    if (!NiTimeController::RegisterStreamables(kStream))
        return false;

    if (m_spEmitterModifiers)
        m_spEmitterModifiers->RegisterStreamables(kStream);

    if (m_spParticleModifiers)
        m_spParticleModifiers->RegisterStreamables(kStream);

    if (m_spParticleColliders)
        m_spParticleColliders->RegisterStreamables(kStream);

    return true;
}
//---------------------------------------------------------------------------
void NiParticleSystemController::SaveBinary(NiStream& kStream)
{
    NiTimeController::SaveBinary(kStream);

    NiStreamSaveBinary(kStream,m_fSpeed);
    NiStreamSaveBinary(kStream,m_fSpeedVar);
    NiStreamSaveBinary(kStream,m_fDirDeclination);
    NiStreamSaveBinary(kStream,m_fDirDeclinationVar);
    NiStreamSaveBinary(kStream,m_fDirPlanarAngle);
    NiStreamSaveBinary(kStream,m_fDirPlanarAngleVar);

    m_kInitialNormal.SaveBinary(kStream);
    m_kInitialColor.SaveBinary(kStream);
    NiStreamSaveBinary(kStream,m_fInitialSize);

    NiStreamSaveBinary(kStream,m_fEmitStart);
    NiStreamSaveBinary(kStream,m_fEmitStop);
    NiBool bReset = m_bReset;
    NiStreamSaveBinary(kStream,bReset);

    NiStreamSaveBinary(kStream,m_fBirthRate);
    NiStreamSaveBinary(kStream,m_fLifeSpan);
    NiStreamSaveBinary(kStream,m_fLifeSpanVar);
    NiBool bUseBirthRate = m_bUseBirthRate;
    NiStreamSaveBinary(kStream,bUseBirthRate);
    NiBool bSpawnOnDeath = m_bSpawnOnDeath;
    NiStreamSaveBinary(kStream,bSpawnOnDeath);

    NiStreamSaveBinary(kStream,m_fEmitterWidth);
    NiStreamSaveBinary(kStream,m_fEmitterHeight);
    NiStreamSaveBinary(kStream,m_fEmitterDepth);

    kStream.SaveLinkID(m_pkEmitter);

    NiStreamSaveBinary(kStream,m_usNumGenerations);
    NiStreamSaveBinary(kStream,m_fPercentageSpawned);
    NiStreamSaveBinary(kStream,m_usMultiplier);
    NiStreamSaveBinary(kStream,m_fSpeedChaos);
    NiStreamSaveBinary(kStream,m_fDirChaos);

    NiStreamSaveBinary(kStream,m_usNumParticles);
    NiStreamSaveBinary(kStream,m_usNumActiveParticles);
    for (unsigned int i = 0; i < m_usNumParticles; i++)
    {
        m_pkParticles[i].m_kVelocity.SaveBinary(kStream);
        m_pkParticles[i].m_kRotationAxis.SaveBinary(kStream);

        NiStreamSaveBinary(kStream,m_pkParticles[i].m_fAge);
        NiStreamSaveBinary(kStream,m_pkParticles[i].m_fLifeSpan);

        NiStreamSaveBinary(kStream,m_pkParticles[i].m_fLastUpdate);

        NiStreamSaveBinary(kStream,m_pkParticles[i].m_usGeneration);
        NiStreamSaveBinary(kStream,m_pkParticles[i].m_usIndex);
    }

    kStream.SaveLinkID(m_spEmitterModifiers);
    kStream.SaveLinkID(m_spParticleModifiers);
    kStream.SaveLinkID(m_spParticleColliders);

    NiBool bStaticBound = m_bStaticBound;
    NiStreamSaveBinary(kStream, bStaticBound);
}
//---------------------------------------------------------------------------
bool NiParticleSystemController::IsEqual(NiObject* pkObject)
{
    if (!NiTimeController::IsEqual(pkObject))
        return false;

    NiParticleSystemController* pkPart = (NiParticleSystemController*)pkObject;

    if (m_fSpeed != pkPart->m_fSpeed ||
        m_fSpeedVar != pkPart->m_fSpeedVar ||
        m_fDirDeclination != pkPart->m_fDirDeclination ||
        m_fDirDeclinationVar != pkPart->m_fDirDeclinationVar ||
        m_fDirPlanarAngle != pkPart->m_fDirPlanarAngle ||
        m_fDirPlanarAngleVar != pkPart->m_fDirPlanarAngleVar ||
        m_kInitialNormal != pkPart->m_kInitialNormal ||
        m_kInitialColor != pkPart->m_kInitialColor ||
        m_fInitialSize != pkPart->m_fInitialSize ||
        m_fEmitStart != pkPart->m_fEmitStart ||
        m_fEmitStop != pkPart->m_fEmitStop ||
        m_bReset != pkPart->m_bReset ||
        m_fBirthRate != pkPart->m_fBirthRate ||
        m_fLifeSpan != pkPart->m_fLifeSpan ||
        m_fLifeSpanVar != pkPart->m_fLifeSpanVar ||
        m_bUseBirthRate != pkPart->m_bUseBirthRate ||
        m_bSpawnOnDeath != pkPart->m_bSpawnOnDeath ||
        m_fEmitterWidth != pkPart->m_fEmitterWidth ||
        m_fEmitterHeight != pkPart->m_fEmitterHeight ||
        m_fEmitterDepth != pkPart->m_fEmitterDepth ||
        m_usNumGenerations != pkPart->m_usNumGenerations ||
        m_fPercentageSpawned != pkPart->m_fPercentageSpawned ||
        m_usMultiplier != pkPart->m_usMultiplier ||
        m_fSpeedChaos != pkPart->m_fSpeedChaos ||
        m_fDirChaos != pkPart->m_fDirChaos ||
        m_usNumParticles != pkPart->m_usNumParticles ||
        m_usNumActiveParticles != pkPart->m_usNumActiveParticles ||
        m_bStaticBound != pkPart->m_bStaticBound)
    {
        return false;
    }

    for (unsigned int i = 0; i < m_usNumActiveParticles; i++)
    {
        if (m_pkParticles[i].m_kVelocity != 
                pkPart->m_pkParticles[i].m_kVelocity ||
            m_pkParticles[i].m_kRotationAxis != 
                pkPart->m_pkParticles[i].m_kRotationAxis ||
            m_pkParticles[i].m_fAge != pkPart->m_pkParticles[i].m_fAge ||
            m_pkParticles[i].m_fLifeSpan != 
                pkPart->m_pkParticles[i].m_fLifeSpan ||
            m_pkParticles[i].m_fLastUpdate != 
                pkPart->m_pkParticles[i].m_fLastUpdate ||
            m_pkParticles[i].m_usGeneration != 
                pkPart->m_pkParticles[i].m_usGeneration ||
            m_pkParticles[i].m_usIndex != pkPart->m_pkParticles[i].m_usIndex)
        {
            return false;
        }
    }

    // Do not test emitter - it exists elsewhere in the scene graph
    if (m_pkEmitter && !pkPart->m_pkEmitter ||
        !m_pkEmitter && pkPart->m_pkEmitter)
    {
        return false;
    }

    if (m_spEmitterModifiers && 
        !m_spEmitterModifiers->IsEqual(pkPart->m_spEmitterModifiers))
    {
        return false;
    }

    if (m_spParticleModifiers && 
        !m_spParticleModifiers->IsEqual(pkPart->m_spParticleModifiers))
    {
        return false;
    }

    if (m_spParticleColliders && 
        !m_spParticleColliders->IsEqual(pkPart->m_spParticleColliders))
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void NiParticleSystemController::GetViewerStrings (NiTArray<char*>* pkStrings)
{
    NiTimeController::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(
        NiParticleSystemController::m_RTTI.GetName()));
}
//---------------------------------------------------------------------------

