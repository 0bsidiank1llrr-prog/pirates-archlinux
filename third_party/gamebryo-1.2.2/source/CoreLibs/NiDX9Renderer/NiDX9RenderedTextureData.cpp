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

#include "NiDX9RenderedTextureData.h"
#include "NiDX9Renderer.h"
#include "NiDX9RenderTarget.h"
#include <NiRenderedTexture.h>

//---------------------------------------------------------------------------
NiDX9RenderedTextureData* NiDX9RenderedTextureData::Create(
    NiRenderedTexture* pkTexture, NiDX9Renderer* pkRenderer)
{
    NiDX9RenderedTextureData* pkThis 
        = new NiDX9RenderedTextureData(pkTexture, pkRenderer);

    NiDX9Renderer::TexFormat eFmt = NiDX9Renderer::TEX_DEFAULT;
    NiDX9PixelFormat* pkFmt = pkThis->CreateSurf(pkTexture, eFmt);

    if (!pkFmt)
    {
        delete pkThis;
        return NULL;
    }

    //  Create a depth stencil surface...
    D3DFORMAT eD3DDepthStencilFormat = D3DFMT_UNKNOWN;

    LPDIRECT3DSURFACE9 pkD3DSurface9;
    HRESULT eD3dRet = pkRenderer->GetD3DDevice9()->GetDepthStencilSurface(
        &pkD3DSurface9);
    assert(SUCCEEDED(eD3dRet));

    if (pkD3DSurface9)
    {
        D3DSURFACE_DESC kSurfDesc;

        pkD3DSurface9->GetDesc(&kSurfDesc);
        D3D_POINTER_RELEASE(pkD3DSurface9);

        eD3DDepthStencilFormat = kSurfDesc.Format;
    }
    else
    {
        eD3DDepthStencilFormat = NiDX9Renderer::GetD3DFormat(
            pkRenderer->GetTextureDepthStencil(eFmt));
    }

    //  Need to stick this in the RenderTargetPairs array...
    pkThis->m_pkTarget = NiDX9TextureRenderTarget::Create(
        (LPDIRECT3DTEXTURE9)pkThis->GetD3DTexture(), 
        eD3DDepthStencilFormat, pkRenderer->GetD3DDevice9());

    if (!pkThis->m_pkTarget)
    {
        delete pkThis;
        return NULL;
    }

    pkThis->m_pkTexture->SetRendererData(pkThis);

    return pkThis;
}
//---------------------------------------------------------------------------
NiDX9RenderedTextureData::NiDX9RenderedTextureData(
    NiRenderedTexture* pkTexture, NiDX9Renderer* pkRenderer) : 
    NiDX9TextureData(pkTexture, pkRenderer)
{
    assert(pkTexture && pkRenderer);

    m_pkD3DTexture = 0;

    m_pkTarget = NULL;
}
//---------------------------------------------------------------------------
NiDX9RenderedTextureData::~NiDX9RenderedTextureData()
{
    if (m_pkD3DTexture)
    {
        assert (m_pkRenderer && m_pkRenderer->GetRenderState());
        m_pkRenderer->GetRenderState()->ClearTexture(m_pkD3DTexture);
        D3D_POINTER_RELEASE(m_pkD3DTexture);
        m_pkD3DTexture = 0;
    }

    // make sure we don't delete the current framebuffer
    if (m_pkTarget)
        m_pkRenderer->SetRenderTarget();

    delete m_pkTarget;
    m_pkTarget = NULL;

    m_pkRenderer->RemoveRenderedTextureData((NiRenderedTexture*)m_pkTexture);
}
//---------------------------------------------------------------------------
LPDIRECT3DBASETEXTURE9 NiDX9RenderedTextureData::GetD3DTexture() const
{
    return m_pkD3DTexture;
}
//---------------------------------------------------------------------------
bool NiDX9RenderedTextureData::IsLoaded() const
{
    if (m_pkD3DTexture)
        return true;

    return false;
}
//---------------------------------------------------------------------------
NiDX9PixelFormat* NiDX9RenderedTextureData::CreateSurf(
    const NiRenderedTexture* pkTexture, NiDX9Renderer::TexFormat& eFmt)
{
    if (pkTexture == 0)
        return NULL;

    m_uiWidth = pkTexture->GetWidth();
    m_uiHeight = pkTexture->GetHeight();
    m_uiLevels = 1;

    //  Need a format...
    // Determine the desired pixel format for the buffer - for now, just look
    // at the alpha
    const NiTexture::FormatPrefs kPrefs = pkTexture->GetFormatPreferences();

    NiDX9PixelFormat** ppkDestFmts = m_pkRenderer->GetTextureFormatArray(
        NiDX9Renderer::TEXUSE_RENDERED_TEX);

    // Select format
    eFmt = NiDX9Renderer::TEX_DEFAULT;
    if ((kPrefs.m_eAlphaFmt == NiTexture::FormatPrefs::BINARY) ||
        (kPrefs.m_eAlphaFmt == NiTexture::FormatPrefs::SMOOTH))
    {
        if (kPrefs.m_ePixelLayout == NiTexture::FormatPrefs::HIGH_COLOR_16)
        {
            // Try to get 16-bit if requested.
            if (ppkDestFmts[NiDX9Renderer::TEX_RGB565])
                eFmt = NiDX9Renderer::TEX_RGB565;
            else if (ppkDestFmts[NiDX9Renderer::TEX_RGB555])
                eFmt = NiDX9Renderer::TEX_RGB555;
        }
        if (eFmt == NiDX9Renderer::TEX_DEFAULT)
        {
            if (ppkDestFmts[NiDX9Renderer::TEX_RGBA8888])
                eFmt = NiDX9Renderer::TEX_RGBA8888;
            else if (ppkDestFmts[NiDX9Renderer::TEX_RGBA4444])
                eFmt = NiDX9Renderer::TEX_RGBA4444;
            else if (ppkDestFmts[NiDX9Renderer::TEX_RGBA5551])
                eFmt = NiDX9Renderer::TEX_RGBA5551;
            else if (ppkDestFmts[NiDX9Renderer::TEX_RGB888])
                eFmt = NiDX9Renderer::TEX_RGB888;
            else if (ppkDestFmts[NiDX9Renderer::TEX_RGB565])
                eFmt = NiDX9Renderer::TEX_RGB565;
            else if (ppkDestFmts[NiDX9Renderer::TEX_RGB555])
                eFmt = NiDX9Renderer::TEX_RGB555;
            else 
                return NULL;
        }
    }
    else
    {
        if (kPrefs.m_ePixelLayout == NiTexture::FormatPrefs::HIGH_COLOR_16)
        {
            // Try to get 16-bit if requested.
            if (ppkDestFmts[NiDX9Renderer::TEX_RGB565])
                eFmt = NiDX9Renderer::TEX_RGB565;
            else if (ppkDestFmts[NiDX9Renderer::TEX_RGB555])
                eFmt = NiDX9Renderer::TEX_RGB555;
        }
        if (eFmt == NiDX9Renderer::TEX_DEFAULT)
        {
            if (ppkDestFmts[NiDX9Renderer::TEX_RGB888])
                eFmt = NiDX9Renderer::TEX_RGB888;
            else if (ppkDestFmts[NiDX9Renderer::TEX_RGBA8888])
                eFmt = NiDX9Renderer::TEX_RGBA8888;
            else if (ppkDestFmts[NiDX9Renderer::TEX_RGB565])
                eFmt = NiDX9Renderer::TEX_RGB565;
            else if (ppkDestFmts[NiDX9Renderer::TEX_RGB555])
                eFmt = NiDX9Renderer::TEX_RGB555;
            else if (ppkDestFmts[NiDX9Renderer::TEX_RGBA4444])
                eFmt = NiDX9Renderer::TEX_RGBA4444;
            else if (ppkDestFmts[NiDX9Renderer::TEX_RGBA5551])
                eFmt = NiDX9Renderer::TEX_RGBA5551;
            else 
                return NULL;
        }
    }

    NiDX9PixelFormat* pkFmt = ppkDestFmts[eFmt];

    D3DFORMAT eD3DFmt = pkFmt->GetD3DFormat();

    LPDIRECT3DDEVICE9 pkD3DDevice9 = m_pkRenderer->GetD3DDevice9();

    HRESULT eD3dRet = pkD3DDevice9->CreateTexture(m_uiWidth, m_uiHeight, 1, 
        D3DUSAGE_RENDERTARGET, eD3DFmt, D3DPOOL_DEFAULT,
        &m_pkD3DTexture, NULL);
    
    if (FAILED(eD3dRet))
    {
       NiDX9Renderer::Warning("NiDX9RenderedTextureData::CreateSurf> "
           "Failed CreateImageSurface - %s", 
            NiDX9ErrorString((unsigned int)eD3dRet));
        m_pkD3DTexture = NULL;
        return NULL;
    }
    
    return pkFmt;
}
//---------------------------------------------------------------------------
