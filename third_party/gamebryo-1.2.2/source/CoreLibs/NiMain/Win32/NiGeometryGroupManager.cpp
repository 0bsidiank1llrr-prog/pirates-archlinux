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

#include "NiGeometryGroupManager.h"

NiGeometryGroupManager* NiGeometryGroupManager::ms_pkManager = NULL;

//---------------------------------------------------------------------------
NiGeometryGroupManager::NiGeometryGroupManager()
{
    ms_pkManager = this;
}
//---------------------------------------------------------------------------
NiGeometryGroupManager::~NiGeometryGroupManager()
{
    ms_pkManager = 0;
}
//---------------------------------------------------------------------------
NiGeometryGroup* NiGeometryGroupManager::CreateGroup(RepackingBehavior, 
    unsigned int)
{
    // stub function
    return NULL;
}
//---------------------------------------------------------------------------
bool NiGeometryGroupManager::DestroyGroup(NiGeometryGroup*)
{ 
    // stub function
    return false;
}
//---------------------------------------------------------------------------
bool NiGeometryGroupManager::IsGroupEmpty(NiGeometryGroup*) const
{ 
    // stub function
    return true;
}
//---------------------------------------------------------------------------
bool NiGeometryGroupManager::AddObjectToGroup(NiGeometryGroup*, 
    NiGeometryData*, NiSkinInstance*, unsigned int)
{ 
    // stub function
    return false;
}
//---------------------------------------------------------------------------
bool NiGeometryGroupManager::RemoveObjectFromGroup(NiGeometryData*, 
    NiSkinInstance*)
{ 
    // stub function
    return false;
}
//---------------------------------------------------------------------------
bool NiGeometryGroupManager::AddObjectToGroup(NiGeometryGroup*, 
    NiScreenPolygon*, unsigned int)
{ 
    // stub function
    return false;
}
//---------------------------------------------------------------------------
bool NiGeometryGroupManager::RemoveObjectFromGroup(NiScreenPolygon*) 
{ 
    // stub function
    return false;
}
//---------------------------------------------------------------------------
bool NiGeometryGroupManager::AddObjectToGroup(NiGeometryGroup*, 
    NiScreenTexture*, unsigned int)
{ 
    // stub function
    return false;
}
//---------------------------------------------------------------------------
bool NiGeometryGroupManager::RemoveObjectFromGroup(NiScreenTexture*)
{ 
    // stub function
    return false;
}
//---------------------------------------------------------------------------
