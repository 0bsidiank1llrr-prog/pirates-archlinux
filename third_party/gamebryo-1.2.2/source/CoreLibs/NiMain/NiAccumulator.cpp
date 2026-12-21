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

#include "NiAccumulator.h"

NiImplementRTTI(NiAccumulator,NiObject);

//---------------------------------------------------------------------------
NiAccumulator::NiAccumulator () 
{ 
    m_pkCamera = NULL; 
}
//---------------------------------------------------------------------------
bool NiAccumulator::StartAccumulating (NiCamera* pkCamera)
{
    assert( pkCamera );

    // if the camera is non-null, then we are already accumulating
    if(m_pkCamera)
        return false;

    m_pkCamera = pkCamera;

    return true;
}
//---------------------------------------------------------------------------
void NiAccumulator::FinishAccumulating ()
{ 
    m_pkCamera = NULL;
}
//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
void NiAccumulator::CopyMembers (NiAccumulator* pkDest,
    NiCloningProcess& kCloning)
{
    NiObject::CopyMembers(pkDest, kCloning);

    // NiAccumulator has no members that should be cloned...
    // m_pCamera should only be non-null in the middle of accumulating, which
    // will only happen in the middle of a frame.  So, there is no need to
    // clone it - we leave it at its constructed value (NULL)

}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
void NiAccumulator::LoadBinary (NiStream& kStream)
{
    NiObject::LoadBinary(kStream);

}
//---------------------------------------------------------------------------
void NiAccumulator::LinkObject (NiStream& kStream)
{
    NiObject::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiAccumulator::RegisterStreamables (NiStream& kStream)
{
    return NiObject::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiAccumulator::SaveBinary (NiStream& kStream)
{
    NiObject::SaveBinary(kStream);

}
//---------------------------------------------------------------------------
bool NiAccumulator::IsEqual (NiObject* pkObject)
{
    return NiObject::IsEqual(pkObject);
}
//---------------------------------------------------------------------------
