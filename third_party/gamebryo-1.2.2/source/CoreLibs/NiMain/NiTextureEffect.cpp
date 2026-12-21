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

#include "NiRenderer.h"
#include "NiTextureEffect.h"

NiImplementRTTI(NiTextureEffect,NiDynamicEffect);

//---------------------------------------------------------------------------
NiTextureEffect::NiTextureEffect() :
    m_kModelProjMat(NiMatrix3::IDENTITY),
    m_kModelProjTrans(0.0f, 0.0f, 0.0f),
    m_kWorldProjMat(NiMatrix3::IDENTITY),
    m_kWorldProjTrans(0.0f, 0.0f, 0.0f),
    m_kModelPlane(NiPoint3::UNIT_X, 0.0f),
    m_kWorldPlane(NiPoint3::UNIT_X, 0.0f)
{
    m_eFilter = NiTexturingProperty::FILTER_NEAREST;
    m_eClamp = NiTexturingProperty::WRAP_S_WRAP_T;
    m_eTextureMode = PROJECTED_LIGHT;
    m_eCoordMode = WORLD_PARALLEL;
    m_bPlaneEnable = false;
    m_sL = 0;
    m_sK = -75;
}
//---------------------------------------------------------------------------
NiTextureEffect::~NiTextureEffect()
{
    // This must remain in NiDynamicEffect derived classes rather than in the
    // base class.  Some renderers rely on ability to dynamic cast 
    // NiDynamicEffects to determine if they are NiLight derived, and this is
    // not possible if the derived portion of the object has been destroyed.
    NiRenderer::RemoveEffect(this);
}
//---------------------------------------------------------------------------
void NiTextureEffect::UpdateProjection ()
{
    if (m_eCoordMode == SPHERE_MAP)
    {
        // Sphere map uses a fixed model-space projection matrix, so in this
        // case, m_kModelProjMat is ignored

        // There is no translation of a sphere map - it is at infinity
        m_kWorldProjTrans.x = 
            m_kWorldProjTrans.y = 0.5f;
        m_kWorldProjTrans.z = 0.0f;

        // must ignore scale - only rotation matters
        // sphere map is orthographic
        m_kWorldProjMat.SetCol( 0, 
            0.5f * m_kWorld.m_Rotate.GetEntry( 0,2 ),
            -0.5f * m_kWorld.m_Rotate.GetEntry( 0,1 ),
            0.0f );

        m_kWorldProjMat.SetCol( 1, 
            0.5f * m_kWorld.m_Rotate.GetEntry( 1,2 ),
            -0.5f * m_kWorld.m_Rotate.GetEntry( 1,1 ),
            0.0f ); 
        
        m_kWorldProjMat.SetCol( 2, 
            0.5f * m_kWorld.m_Rotate.GetEntry( 2,2 ),
            -0.5f * m_kWorld.m_Rotate.GetEntry( 2,1 ),
            0.0f );
    }
    else if (m_eCoordMode == SPECULAR_CUBE_MAP ||
        m_eCoordMode == DIFFUSE_CUBE_MAP)
    {
        // Cubic environment maps use a fixed model-space projection matrix, 
        // so in this case, m_kModelProjMat is largely ignored

        // There is no translation of a cube map - it is at infinity
        m_kWorldProjTrans.x = 
            m_kWorldProjTrans.y = 
            m_kWorldProjTrans.z = 0.0f;

        // must ignore scale - only rotation matters
        // cube map is orthographic
        m_kWorldProjMat = (m_kModelProjMat * m_kWorld.m_Rotate.Transpose());
    }
    else
    {
        // update the world-space projections
        float fInvScale = 1.0f/m_kWorld.m_fScale;
        m_kWorldProjMat 
            = (m_kModelProjMat * m_kWorld.m_Rotate.Transpose()) * fInvScale;
        m_kWorldProjTrans 
            = m_kModelProjTrans - m_kWorldProjMat * m_kWorld.m_Translate;
    }

    // The model plane has normal N0, constant C0 and is given by
    // Dot(N0,X) = C0.  If Y = s*R*X+T where s is world scale, R is world
    // rotation, and T is world translation for current node, then
    // X = (1/s)*R^t*(Y-T) and
    //     C0 = Dot(N0,X) = Dot(N0,(1/s)*R^t*(Y-T)) = (1/s)*Dot(R*N0,Y-T)
    // so
    //     Dot(R*N0,Y) = s*c0+Dot(R*N0,T)
    // The world plane has
    //     normal N1 = R*N0
    //     constant C1 = s*C0+Dot(R*N0,T) = s*C0+Dot(N1,T)

    NiPoint3 normal = m_kWorld.m_Rotate*m_kModelPlane.GetNormal();
    float fConstant = m_kWorld.m_fScale*m_kModelPlane.GetConstant() +
        normal*m_kWorld.m_Translate;
    m_kWorldPlane.SetNormal(normal);
    m_kWorldPlane.SetConstant(fConstant);

    IncRevisionID();
}
//---------------------------------------------------------------------------
void NiTextureEffect::UpdateWorldData ()
{
    NiDynamicEffect::UpdateWorldData();

    UpdateProjection();
}
//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiTextureEffect::CreateClone (
    NiCloningProcess& kCloning)
{
    NiTextureEffect* pEffect = new NiTextureEffect;
    assert( pEffect );
    CopyMembers(pEffect, kCloning);
    return pEffect;
}
//---------------------------------------------------------------------------
void NiTextureEffect::CopyMembers (NiTextureEffect* pDest,
    NiCloningProcess& kCloning)
{
    NiDynamicEffect::CopyMembers(pDest, kCloning);

    pDest->m_spTexture = m_spTexture;

    pDest->m_kModelProjMat = m_kModelProjMat;
    pDest->m_kModelProjTrans = m_kModelProjTrans;
    pDest->m_eFilter = m_eFilter;
    pDest->m_eClamp = m_eClamp;
    pDest->m_eTextureMode = m_eTextureMode;
    pDest->m_eCoordMode = m_eCoordMode;

    pDest->m_bPlaneEnable = m_bPlaneEnable;
    pDest->m_kModelPlane = m_kModelPlane;
    pDest->m_kWorldPlane = m_kWorldPlane;

    // The list m_illuminatedNodeList is not processed.  The application
    // has the responsibility for cloning the relationships between the
    // lights and nodes.

    pDest->m_sL = m_sL;
    pDest->m_sK = m_sK;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiTextureEffect::CreateObject()
{
    return new NiTextureEffect;
}
//---------------------------------------------------------------------------
void NiTextureEffect::LoadBinary (NiStream& stream)
{
    NiDynamicEffect::LoadBinary(stream);

    m_kModelProjMat.LoadBinary(stream);
    m_kModelProjTrans.LoadBinary(stream);
    NiStreamLoadEnum(stream,m_eFilter);
    NiStreamLoadEnum(stream,m_eClamp);
    NiStreamLoadEnum(stream,m_eTextureMode);
    NiStreamLoadEnum(stream,m_eCoordMode);

    // load image
    stream.ReadLinkID();    // m_spTexture
    
    NiBool bPlaneEnable;
    NiStreamLoadBinary(stream, bPlaneEnable);
    m_bPlaneEnable = (bPlaneEnable != 0);
    m_kModelPlane.LoadBinary(stream);
    
    NiStreamLoadBinary(stream, m_sL);
    NiStreamLoadBinary(stream, m_sK);

    if (stream.GetFileVersion() < NiStream::GetVersion(4, 1, 0, 16))
    {
        NiBool abManual[2];
        NiStreamLoadBinary(stream, abManual);
    }
}
//---------------------------------------------------------------------------
void NiTextureEffect::LinkObject (NiStream& stream)
{
    NiDynamicEffect::LinkObject(stream);

    // link image
    m_spTexture = (NiTexture*)stream.GetObjectFromLinkID();

    // Illuminated nodes will be linked by the nodes themselves.  They
    // should not be linked here (else you get a recursive loop).
}
//---------------------------------------------------------------------------
bool NiTextureEffect::RegisterStreamables (NiStream& stream)
{
    if ( !NiDynamicEffect::RegisterStreamables(stream) )
        return false;

    // register image
    if ( m_spTexture )
        m_spTexture->RegisterStreamables(stream);

    // Illuminated nodes are already registered by the nodes themselves.
    // They should not be registered here (else you get a recursive loop).

    return true;
}
//---------------------------------------------------------------------------
void NiTextureEffect::SaveBinary (NiStream& stream)
{
    NiDynamicEffect::SaveBinary(stream);

    // attributes
    m_kModelProjMat.SaveBinary(stream);
    m_kModelProjTrans.SaveBinary(stream);
    NiStreamSaveEnum(stream,m_eFilter);
    NiStreamSaveEnum(stream,m_eClamp);
    NiStreamSaveEnum(stream,m_eTextureMode);
    NiStreamSaveEnum(stream,m_eCoordMode);

    stream.SaveLinkID(m_spTexture);

    NiBool bPlaneEnable = m_bPlaneEnable;
    NiStreamSaveBinary(stream, bPlaneEnable);
    m_kModelPlane.SaveBinary(stream);

    NiStreamSaveBinary(stream, m_sL);
    NiStreamSaveBinary(stream, m_sK);
}
//---------------------------------------------------------------------------
bool NiTextureEffect::IsEqual (NiObject* pObject)
{
    if ( !NiDynamicEffect::IsEqual(pObject) )
        return false;

    NiTextureEffect* pEffect = (NiTextureEffect*) pObject;

    // attributes
    if ( pEffect->m_kModelProjMat != m_kModelProjMat ||
         pEffect->m_kModelProjTrans != m_kModelProjTrans ||
         pEffect->m_eFilter != m_eFilter ||
         pEffect->m_eClamp != m_eClamp ||
         pEffect->m_eTextureMode != m_eTextureMode ||
         pEffect->m_eCoordMode != m_eCoordMode ||
         pEffect->m_bPlaneEnable != m_bPlaneEnable ||
         pEffect->m_kModelPlane != m_kModelPlane ||
         pEffect->m_sL != m_sL ||
         pEffect->m_sK != m_sK )
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void NiTextureEffect::GetViewerStrings (NiTArray<char*>* pStrings)
{
    NiDynamicEffect::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiTextureEffect::m_RTTI.GetName()));

    pStrings->Add(m_kModelProjMat.GetViewerString("m_kModelProjMat"));
    pStrings->Add(m_kModelProjTrans.GetViewerString("m_kModelProjTrans"));
    pStrings->Add(GetViewerString("m_eTextureMode", m_eTextureMode));
    pStrings->Add(NiTexturingProperty::GetViewerString("m_eFilter", 
        m_eFilter));
    pStrings->Add(NiTexturingProperty::GetViewerString("m_eClamp", 
        m_eClamp));
    pStrings->Add(GetViewerString("m_eTextureMode", m_eTextureMode));
    pStrings->Add(GetViewerString("m_eCoordMode", m_eCoordMode));
    pStrings->Add(NiGetViewerString("m_bPlaneEnable", m_bPlaneEnable));
    pStrings->Add(m_kModelPlane.GetViewerString("m_kModelPlane"));
    pStrings->Add(NiGetViewerString("m_sL", m_sL));
    pStrings->Add(NiGetViewerString("m_sK", m_sK));
}
//---------------------------------------------------------------------------
char* NiTextureEffect::GetViewerString (const char* pPrefix,
    TextureType eMode)
{
    char* pString = new char[strlen(pPrefix) + 25];

    switch ( eMode )
    {
    case PROJECTED_LIGHT:
        sprintf(pString,"%s = PROJECTED_LIGHT",pPrefix);
        break;
    case PROJECTED_SHADOW:
        sprintf(pString,"%s = PROJECTED_SHADOW",pPrefix);
        break;
    case ENVIRONMENT_MAP:
        sprintf(pString,"%s = ENVIRONMENT_MAP",pPrefix);
        break;
    case FOG_MAP:
        sprintf(pString,"%s = FOG_MAP",pPrefix);
        break;
    }

    return pString;
}
//---------------------------------------------------------------------------
char* NiTextureEffect::GetViewerString (const char* pPrefix,
    CoordGenType eMode)
{
    char* pString = new char[strlen(pPrefix) + 25];

    switch ( eMode )
    {
    case WORLD_PARALLEL:
        sprintf(pString,"%s = WORLD_PARALLEL",pPrefix);
        break;
    case WORLD_PERSPECTIVE:
        sprintf(pString,"%s = WORLD_PERSPECTIVE",pPrefix);
        break;
    case SPHERE_MAP:
        sprintf(pString,"%s = SPHERE_MAP",pPrefix);
        break;
    case SPECULAR_CUBE_MAP:
        sprintf(pString,"%s = SPECULAR_CUBE_MAP",pPrefix);
        break;
    case DIFFUSE_CUBE_MAP:
        sprintf(pString,"%s = DIFFUSE_CUBE_MAP",pPrefix);
        break;
    }

    return pString;
}
//---------------------------------------------------------------------------
