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
#include "NiAnimationPCH.h"

#include "NiSequenceStreamHelper.h"

NiImplementRTTI(NiSequenceStreamHelper, NiObjectNET);

//---------------------------------------------------------------------------
// Streaming
//---------------------------------------------------------------------------
NiObject* NiSequenceStreamHelper::CreateObject()
{
    return new NiSequenceStreamHelper;
}
//---------------------------------------------------------------------------
void NiSequenceStreamHelper::LoadBinary(NiStream& stream)
{
    NiObjectNET::LoadBinary(stream);
}
//---------------------------------------------------------------------------
void NiSequenceStreamHelper::LinkObject(NiStream& stream)
{
    NiObjectNET::LinkObject(stream);
}
//---------------------------------------------------------------------------
bool NiSequenceStreamHelper::RegisterStreamables(NiStream& stream)
{
    return NiObjectNET::RegisterStreamables(stream);
}
//---------------------------------------------------------------------------
void NiSequenceStreamHelper::SaveBinary(NiStream& stream)
{
    NiObjectNET::SaveBinary(stream);
}
//---------------------------------------------------------------------------
bool NiSequenceStreamHelper::IsEqual(NiObject* pObject)
{
    return NiObjectNET::IsEqual(pObject);
}
//---------------------------------------------------------------------------
