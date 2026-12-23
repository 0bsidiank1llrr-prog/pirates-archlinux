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

#ifndef NID3DXEFFECTHEADERS_H
#define NID3DXEFFECTHEADERS_H

#include <NiD3DRendererHeaders.h>

#if defined(_DX8)

    #include "NiD3DXEffectHeaders_DX8.h"

#elif defined(_DX9)

    #include "NiD3DXEffectHeaders_DX9.h"

#elif defined(_XBOX)
#endif

#endif  //NID3DXEFFECTHEADERS_H
