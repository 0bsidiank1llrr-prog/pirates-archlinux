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

#include "NiPoint3.h"

const NiPoint3 NiPoint3::ZERO(0.0f,0.0f,0.0f);
const NiPoint3 NiPoint3::UNIT_X(1.0f,0.0f,0.0f);
const NiPoint3 NiPoint3::UNIT_Y(0.0f,1.0f,0.0f);
const NiPoint3 NiPoint3::UNIT_Z(0.0f,0.0f,1.0f);
const NiPoint3 NiPoint3::UNIT_ALL(1.0f,1.0f,1.0f);

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
void NiPoint3::LoadBinary (NiStream& stream)
{
    NiStreamLoadBinary(stream,x);
    NiStreamLoadBinary(stream,y);
    NiStreamLoadBinary(stream,z);
}
//---------------------------------------------------------------------------
void NiPoint3::SaveBinary (NiStream& stream)
{
    NiStreamSaveBinary(stream,x);
    NiStreamSaveBinary(stream,y);
    NiStreamSaveBinary(stream,z);
}
//---------------------------------------------------------------------------
char* NiPoint3::GetViewerString (const char* pPrefix) const
{
    char* pString = new char[strlen(pPrefix)+64];
    sprintf(pString,"%s = (%g,%g,%g)",pPrefix,x,y,z);
    return pString;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// This algorithm for fast square roots was published as "A High Speed, Low
// Precision Square Root", by Paul Lalonde and Robert Dawon, Dalhousie
// University, Halifax, Nova Scotia, Canada, on pp. 424-6 of "Graphics Gems",
// edited by Andrew Glassner, Academic Press, 1990.

// These results are generally faster than their full-precision counterparts
// (except on modern PC hardware), but are only worth 7 bits of binary
// precision (1 in 128).
unsigned int* NiPoint3::InitSqrtTable ()
{
    float f;
    unsigned int* pUIRep = (unsigned int*)&f;

    // A table of square roots with 7-bit precision requires 256 entries.
    unsigned int* pSqrtTable = new unsigned int[256];

    for(unsigned int i=0; i < 128; i++)
    {
        // Build a float with the bit pattern i as mantissa and 0 as exponent.
        *pUIRep = (i<<16) | (127<<23);
        f = NiSqrt(f);

        // Store the first 7 bits of the mantissa in the table.
        pSqrtTable[i] = ((*pUIRep) & 0x7fffff);

        // Build a float with the bit pattern i as mantissa and 1 as exponent.
        *pUIRep = (i << 16) | (128 << 23);
        f = NiSqrt(f);

        // Store the first 7 bits of the mantissa in the table.
        pSqrtTable[i+128] = ((*pUIRep) & 0x7fffff);
    }

    return pSqrtTable;
}
//---------------------------------------------------------------------------
