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

#include "NiBillboardNode.h"
#include "NiCamera.h"
#include "NiProfile.h"

NiImplementRTTI(NiBillboardNode, NiNode);

//---------------------------------------------------------------------------
bool NiBillboardNode::RotateToCenter(NiCamera* pkCamera, 
    NiPoint3 kWorldTranslate, NiPoint3& kCamD, NiPoint3& kCamU, 
    NiPoint3& kCamR)
{
    // set kCamD, kCamU, and kCamR to look directly at kWorldTranslate

    NiPoint3 kAt = pkCamera->GetWorldLocation() - kWorldTranslate;
    if (kAt.SqrLength() < 0.001f)
        return false;

    kAt.Unitize();
    kCamD = -pkCamera->GetWorldDirection();
    kCamU = pkCamera->GetWorldUpVector();
    kCamR = pkCamera->GetWorldRightVector();
    float fDot = kAt.Dot(kCamD);
    if (fDot < 0.999999f) 
    {
        float fAngle = NiACos(fDot);
        NiPoint3 kAxis = kAt.UnitCross(kCamD);
        NiMatrix3 kRot;
        kRot.MakeRotation(fAngle, kAxis);
        kCamD = kAt; // equivalent to kRot * kCamD;
        kCamU = kRot * kCamU;
        kCamR = kRot * kCamR;
    }
    return true;
}
//---------------------------------------------------------------------------
void NiBillboardNode::RotateToCamera(NiCamera* pkCamera)
{
    // get parent world transforms
    NiNode* pkParent = GetParent();
    NiTransform kParentXform;

    if (pkParent)
    {
        kParentXform = pkParent->GetWorldTransform();
    }
    else
    {
        kParentXform.MakeIdentity();
    }

    // compute billboard's world transforms
    m_kWorld = kParentXform * m_kLocal;

    // additional orienting of billboard based on selected mode
    NiMatrix3 kFaceMat = NiMatrix3::IDENTITY;
    FaceMode eFaceMode = GetMode();
    
    switch (eFaceMode)
    {
        case ALWAYS_FACE_CENTER:
        case ALWAYS_FACE_CAMERA:
        {
            NiPoint3 kCamD, kCamU, kCamR;

            if (eFaceMode == ALWAYS_FACE_CENTER)
            {
                if(!RotateToCenter(pkCamera, m_kWorld.m_Translate, kCamD, 
                    kCamU, kCamR))
                {
                    break;
                }
            }
            else
            {
                // billboard coordinates for world axes of camera
                kCamD = -pkCamera->GetWorldDirection(); 
                kCamU = pkCamera->GetWorldUpVector();
                kCamR = pkCamera->GetWorldRightVector();
            }
            kCamD = kCamD * m_kWorld.m_Rotate;
            kCamU = kCamU * m_kWorld.m_Rotate;
            kCamR = kCamR * m_kWorld.m_Rotate;

            // Rotated model up vector is that vector in the plane
            // orthogonal to the camera direction which minimizes the angle
            // between it and the original model up (0,1,0).
            float fRoot = NiSqrt(kCamR.y*kCamR.y+kCamU.y*kCamU.y);
            if (fRoot > 1e-06f)
            {
                float fInvRoot = 1.0f/fRoot;
                float fCos = kCamU.y*fInvRoot;
                float fSin = -kCamR.y*fInvRoot;
                kFaceMat.SetCol(0, 
                    fCos*kCamR.x+fSin*kCamU.x,
                    fCos*kCamR.y+fSin*kCamU.y,
                    fCos*kCamR.z+fSin*kCamU.z);
                kFaceMat.SetCol(1, 
                    -fSin*kCamR.x+fCos*kCamU.x,
                    -fSin*kCamR.y+fCos*kCamU.y,
                    -fSin*kCamR.z+fCos*kCamU.z);
                kFaceMat.SetCol(2, kCamD);
            }
            else
            {
                kFaceMat.SetCol(0, -kCamR);
                kFaceMat.SetCol(1, -kCamU);
                kFaceMat.SetCol(2, kCamD);
            }
            break;
        }
        case ROTATE_ABOUT_UP:
        {
            // transform the camera location to model space
            NiPoint3 kCamLoc = ((pkCamera->GetWorldLocation() - 
                m_kWorld.m_Translate) * m_kWorld.m_Rotate) / m_kWorld.m_fScale;
            float fLength = NiSqrt(kCamLoc.x*kCamLoc.x+kCamLoc.z*kCamLoc.z);
            if (fLength < 1e-12f) 
                break;

            // unitize NDz
            fLength = 1.0f/fLength;
            kCamLoc.x *= fLength;
            kCamLoc.z *= fLength;

            kFaceMat.SetCol(0, kCamLoc.z, 0.0f, -kCamLoc.x);
            kFaceMat.SetCol(1, 0.0f, 1.0f, 0.0f);
            kFaceMat.SetCol(2, kCamLoc.x, 0.0f, kCamLoc.z);
            break;
        }

        case RIGID_FACE_CAMERA:
        case RIGID_FACE_CENTER:
        {
            NiPoint3 kCamD, kCamU, kCamR;

            if (eFaceMode == RIGID_FACE_CENTER)
            {
                if(!RotateToCenter(pkCamera, m_kWorld.m_Translate, kCamD, 
                    kCamU, kCamR))
                {
                    break;
                }
            }
            else
            {
                // billboard coordinates for world axes of camera
                kCamD = -pkCamera->GetWorldDirection();
                kCamU = pkCamera->GetWorldUpVector();
                kCamR = pkCamera->GetWorldRightVector();
            }
            kCamD = kCamD * m_kWorld.m_Rotate;
            kCamU = kCamU * m_kWorld.m_Rotate;
            kCamR = kCamR * m_kWorld.m_Rotate;

            kFaceMat.SetCol(0, kCamR);
            kFaceMat.SetCol(1, kCamU);
            kFaceMat.SetCol(2, kCamD);
            break;
        }

        default:
        {
            assert(0);
        }
    }

    // adjust the billboard before applying its world transform
    m_kWorld.m_Rotate = m_kWorld.m_Rotate * kFaceMat;

    // update all descendants with the new billboard orientation  
    for (unsigned int i = 0; i < m_kChildren.GetSize(); i++)
    {
        NiAVObject* pkChild = m_kChildren.GetAt(i);
        if (pkChild)
            pkChild->UpdateDownwardPass(m_fSavedTime, m_bUpdateControllers);
    }
}
//---------------------------------------------------------------------------
void NiBillboardNode::Display(NiCamera* pkCamera)
{
    RotateToCamera(pkCamera);
    NiNode::Display(pkCamera);
}
//---------------------------------------------------------------------------
void NiBillboardNode::UpdateDownwardPass(float fTime,
    bool bUpdateControllers)
{
    // NOTE: When changing UpdateDownwardPass, UpdateSelectedDownwardPass,
    // or UpdateRigidDownwardPass, remember to make equivalent changes
    // the all of these functions.

    NIPROFILE_EVAL(m_kUpdateDownTime.Start());
    NIPROFILE_EVAL(m_kUpdateDownTimeNoChildren.Start());
    // NIPROFILE: don't increment m_uiUpdateDownCalls because 
    // we're calling NiNode::UpdateDownwardPass

    m_fSavedTime = fTime;
    m_bUpdateControllers = bUpdateControllers;
    NiNode::UpdateDownwardPass(fTime, bUpdateControllers);

    UpdateWorldBound();

    NIPROFILE_EVAL(m_kUpdateDownTime.Stop());
    NIPROFILE_EVAL(m_kUpdateDownTimeNoChildren.Stop());
}
//---------------------------------------------------------------------------
void NiBillboardNode::UpdateSelectedDownwardPass(float fTime)
{
    // NOTE: When changing UpdateDownwardPass, UpdateSelectedDownwardPass,
    // or UpdateRigidDownwardPass, remember to make equivalent changes
    // the all of these functions.

    NIPROFILE_EVAL(m_kUpdateDownTime.Start());
    NIPROFILE_EVAL(m_kUpdateDownTimeNoChildren.Start());
    // NIPROFILE: don't increment m_uiUpdateDownCalls because 
    // we're calling NiNode::UpdateDownwardPass

    m_fSavedTime = fTime;
    NiNode::UpdateSelectedDownwardPass(fTime);

    UpdateWorldBound();

    NIPROFILE_EVAL(m_kUpdateDownTime.Stop());
    NIPROFILE_EVAL(m_kUpdateDownTimeNoChildren.Stop());
}
//---------------------------------------------------------------------------
void NiBillboardNode::UpdateRigidDownwardPass(float fTime)
{
    // NOTE: When changing UpdateDownwardPass, UpdateSelectedDownwardPass,
    // or UpdateRigidDownwardPass, remember to make equivalent changes
    // the all of these functions.

    NIPROFILE_EVAL(m_kUpdateDownTime.Start());
    NIPROFILE_EVAL(m_kUpdateDownTimeNoChildren.Start());
    // NIPROFILE: don't increment m_uiUpdateDownCalls because 
    // we're calling NiNode::UpdateDownwardPass

    m_fSavedTime = fTime;
    NiNode::UpdateRigidDownwardPass(fTime);

    UpdateWorldBound();

    NIPROFILE_EVAL(m_kUpdateDownTime.Stop());
    NIPROFILE_EVAL(m_kUpdateDownTimeNoChildren.Stop());
}
//---------------------------------------------------------------------------
void NiBillboardNode::UpdateWorldBound()
{
    if (GetChildCount())
    {
        NiPoint3 kDiff = m_kWorldBound.GetCenter() - m_kWorld.m_Translate;
        m_kWorldBound.SetCenterAndRadius(m_kWorld.m_Translate,
            m_kWorldBound.GetRadius() + kDiff.Length());
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiBillboardNode::CreateClone(
    NiCloningProcess& kCloning)
{
    NiBillboardNode* pkNode = new NiBillboardNode;
    assert(pkNode);
    CopyMembers(pkNode, kCloning);
    return pkNode;
}
//---------------------------------------------------------------------------
void NiBillboardNode::CopyMembers(NiBillboardNode* pkDest,
    NiCloningProcess& kCloning)
{
    NiNode::CopyMembers(pkDest, kCloning);
    pkDest->m_uFlags = m_uFlags;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiBillboardNode::CreateObject()
{
    return new NiBillboardNode;
}
//---------------------------------------------------------------------------
void NiBillboardNode::LoadBinary(NiStream& kStream)
{
    NiNode::LoadBinary(kStream);
// --- Begin NIF conversion code
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 0, 1, 2))
    {
        // Grab flag array
        m_uFlags = kStream.GetLastNiAVObjectFlags();

        if (kStream.GetFileVersion() < NiStream::GetVersion(4, 2, 0, 3))
        {
            // Added new bit to FaceMode so must shift 
            // everything around it to accomodate.
            unsigned short usFlags = m_uFlags;

            // Shift everything by one
            m_uFlags <<= 1;         // shift flags down 1
            m_uFlags &= ~0x3fff;    // clear first 14 bits of new
            usFlags &= 0x1fff;      // save first 13 bits of orig.
            m_uFlags |= usFlags;    // OR orig with new
        }

        // Shift off bits used by NiNode
        m_uFlags >>= NiNode::MAX_POS;

        // Zero out bits unused by NiBillboardNode
        m_uFlags &= ((1 << MAX_POS) - 1);
    }
    else
    {
        NiStreamLoadBinary(kStream, m_uFlags);
    }
// --- End NIF conversion code
}
//---------------------------------------------------------------------------
void NiBillboardNode::LinkObject(NiStream& kStream)
{
    NiNode::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiBillboardNode::RegisterStreamables(NiStream& kStream)
{
    return NiNode::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiBillboardNode::SaveBinary(NiStream& kStream)
{
    NiNode::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_uFlags);
}
//---------------------------------------------------------------------------
bool NiBillboardNode::IsEqual(NiObject* pkObject)
{
    if (!NiNode::IsEqual(pkObject))
        return false;

    NiBillboardNode* pkNode = (NiBillboardNode*) pkObject;

    if (GetMode() != pkNode->GetMode())
        return false;

    return true;
}
//---------------------------------------------------------------------------
void NiBillboardNode::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiNode::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiBillboardNode::m_RTTI.GetName()));

    pkStrings->Add(GetViewerString("m_eMode",GetMode()));
}
//---------------------------------------------------------------------------
char* NiBillboardNode::GetViewerString(const char* pcPrefix, FaceMode eMode)
{
    char* pcString = new char[strlen(pcPrefix)+22];

    switch (eMode)
    {
    case ALWAYS_FACE_CAMERA:
        sprintf(pcString,"%s = ALWAYS_FACE_CAMERA",pcPrefix);
        break;
    case ROTATE_ABOUT_UP:
        sprintf(pcString,"%s = ROTATE_ABOUT_UP",pcPrefix);
        break;
    case RIGID_FACE_CAMERA:
        sprintf(pcString,"%s = RIGID_FACE_CAMERA",pcPrefix);
        break;
    case ALWAYS_FACE_CENTER:
        sprintf(pcString,"%s = ALWAYS_FACE_CENTER",pcPrefix);
        break;
    case RIGID_FACE_CENTER:
        sprintf(pcString,"%s = RIGID_FACE_CENTER",pcPrefix);
        break;
    }

    return pcString;
}
//---------------------------------------------------------------------------
