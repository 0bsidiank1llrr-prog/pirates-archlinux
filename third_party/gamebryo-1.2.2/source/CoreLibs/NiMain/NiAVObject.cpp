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

#include "NiAVObject.h"
#include "NiBool.h"
#include "NiCamera.h"
#include "NiCloningProcess.h"
#include "NiDynamicEffectState.h"
#include "NiNode.h"
#include "NiProfile.h"
#include "NiRenderer.h"
#include "NiTimeController.h"
#include "NiGeometry.h"
#include "NiCollisionObject.h" 

NiImplementRTTI(NiAVObject, NiObjectNET);

//---------------------------------------------------------------------------
// Construction and Destruction
//---------------------------------------------------------------------------
NiAVObject::NiAVObject()
{
    m_uFlags = 0;
    m_pkParent = 0;
    SetAppCulled(false);
    m_kLocal.MakeIdentity();
    m_kWorld.MakeIdentity();
    m_kWorldBound.SetCenterAndRadius(NiPoint3::ZERO, 0.0f);

    SetSelectiveUpdate(false);
    SetSelectiveUpdateTransforms(false);
    SetSelectiveUpdatePropertyControllers(false);
    SetSelectiveUpdateRigid(true);
    m_spCollisionObject = 0;

    NIPROFILE_EVAL(m_uiUpdateDownCalls = 0);
    NIPROFILE_EVAL(m_uiUpdateUpCalls = 0);
    NIPROFILE_EVAL(m_uiFramesCameraCulled = 0);
    NIPROFILE_EVAL(m_uiFramesRendered = 0);
}
//---------------------------------------------------------------------------
NiAVObject::~NiAVObject()
{
    DetachAllProperties();

    m_spCollisionObject = 0;
}
//---------------------------------------------------------------------------
void NiAVObject::AttachParent(NiNode* pkParent)
{
    NiNode* pkOldParent = GetParent();
    if (pkOldParent) // node currently has a parent, detach from it
        pkOldParent->DetachChild(this);

    m_pkParent = pkParent;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// properties
//---------------------------------------------------------------------------
NiProperty* NiAVObject::GetProperty(int iType) const
{
    assert(iType >= 0 && iType < NiProperty::MAX_TYPES);

    NiTListIterator kPos = m_kPropertyList.GetHeadPos();
    while (kPos)
    {
        NiProperty* pkProperty = m_kPropertyList.GetNext(kPos);
        if (pkProperty && pkProperty->Type() == iType)
            return pkProperty;
    }

    return 0;
}
//---------------------------------------------------------------------------
NiPropertyPtr NiAVObject::RemoveProperty(int iType)
{
    assert(iType >= 0 && iType < NiProperty::MAX_TYPES);

    NiTListIterator kPos = m_kPropertyList.GetHeadPos();
    while (kPos)
    {
        NiPropertyPtr spProperty = m_kPropertyList.GetNext(kPos);
        if (spProperty && spProperty->Type() == iType)
        {
            m_kPropertyList.Remove(spProperty);
            return spProperty;
        }
    }

    return 0;
}
//---------------------------------------------------------------------------
// Scene Graph Updating
//---------------------------------------------------------------------------
void NiAVObject::Update(float fTime, bool bUpdateControllers)
{
    UpdateDownwardPass(fTime, bUpdateControllers);

    if (m_pkParent)
        m_pkParent->UpdateUpwardPass();
}
//---------------------------------------------------------------------------
void NiAVObject::UpdateDownwardPass(float fTime, bool bUpdateControllers)
{
    // NOTE: When changing UpdateDownwardPass, UpdateSelectedDownwardPass,
    // or UpdateRigidDownwardPass, remember to make equivalent changes
    // the all of these functions.

    NIPROFILE_EVAL(m_kUpdateDownTime.Start());
    NIPROFILE_EVAL(m_kUpdateDownTimeNoChildren.Start());
    NIPROFILE_EVAL(m_uiUpdateDownCalls++);

    if (bUpdateControllers)
        UpdateObjectControllers(fTime);

    UpdateWorldData();
    UpdateWorldBound();

    NIPROFILE_EVAL(m_kUpdateDownTime.Stop());
    NIPROFILE_EVAL(m_kUpdateDownTimeNoChildren.Stop());
}
//---------------------------------------------------------------------------
void NiAVObject::UpdateSelected(float fTime)
{
    UpdateSelectedDownwardPass(fTime);

    if (m_pkParent)
        m_pkParent->UpdateUpwardPass();
}
//---------------------------------------------------------------------------
void NiAVObject::UpdateSelectedDownwardPass(float fTime)
{
    // NOTE: When changing UpdateDownwardPass, UpdateSelectedDownwardPass,
    // or UpdateRigidDownwardPass, remember to make equivalent changes
    // the all of these functions.

    NIPROFILE_EVAL(m_kUpdateDownTime.Start());
    NIPROFILE_EVAL(m_kUpdateDownTimeNoChildren.Start());
    NIPROFILE_EVAL(m_uiUpdateDownCalls++);

    UpdateObjectControllers(fTime, GetSelectiveUpdatePropertyControllers());

    if (GetSelectiveUpdateTransforms())
    {
        UpdateWorldData();
        UpdateWorldBound();
    }

    NIPROFILE_EVAL(m_kUpdateDownTime.Stop());
    NIPROFILE_EVAL(m_kUpdateDownTimeNoChildren.Stop());
}
//---------------------------------------------------------------------------
void NiAVObject::UpdateRigidDownwardPass(float fTime)
{
    // NOTE: When changing UpdateDownwardPass, UpdateSelectedDownwardPass,
    // or UpdateRigidDownwardPass, remember to make equivalent changes
    // the all of these functions.

    NIPROFILE_EVAL(m_kUpdateDownTime.Start());
    NIPROFILE_EVAL(m_kUpdateDownTimeNoChildren.Start());
    NIPROFILE_EVAL(m_uiUpdateDownCalls++);

    UpdateObjectControllers(fTime, GetSelectiveUpdatePropertyControllers());

    if (GetSelectiveUpdateTransforms())
    {
        UpdateWorldData();
        UpdateWorldBound();
    }

    NIPROFILE_EVAL(m_kUpdateDownTime.Stop());
    NIPROFILE_EVAL(m_kUpdateDownTimeNoChildren.Stop());
}
//---------------------------------------------------------------------------
void NiAVObject::UpdateNodeBound()
{
    // default does nothing. overridden by NiNode.
}
//---------------------------------------------------------------------------
void NiAVObject::UpdateControllers(float fTime)
{
    UpdateObjectControllers(fTime);
}
//---------------------------------------------------------------------------
void NiAVObject::UpdateProperties()
{
    // get the property state incident upon the object's parent, or the empty 
    // state if the object is a root
    NiPropertyStatePtr spParentState;
    
    // Avoid use of ?: operator here to avoid ee-gcc compile error.
    if (m_pkParent)
        spParentState = m_pkParent->UpdatePropertiesUpward();
    else
        spParentState = new NiPropertyState;

    // Compute the local state and pass it down the subtree
    UpdatePropertiesDownward(spParentState);
}
//---------------------------------------------------------------------------
void NiAVObject::SetSelectiveUpdateFlags(bool& bSelectiveUpdate, 
    bool bSelectiveUpdateTransforms, bool& bRigid)
{
    // Sets the SelectiveUpdate flag by checking to see if the 
    // object is animated.

    // Sets the SelectiveUpdateTransforms flag if the object has any
    // ancestors with animated transforms.

    // Sets the SelectiveUpdatePropertyControllers flag if the object has
    // any animated property controllers.

    // Sets the SelectiveUpdateRigid flag to true, but returns bRigid 
    // as false if the object has animated transforms.

    bRigid = !HasTransformController();

    if (!bSelectiveUpdateTransforms)
    {
        // set SelectiveUpdateTransforms flag
        // if there are any transform controllers.
        bSelectiveUpdateTransforms = !bRigid;
    }

    // check for any controllers on the properties
    bool bSelectiveUpdatePropertyControllers = HasPropertyController();
    
    if (bSelectiveUpdatePropertyControllers || bSelectiveUpdateTransforms ||
        GetControllers() != NULL)
        bSelectiveUpdate = true;
    else
        bSelectiveUpdate = false;

    SetSelectiveUpdate(bSelectiveUpdate);
    SetSelectiveUpdateTransforms(bSelectiveUpdateTransforms);
    SetSelectiveUpdatePropertyControllers(
        bSelectiveUpdatePropertyControllers);
    SetSelectiveUpdateRigid(true);
}
//---------------------------------------------------------------------------
bool NiAVObject::HasTransformController() const
{
    NiTimeController* pkCtrl;
    for (pkCtrl = GetControllers(); pkCtrl != NULL;
         pkCtrl = pkCtrl->GetNext())
    {
        if (pkCtrl->IsTransformController())
            return true;
    }

    return false;
}
//---------------------------------------------------------------------------
bool NiAVObject::HasPropertyController() const
{
    NiTListIterator kPos = m_kPropertyList.GetHeadPos();
    while (kPos)
    {
        NiProperty* pkProperty = m_kPropertyList.GetNext(kPos);
        if (pkProperty && pkProperty->GetControllers())
        {
            return true;
        }        
    }
    return false;
}
//--------------------------------------------------------------------------- 
void NiAVObject::UpdatePropertiesDownward(NiPropertyState* pkParentState)
{
    /* */
}
//---------------------------------------------------------------------------
NiPropertyStatePtr NiAVObject::PushLocalProperties(
    NiPropertyState* pkParentState, bool bCopyOnChange)
{
    if(GetPropertyList().IsEmpty())
    {
        return pkParentState;
    }
    else
    {
        NiPropertyStatePtr spState;

        // because there are local properties, we must copy the state before
        // pushing the new properties if the "copy on change" flag is set.
        // otherwise, we are free to change the input state
        if(bCopyOnChange)
            spState = new NiPropertyState(*pkParentState);
        else
            spState = pkParentState;

        NiTListIterator kPos = m_kPropertyList.GetHeadPos();
        while (kPos)
        {
            spState->SetProperty(m_kPropertyList.GetNext(kPos));
        }

        return spState;
    }   
}
//---------------------------------------------------------------------------
void NiAVObject::UpdateEffects()
{
    // get the effect state incident upon the object's parent, or NULL (the
    // empty state) if the object is a root
    NiDynamicEffectStatePtr spParentState = NULL;
    if (m_pkParent)
        spParentState = m_pkParent->UpdateEffectsUpward();

    // Compute the local state and pass it down the subtree
    UpdateEffectsDownward(spParentState);
}
//---------------------------------------------------------------------------
void NiAVObject::UpdateEffectsDownward(NiDynamicEffectState* pkParentState)
{
    /* */
}
//---------------------------------------------------------------------------
void NiAVObject::ApplyTransform(const NiMatrix3& /*kMat*/,
    const NiPoint3& /*kTrn*/, bool /*bOnLeft*/)
{
    // Derived class must decide what to do about a general transform of
    // its data.
}
//---------------------------------------------------------------------------
// Culling and Display
//---------------------------------------------------------------------------
void NiAVObject::Display(NiCamera* /*pkCamera*/)
{
    // stub for derived classes
}
//---------------------------------------------------------------------------
bool NiAVObject::CullAgainstPlanes(NiCamera* pkCamera)
{
    NiPlane* pkPlanes = pkCamera->GetCullingPlanes();


    // This array now holds frustum planes only, so there is no need to
    // iterate over it from end to start, as we used to
    for (unsigned int i = 0; i < NiCamera::MAX_PLANES; i++)
    {
        if (pkCamera->PlaneIsActive(i))
        {
            int iSide = m_kWorldBound.WhichSide(pkPlanes[i]);
            if (iSide == NiPlane::NEGATIVE_SIDE) // cull it
                return true;
            if (iSide == NiPlane::POSITIVE_SIDE)
            {
                // No need to process this plane for subobjects.
                pkCamera->DeactivatePlane(i);
            }
        }
    }

    return false;
}
//---------------------------------------------------------------------------
void NiAVObject::CullShow(NiCamera* pkCamera)
{
    if (GetAppCulled())
        return;

    unsigned int uiActive = pkCamera->GetActiveCullingPlaneFlags();

    if (uiActive == 0)
    {
        NIPROFILE_EVAL(m_kRenderTime.Start());
        NIPROFILE_EVAL(m_kRenderTimeNoChildren.Start());
        
        Display(pkCamera);
        NIPROFILE_EVAL(m_kRenderTime.Stop());
        NIPROFILE_EVAL(m_kRenderTimeNoChildren.Stop());
        NIPROFILE_EVAL(m_uiFramesRendered++);
    }
    else
    {
        unsigned int uiInactive = pkCamera->GetActiveCullingPlaneFlags();
        bool bCulled = CullAgainstPlanes(pkCamera);
        
        if (!bCulled)
        {
            NIPROFILE_EVAL(m_kRenderTime.Start());
            NIPROFILE_EVAL(m_kRenderTimeNoChildren.Start());
            
            Display(pkCamera);
            NIPROFILE_EVAL(m_kRenderTime.Stop());
            NIPROFILE_EVAL(m_kRenderTimeNoChildren.Stop());
            NIPROFILE_EVAL(m_uiFramesRendered++);
        }
        else
        {
            // call m_kRenderTime.Reset() if you want the display 
            // counter reset when an object is camera culled
            // m_kRenderTime.Reset();
            
            NIPROFILE_EVAL(m_uiFramesCameraCulled++);
        }
        
        // Reset planes
        pkCamera->SetActiveCullingPlaneFlags(uiInactive);
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// name search
//---------------------------------------------------------------------------
NiAVObject* NiAVObject::GetObjectByName(const char* pcName)
{
    if (pcName == 0 || GetName() == 0)
        return 0;

    if (strcmp(pcName, GetName()) == 0)
        return this;

    return 0;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// transforms
//---------------------------------------------------------------------------
void NiAVObject::CopyTransforms(const NiAVObject* pkSrc)
{
    m_kLocal = pkSrc->m_kLocal;
    m_kWorld = pkSrc->m_kWorld;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// renderer data
//---------------------------------------------------------------------------
void NiAVObject::PurgeRendererData(NiRenderer* pkRenderer)
{
    NiProperty* pkProperty = GetProperty(NiProperty::MATERIAL);

    if (pkProperty != NULL)
        pkRenderer->PurgeMaterial((NiMaterialProperty*) pkProperty);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
void NiAVObject::CloneProperties(NiAVObject* pkDest, NiPropertyList* pkList,
    NiCloningProcess& kCloning)
{
    // iterate in reverse order so that new list 
    // will come out in the correct order
    NiTListIterator kPos = pkList->GetTailPos();
    while (kPos)
    {
        NiProperty* pkProperty = pkList->GetPrev(kPos);
        NiObject* pkClone;

        // See if the property has already been cloned.
        bool bCloned = kCloning.m_pkCloneMap->GetAt(pkProperty, pkClone);
        if (!bCloned)
        {
            pkClone = pkProperty->CreateClone(kCloning);
        }

        pkDest->AttachProperty((NiProperty*)pkClone);
    }
}
//---------------------------------------------------------------------------
void NiAVObject::ProcessPropertyClones(NiPropertyList* pkList,
    NiCloningProcess& kCloning)
{
    NiTListIterator kPos = pkList->GetTailPos();
    while (kPos)
    {
        NiProperty* pkProperty = pkList->GetPrev(kPos);
        bool bTemp;
        bool bProcessed = kCloning.m_pkProcessMap->GetAt(pkProperty, bTemp);
        if (!bProcessed)
        {
            pkProperty->ProcessClone(kCloning);
        }
    }
}
//---------------------------------------------------------------------------
void NiAVObject::CopyMembers(NiAVObject* pkDest,
    NiCloningProcess& kCloning)
{
    NiObjectNET::CopyMembers(pkDest, kCloning);

    // copy flags and model data
    pkDest->m_uFlags = m_uFlags;
    pkDest->m_kLocal = m_kLocal;

    // clone properties
    if (!m_kPropertyList.IsEmpty())
    {
        CloneProperties(pkDest, &m_kPropertyList, kCloning);
    }

    // clone Collision object.
    if (m_spCollisionObject)
    {
        NiCollisionObject* pColObj =
            NiSmartPointerCast(NiCollisionObject,m_spCollisionObject);

        pkDest->SetCollisionObject(
            (NiCollisionObject*)pColObj->CreateClone(kCloning));
    }

    // note: world data is not copied.  Clone must be added to scene graph 
    // and Updated to generate this data
}
//---------------------------------------------------------------------------
void NiAVObject::ProcessClone(NiCloningProcess& kCloning)
{
    NiObjectNET::ProcessClone(kCloning);

    if (!m_kPropertyList.IsEmpty())
    {
        ProcessPropertyClones(&m_kPropertyList, kCloning);
    }

    if (m_spCollisionObject)
    {
        m_spCollisionObject->ProcessClone(kCloning);
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
void NiAVObject::LoadBinary(NiStream& kStream)
{
    NiObjectNET::LoadBinary(kStream);

    // read native type members
    NiStreamLoadBinary(kStream, m_uFlags);

// --- Begin NIF conversion code
    if (kStream.GetFileVersion() < NiStream::GetVersion(4, 1, 0, 11))
    {
        // Added new bit to propagation mode in NiAVObject
        // so must shift everything around it to
        // accomodate.
        unsigned short usFlags = m_uFlags;
        
        // Shift everything by one
        m_uFlags <<= 1;         // shift flags down 1
        m_uFlags &= ~0x000f;    // clear first 4 bits of new
        usFlags &= 0x0007;      // save first 3 bits of orig.
        m_uFlags |= usFlags;    // OR orig with new
    }

    if (kStream.GetFileVersion() < NiStream::GetVersion(4, 1, 0, 12))
    {
        // Added 4 new selective update bits in NiAVObject
        // so must shift everything around it to
        // accomodate.
        unsigned short usFlags = m_uFlags;
        
        // Shift everything by four
        m_uFlags <<= 4;         // shift flags down 4
        m_uFlags &= ~0x00ff;    // clear first 8 bits of new
        usFlags &= 0x000f;      // save first 4 bits of orig.
        m_uFlags |= usFlags;    // OR orig with new

        m_uFlags |= 0x0010;
        m_uFlags |= 0x0020;
        m_uFlags |= 0x0040;
        m_uFlags &= ~0x0080;
    }

    if (kStream.GetFileVersion() < NiStream::GetVersion(5, 0, 0, 1))
    {
        // Added new 1-bit display flag in NiAVObject 
        // so must shift everything around it to
        // accomodate.
        unsigned short usFlags = m_uFlags;
        
        // Shift everything by one
        m_uFlags <<= 1;         // shift flags down 1
        m_uFlags &= ~0x01ff;    // clear first 9 bits of new
        usFlags &= 0x00ff;      // save first 8 bits of orig.
        m_uFlags |= usFlags;    // OR orig with new
    }
// --- End NIF conversion code

    m_kLocal.m_Translate.LoadBinary(kStream);
    m_kLocal.m_Rotate.LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_kLocal.m_fScale);

    if (kStream.GetFileVersion() < NiStream::GetVersion(5, 0, 0, 19))
    {
        // Pre 5.0.0.19 info
        enum { USE_OBBS = 2, NO_TEST = 4, PROPAGATE_POS = 8 };
        
        // Removed 3 bits for Propagation so must rearrange
        unsigned short usPropagationBits = (m_uFlags >> 1) & 0x7;  
        unsigned short usFlags = m_uFlags;
        m_uFlags >>= 3;         // shift flags to the right 3 of new
        m_uFlags &= 0xFFFE;     // clear first bit
        usFlags &= 0x0001;      // clear all but first bit of original.
        m_uFlags |= usFlags;    // OR orig and new

        NiPoint3 kVel(0.0f,0.0f,0.0f);
        kVel.LoadBinary(kStream);

        // read property pointers
        kStream.ReadMultipleLinkIDs();  // m_kPropertyList

        // NiBoundingVolume has been moved from the NiMain library.
        void* pkBV;
        NiBool bABV;
        if (kStream.GetFileVersion() < NiStream::GetVersion(4, 1, 0, 0))
        {
            NiStreamLoadBinary(kStream, pkBV);
            bABV = (pkBV != NULL);
        }
        else
        {
            NiStreamLoadBinary(kStream, bABV);
        }

        if (strcmp(kStream.GetLastLoadedRTTI(),"NiCollisionSwitch")==0)
        {
            // An old NiCollisionSwitch node is interpreted as a
            // regular NiNode with a propagation flag NO_TEST.
            assert(bABV == false);
            assert(usPropagationBits == USE_OBBS);         

            if (GetBit(PROPAGATE_POS) == 0)
                usPropagationBits = NO_TEST;
        } 
        
        if (bABV || kVel != NiPoint3::ZERO || usPropagationBits != USE_OBBS) 
        {
            // To get here, must have ABV, a velocity other than zero,
            // or a propagation type that is not USE_OBBS

            // Create NiCollisionData by default for older nifs
            NiObject* pkObj = 
                (NiStream::CreateObjectByRTTI("NiCollisionData"));

            if (pkObj)
            {
                m_spCollisionObject = (NiCollisionObject*)pkObj;

                unsigned int kArray[4];
                kArray[0] = (unsigned int)this;
                kArray[1] = usPropagationBits;
                kArray[2] = bABV;
                kArray[3] = (unsigned int)&kStream;           
                m_spCollisionObject->Initialize((void*)kArray);               
            }
        }
    }
    else
    {
        // read property pointers
        kStream.ReadMultipleLinkIDs();  // m_kPropertyList
        kStream.ReadLinkID(); // m_pkCollisionObject
    }

// --- Begin NIF conversion code
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 0, 1, 2))
    {
        // Save flag array for derived classes to use
        kStream.SetLastNiAVObjectFlags(m_uFlags);

        // Zero out bits unused by NiAVObject
        m_uFlags &= ((1 << MAX_POS) - 1);
    }
// --- End NIF conversion code

// --- Begin NIF conversion code
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 0, 1, 6))
    {
        if (m_spCollisionObject)
        {
            // Collision data -> convert to new system of enumerations.
            m_spCollisionObject->Convert(kStream.GetFileVersion());
        }
    }
// --- End NIF conversion code
}
//---------------------------------------------------------------------------
void NiAVObject::LinkObject(NiStream& kStream)
{
    NiObjectNET::LinkObject(kStream);

    // link the properties
    int uiListSize = kStream.GetNumberOfLinkIDs();

    if (kStream.GetFileVersion() < NiStream::GetVersion(4, 1, 0, 8))
    {
        while (uiListSize--)
            m_kPropertyList.AddTail(
                (NiProperty*) kStream.GetObjectFromLinkID());
    }
    else
    {
        while (uiListSize--)
            m_kPropertyList.AddHead(
                (NiProperty*) kStream.GetObjectFromLinkID());

        
        if (kStream.GetFileVersion() >= NiStream::GetVersion(5, 0, 0, 19))
        {
            // Must be greater than/equal to version 5.0.0.19
            m_spCollisionObject = 
                (NiCollisionObject*) kStream.GetObjectFromLinkID();

            if (m_spCollisionObject)
                m_spCollisionObject->Convert(kStream.GetFileVersion());
        }
    }
}
//---------------------------------------------------------------------------
bool NiAVObject::RegisterStreamables(NiStream& kStream)
{
    if (!NiObjectNET::RegisterStreamables(kStream))
        return false;

    // register properties
    NiTListIterator kPos = m_kPropertyList.GetHeadPos();
    while (kPos)
    {
        NiProperty* pkProperty = m_kPropertyList.GetNext(kPos);
        if (pkProperty)
            pkProperty->RegisterStreamables(kStream);
    }
    if (m_spCollisionObject)
        m_spCollisionObject->RegisterStreamables(kStream);

    return true;
}
//---------------------------------------------------------------------------
void NiAVObject::SaveBinary(NiStream& kStream)
{
    NiObjectNET::SaveBinary(kStream);

    // save native type members
    NiStreamSaveBinary(kStream, m_uFlags);
    m_kLocal.m_Translate.SaveBinary(kStream);
    m_kLocal.m_Rotate.SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_kLocal.m_fScale);

    // save property pointers
    int iListSize = m_kPropertyList.GetSize();
    NiStreamSaveBinary(kStream, iListSize);
    if (iListSize > 0)
    {
        // save in reverse order because properties will link faster that way

        NiProperty** ppkProperty = new NiProperty*[iListSize];
        int i = 0;
        NiTListIterator kPos = m_kPropertyList.GetHeadPos();
        while (kPos)
        {
            ppkProperty[i++] = m_kPropertyList.GetNext(kPos);
        }

        for (i = iListSize - 1; i >= 0; i--)
            kStream.SaveLinkID(ppkProperty[i]);
        delete[] ppkProperty;
    }

    kStream.SaveLinkID(m_spCollisionObject);
}
//---------------------------------------------------------------------------
bool NiAVObject::IsEqual(NiObject* pkObject)
{
    if (!NiObjectNET::IsEqual(pkObject))
        return false;

    NiAVObject* pkAVObject = (NiAVObject*) pkObject;

    if (GetAppCulled() != pkAVObject->GetAppCulled())
        return false;

    if (m_kLocal != pkAVObject->m_kLocal)
        return false;

    unsigned int uiCount0 = m_kPropertyList.GetSize();
    unsigned int uiCount1 = pkAVObject->m_kPropertyList.GetSize();
    if (uiCount0 != uiCount1)
        return false;

    if (uiCount0 > 0)
    {
        NiTListIterator kPos0 = m_kPropertyList.GetHeadPos();
        NiTListIterator kPos1 = pkAVObject->m_kPropertyList.GetHeadPos();
        while (kPos0)
        {
            NiProperty* pkProperty0 = m_kPropertyList.GetNext(kPos0);
            NiProperty* pkProperty1 = 
                pkAVObject->m_kPropertyList.GetNext(kPos1);
            if ((pkProperty0 && !pkProperty1) || 
                (!pkProperty0 && pkProperty1))
            {
                return false;
            }

            if (pkProperty0 && !pkProperty0->IsEqual(pkProperty1))
                return false;
        }
    }

    NiCollisionObject* pkCO1 = GetCollisionObject();
    NiCollisionObject* pkCO2 = pkAVObject->GetCollisionObject();

    if (pkCO1 && pkCO2)
    {
        // The collision objects are involved.
        if (pkCO1->IsEqual(pkCO2) == false)
            return false;
    }
    else
    {
        // If equal, they are NULL
        if (pkCO1 != pkCO2)
            return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void NiAVObject::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiObjectNET::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiAVObject::m_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("m_bAppCulled", GetAppCulled()));
    pkStrings->Add(m_kLocal.m_Translate.GetViewerString("m_localTranslate"));
    pkStrings->Add(m_kLocal.m_Rotate.GetViewerString("m_localRotate"));
    pkStrings->Add(NiGetViewerString("m_fLocalScale", m_kLocal.m_fScale));

    pkStrings->Add(m_kWorld.m_Translate.GetViewerString("m_worldTranslate"));
    pkStrings->Add(m_kWorld.m_Rotate.GetViewerString("m_worldRotate"));
    pkStrings->Add(NiGetViewerString("m_worldScale", m_kWorld.m_fScale));
    pkStrings->Add(m_kWorldBound.GetViewerString("m_kWorldBound"));

    pkStrings->Add(NiGetViewerString("SelUpdate", GetSelectiveUpdate()));
    pkStrings->Add(NiGetViewerString("SelUpdateTransforms", 
        GetSelectiveUpdateTransforms()));
    pkStrings->Add(NiGetViewerString("SelUpdateRigid", 
        GetSelectiveUpdateRigid()));
    pkStrings->Add(NiGetViewerString("SelUpdatePropControllers", 
        GetSelectiveUpdatePropertyControllers()));

    if (!m_kPropertyList.IsEmpty())
    {
        NiTListIterator kPos = m_kPropertyList.GetHeadPos();
        while (kPos)
        {
            NiProperty* pkProperty = m_kPropertyList.GetNext(kPos);
            pkStrings->Add(NiGetViewerString(
                pkProperty->GetRTTI()->GetName(), pkProperty));
        }
    }

    if (m_spCollisionObject)
        pkStrings->Add(NiGetViewerString("m_spCollisionObject", 
            m_spCollisionObject));
}

#ifdef NIPROFILE
//---------------------------------------------------------------------------
// profiling
//---------------------------------------------------------------------------
unsigned int NiAVObject::GetUpdateDownTime() const
{
    return m_kUpdateDownTime.GetTime();
}
//---------------------------------------------------------------------------
unsigned int NiAVObject::GetUpdateDownCalls() const
{
    return m_uiUpdateDownCalls;
}
//---------------------------------------------------------------------------
unsigned int NiAVObject::GetUpdateDownTimeCalls() const
{
    return m_kUpdateDownTime.GetTime() * m_uiUpdateDownCalls;
}
//---------------------------------------------------------------------------
unsigned int NiAVObject::GetUpdateDownTimeNoChildren() const
{
    return m_kUpdateDownTimeNoChildren.GetTime();
}
//---------------------------------------------------------------------------
unsigned int NiAVObject::GetUpdateDownTimeCallsNoChildren() const
{
    return m_kUpdateDownTimeNoChildren.GetTime() * m_uiUpdateDownCalls;
}
//---------------------------------------------------------------------------
void NiAVObject::ResetUpdateDownCalls()
{
    m_uiUpdateDownCalls = 0;
    m_kUpdateDownTime.Reset();
}
//---------------------------------------------------------------------------
unsigned int NiAVObject::GetUpdateUpTime() const
{
    return m_kUpdateUpTime.GetTime();
}
//---------------------------------------------------------------------------
unsigned int NiAVObject::GetUpdateUpCalls() const
{
    return m_uiUpdateUpCalls;
}
//---------------------------------------------------------------------------
unsigned int NiAVObject::GetUpdateUpTimeCalls() const
{
    return m_kUpdateUpTime.GetTime() * m_uiUpdateUpCalls;
}
//---------------------------------------------------------------------------
void NiAVObject::ResetUpdateUpCalls()
{
    m_uiUpdateUpCalls = 0;
    m_kUpdateUpTime.Reset();
}
//---------------------------------------------------------------------------
unsigned int NiAVObject::GetRenderTime() const
{
    return m_kRenderTime.GetTime();
}
//---------------------------------------------------------------------------
unsigned int NiAVObject::GetFramesRendered() const
{
    return m_uiFramesRendered;
}
//---------------------------------------------------------------------------
unsigned int NiAVObject::GetRenderTimeCalls() const
{
    return m_kRenderTime.GetTime() * m_uiFramesRendered;
}
//---------------------------------------------------------------------------
unsigned int NiAVObject::GetRenderTimeNoChildren() const
{
    return m_kRenderTimeNoChildren.GetTime();
}
//---------------------------------------------------------------------------
unsigned int NiAVObject::GetRenderTimeCallsNoChildren() const
{
    return m_kRenderTimeNoChildren.GetTime() * m_uiFramesRendered;
}
//---------------------------------------------------------------------------
unsigned int NiAVObject::GetFramesCameraCulled() const
{
    return m_uiFramesCameraCulled;
}
//---------------------------------------------------------------------------
void NiAVObject::ResetRenderCalls()
{
    m_uiFramesCameraCulled = m_uiFramesRendered = 0;
    m_kRenderTime.Reset();
}
//---------------------------------------------------------------------------
#endif // #ifdef NIPROFILE
