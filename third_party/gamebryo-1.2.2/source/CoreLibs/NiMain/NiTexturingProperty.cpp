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

#include "NiTexturingProperty.h"
#include "NiSourceTexture.h"
#if defined(PS2)
#include "NiRenderer.h"
#endif

NiImplementRTTI(NiTexturingProperty, NiProperty);

NiTexturingPropertyPtr NiTexturingProperty::ms_spDefault;

//---------------------------------------------------------------------------
NiTexturingProperty::NiTexturingProperty()
    : m_kMaps(DECAL_BASE + 1, 1)
{
    // must NULL these out to avoid "holes" in the array that might not be
    // NULL (when NiTArray allocated space, it is not zeroed)
    m_kMaps.SetAtGrow(BASE_INDEX, 0);
    m_kMaps.SetAtGrow(DARK_INDEX, 0);
    m_kMaps.SetAtGrow(DETAIL_INDEX, 0);
    m_kMaps.SetAtGrow(GLOSS_INDEX, 0);
    m_kMaps.SetAtGrow(GLOW_INDEX, 0);
    m_kMaps.SetAtGrow(BUMP_INDEX, 0);
    m_kMaps.SetAtGrow(DECAL_BASE, 0);

    m_uiDecals = 0;
    m_bMultiTexture = false;
    SetApplyMode(APPLY_MODULATE);
    m_pkShaderMaps = 0;
}
//---------------------------------------------------------------------------
NiTexturingProperty::~NiTexturingProperty()
{
    for (unsigned int i = 0; i < m_kMaps.GetSize(); i++)
        delete m_kMaps.GetAt(i);

    if (m_pkShaderMaps)
    {
        for (unsigned int i = 0; i < m_pkShaderMaps->GetSize(); i++)
            delete m_pkShaderMaps->GetAt(i);

        delete m_pkShaderMaps;
    }
}
//---------------------------------------------------------------------------
NiTexturingProperty::NiTexturingProperty(const char* pcTextureName)
    : m_kMaps(DECAL_BASE + 1, 1)
{
    NiTexture* pkTexture = (NiTexture*)NiSourceTexture::Create(pcTextureName);
    Map* pkMap = new Map(pkTexture, 0);
    m_kMaps.SetAtGrow(BASE_INDEX, pkMap);
    m_kMaps.SetAtGrow(DARK_INDEX, 0);
    m_kMaps.SetAtGrow(DETAIL_INDEX, 0);
    m_kMaps.SetAtGrow(GLOSS_INDEX, 0);
    m_kMaps.SetAtGrow(GLOW_INDEX, 0);
    m_kMaps.SetAtGrow(BUMP_INDEX, 0);
    m_kMaps.SetAtGrow(DECAL_BASE, 0);

    m_uiDecals = 0;
    m_bMultiTexture = false;
    SetApplyMode(APPLY_MODULATE);
    m_pkShaderMaps = 0;
}
//---------------------------------------------------------------------------
NiTexturingProperty::NiTexturingProperty(NiPixelData* pkPixelData)
    : m_kMaps(DECAL_BASE + 1, 1)
{
    NiTexture* pkTexture = (NiTexture*)NiSourceTexture::Create(pkPixelData);
    Map* pkMap = new Map(pkTexture, 0);
    m_kMaps.SetAtGrow(BASE_INDEX, pkMap);
    m_kMaps.SetAtGrow(DARK_INDEX, 0);
    m_kMaps.SetAtGrow(DETAIL_INDEX, 0);
    m_kMaps.SetAtGrow(GLOSS_INDEX, 0);
    m_kMaps.SetAtGrow(GLOW_INDEX, 0);
    m_kMaps.SetAtGrow(BUMP_INDEX, 0);
    m_kMaps.SetAtGrow(DECAL_BASE, 0);

    m_uiDecals = 0;
    m_bMultiTexture = false;
    SetApplyMode(APPLY_MODULATE);
    m_pkShaderMaps = 0;
}
//---------------------------------------------------------------------------
void NiTexturingProperty::SetMultiTexture(Map* pkMap)
{
    m_bMultiTexture = (pkMap != NULL);

    if (!m_bMultiTexture)
    {
        unsigned int uiSize = m_kMaps.GetSize();
        for (unsigned int i = 1; i < uiSize; i++)
        {
            if (m_kMaps.GetAt(i) != NULL)
            {
                m_bMultiTexture = true;
                break;
            }
        }
    }
}
//---------------------------------------------------------------------------
void NiTexturingProperty::SetMap(unsigned int uiIndex, Map* pkMap)
{
    m_kMaps.SetAt(uiIndex, pkMap);
    if (uiIndex != 0)
    {
        SetMultiTexture(pkMap);
    }
}
//---------------------------------------------------------------------------
void NiTexturingProperty::SetDecalMap(unsigned int uiIndex, Map* pkMap)
{
    unsigned int uiDecalIndex = uiIndex + DECAL_BASE;
    if (uiDecalIndex < m_kMaps.GetSize())
    {
        Map* pkOld = m_kMaps.GetAt(uiDecalIndex);
        if(pkMap)
        {
            if(!pkOld)
                m_uiDecals++;
        }
        else if(pkOld)
            m_uiDecals--;

        m_kMaps.SetAt(uiDecalIndex, pkMap);
        delete pkOld;
    }
    else
    {
        m_kMaps.SetAtGrow(uiDecalIndex, pkMap);
        if(pkMap)
            m_uiDecals++;
    }

    SetMultiTexture(pkMap);
}
//---------------------------------------------------------------------------
void NiTexturingProperty::SetShaderMap(unsigned int uiIndex, 
    NiTexturingProperty::ShaderMap* pkMap)
{
    if (!m_pkShaderMaps)
    {
        m_pkShaderMaps = new NiTArray<ShaderMap*>;
        assert(m_pkShaderMaps);
    }

    if (uiIndex < m_pkShaderMaps->GetSize())
    {
        ShaderMap* pkOld = m_pkShaderMaps->GetAt(uiIndex);

        m_pkShaderMaps->SetAt(uiIndex, pkMap);

        delete pkOld;
    }
    else if (pkMap)
    {
        m_pkShaderMaps->SetAtGrow(uiIndex, pkMap);
    }
}

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiTexturingProperty::CreateClone(
    NiCloningProcess& kCloning)
{
    NiTexturingProperty* pkDest = new NiTexturingProperty;
    CopyMembers(pkDest, kCloning);
    return pkDest;
}
//---------------------------------------------------------------------------
void NiTexturingProperty::CopyMembers(NiTexturingProperty* pkDest,
    NiCloningProcess& kCloning)
{
    NiProperty::CopyMembers(pkDest, kCloning);

    pkDest->m_eApply = m_eApply;
    pkDest->m_uiDecals = m_uiDecals;
    pkDest->m_bMultiTexture = m_bMultiTexture;

    unsigned int uiMax = m_kMaps.GetSize();
    for (unsigned int i = 0; i < uiMax; i++)
    {
        if(m_kMaps.GetAt(i))
        {
            if (i == BUMP_INDEX)
            {
                pkDest->m_kMaps.SetAtGrow(i, new BumpMap(
                    *((BumpMap*)(m_kMaps.GetAt(i)))));
            }
            else
            {
                pkDest->m_kMaps.SetAtGrow(i, new Map(*m_kMaps.GetAt(i)));
            }
        }
    }

    if (m_pkShaderMaps)
    {
        if (!pkDest->m_pkShaderMaps)
            pkDest->m_pkShaderMaps = new NiTArray<ShaderMap*>;

        uiMax = m_pkShaderMaps->GetSize();
        for (unsigned int i = 0; i < uiMax; i++)
        {
            if (m_pkShaderMaps->GetAt(i))
            {
                pkDest->m_pkShaderMaps->SetAtGrow(i, new ShaderMap(
                        *((ShaderMap*)(m_pkShaderMaps->GetAt(i)))));
            }
        }
    }
}

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiTexturingProperty::CreateObject()
{
    return new NiTexturingProperty;
}
//---------------------------------------------------------------------------
void NiTexturingProperty::LoadBinary(NiStream& kStream)
{
    NiProperty::LoadBinary(kStream);

    NiStreamLoadEnum(kStream, m_eApply);
    unsigned int uiListSize;
    NiStreamLoadBinary(kStream, uiListSize);

    // We must account for holes in the array - most datasets won't have
    // them, but a few might to allow for insertion of additional decals
    // in a specific order.
    m_kMaps.SetSize(uiListSize);
    if (kStream.GetFileVersion() < NiStream::GetVersion(3, 3, 0, 13))
    {
        kStream.SetNumberOfLinkIDs(uiListSize+1);
    }
    else
    {
        kStream.SetNumberOfLinkIDs(uiListSize);
    }
    for (unsigned int i = 0; i < uiListSize; i++)
    {
        unsigned int uiArrayIndex = i;

        Map* pkTemp = 0;
        NiBool bHasMap;
        if (kStream.GetFileVersion() < NiStream::GetVersion(4, 1, 0, 0))
        {
            NiStreamLoadBinary(kStream, pkTemp);
            bHasMap = (pkTemp != NULL);
        }
        else
        {
            NiStreamLoadBinary(kStream, bHasMap);
        }

        if (kStream.GetFileVersion() < NiStream::GetVersion(3, 3, 0, 13))
        {
            // in old versions of NIF, there were no bump maps - so skip, and
            // then be sure to set the array index to the later value
            // we added the BUMP_MAP, which means that the old indices must
            // slide over one slot to skip the new bump map.
            if (i >= BUMP_INDEX)
            {
                kStream.SetNumberOfLinkIDs(0);  // skip bump map in link phase
                uiArrayIndex = i + 1; 
            }
        }
        else
        {
            if (i == BUMP_INDEX)
            {
                kStream.SetNumberOfLinkIDs((unsigned int)bHasMap);

                if (bHasMap)
                {
                    // We need to allocate and read a bump map in this case,
                    // not the base-class map.
                    pkTemp = new BumpMap();
                    assert(pkTemp);
                    pkTemp->LoadBinary(kStream);
                }
            
                m_kMaps.SetAtGrow(uiArrayIndex, pkTemp);

                continue;
            }
        }
        kStream.SetNumberOfLinkIDs((unsigned int)bHasMap);

        // If the slot is not the bump map, then load a regular map
        if (bHasMap)
        {
            pkTemp = new Map();
            assert(pkTemp);
            pkTemp->LoadBinary(kStream);
        }
            
        m_kMaps.SetAtGrow(uiArrayIndex, pkTemp);
    }

    if (kStream.GetFileVersion() >= NiStream::GetVersion(5, 0, 0, 17))
    {
        NiStreamLoadBinary(kStream, uiListSize);
        kStream.SetNumberOfLinkIDs(uiListSize);

        if (uiListSize)
        {
            m_pkShaderMaps = new NiTArray<ShaderMap*>;
            assert(m_pkShaderMaps);

            for (unsigned int i = 0; i < uiListSize; i++)
            {
                NiBool bHasMap;
                NiStreamLoadBinary(kStream, bHasMap);
                kStream.SetNumberOfLinkIDs((unsigned int)bHasMap);

                ShaderMap* pkTemp = 0;
                if (bHasMap)
                {
                    pkTemp = new ShaderMap();
                    assert(pkTemp);
                    pkTemp->LoadBinary(kStream);
                }
                
                m_pkShaderMaps->SetAtGrow(i, pkTemp);
            }
        }
    }

    SetMultiTexture(NULL);
}
//---------------------------------------------------------------------------
void NiTexturingProperty::LinkObject(NiStream& kStream)
{
    NiProperty::LinkObject(kStream);

    // link images
    unsigned int uiSize = kStream.GetNumberOfLinkIDs();
    m_uiDecals = 0;
    unsigned int i = 0;
    for (i = 0; i < uiSize; i++)
    {
        if (kStream.GetNumberOfLinkIDs())
        {
            assert(m_kMaps.GetAt(i));
            m_kMaps.GetAt(i)->SetTexture(
                (NiTexture*)kStream.GetObjectFromLinkID());

            // If this map is a decal, then increment the number of decals
            if (i >= DECAL_BASE)
                m_uiDecals++;
        }
    }

    if (kStream.GetFileVersion() >= NiStream::GetVersion(5, 0, 0, 17))
    {
        // link shader images
        uiSize = kStream.GetNumberOfLinkIDs();
        for (i = 0; i < uiSize; i++)
        {
            if (kStream.GetNumberOfLinkIDs())
            {
                assert(m_pkShaderMaps && m_pkShaderMaps->GetAt(i));
                m_pkShaderMaps->GetAt(i)->SetTexture(
                    (NiTexture*)kStream.GetObjectFromLinkID());
            }
        }
    }
}
//---------------------------------------------------------------------------
bool NiTexturingProperty::RegisterStreamables(NiStream& kStream)
{
    if ( !NiProperty::RegisterStreamables(kStream) )
        return false;

    // register images
    for (unsigned int i = 0; i < m_kMaps.GetSize(); i++)
    {
        Map* pkMap = m_kMaps.GetAt(i);
        if ( pkMap && pkMap->GetTexture())
            pkMap->GetTexture()->RegisterStreamables(kStream);
    }

    // register shader textures
    if (m_pkShaderMaps)
    {
        for (unsigned int i = 0; i < m_pkShaderMaps->GetSize(); i++)
        {
            ShaderMap* pkMap = m_pkShaderMaps->GetAt(i);

            if (pkMap && pkMap->GetTexture())
                pkMap->GetTexture()->RegisterStreamables(kStream);
        }
    }

    return true;
}
//---------------------------------------------------------------------------
void NiTexturingProperty::SaveBinary(NiStream& kStream)
{
    NiProperty::SaveBinary(kStream);

    NiStreamSaveEnum(kStream, m_eApply);
    unsigned int uiListSize = m_kMaps.GetSize();
    NiStreamSaveBinary(kStream,uiListSize);

    // we must account for holes in the array - most datasets won't have
    // them, but a few might to allow for insertion of additional decals
    // in a specific order.
    for (unsigned int i = 0; i < uiListSize; i++)
    {
        Map* pkMap = m_kMaps.GetAt(i);
        NiBool bHasMap = (pkMap != NULL);
        NiStreamSaveBinary(kStream, bHasMap);
        if (bHasMap)
            pkMap->SaveBinary(kStream);
    }

    // save the optional shader maps
    if (m_pkShaderMaps)
    {
        uiListSize = m_pkShaderMaps->GetSize();
        NiStreamSaveBinary(kStream, uiListSize);

        for (unsigned int i = 0; i < uiListSize; i++)
        {
            ShaderMap* pkMap = m_pkShaderMaps->GetAt(i);
            NiBool bHasMap = (pkMap != NULL);
            NiStreamSaveBinary(kStream, bHasMap);

            if (bHasMap)
                pkMap->SaveBinary(kStream);
        }
    }
    else
    {
        uiListSize = 0;
        NiStreamSaveBinary(kStream, uiListSize);
    }
}
//---------------------------------------------------------------------------
bool NiTexturingProperty::IsEqual(NiObject* pkObject)
{
    if (!NiProperty::IsEqual(pkObject))
        return false;

    NiTexturingProperty* pkTex = (NiTexturingProperty*) pkObject;

    if (m_eApply != pkTex->m_eApply)
        return false;

    unsigned int uiList1Size = m_kMaps.GetSize();
    unsigned int uiList2Size = pkTex->m_kMaps.GetSize();

    if (uiList1Size != uiList2Size)
        return false;

    for (unsigned int i = 0; i < uiList1Size; i++)
    {
        Map* pkMap1 = m_kMaps.GetAt(i);
        Map* pkMap2 = pkTex->m_kMaps.GetAt(i);

        if (pkMap1 && pkMap2)
        {
            if (i == BUMP_INDEX)
            {
                if (!((BumpMap*)pkMap1)->IsEqual((BumpMap*)pkMap2))
                    return false;
            }
            else
            {
                if (!pkMap1->IsEqual(pkMap2))
                    return false;
            }
        }
        else if (pkMap1 || pkMap2)
            return false;
    }

    if (m_pkShaderMaps)
    {
        if (!pkTex->m_pkShaderMaps)
            return false;

        uiList1Size = m_pkShaderMaps->GetSize();
        uiList2Size = pkTex->m_pkShaderMaps->GetSize();

        if (uiList1Size != uiList2Size)
            return false;

        for (unsigned int i = 0; i < uiList1Size; i++)
        {
            ShaderMap* pkMap1 = m_pkShaderMaps->GetAt(i);
            ShaderMap* pkMap2 = pkTex->m_pkShaderMaps->GetAt(i);

            if (pkMap1 && pkMap2)
            {
                if (!pkMap1->IsEqual(pkMap2))
                    return false;
            }
            else if (pkMap1 || pkMap2)
                return false;
        }
    }
    else if (pkTex->m_pkShaderMaps)
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void NiTexturingProperty::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiProperty::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(
        NiTexturingProperty::m_RTTI.GetName()));

    unsigned int uiListSize = m_kMaps.GetSize();

    // we must account for holes in the array - most datasets won't have
    // them, but a few might to allow for insertion of additional decals
    // in a specific order.
    for(unsigned int i = 0; i < uiListSize; i++)
    {
        Map* pkMap = m_kMaps.GetAt(i);

        if(pkMap)
        {
            switch(i)
            {
            case DARK_INDEX:
                pkStrings->
                    Add(NiGetViewerString("MultiTexture Dark Map", i));
                break;
            case DETAIL_INDEX:
                pkStrings->
                    Add(NiGetViewerString("MultiTexture Detail Map", i));
                break;
            case GLOSS_INDEX:
                pkStrings->
                    Add(NiGetViewerString("MultiTexture Gloss Map", i));
                break;
            case GLOW_INDEX:
                pkStrings->
                    Add(NiGetViewerString("MultiTexture Glow Map", i));
                break;
            case BUMP_INDEX:
            {
                BumpMap* pkBump = (BumpMap*)pkMap;
                pkStrings->
                    Add(NiGetViewerString("MultiTexture Bump Map", i));

                pkStrings->Add(NiGetViewerString("m_fLumaScale", 
                    pkBump->GetLumaScale()));
                pkStrings->Add(NiGetViewerString("m_fLumaOffset", 
                    pkBump->GetLumaOffset()));
                pkStrings->Add(NiGetViewerString("m_fBumpMat00", 
                    pkBump->GetBumpMat00()));
                pkStrings->Add(NiGetViewerString("m_fBumpMat01", 
                    pkBump->GetBumpMat01()));
                pkStrings->Add(NiGetViewerString("m_fBumpMat10", 
                    pkBump->GetBumpMat10()));
                pkStrings->Add(NiGetViewerString("m_fBumpMat11", 
                    pkBump->GetBumpMat11()));
                break;
            }
            default:
                pkStrings->
                    Add(NiGetViewerString("MultiTexture Decal Map", i));
                break;
            }

            char acPrefix[64];
            sprintf(acPrefix,"m_spTexture ");
            pkStrings->Add(NiGetViewerString(
                acPrefix,(NiTexture*)pkMap->GetTexture()));
            sprintf(acPrefix,"m_eClamp ");
            pkStrings->Add(GetViewerString(acPrefix, pkMap->GetClampMode()));
            sprintf(acPrefix,"m_eFilter ");
            pkStrings->Add(GetViewerString(acPrefix, pkMap->GetFilterMode()));
            sprintf(acPrefix,"m_uiTexCoord ");
            pkStrings->Add(NiGetViewerString(acPrefix, 
                pkMap->GetTextureIndex()));
            pkStrings->Add(NiGetViewerString("m_sL", pkMap->GetL()));
            pkStrings->Add(NiGetViewerString("m_sK", pkMap->GetK()));
        }
    }

    if (m_pkShaderMaps)
    {
        uiListSize = m_pkShaderMaps->GetSize();

        for (unsigned int i = 0; i < uiListSize; i++)
        {
            ShaderMap* pkMap = m_pkShaderMaps->GetAt(i);

            if (pkMap)
            {
                pkStrings->Add(NiGetViewerString("Shader Map", i));
                pkStrings->Add(NiGetViewerString("m_uiID", pkMap->GetID()));

                char acPrefix[64];
                sprintf(acPrefix,"m_spTexture ");
                pkStrings->Add(NiGetViewerString(
                    acPrefix,(NiTexture*)pkMap->GetTexture()));
                sprintf(acPrefix,"m_eClamp ");
                pkStrings->Add(GetViewerString(acPrefix, 
                    pkMap->GetClampMode()));
                sprintf(acPrefix,"m_eFilter ");
                pkStrings->Add(GetViewerString(acPrefix, 
                    pkMap->GetFilterMode()));
                sprintf(acPrefix,"m_uiTexCoord ");
                pkStrings->Add(NiGetViewerString(acPrefix, 
                    pkMap->GetTextureIndex()));
                pkStrings->Add(NiGetViewerString("m_sL", pkMap->GetL()));
                pkStrings->Add(NiGetViewerString("m_sK", pkMap->GetK()));
            }
        }
    }
}
//---------------------------------------------------------------------------
char* NiTexturingProperty::GetViewerString(const char* pcPrefix,
    ClampMode eMode)
{
    char* pcString = new char[strlen(pcPrefix) + 20];

    switch (eMode)
    {
    case CLAMP_S_CLAMP_T:
        sprintf(pcString,"%s = CLAMP_S_CLAMP_T",pcPrefix);
        break;
    case CLAMP_S_WRAP_T:
        sprintf(pcString,"%s = CLAMP_S_WRAP_T",pcPrefix);
        break;
    case WRAP_S_CLAMP_T:
        sprintf(pcString,"%s = WRAP_S_CLAMP_T",pcPrefix);
        break;
    case WRAP_S_WRAP_T:
        sprintf(pcString,"%s = WRAP_S_WRAP_T",pcPrefix);
        break;
    }

    return pcString;
}
//---------------------------------------------------------------------------
char* NiTexturingProperty::GetViewerString(const char* pcPrefix,
    FilterMode eMode)
{
    char* pcString = new char[strlen(pcPrefix) + 30];

    switch (eMode)
    {
    case FILTER_NEAREST:
        sprintf(pcString,"%s = FILTER_NEAREST",pcPrefix);
        break;
    case FILTER_BILERP:
        sprintf(pcString,"%s = FILTER_BILERP",pcPrefix);
        break;
    case FILTER_TRILERP:
        sprintf(pcString,"%s = FILTER_TRILERP",pcPrefix);
        break;
    case FILTER_NEAREST_MIPNEAREST:
        sprintf(pcString,"%s = FILTER_NEAREST_MIPNEAREST",pcPrefix);
        break;
    case FILTER_NEAREST_MIPLERP:
        sprintf(pcString,"%s = FILTER_NEAREST_MIPLERP",pcPrefix);
        break;
    case FILTER_BILERP_MIPNEAREST:
        sprintf(pcString,"%s = FILTER_BILERP_MIPNEAREST",pcPrefix);
        break;
    }

    return pcString;
}
//---------------------------------------------------------------------------
char* NiTexturingProperty::GetViewerString(const char* pcPrefix,
    ApplyMode eMode)
{
    char* pcString = new char[strlen(pcPrefix) + 20];

    switch (eMode)
    {
    case APPLY_REPLACE:
        sprintf(pcString,"%s = APPLY_REPLACE",pcPrefix);
        break;
    case APPLY_DECAL:
        sprintf(pcString,"%s = APPLY_DECAL",pcPrefix);
        break;
    case APPLY_MODULATE:
        sprintf(pcString,"%s = APPLY_MODULATE",pcPrefix);
        break;
    case APPLY_HILIGHT:
        sprintf(pcString,"%s = APPLY_HILIGHT",pcPrefix);
        break;
    case APPLY_HILIGHT2:
        sprintf(pcString,"%s = APPLY_HILIGHT2",pcPrefix);
        break;
    }

    return pcString;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// NiStaticDataManager
//---------------------------------------------------------------------------
void NiTexturingProperty::_SDMInit()
{
    ms_spDefault = new NiTexturingProperty;
}
//---------------------------------------------------------------------------
void NiTexturingProperty::_SDMShutdown()
{
    ms_spDefault = 0;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// NiTexturingProperty::Map
//---------------------------------------------------------------------------
NiTexturingProperty::Map::Map()
{
    m_eClamp = NiTexturingProperty::WRAP_S_WRAP_T;
    m_eFilter = NiTexturingProperty::FILTER_BILERP;
    m_uiTexCoord = 0;
    m_sL = 0;
    m_sK = -75;
    m_pkTextureTransform = NULL;
#ifdef PS2
    m_bSmartMip = false;
#endif
}
//---------------------------------------------------------------------------
NiTexturingProperty::Map::Map(NiTexture* pkTexture, 
    unsigned int uiIndex, ClampMode eClampMode, FilterMode eFilterMode,
    NiTextureTransform* pkTextureTransform) : m_spTexture(pkTexture)
{
    m_eClamp = eClampMode;
    m_eFilter = eFilterMode;
    m_uiTexCoord = uiIndex;
    m_sL = 0;
    m_sK = -75;
    m_pkTextureTransform = pkTextureTransform;
#ifdef PS2
    m_bSmartMip = false;
#endif
}
//---------------------------------------------------------------------------
NiTexturingProperty::Map::Map(const Map& kObj)
{
    m_spTexture = kObj.m_spTexture;
    m_eClamp = kObj.m_eClamp;
    m_eFilter = kObj.m_eFilter;
    m_uiTexCoord = kObj.m_uiTexCoord;
    m_sL = kObj.m_sL;
    m_sK = kObj.m_sK;
    if (kObj.m_pkTextureTransform)
    {
        m_pkTextureTransform = new NiTextureTransform(
            kObj.m_pkTextureTransform->GetTranslate(), 
            kObj.m_pkTextureTransform->GetRotate(),
            kObj.m_pkTextureTransform->GetScale(), 
            kObj.m_pkTextureTransform->GetCenter(), 
            kObj.m_pkTextureTransform->GetTransformMethod());
    }
    else
    {
        m_pkTextureTransform = NULL;
    }

#ifdef PS2
    m_bSmartMip = kObj.m_bSmartMip;
#endif
}
//---------------------------------------------------------------------------
NiTexturingProperty::Map::~Map()
{
    delete m_pkTextureTransform;
}
//---------------------------------------------------------------------------
bool NiTexturingProperty::Map::operator==(const Map& kObj) const
{
    if (((m_spTexture == 0) && (kObj.m_spTexture != 0)) ||
        ((m_spTexture != 0) && !m_spTexture->IsEqual(kObj.m_spTexture)) ||
        (m_eClamp != kObj.m_eClamp) ||
        (m_eFilter != kObj.m_eFilter) ||
        (m_uiTexCoord != kObj.m_uiTexCoord) ||
        (m_sL != kObj.m_sL) ||
        (m_sK != kObj.m_sK))
    {
        return false;
    }

    if (m_pkTextureTransform != NULL && kObj.m_pkTextureTransform != NULL)
    {
        if (*m_pkTextureTransform != *kObj.m_pkTextureTransform)
            return false;
    }
    else if (m_pkTextureTransform == NULL && kObj.m_pkTextureTransform != NULL)
    {
        return false;
    }
    else if (m_pkTextureTransform != NULL && kObj.m_pkTextureTransform == NULL)
    {
        return false;
    }

#ifdef PS2
    if (m_bSmartMip != kObj.m_bSmartMip)
    {
        return false;
    }
#endif

    return true;
}
//---------------------------------------------------------------------------
void NiTexturingProperty::Map::LoadBinary(NiStream& kStream)
{
    kStream.ReadLinkID();
    NiStreamLoadEnum(kStream, m_eClamp);
    NiStreamLoadEnum(kStream, m_eFilter);
    NiStreamLoadBinary(kStream, m_uiTexCoord);
    NiStreamLoadBinary(kStream, m_sL);
    NiStreamLoadBinary(kStream, m_sK);

    if (kStream.GetFileVersion() < NiStream::GetVersion(4, 1, 0, 16))
    {
        NiBool abManual[2];
        NiStreamLoadBinary(kStream, abManual);
    }

    if (kStream.GetFileVersion() >= NiStream::GetVersion(10, 0, 1, 10))
    {
        m_pkTextureTransform = NULL;

        NiBool bTextureTransform;
        NiStreamLoadBinary(kStream, bTextureTransform);

        // Load the Texture transform if one is needed
        if (bTextureTransform == 1)
        {
            m_pkTextureTransform = new NiTextureTransform();
            m_pkTextureTransform->LoadBinary(kStream);
        }
    }
}
//---------------------------------------------------------------------------
void NiTexturingProperty::Map::SaveBinary(NiStream& kStream)
{
    kStream.SaveLinkID(m_spTexture);
    NiStreamSaveEnum(kStream, m_eClamp);
    NiStreamSaveEnum(kStream, m_eFilter);
    NiStreamSaveBinary(kStream, m_uiTexCoord);
    NiStreamSaveBinary(kStream, m_sL);
    NiStreamSaveBinary(kStream, m_sK);

    // Check for the Texture Transform and Save if Necessary
    NiBool bTextureTransform = (m_pkTextureTransform != NULL);
    NiStreamSaveBinary(kStream, bTextureTransform);
    
    if (m_pkTextureTransform != NULL)
    {
        m_pkTextureTransform->SaveBinary(kStream);
    }

}
//---------------------------------------------------------------------------
bool NiTexturingProperty::Map::IsEqual(Map* pkObject)
{
    return (*this == *pkObject);
}

//---------------------------------------------------------------------------
// NiTexturingProperty::BumpMap
//---------------------------------------------------------------------------
bool NiTexturingProperty::BumpMap::operator==(
    const BumpMap& kObj) const
{
    if (!(*((Map*)this) == *((Map*)&kObj)))
        return false;

    if ((m_fLumaScale != kObj.m_fLumaScale) ||
        (m_fLumaOffset != kObj.m_fLumaOffset) ||
        (m_fBumpMat00 != kObj.m_fBumpMat00) ||
        (m_fBumpMat01 != kObj.m_fBumpMat01) ||
        (m_fBumpMat10 != kObj.m_fBumpMat10) ||
        (m_fBumpMat11 != kObj.m_fBumpMat11))
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NiTexturingProperty::BumpMap::operator!=(
    const BumpMap& kObj) const
{
    if (!(*((Map*)this) != *((Map*)&kObj)))
        return true;

    if ((m_fLumaScale != kObj.m_fLumaScale) ||
        (m_fLumaOffset != kObj.m_fLumaOffset) ||
        (m_fBumpMat00 != kObj.m_fBumpMat00) ||
        (m_fBumpMat01 != kObj.m_fBumpMat01) ||
        (m_fBumpMat10 != kObj.m_fBumpMat10) ||
        (m_fBumpMat11 != kObj.m_fBumpMat11))
        return true;

    return false;
}
//---------------------------------------------------------------------------
void NiTexturingProperty::BumpMap::LoadBinary(NiStream& kStream)
{
    Map::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_fLumaScale);
    NiStreamLoadBinary(kStream, m_fLumaOffset);
    NiStreamLoadBinary(kStream, m_fBumpMat00);
    NiStreamLoadBinary(kStream, m_fBumpMat01);
    NiStreamLoadBinary(kStream, m_fBumpMat10);
    NiStreamLoadBinary(kStream, m_fBumpMat11);
}
//---------------------------------------------------------------------------
void NiTexturingProperty::BumpMap::SaveBinary(NiStream& kStream)
{
    Map::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_fLumaScale);
    NiStreamSaveBinary(kStream, m_fLumaOffset);
    NiStreamSaveBinary(kStream, m_fBumpMat00);
    NiStreamSaveBinary(kStream, m_fBumpMat01);
    NiStreamSaveBinary(kStream, m_fBumpMat10);
    NiStreamSaveBinary(kStream, m_fBumpMat11);
}
//---------------------------------------------------------------------------
bool NiTexturingProperty::BumpMap::IsEqual(BumpMap* pkObject)
{
    return (*this == *pkObject);
}

//---------------------------------------------------------------------------
// NiTexturingProperty::ShaderMap
//---------------------------------------------------------------------------
bool NiTexturingProperty::ShaderMap::operator==(
    const ShaderMap& kObj) const
{
    if (!(*((Map*)this) == *((Map*)&kObj)))
        return false;

    if (m_uiID != kObj.m_uiID)
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NiTexturingProperty::ShaderMap::operator!=(
    const ShaderMap& kObj) const
{
    if (!(*((Map*)this) != *((Map*)&kObj)))
        return true;

    if (m_uiID != kObj.m_uiID)
        return true;

    return false;
}
//---------------------------------------------------------------------------
void NiTexturingProperty::ShaderMap::LoadBinary(NiStream& kStream)
{
    Map::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_uiID);
}
//---------------------------------------------------------------------------
void NiTexturingProperty::ShaderMap::SaveBinary(NiStream& kStream)
{
    Map::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_uiID);
}
//---------------------------------------------------------------------------
bool NiTexturingProperty::ShaderMap::IsEqual(ShaderMap* pkObject)
{
    return (*this == *pkObject);
}
//---------------------------------------------------------------------------
