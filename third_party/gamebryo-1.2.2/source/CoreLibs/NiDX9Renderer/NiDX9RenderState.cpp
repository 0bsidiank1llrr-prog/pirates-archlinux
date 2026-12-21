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
#include "NiD3DRendererPCH.h"

#include "NiDX9RenderState.h"
#include "NiDX9Renderer.h"
#include "NiDX9ShaderConstantManager.h"

#include <NiMatrix3.h>
#include <NiPoint3.h>
#include <NiColor.h>
#include <NiFogProperty.h>
#include <NiDitherProperty.h>
#include <NiMaterialProperty.h>
#include <NiShadeProperty.h>
#include <NiSpecularProperty.h>
#include <NiTexturingProperty.h>
#include <NiTransform.h>
#include <NiWireframeProperty.h>

// Make sure these are always accurate!!!
// Entries labeled ** depend on device and must be set at runtime
NiD3DRenderState::RenderStateInitialValue
NiD3DRenderState::ms_akInitialRenderStateSettings[] = 
{
    D3DRS_ZENABLE,                      D3DZB_FALSE,        //**
    D3DRS_FILLMODE,                     D3DFILL_SOLID,
    D3DRS_SHADEMODE,                    D3DSHADE_GOURAUD,
    D3DRS_ZWRITEENABLE,                 TRUE,
    D3DRS_ALPHATESTENABLE,              FALSE,
    D3DRS_LASTPIXEL,                    TRUE,
    D3DRS_SRCBLEND,                     D3DBLEND_ONE,
    D3DRS_DESTBLEND,                    D3DBLEND_ZERO,
    D3DRS_CULLMODE,                     D3DCULL_CCW,
    D3DRS_ZFUNC,                        D3DCMP_LESSEQUAL,
    D3DRS_ALPHAREF,                     0x00000000,
    D3DRS_ALPHAFUNC,                    D3DCMP_ALWAYS,
    D3DRS_DITHERENABLE,                 FALSE,
    D3DRS_ALPHABLENDENABLE,             FALSE,
    D3DRS_FOGENABLE,                    FALSE,
    D3DRS_SPECULARENABLE,               FALSE,
    D3DRS_FOGCOLOR,                     0x00000000,
    D3DRS_FOGTABLEMODE,                 D3DFOG_NONE,
    D3DRS_FOGSTART,                     0x00000000,
    D3DRS_FOGEND,                       0x3F800000,
    D3DRS_FOGDENSITY,                   0x3F800000,
    D3DRS_RANGEFOGENABLE,               FALSE,
    D3DRS_STENCILENABLE,                FALSE,
    D3DRS_STENCILFAIL,                  D3DSTENCILOP_KEEP,
    D3DRS_STENCILZFAIL,                 D3DSTENCILOP_KEEP,
    D3DRS_STENCILPASS,                  D3DSTENCILOP_KEEP,
    D3DRS_STENCILFUNC,                  D3DCMP_ALWAYS,
    D3DRS_STENCILREF,                   0,
    D3DRS_STENCILMASK,                  0xFFFFFFFF,
    D3DRS_STENCILWRITEMASK,             0xFFFFFFFF,
    D3DRS_TEXTUREFACTOR,                0xFFFFFFFF,
    D3DRS_WRAP0,                        0,
    D3DRS_WRAP1,                        0,
    D3DRS_WRAP2,                        0,
    D3DRS_WRAP3,                        0,
    D3DRS_WRAP4,                        0,
    D3DRS_WRAP5,                        0,
    D3DRS_WRAP6,                        0,
    D3DRS_WRAP7,                        0,
    D3DRS_CLIPPING,                     TRUE,
    D3DRS_LIGHTING,                     TRUE,
    D3DRS_AMBIENT,                      0x00000000,
    D3DRS_FOGVERTEXMODE,                D3DFOG_NONE,
    D3DRS_COLORVERTEX,                  TRUE,
    D3DRS_LOCALVIEWER,                  TRUE,
    D3DRS_NORMALIZENORMALS,             FALSE,
    D3DRS_DIFFUSEMATERIALSOURCE,        D3DMCS_COLOR1,
    D3DRS_SPECULARMATERIALSOURCE,       D3DMCS_COLOR2,
    D3DRS_AMBIENTMATERIALSOURCE,        D3DMCS_MATERIAL,
    D3DRS_EMISSIVEMATERIALSOURCE,       D3DMCS_MATERIAL,
    D3DRS_VERTEXBLEND,                  D3DVBF_DISABLE,
    D3DRS_CLIPPLANEENABLE,              0,
    D3DRS_POINTSIZE,                    0x3F800000,
    D3DRS_POINTSIZE_MIN,                0x3F800000,
    D3DRS_POINTSPRITEENABLE,            FALSE,
    D3DRS_POINTSCALEENABLE,             FALSE,
    D3DRS_POINTSCALE_A,                 0x3F800000,
    D3DRS_POINTSCALE_B,                 0x00000000,
    D3DRS_POINTSCALE_C,                 0x00000000,
    D3DRS_MULTISAMPLEANTIALIAS,         TRUE,
    D3DRS_MULTISAMPLEMASK,              0xFFFFFFFF,
    D3DRS_PATCHEDGESTYLE,               D3DPATCHEDGE_DISCRETE,
    D3DRS_DEBUGMONITORTOKEN,            D3DDMT_ENABLE,
    D3DRS_POINTSIZE_MAX,                0x42800000,
    D3DRS_INDEXEDVERTEXBLENDENABLE,     FALSE,
    D3DRS_COLORWRITEENABLE,             0x0000000F,
    D3DRS_TWEENFACTOR,                  0x00000000,
    D3DRS_BLENDOP,                      D3DBLENDOP_ADD,
    D3DRS_POSITIONDEGREE,               D3DDEGREE_CUBIC,
    D3DRS_NORMALDEGREE,                 D3DDEGREE_LINEAR,
    D3DRS_SCISSORTESTENABLE,            FALSE,
    D3DRS_SLOPESCALEDEPTHBIAS,          0x00000000,
    D3DRS_ANTIALIASEDLINEENABLE,        FALSE, 
    D3DRS_MINTESSELLATIONLEVEL,         0x3F800000,
    D3DRS_MAXTESSELLATIONLEVEL,         0x3F800000,
    D3DRS_ADAPTIVETESS_X,               0x00000000,
    D3DRS_ADAPTIVETESS_Y,               0x00000000,
    D3DRS_ADAPTIVETESS_Z,               0x3F800000,
    D3DRS_ADAPTIVETESS_W,               0x00000000,
    D3DRS_ENABLEADAPTIVETESSELLATION,   FALSE,
    D3DRS_TWOSIDEDSTENCILMODE,          FALSE,
    D3DRS_CCW_STENCILFAIL,              0x00000001,
    D3DRS_CCW_STENCILZFAIL,             0x00000001,
    D3DRS_CCW_STENCILPASS,              0x00000001,
    D3DRS_CCW_STENCILFUNC,              0x00000008,
    D3DRS_COLORWRITEENABLE1,            0x0000000F,
    D3DRS_COLORWRITEENABLE2,            0x0000000F,
    D3DRS_COLORWRITEENABLE3,            0x0000000F,
    D3DRS_BLENDFACTOR,                  0xFFFFFFFF,
    D3DRS_SRGBWRITEENABLE,              0x00000000,
    D3DRS_DEPTHBIAS,                    0x00000000,
    D3DRS_WRAP8,                        0,
    D3DRS_WRAP9,                        0,
    D3DRS_WRAP10,                       0,
    D3DRS_WRAP11,                       0,
    D3DRS_WRAP12,                       0,
    D3DRS_WRAP13,                       0,
    D3DRS_WRAP14,                       0,
    D3DRS_WRAP15,                       0,
    D3DRS_SEPARATEALPHABLENDENABLE,     FALSE,
    D3DRS_SRCBLENDALPHA,                D3DBLEND_ONE,
    D3DRS_DESTBLENDALPHA,               D3DBLEND_ZERO,
    D3DRS_BLENDOPALPHA,                 D3DBLENDOP_ADD,
    (D3DRENDERSTATETYPE)0xFFFFFFFF,     0xFFFFFFFF
};

