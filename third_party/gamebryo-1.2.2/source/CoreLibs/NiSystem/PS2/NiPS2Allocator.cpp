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

#include "NiPS2Allocator.h"
#include "NiMemManager.h"

NiPS2Allocator NiPS2Allocator::ms_kDefaultAllocator;
NiPS2Allocator* NiPS2Allocator::ms_pkAllocator = &ms_kDefaultAllocator;

//---------------------------------------------------------------------------
void* NiPS2Allocator::MemAlign(unsigned int uiAlignment, unsigned int uiBytes)
{
    return memalign(uiAlignment, uiBytes);
}

//---------------------------------------------------------------------------
void NiPS2Allocator::Free(void* pvMem)
{
    free(pvMem);
}