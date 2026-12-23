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

#include "NiAccumulator.h"
#include "NiBool.h"
#include "NiCamera.h"
#include "NiPoint2.h"

NiImplementRTTI(NiCamera,NiAVObject);

const float NiCamera::ms_fProjEps = 1e-5f;
float NiCamera::ms_fMinNearPlaneDist = 0.1f;
float NiCamera::ms_fMaxFarNearRatio = 1e4f;

//---------------------------------------------------------------------------
NiCamera::NiCamera() :
    m_spScene(0),
    m_spRenderer(0),
    m_kScreenPolygons(5,5),
    m_kScreenTextures(5,5)
{
    m_uFlags = 0;

    // view frustum
    m_kViewFrustum.m_fNear = 1.0f;
    m_kViewFrustum.m_fFar = 2.0f;
    m_kViewFrustum.m_fTop = 0.5f;
    m_kViewFrustum.m_fBottom = -0.5f;
    m_kViewFrustum.m_fLeft = -0.5f;
    m_kViewFrustum.m_fRight = 0.5f;

    m_kViewFrustum.m_bOrtho = false;

    // view port:  assert(bottom < top && left < right)
    m_kPort.m_top = 1.0f;
    m_kPort.m_bottom = 0.0f;
    m_kPort.m_left = 0.0f;
    m_kPort.m_right = 1.0f;

    UpdateWorldData();   
    UpdateWorldBound();  
    
    // LOD adjustment for use by NiLODNode
    m_fLODAdjust = 1.0f;

    m_uiActivePlaneFlags = ALL_PLANES_FLAG;
}
//---------------------------------------------------------------------------
NiCamera::~NiCamera()
{
    unsigned int i = 0;
    for(; i < m_kScreenPolygons.GetSize(); i++)
        m_kScreenPolygons.SetAt(i,0);
    m_kScreenPolygons.RemoveAll();

    for(i = 0; i < m_kScreenTextures.GetSize(); i++)
        m_kScreenTextures.SetAt(i,0);
    m_kScreenTextures.RemoveAll();
}
//---------------------------------------------------------------------------
void NiCamera::Clear(unsigned int uiFlags)
{
    if (!m_spRenderer)
        return;

    m_spRenderer->ClearBuffer(&m_kPort, uiFlags);
}
//---------------------------------------------------------------------------
void NiCamera::Click()
{
    if (!m_spRenderer)
        return;

    // renderer camera port settings
    if (m_kViewFrustum.m_bOrtho)
    {
        // Not equipped to handle asymetric viewplanes at this point.
        // This affects culling-planes, portals, etc. Currently, there
        // is not a compelling reason for this feature.
        assert((m_kViewFrustum.m_fLeft + m_kViewFrustum.m_fRight) == 0.0f);
        assert((m_kViewFrustum.m_fTop + m_kViewFrustum.m_fBottom) == 0.0f);
    }
    
    m_spRenderer->SetCameraData(m_kWorld.m_Translate, m_kWorldDir, 
        m_kWorldUp, m_kWorldRight, m_kViewFrustum, m_kPort);

    m_spRenderer->BeginPaint();
    
    if (m_spScene && m_spScene->IsVisualObject())
    {   
        // Store the current sorter
        NiAccumulatorPtr spOriginalSorter = m_spRenderer->GetSorter();
        
        // Start the sorter if it exists
        if (spOriginalSorter)
        {
            // If the sorter fails to start, the set the sorter on the
            // renderer to NULL for the duration fo the Click pass
            if (!spOriginalSorter->StartAccumulating(this))
                m_spRenderer->SetSorter(NULL);
        }    

        m_spScene->CullShow(this);

        // were all planes reenabled?
        assert(m_uiActivePlaneFlags == ALL_PLANES_FLAG);

        // If there was an active sorter during the rendering pass, close it
        if (m_spRenderer->GetSorter())
            m_spRenderer->GetSorter()->FinishAccumulating();

        // restore the original sorter (in case we NULLed it out)
        m_spRenderer->SetSorter(spOriginalSorter);
    }

    DrawScreenPolys();
    DrawScreenTextures();
    
    m_spRenderer->EndPaint();
}
//---------------------------------------------------------------------------
void NiCamera::SwapBuffers()
{
    if (m_spRenderer)
        m_spRenderer->SwapBuffers();
}
//---------------------------------------------------------------------------
void NiCamera::SetCullingPlanes(NiFrustum& kFrustum)
{
    SetNearCullingPlane(kFrustum.m_fNear);
    SetFarCullingPlane(kFrustum.m_fFar);

    if (kFrustum.m_bOrtho)
    {
        // Set up for an ortho-parallel projection
        SetOrthoLeftCullingPlane(kFrustum.m_fLeft);
        SetOrthoRightCullingPlane(kFrustum.m_fRight);
        SetOrthoTopCullingPlane(kFrustum.m_fTop);
        SetOrthoBottomCullingPlane(kFrustum.m_fBottom);
    }
    else
    {
        SetLeftCullingPlane(kFrustum.m_fLeft);
        SetRightCullingPlane(kFrustum.m_fRight);
        SetTopCullingPlane(kFrustum.m_fTop);
        SetBottomCullingPlane(kFrustum.m_fBottom);
    }
}
//---------------------------------------------------------------------------
void NiCamera::SetOrthoLeftCullingPlane(float fLeft)
{
    NiPoint3 kDirOfProj = m_kWorldDir;

    NiPoint3 kNormal = kDirOfProj.Cross(m_kWorldUp);
    kNormal.Unitize();
    m_akCullingPlanes[LEFT_PLANE] = 
    NiPlane(kNormal, 
        m_kWorld.m_Translate + (fLeft * m_kWorldRight));
}
//---------------------------------------------------------------------------
void NiCamera::SetOrthoRightCullingPlane(float fRight)
{
    NiPoint3 kDirOfProj = m_kWorldDir;

    NiPoint3 kNormal = kDirOfProj.Cross(-m_kWorldUp);
    kNormal.Unitize();
    m_akCullingPlanes[RIGHT_PLANE] = 
    NiPlane(kNormal, 
        m_kWorld.m_Translate + (fRight * m_kWorldRight));
}
//---------------------------------------------------------------------------
void NiCamera::SetOrthoTopCullingPlane(float fTop)
{
    NiPoint3 kDirOfProj = m_kWorldDir;

    NiPoint3 kNormal = kDirOfProj.Cross(m_kWorldRight);
    kNormal.Unitize();
    m_akCullingPlanes[TOP_PLANE] = 
        NiPlane(kNormal, 
        m_kWorld.m_Translate + (fTop * m_kWorldUp));
}
//---------------------------------------------------------------------------
void NiCamera::SetOrthoBottomCullingPlane(float fBottom)
{
    NiPoint3 kDirOfProj = m_kWorldDir;

    NiPoint3 kNormal = kDirOfProj.Cross(-m_kWorldRight);
    kNormal.Unitize();
    m_akCullingPlanes[BOTTOM_PLANE] =
        NiPlane(kNormal, 
        m_kWorld.m_Translate + (fBottom * m_kWorldUp));
}
//---------------------------------------------------------------------------
void NiCamera::SetNearCullingPlane(float fNear)
{
    NiPoint3 kPoint = m_kWorld.m_Translate + fNear * m_kWorldDir;
    m_akCullingPlanes[NEAR_PLANE] = NiPlane(m_kWorldDir,kPoint);
}
//---------------------------------------------------------------------------
void NiCamera::SetFarCullingPlane(float fFar)
{
    NiPoint3 kPoint = m_kWorld.m_Translate + fFar * m_kWorldDir;
    m_akCullingPlanes[FAR_PLANE] = NiPlane(-m_kWorldDir,kPoint);
}
//---------------------------------------------------------------------------
void NiCamera::SetLeftCullingPlane(float fLeft)
{
    NiPoint3 kTmp = fLeft * m_kWorldRight + m_kWorldDir;// vector to left edge
    NiPoint3 kNormal = kTmp.Cross(m_kWorldUp);
    kNormal.Unitize();
    m_akCullingPlanes[LEFT_PLANE] = NiPlane(kNormal, m_kWorld.m_Translate);
}
//---------------------------------------------------------------------------
void NiCamera::SetRightCullingPlane(float fRight)
{
    NiPoint3 kTmp = fRight * m_kWorldRight + m_kWorldDir;// vector to rt edge
    NiPoint3 kNormal = kTmp.Cross(-m_kWorldUp);
    kNormal.Unitize();
    m_akCullingPlanes[RIGHT_PLANE] = NiPlane(kNormal, m_kWorld.m_Translate);
}
//---------------------------------------------------------------------------
void NiCamera::SetTopCullingPlane(float fTop)
{
    NiPoint3 kTmp = fTop*m_kWorldUp+m_kWorldDir;// vector to top edge
    NiPoint3 kNormal = kTmp.Cross(m_kWorldRight);
    kNormal.Unitize();
    m_akCullingPlanes[TOP_PLANE] = NiPlane(kNormal, m_kWorld.m_Translate);
}
//---------------------------------------------------------------------------
void NiCamera::SetBottomCullingPlane(float fBottom)
{
    NiPoint3 kTmp = fBottom*m_kWorldUp+m_kWorldDir;// vector to bottom edge
    NiPoint3 kNormal = kTmp.Cross(-m_kWorldRight);
    kNormal.Unitize();
    m_akCullingPlanes[BOTTOM_PLANE] = NiPlane(kNormal, m_kWorld.m_Translate);
}
//---------------------------------------------------------------------------
void NiCamera::UpdateWorldData()
{
    NiAVObject::UpdateWorldData();

    // update camera direction, up, and right
    m_kWorld.m_Rotate.GetCol(0, m_kWorldDir);
    m_kWorld.m_Rotate.GetCol(1, m_kWorldUp);
    m_kWorld.m_Rotate.GetCol(2, m_kWorldRight);

    // update the camera clipping planes
    SetCullingPlanes(m_kViewFrustum);

    // compute world to camera matrix
    WorldToCameraMatrix();
}
//---------------------------------------------------------------------------
void NiCamera::UpdateWorldBound()
{
    m_kWorldBound.SetCenter(m_kWorld.m_Translate);
}
//---------------------------------------------------------------------------
void NiCamera::WorldToCameraMatrix()
{
    // Added To Main for Apps To Project World Pts to Screen Pts.

    // world-to-view coordinate matrix
    //   row 0 = [m_wvpuxn  -m_wvpuxn*cloc]
    //   row 1 = [m_wvpu    -m_wvpu*cloc  ]
    //   row 2 = [m_wvpn    -m_wvpn*cloc  ]
    //   row 3 = [0 0 0 1]
    float v03 = -m_kWorldRight * m_kWorld.m_Translate;
    float v13 = -m_kWorldUp * m_kWorld.m_Translate;
    float v23 = -m_kWorldDir * m_kWorld.m_Translate;
    
    // various temporary quantities
    float fRpL = m_kViewFrustum.m_fRight + m_kViewFrustum.m_fLeft;
    float fTpB = m_kViewFrustum.m_fTop + m_kViewFrustum.m_fBottom;
    float fRmL = 1.0f / (m_kViewFrustum.m_fRight - m_kViewFrustum.m_fLeft);
    float fTmB = 1.0f / (m_kViewFrustum.m_fTop - m_kViewFrustum.m_fBottom);
    float fFmN = 1.0f / (m_kViewFrustum.m_fFar - m_kViewFrustum.m_fNear);

    m_fTwoDivRmL = 2.0f * fRmL;
    m_fTwoDivTmB = 2.0f * fTmB;

    if (m_kViewFrustum.m_bOrtho)
    {
        // Parallel Projections

        // view-to-screen projection matrix (includes shearing)
        //   p01 = p02 = p10 = p12 = p20 = p21 = p30 = p31 = p32 = 0
        //   p33 = 1
        float p00 = 2.0f * fRmL;
        float p03 = fRpL * fRmL;
        float p11 = 2.0f * fTmB;
        float p13 = fTpB * fTmB;
        float p22 = fFmN; 
        float p23 = -m_kViewFrustum.m_fNear / fFmN; 

        // world-to-camera matrix = proj_matrix * view_matrix
        m_aafWorldToCam[0][0] = p00 * m_kWorldRight.x;
        m_aafWorldToCam[0][1] = p00 * m_kWorldRight.y;
        m_aafWorldToCam[0][2] = p00 * m_kWorldRight.z;
        m_aafWorldToCam[0][3] = p00 * v03 + p03;
        m_aafWorldToCam[1][0] = p11 * m_kWorldUp.x;
        m_aafWorldToCam[1][1] = p11 * m_kWorldUp.y;
        m_aafWorldToCam[1][2] = p11 * m_kWorldUp.z;
        m_aafWorldToCam[1][3] = p11 * v13 + p13;
        m_aafWorldToCam[2][0] = p22 * m_kWorldDir.x;
        m_aafWorldToCam[2][1] = p22 * m_kWorldDir.y;
        m_aafWorldToCam[2][2] = p22 * m_kWorldDir.z;
        m_aafWorldToCam[2][3] = p22 * v23 + p23;
        m_aafWorldToCam[3][0] = 0;
        m_aafWorldToCam[3][1] = 0;
        m_aafWorldToCam[3][2] = 0;
        m_aafWorldToCam[3][3] = 1;
    }
    else
    {
        // view-to-screen projection matrix (includes shearing)
        //   p01 = p03 = p10 = p13 = p20 = p21 = p30 = p31 = 0
        //   p32 = 1
        float p00 = 2.0f * fRmL;
        float p02 = -fRpL * fRmL;
        float p11 = 2.0f * fTmB;
        float p12 = -fTpB * fTmB;
        float p22 = m_kViewFrustum.m_fFar * fFmN;
        float p23 = -m_kViewFrustum.m_fNear * m_kViewFrustum.m_fFar*fFmN;

        // world-to-camera matrix = proj_matrix * view_matrix
        m_aafWorldToCam[0][0] = p00 * m_kWorldRight.x + p02 * m_kWorldDir.x;
        m_aafWorldToCam[0][1] = p00 * m_kWorldRight.y + p02 * m_kWorldDir.y;
        m_aafWorldToCam[0][2] = p00 * m_kWorldRight.z + p02 * m_kWorldDir.z;
        m_aafWorldToCam[0][3] = p00 * v03 +p02*v23;
        m_aafWorldToCam[1][0] = p11 * m_kWorldUp.x + p12 * m_kWorldDir.x;
        m_aafWorldToCam[1][1] = p11 * m_kWorldUp.y + p12 * m_kWorldDir.y;
        m_aafWorldToCam[1][2] = p11 * m_kWorldUp.z + p12 * m_kWorldDir.z;
        m_aafWorldToCam[1][3] = p11 * v13 + p12 * v23;
        m_aafWorldToCam[2][0] = p22 * m_kWorldDir.x;
        m_aafWorldToCam[2][1] = p22 * m_kWorldDir.y;
        m_aafWorldToCam[2][2] = p22 * m_kWorldDir.z;
        m_aafWorldToCam[2][3] = p22 * v23 +p23;
        m_aafWorldToCam[3][0] = m_kWorldDir.x;
        m_aafWorldToCam[3][1] = m_kWorldDir.y;
        m_aafWorldToCam[3][2] = m_kWorldDir.z;
        m_aafWorldToCam[3][3] = v23;
    }
}
//---------------------------------------------------------------------------
void NiCamera::ScreenSpaceBoundBound(const NiBound& kSBound, 
    NiPoint3& kMinBound, NiPoint3& kMaxBound) const
{
    NiPoint3 kCenter = kSBound.GetCenter();
    float fRadius = kSBound.GetRadius();
    NiPoint3 kCSmLoc = kCenter - m_kWorld.m_Translate;
    
    // Z bounds
    float fInvFmN = 1.0f / (m_kViewFrustum.m_fFar - m_kViewFrustum.m_fNear);
    float fMinZ = kCSmLoc * m_kWorldDir - m_kViewFrustum.m_fNear;
    float fMaxZ = fMinZ + fRadius;
    fMinZ -= fRadius;
    
    if (m_kViewFrustum.m_bOrtho)
    {
        kMinBound.z = 0.0f;
        kMaxBound.z = 0.0f;
    }
    else
    {
        kMinBound.z = fMinZ * fInvFmN;
        kMaxBound.z = fMaxZ * fInvFmN;
    }

    // min X kBound
    NiPoint3 kSphereRight = fRadius*kCSmLoc.UnitCross(m_kWorldUp);
    NiPoint3 kTmp = kCenter - kSphereRight;
    float w = kTmp.x * m_aafWorldToCam[3][0] +
              kTmp.y * m_aafWorldToCam[3][1] +
              kTmp.z * m_aafWorldToCam[3][2] +
              m_aafWorldToCam[3][3];
    if (w > ms_fProjEps)
    {
        kMinBound.x = kTmp.x * m_aafWorldToCam[0][0] +
                     kTmp.y * m_aafWorldToCam[0][1] +
                     kTmp.z * m_aafWorldToCam[0][2] +
                     m_aafWorldToCam[0][3];
        kMinBound.x /= w;
    }
    else
    {
        kMinBound.x = kMinBound.y = -1.0f; 
        kMaxBound.x = kMaxBound.y = 1.0f; 
        
        if (kMinBound.z < 0.0f)
        {
            kMinBound.z = 0.0f;
            if (kMaxBound.z < 0.0f)
                kMaxBound.z = 0.0f;
            else if (kMaxBound.z > 1.0f)
                kMaxBound.z = 1.0f;
        }
        else if (kMaxBound.z > 1.0f)
        {
            kMaxBound.z = 1.0f;
            if (kMinBound.z > 1.0f)
                kMinBound.z = 1.0f;
        }
        return;
    }
    
    // max X kBound
    kTmp = kCenter + kSphereRight;
    w = kTmp.x * m_aafWorldToCam[3][0] +
        kTmp.y * m_aafWorldToCam[3][1] +
        kTmp.z * m_aafWorldToCam[3][2] +
        m_aafWorldToCam[3][3];
    if (w > ms_fProjEps)
    {
        kMaxBound.x = kTmp.x * m_aafWorldToCam[0][0] +
                     kTmp.y * m_aafWorldToCam[0][1] +
                     kTmp.z * m_aafWorldToCam[0][2] +
                     m_aafWorldToCam[0][3];
        kMaxBound.x /= w;
    }
    else
    {
        kMinBound.x = kMinBound.y = -1.0f; 
        kMaxBound.x = kMaxBound.y = 1.0f; 
        
        if (kMinBound.z < 0.0f)
        {
            kMinBound.z = 0.0f;
            if (kMaxBound.z < 0.0f)
                kMaxBound.z = 0.0f;
            else if (kMaxBound.z > 1.0f)
                kMaxBound.z = 1.0f;
        }
        else if (kMaxBound.z > 1.0f)
        {
            kMaxBound.z = 1.0f;
            if (kMinBound.z > 1.0f)
                kMinBound.z = 1.0f;
        }
        return;
    }
    
    // min Y kBound
    NiPoint3 sphereUp = fRadius * m_kWorldRight.UnitCross(kCSmLoc);
    kTmp = kCenter - sphereUp;
    w = kTmp.x * m_aafWorldToCam[3][0] +
        kTmp.y * m_aafWorldToCam[3][1] +
        kTmp.z * m_aafWorldToCam[3][2] +
        m_aafWorldToCam[3][3];
    if (w > ms_fProjEps)
    {
        kMinBound.y = kTmp.x * m_aafWorldToCam[1][0] +
                     kTmp.y * m_aafWorldToCam[1][1] +
                     kTmp.z * m_aafWorldToCam[1][2] +
                     m_aafWorldToCam[1][3];
        kMinBound.y /= w;
    }
    else
    {
        kMinBound.x = kMinBound.y = -1.0f; 
        kMaxBound.x = kMaxBound.y = 1.0f; 
        
        if (kMinBound.z < 0.0f)
        {
            kMinBound.z = 0.0f;
            if (kMaxBound.z < 0.0f)
                kMaxBound.z = 0.0f;
            else if (kMaxBound.z > 1.0f)
                kMaxBound.z = 1.0f;
        }
        else if (kMaxBound.z > 1.0f)
        {
            kMaxBound.z = 1.0f;
            if (kMinBound.z > 1.0f)
                kMinBound.z = 1.0f;
        }
        return;
    }
    
    // max Y kBound
    kTmp = kCenter + sphereUp;
    w = kTmp.x * m_aafWorldToCam[3][0] +
        kTmp.y * m_aafWorldToCam[3][1] +
        kTmp.z * m_aafWorldToCam[3][2] +
        m_aafWorldToCam[3][3];
    if (w > ms_fProjEps)
    {
        kMaxBound.y = kTmp.x * m_aafWorldToCam[1][0] +
                     kTmp.y * m_aafWorldToCam[1][1] +
                     kTmp.z * m_aafWorldToCam[1][2] +
                     m_aafWorldToCam[1][3];
        kMaxBound.y /= w;
    }
    else
    {
        kMinBound.x = kMinBound.y = -1.0f; 
        kMaxBound.x = kMaxBound.y = 1.0f; 
        
        if (kMinBound.z < 0.0f)
        {
            kMinBound.z = 0.0f;
            if (kMaxBound.z < 0.0f)
                kMaxBound.z = 0.0f;
            else if (kMaxBound.z > 1.0f)
                kMaxBound.z = 1.0f;
        }
        else if (kMaxBound.z > 1.0f)
        {
            kMaxBound.z = 1.0f;
            if (kMinBound.z > 1.0f)
                kMinBound.z = 1.0f;
        }
        return;
    }
    
    if (kMinBound.x < -1.0f)
    {
        kMinBound.x = -1.0f;
        if (kMaxBound.x < -1.0f)
            kMaxBound.x = -1.0f;
        else if (kMaxBound.x > 1.0f)
            kMaxBound.x = 1.0f;
    }
    else if (kMaxBound.x > 1.0f)
    {
        kMaxBound.x = 1.0f;
        if (kMinBound.x > 1.0f)
            kMinBound.x = 1.0f;
    }
    
    if (kMinBound.y < -1.0f)
    {
        kMinBound.y = -1.0f;
        if (kMaxBound.y < -1.0f)
            kMaxBound.y = -1.0f;
        else if (kMaxBound.y > 1.0f)
            kMaxBound.y = 1.0f;
    }
    else if (kMaxBound.y > 1.0f)
    {
        kMaxBound.y = 1.0f;
        if (kMinBound.y > 1.0f)
            kMinBound.y = 1.0f;
    }
    
    if (kMinBound.z < 0.0f)
    {
        kMinBound.z = 0.0f;
        if (kMaxBound.z < 0.0f)
            kMaxBound.z = 0.0f;
        else if (kMaxBound.z > 1.0f)
            kMaxBound.z = 1.0f;
    }
    else if (kMaxBound.z > 1.0f)
    {
        kMaxBound.z = 1.0f;
        if (kMinBound.z > 1.0f)
            kMinBound.z = 1.0f;
    }
}
//---------------------------------------------------------------------------
void NiCamera::ScreenSpaceBoundSize(const NiBound& kSBound, 
    NiPoint2& kBoundSize) const
{
    // Unlike the 3d version of this function, this one does not clip
    // the results.
    float fBoundViewDist = (kSBound.GetCenter() - m_kWorld.m_Translate) * 
        m_kWorldDir;

    if (fBoundViewDist < ms_fProjEps)
    {
        if (fBoundViewDist > -ms_fProjEps)
        {
            kBoundSize.x = FLT_MAX;
            kBoundSize.y = FLT_MAX;
            return;
        }
        fBoundViewDist = -fBoundViewDist;
    }
    
    float fRatio;

    if (m_kViewFrustum.m_bOrtho)
    {
        fRatio = kSBound.GetRadius();
    }
    else
    {
        fRatio = kSBound.GetRadius() / fBoundViewDist;
    }

    kBoundSize.x = fRatio * m_fTwoDivRmL;
    kBoundSize.y = fRatio * m_fTwoDivTmB;
}
//---------------------------------------------------------------------------
bool NiCamera::WorldPtToScreenPt(const NiPoint3& pt, float &fBx, float &fBy)
    const
{
    // project wPts into sPts
    const float fx = pt.x, fy = pt.y, fz = pt.z;
    float fW = fx * m_aafWorldToCam[3][0] +
        fy * m_aafWorldToCam[3][1] +
        fz * m_aafWorldToCam[3][2] +
        m_aafWorldToCam[3][3];

    if (fW > ms_fProjEps)
    {
        fW = 1.0f / fW;

        fBx = fx * m_aafWorldToCam[0][0] +
              fy * m_aafWorldToCam[0][1] +
              fz * m_aafWorldToCam[0][2] +
              m_aafWorldToCam[0][3];
        fBy = fx * m_aafWorldToCam[1][0] +
              fy * m_aafWorldToCam[1][1] +
              fz * m_aafWorldToCam[1][2] +
              m_aafWorldToCam[1][3];
    
        fBx = fBx * fW;
        fBy = fBy * fW;

        // if on screen, then return buffer point
        if (fBx >= -1.0f && fBx <= 1.0f &&
           fBy >= -1.0f && fBy <= 1.0f)
        {
            fBx *= (m_kPort.m_right - m_kPort.m_left) * 0.5f;
            fBy *= (m_kPort.m_top - m_kPort.m_bottom) * 0.5f;

            fBx += (m_kPort.m_right + m_kPort.m_left) * 0.5f;
            fBy += (m_kPort.m_top + m_kPort.m_bottom) * 0.5f;
            return true;
        }
        else
        {
            return false;
        }
    }
    else
    {
        return false;
    }
}
//---------------------------------------------------------------------------
bool NiCamera::FitNearAndFarToBound(const NiBound& kBound)
{
    const NiPoint3& kCenter = kBound.GetCenter();
    
    // these are signed distances
    float fDistToCenter = (kCenter - m_kWorld.m_Translate) * m_kWorldDir;

    float fMinDist = fDistToCenter - kBound.GetRadius();
    float fMaxDist = fDistToCenter + kBound.GetRadius();

    if (fMaxDist <= 0.0f)
        return false;

    if (fMinDist < (fMaxDist / ms_fMaxFarNearRatio))
        fMinDist = fMaxDist / ms_fMaxFarNearRatio;

    if (fMinDist < ms_fMinNearPlaneDist)
        fMinDist = ms_fMinNearPlaneDist;

    m_kViewFrustum.m_fNear = fMinDist;
    m_kViewFrustum.m_fFar = fMaxDist;

    MarkScreenPolysAsChanged();

    UpdateWorldData();
    UpdateWorldBound();

    return true;
}
//---------------------------------------------------------------------------
bool NiCamera::LookAtWorldPoint(const NiPoint3& kWorldPt, 
    const NiPoint3& kWorldUp)
{
    NiNode* pkParent = GetParent();

    NiPoint3 kDir = GetWorldLocation() - kWorldPt;

    if (kDir.SqrLength() < 1e-10f)
        return false;

    kDir.Unitize();

    NiPoint3 kRight = kWorldUp.UnitCross(kDir);
    
    // will either be unit length or zero
    if (kRight.SqrLength() < 0.5f)
        return false;

    NiPoint3 kUp = kDir.UnitCross(kRight);

    // will either be unit length or zero
    if (kUp.SqrLength() < 0.5f)
        return false;

    // Directly create the rotation matrix using column vectors
    NiMatrix3 kRot = NiMatrix3(-kDir, kUp, kRight);
    if (pkParent)
    {
        kRot = pkParent->GetWorldRotate().TransposeTimes(kRot);
    }

    SetRotate(kRot);
    UpdateWorldData();
    UpdateWorldBound();

    return true;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// picking - transformation from screen to world space
//---------------------------------------------------------------------------
bool NiCamera::MapBufferPointToViewPoint(float fBx, float fBy, 
    float& fVx, float& fVy) const
{
    float px = (fBx - m_kPort.m_left)   / (m_kPort.m_right - m_kPort.m_left);
    float py = (fBy - m_kPort.m_bottom) / (m_kPort.m_top - m_kPort.m_bottom);
    fVx = m_kViewFrustum.m_fLeft + px * 
        (m_kViewFrustum.m_fRight - m_kViewFrustum.m_fLeft);
    fVy = m_kViewFrustum.m_fBottom + py * 
        (m_kViewFrustum.m_fTop - m_kViewFrustum.m_fBottom);

    if (fBx > m_kPort.m_right || fBx < m_kPort.m_left || 
        fBy > m_kPort.m_top || fBy < m_kPort.m_bottom)
    {
        return false;
    }
    else
    {
        return true;
    }
}
//---------------------------------------------------------------------------
bool NiCamera::ViewPointToRay(float fVx, float fVy, NiPoint3& kOrigin,
    NiPoint3& kDir) const
{
    // assumes worlddata for camera is current!
    if (m_kViewFrustum.m_bOrtho)
    {
        kDir = GetWorldDirection();
        kDir.Unitize();
       
        kOrigin = GetWorldLocation() + 
            GetWorldRightVector() * fVx + 
            GetWorldUpVector() * fVy;

        // This code handles the shift caused by a non symetric viewplane.
        float fLRShift = 
            -(m_kViewFrustum.m_fLeft + m_kViewFrustum.m_fRight);
        float fTBShift = 
            -(m_kViewFrustum.m_fTop + m_kViewFrustum.m_fBottom);

        kOrigin = kOrigin +
            (GetWorldRightVector() * fLRShift) +
            (GetWorldUpVector() * fTBShift);
    }
    else
    {
        kDir = GetWorldDirection() + 
            GetWorldRightVector() * fVx + 
            GetWorldUpVector() * fVy;
        kDir.Unitize();

        kOrigin = GetWorldLocation();
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiCamera::WindowPointToRay(long lWx, long lWy,
    NiPoint3& kOrigin, NiPoint3& kDir) const
{
    NiRenderer* pkRend = m_spRenderer;
    if (!pkRend)
        return false;

    // convert screen coordinates to view plane coordinates[0.0,1.0]
    // convert display coordinates to view plane coordinates[0.0,1.0]
    float fBx, fBy;
    if (!pkRend->MapWindowPointToBufferPoint((unsigned int)lWx,
         (unsigned int)lWy,fBx,fBy))
        return false;

    float fVx, fVy;
    // convert view plane coordinates[0.0,1.0] to world view plane coordinates
    if (!MapBufferPointToViewPoint(fBx,fBy,fVx,fVy))
        return false;

    // convert world view plane coordinates to ray with kDir and kOrigin
    // kDir: camera world location to view plane coordinate
    // kOrigin: camera world location
    return ViewPointToRay(fVx,fVy,kOrigin,kDir);
}
//---------------------------------------------------------------------------
void NiCamera::DetachScreenPoly(NiScreenPolygon* pkPoly)
{
    for (unsigned int i = 0; i < m_kScreenPolygons.GetSize(); i++)
    {
        if (m_kScreenPolygons.GetAt(i) == pkPoly)
        {
            m_kScreenPolygons.SetAt(i,0);
            break;
        }
    }
}
//---------------------------------------------------------------------------
void NiCamera::DrawScreenPolys()
{
    //  Must be inside a BeginPaint/EndPaint pair....
    for (unsigned int i = 0; i < m_kScreenPolygons.GetSize(); i++)
    {
        if (m_kScreenPolygons.GetAt(i))
            m_kScreenPolygons.GetAt(i)->Draw(m_spRenderer);
    }
}
//---------------------------------------------------------------------------
void NiCamera::MarkScreenPolysAsChanged()
{
    for (unsigned int i = 0; i < m_kScreenPolygons.GetSize(); i++)
    {
        NiScreenPolygon* pkPoly = m_kScreenPolygons.GetAt(i);
        if (pkPoly)
            pkPoly->MarkAsChanged(NiScreenPolygon::VERTEX_MASK);
    }
}
//---------------------------------------------------------------------------
void NiCamera::DetachScreenTexture(NiScreenTexture* pkTexture)
{
    for (unsigned int i = 0; i < m_kScreenTextures.GetSize(); i++)
    {
        if (m_kScreenTextures.GetAt(i) == pkTexture)
        {
            m_kScreenTextures.SetAt(i,0);
            break;
        }
    }
}
//---------------------------------------------------------------------------
void NiCamera::DrawScreenTextures()
{
    //  Must be inside a BeginPaint/EndPaint pair....
    for (unsigned int i = 0; i < m_kScreenTextures.GetSize(); i++)
    {
        if (m_kScreenTextures.GetAt(i))
            m_kScreenTextures.GetAt(i)->Draw(m_spRenderer);
    }
}
//---------------------------------------------------------------------------
void NiCamera::PurgeRendererData(NiRenderer* pkRenderer)
{
    NiAVObject::PurgeRendererData(pkRenderer);

    unsigned int i = 0;
    for (; i < m_kScreenPolygons.GetSize(); i++)
    {
        NiScreenPolygon* pkScreenPoly = m_kScreenPolygons.GetAt(i);
        if (pkScreenPoly)
            pkRenderer->PurgeScreenPolygon(pkScreenPoly);
    }

    for (i = 0; i < m_kScreenTextures.GetSize(); i++)
    {
        NiScreenTexture* pkScreenTexture = m_kScreenTextures.GetAt(i);
        if (pkScreenTexture)
            pkRenderer->PurgeScreenTextureRendererData(pkScreenTexture);
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiCamera::CreateClone(
    NiCloningProcess& kCloning)
{
    NiCamera* pkCamera = new NiCamera;
    assert(pkCamera);
    CopyMembers(pkCamera, kCloning);
    return pkCamera;
}
//---------------------------------------------------------------------------
void NiCamera::CopyMembers(NiCamera* pkDest,
    NiCloningProcess& kCloning)
{
    NiAVObject::CopyMembers(pkDest, kCloning);

    pkDest->m_uFlags = m_uFlags;

    memcpy(pkDest->m_aafWorldToCam, m_aafWorldToCam, 16 * sizeof(float));
    pkDest->m_kWorld.m_Translate = m_kWorld.m_Translate;
    pkDest->m_kWorldDir = m_kWorldDir;
    pkDest->m_kWorldUp = m_kWorldUp;
    pkDest->m_kWorldRight = m_kWorldRight;
    pkDest->m_kViewFrustum = m_kViewFrustum;
    pkDest->m_kPort = m_kPort;
    pkDest->m_fLODAdjust = m_fLODAdjust;

    unsigned int i = 0;
    for (; i < MAX_PLANES; i++)
    {
        pkDest->m_akCullingPlanes[i] = m_akCullingPlanes[i];
    }

    pkDest->m_kScreenPolygons.SetSize(m_kScreenPolygons.GetSize());
    pkDest->m_kScreenPolygons.SetGrowBy(m_kScreenPolygons.GetGrowBy());
    for (i = 0; i < m_kScreenPolygons.GetSize(); i++)
    {
        NiScreenPolygonPtr spPoly = m_kScreenPolygons.GetAt(i);
        if (spPoly)
        {
            NiScreenPolygon* pkClone =
                (NiScreenPolygon*) spPoly->CreateClone(kCloning);
            assert(pkClone);
            pkDest->m_kScreenPolygons.SetAt(i, pkClone);
        }
        else
        {
            pkDest->m_kScreenPolygons.SetAt(i, 0);
        }
    }

    pkDest->m_kScreenTextures.SetSize(m_kScreenTextures.GetSize());
    pkDest->m_kScreenTextures.SetGrowBy(m_kScreenTextures.GetGrowBy());
    for (i = 0; i < m_kScreenTextures.GetSize(); i++)
    {
        NiScreenTexturePtr spTexture = m_kScreenTextures.GetAt(i);
        if (spTexture)
        {
            NiScreenTexture* pkClone =
                (NiScreenTexture*) spTexture->CreateClone(kCloning);
            assert(pkClone);
            pkDest->m_kScreenTextures.SetAt(i, pkClone);
        }
        else
        {
            pkDest->m_kScreenTextures.SetAt(i, 0);
        }
    }

    // application is responsible for setting these
    pkDest->m_spScene = 0;
    pkDest->m_spRenderer = 0;
}
//---------------------------------------------------------------------------
void NiCamera::ProcessClone(NiCloningProcess& kCloning)
{
    NiAVObject::ProcessClone(kCloning);

    unsigned int ui;
    for (ui = 0; ui < m_kScreenPolygons.GetSize(); ui++)
    {
        NiScreenPolygon* pkPoly = m_kScreenPolygons.GetAt(ui);
        if (pkPoly)
        {
            pkPoly->ProcessClone(kCloning);
        }
    }
    for (ui = 0; ui < m_kScreenTextures.GetSize(); ui++)
    {
        NiScreenTexture* pkTexture = m_kScreenTextures.GetAt(ui);
        if (pkTexture)
        {
            pkTexture->ProcessClone(kCloning);
        }
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiCamera::CreateObject()
{
    return new NiCamera;
}
//---------------------------------------------------------------------------
void NiCamera::LoadBinary(NiStream& kStream)
{
    NiAVObject::LoadBinary(kStream);

// --- Begin NIF conversion code
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 0, 1, 2))
    {
        // Grab flag array
        m_uFlags = kStream.GetLastNiAVObjectFlags();

        // Shift off bits used by NiAVObject
        m_uFlags >>= NiAVObject::MAX_POS;

        // Zero out bits unused by NiCamera
        m_uFlags &= ((1 << MAX_POS) - 1);
    }
    else
    {
        NiStreamLoadBinary(kStream, m_uFlags);
    }
// --- End NIF conversion code

    // view frustum
    NiStreamLoadBinary(kStream, m_kViewFrustum.m_fLeft);
    NiStreamLoadBinary(kStream, m_kViewFrustum.m_fRight);
    NiStreamLoadBinary(kStream, m_kViewFrustum.m_fTop);
    NiStreamLoadBinary(kStream, m_kViewFrustum.m_fBottom);
    NiStreamLoadBinary(kStream, m_kViewFrustum.m_fNear);
    NiStreamLoadBinary(kStream, m_kViewFrustum.m_fFar);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 0, 1, 5))
    {
        // Pre-10.0.1.5 are perspective cameras.
        m_kViewFrustum.m_bOrtho = false;
    }
    else
    {
        NiBool kValue;
        NiStreamLoadBinary(kStream, kValue);
        m_kViewFrustum.m_bOrtho = (kValue != 0);
    }

    // view port
    NiStreamLoadBinary(kStream, m_kPort.m_left);
    NiStreamLoadBinary(kStream, m_kPort.m_right);
    NiStreamLoadBinary(kStream, m_kPort.m_top);
    NiStreamLoadBinary(kStream, m_kPort.m_bottom);

    // LOD adjustment for NiLODNode
    NiStreamLoadBinary(kStream, m_fLODAdjust);

    kStream.ReadLinkID();   // m_spScene

    // screen-space polygons
    kStream.ReadMultipleLinkIDs();  // m_kScreenPolygons

    if (kStream.GetFileVersion() >= NiStream::GetVersion(4, 1, 0, 4))
    {
        // screen-space textures
        kStream.ReadMultipleLinkIDs();  // m_kScreenTextures

        if (kStream.GetFileVersion() >= NiStream::GetVersion(10, 0, 1, 7) &&
            kStream.GetFileVersion() < NiStream::GetVersion(10, 0, 1, 15))
        {
            // screen-space geometry
            kStream.ReadMultipleLinkIDs();  // m_kScreenGeometry
        }
    }
}
//---------------------------------------------------------------------------
void NiCamera::LinkObject(NiStream& kStream)
{
    NiAVObject::LinkObject(kStream);

    // link scene graph
    m_spScene = (NiNode*) kStream.GetObjectFromLinkID();

    // link screen polygons
    unsigned int i;
    unsigned int uiSize = kStream.GetNumberOfLinkIDs();
    for (i = 0; i < uiSize; i++)
    {
        NiScreenPolygon* pkPoly =
            (NiScreenPolygon*) kStream.GetObjectFromLinkID();
        m_kScreenPolygons.Add(pkPoly);
    }
    if (kStream.GetFileVersion() >= NiStream::GetVersion(4, 1, 0, 4))
    {
        // link screen textures
        uiSize = kStream.GetNumberOfLinkIDs();
        for (i = 0; i < uiSize; i++)
        {
            NiScreenTexture* pkTexture =
                (NiScreenTexture*) kStream.GetObjectFromLinkID();
            m_kScreenTextures.Add(pkTexture);
        }

        if (kStream.GetFileVersion() >= NiStream::GetVersion(10, 0, 1, 7) &&
            kStream.GetFileVersion() < NiStream::GetVersion(10, 0, 1, 15))
        {
            // link screen geometry
            uiSize = kStream.GetNumberOfLinkIDs();
            for (i = 0; i < uiSize; i++)
            {
                kStream.GetObjectFromLinkID();
            }
        }
    }
}
//---------------------------------------------------------------------------
bool NiCamera::RegisterStreamables(NiStream& kStream)
{
    if (!NiAVObject::RegisterStreamables(kStream))
        return false;

    // register scene graph
    if (m_spScene)
        m_spScene->RegisterStreamables(kStream);

    // register screen polygons
    unsigned int i;
    for (i = 0; i < m_kScreenPolygons.GetSize(); i++)
    {
        NiScreenPolygon* pkPoly = m_kScreenPolygons.GetAt(i);
        if (pkPoly)
            pkPoly->RegisterStreamables(kStream);
    }

    // register screen textures
    for (i = 0; i < m_kScreenTextures.GetSize(); i++)
    {
        NiScreenTexture* pkTexture = m_kScreenTextures.GetAt(i);
        if (pkTexture)
            pkTexture->RegisterStreamables(kStream);
    }

    return true;
}
//---------------------------------------------------------------------------
void NiCamera::SaveBinary(NiStream& kStream)
{
    NiAVObject::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_uFlags);

    // view frustum
    NiStreamSaveBinary(kStream, m_kViewFrustum.m_fLeft);
    NiStreamSaveBinary(kStream, m_kViewFrustum.m_fRight);
    NiStreamSaveBinary(kStream, m_kViewFrustum.m_fTop);
    NiStreamSaveBinary(kStream, m_kViewFrustum.m_fBottom);
    NiStreamSaveBinary(kStream, m_kViewFrustum.m_fNear);
    NiStreamSaveBinary(kStream, m_kViewFrustum.m_fFar);
    NiBool bOrtho = m_kViewFrustum.m_bOrtho;
    NiStreamSaveBinary(kStream, bOrtho);

    // view port
    NiStreamSaveBinary(kStream, m_kPort.m_left);
    NiStreamSaveBinary(kStream, m_kPort.m_right);
    NiStreamSaveBinary(kStream, m_kPort.m_top);
    NiStreamSaveBinary(kStream, m_kPort.m_bottom);

    // LOD adjustment for NiLODNode
    NiStreamSaveBinary(kStream, m_fLODAdjust);

    // pointer types

    // scene graph
    kStream.SaveLinkID(m_spScene);

    // screen-space polygons
    unsigned int i, uiListSize = m_kScreenPolygons.GetSize();
    NiStreamSaveBinary(kStream,uiListSize);
    for (i = 0; i < m_kScreenPolygons.GetSize(); i++)
    {
        NiScreenPolygon* pkPoly = m_kScreenPolygons.GetAt(i);
        kStream.SaveLinkID(pkPoly);
    }
    // screen-space textures
    uiListSize = m_kScreenTextures.GetSize();
    NiStreamSaveBinary(kStream,uiListSize);
    for (i = 0; i < m_kScreenTextures.GetSize(); i++)
    {
        NiScreenTexture* pkTexture = m_kScreenTextures.GetAt(i);
        kStream.SaveLinkID(pkTexture);
    }
}
//---------------------------------------------------------------------------
bool NiCamera::IsEqual(NiObject* pkObject)
{
    if (!NiAVObject::IsEqual(pkObject))
        return false;

    NiCamera* pkCamera = (NiCamera*) pkObject;

    // view frustum
    if (m_kViewFrustum.m_fLeft != pkCamera->m_kViewFrustum.m_fLeft ||
        m_kViewFrustum.m_fRight != pkCamera->m_kViewFrustum.m_fRight ||
        m_kViewFrustum.m_fTop != pkCamera->m_kViewFrustum.m_fTop ||
        m_kViewFrustum.m_fBottom != pkCamera->m_kViewFrustum.m_fBottom ||
        m_kViewFrustum.m_fNear != pkCamera->m_kViewFrustum.m_fNear ||
        m_kViewFrustum.m_fFar != pkCamera->m_kViewFrustum.m_fFar)
    {
        return false;
    }

    // view port
    if (m_kPort.m_left != pkCamera->m_kPort.m_left ||
        m_kPort.m_right != pkCamera->m_kPort.m_right ||
        m_kPort.m_top != pkCamera->m_kPort.m_top ||
        m_kPort.m_bottom != pkCamera->m_kPort.m_bottom)
    {
        return false;
    }

    // LOD adjustment for NiLODNode
    if (m_fLODAdjust != pkCamera->m_fLODAdjust)
        return false;

    // screen-space polygons
    unsigned int uiCount0 = m_kScreenPolygons.GetSize();
    unsigned int uiCount1 = pkCamera->m_kScreenPolygons.GetSize();
    if (uiCount0 != uiCount1)
        return false;

    unsigned int i;
    for (i = 0; i < uiCount0; i++)
    {
        NiScreenPolygon* pkPoly0 = m_kScreenPolygons.GetAt(i);
        NiScreenPolygon* pkPoly1 = pkCamera->m_kScreenPolygons.GetAt(i);
        if ((pkPoly0 && !pkPoly1) || (!pkPoly0 && pkPoly1))
            return false;

        if (pkPoly0 && !pkPoly0->IsEqual(pkPoly1))
            return false;
    }

    // screen-space textures
    uiCount0 = m_kScreenTextures.GetSize();
    uiCount1 = pkCamera->m_kScreenTextures.GetSize();
    if (uiCount0 != uiCount1)
        return false;

    for (i = 0; i < uiCount0; i++)
    {
        NiScreenTexture* pkTexture0 = m_kScreenTextures.GetAt(i);
        NiScreenTexture* pkTexture1 = pkCamera->m_kScreenTextures.GetAt(i);
        if ((pkTexture0 && !pkTexture1) || (!pkTexture0 && pkTexture1))
            return false;

        if (pkTexture0 && !pkTexture0->IsEqual(pkTexture1))
            return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void NiCamera::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiAVObject::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiCamera::m_RTTI.GetName()));

    pkStrings->Add(m_kViewFrustum.GetViewerString("m_kViewFrustum"));
#if !defined(PS2)
    // This line causes a strange error when using ProDG's VSI for PS2.
    pkStrings->Add(m_kPort.GetViewerString("m_kPort"));
#endif
    pkStrings->Add(m_kWorldDir.GetViewerString("m_kWorldDir"));
    pkStrings->Add(m_kWorldUp.GetViewerString("m_kWorldUp"));
    pkStrings->Add(m_kWorldRight.GetViewerString("m_kWorldRight"));
}
//---------------------------------------------------------------------------