// Make sure these are always accurate!!!
// Entries labeled ** depend on stage value and must be set at runtime
NiD3DRenderState::TextureStageStateInitialValue 
NiD3DRenderState::ms_akInitialTextureStageStateSettings[] = 
{
    D3DTSS_COLOROP,                 D3DTOP_MODULATE,    //**
    D3DTSS_COLORARG1,               D3DTA_TEXTURE,
    D3DTSS_COLORARG2,               D3DTA_CURRENT,
    D3DTSS_ALPHAOP,                 D3DTOP_SELECTARG1,  //**
    D3DTSS_ALPHAARG1,               D3DTA_TEXTURE,
    D3DTSS_ALPHAARG2,               D3DTA_CURRENT,
    D3DTSS_BUMPENVMAT00,            0x00000000,
    D3DTSS_BUMPENVMAT01,            0x00000000,
    D3DTSS_BUMPENVMAT10,            0x00000000,
    D3DTSS_BUMPENVMAT11,            0x00000000,
    D3DTSS_TEXCOORDINDEX,           0,                  //**
    D3DTSS_BUMPENVLSCALE,           0x00000000,
    D3DTSS_BUMPENVLOFFSET,          0x00000000,
    D3DTSS_TEXTURETRANSFORMFLAGS,   D3DTTFF_DISABLE,
    D3DTSS_COLORARG0,               D3DTA_CURRENT,
    D3DTSS_ALPHAARG0,               D3DTA_CURRENT,
    D3DTSS_RESULTARG,               D3DTA_CURRENT,
    D3DTSS_RESULTARG,               D3DTA_CURRENT,
    //
    (D3DTEXTURESTAGESTATETYPE)0xFFFFFFFF, 0xFFFFFFFF
};

