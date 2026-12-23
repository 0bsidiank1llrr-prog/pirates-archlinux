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

#include "NiAVObject.h"
#include "NiNode.h"
#include "NiCollisionObject.h"  

//---------------------------------------------------------------------------
void NiAVObject::UpdateWorldData()
{
    if (m_pkParent)
        m_kWorld = m_pkParent->m_kWorld * m_kLocal;
    else
        m_kWorld = m_kLocal;

    if (m_spCollisionObject)
        m_spCollisionObject->UpdateWorldData();
}
//---------------------------------------------------------------------------
