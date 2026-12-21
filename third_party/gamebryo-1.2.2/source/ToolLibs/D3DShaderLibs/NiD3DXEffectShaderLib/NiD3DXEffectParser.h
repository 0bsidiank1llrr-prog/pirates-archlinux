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

#ifndef NID3DXEFFECTPARSER_H
#define NID3DXEFFECTPARSER_H

#include "NiD3DXEffectShaderLibType.h"

class NiD3DXEffectParameterDesc;
class NiD3DXEffectParameterMatrixDesc;
class NiD3DXEffectParameterVectorDesc;
class NiD3DXEffectParameterFloatDesc;
class NiD3DXEffectParameterBooleanDesc;
class NiD3DXEffectParameterIntegerDesc;
class NiD3DXEffectParameterTextureDesc;
class NiD3DXEffectParameterPredefinedDesc;
class NiD3DXEffectTechniqueDesc;

class NID3DXEFFECTSHADER_ENTRY NiD3DXEffectParser
{
public:
    static bool GetParametersAndTechniques(void* pkEffect, 
        unsigned int& uiNumParameters, unsigned int& uiNumTechniques);
    static NiD3DXEffectParameterDesc* GetParameter(void* pkEffect, 
        unsigned int uiIndex);
    static NiD3DXEffectTechniqueDesc* GetTechnique(void* pkEffect, 
        unsigned int uiIndex);

    static NiD3DXEffectParameterDesc* GetParameterDesc(void* pvD3DXEffect, 
        void* pvParamHandle);

    static NiD3DXEffectTechniqueDesc* GetTechniqueDesc(void* pvD3DXEffect, 
        void* pvParamHandle);
    
    static bool IsParameterUsed(void* pvD3DXEffect, const char* pcParamName, 
        const char* pcTechName);

    static void ResetShaderMaps();

protected:
    static void ParseMatrixAnnotations(void* pvD3DXEffect, 
        void* pvParamHandle, void* pvParamDesc, 
        NiD3DXEffectParameterMatrixDesc* pkDesc);
    static void ParseVectorAnnotations(void* pvD3DXEffect, 
        void* pvParamHandle, void* pvParamDesc, 
        NiD3DXEffectParameterVectorDesc* pkDesc);
    static void ParseFloatAnnotations(void* pvD3DXEffect, 
        void* pvParamHandle, void* pvParamDesc, 
        NiD3DXEffectParameterFloatDesc* pkDesc);
    static void ParseBooleanAnnotations(void* pvD3DXEffect, 
        void* pvParamHandle, void* pvParamDesc, 
        NiD3DXEffectParameterBooleanDesc* pkDesc);
    static void ParseIntegerAnnotations(void* pvD3DXEffect, 
        void* pvParamHandle, void* pvParamDesc, 
        NiD3DXEffectParameterIntegerDesc* pkDesc);
    static void ParseTextureAnnotations(void* pvD3DXEffect, 
        void* pvParamHandle, void* pvParamDesc, 
        NiD3DXEffectParameterTextureDesc* pkDesc);
    static void ParsePredefinedAnnotations(void* pvD3DXEffect, 
        void* pvParamHandle, void* pvParamDesc, 
        NiD3DXEffectParameterPredefinedDesc* pkDesc);
    static void ParseTechniqueAnnotations(void* pvD3DXEffect, 
        void* pvParamHandle, void* pvParamDesc, 
        NiD3DXEffectTechniqueDesc* pkDesc);

    static NiD3DXEffectParameterDesc* QueryPredefined(
        const char* pcSemantic, bool bColumnMatrix, 
        unsigned int uiArrayElements);

    static unsigned int ms_uiShaderMapIndex;
};

#endif // NID3DXEFFECTPARSER_H
