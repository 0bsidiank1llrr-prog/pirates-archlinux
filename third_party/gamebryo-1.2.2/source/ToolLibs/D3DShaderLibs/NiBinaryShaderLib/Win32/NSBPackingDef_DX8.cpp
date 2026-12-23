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
#include "NSBPackingDef.h"
#include "NSBUtility.h"
#include <NiD3DUtility.h>
#include <NiDX8ShaderDeclaration.h>

//---------------------------------------------------------------------------
NiD3DShaderDeclaration* NSBPackingDef::GetShaderDeclaration_DX8(
    NiD3DRenderer* pkRenderer)
{
    // Determine the stream count, and the max entry count
    unsigned int uiStreamCount = 0;
    unsigned int uiMaxStreamEntryCount = 0;

    GetStreamInfo(uiStreamCount, uiMaxStreamEntryCount);

    NiDX8ShaderDeclaration* pkShaderDecl = NiDX8ShaderDeclaration::Create(
        (NiRenderer*)pkRenderer, m_bFixedFunction, uiMaxStreamEntryCount, 
        uiStreamCount);
    if (pkShaderDecl)
    {
        unsigned int uiEntry = 0;
        unsigned int uiStream = 0xFFFFFFFF;

        NSBPDEntry* pkEntry = GetFirstEntry();
        while (pkEntry)
        {
            // Add the entry to the shader declaration
            NiD3DShaderDeclaration::ShaderParameterType eType;

            eType = ConvertPackingDefType(pkEntry->GetType());

            assert((unsigned int)eType != 0xffffffff);

            if (uiStream != pkEntry->GetStream())
            {
                uiStream = pkEntry->GetStream();
                uiEntry = 0;
            }

            pkShaderDecl->SetEntry(uiEntry, pkEntry->GetRegister(),
                (NiD3DShaderDeclaration::ShaderParameter)pkEntry->GetInput(), 
                eType, pkEntry->GetStream());

            uiEntry++;
            pkEntry = GetNextEntry();
        }
    }

    return pkShaderDecl;
}
//---------------------------------------------------------------------------
NiD3DShaderDeclaration* NSBPackingDef::GetShaderDeclaration_DX9(
    NiD3DRenderer* pkRenderer)
{
    assert(!"NSBPackingDef::GetShaderDeclaration_DX9> DX8 BUILD!");
    return 0;
}
//---------------------------------------------------------------------------
NiD3DShaderDeclaration* NSBPackingDef::GetShaderDeclaration_XBox(
    NiD3DRenderer* pkRenderer)
{
    assert(!"NSBPackingDef::GetShaderDeclaration_XBox> DX8 BUILD!");
    return 0;
}
//---------------------------------------------------------------------------
NiD3DShaderDeclaration::ShaderParameterType 
NSBPackingDef::ConvertPackingDefType_DX8(NiD3DPackingDefType eType)
{
    switch (eType)
    {
    case NID3DPDT_FLOAT1:
        return NiD3DShaderDeclaration::SPTYPE_FLOAT1;
    case NID3DPDT_FLOAT2:
        return NiD3DShaderDeclaration::SPTYPE_FLOAT2;
    case NID3DPDT_FLOAT3:
        return NiD3DShaderDeclaration::SPTYPE_FLOAT3;
    case NID3DPDT_FLOAT4:
        return NiD3DShaderDeclaration::SPTYPE_FLOAT4;
    case NID3DPDT_UBYTECOLOR:
        return NiD3DShaderDeclaration::SPTYPE_UBYTECOLOR;
    case NID3DPDT_UBYTE4:
        return NiD3DShaderDeclaration::SPTYPE_UBYTE4;
    case NID3DPDT_SHORT2:
        return NiD3DShaderDeclaration::SPTYPE_SHORT2;
    case NID3DPDT_SHORT4:
        return NiD3DShaderDeclaration::SPTYPE_SHORT4;
    }

    return (NiD3DShaderDeclaration::ShaderParameterType)0xffffffff;
}
//---------------------------------------------------------------------------
NiD3DShaderDeclaration::ShaderParameterType 
NSBPackingDef::ConvertPackingDefType_DX9(NiD3DPackingDefType eType)
{
    assert(!"NSBPackingDef::ConvertPackingDefType_DX9> DX8 BUILD!");
    return (NiD3DShaderDeclaration::ShaderParameterType)0xffffffff;
}
//---------------------------------------------------------------------------
NiD3DShaderDeclaration::ShaderParameterType 
NSBPackingDef::ConvertPackingDefType_XBox(NiD3DPackingDefType eType)
{
    assert(!"NSBPackingDef::ConvertPackingDefType_XBox> DX8 BUILD!");
    return (NiD3DShaderDeclaration::ShaderParameterType)0xffffffff;
}
//---------------------------------------------------------------------------
#endif  //#if defined(_DX8)
//---------------------------------------------------------------------------
