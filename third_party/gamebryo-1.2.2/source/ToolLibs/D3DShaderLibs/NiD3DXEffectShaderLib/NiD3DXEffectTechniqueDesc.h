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

#ifndef NID3DXEFFECTTECHNIQUEDESC_H
#define NID3DXEFFECTTECHNIQUEDESC_H

#include "NiD3DXEffectShaderLibType.h"
#include <NiGeometryData.h>

class NID3DXEFFECTSHADER_ENTRY NiD3DXEffectTechniqueDesc
{
public:
    static NiD3DXEffectTechniqueDesc* GetDesc();

    const char* m_pcName;
    const char* m_pcTechniqueName;
    const char* m_pcDesc;

    unsigned int m_uiImplementation;
    unsigned int m_uiPSVersion;
    unsigned int m_uiVSVersion;
    unsigned int m_uiUserVersion;

    unsigned int m_uiBonesPerPartition;
    NiGeometryData::DataFlags m_eNBTMethod;

    bool m_bUsesNiRenderState;
    bool m_bUsesNiLightState;
    bool m_bSoftwareVPRequired;
    bool m_bSoftwareVPAcceptible;
protected:
    static NiD3DXEffectTechniqueDesc ms_kTechniqueDesc;
};

#endif //NID3DXEFFECTTECHNIQUEDESC_H
