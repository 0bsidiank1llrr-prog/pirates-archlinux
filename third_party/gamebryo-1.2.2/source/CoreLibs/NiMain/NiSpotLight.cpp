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

#include "NiSpotLight.h"

NiImplementRTTI(NiSpotLight,NiPointLight);

//---------------------------------------------------------------------------
NiSpotLight::NiSpotLight()
{
    m_kWorldDir = NiPoint3(1.0f, 0.0f, 0.0f);

    m_fSpotExponent = 1.0f;
    m_fSpotAngle = 0.0f;
}
//---------------------------------------------------------------------------
void NiSpotLight::UpdateWorldData ()
{
    NiPointLight::UpdateWorldData();

    // update the light direction
    m_kWorld.m_Rotate.GetCol(0, m_kWorldDir);

    IncRevisionID();
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiSpotLight::CreateClone (
    NiCloningProcess& kCloning)
{
    NiSpotLight* pLight = new NiSpotLight;
    assert( pLight );
    CopyMembers(pLight, kCloning);
    return pLight;
}
//---------------------------------------------------------------------------
void NiSpotLight::CopyMembers (NiSpotLight* pDest,
    NiCloningProcess& kCloning)
{
    NiPointLight::CopyMembers(pDest, kCloning);

    pDest->m_kWorldDir = m_kWorldDir;
    pDest->m_fSpotAngle = m_fSpotAngle;
    pDest->m_fSpotExponent = m_fSpotExponent;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiSpotLight::CreateObject()
{
    return new NiSpotLight;
}
//---------------------------------------------------------------------------
void NiSpotLight::LoadBinary (NiStream& stream)
{
    NiPointLight::LoadBinary(stream);

    // attributes
    NiStreamLoadBinary(stream,m_fSpotAngle);
    NiStreamLoadBinary(stream,m_fSpotExponent);
}
//---------------------------------------------------------------------------
void NiSpotLight::LinkObject (NiStream& stream)
{
    NiPointLight::LinkObject(stream);

    // Illuminated nodes will be linked by the nodes themselves.  They
    // should not be linked here (else you get a recursive loop).
}
//---------------------------------------------------------------------------
bool NiSpotLight::RegisterStreamables (NiStream& stream)
{
    return NiPointLight::RegisterStreamables(stream);

    // Illuminated nodes are already registered by the nodes themselves.
    // They should not be registered here (else you get a recursive loop).
}
//---------------------------------------------------------------------------
void NiSpotLight::SaveBinary (NiStream& stream)
{
    NiPointLight::SaveBinary(stream);

    // attributes
    NiStreamSaveBinary(stream,m_fSpotAngle);
    NiStreamSaveBinary(stream,m_fSpotExponent);
}
//---------------------------------------------------------------------------
bool NiSpotLight::IsEqual (NiObject* pObject)
{
    if ( !NiPointLight::IsEqual(pObject) )
        return false;

    NiSpotLight* pLight = (NiSpotLight*) pObject;

    // attributes
    if ( m_fSpotAngle != pLight->m_fSpotAngle
    || m_fSpotExponent != pLight->m_fSpotExponent )
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void NiSpotLight::GetViewerStrings (NiTArray<char*>* pStrings)
{
    NiPointLight::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiSpotLight::m_RTTI.GetName()));

    pStrings->Add(m_kWorldDir.GetViewerString("m_kWorldDir"));

    pStrings->Add(NiGetViewerString("m_fSpotAngle",m_fSpotAngle));
    pStrings->Add(NiGetViewerString("m_fSpotExponent",m_fSpotExponent));
}
//---------------------------------------------------------------------------