// Sampler States
// Mappings
unsigned int NiD3DRenderState::ms_auiSamplesStateMappings[
    NiD3DRenderState::NISAMP_TOTAL_COUNT] = 
{
    D3DSAMP_ADDRESSU,       //NISAMP_ADDRESSU,
    D3DSAMP_ADDRESSV,       //NISAMP_ADDRESSV,
    D3DSAMP_ADDRESSW,       //NISAMP_ADDRESSW,
    D3DSAMP_BORDERCOLOR,    //NISAMP_BORDERCOLOR,
    D3DSAMP_MAGFILTER,      //NISAMP_MAGFILTER,
    D3DSAMP_MINFILTER,      //NISAMP_MINFILTER,
    D3DSAMP_MIPFILTER,      //NISAMP_MIPFILTER,
    D3DSAMP_MIPMAPLODBIAS,  //NISAMP_MIPMAPLODBIAS,
    D3DSAMP_MAXMIPLEVEL,    //NISAMP_MAXMIPLEVEL,
    D3DSAMP_MAXANISOTROPY,  //NISAMP_MAXANISOTROPY,
    D3DSAMP_SRGBTEXTURE,    //NISAMP_SRGBTEXTURE,
    D3DSAMP_ELEMENTINDEX,   //NISAMP_ELEMENTINDEX,
    D3DSAMP_DMAPOFFSET,     //NISAMP_DMAPOFFSET,
    0xFFFFFFFF,             //NISAMP_ALPHAKILL,
    0xFFFFFFFF,             //NISAMP_COLORKEYOP,
    0xFFFFFFFF,             //NISAMP_COLORSIGN,
    0xFFFFFFFF              //NISAMP_COLORKEYCOLOR,
};

