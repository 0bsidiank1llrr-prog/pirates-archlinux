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


#include "NiCollisionPCH.h"	// Precompiled header

#include <NiAVObject.h>
#include <NiCollisionObject.h> 
#include "NiBoundingVolume.h"
#include "NiCollisionData.h"
#include <NiGeometry.h>
#include "NiOBBRoot.h"
#include <NiTriShape.h>
#include <NiTriStrips.h>

NiImplementRTTI(NiCollisionData, NiCollisionObject);

// Disable world velocity computing by default
bool NiCollisionData::ms_bComputeWorldVelocity = false;

//---------------------------------------------------------------------------
NiCollisionData::NiCollisionData(NiAVObject* pkSceneObject) :
    NiCollisionObject(pkSceneObject)
{
    m_pkWorldVertex = 0;
    m_pkWorldNormal = 0;
    m_bWorldVerticesNeedUpdate = false;
    m_bWorldNormalsNeedUpdate = false;

    m_kLocalVelocity = NiPoint3::ZERO;
    m_kWorldVelocity = NiPoint3::ZERO;

    m_ePropagationMode = PROPAGATE_ALWAYS;
    m_eCollisionMode = NOTEST;

    m_pkModelABV = 0;
    m_pkWorldABV = 0;

    m_pkOBBRoot = 0;

    m_usNumTriangles = 0;
    
    m_pfnCollideCallback = 0;
    m_pvCollideCallbackData = 0;
    m_bAuxCallbacks = false;
}
//---------------------------------------------------------------------------
// This constructor is protected.
NiCollisionData::NiCollisionData() : NiCollisionObject(0)
{
    m_pkWorldVertex = 0;
    m_pkWorldNormal = 0;
    m_bWorldVerticesNeedUpdate = false;
    m_bWorldNormalsNeedUpdate = false;

    m_kLocalVelocity = NiPoint3::ZERO;
    m_kWorldVelocity = NiPoint3::ZERO;

    m_ePropagationMode = PROPAGATE_ALWAYS;
    m_eCollisionMode = NOTEST;

    m_pkModelABV = 0;
    m_pkWorldABV = 0;

    m_pkOBBRoot = 0;

    m_usNumTriangles = 0;
    
    m_pfnCollideCallback = 0;
    m_pvCollideCallbackData = 0;
    m_bAuxCallbacks = false;
}
//---------------------------------------------------------------------------
NiCollisionData::~NiCollisionData()
{    
    delete[] m_pkWorldVertex;
    delete[] m_pkWorldNormal;
    delete m_pkModelABV;
    delete m_pkWorldABV;
    DestroyOBB();
}
//---------------------------------------------------------------------------
void NiCollisionData::SetSceneGraphObject(NiAVObject* pkSceneObject)
{
    NiCollisionObject::SetSceneGraphObject(pkSceneObject);
    SetPrecacheAttributes(m_pkSceneObject, m_eCollisionMode);
}

