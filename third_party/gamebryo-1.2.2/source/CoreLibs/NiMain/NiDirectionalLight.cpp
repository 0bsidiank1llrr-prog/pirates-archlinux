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

#include "NiDirectionalLight.h"

NiImplementRTTI(NiDirectionalLight,NiLight);

//---------------------------------------------------------------------------
NiDirectionalLight::NiDirectionalLight()
{
    m_kWorldDir = NiPoint3(1.0f, 0.0f, 0.0f);
}
//---------------------------------------------------------------------------
void NiDirectionalLight::UpdateWorldData ()
{
    NiLight::UpdateWorldData();

    // update the light direction
    m_kWorld.m_Rotate.GetCol(0, m_kWorldDir);

    IncRevisionID();
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiDirectionalLight::CreateClone (
    NiCloningProcess& kCloning)
{
    NiDirectionalLight* pLight = new NiDirectionalLight;
    assert( pLight );
    CopyMembers(pLight, kCloning);
    return pLight;
}
//---------------------------------------------------------------------------
void NiDirectionalLight::CopyMembers (NiDirectionalLight* pDest,
    NiCloningProcess& kCloning)
{
    NiLight::CopyMembers(pDest, kCloning);

    pDest->m_kWorldDir = m_kWorldDir;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiDirectionalLight::CreateObject()
{
    return new NiDirectionalLight;
}
//---------------------------------------------------------------------------
void NiDirectionalLight::LoadBinary (NiStream& stream)
{
    NiLight::LoadBinary(stream);
}
//---------------------------------------------------------------------------
void NiDirectionalLight::LinkObject (NiStream& stream)
{
    NiLight::LinkObject(stream);

    // Illuminated nodes will be linked by the nodes themselves.  They
    // should not be linked here (else you get a recursive loop).
}
//---------------------------------------------------------------------------
bool NiDirectionalLight::RegisterStreamables (NiStream& stream)
{
    return NiLight::RegisterStreamables(stream);

    // Illuminated nodes are already registered by the nodes themselves.
    // They should not be registered here (else you get a recursive loop).
}
//---------------------------------------------------------------------------
void NiDirectionalLight::SaveBinary (NiStream& stream)
{
    NiLight::SaveBinary(stream);
}
//---------------------------------------------------------------------------
bool NiDirectionalLight::IsEqual (NiObject* pObject)
{
    return NiLight::IsEqual(pObject);
}
//---------------------------------------------------------------------------
void NiDirectionalLight::GetViewerStrings (NiTArray<char*>* pStrings)
{
    NiLight::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiDirectionalLight::m_RTTI.GetName()));
}
//---------------------------------------------------------------------------
