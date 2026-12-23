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
//---------------------------------------------------------------------------
// Precompiled Header
#include "NiBinaryShaderLibPCH.h"

#include "NSBRenderStates.h"
#if defined(_DEBUG)
#include "NSBUtility.h"
#endif  //#if defined(_DEBUG)

#include <NiD3DUtility.h>

//---------------------------------------------------------------------------
NSBRenderStates::NiD3DRenderState NSBRenderStates::LookupRenderState(
    const char* pszRenderState)
{
    if (!pszRenderState || (strcmp(pszRenderState, "") == 0))
        return NID3DRS_INVALID;

    char acTemp[64];

    unsigned int ui = 0;
    for (; ui < strlen(pszRenderState); ui++)
    {
        acTemp[ui] = toupper(pszRenderState[ui]);
    }
    acTemp[ui] = 0;

    if (stricmp(acTemp, "ZFUNC") == 0)
        return NID3DRS_ZFUNC;
    if (stricmp(acTemp, "ALPHAFUNC") == 0)
        return NID3DRS_ALPHAFUNC;
    if (stricmp(acTemp, "ALPHABLENDENABLE") == 0)
        return NID3DRS_ALPHABLENDENABLE;
    if (stricmp(acTemp, "ALPHATESTENABLE") == 0)
        return NID3DRS_ALPHATESTENABLE;
    if (stricmp(acTemp, "ALPHAREF") == 0)
        return NID3DRS_ALPHAREF;
    if (stricmp(acTemp, "SRCBLEND") == 0)
        return NID3DRS_SRCBLEND;
    if (stricmp(acTemp, "DESTBLEND") == 0)
        return NID3DRS_DESTBLEND;
    if (stricmp(acTemp, "ZWRITEENABLE") == 0)
        return NID3DRS_ZWRITEENABLE;
    if (stricmp(acTemp, "DITHERENABLE") == 0)
        return NID3DRS_DITHERENABLE;
    if (stricmp(acTemp, "SHADEMODE") == 0)
        return NID3DRS_SHADEMODE;
    if (stricmp(acTemp, "COLORWRITEENABLE") == 0)
        return NID3DRS_COLORWRITEENABLE;
    if (stricmp(acTemp, "STENCILZFAIL") == 0)
        return NID3DRS_STENCILZFAIL;
    if (stricmp(acTemp, "STENCILPASS") == 0)
        return NID3DRS_STENCILPASS;
    if (stricmp(acTemp, "STENCILFUNC") == 0)
        return NID3DRS_STENCILFUNC;
    if (stricmp(acTemp, "STENCILREF") == 0)
        return NID3DRS_STENCILREF;
    if (stricmp(acTemp, "STENCILMASK") == 0)
        return NID3DRS_STENCILMASK;
    if (stricmp(acTemp, "STENCILWRITEMASK") == 0)
        return NID3DRS_STENCILWRITEMASK;
    if (stricmp(acTemp, "BLENDOP") == 0)
        return NID3DRS_BLENDOP;
    if (stricmp(acTemp, "BLENDCOLOR") == 0)
        return NID3DRS_BLENDCOLOR;
    if (stricmp(acTemp, "SWATHWIDTH") == 0)
        return NID3DRS_SWATHWIDTH;
    if (stricmp(acTemp, "POLYGONOFFSETZSLOPESCALE") == 0)
        return NID3DRS_POLYGONOFFSETZSLOPESCALE;
    if (stricmp(acTemp, "POLYGONOFFSETZOFFSET") == 0)
        return NID3DRS_POLYGONOFFSETZOFFSET;
    if (stricmp(acTemp, "POINTOFFSETENABLE") == 0)
        return NID3DRS_POINTOFFSETENABLE;
    if (stricmp(acTemp, "WIREFRAMEOFFSETENABLE") == 0)
        return NID3DRS_WIREFRAMEOFFSETENABLE;
    if (stricmp(acTemp, "SOLIDOFFSETENABLE") == 0)
        return NID3DRS_SOLIDOFFSETENABLE;
    if (stricmp(acTemp, "DEPTHCLIPCONTROL") == 0)
        return NID3DRS_DEPTHCLIPCONTROL;
    if (stricmp(acTemp, "STIPPLEENABLE") == 0)
        return NID3DRS_STIPPLEENABLE;
    // Deferred states
    if (stricmp(acTemp, "FOGENABLE") == 0)
        return NID3DRS_FOGENABLE;
    if (stricmp(acTemp, "FOGTABLEMODE") == 0)
        return NID3DRS_FOGTABLEMODE;
    if (stricmp(acTemp, "FOGSTART") == 0)
        return NID3DRS_FOGSTART;
    if (stricmp(acTemp, "FOGEND") == 0)
        return NID3DRS_FOGEND;
    if (stricmp(acTemp, "FOGDENSITY") == 0)
        return NID3DRS_FOGDENSITY;
    if (stricmp(acTemp, "RANGEFOGENABLE") == 0)
        return NID3DRS_RANGEFOGENABLE;
    if (stricmp(acTemp, "WRAP0") == 0)
        return NID3DRS_WRAP0;
    if (stricmp(acTemp, "WRAP1") == 0)
        return NID3DRS_WRAP1;
    if (stricmp(acTemp, "WRAP2") == 0)
        return NID3DRS_WRAP2;
    if (stricmp(acTemp, "WRAP3") == 0)
        return NID3DRS_WRAP3;
    if (stricmp(acTemp, "WRAP4") == 0)
        return NID3DRS_WRAP4;
    if (stricmp(acTemp, "WRAP5") == 0)
        return NID3DRS_WRAP5;
    if (stricmp(acTemp, "WRAP6") == 0)
        return NID3DRS_WRAP6;
    if (stricmp(acTemp, "WRAP7") == 0)
        return NID3DRS_WRAP7;
    if (stricmp(acTemp, "LIGHTING") == 0)
        return NID3DRS_LIGHTING;
    if (stricmp(acTemp, "SPECULARENABLE") == 0)
        return NID3DRS_SPECULARENABLE;
    if (stricmp(acTemp, "LOCALVIEWER") == 0)
        return NID3DRS_LOCALVIEWER;
    if (stricmp(acTemp, "COLORVERTEX") == 0)
        return NID3DRS_COLORVERTEX;
    if (stricmp(acTemp, "BACKSPECULARMATERIALSOURCE") == 0)
        return NID3DRS_BACKSPECULARMATERIALSOURCE;
    if (stricmp(acTemp, "BACKDIFFUSEMATERIALSOURCE ") == 0)
        return NID3DRS_BACKDIFFUSEMATERIALSOURCE ;
    if (stricmp(acTemp, "BACKAMBIENTMATERIALSOURCE") == 0)
        return NID3DRS_BACKAMBIENTMATERIALSOURCE;
    if (stricmp(acTemp, "BACKEMISSIVEMATERIALSOURCE") == 0)
        return NID3DRS_BACKEMISSIVEMATERIALSOURCE;
    if (stricmp(acTemp, "SPECULARMATERIALSOURCE") == 0)
        return NID3DRS_SPECULARMATERIALSOURCE;
    if (stricmp(acTemp, "DIFFUSEMATERIALSOURCE ") == 0)
        return NID3DRS_DIFFUSEMATERIALSOURCE ;
    if (stricmp(acTemp, "AMBIENTMATERIALSOURCE") == 0)
        return NID3DRS_AMBIENTMATERIALSOURCE;
    if (stricmp(acTemp, "EMISSIVEMATERIALSOURCE") == 0)
        return NID3DRS_EMISSIVEMATERIALSOURCE;
    if (stricmp(acTemp, "BACKAMBIENT") == 0)
        return NID3DRS_BACKAMBIENT;
    if (stricmp(acTemp, "AMBIENT") == 0)
        return NID3DRS_AMBIENT;
    if (stricmp(acTemp, "POINTSIZE") == 0)
        return NID3DRS_POINTSIZE;
    if (stricmp(acTemp, "POINTSIZE_MIN") == 0)
        return NID3DRS_POINTSIZE_MIN;
    if (stricmp(acTemp, "POINTSPRITEENABLE") == 0)
        return NID3DRS_POINTSPRITEENABLE;
    if (stricmp(acTemp, "POINTSCALEENABLE") == 0)
        return NID3DRS_POINTSCALEENABLE;
    if (stricmp(acTemp, "POINTSCALE_A") == 0)
        return NID3DRS_POINTSCALE_A;
    if (stricmp(acTemp, "POINTSCALE_B") == 0)
        return NID3DRS_POINTSCALE_B;
    if (stricmp(acTemp, "POINTSCALE_C") == 0)
        return NID3DRS_POINTSCALE_C;
    if (stricmp(acTemp, "POINTSIZE_MAX") == 0)
        return NID3DRS_POINTSIZE_MAX;
    if (stricmp(acTemp, "PATCHEDGESTYLE") == 0)
        return NID3DRS_PATCHEDGESTYLE;
    if (stricmp(acTemp, "PATCHSEGMENTS") == 0)
        return NID3DRS_PATCHSEGMENTS;
    if (stricmp(acTemp, "SWAPFILTER") == 0)
        return NID3DRS_SWAPFILTER;
    if (stricmp(acTemp, "PRESENTATIONINTERVAL") == 0)
        return NID3DRS_PRESENTATIONINTERVAL;
    // Complex state that has immediate processing:
    if (stricmp(acTemp, "PSTEXTUREMODES") == 0)
        return NID3DRS_PSTEXTUREMODES;
    if (stricmp(acTemp, "VERTEXBLEND") == 0)
        return NID3DRS_VERTEXBLEND;
    if (stricmp(acTemp, "FOGCOLOR") == 0)
        return NID3DRS_FOGCOLOR;
    if (stricmp(acTemp, "FILLMODE") == 0)
        return NID3DRS_FILLMODE;
    if (stricmp(acTemp, "BACKFILLMODE") == 0)
        return NID3DRS_BACKFILLMODE;
    if (stricmp(acTemp, "TWOSIDEDLIGHTING") == 0)
        return NID3DRS_TWOSIDEDLIGHTING;
    if (stricmp(acTemp, "NORMALIZENORMALS") == 0)
        return NID3DRS_NORMALIZENORMALS;
    if (stricmp(acTemp, "ZENABLE") == 0)
        return NID3DRS_ZENABLE;
    if (stricmp(acTemp, "STENCILENABLE") == 0)
        return NID3DRS_STENCILENABLE;
    if (stricmp(acTemp, "STENCILFAIL") == 0)
        return NID3DRS_STENCILFAIL;
    if (stricmp(acTemp, "FRONTFACE") == 0)
        return NID3DRS_FRONTFACE;
    if (stricmp(acTemp, "CULLMODE") == 0)
        return NID3DRS_CULLMODE;
    if (stricmp(acTemp, "TEXTUREFACTOR") == 0)
        return NID3DRS_TEXTUREFACTOR;
    if (stricmp(acTemp, "ZBIAS") == 0)
        return NID3DRS_ZBIAS;
    if (stricmp(acTemp, "LOGICOP") == 0)
        return NID3DRS_LOGICOP;
    if (stricmp(acTemp, "EDGEANTIALIAS") == 0)
        return NID3DRS_EDGEANTIALIAS;
    if (stricmp(acTemp, "MULTISAMPLEANTIALIAS") == 0)
        return NID3DRS_MULTISAMPLEANTIALIAS;
    if (stricmp(acTemp, "MULTISAMPLEMASK") == 0)
        return NID3DRS_MULTISAMPLEMASK;
    if (stricmp(acTemp, "MULTISAMPLEMODE") == 0)
        return NID3DRS_MULTISAMPLEMODE;
    if (stricmp(acTemp, "MULTISAMPLERENDERTARGETMODE") == 0)
        return NID3DRS_MULTISAMPLERENDERTARGETMODE;
    if (stricmp(acTemp, "SHADOWFUNC") == 0)
        return NID3DRS_SHADOWFUNC;
    if (stricmp(acTemp, "LINEWIDTH") == 0)
        return NID3DRS_LINEWIDTH;
    if (stricmp(acTemp, "SAMPLEALPHA") == 0)
        return NID3DRS_SAMPLEALPHA;
    if (stricmp(acTemp, "DXT1NOISEENABLE") == 0)
        return NID3DRS_DXT1NOISEENABLE;
    if (stricmp(acTemp, "YUVENABLE") == 0)
        return NID3DRS_YUVENABLE;
    if (stricmp(acTemp, "OCCLUSIONCULLENABLE") == 0)
        return NID3DRS_OCCLUSIONCULLENABLE;
    if (stricmp(acTemp, "STENCILCULLENABLE") == 0)
        return NID3DRS_STENCILCULLENABLE;
    if (stricmp(acTemp, "ROPZCMPALWAYSREAD") == 0)
        return NID3DRS_ROPZCMPALWAYSREAD;
    if (stricmp(acTemp, "ROPZREAD") == 0)
        return NID3DRS_ROPZREAD;
    if (stricmp(acTemp, "DONOTCULLUNCOMPRESSED") == 0)
        return NID3DRS_DONOTCULLUNCOMPRESSED;
    // Render states that are not supported on Xbox:
    if (stricmp(acTemp, "LINEPATTERN") == 0)
        return NID3DRS_LINEPATTERN;
    if (stricmp(acTemp, "LASTPIXEL") == 0)
        return NID3DRS_LASTPIXEL;
    if (stricmp(acTemp, "CLIPPING") == 0)
        return NID3DRS_CLIPPING;
    if (stricmp(acTemp, "FOGVERTEXMODE") == 0)
        return NID3DRS_FOGVERTEXMODE;
    if (stricmp(acTemp, "CLIPPLANEENABLE") == 0)
        return NID3DRS_CLIPPLANEENABLE;
    if (stricmp(acTemp, "SOFTWAREVERTEXPROCESSING") == 0)
        return NID3DRS_SOFTWAREVERTEXPROCESSING;
    if (stricmp(acTemp, "DEBUGMONITORTOKEN") == 0)
        return NID3DRS_DEBUGMONITORTOKEN;
    if (stricmp(acTemp, "INDEXEDVERTEXBLENDENABLE") == 0)
        return NID3DRS_INDEXEDVERTEXBLENDENABLE;
    if (stricmp(acTemp, "TWEENFACTOR") == 0)
        return NID3DRS_TWEENFACTOR;
    // PC-DX specifc
    if (stricmp(acTemp, "POSITIONORDER") == 0)
        return NID3DRS_POSITIONORDER;
    if (stricmp(acTemp, "NORMALORDER") == 0)
        return NID3DRS_NORMALORDER;
    // DX9 specific
    if (stricmp(acTemp, "POSITIONDEGREE") == 0)
        return NID3DRS_POSITIONDEGREE;
    if (stricmp(acTemp, "NORMALDEGREE") == 0)
        return NID3DRS_NORMALDEGREE;
    if (stricmp(acTemp, "SCISSORTESTENABLE") == 0)
        return NID3DRS_SCISSORTESTENABLE;
    if (stricmp(acTemp, "SLOPESCALEDEPTHBIAS") == 0)
        return NID3DRS_SLOPESCALEDEPTHBIAS;
    if (stricmp(acTemp, "ANTIALIASEDLINEENABLE") == 0)
        return NID3DRS_ANTIALIASEDLINEENABLE;
    if (stricmp(acTemp, "MINTESSELLATIONLEVEL") == 0)
        return NID3DRS_MINTESSELLATIONLEVEL;
    if (stricmp(acTemp, "MAXTESSELLATIONLEVEL") == 0)
        return NID3DRS_MAXTESSELLATIONLEVEL;
    if (stricmp(acTemp, "ADAPTIVETESS_X") == 0)
        return NID3DRS_ADAPTIVETESS_X;
    if (stricmp(acTemp, "ADAPTIVETESS_Y") == 0)
        return NID3DRS_ADAPTIVETESS_Y;
    if (stricmp(acTemp, "ADAPTIVETESS_Z") == 0)
        return NID3DRS_ADAPTIVETESS_Z;
    if (stricmp(acTemp, "ADAPTIVETESS_W") == 0)
        return NID3DRS_ADAPTIVETESS_W;
    if (stricmp(acTemp, "ENABLEADAPTIVETESSELATION") == 0)
        return NID3DRS_ENABLEADAPTIVETESSELATION;
    if (stricmp(acTemp, "TWOSIDEDSTENCILMODE") == 0)
        return NID3DRS_TWOSIDEDSTENCILMODE;
    if (stricmp(acTemp, "CCW_STENCILFAIL") == 0)
        return NID3DRS_CCW_STENCILFAIL;
    if (stricmp(acTemp, "CCW_STENCILZFAIL") == 0)
        return NID3DRS_CCW_STENCILZFAIL;
    if (stricmp(acTemp, "CCW_STENCILPASS") == 0)
        return NID3DRS_CCW_STENCILPASS;
    if (stricmp(acTemp, "CCW_STENCILFUNC") == 0)
        return NID3DRS_CCW_STENCILFUNC;
    if (stricmp(acTemp, "COLORWRITEENABLE1") == 0)
        return NID3DRS_COLORWRITEENABLE1;
    if (stricmp(acTemp, "COLORWRITEENABLE2") == 0)
        return NID3DRS_COLORWRITEENABLE2;
    if (stricmp(acTemp, "COLORWRITEENABLE3") == 0)
        return NID3DRS_COLORWRITEENABLE3;
    if (stricmp(acTemp, "BLENDFACTOR") == 0)
        return NID3DRS_BLENDFACTOR;
    if (stricmp(acTemp, "SRGBWRITEENABLE") == 0)
        return NID3DRS_SRGBWRITEENABLE;
    if (stricmp(acTemp, "DEPTHBIAS") == 0)
        return NID3DRS_DEPTHBIAS;
    if (stricmp(acTemp, "WRAP8") == 0)
        return NID3DRS_WRAP8;
    if (stricmp(acTemp, "WRAP9") == 0)
        return NID3DRS_WRAP9;
    if (stricmp(acTemp, "WRAP10") == 0)
        return NID3DRS_WRAP10;
    if (stricmp(acTemp, "WRAP11") == 0)
        return NID3DRS_WRAP11;
    if (stricmp(acTemp, "WRAP12") == 0)
        return NID3DRS_WRAP12;
    if (stricmp(acTemp, "WRAP13") == 0)
        return NID3DRS_WRAP13;
    if (stricmp(acTemp, "WRAP14") == 0)
        return NID3DRS_WRAP14;
    if (stricmp(acTemp, "WRAP15") == 0)
        return NID3DRS_WRAP15;
    if (stricmp(acTemp, "SEPARATEALPHABLENDENABLE") == 0)
        return NID3DRS_SEPARATEALPHABLENDENABLE;
    if (stricmp(acTemp, "SRCBLENDALPHA") == 0)
        return NID3DRS_SRCBLENDALPHA;
    if (stricmp(acTemp, "DESTBLENDALPHA") == 0)
        return NID3DRS_DESTBLENDALPHA;
    if (stricmp(acTemp, "BLENDOPALPHA") == 0)
        return NID3DRS_BLENDOPALPHA;
    // Xbox Directly Defined Pixel Shader States
    if (stricmp(acTemp, "PSALPHAINPUTS0") == 0)
        return NID3DRS_PSALPHAINPUTS0;
    if (stricmp(acTemp, "PSALPHAINPUTS1") == 0)
        return NID3DRS_PSALPHAINPUTS1;
    if (stricmp(acTemp, "PSALPHAINPUTS2") == 0)
        return NID3DRS_PSALPHAINPUTS2;
    if (stricmp(acTemp, "PSALPHAINPUTS3") == 0)
        return NID3DRS_PSALPHAINPUTS3;
    if (stricmp(acTemp, "PSALPHAINPUTS4") == 0)
        return NID3DRS_PSALPHAINPUTS4;
    if (stricmp(acTemp, "PSALPHAINPUTS5") == 0)
        return NID3DRS_PSALPHAINPUTS5;
    if (stricmp(acTemp, "PSALPHAINPUTS6") == 0)
        return NID3DRS_PSALPHAINPUTS6;
    if (stricmp(acTemp, "PSALPHAINPUTS7") == 0)
        return NID3DRS_PSALPHAINPUTS7;
    if (stricmp(acTemp, "PSFINALCOMBINERINPUTSABCD") == 0)
        return NID3DRS_PSFINALCOMBINERINPUTSABCD;
    if (stricmp(acTemp, "PSFINALCOMBINERINPUTSEFG") == 0)
        return NID3DRS_PSFINALCOMBINERINPUTSEFG;
    if (stricmp(acTemp, "PSCONSTANT0_0") == 0)
        return NID3DRS_PSCONSTANT0_0;
    if (stricmp(acTemp, "PSCONSTANT0_1") == 0)
        return NID3DRS_PSCONSTANT0_1;
    if (stricmp(acTemp, "PSCONSTANT0_2") == 0)
        return NID3DRS_PSCONSTANT0_2;
    if (stricmp(acTemp, "PSCONSTANT0_3") == 0)
        return NID3DRS_PSCONSTANT0_3;
    if (stricmp(acTemp, "PSCONSTANT0_4") == 0)
        return NID3DRS_PSCONSTANT0_4;
    if (stricmp(acTemp, "PSCONSTANT0_5") == 0)
        return NID3DRS_PSCONSTANT0_5;
    if (stricmp(acTemp, "PSCONSTANT0_6") == 0)
        return NID3DRS_PSCONSTANT0_6;
    if (stricmp(acTemp, "PSCONSTANT0_7") == 0)
        return NID3DRS_PSCONSTANT0_7;
    if (stricmp(acTemp, "PSCONSTANT1_0") == 0)
        return NID3DRS_PSCONSTANT1_0;
    if (stricmp(acTemp, "PSCONSTANT1_1") == 0)
        return NID3DRS_PSCONSTANT1_1;
    if (stricmp(acTemp, "PSCONSTANT1_2") == 0)
        return NID3DRS_PSCONSTANT1_2;
    if (stricmp(acTemp, "PSCONSTANT1_3") == 0)
        return NID3DRS_PSCONSTANT1_3;
    if (stricmp(acTemp, "PSCONSTANT1_4") == 0)
        return NID3DRS_PSCONSTANT1_4;
    if (stricmp(acTemp, "PSCONSTANT1_5") == 0)
        return NID3DRS_PSCONSTANT1_5;
    if (stricmp(acTemp, "PSCONSTANT1_6") == 0)
        return NID3DRS_PSCONSTANT1_6;
    if (stricmp(acTemp, "PSCONSTANT1_7") == 0)
        return NID3DRS_PSCONSTANT1_7;
    if (stricmp(acTemp, "PSALPHAOUTPUTS0") == 0)
        return NID3DRS_PSALPHAOUTPUTS0;
    if (stricmp(acTemp, "PSALPHAOUTPUTS1") == 0)
        return NID3DRS_PSALPHAOUTPUTS1;
    if (stricmp(acTemp, "PSALPHAOUTPUTS2") == 0)
        return NID3DRS_PSALPHAOUTPUTS2;
    if (stricmp(acTemp, "PSALPHAOUTPUTS3") == 0)
        return NID3DRS_PSALPHAOUTPUTS3;
    if (stricmp(acTemp, "PSALPHAOUTPUTS4") == 0)
        return NID3DRS_PSALPHAOUTPUTS4;
    if (stricmp(acTemp, "PSALPHAOUTPUTS5") == 0)
        return NID3DRS_PSALPHAOUTPUTS5;
    if (stricmp(acTemp, "PSALPHAOUTPUTS6") == 0)
        return NID3DRS_PSALPHAOUTPUTS6;
    if (stricmp(acTemp, "PSALPHAOUTPUTS7") == 0)
        return NID3DRS_PSALPHAOUTPUTS7;
    if (stricmp(acTemp, "PSRGBINPUTS0") == 0)
        return NID3DRS_PSRGBINPUTS0;
    if (stricmp(acTemp, "PSRGBINPUTS1") == 0)
        return NID3DRS_PSRGBINPUTS1;
    if (stricmp(acTemp, "PSRGBINPUTS2") == 0)
        return NID3DRS_PSRGBINPUTS2;
    if (stricmp(acTemp, "PSRGBINPUTS3") == 0)
        return NID3DRS_PSRGBINPUTS3;
    if (stricmp(acTemp, "PSRGBINPUTS4") == 0)
        return NID3DRS_PSRGBINPUTS4;
    if (stricmp(acTemp, "PSRGBINPUTS5") == 0)
        return NID3DRS_PSRGBINPUTS5;
    if (stricmp(acTemp, "PSRGBINPUTS6") == 0)
        return NID3DRS_PSRGBINPUTS6;
    if (stricmp(acTemp, "PSRGBINPUTS7") == 0)
        return NID3DRS_PSRGBINPUTS7;
    if (stricmp(acTemp, "PSCOMPAREMODE") == 0)
        return NID3DRS_PSCOMPAREMODE;
    if (stricmp(acTemp, "PSFINALCOMBINERCONSTANT0") == 0)
        return NID3DRS_PSFINALCOMBINERCONSTANT0;
    if (stricmp(acTemp, "PSFINALCOMBINERCONSTANT1") == 0)
        return NID3DRS_PSFINALCOMBINERCONSTANT1;
    if (stricmp(acTemp, "PSRGBOUTPUTS0") == 0)
        return NID3DRS_PSRGBOUTPUTS0;
    if (stricmp(acTemp, "PSRGBOUTPUTS1") == 0)
        return NID3DRS_PSRGBOUTPUTS1;
    if (stricmp(acTemp, "PSRGBOUTPUTS2") == 0)
        return NID3DRS_PSRGBOUTPUTS2;
    if (stricmp(acTemp, "PSRGBOUTPUTS3") == 0)
        return NID3DRS_PSRGBOUTPUTS3;
    if (stricmp(acTemp, "PSRGBOUTPUTS4") == 0)
        return NID3DRS_PSRGBOUTPUTS4;
    if (stricmp(acTemp, "PSRGBOUTPUTS5") == 0)
        return NID3DRS_PSRGBOUTPUTS5;
    if (stricmp(acTemp, "PSRGBOUTPUTS6") == 0)
        return NID3DRS_PSRGBOUTPUTS6;
    if (stricmp(acTemp, "PSRGBOUTPUTS7") == 0)
        return NID3DRS_PSRGBOUTPUTS7;
    if (stricmp(acTemp, "PSCOMBINERCOUNT") == 0)
        return NID3DRS_PSCOMBINERCOUNT;
    if (stricmp(acTemp, "PSDOTMAPPING") == 0)
        return NID3DRS_PSDOTMAPPING;
    if (stricmp(acTemp, "PSINPUTTEXTURE") == 0)
        return NID3DRS_PSINPUTTEXTURE;

    return NID3DRS_INVALID;
}
//---------------------------------------------------------------------------
bool NSBRenderStates::LookupRenderStateValue(NiD3DRenderState eRenderState, 
    const char* pszValue, unsigned int& uiValue)
{
    // We will default to a value of 0, as this will most likely not cause
    // any assertions on devices - it will just cause incorrect results.
    // (This assumes that the value string was not valid for the renderstate)
    uiValue = 0;

    if (!pszValue || (strcmp(pszValue, "") == 0))
        return false;

    char acTemp[64];

    unsigned int ui = 0;
    for (; ui < strlen(pszValue); ui++)
        acTemp[ui] = toupper(pszValue[ui]);
    acTemp[ui] = 0;

    switch (eRenderState)
    {
        // Simple states
    case NID3DRS_ZFUNC:
    case NID3DRS_ALPHAFUNC:
    case NID3DRS_STENCILFUNC:
    case NID3DRS_SHADOWFUNC:        // Xbox
    case NID3DRS_CCW_STENCILFUNC:   // DX9
        {
            if (stricmp(acTemp, "NEVER") == 0)
            {
                uiValue = NID3DCMP_NEVER;
                return true;
            }
            else
            if (stricmp(acTemp, "LESS") == 0)
            {
                uiValue = NID3DCMP_LESS;
                return true;
            }
            else
            if (stricmp(acTemp, "EQUAL") == 0)
            {
                uiValue = NID3DCMP_EQUAL;
                return true;
            }
            else
            if (stricmp(acTemp, "LESSEQUAL") == 0)
            {
                uiValue = NID3DCMP_LESSEQUAL;
                return true;
            }
            else
            if (stricmp(acTemp, "GREATER") == 0)
            {
                uiValue = NID3DCMP_GREATER;
                return true;
            }
            else
            if (stricmp(acTemp, "NOTEQUAL") == 0)
            {
                uiValue = NID3DCMP_NOTEQUAL;
                return true;
            }
            else
            if (stricmp(acTemp, "GREATEREQUAL") == 0)
            {
                uiValue = NID3DCMP_GREATEREQUAL;
                return true;
            }
            else
            if (stricmp(acTemp, "ALWAYS") == 0)
            {
                uiValue = NID3DCMP_ALWAYS;
                return true;
            }
        }
        break;
    case NID3DRS_SRCBLEND:
    case NID3DRS_DESTBLEND:
    case NID3DRS_SRCBLENDALPHA:     // DX9
    case NID3DRS_DESTBLENDALPHA:    // DX9
        {
            if (stricmp(acTemp, "ZERO") == 0)
            {
                uiValue = NID3DBLEND_ZERO;
                return true;
            }
            else
            if (stricmp(acTemp, "ONE") == 0)
            {
                uiValue = NID3DBLEND_ONE;
                return true;
            }
            else
            if (stricmp(acTemp, "SRCCOLOR") == 0)
            {
                uiValue = NID3DBLEND_SRCCOLOR;
                return true;
            }
            else
            if (stricmp(acTemp, "INVSRCCOLOR") == 0)
            {
                uiValue = NID3DBLEND_INVSRCCOLOR;
                return true;
            }
            else
            if (stricmp(acTemp, "SRCALPHA") == 0)
            {
                uiValue = NID3DBLEND_SRCALPHA;
                return true;
            }
            else
            if (stricmp(acTemp, "INVSRCALPHA") == 0)
            {
                uiValue = NID3DBLEND_INVSRCALPHA;
                return true;
            }
            else
            if (stricmp(acTemp, "DESTALPHA") == 0)
            {
                uiValue = NID3DBLEND_DESTALPHA;
                return true;
            }
            else
            if (stricmp(acTemp, "INVDESTALPHA") == 0)
            {
                uiValue = NID3DBLEND_INVDESTALPHA;
                return true;
            }
            else
            if (stricmp(acTemp, "DESTCOLOR") == 0)
            {
                uiValue = NID3DBLEND_DESTCOLOR;
                return true;
            }
            else
            if (stricmp(acTemp, "INVDESTCOLOR") == 0)
            {
                uiValue = NID3DBLEND_INVDESTCOLOR;
                return true;
            }
            else
            // DX8 only
            if (stricmp(acTemp, "SRCALPHASAT") == 0)
            {
                uiValue = NID3DBLEND_SRCALPHASAT;
                return true;
            }
            else
            if (stricmp(acTemp, "BOTHSRCALPHA") == 0)
            {
                uiValue = NID3DBLEND_BOTHSRCALPHA;
                return true;
            }
            else
            if (stricmp(acTemp, "BOTHINVSRCALPHA") == 0)
            {
                uiValue = NID3DBLEND_BOTHINVSRCALPHA;
                return true;
            }
            else
            // Xbox only
            if (stricmp(acTemp, "CONSTANTCOLOR") == 0)
            {
                uiValue = NID3DBLEND_CONSTANTCOLOR;
                return true;
            }
            else
            if (stricmp(acTemp, "INVCONSTANTCOLOR") == 0)
            {
                uiValue = NID3DBLEND_INVCONSTANTCOLOR;
                return true;
            }
            else
            if (stricmp(acTemp, "CONSTANTALPHA") == 0)
            {
                uiValue = NID3DBLEND_CONSTANTALPHA;
                return true;
            }
            else
            if (stricmp(acTemp, "INVCONSTANTALPHA") == 0)
            {
                uiValue = NID3DBLEND_INVCONSTANTALPHA;
                return true;
            }
        }
        break;
    case NID3DRS_SHADEMODE:
        {
            if (stricmp(acTemp, "FLAT") == 0)
            {
                uiValue = NID3DSHADE_FLAT;
                return true;
            }
            else
            if (stricmp(acTemp, "GOURAUD") == 0)
            {
                uiValue = NID3DSHADE_GOURAUD;
                return true;
            }
            else
            if (stricmp(acTemp, "PHONG") == 0)
            {
                uiValue = NID3DSHADE_PHONG;
                return true;
            }
        }
        break;
//    case NID3DRS_COLORWRITEENABLE:
    case NID3DRS_STENCILZFAIL:
    case NID3DRS_STENCILPASS:
    case NID3DRS_STENCILFAIL:
    case NID3DRS_CCW_STENCILFAIL:       // DX9
    case NID3DRS_CCW_STENCILZFAIL:      // DX9
    case NID3DRS_CCW_STENCILPASS:       // DX9
        {
            if (stricmp(acTemp, "KEEP") == 0)
            {
                uiValue = NID3DSTENCILOP_KEEP;
                return true;
            }
            else
            if (stricmp(acTemp, "ZERO") == 0)
            {
                uiValue = NID3DSTENCILOP_ZERO;
                return true;
            }
            else
            if (stricmp(acTemp, "REPLACE") == 0)
            {
                uiValue = NID3DSTENCILOP_REPLACE;
                return true;
            }
            else
            if (stricmp(acTemp, "INCRSAT") == 0)
            {
                uiValue = NID3DSTENCILOP_INCRSAT;
                return true;
            }
            else
            if (stricmp(acTemp, "DECRSAT") == 0)
            {
                uiValue = NID3DSTENCILOP_DECRSAT;
                return true;
            }
            else
            if (stricmp(acTemp, "INVERT") == 0)
            {
                uiValue = NID3DSTENCILOP_INVERT;
                return true;
            }
            else
            if (stricmp(acTemp, "INCR") == 0)
            {
                uiValue = NID3DSTENCILOP_INCR;
                return true;
            }
            else
            if (stricmp(acTemp, "DECR") == 0)
            {
                uiValue = NID3DSTENCILOP_DECR;
                return true;
            }
        }
        break;
    case NID3DRS_BLENDOP:
    case NID3DRS_BLENDOPALPHA:      // DX9
        {
            if (stricmp(acTemp, "ADD") == 0)
            {
                uiValue = NID3DBLENDOP_ADD;
                return true;
            }
            else
            if (stricmp(acTemp, "SUBTRACT") == 0)
            {
                uiValue = NID3DBLENDOP_SUBTRACT;
                return true;
            }
            else
            if (stricmp(acTemp, "REVSUBTRACT") == 0)
            {
                uiValue = NID3DBLENDOP_REVSUBTRACT;
                return true;
            }
            else
            if (stricmp(acTemp, "MIN") == 0)
            {
                uiValue = NID3DBLENDOP_MIN;
                return true;
            }
            else
            if (stricmp(acTemp, "MAX") == 0)
            {
                uiValue = NID3DBLENDOP_MAX;
                return true;
            }
            else
            // Xbox only
            if (stricmp(acTemp, "ADDSIGNED") == 0)
            {
                uiValue = NID3DBLENDOP_ADDSIGNED;
                return true;
            }
            else
            if (stricmp(acTemp, "REVSUBTRACTSIGNED") == 0)
            {
                uiValue = NID3DBLENDOP_REVSUBTRACTSIGNED;
                return true;
            }
        }
        break;
    case NID3DRS_SWATHWIDTH:
        {
            if (stricmp(acTemp, "SWATH_8") == 0)
            {
                uiValue = NID3DSWATH_8;
                return true;
            }
            else
            if (stricmp(acTemp, "SWATH_16") == 0)
            {
                uiValue = NID3DSWATH_16;
                return true;
            }
            else
            if (stricmp(acTemp, "SWATH_32") == 0)
            {
                uiValue = NID3DSWATH_32;
                return true;
            }
            else
            if (stricmp(acTemp, "SWATH_64") == 0)
            {
                uiValue = NID3DSWATH_64;
                return true;
            }
            else
            if (stricmp(acTemp, "SWATH_128") == 0)
            {
                uiValue = NID3DSWATH_128;
                return true;
            }
            else
            if (stricmp(acTemp, "SWATH_OFF") == 0)
            {
                uiValue = NID3DSWATH_OFF;
                return true;
            }
        }
        break;
    case NID3DRS_DEPTHCLIPCONTROL:
        {
            if (stricmp(acTemp, "CULLPRIMITIVE") == 0)
            {
                uiValue = NID3DDCC_CULLPRIMITIVE;
                return true;
            }
            else
            if (stricmp(acTemp, "CLAMP") == 0)
            {
                uiValue = NID3DDCC_CLAMP;
                return true;
            }
            else
            if (stricmp(acTemp, "IGNORE_W_SIGN") == 0)
            {
                uiValue = NID3DDCC_IGNORE_W_SIGN;
                return true;
            }
        }
        break;
        // Deferred states
    case NID3DRS_FOGTABLEMODE:
    case NID3DRS_FOGVERTEXMODE:
        {
            if (stricmp(acTemp, "NONE") == 0)
            {
                uiValue = NID3DFOG_NONE;
                return true;
            }
            else
            if (stricmp(acTemp, "EXP") == 0)
            {
                uiValue = NID3DFOG_EXP;
                return true;
            }
            else
            if (stricmp(acTemp, "EXP2") == 0)
            {
                uiValue = NID3DFOG_EXP2;
                return true;
            }
            else
            if (stricmp(acTemp, "LINEAR") == 0)
            {
                uiValue = NID3DFOG_LINEAR;
                return true;
            }
        }
        break;
    case NID3DRS_WRAP0:
    case NID3DRS_WRAP1:
    case NID3DRS_WRAP2:
    case NID3DRS_WRAP3:
    case NID3DRS_WRAP4:
    case NID3DRS_WRAP5:
    case NID3DRS_WRAP6:
    case NID3DRS_WRAP7:
    case NID3DRS_WRAP8:     // DX9
    case NID3DRS_WRAP9:     // DX9
    case NID3DRS_WRAP10:    // DX9
    case NID3DRS_WRAP11:    // DX9
    case NID3DRS_WRAP12:    // DX9
    case NID3DRS_WRAP13:    // DX9
    case NID3DRS_WRAP14:    // DX9
    case NID3DRS_WRAP15:    // DX9
        {
            if (stricmp(acTemp, "DISABLED") == 0)
            {
                uiValue = NID3DWRAP_DISABLED;
                return true;
            }
            else
            if (stricmp(acTemp, "U") == 0)
            {
                uiValue = NID3DWRAP_U;
                return true;
            }
            else
            if (stricmp(acTemp, "V") == 0)
            {
                uiValue = NID3DWRAP_V;
                return true;
            }
            else
            if (stricmp(acTemp, "W") == 0)
            {
                uiValue = NID3DWRAP_W;
                return true;
            }
            else
            if (stricmp(acTemp, "UV") == 0)
            {
                uiValue = NID3DWRAP_UV;
                return true;
            }
            else
            if (stricmp(acTemp, "UW") == 0)
            {
                uiValue = NID3DWRAP_UW;
                return true;
            }
            else
            if (stricmp(acTemp, "VW") == 0)
            {
                uiValue = NID3DWRAP_VW;
                return true;
            }
            else
            if (stricmp(acTemp, "UVW") == 0)
            {
                uiValue = NID3DWRAP_UVW;
                return true;
            }
        }
        break;
    case NID3DRS_BACKSPECULARMATERIALSOURCE:    // Xbox
    case NID3DRS_BACKDIFFUSEMATERIALSOURCE :    // Xbox
    case NID3DRS_BACKAMBIENTMATERIALSOURCE:     // Xbox
    case NID3DRS_BACKEMISSIVEMATERIALSOURCE:    // Xbox
    case NID3DRS_SPECULARMATERIALSOURCE:
    case NID3DRS_DIFFUSEMATERIALSOURCE :
    case NID3DRS_AMBIENTMATERIALSOURCE:
    case NID3DRS_EMISSIVEMATERIALSOURCE:
        {
            if (stricmp(acTemp, "MATERIAL") == 0)
            {
                uiValue = NID3DMCS_MATERIAL;
                return true;
            }
            else
            if (stricmp(acTemp, "COLOR1") == 0)
            {
                uiValue = NID3DMCS_COLOR1;
                return true;
            }
            else
            if (stricmp(acTemp, "COLOR2") == 0)
            {
                uiValue = NID3DMCS_COLOR2;
                return true;
            }
        }
        break;
    case NID3DRS_PATCHEDGESTYLE:
        {
            if (stricmp(acTemp, "DISCRETE") == 0)
            {
                uiValue = NID3DPATCHEDGE_DISCRETE;
                return true;
            }
            else
            if (stricmp(acTemp, "CONTINUOUS") == 0)
            {
                uiValue = NID3DPATCHEDGE_CONTINUOUS;
                return true;
            }
        }
        break;
    case NID3DRS_SWAPFILTER:    // Xbox
        {
            if (stricmp(acTemp, "NONE") == 0)
            {
                uiValue = NID3DTEXF_NONE;
                return true;
            }
            else
            if (stricmp(acTemp, "POINT") == 0)
            {
                uiValue = NID3DTEXF_POINT;
                return true;
            }
            else
            if (stricmp(acTemp, "LINEAR") == 0)
            {
                uiValue = NID3DTEXF_LINEAR;
                return true;
            }
            else
            if (stricmp(acTemp, "ANISOTROPIC") == 0)
            {
                uiValue = NID3DTEXF_ANISOTROPIC;
                return true;
            }
            else
            if (stricmp(acTemp, "QUINCUNX") == 0)
            {
                uiValue = NID3DTEXF_QUINCUNX;
                return true;
            }
            else
            if (stricmp(acTemp, "GAUSSIANCUBIC") == 0)
            {
                uiValue = NID3DTEXF_GAUSSIANCUBIC;
                return true;
            }
            else
            if (stricmp(acTemp, "MAX") == 0)
            {
                uiValue = NID3DTEXF_MAX;
                return true;
            }
        }
        break;
    case NID3DRS_PRESENTATIONINTERVAL:  // Xbox
        {
            if (stricmp(acTemp, "INTERVAL_IMMEDIATE") == 0)
            {
                uiValue = NID3DPRESENT_INTERVAL_IMMEDIATE;
                return true;
            }
            else
            if (stricmp(acTemp, "INTERVAL_ONE") == 0)
            {
                uiValue = NID3DPRESENT_INTERVAL_ONE;
                return true;
            }
            else
            if (stricmp(acTemp, "INTERVAL_ONE_OR_IMMEDIATE") == 0)
            {
                uiValue = NID3DPRESENT_INTERVAL_ONE_OR_IMMEDIATE;
                return true;
            }
            else
            if (stricmp(acTemp, "INTERVAL_TWO") == 0)
            {
                uiValue = NID3DPRESENT_INTERVAL_TWO;
                return true;
            }
            else
            if (stricmp(acTemp, "INTERVAL_TWO_OR_IMMEDIATE") == 0)
            {
                uiValue = NID3DPRESENT_INTERVAL_TWO_OR_IMMEDIATE;
                return true;
            }
            else
            if (stricmp(acTemp, "INTERVAL_THREE") == 0)
            {
                uiValue = NID3DPRESENT_INTERVAL_THREE;
                return true;
            }
            else
            if (stricmp(acTemp, "INTERVAL_THREE_OR_IMMEDIATE") == 0)
            {
                uiValue = NID3DPRESENT_INTERVAL_THREE_OR_IMMEDIATE;
                return true;
            }
            else
            if (stricmp(acTemp, "INTERVAL_FOUR") == 0)
            {
                uiValue = NID3DPRESENT_INTERVAL_FOUR;
                return true;
            }
        }
        break;
        // Complex state that has immediate processing:
    case NID3DRS_VERTEXBLEND:
        {
            if (stricmp(acTemp, "DISABLE") == 0)
            {
                uiValue = NID3DVBF_DISABLE;
                return true;
            }
            else
            if (stricmp(acTemp, "1WEIGHTS") == 0)
            {
                uiValue = NID3DVBF_1WEIGHTS;
                return true;
            }
            else
            if (stricmp(acTemp, "2WEIGHTS") == 0)
            {
                uiValue = NID3DVBF_2WEIGHTS;
                return true;
            }
            else
            if (stricmp(acTemp, "3WEIGHTS") == 0)
            {
                uiValue = NID3DVBF_3WEIGHTS;
                return true;
            }
            else
            // Xbox only
            if (stricmp(acTemp, "2WEIGHTS2MATRICES") == 0)
            {
                uiValue = NID3DVBF_2WEIGHTS2MATRICES;
                return true;
            }
            else
            if (stricmp(acTemp, "3WEIGHTS3MATRICES") == 0)
            {
                uiValue = NID3DVBF_3WEIGHTS3MATRICES;
                return true;
            }
            else
            if (stricmp(acTemp, "4WEIGHTS4MATRICES") == 0)
            {
                uiValue = NID3DVBF_4WEIGHTS4MATRICES;
                return true;
            }
            else
            // DX only
            if (stricmp(acTemp, "TWEENING") == 0)
            {
                uiValue = NID3DVBF_TWEENING;
                return true;
            }
            else
            if (stricmp(acTemp, "0WEIGHTS") == 0)
            {
                uiValue = NID3DVBF_0WEIGHTS;
                return true;
            }
        }
        break;
    case NID3DRS_FILLMODE:
    case NID3DRS_BACKFILLMODE:      // Xbox
        {
            if (stricmp(acTemp, "POINT") == 0)
            {
                uiValue = NID3DFILL_POINT;
                return true;
            }
            else
            if (stricmp(acTemp, "WIREFRAME") == 0)
            {
                uiValue = NID3DFILL_WIREFRAME;
                return true;
            }
            else
            if (stricmp(acTemp, "SOLID") == 0)
            {
                uiValue = NID3DFILL_SOLID;
                return true;
            }
        }
        break;
    case NID3DRS_ZENABLE:
        {
            if (stricmp(acTemp, "ZB_FALSE") == 0)
            {
                uiValue = NID3DZB_FALSE;
                return true;
            }
            else
            if (stricmp(acTemp, "ZB_TRUE") == 0)
            {
                uiValue = NID3DZB_TRUE;
                return true;
            }
            else
            if (stricmp(acTemp, "ZB_USEW") == 0)
            {
                uiValue = NID3DZB_USEW;
                return true;
            }
        }
        break;
    case NID3DRS_FRONTFACE:
        {
            if (stricmp(acTemp, "CW") == 0)
            {
                uiValue = NID3DFRONT_CW;
                return true;
            }
            else
            if (stricmp(acTemp, "CCW") == 0)
            {
                uiValue = NID3DFRONT_CCW;
                return true;
            }
        }
        break;
    case NID3DRS_CULLMODE:
        {
            if (stricmp(acTemp, "NONE") == 0)
            {
                uiValue = NID3DCULL_NONE;
                return true;
            }
            else
            if (stricmp(acTemp, "CW") == 0)
            {
                uiValue = NID3DCULL_CW;
                return true;
            }
            else
            if (stricmp(acTemp, "CCW") == 0)
            {
                uiValue = NID3DCULL_CCW;
                return true;
            }
        }
        break;
    case NID3DRS_LOGICOP:
        {
            if (stricmp(acTemp, "NONE") == 0)
            {
                uiValue = NID3DLOGICOP_NONE;
                return true;
            }
            else
            if (stricmp(acTemp, "CLEAR") == 0)
            {
                uiValue = NID3DLOGICOP_CLEAR;
                return true;
            }
            else
            if (stricmp(acTemp, "NIAND") == 0 ||
                stricmp(acTemp, "AND") == 0)
            {
                uiValue = NID3DLOGICOP_AND;
                return true;
            }
            else
            if (stricmp(acTemp, "AND_REVERSE") == 0)
            {
                uiValue = NID3DLOGICOP_AND_REVERSE;
                return true;
            }
            else
            if (stricmp(acTemp, "COPY") == 0)
            {
                uiValue = NID3DLOGICOP_COPY;
                return true;
            }
            else
            if (stricmp(acTemp, "AND_INVERTED") == 0)
            {
                uiValue = NID3DLOGICOP_AND_INVERTED;
                return true;
            }
            else
            if (stricmp(acTemp, "NOOP") == 0)
            {
                uiValue = NID3DLOGICOP_NOOP;
                return true;
            }
            else
            if (stricmp(acTemp, "XOR") == 0)
            {
                uiValue = NID3DLOGICOP_XOR;
                return true;
            }
            else
            if (stricmp(acTemp, "OR") == 0)
            {
                uiValue = NID3DLOGICOP_OR;
                return true;
            }
            else
            if (stricmp(acTemp, "NOR") == 0)
            {
                uiValue = NID3DLOGICOP_NOR;
                return true;
            }
            else
            if (stricmp(acTemp, "EQUIV") == 0)
            {
                uiValue = NID3DLOGICOP_EQUIV;
                return true;
            }
            else
            if (stricmp(acTemp, "INVERT") == 0)
            {
                uiValue = NID3DLOGICOP_INVERT;
                return true;
            }
            else
            if (stricmp(acTemp, "OR_REVERSE") == 0)
            {
                uiValue = NID3DLOGICOP_OR_REVERSE;
                return true;
            }
            else
            if (stricmp(acTemp, "COPY_INVERTED") == 0)
            {
                uiValue = NID3DLOGICOP_COPY_INVERTED;
                return true;
            }
            else
            if (stricmp(acTemp, "OR_INVERTED") == 0)
            {
                uiValue = NID3DLOGICOP_OR_INVERTED;
                return true;
            }
            else
            if (stricmp(acTemp, "NAND") == 0)
            {
                uiValue = NID3DLOGICOP_NAND;
                return true;
            }
            else
            if (stricmp(acTemp, "SET") == 0)
            {
                uiValue = NID3DLOGICOP_SET;
                return true;
            }
        }
        break;
    case NID3DRS_MULTISAMPLEMODE:               // Xbox
    case NID3DRS_MULTISAMPLERENDERTARGETMODE:   // Xbox
        {
            if (stricmp(acTemp, "1X") == 0)
            {
                uiValue = NID3DMULTISAMPLEMODE_1X;
                return true;
            }
            else
            if (stricmp(acTemp, "2X") == 0)
            {
                uiValue = NID3DMULTISAMPLEMODE_2X;
                return true;
            }
            else
            if (stricmp(acTemp, "4X") == 0)
            {
                uiValue = NID3DMULTISAMPLEMODE_4X;
                return true;
            }
        }
        break;
    case NID3DRS_SAMPLEALPHA:   // Xbox
        {
            if (stricmp(acTemp, "TOCOVERAGE") == 0)
            {
                uiValue = NID3DSAMPLEALPHA_TOCOVERAGE;
                return true;
            }
            else
            if (stricmp(acTemp, "TOONE") == 0)
            {
                uiValue = NID3DSAMPLEALPHA_TOONE;
                return true;
            }
        }
        break;
        // Render states that are not supported on Xbox:
    case NID3DRS_DEBUGMONITORTOKEN:
        {
            if (stricmp(acTemp, "ENABLE") == 0)
            {
                uiValue = NID3DDMT_ENABLE;
                return true;
            }
            else
            if (stricmp(acTemp, "DISABLE") == 0)
            {
                uiValue = NID3DDMT_DISABLE;
                return true;
            }
        }
        break;
        // PC-DX specifc
    case NID3DRS_POSITIONORDER:
    case NID3DRS_NORMALORDER:
        {
            if (stricmp(acTemp, "LINEAR") == 0)
            {
                uiValue = NID3DORDER_LINEAR;
                return true;
            }
            else
            if (stricmp(acTemp, "QUADRATIC") == 0)
            {
                uiValue = NID3DORDER_QUADRATIC;
                return true;
            }
            else
            if (stricmp(acTemp, "CUBIC") == 0)
            {
                uiValue = NID3DORDER_CUBIC;
                return true;
            }
            else
            if (stricmp(acTemp, "QUINTIC") == 0)
            {
                uiValue = NID3DORDER_QUINTIC;
                return true;
            }
        }
        break;
        // DX9 specific
    case NID3DRS_POSITIONDEGREE:                // DX9
    case NID3DRS_NORMALDEGREE:                  // DX9
        {
            if (stricmp(acTemp, "LINEAR") == 0)
            {
                uiValue = NID3DDEGREE_LINEAR;
                return true;
            }
            else
            if (stricmp(acTemp, "QUADRATIC") == 0)
            {
                if (eRenderState == NID3DRS_NORMALDEGREE)
                {
                    uiValue = NID3DDEGREE_QUADRATIC;
                    return true;
                }
            }
            else
            if (stricmp(acTemp, "CUBIC") == 0)
            {
                if (eRenderState == NID3DRS_POSITIONDEGREE)
                {
                    uiValue = NID3DDEGREE_CUBIC;
                    return true;
                }
            }
            else
            if (stricmp(acTemp, "QUINTIC") == 0)
            {
                //NID3DDEGREE_QUINTIC
            }
        }
        break;
    }

    return false;
}
//---------------------------------------------------------------------------
bool NSBRenderStates::ConvertNSBRenderStateValue(
    NSBRenderStates::NiD3DRenderState eNSBState, unsigned int uiNSBValue,
    unsigned int& uiD3DValue)
{
    bool bResult = true;

    switch (eNSBState)
    {
        // Simple states
    case NID3DRS_ZFUNC:
    case NID3DRS_ALPHAFUNC:
    case NID3DRS_STENCILFUNC:
    case NID3DRS_SHADOWFUNC:
        bResult = GetD3DCmpFunc((NiD3DCmpFunc)uiNSBValue, uiD3DValue);
        break;
    case NID3DRS_SRCBLEND:
    case NID3DRS_DESTBLEND:
        bResult = GetD3DBlend((NiD3DBlend)uiNSBValue, uiD3DValue);
        break;
    case NID3DRS_SHADEMODE:
        bResult = GetD3DShadeMode((NiD3DShadeMode)uiNSBValue, uiD3DValue);
        break;
//    case NID3DRS_COLORWRITEENABLE:
    case NID3DRS_STENCILZFAIL:
    case NID3DRS_STENCILPASS:
    case NID3DRS_STENCILFAIL:
        bResult = GetD3DStencilOp((NiD3DStencilOp)uiNSBValue, uiD3DValue);
        break;
    case NID3DRS_BLENDOP:
        bResult = GetD3DBlendOp((NiD3DBlendOp)uiNSBValue, uiD3DValue);
        break;
    case NID3DRS_SWATHWIDTH:
        bResult = GetD3DSwathWidth((NiD3DSwathWidth)uiNSBValue, uiD3DValue);
        break;
    case NID3DRS_DEPTHCLIPCONTROL:
        bResult = GetD3DDepthClipControl((NiD3DDepthClipControl)uiNSBValue, 
            uiD3DValue);
        break;
    case NID3DRS_FOGTABLEMODE:
    case NID3DRS_FOGVERTEXMODE:
        bResult = GetD3DFogMode((NiD3DFogMode)uiNSBValue, uiD3DValue);
        break;
    case NID3DRS_WRAP0:
    case NID3DRS_WRAP1:
    case NID3DRS_WRAP2:
    case NID3DRS_WRAP3:
    case NID3DRS_WRAP4:
    case NID3DRS_WRAP5:
    case NID3DRS_WRAP6:
    case NID3DRS_WRAP7:
    case NID3DRS_WRAP8:
    case NID3DRS_WRAP9:
    case NID3DRS_WRAP10:
    case NID3DRS_WRAP11:
    case NID3DRS_WRAP12:
    case NID3DRS_WRAP13:
    case NID3DRS_WRAP14:
    case NID3DRS_WRAP15:
        bResult = GetD3DWrap((NiD3DWrap)uiNSBValue, uiD3DValue);
        break;
    case NID3DRS_BACKSPECULARMATERIALSOURCE:
    case NID3DRS_BACKDIFFUSEMATERIALSOURCE:
    case NID3DRS_BACKAMBIENTMATERIALSOURCE:
    case NID3DRS_BACKEMISSIVEMATERIALSOURCE:
    case NID3DRS_SPECULARMATERIALSOURCE:
    case NID3DRS_DIFFUSEMATERIALSOURCE:
    case NID3DRS_AMBIENTMATERIALSOURCE:
    case NID3DRS_EMISSIVEMATERIALSOURCE:
        bResult = GetD3DMaterialColorSource(
            (NiD3DMaterialColorSource)uiNSBValue, uiD3DValue);
        break;
    case NID3DRS_PATCHEDGESTYLE:
        bResult = GetD3DPatchEdgeStyle((NiD3DPatchEdgeStyle)uiNSBValue, 
            uiD3DValue);
        break;
    case NID3DRS_SWAPFILTER:
        bResult = GetD3DTextureFilterType((NiD3DTextureFilterType)uiNSBValue, 
            uiD3DValue);
        break;
    case NID3DRS_PRESENTATIONINTERVAL:
        bResult = GetD3DPresentationIntervalType(
            (NiD3DPresentIntervalType)uiNSBValue, uiD3DValue);
        break;
    case NID3DRS_VERTEXBLEND:
        bResult = GetD3DVertexBlendFlags((NiD3DVertexBlendFlags)uiNSBValue, 
            uiD3DValue);
        break;
    case NID3DRS_FILLMODE:
    case NID3DRS_BACKFILLMODE:
        bResult = GetD3DFillMode((NiD3DFillMode)uiNSBValue, uiD3DValue);
        break;
    case NID3DRS_ZENABLE:
        bResult = GetD3DZBufferType((NiD3DZBufferType)uiNSBValue, 
            uiD3DValue);
        break;
    case NID3DRS_FRONTFACE:
        bResult = GetD3DFront((NiD3DFront)uiNSBValue, uiD3DValue);
        break;
    case NID3DRS_CULLMODE:
        bResult = GetD3DCull((NiD3DCull)uiNSBValue, uiD3DValue);
        break;
    case NID3DRS_LOGICOP:
        bResult = GetD3DLogicOp((NiD3DLogicOp)uiNSBValue, uiD3DValue);
        break;
    case NID3DRS_MULTISAMPLEMODE:
    case NID3DRS_MULTISAMPLERENDERTARGETMODE:
        bResult = GetD3DMultiSampleMode(
            (NiD3DMultiSampleModeType)uiNSBValue, uiD3DValue);
        break;
    case NID3DRS_SAMPLEALPHA:
        bResult = GetD3DSampleAlphaType((NiD3DSampleAlphaType)uiNSBValue, 
            uiD3DValue);
        break;
    case NID3DRS_DEBUGMONITORTOKEN:
        bResult = GetD3DDebugMonitorTokens(
            (NiD3DDebugMonitorTokens)uiNSBValue, uiD3DValue);
        break;
    case NID3DRS_POSITIONORDER:
    case NID3DRS_NORMALORDER:
        bResult = GetD3DOrderType((NiD3DOrderType)uiNSBValue, uiD3DValue);
        break;
    case NID3DRS_POSITIONDEGREE:    // DX9
    case NID3DRS_NORMALDEGREE:      // DX9
        bResult = GetD3DDegreeType((NiD3DDegreeType)uiNSBValue, uiD3DValue);
        break;
    default:
        // Assume we are passing the value straight through!
        uiD3DValue = uiNSBValue;
        bResult = true;
        break;
    }

    return bResult;
}
//---------------------------------------------------------------------------
bool NSBRenderStates::GetD3DRenderStateType(
    NSBRenderStates::NiD3DRenderState eRenderState, 
    D3DRENDERSTATETYPE& eD3DRS)
{
    switch (eRenderState)
    {
    case NID3DRS_ZFUNC:
        eD3DRS = D3DRS_ZFUNC;
        return true;
    case NID3DRS_ALPHAFUNC:
        eD3DRS = D3DRS_ALPHAFUNC;
        return true;
    case NID3DRS_ALPHABLENDENABLE:
        eD3DRS = D3DRS_ALPHABLENDENABLE;
        return true;
    case NID3DRS_ALPHATESTENABLE:
        eD3DRS = D3DRS_ALPHATESTENABLE;
        return true;
    case NID3DRS_ALPHAREF:
        eD3DRS = D3DRS_ALPHAREF;
        return true;
    case NID3DRS_SRCBLEND:
        eD3DRS = D3DRS_SRCBLEND;
        return true;
    case NID3DRS_DESTBLEND:
        eD3DRS = D3DRS_DESTBLEND;
        return true;
    case NID3DRS_ZWRITEENABLE:
        eD3DRS = D3DRS_ZWRITEENABLE;
        return true;
    case NID3DRS_DITHERENABLE:
        eD3DRS = D3DRS_DITHERENABLE;
        return true;
    case NID3DRS_SHADEMODE:
        eD3DRS = D3DRS_SHADEMODE;
        return true;
    case NID3DRS_COLORWRITEENABLE:
        eD3DRS = D3DRS_COLORWRITEENABLE;
        return true;
    case NID3DRS_STENCILZFAIL:
        eD3DRS = D3DRS_STENCILZFAIL;
        return true;
    case NID3DRS_STENCILPASS:
        eD3DRS = D3DRS_STENCILPASS;
        return true;
    case NID3DRS_STENCILFUNC:
        eD3DRS = D3DRS_STENCILFUNC;
        return true;
    case NID3DRS_STENCILREF:
        eD3DRS = D3DRS_STENCILREF;
        return true;
    case NID3DRS_STENCILMASK:
        eD3DRS = D3DRS_STENCILMASK;
        return true;
    case NID3DRS_STENCILWRITEMASK:
        eD3DRS = D3DRS_STENCILWRITEMASK;
        return true;
    case NID3DRS_BLENDOP:
        eD3DRS = D3DRS_BLENDOP;
        return true;
#if defined(_XBOX)
    case NID3DRS_BLENDCOLOR:
        eD3DRS = D3DRS_BLENDCOLOR;
        return true;
    case NID3DRS_SWATHWIDTH:
        eD3DRS = D3DRS_SWATHWIDTH;
        return true;
    case NID3DRS_POLYGONOFFSETZSLOPESCALE:
        eD3DRS = D3DRS_POLYGONOFFSETZSLOPESCALE;
        return true;
    case NID3DRS_POLYGONOFFSETZOFFSET:
        eD3DRS = D3DRS_POLYGONOFFSETZOFFSET;
        return true;
    case NID3DRS_POINTOFFSETENABLE:
        eD3DRS = D3DRS_POINTOFFSETENABLE;
        return true;
    case NID3DRS_WIREFRAMEOFFSETENABLE:
        eD3DRS = D3DRS_WIREFRAMEOFFSETENABLE;
        return true;
    case NID3DRS_SOLIDOFFSETENABLE:
        eD3DRS = D3DRS_SOLIDOFFSETENABLE;
        return true;
    case NID3DRS_DEPTHCLIPCONTROL:
        eD3DRS = D3DRS_DEPTHCLIPCONTROL;
        return true;
    case NID3DRS_STIPPLEENABLE:
        eD3DRS = D3DRS_STIPPLEENABLE;
        return true;
#endif  //#if defined(_XBOX)
    case NID3DRS_FOGENABLE:
        eD3DRS = D3DRS_FOGENABLE;
        return true;
    case NID3DRS_FOGTABLEMODE:
        eD3DRS = D3DRS_FOGTABLEMODE;
        return true;
    case NID3DRS_FOGSTART:
        eD3DRS = D3DRS_FOGSTART;
        return true;
    case NID3DRS_FOGEND:
        eD3DRS = D3DRS_FOGEND;
        return true;
    case NID3DRS_FOGDENSITY:
        eD3DRS = D3DRS_FOGDENSITY;
        return true;
    case NID3DRS_RANGEFOGENABLE:
        eD3DRS = D3DRS_RANGEFOGENABLE;
        return true;
    case NID3DRS_WRAP0:
        eD3DRS = D3DRS_WRAP0;
        return true;
    case NID3DRS_WRAP1:
        eD3DRS = D3DRS_WRAP1;
        return true;
    case NID3DRS_WRAP2:
        eD3DRS = D3DRS_WRAP2;
        return true;
    case NID3DRS_WRAP3:
        eD3DRS = D3DRS_WRAP3;
        return true;
#if defined(_DX8) || defined(_DX9)
    case NID3DRS_WRAP4:
        eD3DRS = D3DRS_WRAP4;
        return true;
    case NID3DRS_WRAP5:
        eD3DRS = D3DRS_WRAP5;
        return true;
    case NID3DRS_WRAP6:
        eD3DRS = D3DRS_WRAP6;
        return true;
    case NID3DRS_WRAP7:
        eD3DRS = D3DRS_WRAP7;
        return true;
#endif  //#if defined(_DX8) || defined(_DX9)
    case NID3DRS_LIGHTING:
        eD3DRS = D3DRS_LIGHTING;
        return true;
    case NID3DRS_SPECULARENABLE:
        eD3DRS = D3DRS_SPECULARENABLE;
        return true;
    case NID3DRS_LOCALVIEWER:
        eD3DRS = D3DRS_LOCALVIEWER;
        return true;
    case NID3DRS_COLORVERTEX:
        eD3DRS = D3DRS_COLORVERTEX;
        return true;
#if defined(_XBOX)
    case NID3DRS_BACKSPECULARMATERIALSOURCE:
        eD3DRS = D3DRS_BACKSPECULARMATERIALSOURCE;
        return true;
    case NID3DRS_BACKDIFFUSEMATERIALSOURCE :
        eD3DRS = D3DRS_BACKDIFFUSEMATERIALSOURCE ;
        return true;
    case NID3DRS_BACKAMBIENTMATERIALSOURCE:
        eD3DRS = D3DRS_BACKAMBIENTMATERIALSOURCE;
        return true;
    case NID3DRS_BACKEMISSIVEMATERIALSOURCE:
        eD3DRS = D3DRS_BACKEMISSIVEMATERIALSOURCE;
        return true;
#endif  //#if defined(_XBOX)
    case NID3DRS_SPECULARMATERIALSOURCE:
        eD3DRS = D3DRS_SPECULARMATERIALSOURCE;
        return true;
    case NID3DRS_DIFFUSEMATERIALSOURCE :
        eD3DRS = D3DRS_DIFFUSEMATERIALSOURCE ;
        return true;
    case NID3DRS_AMBIENTMATERIALSOURCE:
        eD3DRS = D3DRS_AMBIENTMATERIALSOURCE;
        return true;
    case NID3DRS_EMISSIVEMATERIALSOURCE:
        eD3DRS = D3DRS_EMISSIVEMATERIALSOURCE;
        return true;
#if defined(_XBOX)
    case NID3DRS_BACKAMBIENT:
        eD3DRS = D3DRS_BACKAMBIENT;
        return true;
#endif  //#if defined(_XBOX)
    case NID3DRS_AMBIENT:
        eD3DRS = D3DRS_AMBIENT;
        return true;
    case NID3DRS_POINTSIZE:
        eD3DRS = D3DRS_POINTSIZE;
        return true;
    case NID3DRS_POINTSIZE_MIN:
        eD3DRS = D3DRS_POINTSIZE_MIN;
        return true;
    case NID3DRS_POINTSPRITEENABLE:
        eD3DRS = D3DRS_POINTSPRITEENABLE;
        return true;
    case NID3DRS_POINTSCALEENABLE:
        eD3DRS = D3DRS_POINTSCALEENABLE;
        return true;
    case NID3DRS_POINTSCALE_A:
        eD3DRS = D3DRS_POINTSCALE_A;
        return true;
    case NID3DRS_POINTSCALE_B:
        eD3DRS = D3DRS_POINTSCALE_B;
        return true;
    case NID3DRS_POINTSCALE_C:
        eD3DRS = D3DRS_POINTSCALE_C;
        return true;
    case NID3DRS_POINTSIZE_MAX:
        eD3DRS = D3DRS_POINTSIZE_MAX;
        return true;
    case NID3DRS_PATCHEDGESTYLE:
        eD3DRS = D3DRS_PATCHEDGESTYLE;
        return true;
#if defined(_DX8) || defined(_XBOX)
    case NID3DRS_PATCHSEGMENTS:
        eD3DRS = D3DRS_PATCHSEGMENTS;
        return true;
#endif  //#if defined(_DX8) || defined(_XBOX)
#if defined(_XBOX)
    case NID3DRS_SWAPFILTER:
        eD3DRS = D3DRS_SWAPFILTER;
        return true;
    case NID3DRS_PRESENTATIONINTERVAL:
        eD3DRS = D3DRS_PRESENTATIONINTERVAL;
        return true;
#endif  //#if defined(_XBOX)
    case NID3DRS_VERTEXBLEND:
        eD3DRS = D3DRS_VERTEXBLEND;
        return true;
    case NID3DRS_FOGCOLOR:
        eD3DRS = D3DRS_FOGCOLOR;
        return true;
    case NID3DRS_FILLMODE:
        eD3DRS = D3DRS_FILLMODE;
        return true;
#if defined(_XBOX)
    case NID3DRS_BACKFILLMODE:
        eD3DRS = D3DRS_BACKFILLMODE;
        return true;
    case NID3DRS_TWOSIDEDLIGHTING:
        eD3DRS = D3DRS_TWOSIDEDLIGHTING;
        return true;
#endif  //#if defined(_XBOX)
    case NID3DRS_NORMALIZENORMALS:
        eD3DRS = D3DRS_NORMALIZENORMALS;
        return true;
    case NID3DRS_ZENABLE:
        eD3DRS = D3DRS_ZENABLE;
        return true;
    case NID3DRS_STENCILENABLE:
        eD3DRS = D3DRS_STENCILENABLE;
        return true;
    case NID3DRS_STENCILFAIL:
        eD3DRS = D3DRS_STENCILFAIL;
        return true;
#if defined(_XBOX)
    case NID3DRS_FRONTFACE:
        eD3DRS = D3DRS_FRONTFACE;
        return true;
#endif  //#if defined(_XBOX)
    case NID3DRS_CULLMODE:
        eD3DRS = D3DRS_CULLMODE;
        return true;
    case NID3DRS_TEXTUREFACTOR:
        eD3DRS = D3DRS_TEXTUREFACTOR;
        return true;
#if defined(_DX8) || defined(_XBOX)
    case NID3DRS_ZBIAS:
        eD3DRS = D3DRS_ZBIAS;
        return true;
#endif  //#if defined(_DX8) || defined(_XBOX)
#if defined(_XBOX)
    case NID3DRS_LOGICOP:
        eD3DRS = D3DRS_LOGICOP;
        return true;
#endif  //#if defined(_XBOX)
#if defined(_DX8) || defined(_XBOX)
    case NID3DRS_EDGEANTIALIAS:
        eD3DRS = D3DRS_EDGEANTIALIAS;
        return true;
#endif  //#if defined(_DX8) || defined(_XBOX)
    case NID3DRS_MULTISAMPLEANTIALIAS:
        eD3DRS = D3DRS_MULTISAMPLEANTIALIAS;
        return true;
    case NID3DRS_MULTISAMPLEMASK:
        eD3DRS = D3DRS_MULTISAMPLEMASK;
        return true;
#if defined(_XBOX)
    case NID3DRS_MULTISAMPLEMODE:
        eD3DRS = D3DRS_MULTISAMPLEMODE;
        return true;
    case NID3DRS_MULTISAMPLERENDERTARGETMODE:
        eD3DRS = D3DRS_MULTISAMPLERENDERTARGETMODE;
        return true;
    case NID3DRS_SHADOWFUNC:
        eD3DRS = D3DRS_SHADOWFUNC;
        return true;
    case NID3DRS_LINEWIDTH:
        eD3DRS = D3DRS_LINEWIDTH;
        return true;
    case NID3DRS_SAMPLEALPHA:
        eD3DRS = D3DRS_SAMPLEALPHA;
        return true;
    case NID3DRS_DXT1NOISEENABLE:
        eD3DRS = D3DRS_DXT1NOISEENABLE;
        return true;
    case NID3DRS_YUVENABLE:
        eD3DRS = D3DRS_YUVENABLE;
        return true;
    case NID3DRS_OCCLUSIONCULLENABLE:
        eD3DRS = D3DRS_OCCLUSIONCULLENABLE;
        return true;
    case NID3DRS_STENCILCULLENABLE:
        eD3DRS = D3DRS_STENCILCULLENABLE;
        return true;
    case NID3DRS_ROPZCMPALWAYSREAD:
        eD3DRS = D3DRS_ROPZCMPALWAYSREAD;
        return true;
    case NID3DRS_ROPZREAD:
        eD3DRS = D3DRS_ROPZREAD;
        return true;
    case NID3DRS_DONOTCULLUNCOMPRESSED:
        eD3DRS = D3DRS_DONOTCULLUNCOMPRESSED;
        return true;
#endif  //#if defined(_XBOX)
#if defined(_DX8)
    case NID3DRS_LINEPATTERN:
        eD3DRS = D3DRS_LINEPATTERN;
        return true;
#endif  //#if defined(_DX8)
#if defined(_DX8) || defined(_DX9)
    case NID3DRS_LASTPIXEL:
        eD3DRS = D3DRS_LASTPIXEL;
        return true;
    case NID3DRS_CLIPPING:
        eD3DRS = D3DRS_CLIPPING;
        return true;
#endif  //#if defined(_DX8) || defined(_DX9)
#if defined(_DX8) || defined(_DX9)
    case NID3DRS_FOGVERTEXMODE:
        eD3DRS = D3DRS_FOGVERTEXMODE;
        return true;
    case NID3DRS_CLIPPLANEENABLE:
        eD3DRS = D3DRS_CLIPPLANEENABLE;
        return true;
#endif  //#if defined(_DX8) || defined(_DX9)
#if defined(_DX8)
    case NID3DRS_SOFTWAREVERTEXPROCESSING:
        eD3DRS = D3DRS_SOFTWAREVERTEXPROCESSING;
        return true;
#endif  //#if defined(_DX8)
#if defined(_DX8) || defined(_DX9)
    case NID3DRS_DEBUGMONITORTOKEN:
        eD3DRS = D3DRS_DEBUGMONITORTOKEN;
        return true;
#endif  //#if defined(_DX8) || defined(_DX9)
#if defined(_DX8) || defined(_DX9)
    case NID3DRS_INDEXEDVERTEXBLENDENABLE:
        eD3DRS = D3DRS_INDEXEDVERTEXBLENDENABLE;
        return true;
    case NID3DRS_TWEENFACTOR:
        eD3DRS = D3DRS_TWEENFACTOR;
        return true;
#endif  //#if defined(_DX8) || defined(_DX9)
#if defined(_DX8)
    case NID3DRS_POSITIONORDER:
        eD3DRS = D3DRS_POSITIONORDER;
        return true;
    case NID3DRS_NORMALORDER:
        eD3DRS = D3DRS_NORMALORDER;
        return true;
#endif  //#if defined(_DX8)
#if defined(_DX9)
    case NID3DRS_POSITIONDEGREE:
        eD3DRS = D3DRS_POSITIONDEGREE;
        return true;
    case NID3DRS_NORMALDEGREE:
        eD3DRS = D3DRS_NORMALDEGREE;
        return true;
    case NID3DRS_SCISSORTESTENABLE:
        eD3DRS = D3DRS_SCISSORTESTENABLE;
        return true;
    case NID3DRS_SLOPESCALEDEPTHBIAS:
        eD3DRS = D3DRS_SLOPESCALEDEPTHBIAS;
        return true;
    case NID3DRS_ANTIALIASEDLINEENABLE:
        eD3DRS = D3DRS_ANTIALIASEDLINEENABLE;
        return true;
    case NID3DRS_MINTESSELLATIONLEVEL:
        eD3DRS = D3DRS_MINTESSELLATIONLEVEL;
        return true;
    case NID3DRS_MAXTESSELLATIONLEVEL:
        eD3DRS = D3DRS_MAXTESSELLATIONLEVEL;
        return true;
    case NID3DRS_ADAPTIVETESS_X:
        eD3DRS = D3DRS_ADAPTIVETESS_X;
        return true;
    case NID3DRS_ADAPTIVETESS_Y:
        eD3DRS = D3DRS_ADAPTIVETESS_Y;
        return true;
    case NID3DRS_ADAPTIVETESS_Z:
        eD3DRS = D3DRS_ADAPTIVETESS_Z;
        return true;
    case NID3DRS_ADAPTIVETESS_W:
        eD3DRS = D3DRS_ADAPTIVETESS_W;
        return true;
#if 0
    case NID3DRS_ENABLEADAPTIVETESSELATION:
        eD3DRS = D3DRS_ENABLEADAPTIVETESSELATION;
        return true;
#endif  //#if 0
    case NID3DRS_TWOSIDEDSTENCILMODE:
        eD3DRS = D3DRS_TWOSIDEDSTENCILMODE;
        return true;
    case NID3DRS_CCW_STENCILFAIL:
        eD3DRS = D3DRS_CCW_STENCILFAIL;
        return true;
    case NID3DRS_CCW_STENCILZFAIL:
        eD3DRS = D3DRS_CCW_STENCILZFAIL;
        return true;
    case NID3DRS_CCW_STENCILPASS:
        eD3DRS = D3DRS_CCW_STENCILPASS;
        return true;
    case NID3DRS_CCW_STENCILFUNC:
        eD3DRS = D3DRS_CCW_STENCILFUNC;
        return true;
    case NID3DRS_COLORWRITEENABLE1:
        eD3DRS = D3DRS_COLORWRITEENABLE1;
        return true;
    case NID3DRS_COLORWRITEENABLE2:
        eD3DRS = D3DRS_COLORWRITEENABLE2;
        return true;
    case NID3DRS_COLORWRITEENABLE3:
        eD3DRS = D3DRS_COLORWRITEENABLE3;
        return true;
    case NID3DRS_BLENDFACTOR:
        eD3DRS = D3DRS_BLENDFACTOR;
        return true;
    case NID3DRS_SRGBWRITEENABLE:
        eD3DRS = D3DRS_SRGBWRITEENABLE;
        return true;
    case NID3DRS_DEPTHBIAS:
        eD3DRS = D3DRS_DEPTHBIAS;
        return true;
    case NID3DRS_WRAP8:
        eD3DRS = D3DRS_WRAP8;
        return true;
    case NID3DRS_WRAP9:
        eD3DRS = D3DRS_WRAP9;
        return true;
    case NID3DRS_WRAP10:
        eD3DRS = D3DRS_WRAP10;
        return true;
    case NID3DRS_WRAP11:
        eD3DRS = D3DRS_WRAP11;
        return true;
    case NID3DRS_WRAP12:
        eD3DRS = D3DRS_WRAP12;
        return true;
    case NID3DRS_WRAP13:
        eD3DRS = D3DRS_WRAP13;
        return true;
    case NID3DRS_WRAP14:
        eD3DRS = D3DRS_WRAP14;
        return true;
    case NID3DRS_WRAP15:
        eD3DRS = D3DRS_WRAP15;
        return true;
    case NID3DRS_SEPARATEALPHABLENDENABLE:
        eD3DRS = D3DRS_SEPARATEALPHABLENDENABLE;
        return true;
    case NID3DRS_SRCBLENDALPHA:
        eD3DRS = D3DRS_SRCBLENDALPHA;
        return true;
    case NID3DRS_DESTBLENDALPHA:
        eD3DRS = D3DRS_DESTBLENDALPHA;
        return true;
    case NID3DRS_BLENDOPALPHA:
        eD3DRS = D3DRS_BLENDOPALPHA;
        return true;
#endif  //#if defined(_DX9)
#if defined(_XBOX)
    case NID3DRS_PSTEXTUREMODES:
        eD3DRS = D3DRS_PSTEXTUREMODES;
        return true;
    case NID3DRS_PSALPHAINPUTS0:
        eD3DRS = D3DRS_PSALPHAINPUTS0;
        return true;
    case NID3DRS_PSALPHAINPUTS1:
        eD3DRS = D3DRS_PSALPHAINPUTS1;
        return true;
    case NID3DRS_PSALPHAINPUTS2:
        eD3DRS = D3DRS_PSALPHAINPUTS2;
        return true;
    case NID3DRS_PSALPHAINPUTS3:
        eD3DRS = D3DRS_PSALPHAINPUTS3;
        return true;
    case NID3DRS_PSALPHAINPUTS4:
        eD3DRS = D3DRS_PSALPHAINPUTS4;
        return true;
    case NID3DRS_PSALPHAINPUTS5:
        eD3DRS = D3DRS_PSALPHAINPUTS5;
        return true;
    case NID3DRS_PSALPHAINPUTS6:
        eD3DRS = D3DRS_PSALPHAINPUTS6;
        return true;
    case NID3DRS_PSALPHAINPUTS7:
        eD3DRS = D3DRS_PSALPHAINPUTS7;
        return true;
    case NID3DRS_PSFINALCOMBINERINPUTSABCD:
        eD3DRS = D3DRS_PSFINALCOMBINERINPUTSABCD;
        return true;
    case NID3DRS_PSFINALCOMBINERINPUTSEFG:
        eD3DRS = D3DRS_PSFINALCOMBINERINPUTSEFG;
        return true;
    case NID3DRS_PSCONSTANT0_0:
        eD3DRS = D3DRS_PSCONSTANT0_0;
        return true;
    case NID3DRS_PSCONSTANT0_1:
        eD3DRS = D3DRS_PSCONSTANT0_1;
        return true;
    case NID3DRS_PSCONSTANT0_2:
        eD3DRS = D3DRS_PSCONSTANT0_2;
        return true;
    case NID3DRS_PSCONSTANT0_3:
        eD3DRS = D3DRS_PSCONSTANT0_3;
        return true;
    case NID3DRS_PSCONSTANT0_4:
        eD3DRS = D3DRS_PSCONSTANT0_4;
        return true;
    case NID3DRS_PSCONSTANT0_5:
        eD3DRS = D3DRS_PSCONSTANT0_5;
        return true;
    case NID3DRS_PSCONSTANT0_6:
        eD3DRS = D3DRS_PSCONSTANT0_6;
        return true;
    case NID3DRS_PSCONSTANT0_7:
        eD3DRS = D3DRS_PSCONSTANT0_7;
        return true;
    case NID3DRS_PSCONSTANT1_0:
        eD3DRS = D3DRS_PSCONSTANT1_0;
        return true;
    case NID3DRS_PSCONSTANT1_1:
        eD3DRS = D3DRS_PSCONSTANT1_1;
        return true;
    case NID3DRS_PSCONSTANT1_2:
        eD3DRS = D3DRS_PSCONSTANT1_2;
        return true;
    case NID3DRS_PSCONSTANT1_3:
        eD3DRS = D3DRS_PSCONSTANT1_3;
        return true;
    case NID3DRS_PSCONSTANT1_4:
        eD3DRS = D3DRS_PSCONSTANT1_4;
        return true;
    case NID3DRS_PSCONSTANT1_5:
        eD3DRS = D3DRS_PSCONSTANT1_5;
        return true;
    case NID3DRS_PSCONSTANT1_6:
        eD3DRS = D3DRS_PSCONSTANT1_6;
        return true;
    case NID3DRS_PSCONSTANT1_7:
        eD3DRS = D3DRS_PSCONSTANT1_7;
        return true;
    case NID3DRS_PSALPHAOUTPUTS0:
        eD3DRS = D3DRS_PSALPHAOUTPUTS0;
        return true;
    case NID3DRS_PSALPHAOUTPUTS1:
        eD3DRS = D3DRS_PSALPHAOUTPUTS1;
        return true;
    case NID3DRS_PSALPHAOUTPUTS2:
        eD3DRS = D3DRS_PSALPHAOUTPUTS2;
        return true;
    case NID3DRS_PSALPHAOUTPUTS3:
        eD3DRS = D3DRS_PSALPHAOUTPUTS3;
        return true;
    case NID3DRS_PSALPHAOUTPUTS4:
        eD3DRS = D3DRS_PSALPHAOUTPUTS4;
        return true;
    case NID3DRS_PSALPHAOUTPUTS5:
        eD3DRS = D3DRS_PSALPHAOUTPUTS5;
        return true;
    case NID3DRS_PSALPHAOUTPUTS6:
        eD3DRS = D3DRS_PSALPHAOUTPUTS6;
        return true;
    case NID3DRS_PSALPHAOUTPUTS7:
        eD3DRS = D3DRS_PSALPHAOUTPUTS7;
        return true;
    case NID3DRS_PSRGBINPUTS0:
        eD3DRS = D3DRS_PSRGBINPUTS0;
        return true;
    case NID3DRS_PSRGBINPUTS1:
        eD3DRS = D3DRS_PSRGBINPUTS1;
        return true;
    case NID3DRS_PSRGBINPUTS2:
        eD3DRS = D3DRS_PSRGBINPUTS2;
        return true;
    case NID3DRS_PSRGBINPUTS3:
        eD3DRS = D3DRS_PSRGBINPUTS3;
        return true;
    case NID3DRS_PSRGBINPUTS4:
        eD3DRS = D3DRS_PSRGBINPUTS4;
        return true;
    case NID3DRS_PSRGBINPUTS5:
        eD3DRS = D3DRS_PSRGBINPUTS5;
        return true;
    case NID3DRS_PSRGBINPUTS6:
        eD3DRS = D3DRS_PSRGBINPUTS6;
        return true;
    case NID3DRS_PSRGBINPUTS7:
        eD3DRS = D3DRS_PSRGBINPUTS7;
        return true;
    case NID3DRS_PSCOMPAREMODE:
        eD3DRS = D3DRS_PSCOMPAREMODE;
        return true;
    case NID3DRS_PSFINALCOMBINERCONSTANT0:
        eD3DRS = D3DRS_PSFINALCOMBINERCONSTANT0;
        return true;
    case NID3DRS_PSFINALCOMBINERCONSTANT1:
        eD3DRS = D3DRS_PSFINALCOMBINERCONSTANT1;
        return true;
    case NID3DRS_PSRGBOUTPUTS0:
        eD3DRS = D3DRS_PSRGBOUTPUTS0;
        return true;
    case NID3DRS_PSRGBOUTPUTS1:
        eD3DRS = D3DRS_PSRGBOUTPUTS1;
        return true;
    case NID3DRS_PSRGBOUTPUTS2:
        eD3DRS = D3DRS_PSRGBOUTPUTS2;
        return true;
    case NID3DRS_PSRGBOUTPUTS3:
        eD3DRS = D3DRS_PSRGBOUTPUTS3;
        return true;
    case NID3DRS_PSRGBOUTPUTS4:
        eD3DRS = D3DRS_PSRGBOUTPUTS4;
        return true;
    case NID3DRS_PSRGBOUTPUTS5:
        eD3DRS = D3DRS_PSRGBOUTPUTS5;
        return true;
    case NID3DRS_PSRGBOUTPUTS6:
        eD3DRS = D3DRS_PSRGBOUTPUTS6;
        return true;
    case NID3DRS_PSRGBOUTPUTS7:
        eD3DRS = D3DRS_PSRGBOUTPUTS7;
        return true;
    case NID3DRS_PSCOMBINERCOUNT:
        eD3DRS = D3DRS_PSCOMBINERCOUNT;
        return true;
    case NID3DRS_PSDOTMAPPING:
        eD3DRS = D3DRS_PSDOTMAPPING;
        return true;
    case NID3DRS_PSINPUTTEXTURE:
        eD3DRS = D3DRS_PSINPUTTEXTURE;
        return true;
#endif  //#if defined(_XBOX)
    }
    return false;
}
//---------------------------------------------------------------------------
bool NSBRenderStates::GetD3DZBufferType(NiD3DZBufferType eZBufferType, 
    unsigned int& uiD3DValue)
{
    switch (eZBufferType)
    {
    case NID3DZB_FALSE:
        uiD3DValue = (unsigned int)D3DZB_FALSE;
        return true;
    case NID3DZB_TRUE:
        uiD3DValue = (unsigned int)D3DZB_TRUE;
        return true;
    case NID3DZB_USEW:
        uiD3DValue = (unsigned int)D3DZB_USEW;
        return true;
    }
    return false;
}
//---------------------------------------------------------------------------
bool NSBRenderStates::GetD3DFillMode(NiD3DFillMode eFillMode, 
    unsigned int& uiD3DValue)
{
    switch (eFillMode)
    {
    case NID3DFILL_POINT:
        uiD3DValue = (unsigned int)D3DFILL_POINT;
        return true;
    case NID3DFILL_WIREFRAME:
        uiD3DValue = (unsigned int)D3DFILL_WIREFRAME;
        return true;
    case NID3DFILL_SOLID:
        uiD3DValue = (unsigned int)D3DFILL_SOLID;
        return true;
    }
    return false;
}
//---------------------------------------------------------------------------
bool NSBRenderStates::GetD3DShadeMode(NiD3DShadeMode eShadeMode, 
    unsigned int& uiD3DValue)
{
    switch (eShadeMode)
    {
    case NID3DSHADE_FLAT:
        uiD3DValue = (unsigned int)D3DSHADE_FLAT;
        return true;
    case NID3DSHADE_GOURAUD:
        uiD3DValue = (unsigned int)D3DSHADE_GOURAUD;
        return true;
#if defined(_DX8) || defined(_DX9)
    case NID3DSHADE_PHONG:
        uiD3DValue = (unsigned int)D3DSHADE_PHONG;
        return true;
#endif  //#if defined(_DX8) || defined(_DX9)
    }
    return false;
}
//---------------------------------------------------------------------------
bool NSBRenderStates::GetD3DBlend(NiD3DBlend eBlend, 
    unsigned int& uiD3DValue)
{
    switch (eBlend)
    {
    case NID3DBLEND_ZERO:
        uiD3DValue = (unsigned int)D3DBLEND_ZERO;
        return true;
    case NID3DBLEND_ONE:
        uiD3DValue = (unsigned int)D3DBLEND_ONE;
        return true;
    case NID3DBLEND_SRCCOLOR:
        uiD3DValue = (unsigned int)D3DBLEND_SRCCOLOR;
        return true;
    case NID3DBLEND_INVSRCCOLOR:
        uiD3DValue = (unsigned int)D3DBLEND_INVSRCCOLOR;
        return true;
    case NID3DBLEND_SRCALPHA:
        uiD3DValue = (unsigned int)D3DBLEND_SRCALPHA;
        return true;
    case NID3DBLEND_INVSRCALPHA:
        uiD3DValue = (unsigned int)D3DBLEND_INVSRCALPHA;
        return true;
    case NID3DBLEND_DESTALPHA:
        uiD3DValue = (unsigned int)D3DBLEND_DESTALPHA;
        return true;
    case NID3DBLEND_INVDESTALPHA:
        uiD3DValue = (unsigned int)D3DBLEND_INVDESTALPHA;
        return true;
    case NID3DBLEND_DESTCOLOR:
        uiD3DValue = (unsigned int)D3DBLEND_DESTCOLOR;
        return true;
    case NID3DBLEND_INVDESTCOLOR:
        uiD3DValue = (unsigned int)D3DBLEND_INVDESTCOLOR;
        return true;
    case NID3DBLEND_SRCALPHASAT:
        uiD3DValue = (unsigned int)D3DBLEND_SRCALPHASAT;
        return true;
#if defined(_DX8) || defined(_DX9)
    case NID3DBLEND_BOTHSRCALPHA:
        uiD3DValue = (unsigned int)D3DBLEND_BOTHSRCALPHA;
        return true;
    case NID3DBLEND_BOTHINVSRCALPHA:
        uiD3DValue = (unsigned int)D3DBLEND_BOTHINVSRCALPHA;
        return true;
#endif  //#if defined(_DX8) || defined(_DX9)
#if defined(_XBOX)
    case NID3DBLEND_CONSTANTCOLOR:
        uiD3DValue = (unsigned int)D3DBLEND_CONSTANTCOLOR;
        return true;
    case NID3DBLEND_INVCONSTANTCOLOR:
        uiD3DValue = (unsigned int)D3DBLEND_INVCONSTANTCOLOR;
        return true;
    case NID3DBLEND_CONSTANTALPHA:
        uiD3DValue = (unsigned int)D3DBLEND_CONSTANTALPHA;
        return true;
    case NID3DBLEND_INVCONSTANTALPHA:
        uiD3DValue = (unsigned int)D3DBLEND_INVCONSTANTALPHA;
        return true;
#endif  //#if defined(_XBOX)
    }
    return false;
}
//---------------------------------------------------------------------------
bool NSBRenderStates::GetD3DCull(NiD3DCull eCull, unsigned int& uiD3DValue)
{
    switch (eCull)
    {
    case NID3DCULL_NONE:
        uiD3DValue = (unsigned int)D3DCULL_NONE;
        return true;
    case NID3DCULL_CW:
        uiD3DValue = (unsigned int)D3DCULL_CW;
        return true;
    case NID3DCULL_CCW:
        uiD3DValue = (unsigned int)D3DCULL_CCW;
        return true;
    }
    return false;
}
//---------------------------------------------------------------------------
bool NSBRenderStates::GetD3DCmpFunc(NiD3DCmpFunc eCmpFunc, 
    unsigned int& uiD3DValue)
{
    switch (eCmpFunc)
    {
    case NID3DCMP_NEVER:
        uiD3DValue = (unsigned int)D3DCMP_NEVER;
        return true;
    case NID3DCMP_LESS:
        uiD3DValue = (unsigned int)D3DCMP_LESS;
        return true;
    case NID3DCMP_EQUAL:
        uiD3DValue = (unsigned int)D3DCMP_EQUAL;
        return true;
    case NID3DCMP_LESSEQUAL:
        uiD3DValue = (unsigned int)D3DCMP_LESSEQUAL;
        return true;
    case NID3DCMP_GREATER:
        uiD3DValue = (unsigned int)D3DCMP_GREATER;
        return true;
    case NID3DCMP_NOTEQUAL:
        uiD3DValue = (unsigned int)D3DCMP_NOTEQUAL;
        return true;
    case NID3DCMP_GREATEREQUAL:
        uiD3DValue = (unsigned int)D3DCMP_GREATEREQUAL;
        return true;
    case NID3DCMP_ALWAYS:
        uiD3DValue = (unsigned int)D3DCMP_ALWAYS;
        return true;
    }
    return false;
}
//---------------------------------------------------------------------------
bool NSBRenderStates::GetD3DFogMode(NiD3DFogMode eFogMode, 
    unsigned int& uiD3DValue)
{
    switch (eFogMode)
    {
    case NID3DFOG_NONE:
        uiD3DValue = (unsigned int)D3DFOG_NONE;
        return true;
    case NID3DFOG_EXP:
        uiD3DValue = (unsigned int)D3DFOG_EXP;
        return true;
    case NID3DFOG_EXP2:
        uiD3DValue = (unsigned int)D3DFOG_EXP2;
        return true;
    case NID3DFOG_LINEAR:
        uiD3DValue = (unsigned int)D3DFOG_LINEAR;
        return true;
    }
    return false;
}
//---------------------------------------------------------------------------
bool NSBRenderStates::GetD3DStencilOp(NiD3DStencilOp eStencilOp, 
    unsigned int& uiD3DValue)
{
    switch (eStencilOp)
    {
    case NID3DSTENCILOP_KEEP:
        uiD3DValue = (unsigned int)D3DSTENCILOP_KEEP;
        return true;
    case NID3DSTENCILOP_ZERO:
        uiD3DValue = (unsigned int)D3DSTENCILOP_ZERO;
        return true;
    case NID3DSTENCILOP_REPLACE:
        uiD3DValue = (unsigned int)D3DSTENCILOP_REPLACE;
        return true;
    case NID3DSTENCILOP_INCRSAT:
        uiD3DValue = (unsigned int)D3DSTENCILOP_INCRSAT;
        return true;
    case NID3DSTENCILOP_DECRSAT:
        uiD3DValue = (unsigned int)D3DSTENCILOP_DECRSAT;
        return true;
    case NID3DSTENCILOP_INVERT:
        uiD3DValue = (unsigned int)D3DSTENCILOP_INVERT;
        return true;
    case NID3DSTENCILOP_INCR:
        uiD3DValue = (unsigned int)D3DSTENCILOP_INCR;
        return true;
    case NID3DSTENCILOP_DECR:
        uiD3DValue = (unsigned int)D3DSTENCILOP_DECR;
        return true;
    }
    return false;
}
//---------------------------------------------------------------------------
bool NSBRenderStates::GetD3DWrap(NiD3DWrap eWrap, unsigned int& uiD3DValue)
{
    switch (eWrap)
    {
    case NID3DWRAP_DISABLED:
        uiD3DValue = 0;
        return true;
    case NID3DWRAP_U:
        uiD3DValue = (unsigned int)D3DWRAP_U;
        return true;
    case NID3DWRAP_V:
        uiD3DValue = (unsigned int)D3DWRAP_V;
        return true;
    case NID3DWRAP_W:
        uiD3DValue = (unsigned int)D3DWRAP_W;
        return true;
    case NID3DWRAP_UV:
        uiD3DValue = (unsigned int)(D3DWRAP_U | D3DWRAP_V);
        return true;
    case NID3DWRAP_UW:
        uiD3DValue = (unsigned int)(D3DWRAP_U | D3DWRAP_W);
        return true;
    case NID3DWRAP_VW:
        uiD3DValue = (unsigned int)(D3DWRAP_V | D3DWRAP_W);
        return true;
    case NID3DWRAP_UVW:
        uiD3DValue = (unsigned int)(D3DWRAP_U | D3DWRAP_V | D3DWRAP_W);
        return true;
    }
    return false;
}
//---------------------------------------------------------------------------
bool NSBRenderStates::GetD3DMaterialColorSource(
    NiD3DMaterialColorSource eMaterialColorSource, unsigned int& uiD3DValue)
{
    switch (eMaterialColorSource)
    {
    case NID3DMCS_MATERIAL:
        uiD3DValue = (unsigned int)D3DMCS_MATERIAL;
        return true;
    case NID3DMCS_COLOR1:
        uiD3DValue = (unsigned int)D3DMCS_COLOR1;
        return true;
    case NID3DMCS_COLOR2:
        uiD3DValue = (unsigned int)D3DMCS_COLOR2;
        return true;
    }
    return false;
}
//---------------------------------------------------------------------------
bool NSBRenderStates::GetD3DVertexBlendFlags(
    NiD3DVertexBlendFlags eVertexBlendFlags, unsigned int& uiD3DValue)
{
    switch (eVertexBlendFlags)
    {
    case NID3DVBF_DISABLE:
        uiD3DValue = (unsigned int)D3DVBF_DISABLE;
        return true;
    case NID3DVBF_1WEIGHTS:
        uiD3DValue = (unsigned int)D3DVBF_1WEIGHTS;
        return true;
    case NID3DVBF_2WEIGHTS:
        uiD3DValue = (unsigned int)D3DVBF_2WEIGHTS;
        return true;
    case NID3DVBF_3WEIGHTS:
        uiD3DValue = (unsigned int)D3DVBF_3WEIGHTS;
        return true;
#if defined(_XBOX)
    case NID3DVBF_2WEIGHTS2MATRICES:
        uiD3DValue = (unsigned int)D3DVBF_2WEIGHTS2MATRICES;
        return true;
    case NID3DVBF_3WEIGHTS3MATRICES:
        uiD3DValue = (unsigned int)D3DVBF_3WEIGHTS3MATRICES;
        return true;
    case NID3DVBF_4WEIGHTS4MATRICES:
        uiD3DValue = (unsigned int)D3DVBF_4WEIGHTS4MATRICES;
        return true;
#endif  //#if defined(_XBOX)
#if defined(_DX8) || defined(_DX9)
    case NID3DVBF_TWEENING:
        uiD3DValue = (unsigned int)D3DVBF_TWEENING;
        return true;
    case NID3DVBF_0WEIGHTS:
        uiD3DValue = (unsigned int)D3DVBF_0WEIGHTS;
        return true;
#endif  //#if defined(_DX8) || defined(_DX9)
    }
    return false;
}
//---------------------------------------------------------------------------
bool NSBRenderStates::GetD3DPatchEdgeStyle(
    NiD3DPatchEdgeStyle ePatchEdgeStyle, unsigned int& uiD3DValue)
{
    switch (ePatchEdgeStyle)
    {
    case NID3DPATCHEDGE_DISCRETE:
        uiD3DValue = (unsigned int)D3DPATCHEDGE_DISCRETE;
        return true;
    case NID3DPATCHEDGE_CONTINUOUS:
        uiD3DValue = (unsigned int)D3DPATCHEDGE_CONTINUOUS;
        return true;
    }
    return false;
}
//---------------------------------------------------------------------------
bool NSBRenderStates::GetD3DDebugMonitorTokens(
    NiD3DDebugMonitorTokens eDebugMonitorTokens, unsigned int& uiD3DValue)
{
#if defined(_DX8) || defined(_DX9)
    switch (eDebugMonitorTokens)
    {
    case NID3DDMT_ENABLE:
        uiD3DValue = (unsigned int)D3DDMT_ENABLE;
        return true;
    case NID3DDMT_DISABLE:
        uiD3DValue = (unsigned int)D3DDMT_DISABLE;
        return true;
    }
#endif  //#if defined(_DX8) || defined(_DX9)
    return false;
}
//---------------------------------------------------------------------------
bool NSBRenderStates::GetD3DBlendOp(NiD3DBlendOp eBlendOp, 
    unsigned int& uiD3DValue)
{
    switch (eBlendOp)
    {
    case NID3DBLENDOP_ADD:
        uiD3DValue = (unsigned int)D3DBLENDOP_ADD;
        return true;
    case NID3DBLENDOP_SUBTRACT:
        uiD3DValue = (unsigned int)D3DBLENDOP_SUBTRACT;
        return true;
    case NID3DBLENDOP_REVSUBTRACT:
        uiD3DValue = (unsigned int)D3DBLENDOP_REVSUBTRACT;
        return true;
    case NID3DBLENDOP_MIN:
        uiD3DValue = (unsigned int)D3DBLENDOP_MIN;
        return true;
    case NID3DBLENDOP_MAX:
        uiD3DValue = (unsigned int)D3DBLENDOP_MAX;
        return true;
#if defined(_XBOX)
    case NID3DBLENDOP_ADDSIGNED:
        uiD3DValue = (unsigned int)D3DBLENDOP_ADDSIGNED;
        return true;
    case NID3DBLENDOP_REVSUBTRACTSIGNED:
        uiD3DValue = (unsigned int)D3DBLENDOP_REVSUBTRACTSIGNED;
        return true;
#endif  //#if defined(_XBOX)
    }
    return false;
}
//---------------------------------------------------------------------------
bool NSBRenderStates::GetD3DSwathWidth(NiD3DSwathWidth eSwathWidth, 
    unsigned int& uiD3DValue)
{
#if defined(_XBOX)
    switch (eSwathWidth)
    {
    case NID3DSWATH_8:
        uiD3DValue = (unsigned int)D3DSWATH_8;
        return true;
    case NID3DSWATH_16:
        uiD3DValue = (unsigned int)D3DSWATH_16;
        return true;
    case NID3DSWATH_32:
        uiD3DValue = (unsigned int)D3DSWATH_32;
        return true;
    case NID3DSWATH_64:
        uiD3DValue = (unsigned int)D3DSWATH_64;
        return true;
    case NID3DSWATH_128:
        uiD3DValue = (unsigned int)D3DSWATH_128;
        return true;
    case NID3DSWATH_OFF:
        uiD3DValue = (unsigned int)D3DSWATH_OFF;
        return true;
    }
#endif  //#if defined(_XBOX)
    return false;
}
//---------------------------------------------------------------------------
bool NSBRenderStates::GetD3DOrderType(NiD3DOrderType eOrderType, 
    unsigned int& uiD3DValue)
{
#if defined(_DX8) || defined(_XBOX)
    switch (eOrderType)
    {
    case NID3DORDER_LINEAR:
        uiD3DValue = (unsigned int)D3DORDER_LINEAR;
        return true;
#if defined(_DX8)
    case NID3DORDER_QUADRATIC:
        uiD3DValue = (unsigned int)D3DORDER_QUADRATIC;
        return true;
#endif  //#if defined(_DX8)
    case NID3DORDER_CUBIC:
        uiD3DValue = (unsigned int)D3DORDER_CUBIC;
        return true;
    case NID3DORDER_QUINTIC:
        uiD3DValue = (unsigned int)D3DORDER_QUINTIC;
        return true;
    }
#endif  //#if defined(_DX8) || defined(_XBOX)
    return false;
}
//---------------------------------------------------------------------------
bool NSBRenderStates::GetD3DDepthClipControl(
    NiD3DDepthClipControl eDepthClipControl, unsigned int& uiD3DValue)
{
#if defined(_XBOX)
    switch (eDepthClipControl)
    {
    case NID3DDCC_CULLPRIMITIVE:
        uiD3DValue = (unsigned int)D3DDCC_CULLPRIMITIVE;
        return true;
    case NID3DDCC_CLAMP:
        uiD3DValue = (unsigned int)D3DDCC_CLAMP;
        return true;
    case NID3DDCC_IGNORE_W_SIGN:
        uiD3DValue = (unsigned int)D3DDCC_IGNORE_W_SIGN;
        return true;
    }
#endif  //#if defined(_XBOX)
    return false;
}
//---------------------------------------------------------------------------
bool NSBRenderStates::GetD3DTextureFilterType(
    NiD3DTextureFilterType eTextureFilterType, unsigned int& uiD3DValue)
{
    switch (eTextureFilterType)
    {
    case NID3DTEXF_NONE:
        uiD3DValue = (unsigned int)D3DTEXF_NONE;
        return true;
    case NID3DTEXF_POINT:
        uiD3DValue = (unsigned int)D3DTEXF_POINT;
        return true;
    case NID3DTEXF_LINEAR:
        uiD3DValue = (unsigned int)D3DTEXF_LINEAR;
        return true;
    case NID3DTEXF_ANISOTROPIC:
        uiD3DValue = (unsigned int)D3DTEXF_ANISOTROPIC;
        return true;
#if defined(_XBOX)
    case NID3DTEXF_QUINCUNX:
        uiD3DValue = (unsigned int)D3DTEXF_QUINCUNX;
        return true;
#endif  //#if defined(_XBOX)
#if defined(_DX8) || defined(_XBOX)
    case NID3DTEXF_GAUSSIANCUBIC:
        uiD3DValue = (unsigned int)D3DTEXF_GAUSSIANCUBIC;
        return true;
#endif  //#if defined(_DX8) || defined(_XBOX)
#if defined(_XBOX)
    case NID3DTEXF_MAX:
        uiD3DValue = (unsigned int)D3DTEXF_MAX;
        return true;
#endif  //#if defined(_XBOX)
    }
    return false;
}
//---------------------------------------------------------------------------
bool NSBRenderStates::GetD3DPresentationIntervalType(
    NiD3DPresentIntervalType ePresentIntervalType, unsigned int& uiD3DValue)
{
    switch (ePresentIntervalType)
    {
    case NID3DPRESENT_INTERVAL_IMMEDIATE:
        uiD3DValue = (unsigned int)D3DPRESENT_INTERVAL_IMMEDIATE;
        return true;
    case NID3DPRESENT_INTERVAL_ONE:
        uiD3DValue = (unsigned int)D3DPRESENT_INTERVAL_ONE;
        return true;
    case NID3DPRESENT_INTERVAL_TWO:
        uiD3DValue = (unsigned int)D3DPRESENT_INTERVAL_TWO;
        return true;
    case NID3DPRESENT_INTERVAL_THREE:
        uiD3DValue = (unsigned int)D3DPRESENT_INTERVAL_THREE;
        return true;
    case NID3DPRESENT_INTERVAL_FOUR:
        uiD3DValue = (unsigned int)D3DPRESENT_INTERVAL_FOUR;
        return true;
#if defined(_XBOX)
    case NID3DPRESENT_INTERVAL_ONE_OR_IMMEDIATE:
        uiD3DValue = (unsigned int)D3DPRESENT_INTERVAL_ONE_OR_IMMEDIATE;
        return true;
    case NID3DPRESENT_INTERVAL_TWO_OR_IMMEDIATE:
        uiD3DValue = (unsigned int)D3DPRESENT_INTERVAL_TWO_OR_IMMEDIATE;
        return true;
    case NID3DPRESENT_INTERVAL_THREE_OR_IMMEDIATE:
        uiD3DValue = (unsigned int)D3DPRESENT_INTERVAL_THREE_OR_IMMEDIATE;
        return true;
#endif  //#if defined(_XBOX)
    }
    return false;
}
//---------------------------------------------------------------------------
bool NSBRenderStates::GetD3DFront(NiD3DFront eFront, 
    unsigned int& uiD3DValue)
{
#if defined(_XBOX)
    switch (eFront)
    {
    case NID3DFRONT_CW:
        uiD3DValue = (unsigned int)D3DFRONT_CW;
        return true;
    case NID3DFRONT_CCW:
        uiD3DValue = (unsigned int)D3DFRONT_CCW;
        return true;
    }
#endif  //#if defined(_XBOX)
    return false;
}
//---------------------------------------------------------------------------
bool NSBRenderStates::GetD3DLogicOp(NiD3DLogicOp eLogicOp, 
    unsigned int& uiD3DValue)
{
#if defined(_XBOX)
    switch (eLogicOp)
    {
    case NID3DLOGICOP_NONE:
        uiD3DValue = (unsigned int)D3DLOGICOP_NONE;
        return true;
    case NID3DLOGICOP_CLEAR:
        uiD3DValue = (unsigned int)D3DLOGICOP_CLEAR;
        return true;
    case NID3DLOGICOP_AND:
        uiD3DValue = (unsigned int)NID3DLOGICOP_AND;
        return true;
    case NID3DLOGICOP_AND_REVERSE:
        uiD3DValue = (unsigned int)D3DLOGICOP_AND_REVERSE;
        return true;
    case NID3DLOGICOP_COPY:
        uiD3DValue = (unsigned int)D3DLOGICOP_COPY;
        return true;
    case NID3DLOGICOP_AND_INVERTED:
        uiD3DValue = (unsigned int)D3DLOGICOP_AND_INVERTED;
        return true;
    case NID3DLOGICOP_NOOP:
        uiD3DValue = (unsigned int)D3DLOGICOP_NOOP;
        return true;
    case NID3DLOGICOP_XOR:
        uiD3DValue = (unsigned int)D3DLOGICOP_XOR;
        return true;
    case NID3DLOGICOP_OR:
        uiD3DValue = (unsigned int)D3DLOGICOP_OR;
        return true;
    case NID3DLOGICOP_NOR:
        uiD3DValue = (unsigned int)D3DLOGICOP_NOR;
        return true;
    case NID3DLOGICOP_EQUIV:
        uiD3DValue = (unsigned int)D3DLOGICOP_EQUIV;
        return true;
    case NID3DLOGICOP_INVERT:
        uiD3DValue = (unsigned int)D3DLOGICOP_INVERT;
        return true;
    case NID3DLOGICOP_OR_REVERSE:
        uiD3DValue = (unsigned int)D3DLOGICOP_OR_REVERSE;
        return true;
    case NID3DLOGICOP_COPY_INVERTED:
        uiD3DValue = (unsigned int)D3DLOGICOP_COPY_INVERTED;
        return true;
    case NID3DLOGICOP_OR_INVERTED:
        uiD3DValue = (unsigned int)D3DLOGICOP_OR_INVERTED;
        return true;
    case NID3DLOGICOP_NAND:
        uiD3DValue = (unsigned int)D3DLOGICOP_NAND;
        return true;
    case NID3DLOGICOP_SET:
        uiD3DValue = (unsigned int)D3DLOGICOP_SET;
        return true;
    }
#endif  //#if defined(_XBOX)
    return false;
}
//---------------------------------------------------------------------------
bool NSBRenderStates::GetD3DMultiSampleMode(
    NiD3DMultiSampleModeType eMultiSampleModeType, unsigned int& uiD3DValue)
{
#if defined(_XBOX)
    switch (eMultiSampleModeType)
    {
    case NID3DMULTISAMPLEMODE_1X:
        uiD3DValue = (unsigned int)D3DMULTISAMPLEMODE_1X;
        return true;
    case NID3DMULTISAMPLEMODE_2X:
        uiD3DValue = (unsigned int)D3DMULTISAMPLEMODE_2X;
        return true;
    case NID3DMULTISAMPLEMODE_4X:
        uiD3DValue = (unsigned int)D3DMULTISAMPLEMODE_4X;
        return true;
    }
#endif  //#if defined(_XBOX)
    return false;
}
//---------------------------------------------------------------------------
bool NSBRenderStates::GetD3DSampleAlphaType(
    NiD3DSampleAlphaType eSampleAlphaType, unsigned int& uiD3DValue)
{
#if defined(_XBOX)
    switch (eSampleAlphaType)
    {
    case NID3DSAMPLEALPHA_TOCOVERAGE:
        uiD3DValue = (unsigned int)D3DSAMPLEALPHA_TOCOVERAGE;
        return true;
    case NID3DSAMPLEALPHA_TOONE:
        uiD3DValue = (unsigned int)D3DSAMPLEALPHA_TOONE;
        return true;
    }
#endif  //#if defined(_XBOX)
    return false;
}
//---------------------------------------------------------------------------
bool NSBRenderStates::GetD3DDegreeType(NiD3DDegreeType eDegreeType, 
    unsigned int& uiD3DValue)
{
#if defined(_DX9)
    switch (eDegreeType)
    {
    case NID3DDEGREE_LINEAR:
        uiD3DValue = (unsigned int)D3DDEGREE_LINEAR;
        return true;
    case NID3DDEGREE_QUADRATIC:
        uiD3DValue = (unsigned int)D3DDEGREE_QUADRATIC;
        return true;
    case NID3DDEGREE_CUBIC:
        uiD3DValue = (unsigned int)D3DDEGREE_CUBIC;
        return true;
    case NID3DDEGREE_QUINTIC:
        uiD3DValue = (unsigned int)D3DDEGREE_QUINTIC;
        return true;
    };
#endif  //#if defined(_DX9)
    return false;
}
//---------------------------------------------------------------------------
#if defined(_DEBUG)
//---------------------------------------------------------------------------
const char* NSBRenderStates::LookupRenderStateString(NiD3DRenderState eRS)
{
    switch (eRS)
    {
    STATE_CASE_STRING(NID3DRS_ZFUNC)
    STATE_CASE_STRING(NID3DRS_ALPHAFUNC)
    STATE_CASE_STRING(NID3DRS_ALPHABLENDENABLE)
    STATE_CASE_STRING(NID3DRS_ALPHATESTENABLE)
    STATE_CASE_STRING(NID3DRS_ALPHAREF)
    STATE_CASE_STRING(NID3DRS_SRCBLEND)
    STATE_CASE_STRING(NID3DRS_DESTBLEND)
    STATE_CASE_STRING(NID3DRS_ZWRITEENABLE)
    STATE_CASE_STRING(NID3DRS_DITHERENABLE)
    STATE_CASE_STRING(NID3DRS_SHADEMODE)
    STATE_CASE_STRING(NID3DRS_COLORWRITEENABLE)
    STATE_CASE_STRING(NID3DRS_STENCILZFAIL)
    STATE_CASE_STRING(NID3DRS_STENCILPASS)
    STATE_CASE_STRING(NID3DRS_STENCILFUNC)
    STATE_CASE_STRING(NID3DRS_STENCILREF)
    STATE_CASE_STRING(NID3DRS_STENCILMASK)
    STATE_CASE_STRING(NID3DRS_STENCILWRITEMASK)
    STATE_CASE_STRING(NID3DRS_BLENDOP)
    STATE_CASE_STRING(NID3DRS_BLENDCOLOR)
    STATE_CASE_STRING(NID3DRS_SWATHWIDTH)
    STATE_CASE_STRING(NID3DRS_POLYGONOFFSETZSLOPESCALE)
    STATE_CASE_STRING(NID3DRS_POLYGONOFFSETZOFFSET)
    STATE_CASE_STRING(NID3DRS_POINTOFFSETENABLE)
    STATE_CASE_STRING(NID3DRS_WIREFRAMEOFFSETENABLE)
    STATE_CASE_STRING(NID3DRS_SOLIDOFFSETENABLE)
    STATE_CASE_STRING(NID3DRS_DEPTHCLIPCONTROL)
    STATE_CASE_STRING(NID3DRS_STIPPLEENABLE)
    STATE_CASE_STRING(NID3DRS_FOGENABLE)
    STATE_CASE_STRING(NID3DRS_FOGTABLEMODE)
    STATE_CASE_STRING(NID3DRS_FOGSTART)
    STATE_CASE_STRING(NID3DRS_FOGEND)
    STATE_CASE_STRING(NID3DRS_FOGDENSITY)
    STATE_CASE_STRING(NID3DRS_RANGEFOGENABLE)
    STATE_CASE_STRING(NID3DRS_WRAP0)
    STATE_CASE_STRING(NID3DRS_WRAP1)
    STATE_CASE_STRING(NID3DRS_WRAP2)
    STATE_CASE_STRING(NID3DRS_WRAP3)
    STATE_CASE_STRING(NID3DRS_WRAP4)
    STATE_CASE_STRING(NID3DRS_WRAP5)
    STATE_CASE_STRING(NID3DRS_WRAP6)
    STATE_CASE_STRING(NID3DRS_WRAP7)
    STATE_CASE_STRING(NID3DRS_LIGHTING)
    STATE_CASE_STRING(NID3DRS_SPECULARENABLE)
    STATE_CASE_STRING(NID3DRS_LOCALVIEWER)
    STATE_CASE_STRING(NID3DRS_COLORVERTEX)
    STATE_CASE_STRING(NID3DRS_BACKSPECULARMATERIALSOURCE)
    STATE_CASE_STRING(NID3DRS_BACKDIFFUSEMATERIALSOURCE)
    STATE_CASE_STRING(NID3DRS_BACKAMBIENTMATERIALSOURCE)
    STATE_CASE_STRING(NID3DRS_BACKEMISSIVEMATERIALSOURCE)
    STATE_CASE_STRING(NID3DRS_SPECULARMATERIALSOURCE)
    STATE_CASE_STRING(NID3DRS_DIFFUSEMATERIALSOURCE)
    STATE_CASE_STRING(NID3DRS_AMBIENTMATERIALSOURCE)
    STATE_CASE_STRING(NID3DRS_EMISSIVEMATERIALSOURCE)
    STATE_CASE_STRING(NID3DRS_BACKAMBIENT)
    STATE_CASE_STRING(NID3DRS_AMBIENT)
    STATE_CASE_STRING(NID3DRS_POINTSIZE)
    STATE_CASE_STRING(NID3DRS_POINTSIZE_MIN)
    STATE_CASE_STRING(NID3DRS_POINTSPRITEENABLE)
    STATE_CASE_STRING(NID3DRS_POINTSCALEENABLE)
    STATE_CASE_STRING(NID3DRS_POINTSCALE_A)
    STATE_CASE_STRING(NID3DRS_POINTSCALE_B)
    STATE_CASE_STRING(NID3DRS_POINTSCALE_C)
    STATE_CASE_STRING(NID3DRS_POINTSIZE_MAX)
    STATE_CASE_STRING(NID3DRS_PATCHEDGESTYLE)
    STATE_CASE_STRING(NID3DRS_PATCHSEGMENTS)
    STATE_CASE_STRING(NID3DRS_SWAPFILTER)
    STATE_CASE_STRING(NID3DRS_PRESENTATIONINTERVAL)
    STATE_CASE_STRING(NID3DRS_VERTEXBLEND)
    STATE_CASE_STRING(NID3DRS_FOGCOLOR)
    STATE_CASE_STRING(NID3DRS_FILLMODE)
    STATE_CASE_STRING(NID3DRS_BACKFILLMODE)
    STATE_CASE_STRING(NID3DRS_TWOSIDEDLIGHTING)
    STATE_CASE_STRING(NID3DRS_NORMALIZENORMALS)
    STATE_CASE_STRING(NID3DRS_ZENABLE)
    STATE_CASE_STRING(NID3DRS_STENCILENABLE)
    STATE_CASE_STRING(NID3DRS_STENCILFAIL)
    STATE_CASE_STRING(NID3DRS_FRONTFACE)
    STATE_CASE_STRING(NID3DRS_CULLMODE)
    STATE_CASE_STRING(NID3DRS_TEXTUREFACTOR)
    STATE_CASE_STRING(NID3DRS_ZBIAS)
    STATE_CASE_STRING(NID3DRS_LOGICOP)
    STATE_CASE_STRING(NID3DRS_EDGEANTIALIAS)
    STATE_CASE_STRING(NID3DRS_MULTISAMPLEANTIALIAS)
    STATE_CASE_STRING(NID3DRS_MULTISAMPLEMASK)
    STATE_CASE_STRING(NID3DRS_MULTISAMPLEMODE)
    STATE_CASE_STRING(NID3DRS_MULTISAMPLERENDERTARGETMODE)
    STATE_CASE_STRING(NID3DRS_SHADOWFUNC)
    STATE_CASE_STRING(NID3DRS_LINEWIDTH)
    STATE_CASE_STRING(NID3DRS_SAMPLEALPHA)
    STATE_CASE_STRING(NID3DRS_DXT1NOISEENABLE)
    STATE_CASE_STRING(NID3DRS_YUVENABLE)
    STATE_CASE_STRING(NID3DRS_OCCLUSIONCULLENABLE)
    STATE_CASE_STRING(NID3DRS_STENCILCULLENABLE)
    STATE_CASE_STRING(NID3DRS_ROPZCMPALWAYSREAD)
    STATE_CASE_STRING(NID3DRS_ROPZREAD)
    STATE_CASE_STRING(NID3DRS_DONOTCULLUNCOMPRESSED)
    STATE_CASE_STRING(NID3DRS_LINEPATTERN)
    STATE_CASE_STRING(NID3DRS_LASTPIXEL)
    STATE_CASE_STRING(NID3DRS_CLIPPING)
    STATE_CASE_STRING(NID3DRS_FOGVERTEXMODE)
    STATE_CASE_STRING(NID3DRS_CLIPPLANEENABLE)
    STATE_CASE_STRING(NID3DRS_SOFTWAREVERTEXPROCESSING)
    STATE_CASE_STRING(NID3DRS_DEBUGMONITORTOKEN)
    STATE_CASE_STRING(NID3DRS_INDEXEDVERTEXBLENDENABLE)
    STATE_CASE_STRING(NID3DRS_TWEENFACTOR)
    STATE_CASE_STRING(NID3DRS_POSITIONORDER)
    STATE_CASE_STRING(NID3DRS_NORMALORDER)
    STATE_CASE_STRING(NID3DRS_POSITIONDEGREE)
    STATE_CASE_STRING(NID3DRS_NORMALDEGREE)
    STATE_CASE_STRING(NID3DRS_SCISSORTESTENABLE)
    STATE_CASE_STRING(NID3DRS_SLOPESCALEDEPTHBIAS)
    STATE_CASE_STRING(NID3DRS_ANTIALIASEDLINEENABLE)
    STATE_CASE_STRING(NID3DRS_MINTESSELLATIONLEVEL)
    STATE_CASE_STRING(NID3DRS_MAXTESSELLATIONLEVEL)
    STATE_CASE_STRING(NID3DRS_ADAPTIVETESS_X)
    STATE_CASE_STRING(NID3DRS_ADAPTIVETESS_Y)
    STATE_CASE_STRING(NID3DRS_ADAPTIVETESS_Z)
    STATE_CASE_STRING(NID3DRS_ADAPTIVETESS_W)
    STATE_CASE_STRING(NID3DRS_ENABLEADAPTIVETESSELATION)
    STATE_CASE_STRING(NID3DRS_TWOSIDEDSTENCILMODE)
    STATE_CASE_STRING(NID3DRS_CCW_STENCILFAIL)
    STATE_CASE_STRING(NID3DRS_CCW_STENCILZFAIL)
    STATE_CASE_STRING(NID3DRS_CCW_STENCILPASS)
    STATE_CASE_STRING(NID3DRS_CCW_STENCILFUNC)
    STATE_CASE_STRING(NID3DRS_COLORWRITEENABLE1)
    STATE_CASE_STRING(NID3DRS_COLORWRITEENABLE2)
    STATE_CASE_STRING(NID3DRS_COLORWRITEENABLE3)
    STATE_CASE_STRING(NID3DRS_BLENDFACTOR)
    STATE_CASE_STRING(NID3DRS_SRGBWRITEENABLE)
    STATE_CASE_STRING(NID3DRS_DEPTHBIAS)
    STATE_CASE_STRING(NID3DRS_WRAP8)
    STATE_CASE_STRING(NID3DRS_WRAP9)
    STATE_CASE_STRING(NID3DRS_WRAP10)
    STATE_CASE_STRING(NID3DRS_WRAP11)
    STATE_CASE_STRING(NID3DRS_WRAP12)
    STATE_CASE_STRING(NID3DRS_WRAP13)
    STATE_CASE_STRING(NID3DRS_WRAP14)
    STATE_CASE_STRING(NID3DRS_WRAP15)
    STATE_CASE_STRING(NID3DRS_SEPARATEALPHABLENDENABLE)
    STATE_CASE_STRING(NID3DRS_SRCBLENDALPHA)
    STATE_CASE_STRING(NID3DRS_DESTBLENDALPHA)
    STATE_CASE_STRING(NID3DRS_BLENDOPALPHA)
    STATE_CASE_STRING(NID3DRS_PSTEXTUREMODES)
    STATE_CASE_STRING(NID3DRS_PSALPHAINPUTS0)
    STATE_CASE_STRING(NID3DRS_PSALPHAINPUTS1)
    STATE_CASE_STRING(NID3DRS_PSALPHAINPUTS2)
    STATE_CASE_STRING(NID3DRS_PSALPHAINPUTS3)
    STATE_CASE_STRING(NID3DRS_PSALPHAINPUTS4)
    STATE_CASE_STRING(NID3DRS_PSALPHAINPUTS5)
    STATE_CASE_STRING(NID3DRS_PSALPHAINPUTS6)
    STATE_CASE_STRING(NID3DRS_PSALPHAINPUTS7)
    STATE_CASE_STRING(NID3DRS_PSFINALCOMBINERINPUTSABCD)
    STATE_CASE_STRING(NID3DRS_PSFINALCOMBINERINPUTSEFG)
    STATE_CASE_STRING(NID3DRS_PSCONSTANT0_0)
    STATE_CASE_STRING(NID3DRS_PSCONSTANT0_1)
    STATE_CASE_STRING(NID3DRS_PSCONSTANT0_2)
    STATE_CASE_STRING(NID3DRS_PSCONSTANT0_3)
    STATE_CASE_STRING(NID3DRS_PSCONSTANT0_4)
    STATE_CASE_STRING(NID3DRS_PSCONSTANT0_5)
    STATE_CASE_STRING(NID3DRS_PSCONSTANT0_6)
    STATE_CASE_STRING(NID3DRS_PSCONSTANT0_7)
    STATE_CASE_STRING(NID3DRS_PSCONSTANT1_0)
    STATE_CASE_STRING(NID3DRS_PSCONSTANT1_1)
    STATE_CASE_STRING(NID3DRS_PSCONSTANT1_2)
    STATE_CASE_STRING(NID3DRS_PSCONSTANT1_3)
    STATE_CASE_STRING(NID3DRS_PSCONSTANT1_4)
    STATE_CASE_STRING(NID3DRS_PSCONSTANT1_5)
    STATE_CASE_STRING(NID3DRS_PSCONSTANT1_6)
    STATE_CASE_STRING(NID3DRS_PSCONSTANT1_7)
    STATE_CASE_STRING(NID3DRS_PSALPHAOUTPUTS0)
    STATE_CASE_STRING(NID3DRS_PSALPHAOUTPUTS1)
    STATE_CASE_STRING(NID3DRS_PSALPHAOUTPUTS2)
    STATE_CASE_STRING(NID3DRS_PSALPHAOUTPUTS3)
    STATE_CASE_STRING(NID3DRS_PSALPHAOUTPUTS4)
    STATE_CASE_STRING(NID3DRS_PSALPHAOUTPUTS5)
    STATE_CASE_STRING(NID3DRS_PSALPHAOUTPUTS6)
    STATE_CASE_STRING(NID3DRS_PSALPHAOUTPUTS7)
    STATE_CASE_STRING(NID3DRS_PSRGBINPUTS0)
    STATE_CASE_STRING(NID3DRS_PSRGBINPUTS1)
    STATE_CASE_STRING(NID3DRS_PSRGBINPUTS2)
    STATE_CASE_STRING(NID3DRS_PSRGBINPUTS3)
    STATE_CASE_STRING(NID3DRS_PSRGBINPUTS4)
    STATE_CASE_STRING(NID3DRS_PSRGBINPUTS5)
    STATE_CASE_STRING(NID3DRS_PSRGBINPUTS6)
    STATE_CASE_STRING(NID3DRS_PSRGBINPUTS7)
    STATE_CASE_STRING(NID3DRS_PSCOMPAREMODE)
    STATE_CASE_STRING(NID3DRS_PSFINALCOMBINERCONSTANT0)
    STATE_CASE_STRING(NID3DRS_PSFINALCOMBINERCONSTANT1)
    STATE_CASE_STRING(NID3DRS_PSRGBOUTPUTS0)
    STATE_CASE_STRING(NID3DRS_PSRGBOUTPUTS1)
    STATE_CASE_STRING(NID3DRS_PSRGBOUTPUTS2)
    STATE_CASE_STRING(NID3DRS_PSRGBOUTPUTS3)
    STATE_CASE_STRING(NID3DRS_PSRGBOUTPUTS4)
    STATE_CASE_STRING(NID3DRS_PSRGBOUTPUTS5)
    STATE_CASE_STRING(NID3DRS_PSRGBOUTPUTS6)
    STATE_CASE_STRING(NID3DRS_PSRGBOUTPUTS7)
    STATE_CASE_STRING(NID3DRS_PSCOMBINERCOUNT)
    STATE_CASE_STRING(NID3DRS_PSDOTMAPPING)
    STATE_CASE_STRING(NID3DRS_PSINPUTTEXTURE)
    }
    return "***** UNKNOWN RENDER STATE ****";
}
//---------------------------------------------------------------------------
#endif  //#if defined(_DEBUG)
//---------------------------------------------------------------------------