unsigned int NiDX9RenderState::ms_auiSamplesStatesRevMappings[14] =
{
    0xFFFFFFFF,             //---
    NISAMP_ADDRESSU,        //D3DSAMP_ADDRESSU = 1,
    NISAMP_ADDRESSV,        //D3DSAMP_ADDRESSV = 2,
    NISAMP_ADDRESSW,        //D3DSAMP_ADDRESSW = 3,
    NISAMP_BORDERCOLOR,     //D3DSAMP_BORDERCOLOR = 4,
    NISAMP_MAGFILTER,       //D3DSAMP_MAGFILTER = 5,
    NISAMP_MINFILTER,       //D3DSAMP_MINFILTER = 6,
    NISAMP_MIPFILTER,       //D3DSAMP_MIPFILTER = 7,
    NISAMP_MIPMAPLODBIAS,   //D3DSAMP_MIPMAPLODBIAS = 8,
    NISAMP_MAXMIPLEVEL,     //D3DSAMP_MAXMIPLEVEL = 9,
    NISAMP_MAXANISOTROPY,   //D3DSAMP_MAXANISOTROPY = 10,
    NISAMP_SRGBTEXTURE,     //D3DSAMP_SRGBTEXTURE = 11,
    NISAMP_ELEMENTINDEX,    //D3DSAMP_ELEMENTINDEX = 12,
    NISAMP_DMAPOFFSET,      //D3DSAMP_DMAPOFFSET = 13,
};

NiD3DRenderState::SamplerStateInitialValue 
NiD3DRenderState::ms_akInitialSamplerStateSettings[] = 
{
//    NISAMP_INVALID,
    NISAMP_ADDRESSU,                D3DTADDRESS_WRAP, 
    NISAMP_ADDRESSV,                D3DTADDRESS_WRAP, 
    NISAMP_ADDRESSW,                D3DTADDRESS_WRAP, 
    NISAMP_BORDERCOLOR,             0x00000000, 
    NISAMP_MAGFILTER,               D3DTEXF_POINT, 
    NISAMP_MINFILTER,               D3DTEXF_POINT, 
    NISAMP_MIPFILTER,               D3DTEXF_NONE, 
    NISAMP_MIPMAPLODBIAS,           0, 
    NISAMP_MAXMIPLEVEL,             0,  
    NISAMP_MAXANISOTROPY,           1, 
    NISAMP_SRGBTEXTURE,             0, 
    NISAMP_ELEMENTINDEX,            0, 
    NISAMP_DMAPOFFSET,              256, 
    // 
    (NiD3DRenderState::NiD3DSamplerState)0xFFFFFFFF, 0xFFFFFFFF
};

