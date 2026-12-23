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
//---------------------------------------------------------------------------
// Precompiled Header
#include "NiBinaryShaderLibPCH.h"

// Only include this file if it's a DX8 build!
#if defined(_DX8)
//---------------------------------------------------------------------------
#include "NSBTextureStage.h"
#include "NSBUtility.h"

#include <NiD3DUtility.h>
#include <NiD3DTextureStage.h>

//---------------------------------------------------------------------------
bool NSBTextureStage::SetupD3DTextureStage_DX9(NiD3DTextureStage& kD3DStage)
{
    assert(!"NSBTextureStage::SetupD3DTextureStage_DX9> DX8 BUILD!");
    return false;
}
//---------------------------------------------------------------------------
bool NSBTextureStage::SetupD3DTextureStage_DX8(NiD3DTextureStage& kD3DStage)
{
    kD3DStage.SetStage(m_uiStage);
    kD3DStage.SetTextureFlags(m_uiTextureFlags);
    kD3DStage.SetTextureTransformFlags(m_uiTextureTransformFlags,
        m_pszGlobalEntry);

    NiD3DTextureStageGroup* pkStageGroup = kD3DStage.GetTextureStageGroup();
    if (m_pkTextureStageGroup)
    {
        if (m_pkTextureStageGroup->GetStateCount())
        {
            assert(pkStageGroup);
            if (!m_pkTextureStageGroup->SetupTextureStageGroup(
                *pkStageGroup))
            {
                delete pkStageGroup;
                return false;
            }
        }
    }

    if (m_pkSamplerStageGroup)
    {
        if (m_pkSamplerStageGroup->GetStateCount())
        {
            assert(pkStageGroup);
            if (!m_pkSamplerStageGroup->SetupTextureSamplerGroup(
                *pkStageGroup))
            {
                delete pkStageGroup;
                return false;
            }
        }
    }

    kD3DStage.SetTextureTransformation(m_kTextureTransformation);

    return true;
}
//---------------------------------------------------------------------------
bool NSBTextureStage::SetupD3DTextureStage_XBox(NiD3DTextureStage& kD3DStage)
{
    assert(!"NSBTextureStage::SetupD3DTextureStage_XBox> DX8 BUILD!");
    return false;
}
//---------------------------------------------------------------------------
#endif  //#if defined(_DX8)
//---------------------------------------------------------------------------
