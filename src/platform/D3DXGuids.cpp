// Modern build only (pirates.vcxproj). The DirectX SDK's d3dx9.lib the original linked defined the D3DX interface
// GUIDs; the redistributable d3dx9_43 import library does not, and the engine's effect library asks for
// IID_ID3DXEffect and IID_ID3DXEffectStateManager. Defined here from the d3dx9_43 headers they were compiled with.
#include <initguid.h>

#include <d3dx9.h>
