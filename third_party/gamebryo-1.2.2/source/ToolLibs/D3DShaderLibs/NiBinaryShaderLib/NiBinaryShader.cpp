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

#include "NiBinaryShader.h"
#include <NiD3DDefines.h>
#include <NiD3DShaderProgramFactory.h>
#include <NiD3DRendererHeaders.h>
#include <NiD3DUtility.h>
#include <NiD3DTimeSyncController.h>

#if defined(_DX8)
    #include <NiDX8PropertyData.h>
#elif defined(_DX9)
    #include <NiDX9PropertyData.h>
#elif defined(_XBOX)
    #include <NiXBoxPropertyData.h>
#endif

NiImplementRTTI(NiBinaryShader, NiD3DShader);

//---------------------------------------------------------------------------
NiBinaryShader::NiBinaryShader() :
    NiD3DShader(),
    m_uiBonesPerPartition(0), 
    m_uiBoneMatrixRegisters(0), 
    m_eBinormalTangentMethod(NiGeometryData::NBT_METHOD_NONE),
    m_eBoneCalcMethod(BONECALC_SKIN)
{
    for (unsigned int ui = 0; ui < m_kPasses.GetAllocatedSize(); ui++)
        m_kPasses.SetAt(ui, 0);
}
//---------------------------------------------------------------------------
NiBinaryShader::~NiBinaryShader()
{
}
//---------------------------------------------------------------------------
bool NiBinaryShader::Initialize(NiD3DRenderer* pkRenderer)
{
    if (!m_bInitialized)
    {
        if (!NiD3DShader::Initialize(pkRenderer))
            return false;

        // We are going to cycle through the passes and load the shader
        // programs. That should be all we need to do at this point!
        NiD3DPass* pkPass;
        unsigned int uiCount = m_kPasses.GetSize();
        for (unsigned int ui = 0; ui < uiCount; ui++)
        {
            pkPass = m_kPasses.GetAt(ui);
            if (pkPass)
            {
                if (!LoadVertexShaderProgram(*pkPass))
                {
                    // Implement a failure response.
                }
                if (!LoadPixelShaderProgram(*pkPass))
                {
                    // Implement a failure response.
                }
            }
        }
        m_bInitialized = true;
    }
    return m_bInitialized;
}
//---------------------------------------------------------------------------
unsigned int NiBinaryShader::PreProcessPipeline(NiGeometry* pkGeometry, 
    const NiSkinInstance* pkSkin, NiGeometryBufferData* pkBuffData, 
    const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects,
    const NiTransform& kWorld, const NiBound& kWorldBound)
{
    return NiD3DShader::PreProcessPipeline(pkGeometry, pkSkin, pkBuffData, 
        pkState, pkEffects, kWorld, kWorldBound);
}
//---------------------------------------------------------------------------
unsigned int NiBinaryShader::UpdatePipeline(NiGeometry* pkGeometry, 
    const NiSkinInstance* pkSkin, NiGeometryBufferData* pkBuffData, 
    const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects,
    const NiTransform& kWorld, const NiBound& kWorldBound)
{
    return NiD3DShader::UpdatePipeline(pkGeometry, pkSkin, pkBuffData, 
        pkState, pkEffects, kWorld, kWorldBound);
}
//---------------------------------------------------------------------------
unsigned int NiBinaryShader::SetupRenderingPass(NiGeometry* pkGeometry, 
    const NiSkinInstance* pkSkin, NiGeometryBufferData* pkBuffData, 
    const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects,
    const NiTransform& kWorld, const NiBound& kWorldBound)
{
    return NiD3DShader::SetupRenderingPass(pkGeometry, pkSkin, pkBuffData, 
        pkState, pkEffects, kWorld, kWorldBound);
}
//---------------------------------------------------------------------------
unsigned int NiBinaryShader::SetupTransformations(NiGeometry* pkGeometry, 
    const NiSkinInstance* pkSkin, 
    const NiSkinPartition::Partition* pkPartition, 
    NiGeometryBufferData* pkBuffData, const NiPropertyState* pkState, 
    const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, 
    const NiBound& kWorldBound)
{
    if ((m_uiBonesPerPartition > 4) && pkPartition)
    {
        // We need to set the bone matrices ourselves.
        if (m_uiCurrentPass == 0)
        {
            BoneMatrixCalcMethod eMethod = GetBoneCalcMethod();
            m_pkD3DRenderer->CalculateBoneMatrices(pkSkin, kWorld, true, 
                m_uiBoneMatrixRegisters, (eMethod == BONECALC_NO_SKIN));
        }

        m_pkD3DRenderState->SetBoneCount(
            pkPartition->m_usBonesPerVertex);

        // Force the calculation of the 'world' D3D matrix
        // but indicate it shouldn't be pushed to the device
        m_pkD3DRenderer->SetModelTransform(kWorld, false);

        return 0;
    }
    else
    {
        // Set if there is a vertex shader
        NiD3DPass* pkPass = m_kPasses.GetAt(m_uiCurrentPass);
        if (pkPass && pkPass->GetVertexShader())
        {
            if (m_uiCurrentPass == 0)
            {
                // This is to catch the case where someone is doing
                // 4 bones/partition and a shader program.
                // This is an odd case, as the developer should likely
                // being doing higher bones/partition if they are
                // writing a shader to do the skinning...
                if (pkPartition)
                {
                    BoneMatrixCalcMethod eMethod = GetBoneCalcMethod();
                    m_pkD3DRenderer->CalculateBoneMatrices(pkSkin, kWorld, 
                        true, m_uiBoneMatrixRegisters,
                        (eMethod == BONECALC_NO_SKIN));
                }
            }

            // This has to be done each pass so that when multipass
            // objects are being batch rendered, the martices are
            // updated properly! We may want to have some sort of 
            // flag indicate that a batch is in progress, so that
            // we don't do this every pass for non-batched objects.
            if (pkPartition)
            {
                m_pkD3DRenderState->SetBoneCount(
                    pkPartition->m_usBonesPerVertex);
                m_pkD3DRenderer->SetModelTransform(kWorld, false);
            }
            else
            {
                m_pkD3DRenderState->SetBoneCount(0);
                m_pkD3DRenderer->SetModelTransform(kWorld, false);
            }

            return 0;
        }
    }

    return NiD3DShader::SetupTransformations(pkGeometry, pkSkin, 
        pkPartition, pkBuffData, pkState, pkEffects, kWorld, kWorldBound);
}
//---------------------------------------------------------------------------
unsigned int NiBinaryShader::SetupShaderPrograms(NiGeometry* pkGeometry, 
    const NiSkinInstance* pkSkin, 
    const NiSkinPartition::Partition* pkPartition, 
    NiGeometryBufferData* pkBuffData, const NiPropertyState* pkState, 
    const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, 
    const NiBound& kWorldBound)
{
    return NiD3DShader::SetupShaderPrograms(pkGeometry, pkSkin, pkPartition, 
        pkBuffData, pkState, pkEffects, kWorld, kWorldBound);
}
//---------------------------------------------------------------------------
NiGeometryBufferData* NiBinaryShader::PrepareGeometryForRendering(
    NiGeometry* pkGeometry, const NiSkinPartition::Partition* pkPartition, 
        NiGeometryBufferData* pkBuffData, const NiPropertyState* pkState)
{
    return NiD3DShader::PrepareGeometryForRendering(pkGeometry, pkPartition,
        pkBuffData, pkState);
}
//---------------------------------------------------------------------------
unsigned int NiBinaryShader::PostProcessPipeline(NiGeometry* pkGeometry, 
    const NiSkinInstance* pkSkin, NiGeometryBufferData* pkBuffData, 
    const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects,
    const NiTransform& kWorld, const NiBound& kWorldBound)
{
    return NiD3DShader::PostProcessPipeline(pkGeometry, pkSkin, pkBuffData, 
        pkState, pkEffects, kWorld, kWorldBound);
}
//---------------------------------------------------------------------------
unsigned int NiBinaryShader::NextPass()
{
    return NiD3DShader::NextPass();
}
//---------------------------------------------------------------------------
bool NiBinaryShader::SetupGeometry(NiGeometry* pkGeometry)
{
    if (!pkGeometry)
        return false;

    //-----------------------------------------------------------------------
    // Ensure that there is BinormalTangent data if required
    if (m_eBinormalTangentMethod != NiGeometryData::NBT_METHOD_NONE)
    {
        // Check the geoemtry data's method versus ours
        if (pkGeometry->GetNormalBinormalTangentMethod() !=
            m_eBinormalTangentMethod)
        {
            assert(!"SetupGeometry> BinormalTangent method conflict!");
        }
/***
        // Get the geometry data
        if (!pkGeometry->GetNormalBinormalTangent())
        {
            if (!NiD3DUtility::SetupBinormalTangentData(pkGeometry))
                return false;
        }
***/
    }

    //-----------------------------------------------------------------------
    // Add a 'dummy' alpha property if one is needed
    NiAlphaProperty* pkAlphaProperty = 0;
    unsigned int uiValue;
    bool bSave;

    // Check the renderstate group for alphablend/alphatest
    if (m_pkRenderStateGroup)
    {
        if (m_pkRenderStateGroup->GetRenderState(
            D3DRS_ALPHABLENDENABLE, uiValue, bSave))
        {
            // If it's enabled, set it in the property
            if (uiValue == 1)
            {
                if (!pkAlphaProperty)
                {
                    pkAlphaProperty = new NiAlphaProperty();
                    assert(pkAlphaProperty);
                }
                pkAlphaProperty->SetAlphaBlending(true);
            }
        }

        if (m_pkRenderStateGroup->GetRenderState(
            D3DRS_ALPHATESTENABLE, uiValue, bSave))
        {
            if (uiValue == 1)
            {
                if (!pkAlphaProperty)
                {
                    pkAlphaProperty = new NiAlphaProperty();
                    assert(pkAlphaProperty);
                }
                pkAlphaProperty->SetAlphaTesting(true);
            }
        }
    }

    // Check the first pass afterwards, as it can override the global
    NiD3DPass* pkPass = m_kPasses.GetAt(0);
    if (pkPass)
    {
        if (pkPass->GetRenderState(D3DRS_ALPHABLENDENABLE, uiValue, bSave))
        {
            // If it's enabled, set it in the property
            if (uiValue == 1)
            {
                if (!pkAlphaProperty)
                {
                    pkAlphaProperty = new NiAlphaProperty();
                    assert(pkAlphaProperty);
                }
                pkAlphaProperty->SetAlphaBlending(true);
            }
        }

        if (pkPass->GetRenderState(D3DRS_ALPHATESTENABLE, uiValue, bSave))
        {
            if (uiValue == 1)
            {
                if (!pkAlphaProperty)
                {
                    pkAlphaProperty = new NiAlphaProperty();
                    assert(pkAlphaProperty);
                }
                pkAlphaProperty->SetAlphaTesting(true);
            }
        }
    }

    if (pkAlphaProperty)
    {
        NiAlphaProperty* pkAttached = 
            (NiAlphaProperty*)pkGeometry->GetProperty(NiProperty::ALPHA);
        if (pkAttached)
        {
            if (!pkAttached->GetAlphaBlending() && 
                !pkAttached->GetAlphaTesting())
            {
                pkGeometry->RemoveProperty(NiProperty::ALPHA);
                pkGeometry->AttachProperty(pkAlphaProperty);
            }
            else
            {
                delete pkAlphaProperty;
            }
        }
        else
        {
            pkGeometry->AttachProperty(pkAlphaProperty);
        }
    }

    //-----------------------------------------------------------------------
    // See if there is a 'time' attribute required
    bool bTimeRequired = false;

    // Cycle over each pass and check the contant maps for occurances of one
    // of the time-based pre-defines.
    // First, check the 'global' attributes
    if (m_spPixelConstantMap || m_spVertexConstantMap)
    {
        // Pixel shader map
        if (m_spPixelConstantMap &&
            (m_spPixelConstantMap->GetEntry("time") ||
             m_spPixelConstantMap->GetEntry("sin_time") ||
             m_spPixelConstantMap->GetEntry("cos_time") ||
             m_spPixelConstantMap->GetEntry("tan_time") ||
             m_spPixelConstantMap->GetEntry("time_sin_cos_tan")))
        {
            bTimeRequired = true;
        }
        // Vertex shader map
        if (m_spVertexConstantMap &&
            (m_spVertexConstantMap->GetEntry("time") ||
             m_spVertexConstantMap->GetEntry("sin_time") ||
             m_spVertexConstantMap->GetEntry("cos_time") ||
             m_spVertexConstantMap->GetEntry("tan_time") ||
             m_spVertexConstantMap->GetEntry("time_sin_cos_tan")))
        {
            bTimeRequired = true;
        }
    }

    if (!bTimeRequired)
    {
        // Check each pass
        for (unsigned int ui = 0; ui < m_kPasses.GetSize(); ui++)
        {
            pkPass = m_kPasses.GetAt(ui);
            if (pkPass)
            {
                NiD3DSCM_Pixel* pkPixelConstantMap = 
                    pkPass->GetPixelConstantMap();
                NiD3DSCM_Vertex* pkVertexConstantMap = 
                    pkPass->GetVertexConstantMap();
                // Pixel shader map
                if (pkPixelConstantMap && 
                    (pkPixelConstantMap->GetEntry("time") ||
                     pkPixelConstantMap->GetEntry("sin_time") ||
                     pkPixelConstantMap->GetEntry("cos_time") ||
                     pkPixelConstantMap->GetEntry("tan_time") ||
                     pkPixelConstantMap->GetEntry("time_sin_cos_tan")))
                {
                    bTimeRequired = true;
                }
                // Vertex shader map
                if (pkVertexConstantMap &&
                    (pkVertexConstantMap->GetEntry("time") ||
                     pkVertexConstantMap->GetEntry("sin_time") ||
                     pkVertexConstantMap->GetEntry("cos_time") ||
                     pkVertexConstantMap->GetEntry("tan_time") ||
                     pkVertexConstantMap->GetEntry("time_sin_cos_tan")))
                {
                    bTimeRequired = true;
                }
            }

            if (bTimeRequired)
                break;
        }
    }

    if (bTimeRequired)
    {
        NiD3DTimeSyncController* pkTimeCtrlr = new NiD3DTimeSyncController();
        assert(pkTimeCtrlr);
        pkTimeCtrlr->SetTarget(pkGeometry);

        // Ensure object will be updated by UpdateSelected.
        NiAVObject* pkObject = pkGeometry;
        while (pkObject != NULL)
        {
            pkObject->SetSelectiveUpdate(true);
            pkObject = (NiAVObject*)(pkObject->GetParent());
        }
    }

    //-----------------------------------------------------------------------
    // Add any missing attributes...

    // Check passes for software vertex processing
    bool bSoftwareVP = false;
    for (unsigned int ui = 0; ui < m_kPasses.GetSize(); ui++)
    {
        pkPass = m_kPasses.GetAt(ui);
        if (pkPass)
        {
            if (pkPass->GetSoftwareVertexProcessing())
            {
                bSoftwareVP = true;
                break;
            }
        }
    }

    if (m_spShaderDecl)
        m_spShaderDecl->SetSoftwareVertexProcessing(bSoftwareVP);

    return NiD3DShader::SetupGeometry(pkGeometry);
}
//---------------------------------------------------------------------------
bool NiBinaryShader::LoadVertexShaderProgram(NiD3DPass& kPass)
{
    const char* pcProgramFileName = kPass.GetVertexShaderProgramFileName();

    // If there is no program to load, it's not a failure.
    // Just return true!
    if (!pcProgramFileName || (strcmp(pcProgramFileName, "") == 0))
        return true;

    char acTrueFileName[_MAX_PATH];
    if (!ResolveVertexShaderFileName(pcProgramFileName, acTrueFileName))
        return false;

    // Construct a shader name from the shader file and entry point
    const char* pcShaderEntryPoint = 
        kPass.GetVertexShaderProgramEntryPoint();
    char acShaderName[_MAX_PATH];
    if (pcShaderEntryPoint != NULL && *pcShaderEntryPoint != '\0')
    {
        assert (strlen(pcProgramFileName) + strlen(pcShaderEntryPoint) + 2 
            < _MAX_PATH);
        sprintf(acShaderName, "%s##%s", pcProgramFileName, 
            pcShaderEntryPoint);
    }
    else
    {
        strcpy(acShaderName, pcProgramFileName);
    }

    // We need to utilize the usage flag here...
    NiD3DVertexShader* pkVS = 
        NiD3DShaderProgramFactory::CreateVertexShaderFromFile(acTrueFileName, 
        acShaderName, pcShaderEntryPoint, 
        kPass.GetVertexShaderProgramShaderTarget(), 
        m_spShaderDecl->GetD3DDeclaration(), 0, 
        kPass.GetSoftwareVertexProcessing());

    if (!pkVS)
        return false;

    kPass.SetVertexShader(pkVS);
    return true;
}
//---------------------------------------------------------------------------
bool NiBinaryShader::LoadPixelShaderProgram(NiD3DPass& kPass)
{
    const char* pcProgramFileName = kPass.GetPixelShaderProgramFileName();

    // If there is no program to load, it's not a failure.
    // Just return true!
    if (!pcProgramFileName || (strcmp(pcProgramFileName, "") == 0))
        return true;

    char acTrueFileName[_MAX_PATH];
    if (!ResolvePixelShaderFileName(pcProgramFileName, acTrueFileName))
        return false;

    // Construct a shader name from the shader file and entry point
    const char* pcShaderEntryPoint = 
        kPass.GetPixelShaderProgramEntryPoint();
    char acShaderName[_MAX_PATH];
    if (pcShaderEntryPoint != NULL && *pcShaderEntryPoint != '\0')
    {
        assert (strlen(pcProgramFileName) + strlen(pcShaderEntryPoint) + 2 
            < _MAX_PATH);
        sprintf(acShaderName, "%s##%s", pcProgramFileName, 
            pcShaderEntryPoint);
    }
    else
    {
        strcpy(acShaderName, pcProgramFileName);
    }

    NiD3DPixelShader* pkPS = 
        NiD3DShaderProgramFactory::CreatePixelShaderFromFile(acTrueFileName, 
        acShaderName, pcShaderEntryPoint, 
        kPass.GetPixelShaderProgramShaderTarget());
    if (!pkPS)
        return false;

    kPass.SetPixelShader(pkPS);
    return true;
}
//---------------------------------------------------------------------------
bool NiBinaryShader::ResolveVertexShaderFileName(const char* pcOriginalName,
    char* pcTrueName)
{
    char acDrive[_MAX_DRIVE];
    char acDir[_MAX_PATH];
    char acFileName[_MAX_PATH];
    char acFileExt[_MAX_EXT];

    NiD3DUtility::GetSplitPath(pcOriginalName, acDrive, acDir, acFileName, 
        acFileExt);

    if (acFileExt[0] == '\0')
    {
#if defined(_XBOX)
        sprintf(pcTrueName, "%s.xvu", acFileName);
#else   //#if defined(_XBOX)
        sprintf(pcTrueName, "%s.vsh", acFileName);
#endif  //#if defined(_XBOX)
    }
    else
    {
        sprintf(pcTrueName, "%s%s", acFileName, acFileExt);
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiBinaryShader::ResolvePixelShaderFileName(const char* pcOriginalName,
    char* pcTrueName)
{
    char acDrive[_MAX_DRIVE];
    char acDir[_MAX_PATH];
    char acFileName[_MAX_PATH];
    char acFileExt[_MAX_EXT];

    NiD3DUtility::GetSplitPath(pcOriginalName, acDrive, acDir, acFileName, 
        acFileExt);

    if (acFileExt[0] == '\0')
    {
#if defined(_XBOX)
        sprintf(pcTrueName, "%s.xpu", acFileName);
#else   //#if defined(_XBOX)
        sprintf(pcTrueName, "%s.psh", acFileName);
#endif  //#if defined(_XBOX)
    }
    else
    {
        sprintf(pcTrueName, "%s%s", acFileName, acFileExt);
    }

    return true;
}
//---------------------------------------------------------------------------
