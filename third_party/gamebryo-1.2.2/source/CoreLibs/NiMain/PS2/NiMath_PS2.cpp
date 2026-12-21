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

#include "NiMath.h"

static unsigned int gsuiSeed = 0;

//---------------------------------------------------------------------------
static inline unsigned int uiRand()
{
    // All the random number functions use this function. It returns a
    // random 32-bit unsigned integer using the linear congruential method.
    // The vector unit random number generator is a piece of trash, so we 
    // don't use it.
    
    static unsigned int suiB = 951413821;

    gsuiSeed = gsuiSeed * suiB + 1;
    return gsuiSeed;
}

//---------------------------------------------------------------------------
float NiSymmetricRandom ()  // r in [-1,1]
{
    union
    {
        unsigned int u;
        float f;
    } u;

    // This statement creates a floating pointer number with a 0 sign-bit, 
    // an exponent of 127 (0x7f), and a random mantissa. i.e. a float 
    // uniformly distributed in the range [1.0, 2.0).
    u.u = (uiRand() & 0x7fffff) | 0x3f800000;

    return 2.0f * u.f - 3.0f;
}

//---------------------------------------------------------------------------
void NiSrand ( unsigned int uiSeed )
{
    gsuiSeed = uiSeed;
}

//---------------------------------------------------------------------------
int NiRand ()
{
    // return value in [0, RAND_MAX]
    // NOTE: RAND_MAX is defined as 0x7fffffff

    // Upper bits are more random, so shifting out the lower bit is 
    // better than masking out the upper bit.

    return uiRand() >> 1;
}

//---------------------------------------------------------------------------
float NiUnitRandom () // r in [0,1]
{
    union
    {
        unsigned int u;
        float f;
    } u;

    // This statement creates a floating pointer number with a 0 sign-bit, 
    // an exponent of 127 (0x7f), and a random mantissa. i.e. a float 
    // uniformly distributed in the range [1.0, 2.0).
    u.u = (uiRand() & 0x7fffff) | 0x3f800000;

    return u.f - 1.0f;
}
//---------------------------------------------------------------------------
