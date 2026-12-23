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

#include "NiDX9PixelFormat.h"
#include "NiDX9Renderer.h"
#include "NiDX9RenderTarget.h"
#include "NiDX9SystemDesc.h"

LPDIRECT3DSURFACE9 NiDX9RenderTarget::ms_apkCurrentRenderTarget[4] = 
{
    NULL,
    NULL,
    NULL,
    NULL
};
LPDIRECT3DSURFACE9 NiDX9RenderTarget::ms_pkCurrentDepthStencil = NULL;
unsigned int NiDX9RenderTarget::ms_uiNumRenderTargets = 0;
bool NiDX9RenderTarget::ms_bIndependentBitDepths = false;

//---------------------------------------------------------------------------
NiDX9RenderTarget::~NiDX9RenderTarget()
{
    ReleaseRTReferences();
}
//---------------------------------------------------------------------------
NiDX9RenderTarget::NiDX9RenderTarget()
{
    m_uiWidth = 0;
    m_uiHeight = 0;
    m_pkRenderTarget = NULL;
    m_pkDepthStencil = NULL;

    m_pkRenderImagePixFmt = NULL;
}
//---------------------------------------------------------------------------
bool NiDX9RenderTarget::SetRenderTarget(LPDIRECT3DDEVICE9 pkD3DDevice9,
    unsigned int uiTarget)
{
    if (IsValid())
    {
        HRESULT eResult = S_OK;

        if (uiTarget > ms_uiNumRenderTargets)
            return false;

        // Set render target
        if (m_pkRenderTarget != ms_apkCurrentRenderTarget[uiTarget])
        {
            // Check compatibility
            if (uiTarget == 0)
            {
                // Check against all other render targets
                if ((CheckMRTCompatibility(1) == false) ||
                    (CheckMRTCompatibility(2) == false) ||
                    (CheckMRTCompatibility(3) == false))
                {
                    return false;
                }
            }
            else
            {
                // Check against base render targets
                if (CheckMRTCompatibility(0) == false)
                {
                    return false;
                }
            }

            // Go ahead and set the render target
            eResult = pkD3DDevice9->SetRenderTarget(uiTarget, 
                m_pkRenderTarget);
            if (FAILED(eResult))
                return false;
            ms_apkCurrentRenderTarget[uiTarget] = m_pkRenderTarget;
        }

        // Set depth stencil if first render target
        if (uiTarget == 0 && m_pkDepthStencil != ms_pkCurrentDepthStencil)
        {
            eResult = pkD3DDevice9->SetDepthStencilSurface(m_pkDepthStencil);
            if (FAILED(eResult))
            {
                // Restore render target or no?
                return false;
            }
            ms_pkCurrentDepthStencil = m_pkDepthStencil;
        }
        return true;
    }
    else
    {
        return false;
    }
}
//---------------------------------------------------------------------------
void NiDX9RenderTarget::ClearRenderTarget(
    LPDIRECT3DDEVICE9 pkD3DDevice9, unsigned int uiTarget)
{
    if (uiTarget != 0 && ms_apkCurrentRenderTarget[uiTarget])
    {
        pkD3DDevice9->SetRenderTarget(uiTarget, NULL);
        ms_apkCurrentRenderTarget[uiTarget] = NULL;
    }
}
//---------------------------------------------------------------------------
void NiDX9RenderTarget::ReleaseReferences()
{
    ReleaseRTReferences();
}
//---------------------------------------------------------------------------
void NiDX9RenderTarget::ReleaseRTReferences()
{
    if (m_pkDepthStencil)
    {
        D3D_POINTER_RELEASE(m_pkDepthStencil);
        m_pkDepthStencil = 0;
    }
    if (m_pkRenderTarget)
    {
        D3D_POINTER_RELEASE(m_pkRenderTarget);
        m_pkRenderTarget = 0;
    }

    delete m_pkRenderImagePixFmt;
    m_pkRenderImagePixFmt = 0;
}
//---------------------------------------------------------------------------
bool NiDX9RenderTarget::CheckMRTCompatibility(unsigned int uiCompareTarget)
    const
{
    LPDIRECT3DSURFACE9 pkCompare = 
        ms_apkCurrentRenderTarget[uiCompareTarget];
    if (pkCompare == NULL)
        return true;

    D3DSURFACE_DESC kDesc;
    HRESULT hr = pkCompare->GetDesc(&kDesc);
    if (FAILED(hr))
        return false;

    // Antialiasing not supported
    if (kDesc.MultiSampleType != D3DMULTISAMPLE_NONE)
        return false;

    // Render target must be same width and height
    if (m_uiWidth != kDesc.Width || m_uiHeight != kDesc.Height)
    {
        return false;
    }

    // Render target may need to be the same texture format, or
    // possibly a format with the same bit depth
    if (!ms_bIndependentBitDepths)
    {
        unsigned char ucCompareBitDepth = 
            NiDX9Renderer::GetD3DFormatSize(kDesc.Format);

        unsigned char ucBufferBitDepth = 
            m_pkRenderImagePixFmt->GetBitsPerPixel();

        if (ucCompareBitDepth != ucBufferBitDepth)
            return false;
    }

    return true;
}
//---------------------------------------------------------------------------
NiDX9SwapChainRenderTarget::NiDX9SwapChainRenderTarget()
{
    m_pkSwapChain = NULL;
}
//---------------------------------------------------------------------------
NiDX9SwapChainRenderTarget::~NiDX9SwapChainRenderTarget()
{
    ReleaseSCRTReferences();
}
//---------------------------------------------------------------------------
NiDX9SwapChainRenderTarget* NiDX9SwapChainRenderTarget::Create(
    LPDIRECT3DDEVICE9 pkD3DDevice9, 
    const D3DPRESENT_PARAMETERS& kD3DPresentParams)
{
    NiDX9SwapChainRenderTarget* pkThis = new NiDX9SwapChainRenderTarget;

    memcpy(&pkThis->m_kD3DPresentParams, &kD3DPresentParams, 
        sizeof(kD3DPresentParams));

    if (pkD3DDevice9->CreateAdditionalSwapChain(
        &pkThis->m_kD3DPresentParams, &pkThis->m_pkSwapChain))
    {
        delete pkThis;
        return NULL;
    }

    pkThis->m_pkRenderTarget = NULL;

    //  Grab the render target and depth-stencil target
    HRESULT eD3DRet = pkThis->m_pkSwapChain->GetBackBuffer(0, 
        D3DBACKBUFFER_TYPE_MONO, &pkThis->m_pkRenderTarget);

    if (FAILED(eD3DRet))
    {
        delete pkThis;
        return NULL;
    }

    //  Get the surface desc...
    D3DSURFACE_DESC kSurfDesc;
    eD3DRet = pkThis->m_pkRenderTarget->GetDesc(&kSurfDesc);
    if (FAILED(eD3DRet))
    {
        delete pkThis;
        return NULL;
    }

    pkThis->m_pkRenderImagePixFmt =
        new NiDX9PixelFormat(kSurfDesc.Format);

    NiDX9Renderer::Message(
        "NiDX9Renderer::Create> Using %s backbuffer format\n",
        NiDX9SystemDesc::GetD3D9FormatString(kSurfDesc.Format));

    pkThis->m_uiWidth = kSurfDesc.Width;
    pkThis->m_uiHeight = kSurfDesc.Height;

    LPDIRECT3DSURFACE9 pkDepthStencil = NULL;
    if (!pkD3DDevice9->CreateDepthStencilSurface(kSurfDesc.Width, 
        kSurfDesc.Height, 
        pkThis->m_kD3DPresentParams.AutoDepthStencilFormat,
        pkThis->m_kD3DPresentParams.MultiSampleType, 
        pkThis->m_kD3DPresentParams.MultiSampleQuality, 
        ((pkThis->m_kD3DPresentParams.Flags | 
        D3DPRESENTFLAG_DISCARD_DEPTHSTENCIL) != 0),
        &pkDepthStencil, NULL))
    {
        pkThis->m_pkDepthStencil = pkDepthStencil;
    }
    else
    {
        // could not create depth stencil - leave as NULL
        pkThis->m_pkDepthStencil = NULL;
    }

    NiDX9Renderer::Message(
        "NiDX9Renderer::Create> Using %s depth/stencil format\n",
        NiDX9SystemDesc::GetD3D9FormatString(
        pkThis->m_kD3DPresentParams.AutoDepthStencilFormat));

    return pkThis;
}
//---------------------------------------------------------------------------
bool NiDX9SwapChainRenderTarget::Swap()
{
    HRESULT eResult = m_pkSwapChain->Present(NULL, NULL, NULL, NULL, 0);
    return SUCCEEDED(eResult);
}
//---------------------------------------------------------------------------
bool NiDX9SwapChainRenderTarget::Shutdown()
{
    ReleaseReferences();

    return true;
}
//---------------------------------------------------------------------------
bool NiDX9SwapChainRenderTarget::Recreate(LPDIRECT3DDEVICE9 pkD3DDevice9)
{
    if (IsValid())
        Shutdown();

    ms_apkCurrentRenderTarget[0] = NULL;
    ms_pkCurrentDepthStencil = NULL;

    m_pkSwapChain = NULL;
    m_pkRenderTarget = NULL;
    m_pkDepthStencil = NULL;
    m_uiWidth = 0;
    m_uiHeight = 0;
    if (!pkD3DDevice9->CreateAdditionalSwapChain(
        &m_kD3DPresentParams, &m_pkSwapChain))
    {
        //  Grab the render target and depth-stencil target
        HRESULT eD3DRet = m_pkSwapChain->GetBackBuffer(0, 
            D3DBACKBUFFER_TYPE_MONO, &m_pkRenderTarget);

        //  Get the surface desc...
        D3DSURFACE_DESC kSurfDesc;
        if (m_pkRenderTarget->GetDesc(&kSurfDesc) == 0)
        {
            m_pkRenderImagePixFmt = new NiDX9PixelFormat(kSurfDesc.Format);

            NiDX9Renderer::Message(
                "NiDX9Renderer::Recreate> Using %s backbuffer format\n",
                NiDX9SystemDesc::GetD3D9FormatString(kSurfDesc.Format));
        }
        else
        {
            D3D_POINTER_RELEASE(m_pkRenderTarget);
            m_pkRenderTarget = 0;

            D3D_POINTER_RELEASE(m_pkSwapChain);
            m_pkSwapChain = 0;

            return false;
        }

        pkD3DDevice9->CreateDepthStencilSurface(kSurfDesc.Width, 
            kSurfDesc.Height, 
            m_kD3DPresentParams.AutoDepthStencilFormat,
            m_kD3DPresentParams.MultiSampleType, 
            m_kD3DPresentParams.MultiSampleQuality, 
            ((m_kD3DPresentParams.Flags | 
            D3DPRESENTFLAG_DISCARD_DEPTHSTENCIL) != 0), 
            &m_pkDepthStencil, NULL);

        NiDX9Renderer::Message(
            "NiDX9Renderer::Recreate> Using %s depth/stencil format\n",
            NiDX9SystemDesc::GetD3D9FormatString(
            m_kD3DPresentParams.AutoDepthStencilFormat));

        m_uiWidth = kSurfDesc.Width;
        m_uiHeight = kSurfDesc.Height;
    }
    else
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void NiDX9SwapChainRenderTarget::ReleaseReferences()
{
    NiDX9OnscreenRenderTarget::ReleaseReferences();
    ReleaseSCRTReferences();
}
//---------------------------------------------------------------------------
void NiDX9SwapChainRenderTarget::ReleaseSCRTReferences()
{
    if (m_pkSwapChain)
    {
        D3D_POINTER_RELEASE(m_pkSwapChain);
        m_pkSwapChain = 0;
    }
}
//---------------------------------------------------------------------------
NiDX9TextureRenderTarget::~NiDX9TextureRenderTarget()
{
    ReleaseTRTReferences();
}
//---------------------------------------------------------------------------
NiDX9TextureRenderTarget::NiDX9TextureRenderTarget()
{
    m_pkRenderTexture = NULL;
}
//---------------------------------------------------------------------------
NiDX9TextureRenderTarget* NiDX9TextureRenderTarget::Create(
    LPDIRECT3DTEXTURE9 pkD3DTexture, D3DFORMAT eD3DDepthStencilFormat, 
    LPDIRECT3DDEVICE9 pkD3DDevice9)
{
    NiDX9TextureRenderTarget* pkThis = new NiDX9TextureRenderTarget;

    assert(pkD3DTexture);
    pkThis->m_pkRenderTexture = pkD3DTexture;
    D3D_POINTER_REFERENCE(pkThis->m_pkRenderTexture);

    HRESULT eD3dRet = pkD3DTexture->GetSurfaceLevel(0, 
        &pkThis->m_pkRenderTarget);
    if (FAILED(eD3dRet))
    {
        NiDX9Renderer::Warning(
            "NiDX9TextureRenderTarget::Create> FAILED"
            "- GetSurfaceLevel - %s", 
            NiDX9ErrorString((unsigned int)eD3dRet));

        delete pkThis;

        return NULL;
    }

    D3DSURFACE_DESC kSurfDesc;
    eD3dRet = pkThis->m_pkRenderTarget->GetDesc(&kSurfDesc);
    if (FAILED(eD3dRet))
    {
        delete pkThis;

        return NULL;
    }

    pkThis->m_pkRenderImagePixFmt 
        = new NiDX9PixelFormat(kSurfDesc.Format);
    pkThis->m_uiWidth = kSurfDesc.Width;
    pkThis->m_uiHeight = kSurfDesc.Height;

    // Do not fail if this cannot create a depth buffer
    eD3dRet = pkD3DDevice9->CreateDepthStencilSurface(
        kSurfDesc.Width, kSurfDesc.Height, eD3DDepthStencilFormat, 
        D3DMULTISAMPLE_NONE, 0, true, &pkThis->m_pkDepthStencil, NULL);

    return pkThis;
}
//---------------------------------------------------------------------------
NiDX9TextureRenderTarget* NiDX9TextureRenderTarget::Create(
    LPDIRECT3DTEXTURE9 pkD3DTexture, LPDIRECT3DSURFACE9 pkD3DDepthStencil)
{
    NiDX9TextureRenderTarget* pkThis = new NiDX9TextureRenderTarget;

    assert(pkD3DTexture);
    pkThis->m_pkRenderTexture = pkD3DTexture;
    D3D_POINTER_REFERENCE(pkThis->m_pkRenderTexture);

    HRESULT eD3dRet = pkD3DTexture->GetSurfaceLevel(0, 
        &pkThis->m_pkRenderTarget);
    if (FAILED(eD3dRet))
    {
        NiDX9Renderer::Warning(
            "NiDX9TextureRenderTarget::Create> FAILED"
            "- GetSurfaceLevel - %s", 
            NiDX9ErrorString((unsigned int)eD3dRet));

        delete pkThis;

        return NULL;
    }

    D3DSURFACE_DESC kSurfDesc;
    eD3dRet = pkThis->m_pkRenderTarget->GetDesc(&kSurfDesc);
    if (FAILED(eD3dRet))
    {
        delete pkThis;

        return NULL;
    }

    D3DFORMAT eRenderFormat = kSurfDesc.Format;
    pkThis->m_pkRenderImagePixFmt = new NiDX9PixelFormat(eRenderFormat);
    pkThis->m_uiWidth = kSurfDesc.Width;
    pkThis->m_uiHeight = kSurfDesc.Height;

    // Check validity of DS surface
    if (pkD3DDepthStencil == NULL)
        return pkThis;

    eD3dRet = pkD3DDepthStencil->GetDesc(&kSurfDesc);
    if (FAILED(eD3dRet))
    {
        delete pkThis;

        return NULL;
    }

    assert (NiIsKindOf(NiDX9Renderer, NiRenderer::GetRenderer()));
    NiDX9Renderer* pkRenderer = (NiDX9Renderer*)NiRenderer::GetRenderer();

    const NiDX9DeviceDesc* pkDeviceDesc = pkRenderer->GetDeviceDesc();
    D3DPRESENT_PARAMETERS* pkParams = pkRenderer->GetPresentParams();
    const NiDX9DeviceDesc::DisplayFormatInfo* pkDFI = 
        pkDeviceDesc->GetFormatInfo(pkParams->BackBufferFormat);

    // Do not fail if depth buffer is not valid
    if (pkDFI->IsDepthStencilValid(pkParams->Windowed == TRUE, 
        eRenderFormat, kSurfDesc.Format) &&
        kSurfDesc.Width >= pkThis->m_uiWidth &&
        kSurfDesc.Height >= pkThis->m_uiHeight)
    {
        pkThis->m_pkDepthStencil = pkD3DDepthStencil;
        D3D_POINTER_REFERENCE(pkThis->m_pkDepthStencil);
    }

    return pkThis;
}
//---------------------------------------------------------------------------
NiDX9TextureRenderTarget* NiDX9TextureRenderTarget::CreateCubeFace(
    LPDIRECT3DCUBETEXTURE9 pkD3DCubeTexture, D3DCUBEMAP_FACES eFace, 
    NiDX9TextureRenderTarget* pkExistingFace, LPDIRECT3DDEVICE9 pkD3DDevice9)
{
    //  Need to stick this in the RenderTargetPairs array...
    NiDX9TextureRenderTarget* pkThis = new NiDX9TextureRenderTarget;

    assert(pkD3DCubeTexture);

    pkThis->m_pkRenderTexture = pkD3DCubeTexture;
    D3D_POINTER_REFERENCE(pkThis->m_pkRenderTexture);

    //  Fetch the surface...
    HRESULT eD3dRet = ((LPDIRECT3DCUBETEXTURE9)(pkThis->m_pkRenderTexture))
        ->GetCubeMapSurface((D3DCUBEMAP_FACES)eFace, 0, 
        &pkThis->m_pkRenderTarget);
    
    if (FAILED(eD3dRet))
    {
        NiDX9Renderer::Warning(
            "NiDX9Renderer::CreateRenderedTextureRendererData> FAILED"
            "- GetSurfaceLevel - %s", 
            NiDX9ErrorString((unsigned int)eD3dRet));
        pkThis->m_pkRenderTarget = 0;

        delete pkThis;

        return NULL;
    }

    D3DSURFACE_DESC kSurfDesc;
    eD3dRet = pkThis->m_pkRenderTarget->GetDesc(&kSurfDesc);
    if (FAILED(eD3dRet))
    {
        delete pkThis;

        return NULL;
    }

    pkThis->m_uiWidth = kSurfDesc.Width;
    pkThis->m_uiHeight = kSurfDesc.Height;
    pkThis->m_pkRenderImagePixFmt 
        = new NiDX9PixelFormat(kSurfDesc.Format);

    LPDIRECT3DSURFACE9 pkDepthStencil = NULL;
    if (pkExistingFace)
        pkDepthStencil = pkExistingFace->m_pkDepthStencil;

    if (pkDepthStencil)
    {
        pkThis->m_pkDepthStencil = pkDepthStencil;
        D3D_POINTER_REFERENCE(pkThis->m_pkDepthStencil);
    }
    else
    {
        // TODO - Check this!!!!
        // Note: both D24S8 and D24X8 surfaces give problems with
        // depth buffer clears on cube maps smaller than 128x128 on
        // the GeForce3 (1070 drivers, reported to nVidia), so
        // for now we are using D16 to avoid this issue.

        //  Create a depth stencil surface...
        HRESULT eD3dRet = 
            pkD3DDevice9->CreateDepthStencilSurface(
            pkThis->m_uiWidth, pkThis->m_uiHeight, 
            D3DFMT_D16, D3DMULTISAMPLE_NONE, 0, true, 
            &pkThis->m_pkDepthStencil, NULL);
    }

    return pkThis;
}
//---------------------------------------------------------------------------
NiDX9TextureRenderTarget* NiDX9TextureRenderTarget::CreateCubeFace(
    LPDIRECT3DCUBETEXTURE9 pkD3DCubeTexture, D3DCUBEMAP_FACES eFace, 
    NiDX9TextureRenderTarget* pkExistingFace, 
    LPDIRECT3DSURFACE9 pkD3DDepthStencil)
{
    //  Need to stick this in the RenderTargetPairs array...
    NiDX9TextureRenderTarget* pkThis = new NiDX9TextureRenderTarget;

    assert(pkD3DCubeTexture);

    pkThis->m_pkRenderTexture = pkD3DCubeTexture;
    D3D_POINTER_REFERENCE(pkThis->m_pkRenderTexture);

    //  Fetch the surface...
    HRESULT eD3dRet = ((LPDIRECT3DCUBETEXTURE9)(pkThis->m_pkRenderTexture))
        ->GetCubeMapSurface((D3DCUBEMAP_FACES)eFace, 0, 
        &pkThis->m_pkRenderTarget);
    
    if (FAILED(eD3dRet))
    {
        NiDX9Renderer::Warning(
            "NiDX9Renderer::CreateRenderedTextureRendererData> FAILED"
            "- GetSurfaceLevel - %s", 
            NiDX9ErrorString((unsigned int)eD3dRet));
        pkThis->m_pkRenderTarget = 0;

        delete pkThis;

        return NULL;
    }

    D3DSURFACE_DESC kSurfDesc;
    eD3dRet = pkThis->m_pkRenderTarget->GetDesc(&kSurfDesc);
    if (FAILED(eD3dRet))
    {
        delete pkThis;

        return NULL;
    }

    D3DFORMAT eRenderFormat = kSurfDesc.Format;
    pkThis->m_pkRenderImagePixFmt = new NiDX9PixelFormat(eRenderFormat);
    pkThis->m_uiWidth = kSurfDesc.Width;
    pkThis->m_uiHeight = kSurfDesc.Height;

    if (pkExistingFace)
    {
        pkD3DDepthStencil = pkExistingFace->m_pkDepthStencil;
    }
    else if (pkD3DDepthStencil)
    {
        // Check validity of DS surface
        eD3dRet = pkD3DDepthStencil->GetDesc(&kSurfDesc);
        if (FAILED(eD3dRet))
        {
            delete pkThis;

            return NULL;
        }

        assert (NiIsKindOf(NiDX9Renderer, NiRenderer::GetRenderer()));
        NiDX9Renderer* pkRenderer = (NiDX9Renderer*)NiRenderer::GetRenderer();

        const NiDX9DeviceDesc* pkDeviceDesc = pkRenderer->GetDeviceDesc();
        D3DPRESENT_PARAMETERS* pkParams = pkRenderer->GetPresentParams();
        const NiDX9DeviceDesc::DisplayFormatInfo* pkDFI = 
            pkDeviceDesc->GetFormatInfo(pkParams->BackBufferFormat);

        // Do not fail if depth buffer is not valid
        if (!pkDFI->IsDepthStencilValid(pkParams->Windowed == TRUE, 
            eRenderFormat, kSurfDesc.Format) ||
            kSurfDesc.Width < pkThis->m_uiWidth ||
            kSurfDesc.Height < pkThis->m_uiHeight)
        {
            pkD3DDepthStencil = NULL;
        }
    }

    if (pkD3DDepthStencil)
    {
        pkThis->m_pkDepthStencil = pkD3DDepthStencil;
        D3D_POINTER_REFERENCE(pkThis->m_pkDepthStencil);
    }

    return pkThis;
}
//---------------------------------------------------------------------------
bool NiDX9TextureRenderTarget::Swap()
{
    // No need to swap a texture target
    return true;
}
//---------------------------------------------------------------------------
void NiDX9TextureRenderTarget::ReleaseReferences()
{
    ReleaseTRTReferences();

    NiDX9RenderTarget::ReleaseReferences();
}
//---------------------------------------------------------------------------
void NiDX9TextureRenderTarget::ReleaseTRTReferences()
{
    if (m_pkRenderTexture)
    {
        D3D_POINTER_RELEASE(m_pkRenderTexture);
        m_pkRenderTexture = 0;
    }
}
//---------------------------------------------------------------------------
NiDX9ImplicitRenderTarget::NiDX9ImplicitRenderTarget()
{
    m_pkD3DDevice9 = NULL;
}
//---------------------------------------------------------------------------
NiDX9ImplicitRenderTarget* NiDX9ImplicitRenderTarget::Create(
    LPDIRECT3DDEVICE9 pkD3DDevice9, 
    const D3DPRESENT_PARAMETERS& kD3DPresentParams)
{
    NiDX9ImplicitRenderTarget* pkThis = new NiDX9ImplicitRenderTarget;

    memcpy(&pkThis->m_kD3DPresentParams, &kD3DPresentParams, 
        sizeof(kD3DPresentParams));

    pkThis->m_pkD3DDevice9 = pkD3DDevice9;
    D3D_POINTER_REFERENCE(pkThis->m_pkD3DDevice9);

    //  Grab the render target and depth-stencil target
    HRESULT eD3dRet = pkD3DDevice9->GetRenderTarget(0,
        &(pkThis->m_pkRenderTarget));

    if (FAILED(eD3dRet))
    {

        delete pkThis;

        return NULL;
    }

    //  Get the surface desc...
    D3DSURFACE_DESC kSurfDesc;
    eD3dRet = pkThis->m_pkRenderTarget->GetDesc(&kSurfDesc);
    if (FAILED(eD3dRet))
    {
        delete pkThis;

        return NULL;
    }

    pkThis->m_uiWidth = kSurfDesc.Width;
    pkThis->m_uiHeight = kSurfDesc.Height;

    pkThis->m_pkRenderImagePixFmt =
        new NiDX9PixelFormat(kSurfDesc.Format);

    NiDX9Renderer::Message(
        "NiDX9Renderer::Create> Using %s backbuffer format\n",
        NiDX9SystemDesc::GetD3D9FormatString(kSurfDesc.Format));

    eD3dRet = pkD3DDevice9->GetDepthStencilSurface(
        &(pkThis->m_pkDepthStencil));

    // Fill in multiple render target capabilities
    if (ms_uiNumRenderTargets == 0)
    {
        assert (NiIsKindOf(NiDX9Renderer, NiRenderer::GetRenderer()));
        NiDX9Renderer* pkRenderer = (NiDX9Renderer*)NiRenderer::GetRenderer();

        ms_uiNumRenderTargets = pkRenderer->GetNumRenderTargets();
        ms_bIndependentBitDepths = pkRenderer->GetIndependentBitDepths();
    }

    // It is not an error if the target has no depth/stencil
//    if (FAILED(eD3dRet))
//    {
//
//    }

    NiDX9Renderer::Message(
        "NiDX9Renderer::Create> Using %s depth/stencil format\n",
        NiDX9SystemDesc::GetD3D9FormatString(
        pkThis->m_kD3DPresentParams.AutoDepthStencilFormat));

    return pkThis;
}
//---------------------------------------------------------------------------
NiDX9ImplicitRenderTarget::~NiDX9ImplicitRenderTarget()
{
    ReleaseIRTReferences();
}
//---------------------------------------------------------------------------
bool NiDX9ImplicitRenderTarget::Swap()
{
    HRESULT eResult = m_pkD3DDevice9->Present(NULL, NULL, NULL, NULL);
    return SUCCEEDED(eResult);
}
//---------------------------------------------------------------------------
bool NiDX9ImplicitRenderTarget::Shutdown()
{
    ReleaseReferences();

    return true;
}
//---------------------------------------------------------------------------
bool NiDX9ImplicitRenderTarget::Recreate(LPDIRECT3DDEVICE9 pkD3DDevice9)
{
    if (IsValid())
        Shutdown();

    ms_apkCurrentRenderTarget[0] = NULL;
    ms_pkCurrentDepthStencil = NULL;

    // If we have an invalid object with a valid device
    if (m_pkD3DDevice9)
    {
        D3D_POINTER_RELEASE(m_pkD3DDevice9);
        m_pkD3DDevice9 = NULL;
    }

    m_pkD3DDevice9 = pkD3DDevice9;
    D3D_POINTER_REFERENCE(m_pkD3DDevice9);

    //  Grab the render target and depth-stencil target
    HRESULT eD3dRet = m_pkD3DDevice9->GetRenderTarget(0, &(m_pkRenderTarget));
    if (FAILED(eD3dRet))
    {
        return false;
    }

    //  Get the surface desc...
    D3DSURFACE_DESC kSurfDesc;
    eD3dRet = m_pkRenderTarget->GetDesc(&kSurfDesc);
    if (FAILED(eD3dRet))
    {
        D3D_POINTER_RELEASE(m_pkRenderTarget);
        m_pkRenderTarget = NULL;

        return false;
    }

    m_uiWidth = kSurfDesc.Width;
    m_uiHeight = kSurfDesc.Height;

    m_pkRenderImagePixFmt =
        new NiDX9PixelFormat(kSurfDesc.Format);

    NiDX9Renderer::Message(
        "NiDX9Renderer::Recreate> Using %s backbuffer format\n",
        NiDX9SystemDesc::GetD3D9FormatString(kSurfDesc.Format));

    eD3dRet = pkD3DDevice9->GetDepthStencilSurface(&m_pkDepthStencil);
    assert(SUCCEEDED(eD3dRet));

    if (m_pkDepthStencil)
    {
        NiDX9Renderer::Message(
            "NiDX9Renderer::Recreate> Using %s depth/stencil format\n",
            NiDX9SystemDesc::GetD3D9FormatString(
            m_kD3DPresentParams.AutoDepthStencilFormat));
    }

    return true;
}
//---------------------------------------------------------------------------
void NiDX9ImplicitRenderTarget::ReleaseReferences()
{
    ReleaseIRTReferences();

    NiDX9OnscreenRenderTarget::ReleaseReferences();
}
//---------------------------------------------------------------------------
void NiDX9ImplicitRenderTarget::ReleaseIRTReferences()
{
    if (m_pkD3DDevice9)
    {
        D3D_POINTER_RELEASE(m_pkD3DDevice9);
        m_pkD3DDevice9 = 0;
    }
}
//---------------------------------------------------------------------------

