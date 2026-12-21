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
#include "NSBStateGroup.h"
#include "NSBRenderStates.h"
#include "NSBStageAndSamplerStates.h"

#include <NiD3DUtility.h>
#include <NiD3DRenderStateGroup.h>
#include <NiD3DTextureStageGroup.h>

//---------------------------------------------------------------------------
bool NSBStateGroup::SetupRenderStateGroup_DX9(
    NiD3DRenderStateGroup& kRSGroup)
{
    assert(!"NSBStateGroup::GetRenderStateGroup_DX9> DX8 Build!");
    return false;
}
//---------------------------------------------------------------------------
bool NSBStateGroup::SetupTextureStageGroup_DX9(
    NiD3DTextureStageGroup& kTSGroup)
{
    assert(!"NSBStateGroup::SetupTextureStageGroup_DX9> DX8 Build!");
    return false;
}
//---------------------------------------------------------------------------
bool NSBStateGroup::SetupTextureSamplerGroup_DX9(
    NiD3DTextureStageGroup& kTSGroup)
{
    assert(!"NSBStateGroup::SetupTextureSamplerGroup_DX9> DX8 Build!");
    return false;
}
//---------------------------------------------------------------------------
bool NSBStateGroup::SetupRenderStateGroup_DX8(
    NiD3DRenderStateGroup& kRSGroup)
{
    if (m_kStateList.GetSize() == 0)
        return false;

    NSBSGEntry* pkEntry = GetFirstState();
    while (pkEntry)
    {
        if (pkEntry->UsesAttribute() == false)
        {
            // Convert it and stuff it in the RenderStateGroup
            D3DRENDERSTATETYPE eRS;
            
            if (NSBRenderStates::GetD3DRenderStateType(
                (NSBRenderStates::NiD3DRenderState)pkEntry->GetState(), eRS))
            {
                unsigned int uiValue; 
                if (NSBRenderStates::ConvertNSBRenderStateValue(
                    (NSBRenderStates::NiD3DRenderState)pkEntry->GetState(),
                    pkEntry->GetValue(), uiValue))
                {
                    if (eRS != 0x7fffffff)
                    {
                        kRSGroup.SetRenderState(eRS, uiValue, 
                            pkEntry->IsSaved());
                    }
                }
            }
        }
        else
        {
            // Not support yet!
            assert(!"NSBStateGroup::GetRenderStateGroup_DX8> Attribute State"
                " support not yet implemented!");
        }

        pkEntry = GetNextState();
    }

    return true;
}
//---------------------------------------------------------------------------
bool NSBStateGroup::SetupTextureStageGroup_DX8(
    NiD3DTextureStageGroup& kTSGroup)
{
    if (m_kStateList.GetSize() == 0)
        return false;

    NSBSGEntry* pkEntry = GetFirstState();
    while (pkEntry)
    {
        if (pkEntry->UsesAttribute() == false)
        {
            // Convert it and stuff it in the TextureStateGroup
            unsigned int uiTSST;

            if (NSBStageAndSamplerStates::GetD3DTextureStageState(
                (NSBStageAndSamplerStates::NiD3DTextureStageState)
                    pkEntry->GetState(), 
                uiTSST))
            {
                unsigned int uiValue; 
                if (NSBStageAndSamplerStates::ConvertNSBTextureStageStateValue(
                    (NSBStageAndSamplerStates::NiD3DTextureStageState)
                        pkEntry->GetState(), pkEntry->GetValue(), uiValue))
                {
                    if (uiTSST != 0x7fffffff)
                    {
                        kTSGroup.SetStageState(uiTSST, uiValue, 
                            pkEntry->IsSaved());
                    }
                }
            }
        }
        else
        {
            // Not support yet!
            assert(!"NSBStateGroup::GetRenderStateGroup_DX8> Attribute State"
                " support not yet implemented!");
        }

        pkEntry = GetNextState();
    }

    return true;
}
//---------------------------------------------------------------------------
bool NSBStateGroup::SetupTextureSamplerGroup_DX8(
    NiD3DTextureStageGroup& kTSGroup)
{
    if (m_kStateList.GetSize() == 0)
        return false;

    NSBSGEntry* pkEntry = GetFirstState();
    while (pkEntry)
    {
        if (pkEntry->UsesAttribute() == false)
        {
            // Convert it and stuff it in the TextureStateGroup
//            unsigned int uiTSST;

//            if (NSBStageAndSamplerStates::GetD3DTextureSamplerState(
//                (NSBStageAndSamplerStates::NiD3DTextureSamplerState)
//                    pkEntry->GetState(), uiTSST))
            {
                unsigned int uiValue; 
                if (NSBStageAndSamplerStates::ConvertNSBTextureSamplerStateValue(
                    (NSBStageAndSamplerStates::NiD3DTextureSamplerState)
                        pkEntry->GetState(), pkEntry->GetValue(), uiValue))
                {
//                    if (uiTSST != 0x7fffffff)
                    if (pkEntry->GetState() != 0x7fffffff)
                    {
//                        kTSGroup.SetSamplerState(uiTSST,  
                        kTSGroup.SetSamplerState(pkEntry->GetState(), 
                            uiValue, pkEntry->IsSaved());
                    }
                }
            }
        }
        else
        {
            // Not support yet!
            assert(!"NSBStateGroup::GetRenderStateGroup_DX8> Attribute State"
                " support not yet implemented!");
        }

        pkEntry = GetNextState();
    }

    return true;
}
//---------------------------------------------------------------------------
bool NSBStateGroup::SetupRenderStateGroup_XBox(
    NiD3DRenderStateGroup& kRSGroup)
{
    assert(!"NSBStateGroup::SetupRenderStateGroup_XBox> DX8 Build!");
    return false;
}
//---------------------------------------------------------------------------
bool NSBStateGroup::SetupTextureStageGroup_XBox(
    NiD3DTextureStageGroup& kTSGroup)
{
    assert(!"NSBStateGroup::SetupTextureStageGroup_XBox> DX8 Build!");
    return false;
}
//---------------------------------------------------------------------------
bool NSBStateGroup::SetupTextureSamplerGroup_XBox(
    NiD3DTextureStageGroup& kTSGroup)
{
    assert(!"NSBStateGroup::SetupTextureSamplerGroup_XBox> DX8 Build!");
    return false;
}
//---------------------------------------------------------------------------
#endif  //#if defined(_DX8)
//---------------------------------------------------------------------------