//---------------------------------------------------------------------------
NiNode* NiCollisionData::FindAncestorWithCollisionData(NiAVObject* pkObj)
{
    if (pkObj == NULL)
        return NULL; 

    NiNode* pkParent = pkObj->GetParent();

    if (pkParent == NULL)
        return NULL;

    NiCollisionData* pkData = NiGetCollisionData(pkParent);

    if (pkData)
        return pkParent;

    return FindAncestorWithCollisionData(pkParent);
}
//---------------------------------------------------------------------------
void NiCollisionData::UpdateWorldData()
{   
    if (m_pkModelABV)
    {
        m_pkWorldABV->UpdateWorldData(*m_pkModelABV, 
            m_pkSceneObject->GetWorldTransform());
    }

    if (ms_bComputeWorldVelocity)
    {
        NiAVObject* pkParent = m_pkSceneObject->GetParent();

        if (pkParent)
        {
            NiNode* pkAncestorWithCD
                = FindAncestorWithCollisionData(m_pkSceneObject);

            NiCollisionData* pkParentData = NULL;

            if (pkAncestorWithCD)
                pkParentData = NiGetCollisionData(pkAncestorWithCD);
          
            if (pkParentData)
            {
                m_kWorldVelocity = pkParent->GetWorldRotate() 
                    * m_kLocalVelocity + pkParentData->GetWorldVelocity();
            }
            else
            {
                m_kWorldVelocity = pkParent->GetWorldRotate() 
                    * m_kLocalVelocity;
            }
        }
        else
        {
            m_kWorldVelocity = m_kLocalVelocity;
        }
    }

    MarkVerticesAsChanged();
    MarkNormalsAsChanged();
}
//---------------------------------------------------------------------------
void NiCollisionData::RecreateWorldData()
{
}
//---------------------------------------------------------------------------
void NiCollisionData::CreateOBB(int iBinSize)
{
    if (NiIsKindOf(NiTriShape, m_pkSceneObject))
    {
        if (!m_pkOBBRoot)
        {
            if (m_pkWorldVertex == NULL)
            {
                CreateWorldVertices();
                UpdateWorldVertices();
            }

            NiTriShape* pkShape = (NiTriShape*)m_pkSceneObject;

            m_pkOBBRoot = new NiOBBRoot(pkShape->GetTriangleCount(),
                pkShape->GetTriList(), pkShape->GetVertices(), 
                m_pkWorldVertex, iBinSize);
            assert(m_pkOBBRoot);
        }
    }
    else if (NiIsKindOf(NiTriStrips, m_pkSceneObject))
    {
        if (!m_pkOBBRoot)
        {
            if (m_pkWorldVertex == NULL)
            {
                CreateWorldVertices();
                UpdateWorldVertices();
            }

            NiTriStrips* pkStrips = (NiTriStrips*)m_pkSceneObject;

            // NiOBBRoot constructor requires a TriShape style connectivity 
            // list, so create a temporary one.

            unsigned int i, j;
            unsigned int uiUsedTriangles = 0;
			unsigned int uiTriangles = pkStrips->GetTriangleCount();

            unsigned short* pTriList = new unsigned short[3 * uiTriangles];
            assert(pTriList != NULL);

            for (i = j = 0; i < uiTriangles; i++)
            {
                pkStrips->GetTriangleIndices(i, 
                    pTriList[j], pTriList[j + 1], pTriList[j + 2]);

                if (pTriList[j] == pTriList[j + 1] ||
                    pTriList[j] == pTriList[j + 2] ||
                    pTriList[j + 1] == pTriList[j + 2])
                    continue;

                j += 3;
                uiUsedTriangles++;
            }

            m_pkOBBRoot = new NiOBBRoot(uiUsedTriangles, pTriList, 
                pkStrips->GetVertices(), m_pkWorldVertex, iBinSize);
            assert(m_pkOBBRoot);

            delete[] pTriList;
        }
    }
}
//---------------------------------------------------------------------------
void NiCollisionData::DestroyOBB()
{
    delete m_pkOBBRoot;
    m_pkOBBRoot = 0;
}
//---------------------------------------------------------------------------
bool NiCollisionData::TestOBBCollisions(float fDeltaTime,
	NiCollisionData* pkTestData, NiAVObject* pThisObj, NiAVObject* pOtherObj,
    int iMaxDepth, int iTestMaxDepth)
{
    m_pkOBBRoot->SetDeltaTime(fDeltaTime);
    m_pkOBBRoot->SetVelocity(m_kWorldVelocity);
    m_pkOBBRoot->Transform(m_pkSceneObject->GetWorldTransform());

    pkTestData->m_pkOBBRoot->SetDeltaTime(fDeltaTime);
    pkTestData->m_pkOBBRoot->SetVelocity(pkTestData->m_kWorldVelocity);
    pkTestData->m_pkOBBRoot->Transform(pOtherObj->GetWorldTransform());

    return m_pkOBBRoot->TestCollision(pkTestData->m_pkOBBRoot, pThisObj, 
        pOtherObj, iMaxDepth, iTestMaxDepth);
}
//---------------------------------------------------------------------------
int NiCollisionData::FindOBBCollisions(float fDeltaTime,
	NiCollisionData* pkTestData, NiAVObject* pThisRoot,
	NiAVObject* pOtherRoot, NiAVObject* pThisObj, NiAVObject* pOtherObj,
	int iMaxDepth, int iTestMaxDepth, bool& bCollision)
{
    m_pkOBBRoot->SetDeltaTime(fDeltaTime);
    m_pkOBBRoot->SetVelocity(m_kWorldVelocity);
    m_pkOBBRoot->Transform(m_pkSceneObject->GetWorldTransform());

    pkTestData->m_pkOBBRoot->SetDeltaTime(fDeltaTime);
    pkTestData->m_pkOBBRoot->SetVelocity(pkTestData->m_kWorldVelocity);
    pkTestData->m_pkOBBRoot->Transform(pOtherObj->GetWorldTransform());

    return m_pkOBBRoot->FindCollisions(pkTestData->m_pkOBBRoot, pThisRoot,
		pOtherRoot, pThisObj, pOtherObj, iMaxDepth, iTestMaxDepth,
		bCollision);
}
//---------------------------------------------------------------------------
void NiCollisionData::SetModelSpaceABV(NiBoundingVolume* pkBV)
{
    // Remove any existing model and world ABVs
    delete m_pkModelABV;
    delete m_pkWorldABV;

    // NiCollisionData takes ownership of the input bounding volume
    m_pkModelABV = pkBV;

    if (m_pkModelABV)  
    {
        // Create world bounding volume 
        m_pkWorldABV = m_pkModelABV->Create();

        // m_pkSceneObject may not exist while cloning, so check for it.
        if (m_pkSceneObject)
        {
            // Make it current, since collidees might not get updated again.
            m_pkWorldABV->UpdateWorldData(*m_pkModelABV, 
                m_pkSceneObject->GetWorldTransform());
        }
    }
    else
    {
        m_pkWorldABV = NULL;
    }
}
//----------------------------------------------------------------------------
// This "internal" member function exists primarily to simplify maintenance of
// propagation flags, in that it mirrors the functionality of the
// FindCollisionProcessing() member function which follows it.
//
// Here's the behavior for the propagation flags:
//
//  -  PROPAGATE_NEVER represets the case that a "real" collision is found.
//     No more collision detection work needs to be done for TestCollisions,
//     since it would not change the result, so we want to
//     TERMINATE_COLLISIONS to save unnecessary work for TestCollision.
//     (In the case of FindCollisions, the callback can choose whether to
//     CONTINUE_COLLISIONS (likely) or TERMINATE_COLLISIONS.)
//
//  -  PROPAGATE_ALWAYS represents another case that a "real" collision is
//     found.  Typically, this flag is used on the limbs of a character, where
//     we are actually interested in the collision result at a node as well as
//     wanting to propagate further down the hierarchy.  Thus, we want no
//     culling to be done in this case.  Still, no more work needs to be done
//     for TestCollisions, since one collision is enough to answer whether a
//     collision is found.  So, we TERMINATE_COLLISIONS.
//     (In the case of FindCollisions, the callback can choose whether to
//     CONTINUE_COLLISIONS (likely) or TERMINATE_COLLISIONS.)
//
//  -  PROPAGATE_ON_SUCCESS functions as a collision culling mechanism:  When
//     a collision is found, by default, this propagation flag tells the
//     collision system to "pass on" responsibility for testing collisions
//     further down the hierarchy.  In this case, we must CONTINUE_COLLISIONS
//     until a "real", non-culling collision is found.
//
//  -  (PROPAGATE_ON_FAILURE is typically not used.)
//
// (For auxiliary callbacks (a diagnostic tool), PROPAGATE_ON_SUCCESS is
// treated as a "real collision", so we TERMINATE_COLLISIONS in that case.)