//---------------------------------------------------------------------------
NiDX9RenderState::NiDX9RenderState(NiD3DRenderer* pkRenderer, 
    const D3DCAPS9& kD3DCaps9) :
    NiD3DRenderState(pkRenderer),
    m_bUsingSoftwareVP(false)
{
    memcpy((void*)&m_kD3DCaps9, (const void*)&kD3DCaps9, 
        sizeof(m_kD3DCaps9));
}
//---------------------------------------------------------------------------
NiDX9RenderState::~NiDX9RenderState()
{
}
//---------------------------------------------------------------------------
NiDX9RenderState* NiDX9RenderState::Create(NiD3DRenderer* pkRenderer, 
    const D3DCAPS9& kD3DCaps9, bool bHW, bool bZBuffer, bool bDefaultWBuffer,
    bool bStencil)
{
    NiDX9RenderState* pkRS = new NiDX9RenderState(pkRenderer, kD3DCaps9);
    assert(pkRS);

    if (bHW)
        pkRS->SetFlag(CAPS_HW);
    pkRS->ReadRenderStateCaps();

    // Initial render state values
    for (unsigned int i = 0; i < NI_MAX_RENDER_STATES; i++)
    {
        if (ms_akInitialRenderStateSettings[i].m_eType == 
            (D3DRENDERSTATETYPE)0xFFFFFFFF)
        {
            break;
        }
        else if (ms_akInitialRenderStateSettings[i].m_eType == D3DRS_ZENABLE)
        {
            ms_akInitialRenderStateSettings[i].m_uiValue = 
                (bZBuffer ? D3DZB_TRUE : D3DZB_FALSE);
        }
    }

    if (bStencil)
    {
        pkRS->SetFlag(CAPS_STENCIL);
        // We need to lookup the ZEnable initial render state
        NiD3DRenderState::RenderStateInitialValue* pkInitValue;

        int iIndex = 0;
        pkInitValue = 
            &NiD3DRenderState::ms_akInitialRenderStateSettings[iIndex];
        while (pkInitValue->m_eType != D3DRS_ZENABLE)
        {
            iIndex++;
            pkInitValue = 
                &NiD3DRenderState::ms_akInitialRenderStateSettings[iIndex];
        }
        pkInitValue->m_uiValue = D3DZB_TRUE;
    }

    if (bZBuffer)
        pkRS->SetFlag(CAPS_ZBUFFER);

    pkRS->m_bDefaultWBuffer = bDefaultWBuffer;

    pkRS->m_spShaderConstantManager = 
        NiDX9ShaderConstantManager::Create(pkRenderer, kD3DCaps9);

    return pkRS;
}
//---------------------------------------------------------------------------
void NiDX9RenderState::PurgeMaterial(NiMaterialProperty* pkMaterial)
{
    m_kMaterials.PurgeMaterial(pkMaterial);
}
//---------------------------------------------------------------------------
void NiDX9RenderState::InitShaderState()
{
    m_bDeclaration = false;
    m_uiCurrentFVF = 0;
    m_uiPreviousFVF = 1;
    m_hCurrentVertexDeclaration = (NiD3DVertexDeclaration)0;
    m_hPreviousVertexDeclaration = (NiD3DVertexDeclaration)1;

    NiD3DRenderState::InitShaderState();
}
//---------------------------------------------------------------------------
void NiDX9RenderState::SaveShaderState()
{
    m_uiPreviousFVF = m_uiCurrentFVF;
    m_hPreviousVertexDeclaration = m_hCurrentVertexDeclaration;
}
//---------------------------------------------------------------------------
void NiDX9RenderState::RestoreShaderState()
{
    RestoreFVF();
    RestoreDeclaration();
}
//---------------------------------------------------------------------------
void NiDX9RenderState::SetSoftwareVertexProcessing(bool bSoftwareVP)
{
    if (bSoftwareVP == m_bUsingSoftwareVP || 
        !m_pkD3DRenderer->GetSWVertexSwitchable())
    {
        return;
    }

    m_bUsingSoftwareVP = bSoftwareVP;

    m_pkD3DDevice->SetSoftwareVertexProcessing(bSoftwareVP);

    // This clears the current vertex shader on the device.
    ClearVertexShader(m_hCurrentVertexShader);
}
//---------------------------------------------------------------------------
bool NiDX9RenderState::GetSoftwareVertexProcessing() const
{
    return m_bUsingSoftwareVP;
}
//---------------------------------------------------------------------------
void NiDX9RenderState::InitRenderModes()
{
    InitRenderState();
    InitShaderState();
    InitTextureStageState();
    InitTextures();

    m_kMaterials.Initialize();

    SetRenderState(D3DRS_CULLMODE, D3DCULL_CW);
    SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID);
    SetRenderState(D3DRS_SHADEMODE, D3DSHADE_GOURAUD);
    SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
    SetRenderState(D3DRS_SRCBLEND, 
        m_auiAlphaMapping[NiAlphaProperty::ALPHA_SRCALPHA]);
    SetRenderState(D3DRS_DESTBLEND, 
        m_auiAlphaMapping[NiAlphaProperty::ALPHA_INVSRCALPHA]);
    SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
    SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_ALWAYS);
    SetRenderState(D3DRS_ALPHAREF, 0);
    SetRenderState(D3DRS_ZFUNC, D3DCMP_ALWAYS);
    SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
    SetRenderState(D3DRS_DITHERENABLE, FALSE);
    SetRenderState(D3DRS_SPECULARENABLE, FALSE);
    SetRenderState(D3DRS_FOGENABLE, FALSE);
    SetRenderState(D3DRS_FOGTABLEMODE, IsFlag(CAPS_TABLE_FOG) ? 
        D3DFOG_LINEAR : D3DFOG_NONE);
    SetRenderState(D3DRS_FOGVERTEXMODE, D3DFOG_LINEAR);
    SetRenderState(D3DRS_RANGEFOGENABLE, FALSE);
    SetRenderState(D3DRS_FOGCOLOR, 0);
    SetRenderState(D3DRS_NORMALIZENORMALS, TRUE);
    SetRenderState(D3DRS_ZENABLE, m_bDefaultWBuffer && IsFlag(CAPS_WBUFFER) ? 
        D3DZB_USEW : D3DZB_TRUE);
    SetRenderState(D3DRS_COLORVERTEX, TRUE);

    m_kCurrentFogColor = NiColor::BLACK;
    m_uiCurrentFogColor = D3DCOLOR_XRGB(
        (unsigned char)(255.0f*m_kCurrentFogColor.r),
        (unsigned char)(255.0f*m_kCurrentFogColor.g),
        (unsigned char)(255.0f*m_kCurrentFogColor.b));
}
//---------------------------------------------------------------------------
void NiDX9RenderState::ReadRenderStateCaps()
{
    //  Again, for DX9, these will be knowns...
    if ((m_kD3DCaps9.RasterCaps & D3DPRASTERCAPS_FOGTABLE) &&
        (m_kD3DCaps9.RasterCaps & D3DPRASTERCAPS_WFOG))
    {
        SetFlag(CAPS_TABLE_FOG);
    }
    else
    {
        ClearFlag(CAPS_TABLE_FOG);
    }

    // now, test the alpha blending caps for blend modes
    // Note, we still won't work correctly on the old Permedia cards,
    // which cannot support some _combinations_ of supported modes
    // we would have to read the framebuffer to test this.
    m_uiSrcAlphaCaps = m_uiDestAlphaCaps = 0;

    for(unsigned int i = 0; i < NiAlphaProperty::ALPHA_MAX_MODES; i++)
    {
        if (m_auiAlphaMapping[i] & m_kD3DCaps9.SrcBlendCaps)
            m_uiSrcAlphaCaps |= (1<<i);
        if (m_auiAlphaMapping[i] & m_kD3DCaps9.DestBlendCaps)
            m_uiDestAlphaCaps |= (1<<i);
    }

    if (m_kD3DCaps9.TextureAddressCaps & D3DPTADDRESSCAPS_INDEPENDENTUV)
    {
        SetFlag(CAPS_IND_UV_WRAP);
    }
    else
    {
        ClearFlag(CAPS_IND_UV_WRAP);
    }

    if (m_kD3DCaps9.RasterCaps & D3DPRASTERCAPS_WBUFFER)
        SetFlag(CAPS_WBUFFER);
    else
        ClearFlag(CAPS_WBUFFER);

    m_bUsingSoftwareVP = m_pkD3DRenderer->GetSWVertexCapable() && 
        !m_pkD3DRenderer->GetSWVertexSwitchable();
}
//---------------------------------------------------------------------------
unsigned int NiDX9RenderState::GetZBias()
{
    return GetRenderState(D3DRS_DEPTHBIAS);
}
//---------------------------------------------------------------------------
void NiDX9RenderState::SetZBias(unsigned int uiZBias)
{
    SetRenderState(D3DRS_DEPTHBIAS, uiZBias);
}
//---------------------------------------------------------------------------
