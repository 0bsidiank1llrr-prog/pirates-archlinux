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

#include "NiCamera.h"
#include "NiCloningProcess.h"
#include "NiGeometry.h"
#include "NiMatrix3.h"
#include "NiProcessor.h"
#ifdef WIN32
#include "NiShaderFactory.h"
#endif
#include <NiSystem.h>

NiImplementRTTI(NiGeometry, NiAVObject);

//---------------------------------------------------------------------------
NiGeometry::NiGeometry(NiGeometryData* pkModelData)
    : m_spModelData(pkModelData)
{
    m_uiActiveCullingPlaneFlags = NiCamera::ALL_PLANES_FLAG;
}
//---------------------------------------------------------------------------
NiGeometry::NiGeometry()
    : m_spModelData(0)
{
    /* */
}
//---------------------------------------------------------------------------
NiGeometry::~NiGeometry()
{
#if defined(WIN32) || defined(_XBOX)
    NiShaderFactory::DetachShader(this);
#endif  //#if defined(WIN32) || defined(_XBOX)

    m_spModelData = 0;
}
//---------------------------------------------------------------------------
void NiGeometry::Display (NiCamera* pkCamera)
{
    // get the renderer
    NiRenderer* pkRenderer = pkCamera->GetRenderer();
    assert( pkRenderer );

    m_uiActiveCullingPlaneFlags = pkCamera->GetActiveCullingPlaneFlags();

    // if there is a sorter and it was added to it, don't draw
    NiAccumulator* pkAccum = pkRenderer->GetSorter();

    if (pkAccum && pkAccum->RegisterObject(this))
        return; // don't draw now - object is deferred for sorting

    RenderImmediate(pkRenderer);
}
//---------------------------------------------------------------------------
void NiGeometry::RenderImmediate(NiRenderer* pkRenderer)
{
    assert(m_spPropertyState);
    pkRenderer->SetPropertyState(m_spPropertyState);
    pkRenderer->SetEffectState(m_spEffectState);

    NiTimeController::OnPreDisplayIterate(GetControllers());

    // set up clip planes for renderer
    pkRenderer->UseClipPlanes(m_uiActiveCullingPlaneFlags);
}
//---------------------------------------------------------------------------
void NiGeometry::SetModelData(NiGeometryData* pkModelData)
{
    assert(pkModelData);
    if (!pkModelData)
        return;

    if (m_spCollisionObject)
    {
        m_spCollisionObject->RecreateWorldData();
        m_spCollisionObject->UpdateWorldData();
    }

    m_spModelData = pkModelData;
}
//---------------------------------------------------------------------------
void NiGeometry::CalculateNormals()
{
    m_spModelData->CalculateNormals();
}
//---------------------------------------------------------------------------
void NiGeometry::UpdateWorldBound()
{
    NiBound& kBound = m_spModelData->GetBound();

    if (m_spSkinInstance != NULL)
    {
        m_spSkinInstance->UpdateModelBound(kBound);
    }

    m_kWorldBound.Update(kBound, m_kWorld);
}
//---------------------------------------------------------------------------
void NiGeometry::UpdatePropertiesDownward(NiPropertyState* pkParentState)
{
    m_spPropertyState = PushLocalProperties(pkParentState, true);
}
//---------------------------------------------------------------------------
void NiGeometry::UpdateEffectsDownward(NiDynamicEffectState* pkParentState)
{
    if(pkParentState)
    {
        m_spEffectState = pkParentState;
    }
    else
    {
        // DO NOT change the cached effect state - there is no point in
        // ever having this be NULL - all NULL's are the same as-is
        m_spEffectState = NULL;   
    }
}
//---------------------------------------------------------------------------
void NiGeometry::ApplyTransform(const NiMatrix3& kMat, const NiPoint3& kTrn, 
    bool bOnLeft)
{
    // The model data is transformed on the spot rather than hanging onto
    // kMat and kTrn and using them in the UpdateWorldData each click.

    unsigned short usVertices = m_spModelData->GetActiveVertexCount();
    NiPoint3* pkVertex = m_spModelData->GetVertices();
    NiPoint3* pkNormal = m_spModelData->GetNormals();
    unsigned short i;

    if (bOnLeft)
    {
        // We need to commute the matrices again as described in the NiNode
        // version of ApplyTransform.
        NiMatrix3 kM1 = m_kLocal.m_Rotate.TransposeTimes(kMat 
            * m_kLocal.m_Rotate);
        NiPoint3 kT1 = ((kMat * m_kLocal.m_Translate + kTrn 
            - m_kLocal.m_Translate) * m_kLocal.m_Rotate) / m_kLocal.m_fScale;

        if (pkVertex)
        {
            for (i = 0; i < usVertices; i++)
                pkVertex[i] = kT1 + kM1 * pkVertex[i];
        }
        if (pkNormal)
        {
            NiMatrix3 kInvM1;
            kM1.Inverse(kInvM1);
            for (i = 0; i < usVertices; i++)
                pkNormal[i] = pkNormal[i]*kInvM1;
        }
    }
    else
    {
        if (pkVertex)
        {
            for (i = 0; i < usVertices; i++)
                pkVertex[i] = kTrn + kMat * pkVertex[i];
        }
        if (pkNormal)
        {
            NiMatrix3 kInvMat;
            kMat.Inverse(kInvMat);
            for (i = 0; i < usVertices; i++)
                pkNormal[i] = pkNormal[i] * kInvMat;
        }
    }

    m_spModelData->GetBound().ComputeFromData(usVertices, pkVertex);
}
//---------------------------------------------------------------------------
void NiGeometry::SetSelectiveUpdateFlags(bool& bSelectiveUpdate, 
    bool bSelectiveUpdateTransforms, bool& bRigid)
{
    // Sets the selective update flags the same as NiAVObject does,
    // except checks to see if geometry is skinned.  If it is, then
    // bSelectiveUpdateTransforms and bSelectiveUpdate are set to true,
    // and bRigid is returned as false.

    NiAVObject::SetSelectiveUpdateFlags(bSelectiveUpdate, 
        bSelectiveUpdateTransforms, bRigid);

    if (GetSkinInstance() != NULL)
    {
        SetSelectiveUpdateTransforms(true);
        bSelectiveUpdate = true;
        SetSelectiveUpdate(bSelectiveUpdate);
        bRigid = false;
    }
}
//---------------------------------------------------------------------------
void NiGeometry::CalculateConsistency(bool bTool)
{
    NiGeometryData::Consistency eConsistency = NiGeometryData::STATIC;

    // Check for controllers that change vertex data
    NiTimeController* pkController = GetControllers();
    while (pkController)
    {
        if (pkController->IsVertexController())
        {
            eConsistency = NiGeometryData::VOLATILE;
            break;
        }

        pkController = pkController->GetNext();
    }

    // Check for software skinning
    NiSkinInstance* pkSkin = GetSkinInstance();
    if (pkSkin)
    {
        if (bTool)
        {
            // If called from a tool, we only have whether or not the object
            // contains partitions to determine whether or not the object
            // will be skinned in hardware.
            if (!pkSkin->GetSkinPartition())
            {
                eConsistency = NiGeometryData::VOLATILE;
            }
        }
        else
        {
            // If called from the game itself, the hardware can also be 
            // queried to determine whether the object will be skinned
            // in hardware.
            if (pkSkin->GetSkinPartition())
            {
                NiRenderer* pkRenderer = NiRenderer::GetRenderer();
                if ((pkRenderer->GetFlags() & 
                    NiRenderer::CAPS_HARDWARESKINNING) == 0)
                {
                    eConsistency = NiGeometryData::VOLATILE;
                }
            }
            else
            {
                eConsistency = NiGeometryData::VOLATILE;
            }
        }
    }

    m_spModelData->SetConsistency(eConsistency);
}
//---------------------------------------------------------------------------
void NiGeometry::PurgeRendererData(NiRenderer* pkRenderer)
{
    NiAVObject::PurgeRendererData(pkRenderer);

    pkRenderer->PurgeGeometryData(m_spModelData);

    if (m_spSkinInstance)
    {
        pkRenderer->PurgeSkinInstance(m_spSkinInstance);
        pkRenderer->PurgeSkinPartitionRendererData(m_spSkinInstance->GetSkinPartition());
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
void NiGeometry::CopyMembers(NiGeometry* pkDest,
    NiCloningProcess& kCloning)
{
    pkDest->SetModelData(m_spModelData);
    NiAVObject::CopyMembers(pkDest, kCloning);
}
//---------------------------------------------------------------------------
void NiGeometry::ProcessClone(
    NiCloningProcess& kCloning)
{
    NiAVObject::ProcessClone(kCloning);

    NiObject* pkClone;
    bool bCloned = kCloning.m_pkCloneMap->GetAt(this, pkClone);
    assert(bCloned && GetRTTI() == pkClone->GetRTTI());
    NiGeometry* pkGeom = (NiGeometry*) pkClone;

    if (m_spSkinInstance != NULL)
    {
        bCloned = kCloning.m_pkCloneMap->GetAt(m_spSkinInstance, pkClone);
        if (bCloned)
        {
            pkGeom->m_spSkinInstance = (NiSkinInstance*) pkClone;
        }
        else
        {
            pkGeom->m_spSkinInstance = (NiSkinInstance*)
                m_spSkinInstance->CreateClone(kCloning);
            m_spSkinInstance->ProcessClone(kCloning);
        }
    }
#if defined(WIN32) || defined(_XBOX)
    if (m_spShader)
    {
        if (NiIsExactKindOf(NiShader, m_spShader))
        {
            NiShader* pkShader = new NiShader;
            pkShader->SetName(m_spShader->GetName());
            pkShader->SetImplementation(m_spShader->GetImplementation());
            pkGeom->m_spShader = pkShader;
        }
        else
        {
            NiShaderFactory::AttachShader(pkGeom, m_spShader->GetName(),
                m_spShader->GetImplementation());
        }
        
    }
#endif // #if defined(WIN32) || defined(_XBOX)
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
void NiGeometry::PostLinkObject(NiStream& kStream)
{
    NiAVObject::PostLinkObject(kStream);

#if defined(WIN32) || defined(_XBOX)
    if (m_spShader)
    {
        NiShaderPtr spTempShader = m_spShader;
        // We don't want to load the shader in the middle of loading a
        // nif file, as this will potentially blow the file cache.
        if (!NiShaderFactory::AttachShader(this, spTempShader->GetName(),
            spTempShader->GetImplementation()))
        {
            // This is a problem... Report it?
        }

        // spTempShader will be destroyed on exit of this function
    }
#endif //#if defined(WIN32) || defined(_XBOX)
}
//---------------------------------------------------------------------------
void NiGeometry::LoadBinary(NiStream& kStream)
{
    NiAVObject::LoadBinary(kStream);

    kStream.ReadLinkID();   // m_spModelData
    kStream.ReadLinkID();   // m_spSkinInstance

    // NiShader support - version 5.0.0.20
    if (kStream.GetFileVersion() >= NiStream::GetVersion(5, 0, 0, 21))
    {
        NiBool bShader = false;

        NiStreamLoadBinary(kStream, bShader);
#if defined(WIN32) || defined(_XBOX)
        if (bShader)
        {
            // Just load the name and implementation here.
            // We will resolve it in the post-link to avoid
            // potential issues with file-caching.
            m_spShader = new NiShader();
            assert(m_spShader);

            m_spShader->LoadBinary(kStream);
        }
#else
		if (bShader)
		{
			kStream.LoadShaderToGarbageBin();
		}
#endif  //#if defined(WIN32) || defined(_XBOX)
    }
}
//---------------------------------------------------------------------------
void NiGeometry::LinkObject(NiStream& kStream)
{
    NiAVObject::LinkObject(kStream);

    // link the shared data
    m_spModelData = (NiGeometryData*) kStream.GetObjectFromLinkID();

    m_spSkinInstance = (NiSkinInstance*) 
        kStream.GetObjectFromLinkID();
}
//---------------------------------------------------------------------------
bool NiGeometry::RegisterStreamables(NiStream& kStream)
{
    if (!NiAVObject::RegisterStreamables(kStream))
        return false;

    m_spModelData->RegisterStreamables(kStream);

    if (m_spSkinInstance != NULL)
    {
        m_spSkinInstance->RegisterStreamables(kStream);
    }

    return true;
}
//---------------------------------------------------------------------------
void NiGeometry::SaveBinary(NiStream& kStream)
{
    NiAVObject::SaveBinary(kStream);

    kStream.SaveLinkID(m_spModelData);
    kStream.SaveLinkID(m_spSkinInstance);

    // NiShader support - version 5.0.0.21
    NiBool bShader = false;
#ifdef WIN32
    if (m_spShader && m_spShader->GetName())
        bShader = true;
#endif

    NiStreamSaveBinary(kStream, bShader);
#ifdef WIN32
    if (bShader)
        m_spShader->SaveBinary(kStream);
#endif
}
//---------------------------------------------------------------------------
bool NiGeometry::IsEqual(NiObject* pkObject)
{
    if (!NiAVObject::IsEqual(pkObject))
        return false;

    NiGeometry* pGeom = (NiGeometry*) pkObject;

    if ((m_spSkinInstance == NULL) != (pGeom->m_spSkinInstance == NULL))
        return false;

    if (m_spSkinInstance != NULL && 
        !m_spSkinInstance->IsEqual(pGeom->m_spSkinInstance))
    {
        return false;
    }
    
    return m_spModelData->IsEqual(pGeom->m_spModelData);
}
//---------------------------------------------------------------------------
void NiGeometry::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiAVObject::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiGeometry::m_RTTI.GetName()));
}
//---------------------------------------------------------------------------