int NiCollisionData::TestCollisionProcessing(PropagationMode ePropagationMode1,
    PropagationMode ePropagationMode2)
{
    bool bExecCallback = true;

    if (m_bAuxCallbacks == false)
    {
        if ((ePropagationMode1 == PROPAGATE_ON_SUCCESS ||
             ePropagationMode1 == PROPAGATE_ON_FAILURE) ||
            (ePropagationMode2 == PROPAGATE_ON_SUCCESS ||
             ePropagationMode2 == PROPAGATE_ON_FAILURE))
             bExecCallback = false;
    }

    if (bExecCallback)
    {
        return NiCollisionGroup::TERMINATE_COLLISIONS;
    }

    return NiCollisionGroup::CONTINUE_COLLISIONS;
}
//----------------------------------------------------------------------------
// This "internal" member function manages propagation flags and conditionally
// calls a FindCollision callback, to handle actual collision processing.
//
// Here's the behavior for the propagation flags:
//
//  -  PROPAGATE_NEVER represets the case that a "real" collision is found.
//     In the case of FindCollisions, the callback can choose whether or not
//     to TERMINATE_COLLISIONS.  However, the user will usually want to
//     CONTINUE_COLLISIONS, in order to return a detected collision if one
//     exists.
//
//  -  PROPAGATE_ALWAYS represents another case that a "real" collision is
//     found.  Typically, this flag is used on the limbs of a character, where
//     we are actually interested in the collision result at a node as well as
//     wanting to propagate further down the hierarchy.  Thus, we want no
//     culling to be done in this case.
//     In the case of FindCollisions, the callback can choose whether or not
//     to TERMINATE_COLLISIONS.  However, the user will usually want to
//     CONTINUE_COLLISIONS, in order to return a detected collision if one
//     exists.
//
//  -  PROPAGATE_ON_SUCCESS functions as a collision culling mechanism:  When
//     a collision is found, by default, this propagation flag tells the
//     collision system to "pass on" responsibility for testing collisions
//     further down the hierarchy.  In this case, we must CONTINUE_COLLISIONS
//     until a "real", non-culling collision is found, and the FindCollision
//     callback is not called.
//
//  -  (PROPAGATE_ON_FAILURE is typically not used.)
//
// (For auxiliary callbacks (a diagnostic tool), PROPAGATE_ON_SUCCESS is
// treated as a "real collision".)

int NiCollisionData::FindCollisionProcessing(NiCollisionGroup::Intersect& kIntr,
    PropagationMode ePropagationMode1, PropagationMode ePropagationMode2)
{
    int iRet0 = NiCollisionGroup::CONTINUE_COLLISIONS;
    int iRet1 = NiCollisionGroup::CONTINUE_COLLISIONS;

    bool bExecCallback = true;

    if (m_bAuxCallbacks == false)
    {
        if ((ePropagationMode1 == PROPAGATE_ON_SUCCESS ||
             ePropagationMode1 == PROPAGATE_ON_FAILURE) ||
            (ePropagationMode2 == PROPAGATE_ON_SUCCESS ||
             ePropagationMode2 == PROPAGATE_ON_FAILURE))
             bExecCallback = false;
    }

    if (bExecCallback && kIntr.pkObj0)
    {
        NiCollisionData* pkData = NiGetCollisionData(kIntr.pkObj0);

        if (pkData)
        {
            NiCollisionGroup::Callback pfnCB0 = pkData->GetCollideCallback();

            if (pfnCB0)
                iRet0 = pfnCB0(kIntr);
            else
            {
                // Fall back to root's callback.
                if (kIntr.pkRoot0)
                {
                    NiCollisionData* pkData = NiGetCollisionData(
                        kIntr.pkRoot0);

                    if (pkData)
                    {
                        NiCollisionGroup::Callback pfnCB0 =
                            pkData->GetCollideCallback();

                        if (pfnCB0)
                            iRet0 = pfnCB0(kIntr);
                    }
                }
            }
        }
    }
           
    // Swap so that 0 object is always the calling callback.
    NiCollisionGroup::Intersect kIntrTmp = kIntr;
    kIntr.appkTri1 = kIntrTmp.appkTri2;
    kIntr.appkTri2 = kIntrTmp.appkTri1;
    kIntr.kNormal0 = kIntrTmp.kNormal1;
    kIntr.kNormal1 = kIntrTmp.kNormal0;
    kIntr.pkObj0 = kIntrTmp.pkObj1;
    kIntr.pkObj1 = kIntrTmp.pkObj0;
    kIntr.pkRoot0 = kIntrTmp.pkRoot1;
    kIntr.pkRoot1 = kIntrTmp.pkRoot0;

    if (bExecCallback && kIntr.pkObj0)
    {
        NiCollisionData* pkData = NiGetCollisionData(kIntr.pkObj0);

        if (pkData)
        {
            // Swap so that 0 object is the calling callback.
            NiCollisionGroup::Callback pfnCb1 = pkData->GetCollideCallback();

            if (pfnCb1)
            {
                iRet1 = pfnCb1(kIntr);
            }
            else
            {
                // Fall back to root's call back
                if (kIntr.pkRoot0)
                {
                    NiCollisionData* pkData
						= NiGetCollisionData(kIntr.pkRoot0);

                    if (pkData)
                    {
                        NiCollisionGroup::Callback pfnCB0 
                            = pkData->GetCollideCallback();

                        if (pfnCB0)
                            iRet1 = pfnCB0(kIntr);
                    }
                }
            }
        }
    }
    // Return to original values.
    kIntr.appkTri1 = kIntrTmp.appkTri1;
    kIntr.appkTri2 = kIntrTmp.appkTri2;
    kIntr.kNormal0 = kIntrTmp.kNormal0;
    kIntr.kNormal1 = kIntrTmp.kNormal1;
    kIntr.pkObj0 = kIntrTmp.pkObj0;
    kIntr.pkObj1 = kIntrTmp.pkObj1;
    kIntr.pkRoot0 = kIntrTmp.pkRoot0;
    kIntr.pkRoot1 = kIntrTmp.pkRoot1;

    if (iRet0 == NiCollisionGroup::CONTINUE_COLLISIONS && 
        iRet1 == NiCollisionGroup::CONTINUE_COLLISIONS)
    {
        return NiCollisionGroup::CONTINUE_COLLISIONS;
    }
    else if (iRet0 == NiCollisionGroup::TERMINATE_COLLISIONS ||
        iRet1 == NiCollisionGroup::TERMINATE_COLLISIONS)
    {
        return NiCollisionGroup::TERMINATE_COLLISIONS;
    }
    else
    {
        return NiCollisionGroup::BREAKOUT_COLLISIONS;
    }
}
//---------------------------------------------------------------------------
void NiCollisionData::CreateWorldVertices()
{
    NiTriBasedGeom* pkGeom = NiDynamicCast(NiTriBasedGeom, m_pkSceneObject);
    if (!pkGeom)
        return;

    if (!m_pkWorldVertex && pkGeom->GetVertexCount())
    {
        m_usNumVertices = pkGeom->GetVertexCount();
        m_pkWorldVertex = new NiPoint3[m_usNumVertices];
        m_bWorldVerticesNeedUpdate = true;
        m_usNumTriangles = pkGeom->GetTriangleCount();
    }
}
//---------------------------------------------------------------------------
void NiCollisionData::UpdateWorldVertices()
{
    NiGeometry* pkGeom = NiDynamicCast(NiGeometry, m_pkSceneObject);
    if (!pkGeom)
        return;

    if (m_pkWorldVertex && m_bWorldVerticesNeedUpdate)
    {
        NiProcessorSpecificCode::TransformPoints(
			pkGeom->GetActiveVertexCount(),
			(const float*)pkGeom->GetVertices(),
            (float*)m_pkWorldVertex, &(pkGeom->GetWorldTransform()));

        m_bWorldVerticesNeedUpdate = false;
    }
}
//---------------------------------------------------------------------------
void NiCollisionData::DestroyWorldVertices()
{
    delete[] m_pkWorldVertex;
    m_pkWorldVertex = 0;
    m_bWorldVerticesNeedUpdate = false;
}
//---------------------------------------------------------------------------
void NiCollisionData::CreateWorldNormals()
{
    NiGeometry* pkGeom = NiDynamicCast(NiGeometry, m_pkSceneObject);
    if (!pkGeom)
        return;

    if (!m_pkWorldNormal && pkGeom->GetVertexCount() && pkGeom->GetNormals())
    {
        m_pkWorldNormal = new NiPoint3[pkGeom->GetVertexCount()];
        m_bWorldNormalsNeedUpdate = true;
    }
}
//---------------------------------------------------------------------------
void NiCollisionData::UpdateWorldNormals()
{
    NiGeometry* pkGeom = NiDynamicCast(NiGeometry, m_pkSceneObject);
    if (!pkGeom)
        return;

    if (m_pkWorldNormal && m_bWorldNormalsNeedUpdate)
    {
        NiProcessorSpecificCode::TransformVectors(
			pkGeom->GetActiveVertexCount(),
			(const float*)pkGeom->GetNormals(), (float*)m_pkWorldNormal,
            (NiMatrix3*)&(pkGeom->GetWorldRotate()));

        m_bWorldNormalsNeedUpdate = false;
    }
}
//---------------------------------------------------------------------------
void NiCollisionData::DestroyWorldNormals()
{
    delete[] m_pkWorldNormal;
    m_pkWorldNormal = 0;
    m_bWorldNormalsNeedUpdate = false;
}
//---------------------------------------------------------------------------
void NiCollisionData::Initialize(void *pkData)
{
    // Initialize in context of NiCollisionData is used only to convert
    // older Nif files.

    // Data is interpreted as (this, propagatemode, bool, kstream).
    unsigned int* puiArray = (unsigned int*)pkData;
    SetSceneGraphObject((NiAVObject*)puiArray[0]);

    // The m_ePropagateMode member no longer exist as it's functionality has
    // been split into 2 separate members:
    //   PropagationMode m_ePropagationMode;
    //   CollisionMode m_eCollisionMode;
    // for clarity and robustness. 
    // Hence, we store the value of the obsolete m_ePropagateMode member into
	// the new m_ePropagationMode member.  However, this value will need to be
	// "converted" to make since with the new system.  This step is done in
	// the convert function.
    SetPropagationMode((PropagationMode)puiArray[1]); 

    unsigned int uiCreateABVFromStream = puiArray[2];

    if (uiCreateABVFromStream)
    {
        NiBoundingVolume* pkBV 
            = NiBoundingVolume::CreateFromStream(*(NiStream*)puiArray[3]);

        SetModelSpaceABV(pkBV);
    }
}
//---------------------------------------------------------------------------
void NiCollisionData::Convert(unsigned int uiVersion, void *pkData)
{
    if (uiVersion < NiStream::GetVersion(10, 0, 1, 6))
    {
        // Convert old collision data to new collision data.

        // Prior to 10.0.1.6, there existed a m_ePropagateMode member 
        // whose functionality is now found in two separate enumerations.
        // We read the old defunt m_ePropagateMode member into the new
        // m_ePropagateMode member.  Then we have to interpret its meaning.
        switch((unsigned int)GetPropagationMode())
        {
            case 0: // NiCollisionData::NONE (prior to 10.0.1.6)
                SetPropagationMode(NiCollisionData::PROPAGATE_NEVER);

                if (m_pkModelABV)
                    SetCollisionMode(NiCollisionData::USE_ABV);
                else 
                    SetCollisionMode(NiCollisionData::USE_OBB);
                break;
            case 1: // NiCollisionData::USE_TRIANGLES (prior to 10.0.1.6)
                
                SetPropagationMode(NiCollisionData::PROPAGATE_NEVER);
                
                break;
            case 2: // NiCollisionData::USE_OBBS (prior to 10.0.1.6)
                SetPropagationMode(NiCollisionData::PROPAGATE_ON_SUCCESS);
                if (m_pkModelABV)
                    SetCollisionMode(NiCollisionData::USE_ABV);
                else
                    SetCollisionMode(NiCollisionData::USE_OBB);
                break;
            case 3: // NiCollisionData::CONTINUE (prior to 10.0.1.6)
                SetPropagationMode(NiCollisionData::PROPAGATE_ALWAYS);
                if (m_pkModelABV)
                    SetCollisionMode(NiCollisionData::USE_ABV);
                else
                    SetCollisionMode(NiCollisionData::USE_OBB);
                break;
            case 4: // NiCollisionData::NO_TEST (prior to 10.0.1.6)
                SetPropagationMode(NiCollisionData::PROPAGATE_ALWAYS);
                break;
        }
    }
}
//---------------------------------------------------------------------------
bool NiCollisionData::GetWorldTriangle( unsigned short usTriangle, 
    NiPoint3*& pkP0, NiPoint3*& pkP1, NiPoint3*& pkP2)
{
    NiTriBasedGeom* pkGeom = (NiTriBasedGeom*)m_pkSceneObject;
    assert(NiIsKindOf(NiTriBasedGeom, pkGeom));

    assert(usTriangle < pkGeom->GetTriangleCount());
    
    if (m_pkWorldVertex)
    {
        unsigned short i0, i1, i2;
        
        pkGeom->GetTriangleIndices(usTriangle, i0, i1, i2);

        if (i0 != i1 && i0 != i2 && i1 != i2)
        {
            pkP0 = &m_pkWorldVertex[i0];
            pkP1 = &m_pkWorldVertex[i1];
            pkP2 = &m_pkWorldVertex[i2];
            return true;
        }
    }

    pkP0 = 0;
    pkP1 = 0;
    pkP2 = 0;

    return false;
}
//---------------------------------------------------------------------------
NiCollisionData::CollisionTest NiCollisionData::GetCollisionTestType(
    NiAVObject* pkObj1, NiAVObject* pkObj2) 
{
    // Look for collision data.
    NiCollisionData*pkCD1 = NiGetCollisionData(pkObj1);
    NiCollisionData*pkCD2 = NiGetCollisionData(pkObj2);

    // Now we assume that we have valid collision data.
    NiCollisionData::CollisionMode eCM1 = pkCD1->GetCollisionMode();
    NiCollisionData::CollisionMode eCM2 = pkCD2->GetCollisionMode();

    if (eCM1 == NOTEST || eCM2 == NOTEST)
        return NOTEST_NOTEST;

    // Use lowest for position 1 so that there are at most
    // [n + (n-1) + ... (n-n)] combinations.
    if (eCM2 < eCM1)
    {
        CollisionMode eTmp = eCM1;
        eCM1 = eCM2;
        eCM2 = eTmp;
    }

    // Hash a value
    unsigned int uiVal = eCM1 * COLLISIONMODE_POS + eCM2;

    NiCollisionData::CollisionTest eCollisionTest;

    switch(uiVal)
    {
        case 0:  eCollisionTest = OBB_OBB; break; // 0,0
        case 1:  eCollisionTest = OBB_TRI; break; // 0,1
        case 2:  eCollisionTest = OBB_ABV; break; // 0,2
        case 4:  eCollisionTest = OBB_NIBOUND; break; // 0,4

        case 6:  eCollisionTest = TRI_TRI; break; // 1,1
        case 7:  eCollisionTest = TRI_ABV; break; // 1,2
        case 9:  eCollisionTest = TRI_NIBOUND; break; // 1,4

        case 12: eCollisionTest = ABV_ABV; break; // 2,2
        case 14: eCollisionTest = ABV_NIBOUND; break; // 2,4

        case 24: eCollisionTest = NIBOUND_NIBOUND; break; // 4,4

        default: eCollisionTest = OBB_OBB; break;
    }

    return eCollisionTest;
}
//---------------------------------------------------------------------------
void NiCollisionData::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiCollisionObject::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiCollisionData::m_RTTI.GetName()));

    AddViewerStrings(pkStrings);
}
//---------------------------------------------------------------------------
void NiCollisionData::AddViewerStrings(NiTArray<char*>* pkStrings)
{
    NiCollisionObject::AddViewerStrings(pkStrings);
    
    pkStrings->Add(NiGetViewerString(NiCollisionData::m_RTTI.GetName()));
    
    // Propagate Mode
    pkStrings->Add(GetViewerString("m_ePropagationMode",
		GetPropagationMode()));
    pkStrings->Add(GetViewerString("m_eCollisionMode", GetCollisionMode()));

    if (m_pkModelABV)
        m_pkModelABV->AddViewerStrings("m_pkModelABV->Type", pkStrings);

    // Local and world velocity
    pkStrings->Add(m_kLocalVelocity.GetViewerString("m_kLocalVelocity"));
    pkStrings->Add(m_kWorldVelocity.GetViewerString("m_kWorldVelocity"));
}
//---------------------------------------------------------------------------
char* NiCollisionData::GetViewerString(const char* pcPrefix,
	CollisionMode eMode)
{
    char* pString = new char[strlen(pcPrefix)+17];

    switch (eMode)
    {
    case USE_OBB:
        sprintf(pString, "%s = USE_OBB", pcPrefix);
        break;
    case USE_TRI:
        sprintf(pString, "%s = USE_TRI", pcPrefix);
        break;
    case USE_ABV:
        sprintf(pString, "%s = USE_ABV", pcPrefix);
        break;
    case NOTEST:
        sprintf(pString, "%s = NOTEST", pcPrefix);
        break;
    case USE_NIBOUND:
        sprintf(pString, "%s = USE_NIBOUND", pcPrefix);
        break;
    default:
        sprintf(pString, "%s = UNKNOWN!!!", pcPrefix);
        break;
    }

    return pString;
}
//---------------------------------------------------------------------------
char* NiCollisionData::GetViewerString(const char* pcPrefix,
    PropagationMode eMode)
{
    char* pString = new char[strlen(pcPrefix)+32];

    switch (eMode)
    {
    case PROPAGATE_ON_SUCCESS:
        sprintf(pString, "%s = PROPAGATE_ON_SUCCESS", pcPrefix);
        break;
    case PROPAGATE_ON_FAILURE:
        sprintf(pString, "%s = PROPAGATE_ON_FAILURE", pcPrefix);
        break;
    case PROPAGATE_ALWAYS:
        sprintf(pString, "%s = PROPAGATE_ALWAYS", pcPrefix);
        break;
    case PROPAGATE_NEVER:
        sprintf(pString, "%s = PROPAGATE_NEVER", pcPrefix);
        break;
    default:
        sprintf(pString, "%s = UNKNOWN!!!", pcPrefix);
        break;
    }

    return pString;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Cloning
//---------------------------------------------------------------------------
NiObject* NiCollisionData::CreateClone (
    NiCloningProcess& kCloning)
{
    NiCollisionData* pData = new NiCollisionData;
    assert( pData );
    CopyMembers(pData, kCloning);
    return pData;
}
//---------------------------------------------------------------------------
void NiCollisionData::CopyMembers (NiCollisionData* pkDest,
    NiCloningProcess& kCloning)
{
    NiCollisionObject::CopyMembers(pkDest, kCloning);

    // m_pkScreneObject must be filled in by caller.

    pkDest->m_ePropagationMode = m_ePropagationMode;
    pkDest->m_eCollisionMode = m_eCollisionMode;

    if (m_pkModelABV)
        pkDest->SetModelSpaceABV(m_pkModelABV->Clone());

    if (m_pkOBBRoot)
    {
        if (pkDest->m_pkWorldVertex == NULL)
        {
            pkDest->CreateWorldVertices();
            pkDest->UpdateWorldVertices();
        }

        pkDest->CreateOBB();
    }

    // Adding to the NiCollisiongGroup, setting up the callbacks, data, 
    // etc, need to be done by the application, since cloning doesn't handle
	// it.
}
//---------------------------------------------------------------------------


//---------------------------------------------------------------------------
// Streaming
//---------------------------------------------------------------------------
NiObject* NiCollisionData::CreateObject()
{
    return new NiCollisionData;
}
//---------------------------------------------------------------------------
void NiCollisionData::LoadBinary(NiStream& kStream)
{
    NiCollisionObject::LoadBinary(kStream);

    if (kStream.GetFileVersion() >= NiStream::GetVersion(10, 0, 1, 6))
    {
        NiStreamLoadEnum(kStream, m_ePropagationMode);
        NiStreamLoadEnum(kStream, m_eCollisionMode);
    }
    else
    {
        // Prior to 10.1.6, there existed a member m_ePropagateMode member.
        // This member has been separated into 2 new members.  We read
        // this value into one of the new members and "convert" it later.
        NiStreamLoadEnum(kStream, m_ePropagationMode);
    }

    NiBool bABV;
    NiStreamLoadBinary(kStream,bABV);

    if (bABV)
    {
        assert(m_pkModelABV == NULL);
        assert(m_pkWorldABV == NULL);

        m_pkModelABV = NiBoundingVolume::CreateFromStream(kStream);

        // World ABV data can not be updated until streaming is done.
        m_pkWorldABV = m_pkModelABV->Create();
    }
}
//---------------------------------------------------------------------------
void NiCollisionData::LinkObject(NiStream& kStream)
{
    NiCollisionObject::LinkObject(kStream);
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 0, 1, 16))
        SetPrecacheAttributes(m_pkSceneObject, m_eCollisionMode);
}
//---------------------------------------------------------------------------
bool NiCollisionData::RegisterStreamables(NiStream& kStream)
{
    if (!NiCollisionObject::RegisterStreamables(kStream))
        return false;

    return true;
}
//---------------------------------------------------------------------------
void NiCollisionData::SaveBinary(NiStream& kStream)
{
    NiCollisionObject::SaveBinary(kStream);

    NiStreamSaveEnum(kStream, m_ePropagationMode);
    NiStreamSaveEnum(kStream, m_eCollisionMode);

    if (m_pkModelABV)
    {
        NiStreamSaveBinary(kStream, true);
        m_pkModelABV->SaveBinary(kStream);
    }
    else
    {
        NiStreamSaveBinary(kStream, false);
    }
}
//---------------------------------------------------------------------------
bool NiCollisionData::IsEqual(NiObject* pkObject)
{
    if (!NiCollisionObject::IsEqual(pkObject))
         return false;

    if (NiIsKindOf(NiCollisionData,pkObject) == false)
        return false;

    NiCollisionData* pkCD = (NiCollisionData*)pkObject;

    if (pkCD->GetCollisionMode() != GetCollisionMode())
        return false;

    if (pkCD->GetPropagationMode() != GetPropagationMode())
        return false;

    if (pkCD->GetModelSpaceABV() && GetModelSpaceABV())
    {
        // Both have same type of model ABVs.
        if (pkCD->GetModelSpaceABV()->Type() != GetModelSpaceABV()->Type())
            return false;
    }
    else
    {
        if (pkCD->GetModelSpaceABV() != GetModelSpaceABV())
            return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void NiCollisionData::SetPrecacheAttributes(NiAVObject* pkObj, 
    CollisionMode eMode)
{

    if (NiIsKindOf(NiGeometry, pkObj))
    {
        NiGeometryData* pkGeomData = ((NiGeometry*) pkObj)->GetModelData();
        if (pkGeomData)
        {
            if (eMode == USE_OBB || eMode == USE_TRI)
            {
                unsigned int uiKeepFlags = pkGeomData->GetKeepFlags();
                uiKeepFlags |= NiGeometryData::KEEP_XYZ;
                uiKeepFlags |= NiGeometryData::KEEP_NORM;
                uiKeepFlags |= NiGeometryData::KEEP_INDICES;
                uiKeepFlags |= NiGeometryData::KEEP_BONEDATA;
                pkGeomData->SetKeepFlags(uiKeepFlags);
            }
        }
    }
}
//---------------------------------------------------------------------------

